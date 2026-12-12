# CP074 — v1.2.3.1 release preparation

Continued strictly from CP073 (SHA-256 `fbcb5448ab37869faced7b58283f1866c43cc841b338b26753815a9da3ea78aa`). The outer and 763-entry source manifests passed. Production changes are limited to core and desktop version strings; API 20/state 23 unchanged. All diagnostic and commercial verdict registers are preserved. Fresh release checks are recorded below.

## Fresh local verification

- Clean portable GCC 14.2.0 LTO and non-LTO builds succeed. Both reproduce the exact 6,000-frame AccuracyCoin reference: 147/147, framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`.
- All 65 assertion-enabled ROM-free regressions pass in separate clean working directories.
- Release LTO build matches CP073 LTO for all 292 primary diagnostic originals (60 frames each) and 16 PAL originals (120 frames each), sampled RGB/composite, audio, clocks and serialized state. These are bounded equivalence checks rather than independent full-length verdict recertification.
- Eight cross-version state restores on four workloads pass in both directions; serialized-state hashes match. Desktop TAS/rewind/save-state branch test passes, as do SDL2 runtime symbol resolution and an Xvfb virtual-desktop ROM preview. No physical controller, display or sound-device certification.
- Five compatibility and accuracy CSV registers are byte-identical to CP073. The 10,783 commercial ROM verdicts remain historical, last updated CP064, and 56 Mapper 1 sample matches from CP073 are inherited. No full commercial sweep or new FDS firmware-backed verification.
- Local source version, UI version, changelog, documentation and manual-only v1.2.3.1 workflow synchronized. Historical release entries retained; no GitHub changes, tag creation or remote CI execution.

## Release scope

Primary diagnostic register: 237 PASS / 4 FAIL / 51 UNVERIFIED; 98.34% of 241 scored on intended supported profiles. PAL: 11 PASS / 1 FAIL / 4 UNVERIFIED. FDS: 2 PASS (inherited, external BIOS prerequisite). Startup register: 9,525 PASS / 116 GRAPHICS_FAIL / 191 LOAD_FAIL / 81 BAD_ROM / 870 INCONCLUSIVE (10,783 total). No new compatibility or accuracy promotions. No performance gain claimed from this version-only core/frontend update. Local Linux binaries require compatible system libraries; Ubuntu 24.04 GitHub CI will produce distribution artifacts only after authorization.

Evidence: [regressions](CP074_REGRESSIONS.csv), [LTO diagnostic comparisons](CP074_LTO_DIAGNOSTICS.csv), [PAL comparisons](CP074_LTO_PAL.csv), [cross-version state tests](CP074_STATE_CROSS.csv), [LTO AccuracyCoin](CP074_LTO_ACCURACYCOIN.log), [non-LTO AccuracyCoin](CP074_ACCURACYCOIN.log), [TAS](CP074_TAS.log).
