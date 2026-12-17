# l1i-footprint-bench

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Standard: ISO C17](https://img.shields.io/badge/Standard-ISO%20C17-00599C.svg)]()
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25294685.svg)](https://doi.org/10.5281/zenodo.25294685)

**Reproducible artifact for ZND-02 (`v1.2.0`):** *"Beyond SLOC: Functional Density, L1 Instruction Cache Budgets, and the Structural Cost of Code Bloat"* (R. Morbeck, Merun Labs, Brasília, DF, Brazil · [ORCID 0009-0009-8291-4263](https://orcid.org/0009-0009-8291-4263)).

## Overview (`v1.2.0` — Dual-Silicon Bare-Metal Validation)

Instantiates `512` uniquely parameterized `noinline` C17 functions and sweeps active working sets from `4` to `512` functions under data-dependent indirect dispatch (100% constant ALU work per call) with Core-2 pinning, palindromic `ABBA` (`r = 15`), `95%` percentile bootstrap CIs (`B = 4,000`), exact $2^{15}$ Wilcoxon signed-rank tests, and Cliff's $\delta$.

## Quick Reproduction

```bash
# Linux / macOS (GCC or Clang)
make test
```
```bat
:: Windows (MSVC x64 Developer Command Prompt)
build_msvc.bat
```

## Dual-Silicon Bare-Metal Results (`32 KiB` vs. `64 KiB` Physical L1I)

| Active Fns | AMD Zen 2 / MSVC (`32 KiB` L1I) | `rIQR` | Intel Arrow Lake / GCC 15.2 (`64 KiB` L1I) | `rIQR` | Wilcoxon $p$ | Cliff $\delta$ |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `4` | `3.0 KiB` · `0.994x` (`38.39 ns`) | `4.80%` | `2.6 KiB` · `1.001x` (`29.65 ns`) | `0.51%` | `8.04e-01` | `+0.02` |
| `32` | `24.0 KiB` · `1.051x` (`40.23 ns`) | `0.51%` | `21.0 KiB` · `1.031x` (`29.86 ns`) | `1.19%` | `6.10e-05` | `+0.88` |
| `64` | **`48.0 KiB (>32K)` · `1.081x`** | **`0.79%`** | `42.0 KiB (<64K)` · `1.049x` | `1.43%` | `6.10e-05` | `+0.89` |
| `128` | `96.0 KiB` · `1.110x` (`NOISY*`) | `10.1%` | **`84.0 KiB (>64K)` · `1.071x`** | **`0.79%`** | `6.10e-05` | `+1.00` |
| `256` | `192.0 KiB` · `1.127x` | `1.06%` | `168.0 KiB` · `1.143x` | `2.16%` | `6.10e-05` | `+1.00` |
| `512` | **`384.0 KiB` · `1.130x` (`+13.0%`)** | **`0.72%`** | **`336.0 KiB` · `1.181x` (`+18.1%`)** | **`1.06%`** | `6.10e-05` | `+1.00` |

## Papers & Bitcoin Blockchain Provenance

- **Bilingual Preprints (`v1.2`, `CC BY 4.0`):** [English (`EN`)](paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf) · [Português (`PT-BR`)](paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf)
- **Hardware Cache Verification (`results/env_linux.txt`):** `lscpu` confirms `1.3 MiB` total L1I across 20 instances (`64 KiB`/P-core) on Intel Core Ultra 9 275HX.
- **Prior-Art Anchoring (Bitcoin Block `#980410`):** Independent `.ots` OpenTimestamps proofs and RegistrarObra certificates archived in [`proof/registrarobra/`](proof/registrarobra/README.md) ([TX `1805b786…`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748)).

## Methodology Note

*AI-Accelerated Research:* Conception, architecture, experimental hypotheses, engineering decisions, and full accountability belong to the human author (R. Morbeck, Merun Labs). AI coding and editorial assistants were used to accelerate drafting, typesetting, and bilingual editing; all benchmarks and outputs were executed deterministically on real bare-metal hardware and are independently reproducible with `make test` or `build_msvc.bat`.

## License

Code is released under the **MIT License** (`LICENSE`). Accompanying bilingual papers (`EN` and `PT-BR`) in `paper/` and on Zenodo are licensed under **CC BY 4.0**.
