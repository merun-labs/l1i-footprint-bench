/* l1i_footprint_bench.c — Portable ISO C17 L1I instruction-cache footprint sweep (v1.1)
 * Companion artifact to ZND-02:
 *   "Beyond SLOC: Functional Density, L1 Instruction Cache Budgets, and the Structural Cost of Code Bloat"
 * Author: R. Morbeck (Merun Labs, Brasilia, DF, Brazil) — ORCID: 0009-0009-8291-4263 — MIT License
 *
 * v1.1 (Reproducible Artifact):
 *   - Core-2 thread affinity pinning (Windows SetThreadAffinityMask / Linux pthread_setaffinity_np)
 *   - Palindromic ABBA r=15 paired ratios with fail-closed rIQR <= 5.0% gate
 *   - Deterministic 95% Percentile Bootstrap CI (B=4000), Exact Wilcoxon Signed-Rank p, & Cliff's Delta
 *
 * Instantiates 512 unique non-inlined functions (~768 B each => ~384 KiB .text) and sweeps
 * active working sets (4 to 512 functions) under data-dependent dispatch with ABBA r=15.
 * Compile with /OPT:NOICF (MSVC) or -O2 -pthread (GCC/Clang) to preserve distinct instruction lines.
 */
#ifndef _GNU_SOURCE
  #define _GNU_SOURCE
#endif
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#else
  #include <pthread.h>
  #include <sched.h>
  #include <time.h>
#endif

#ifdef _MSC_VER
  #define NOINLINE __declspec(noinline)
#else
  #define NOINLINE __attribute__((noinline))
#endif

#define ROUNDS 15
#define CALLS_PER_SLOT 400000
#define BOOT_RESAMPLES 4000

static volatile uint64_t g_sink = 0;

static int pin_worker_core(void) {
#ifdef _WIN32
    DWORD_PTR pm = 0, sm = 0;
    if (GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm) && (pm & ((DWORD_PTR)1u << 2))) {
        if (SetThreadAffinityMask(GetCurrentThread(), (DWORD_PTR)1u << 2) != 0) return 2;
    }
    if (SetThreadAffinityMask(GetCurrentThread(), (DWORD_PTR)1u) != 0) return 0;
    return -1;
#else
    cpu_set_t s;
    CPU_ZERO(&s);
    CPU_SET(2, &s);
    if (pthread_setaffinity_np(pthread_self(), sizeof(s), &s) == 0) return 2;
    CPU_ZERO(&s);
    CPU_SET(0, &s);
    if (pthread_setaffinity_np(pthread_self(), sizeof(s), &s) == 0) return 0;
    return -1;
#endif
}

#define LSTEP(a, b, c) do { (a) ^= ((b) + (c)); (b) += ((a) >> 3) ^ (c); } while (0)
#define LBLOCK(a, b, ID, K) \
    LSTEP(a, b, (uint32_t)((ID)*2654435761u + (K)*17u)); \
    LSTEP(b, a, (uint32_t)((ID)*2246822519u + (K)*31u)); \
    LSTEP(a, b, (uint32_t)((ID)*3266489917u + (K)*47u)); \
    LSTEP(b, a, (uint32_t)((ID)*668265263u  + (K)*61u));

#define DEF_FN(ID) \
NOINLINE static uint32_t fn_##ID(uint32_t h) { \
    uint32_t a = h, b = h ^ 0x9e3779b9u; \
    LBLOCK(a, b, ID, 1) LBLOCK(a, b, ID, 2) LBLOCK(a, b, ID, 3) LBLOCK(a, b, ID, 4) \
    LBLOCK(a, b, ID, 5) LBLOCK(a, b, ID, 6) LBLOCK(a, b, ID, 7) LBLOCK(a, b, ID, 8) \
    return (a ^ (b >> 1)) + (uint32_t)(ID); \
}

