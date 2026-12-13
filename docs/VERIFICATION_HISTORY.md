# Verification history — v1.3.1

## Startup compatibility (December 13, 2026)

All 1,158 initially non-passing originals were retested across three batches. SHA-256 identities and original dump labels were preserved. The full register contains 10,783 unique ROM hashes. Results: 77 new passes, three additional failure refinements and 1,078 unchanged statuses. No confirmed bad-ROM labels were removed. Prior PASS originals were carried forward.

| Status | Before resweep | Current |
|---|---:|---:|
| PASS | 9,625 | 9,702 |
| GRAPHICS_FAIL | 112 | 113 |
| LOAD_FAIL | 188 | 187 |
| INCONCLUSIVE | 774 | 697 |
| BAD_ROM | 84 | 84 |

[Full resweep evidence](STARTUP_RESWEEP.csv) · [Changed verdicts](STARTUP_VERDICT_CHANGES.csv) · [Current register](ROM_STATUS.csv)

## Hardware and diagnostics

- AccuracyCoin: 6,000 NTSC frames, Start held at 301–305; exact final native framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147).
- Five original DualSystem pairs reproduced split/combined video, PCM, CPU and shared RAM comparisons. Mahjong RGB identification corrected. Asymmetric Raid board tests used synthetic data only.
- Four protected original arcade images reproduced 40 historical framebuffer samples; Namco 126/127 models remain partial.
- FFE synthetic register matrix and three documented 4M disk layouts verified; no verified original Magic Card 4M game in the available collection. See [FFE scope](FFE_PLAY_MODE_COMPLETENESS.md).
- All 25 header and 14 embedded profiles have original-identity and mutation-rejection coverage. Startup comparison uses exact same-title reference samples. Embedded profiles are not proof of wrapper hardware accuracy.
- Primary, PAL and FDS diagnostic counts are cumulative. See [accuracy register](ACCURACY.md).

## Release validation

Release verification distinguishes ROM-free tests from original-ROM integration and historical diagnostics. Physical hardware, full-game completion, analog A/V and unresolved original files are not certified. The public build does not require private game or firmware data.

| Release validation (local Debian 13 x86-64) | Result |
|---|---|
| Fresh non-LTO Linux build | PASS |
| Optimized LTO core build and executable link | PASS |
| ROM-free regression executables (non-LTO) | 92/92 |
| AccuracyCoin reference (both build configurations) | 147/147 |
| Desktop UI (both build configurations) | 18/18 |
| Arcade UI (both build configurations) | 25/25 |
| Runtime storage (both build configurations) | PASS |
| Public documentation/register reconciliation | PASS |

The 92 ROM-free executables include identity-profile negative controls. Original-image positive controls were verified separately during the compatibility resweep. No proprietary fixture is required in public CI. Local Debian packages are not a substitute for the Ubuntu 24.04 CI artifact.
