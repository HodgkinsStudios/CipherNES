# Verification history — v1.3.2

## Historical v1.3.1 startup resweep (December 13, 2026)

All 1,158 initially non-passing originals were retested across three batches. SHA-256 identities and original dump labels were preserved. The full register contains 10,783 unique ROM hashes. Results: 77 new passes, three additional failure refinements and 1,078 unchanged statuses. No confirmed bad-ROM labels were removed. Prior PASS originals were carried forward.

| Status | Before resweep | After v1.3.1 resweep |
|---|---:|---:|
| PASS | 9,625 | 9,702 |
| GRAPHICS_FAIL | 112 | 113 |
| LOAD_FAIL | 188 | 187 |
| INCONCLUSIVE | 774 | 697 |
| BAD_ROM | 84 | 84 |

[Full resweep evidence](STARTUP_RESWEEP.csv) · [Changed verdicts](STARTUP_VERDICT_CHANGES.csv) · [Current register](ROM_STATUS.csv)

## v1.3.1 hardware and diagnostics

- AccuracyCoin: 6,000 NTSC frames, Start held at 301–305; exact final native framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147).
- Five original DualSystem pairs reproduced split/combined video, PCM, CPU and shared RAM comparisons. Mahjong RGB identification corrected. Asymmetric Raid board tests used synthetic data only.
- Four protected original arcade images reproduced 40 historical framebuffer samples; Namco 126/127 models remain partial.
- FFE synthetic register matrix and three documented 4M disk layouts verified; no verified original Magic Card 4M game in the available collection. See [FFE scope](FFE_PLAY_MODE_COMPLETENESS.md).
- All 25 header and 14 embedded profiles have original-identity and mutation-rejection coverage. Startup comparison uses exact same-title reference samples. Embedded profiles are not proof of wrapper hardware accuracy.
- Primary, PAL and FDS diagnostic counts are cumulative. See [accuracy register](ACCURACY.md).

## v1.3.1 release validation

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

### CP122 — development version 1.3.2-dev

Four FDS cartridge PCB families and a separately scoped historical mapper 100 implementation added; 13 verified exact-identity startup passes (91/91 matching samples), 9715/10783 cumulative. Final non-LTO desktop build, 95/95 synthetic regression executables (one stale SRAM test directory required clean rerun), exact AccuracyCoin 147/147. No full collection retest or LTO/physical hardware acceptance. See [conversion support](CONVERSION_SUPPORT.md) and [CP122 verdict evidence](CONVERSION_VERDICT_CHANGES_CP122.csv).

### CP123 — broader problem-ROM development

13 original SHA-256 identities executed before/after (1200 frames each); four Karaoke Studio startup passes, 81/81 unchanged frame samples across nine other graphics failures. All four new passes repeat at 600 frames (28/28 matching samples). Exact AccuracyCoin 147/147 reference; fresh non-LTO build plus final mapper correction/relink; 96/96 regression executables after updating stale hardcoded API version expectation. No full collection or LTO retest. See [CP123 evidence](PROBLEM_SWEEP_CP123.csv).

### CP124 — CHR RAM and mapper 34 conversions

38 original problem identities replayed, 14 additional verified startups; 98/98 matching experimental samples across those 14. See [CP124 findings](PROBLEM_SWEEP_CP124.md). Prior diagnostic results remain cumulative.

## CP125 development verification

Three new original startup passes (one 32-slot multicart and two mapper 66 images). 98/98 ROM-free tests and exact AccuracyCoin reference passed. 45 control ROMs matched 315/315 samples; 20 unchanged problem images matched 140/140 samples. This was an incremental non-LTO build, not full gameplay or physical validation. [CP125 findings](PROBLEM_SWEEP_CP125.md).

## CP126 development verification

Three additional original startup passes, 32/32 multicart slots, 18/18 Namco sibling framebuffer samples. 66 problem and 23 control images replayed; 287 unchanged problem samples and 161 control samples match. See [CP126 findings](PROBLEM_SWEEP_CP126.md).

## CP127 development verification

100 ROM-free regressions and exact AccuracyCoin 147/147 reference reproduced; 16 extended original runs and 22/22 reference matches across two new passes. See [CP127 findings](PROBLEM_SWEEP_CP127.md).

## CP128 development verification

One additional startup PASS (Pooyan [p2]), one existing PASS graphics repair (Gyrodine [p2]); exact archival mirroring profiles, final 100/100 ROM-free regressions and exact AccuracyCoin reference. See [CP128 findings](PROBLEM_SWEEP_CP128.md).

## CP129 development verification

CP129: five exact-image partially redirected JF conversions (mapper 66 archival profile) match canonical mapper 140 startup at 20/20 sampled frames each. Standard GNROM unchanged; new synthetic latch/reset/save-state regression; 101/101 ROM-free executables and exact 6,000-frame AccuracyCoin reference preserved. API 24/state 28 unchanged. See [CP129 findings](PROBLEM_SWEEP_CP129.md).

## v1.3.2 release preparation (CP130, December 13, 2026)

| Local Debian 13 x86-64 validation | Result |
|---|---|
| Fresh non-LTO core and desktop build | PASS |
| Fresh optimized LTO core and desktop link | PASS |
| ROM-free regression executables (fresh non-LTO) | 101/101 PASS |
| AccuracyCoin 6,000-frame reference (non-LTO and LTO) | Exact match, 147/147 reference |
| Desktop UI self-test (both builds) | 18/18 PASS |
| Arcade UI self-test (both builds) | 25/25 PASS |
| Runtime storage test (both builds) | PASS |
| Markdown/CSV register reconciliation and source hygiene | PASS |

The cumulative compatibility register is unchanged from CP129: 9,747 PASS, 97 graphics failures, 187 load failures, 668 inconclusive, 84 confirmed damaged originals (10,783 total). No new ROM verdicts or hardware behavior changes in release preparation. The exact diagnostic ROM SHA-256 and framebuffer reference are in [Accuracy](ACCURACY.md). Physical display/audio/controller testing, a full diagnostic/ROM-collection resweep and official Ubuntu 24.04 CI execution remain outstanding. The source is prepared for publication but no GitHub action, tag or release has been created by this preparation.
