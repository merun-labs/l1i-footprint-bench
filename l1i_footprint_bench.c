/* l1i_footprint_bench.c — Portable ISO C17 L1I instruction-cache footprint sweep
 * Companion artifact to ZND-02:
 *   "Beyond SLOC: Functional Density, L1 Instruction Cache Budgets, and the Structural Cost of Code Bloat"
 * Author: R. Morbeck (Merun Labs, Brasilia, DF, Brazil) — MIT License
 *
 * Instantiates 512 unique non-inlined functions (~768 B each => ~384 KiB .text) and sweeps
 * active working sets (4 to 512 functions) under data-dependent dispatch with ABBA r=15.
 * Compile with /OPT:NOICF (MSVC) or -O2 (GCC/Clang) to preserve distinct instruction lines.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#else
  #include <time.h>
#endif

#ifdef _MSC_VER
  #define NOINLINE __declspec(noinline)
#else
  #define NOINLINE __attribute__((noinline))
#endif

#define ROUNDS 15
#define CALLS_PER_SLOT 400000

static volatile uint64_t g_sink = 0;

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
    double x = *(const double*)a, y = *(const double*)b;
    return (x > y) - (x < y);
}

int main(void) {
    uintptr_t lo = (uintptr_t)g_table[0], hi = lo;
    for (int i = 1; i < 512; ++i) {
        uintptr_t p = (uintptr_t)g_table[i];
        if (p < lo) lo = p;
        if (p > hi) hi = p;
    }
    double avg_b = (double)(hi - lo) / 511.0;
    printf("Measured avg function size: %.1f B (512 fns total span = %.1f KiB)\n",
           avg_b, (avg_b * 512.0) / 1024.0);

    int sets[] = {4, 16, 32, 64, 128, 256, 512};
    for (int w = 0; w < 3; ++w) time_ws(4);

    printf("ActiveFns | Code_KiB | Med_us   | rIQR_pct | Slowdown_vs_4fns | ns_per_call\n");
    for (int s = 0; s < 7; ++s) {
        int nf = sets[s];
        double tb[2*ROUNDS], tc[2*ROUNDS], ratio[ROUNDS];
        for (int w = 0; w < 2; ++w) time_ws(nf);
        for (int r = 0; r < ROUNDS; ++r) {
            tb[2*r]   = time_ws(4);
            tc[2*r]   = time_ws(nf);
            tc[2*r+1] = time_ws(nf);
            tb[2*r+1] = time_ws(4);
            ratio[r] = (tc[2*r] + tc[2*r+1]) / (tb[2*r] + tb[2*r+1]);
        }
        qsort(tc, 2*ROUNDS, sizeof(double), cmp_d);
        qsort(ratio, ROUNDS, sizeof(double), cmp_d);
        double med_c = 0.5 * (tc[ROUNDS-1] + tc[ROUNDS]);
        double med_r = ratio[ROUNDS/2];
        double riqr = (ratio[(3*ROUNDS)/4] - ratio[ROUNDS/4]) / med_r * 100.0;
        printf("%9d | %8.1f | %8.1f | %7.2f%% | %15.3fx | %10.2f\n",
               nf, (nf * avg_b) / 1024.0, med_c, riqr, med_r, (med_c * 1000.0) / CALLS_PER_SLOT);
    }
    return 0;
}
