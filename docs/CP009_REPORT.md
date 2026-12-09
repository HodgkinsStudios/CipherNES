# CipherNES CP009 — local post-release development

Verified CP008 source SHA-256 `fa7a71c3880e29fb17d6a06bd8c75bd28e17786b395d4308448ec3945baa05f2`; seven available checkpoint files matched SHA-256. Five CP008 logs were not mounted, not needed to restore. No GitHub access or changes. Version retained 1.2.2.

## Implementation

Action 53 mapper 28 now accepts explicit NES 2.0 optional single-chip PRG RAM and volatile CHR RAM population, addresses smaller memories by modulo mirroring, and models missing CHR memory as open bus and absent PRG RAM as no decode. Configured memory sizes retained on state restore; serialized mapper registers unchanged. Legacy iNES fallback retained. Explicit dual-chip or oversized PRG RAM declarations are rejected, as are oversized volatile CHR RAM declarations; CHR NVRAM unsupported. Physical board and cross-version real states not verified. References: https://www.nesdev.org/wiki/NES_2.0 and https://www.nesdev.org/wiki/INES_Mapper_028.

## Verification

Clean CP008 core built from all source translation units with g++ C++17 -O2; candidate rebuilt changed mapper/cartridge units and reused identical unchanged objects, then linked desktop executable. 53/53 regression executables pass, including expanded mapper28 test (20 explicit RAM geometry pairs). Fresh 6000-frame AccuracyCoin on both builds exact reference `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, 147/147. test28 exact-hash paired 360-frame output identical to recorded failure #2; external diagnostic totals unchanged. No full external diagnostic resweep.

52 exact-hash unresolved ROMs executed on CP008 for 1800 frames (35 MMC3, 13 mapper 34, 4 NROM), all 15 primary MMC3 graphics failures reproduced. 22 distinct additional MMC3 ROMs executed on CP009 for 1200 frames; four baseline images re-executed on candidate for 360 frames, all 24 overlapping native framebuffer hashes matched. Total 74 distinct commercial ROMs, 78 executions, zero execution errors. Repeated Start every 180 frames, PAL explicitly selected for E entries. 14 new primary startup passes (verification gains, not demonstrated hardware-caused fixes). Exact IDs, hashes, frames, verdicts in startup CSV. Eight catalogued Namco original/conversion pairs have identical ordered CHR payloads, verified by full-ROM SHA-256; this narrows investigation but does not prove the cause of corruption. No raw commercial screenshots or ROMs included.

Current primary: 5331 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 454 INCONCLUSIVE = 5853 (91.08%). 522 primary unresolved; 1447 excluded unresolved, unchanged. Mapper4 162 unresolved. Known remaining issue: long Kabuki/Star Wars/Terminator/King’s Quest intros remain inconclusive, several conversions remain corrupt/blank. No new graphics or load verdicts. GUI, physical peripheral, physical cartridge and full gameplay not tested.
