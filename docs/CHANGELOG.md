# CipherNES release notes

## v1.3.2

**Compatibility:** 9,747/10,783 original identities pass startup (90.39%), 45 more than v1.3.1. Excluding 84 confirmed damaged originals: 91.10%. Remaining active unresolved: 952 (97 graphics, 187 load, 668 inconclusive). The registers are cumulative; no full-game or full-collection recertification is claimed.

- Added discrete FDS cartridge conversion support (40, 103, 108.1–108.4), legacy mapper 108 identification and synthetic hardware regressions.
- Added explicit trainer-size diagnostic and read-only exact-identity cohort audit; malformed images remain rejected.
- Added mapper 125, 302, 305 and 306, including legacy UNIF aliases, and experimental mapper 100 for software conversions. Thirteen original images now reach recognizable startup with exact-hash profiles; normal MMC3 remains unchanged.

- Fixed mapper 188 CHR RAM and digital microphone/button bus, with 4 original Karaoke Studio startup passes. API 24; state v28 accepts older v27 states. Virtual microphone input only; no audio capture.

- CP124: corrected GTROM and CHR RAM fallback paths; added 14 exact legacy mapper 34 conversion profiles. See [CP124 findings](PROBLEM_SWEEP_CP124.md).

- CP125: added exact legacy reset-selected 32-game multicart layout, two additional GxROM compatibility profiles and a 32-slot synthetic regression. Three additional original startup passes; see [CP125 findings](PROBLEM_SWEEP_CP125.md).

- CP126: exact legacy mapper 227 collection and fixed vertical Namco 19 profiles restore three further original startups. See [CP126 findings](PROBLEM_SWEEP_CP126.md).

- CP127: exact Gyrodine mirroring metadata correction and extended Gundam startup verification; added a read-only declared-payload sibling audit. Two additional original startup passes. See [CP127 findings](PROBLEM_SWEEP_CP127.md).

- CP128: exact-image vertical mirroring corrections for two independent [p2] conversions; one additional startup PASS (Pooyan) and one existing PASS repaired (Gyrodine). See [CP128 findings](PROBLEM_SWEEP_CP128.md).

- CP129: five exact-image partially redirected JF conversions (mapper 66 archival profile) match canonical mapper 140 startup at 20/20 sampled frames each. Standard GNROM unchanged; new synthetic latch/reset/save-state regression; 101/101 ROM-free executables and exact 6,000-frame AccuracyCoin reference preserved. API 24/state 28 unchanged. See [CP129 findings](PROBLEM_SWEEP_CP129.md).

- Final local release preparation: fresh non-LTO and optimized LTO builds reproduce the exact AccuracyCoin reference; 101/101 ROM-free regressions and 18/18 desktop and 25/25 arcade UI checks pass. Official Ubuntu release packaging is reserved for the confirmed manual workflow.

## v1.3.1

### Hardware and compatibility

- Expanded Vs. UniSystem RGB PPU behavior, cabinet input and mirrored coin-output registers, Namco 126/127 partial protection and Super Xevious protection.
- DualSystem supports five verified original pairs, automatic hash-based partner detection, combined NES 2.0 type 5 images and synthetic-tested asymmetric type 6 Raid hardware. Paired state, rewind, TAS and four-port remapping are available.
- Expanded FFE Magic Card 1M/2M/4M and Super Magic Card converted-ROM banking, DRAM, trainers, interrupts and state validation. Original Magic Card 4M and Raid game verification remain outstanding.
- Exact identity profiles for legacy header corrections (25), embedded cartridge payload selection (14), and power-on RAM selection. No modification of original ROM files.
- Complete problem-ROM resweep: 1,158 original identities, 77 new startup passes and three additional failure refinements. Current total 9,702/10,783 (89.97%), including 84 confirmed damaged originals; 697 inconclusive remain.
- Native API 23; single-console state format 27. Paired VDS1 state format remains separate. Back up existing states before upgrading.

### Verification and distribution

- AccuracyCoin retains 147/147 with exact reference framebuffer on both non-LTO and optimized LTO builds. All 92 ROM-free regression executables passed; primary/PAL/FDS registers are cumulative. See [verification history](VERIFICATION_HISTORY.md) for current test coverage.
- Linux x86-64 source and executable packages, checksum manifest and guarded release workflow. No proprietary ROMs or firmware bundled.

## v1.3

- Desktop interface refresh, system fonts, light/dark themes, unified preferences and controller configuration.
- Centralized default runtime storage and Game Genie firmware import.
- Improved PAL raster diagnostics and retained CPU/PPU/mapper performance optimizations.

## v1.2.3.1

- CPU decode, mapper indexing, PPU/composite and rewind optimizations; optional NTSC composite output and automatic MMC3 IRQ profiles.

## v1.2.3

- Expanded compatibility screening, cartridge metadata and mapper support. Historical startup baseline: 9,497/10,783.

## v1.2.2.1

- Experimental Dendy timing, expanded mapper and peripheral verification, legacy cartridge geometry corrections.

## v1.2.2

- Further mapper, timing and cartridge corrections.

## v1.2.1

- NSF/NSFe expansion audio, Family BASIC, Data Recorder and controller peripheral support.

## v1.2

- Experimental PAL timing and expanded diagnostic coverage.

## v1.1.1

- Linux desktop and compatibility improvements.

## v1.1 — 2026-12-03

- AccuracyCoin 147/147 reference result.

Earlier detailed release records are available through the project's published release history.
