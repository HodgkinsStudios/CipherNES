# CP069 — exact-hash automatic MMC3 IRQ selection

Parent CP068 checkpoint SHA-256 `37e44fcf36f05810b2106597e39c10037fc096a71c518be6d0c0aa2a6bb16401` matches previous independently verified Drive receipt. Outer and inner manifests verified. v1.2.3/API20/state23 unchanged. No GitHub changes.

## Implementation

The core consults `Mappers/LegacyMmc3IrqProfiles.h` only on legacy iNES mapper 4, using full-file SHA-256 (including original header) and exact size. Seeded solely with three diagnostic identities 126, 133 and 139, whose intended IRQ behavior was verified in CP068. This is a profile selector, not a ROM patch or execution shortcut; MMC6-named test is IRQ-only and does not imply MMC6 RAM wiring. Explicit NES 2.0 metadata and UNIF normalization retain precedence, MC-ACC remains fixed, unknown hashes use existing default, manual supported overrides remain highest priority. No commercial ROM profile guesses; add new identities only with independent board or diagnostic evidence. Full-file hashes deliberately exclude header-altered copies. No per-frame hashing. No new UI selector or state serialization; restore states/TAS with same manual settings, and consider the change in default for the three recognized images when restoring old states.

## Verification

Incremental non-LTO Linux build: verified unchanged CP068 core sources before reusing existing CP068 objects, rebuilt cartridge TU and relinked executable with frontend sources. Recompiled and ran 63 assertion-enabled internal regressions. 30 diagnostic profile executions covering 18 originals, all auto framebuffers exactly match previous visually/protocol-verified intended-profile runs. Six opposite-profile controls reproduce CP068 expected results (three known alternate and three known standard). Extra integration checks using original paths, renamed and memory loads, warm/cold reset, opposite manual override, one-byte mutation and NES 2.0 standard/alternate metadata pass on all three identities. Headless standalone and ZIP CRC32 BB63465D match, forced sharp 646D4D8A reproduces historical failure; all three state roundtrips pass. AccuracyCoin fresh 6000-frame reference hash `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147). No new GUI interaction run or full commercial sweep; no physical board certification. Initial diagnostic probe link attempt duplicated the core TU; corrected build excludes that object for probe only, final runs all succeed.

## Counts

233 PASS / 4 FAIL / 55 UNVERIFIED unchanged (292 originals). Automatic IRQ and RGB output now 231/237 scored, historical forced-standard IRQ/RGB 228/237, intended including composite 233/237. Counts are targeted fresh tests plus inherited results, not a full resweep or a physical hardware accuracy percentage. PAL/FDS/commercial status unchanged and inherited. Remaining known NTSC fails: Mapper 28, LINUS.NSF, NEStress, Stars SE. No copyrighted ROM payloads included.