#define D8(P)  DEF_FN(P##0) DEF_FN(P##1) DEF_FN(P##2) DEF_FN(P##3) DEF_FN(P##4) DEF_FN(P##5) DEF_FN(P##6) DEF_FN(P##7)
#define D64(Q) D8(Q##0) D8(Q##1) D8(Q##2) D8(Q##3) D8(Q##4) D8(Q##5) D8(Q##6) D8(Q##7)
D64(1) D64(2) D64(3) D64(4) D64(5) D64(6) D64(7) D64(8)

typedef uint32_t (*step_fn_t)(uint32_t);
#define R8(P)  fn_##P##0, fn_##P##1, fn_##P##2, fn_##P##3, fn_##P##4, fn_##P##5, fn_##P##6, fn_##P##7,
#define R64(Q) R8(Q##0) R8(Q##1) R8(Q##2) R8(Q##3) R8(Q##4) R8(Q##5) R8(Q##6) R8(Q##7)

static const step_fn_t g_table[512] = {
    R64(1) R64(2) R64(3) R64(4) R64(5) R64(6) R64(7) R64(8)
};

NOINLINE static uint32_t run_ws(uint32_t seed, int active_fns, int calls) {
    uint32_t h = seed;
    uint32_t mask = (uint32_t)(active_fns - 1);
    for (int i = 0; i < calls; ++i)
        h = g_table[(h >> 5) & mask](h);
    return h;
}

static double now_us(void) {
#ifdef _WIN32
    static double inv_freq_us = 0.0;
    if (inv_freq_us == 0.0) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        inv_freq_us = 1e6 / (double)f.QuadPart;
    }
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * inv_freq_us;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e6 + (double)ts.tv_nsec * 1e-3;
#endif
}

static double time_ws(int active_fns) {
    double t0 = now_us();
    uint32_t r = run_ws(0x12345678u, active_fns, CALLS_PER_SLOT);
    double t1 = now_us();
    g_sink ^= r;
    return t1 - t0;
}

static int cmp_d(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static uint64_t xorshift64s(uint64_t *st) {
    uint64_t x = *st;
    x ^= x >> 12; x ^= x << 25; x ^= x >> 27;
    *st = x;
    return x * 2685821657736338717ULL;
}

static void boot_ci95_median(const double *vals, int n, uint64_t seed, double *lo, double *hi) {
    double meds[BOOT_RESAMPLES], tmp[64];
    uint64_t st = seed ? seed : 0x9E3779B97F4A7C15ULL;
    for (int b = 0; b < BOOT_RESAMPLES; ++b) {
        for (int i = 0; i < n; ++i) tmp[i] = vals[xorshift64s(&st) % (uint64_t)n];
        qsort(tmp, (size_t)n, sizeof(double), cmp_d);
        meds[b] = (n & 1) ? tmp[n / 2] : 0.5 * (tmp[n / 2 - 1] + tmp[n / 2]);
    }
    qsort(meds, BOOT_RESAMPLES, sizeof(double), cmp_d);
    *lo = meds[(int)(0.025 * (BOOT_RESAMPLES - 1))];
    *hi = meds[(int)(0.975 * (BOOT_RESAMPLES - 1))];
}

static double wilcoxon_exact_p(const double *diffs, int n) {
    double ad[32]; int sg[32], m = 0;
    for (int i = 0; i < n; ++i) {
        if (diffs[i] != 0.0) { ad[m] = fabs(diffs[i]); sg[m] = (diffs[i] > 0.0) ? 1 : -1; m++; }
    }
    if (m == 0) return 1.0;
    int ord[32];
    for (int i = 0; i < m; ++i) ord[i] = i;
    for (int i = 1; i < m; ++i) {
        int key = ord[i], j = i - 1;
        while (j >= 0 && ad[ord[j]] > ad[key]) { ord[j + 1] = ord[j]; j--; }
        ord[j + 1] = key;
    }
    double rks[32];
    for (int i = 0; i < m; ) {
        int j = i + 1;
        while (j < m && ad[ord[j]] == ad[ord[i]]) j++;
        double avg = 0.5 * (double)(i + 1 + j);
        for (int k = i; k < j; ++k) rks[ord[k]] = avg;
        i = j;
    }
    double w_pos = 0.0, w_tot = 0.0;
    for (int i = 0; i < m; ++i) { w_tot += rks[i]; if (sg[i] > 0) w_pos += rks[i]; }
    double w_obs = (w_pos < w_tot - w_pos) ? w_pos : (w_tot - w_pos);
    uint32_t total = 1u << m, le = 0;
    for (uint32_t mask = 0; mask < total; ++mask) {
        double wp = 0.0;
        for (int i = 0; i < m; ++i) if (mask & (1u << i)) wp += rks[i];
        double w = (wp < w_tot - wp) ? wp : (w_tot - wp);
        if (w <= w_obs + 1e-12) le++;
    }
    return (double)le / (double)total;
}

static double cliffs_delta(const double *a, const double *b, int n) {
    int gt = 0, lt = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (b[j] > a[i]) gt++;
            else if (b[j] < a[i]) lt++;
        }
    }
    return (double)(gt - lt) / (double)(n * n);
}

