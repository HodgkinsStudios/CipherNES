# CipherNES release notes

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
