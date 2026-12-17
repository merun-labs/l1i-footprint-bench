# Bitcoin Blockchain Provenance (RegistrarObra)

This directory contains independent prior-art proofs anchored in the **Bitcoin mainnet** via [RegistrarObra](https://registrarobra.com.br) (OpenTimestamps / Merkle root anchoring) for **`l1i-footprint-bench` (`ZND-02`)**.

## Bitcoin Mainnet Anchor Summary

| Field | Value |
| :--- | :--- |
| **Bitcoin Block** | `#980410` |
| **Block Timestamp** | `2026-12-16 12:44:03 UTC` (`16/12/2026 09:44:03 BRT`) |
| **Block Hash** | `00000000000000000001672edf01909c189208998fb4ec8cf4775ebdd2a46cfc` |
| **Bitcoin Transaction (TXID)** | [`1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748`](https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748) |
| **Declared Author / Holder** | `R. Morbeck` (`Merun Labs Ltda · CNPJ 42.879.955/0001-00`) |

## Anchored Artifacts

| Artifact | SHA-256 | Certificates | OpenTimestamps Proof |
| :--- | :--- | :--- | :--- |
| [`paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf`](../../paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf) | `6be3eff208d7bace20ef808e7cb7532210717954ea9978ccbe5df0efb9d345c1` | [`paper-en/`](paper-en/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-367DC4C0.ots`](ots/prova-blockchain-arquivo-367DC4C0.ots) |
| [`paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf`](../../paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf) | `701f04a891f3bd8272b72117a019ad907949571b198c776d65e9dc87484ad35a` | [`paper-pt-br/`](paper-pt-br/) (8 languages: `pt-BR`, `en`, `es`, `fr`, `it`, `de`, `zh-CN`, `ja`) | [`ots/prova-blockchain-arquivo-639B7AB1.ots`](ots/prova-blockchain-arquivo-639B7AB1.ots) |
| `l1i-footprint-bench-v1.0.0-src.zip` *(clean source archive of commit `02d6e794b68a495987b90385a8407a98700e5588`)* | `462cf98fa82dd8f470b2993e2b597a61314ff4290f17286af2f88e466be0a521` | [`source-v1.0.0/`](source-v1.0.0/) (`en`) | [`ots/prova-blockchain-arquivo-912DAA6E.ots`](ots/prova-blockchain-arquivo-912DAA6E.ots) |

## Independent Verification (Zero Third-Party Trust Required)

### 1. Verify Paper SHA-256 Hashes
```bash
sha256sum paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf \
          paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf
```

### 2. Verify Independently via OpenTimestamps (`ots`)
```bash
# Requires opentimestamps-client (`pip install opentimestamps-client`)
ots verify proof/registrarobra/ots/prova-blockchain-arquivo-367DC4C0.ots \
           -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show 0bf4dcd:paper/ZND-02_Beyond_SLOC_Functional_Density_L1I_EN.pdf

ots verify proof/registrarobra/ots/prova-blockchain-arquivo-639B7AB1.ots \
           -f /tmp/v10_anchored.pdf  # extract v1.0 via: git show 0bf4dcd:paper/ZND-02_Alem_do_SLOC_Densidade_Funcional_L1I_PT-BR.pdf
```

### 3. Verify Online
- **Bitcoin Explorer:** https://mempool.space/tx/1805b786c795e3be4f6c78ef1cd86e7b90c4c04162be86f6d902458f685c3748
- **RegistrarObra Public Portal:**
  - Paper EN: https://registrarobra.com.br/verificar?hash=6be3eff208d7bace20ef808e7cb7532210717954ea9978ccbe5df0efb9d345c1
  - Paper PT-BR: https://registrarobra.com.br/verificar?hash=701f04a891f3bd8272b72117a019ad907949571b198c776d65e9dc87484ad35a
  - Source `v1.0.0`: https://registrarobra.com.br/verificar?hash=462cf98fa82dd8f470b2993e2b597a61314ff4290f17286af2f88e466be0a521

> **Version Provenance Note (`v1.0` Anchor vs. `v1.2` PDFs):** The SHA-256 digests and OpenTimestamps (`.ots`) proofs in this directory anchor the **initial `v1.0` release** prior to subsequent `v1.1`/`v1.2` academic revisions. To verify the `.ots` proofs against the exact anchored `v1.0` bytes, extract the `v1.0` file via `git show 0bf4dcd:paper/<file>.pdf > /tmp/v10.pdf` (when present in repository history) or use the original `v1.0` Zenodo archival zip rather than passing the revised `v1.2` PDF in `paper/`.
