# l1i-footprint-bench

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Standard: ISO C17](https://img.shields.io/badge/Standard-ISO%20C17-00599C.svg)]()
<!-- Replace with your Zenodo DOI badge after upload:
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.XXXXXXX.svg)](https://doi.org/10.5281/zenodo.XXXXXXX)
-->

**Reproducible artifact for ZND-02:** *"Beyond SLOC: Functional Density, L1 Instruction Cache Budgets, and the Structural Cost of Code Bloat"* (R. Morbeck, Merun Labs, Brasília, DF, Brazil).

## Overview

Measures the pure latency penalty of instruction-cache (L1I/L2) bloat while holding per-call ALU work **100% constant**. Dispatches $400{,}000$ data-dependent indirect calls across working sets from $3.0\,\text{KiB}$ ($4$ functions) to $384.0\,\text{KiB}$ ($512$ functions) under symmetric `ABBA` timing ($r = 15$).

## Quick Reproduction

### Linux / macOS (GCC or Clang)
```bash
make test
```

### Windows (MSVC x64 Developer Command Prompt)
```bat
build_msvc.bat
```

## Reference Results (`MSVC 18 x64 /O2 /OPT:NOICF`, `r = 15` ABBA)

| Active Functions | Code Footprint (`.text`) | Paired `rIQR` | Slowdown vs. `3 KiB` | Latency |
| :---: | :---: | :---: | :---: | :---: |
| `4` | `3.0 KiB` | `0.60%` | `1.000x` | `35.49 ns` |
| `32` | `24.0 KiB` (near L1I) | `0.73%` | `1.044x` (`+4.4%`) | `37.34 ns` |
| **`64`** | **`48.0 KiB` (> 32 KiB L1I)** | **`0.60%`** | **`1.084x` (`+8.4%`)** | **`38.97 ns`** |
| `512` | `384.0 KiB` (L2/L3) | `1.24%` | **`1.129x` (`+12.9%`)** | `40.01 ns` |

## Papers & Bitcoin Blockchain Provenance

- **Bilingual Preprints (`CC BY 4.0`):** [English (`EN`)](paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf) · [Português (`PT-BR`)](paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf)
- **Prior-Art Anchoring (Bitcoin Block `#980410`):** Independent cryptographic timestamps (`.ots` OpenTimestamps proofs + RegistrarObra certificates in 8 languages for the papers and English for the `v1.0.0` source snapshot) are included in [`proof/registrarobra/`](proof/registrarobra/README.md) ([TX `1805b786…`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748)).

## Methodology Note

*AI-Accelerated Research:* Conception, architecture, experimental hypotheses, engineering decisions, and full accountability belong to the human author (R. Morbeck, Merun Labs). AI coding and editorial assistants were used to accelerate drafting, typesetting, and bilingual editing; all benchmarks and outputs were executed deterministically on real hardware and are independently reproducible with `make test` or `build_msvc.bat`.

## License

Code is released under the **MIT License** (`LICENSE`). Accompanying bilingual papers (`EN` and `PT-BR`) in `paper/` and on Zenodo are licensed under **CC BY 4.0**.
