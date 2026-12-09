# CipherNES CP010 — local post-release development

Restored CP009 source SHA-256 47e89297f7e671d8b51071e06111ff84b20205fa2c81a3d2444f4e591a60f552; eight available checksummed files match; five prior logs unavailable locally. No GitHub changes. Version retained 1.2.2.

## Implementation

Mapper34 explicit NES 2.0 optional PRG RAM, sub-aperture mirroring, absent RAM open bus and independent NINA register writes. Single-chip volatile or nonvolatile RAM up to 8 KiB; reject mixed/oversize declarations. Original ambiguous iNES RAM decode retained. Oversize BNROM images over 128 KiB retain all eight latch bits; widened 32 KiB bank count prevents 8 MiB wrap. Standard two-bit latch and existing bus-conflict policy retained. Existing mapper serialization format unchanged; configured PRG RAM restored on load. References: https://www.nesdev.org/wiki/NES_2.0_submappers and https://www.nesdev.org/wiki/Oversize . No physical board or battery-file migration certification.

## Verification

Clean baseline and intermediate Linux builds; final candidate rebuilt Mapper034.cpp and relinked with unchanged fresh objects. Final 54/54 ROM-free test executables pass (new mapper34 test: eight RAM geometries, 1,280 latch values, state roundtrips). Final and RAM-only 6,000-frame AccuracyCoin match exact reference 5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1 (147/147). No other external diagnostic tests performed; existing 310 verdicts unchanged.

20 paired CP009/CP010 RAM-only mapper34 images, all 400 sampled hashes matched; three final oversize tests: 3-D Battles of World Runner conversion (M0034-000001) clean title at 180 and initial stage at 600, previous blank; Darkseed and Titanic 1812 unchanged. 28 additional non-mapper34 images completed on RAM-only candidate (final change isolated to Mapper034); 14 Mega Man 4/5/6 translation passes, verification gains. Total 71 completed commercial runs, 48 distinct, zero execution errors; 22 planned additional runs not completed, retained verdicts. Input repeated Start every 180 frames, explicit PAL for E entries. No raw commercial frames or ROMs included.

Primary 5346 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 439 INCONCLUSIVE = 5853 (91.34%); 507 unresolved. Excluded unchanged 1447 unresolved. 15 new PASS: one hardware-caused fix and 14 verification gains. Hiryuu no Ken two variants show suspicious incomplete graphics; no new verdict without reference. Kabuki and King's Quest intros remain unresolved; longer or different input required. MMC3 converted graphics investigation remains outstanding. No GUI acceptance or gameplay certification.
