<a id="cp160--whole-cartridge-graphics-recovery-and-verified-missing-data"></a>
# Whole-cartridge graphics recovery and verified missing data

Base: verified CP159 source SHA-256 `bf004b45c74b34a6922a04d11a1612cede4048cbac8e0d2900c57324af40d1b4` plus the verified production v0.3.4 source commit `53d6b9eace31bdca95c66eda672540e2c2d09d27`. All 655 published Git blob identities were reconstructed from the archive and release changes; prior release was not modified. This is a local development checkpoint with version 0.3.4, core API 24 and state format 28. No public repository update.

## Six graphics fixes

- Dr. Mario (PC10) [b1]: mispositioned PlayChoice instruction bank; select all nine stored 8 KiB banks in the exact passing original's order. Original instruction bank retained as a trailer; no program or graphics bytes substituted.
- Super Xevious (VS) [b1] and [b2]: swapped 64 KiB PRG chip groups plus wrong header mapper; select original 16 KiB banks in verified socket order and use the established Namco 206 protection/VS cabinet profile. [b2] maps to the exact passing reference; [b1] retains two original different PRG bytes, and receives the independently validated identical board profile. Both completed 900-frame cabinet coin/start/control runs.
- Vegas Connection [b2] and [b3]: one duplicated 16 KiB PRG bank omitted from 15-bank archive; the selected existing bank exactly matches the 16-bank passing original. Verified board header restores CIRAM configuration.
- Gorilla Man [b1]: four duplicated 16 KiB PRG banks omitted; original distinct banks restored to the passing 32-bank layout and correct header configuration in memory. No missing unique data supplied.

All six exact original SHA-256/header/size matches auto-configure in the core; all distinct original banks preserved. Five normalized full files equal their chosen reference bytes exactly, one differs in two retained source bytes. All 52 resulting native reference frame hashes match (four 1200-frame home runs sampled eight times; two 900-frame cabinet runs sampled ten times). All original-image loader mutation checks and six old incompatible cartridge-state rejection/new state roundtrip checks pass.

## Sixteen independently verified original damage cases

The [damage evidence](CP160_DAMAGE_EVIDENCE.csv) records exact original/reference SHA-256, missing-byte or distinct-bank counts, and structural proof per identity. Examples: Balloon Fight and Anticipation have their PRG bytes duplicated over missing CHR; two Hydlide Special originals have an exact 512-byte zeroed PRG block (452 nonzero bytes lost); Dr. Mario [b2] and [b3] have the PlayChoice instruction bank in place of the missing fourth game CHR bank; the two Back to the Future variants omit three unique 8 KiB CHR banks; Super Fighter Demo omits 8 KiB; Devil Man omits 64 KiB; Digital Devil [hM04][b3] repeats two 1 KiB CHR banks four times while 126 distinct reference CHR banks are absent. The Tsuppari image contains an inserted two-byte CHR prefix with two nonzero tail bytes absent. Championship Bowling, R.C. Pro-Am and Sky Kid have demonstrably incomplete distinct CHR bank sets. No invented data, inferred filename-only damage or damaged-original repair. Each reference was freshly replayed and visually inspected alongside corresponding corrupted originals.

## Verification

All 77 previously GRAPHICS_FAIL original SHA-256 identities matched and 600-frame isolated replays completed. All 462 baseline frame hashes exactly equal CP159. All 198 post-change control frame hashes match (33 original/reference/unresolved controls). The assertions-enabled ROM-free suite completed 103/103; updated profile test independently rerun with six exact originals and mutations. Fresh AccuracyCoin ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`, 6000-frame final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` is the existing verified 147/147 result. Local Linux non-LTO build completed; no full-game certification, full collection rerun or physical GUI acceptance.

Results: **9,811 PASS, 55 GRAPHICS_FAIL, 115 LOAD_FAIL, 628 INCONCLUSIVE, 174 BAD_ROM**, total 10,783. 90.99% overall; 92.48% excluding proven damaged. 798 active unresolved. 22 of the initial 77 graphics failures resolved. Remaining 55 require further investigation; priority unlabelled genuine hardware/board failures, FDS conversions, FFE boards, and byte-evidence-led original damage comparisons.

[Verdict changes](PROBLEM_SWEEP_CP160.csv) · [Original replay records](CP160_GRAPHICS_REPLAY.csv) · [Baseline hashes](CP160_GRAPHICS_FRAME_HASHES.csv) · [Bank layouts](CP160_PROFILE_EVIDENCE.csv) · [Reference replay hashes](CP160_PROFILE_REPLAY_HASHES.csv) · [Original damage proofs](CP160_DAMAGE_EVIDENCE.csv) · [Damage replay hashes](CP160_DAMAGE_REPLAY_HASHES.csv) · [Unchanged controls](CP160_CONTROL_FRAME_HASHES.csv) · [ROM-free regressions](CP160_REGRESSION_RESULTS.csv).