int main(void) {
    int core = pin_worker_core();
    uintptr_t lo = (uintptr_t)g_table[0], hi = lo;
    for (int i = 1; i < 512; ++i) {
        uintptr_t p = (uintptr_t)g_table[i];
        if (p < lo) lo = p;
        if (p > hi) hi = p;
    }
    double avg_b = (double)(hi - lo) / 511.0;
    printf("L1I_FOOTPRINT_BENCH v1.1 | pinned_core=%d | avg_fn_size=%.1f B | total_512_span=%.1f KiB\n",
           core, avg_b, (avg_b * 512.0) / 1024.0);

    int sets[] = {4, 16, 32, 64, 128, 256, 512};
    for (int w = 0; w < 3; ++w) time_ws(4);

    printf("ActiveFns | Code_KiB | Med_us   | Slowdown [95%% Boot CI]      | rIQR_pct | Wilcoxon_p | Cliff_d | ns/call | Gate\n");
    for (int s = 0; s < 7; ++s) {
        int nf = sets[s];
        double tb[2 * ROUNDS], tc[2 * ROUNDS], ratio[ROUNDS], log_r[ROUNDS];
        double mb_pair[ROUNDS], mc_pair[ROUNDS];
        for (int w = 0; w < 2; ++w) time_ws(nf);
        for (int r = 0; r < ROUNDS; ++r) {
            tb[2 * r]     = time_ws(4);
            tc[2 * r]     = time_ws(nf);
            tc[2 * r + 1] = time_ws(nf);
            tb[2 * r + 1] = time_ws(4);
            mb_pair[r] = 0.5 * (tb[2 * r] + tb[2 * r + 1]);
            mc_pair[r] = 0.5 * (tc[2 * r] + tc[2 * r + 1]);
            ratio[r] = mc_pair[r] / mb_pair[r];
            log_r[r] = log(ratio[r]);
        }
        double ci_lo = 0.0, ci_hi = 0.0;
        boot_ci95_median(ratio, ROUNDS, 0xD1B54A32D192ED03ULL ^ (uint64_t)nf, &ci_lo, &ci_hi);
        double wp = wilcoxon_exact_p(log_r, ROUNDS);
        double cd = cliffs_delta(mb_pair, mc_pair, ROUNDS);

        qsort(tc, 2 * ROUNDS, sizeof(double), cmp_d);
        qsort(ratio, ROUNDS, sizeof(double), cmp_d);
        double med_c = 0.5 * (tc[ROUNDS - 1] + tc[ROUNDS]);
        double med_r = ratio[ROUNDS / 2];
        double riqr = (ratio[(3 * ROUNDS) / 4] - ratio[ROUNDS / 4]) / med_r * 100.0;
        printf("%9d | %8.1f | %8.1f | %6.3fx [%6.3f, %6.3f] | %7.2f%% | %10.2e | %+7.2f | %7.2f | %s\n",
               nf, (nf * avg_b) / 1024.0, med_c, med_r, ci_lo, ci_hi, riqr, wp, cd,
               (med_c * 1000.0) / CALLS_PER_SLOT, riqr <= 5.0 ? "PASS" : "NOISY");
    }
    printf("SINK=0x%016llx\n", (unsigned long long)g_sink);
    return 0;
}
