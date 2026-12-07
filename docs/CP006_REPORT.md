# CipherNES v1.2.2 — CP006 development report

Parent CP005 archive independently verified against all four stored checksums; source SHA-256 `10a1847b19e05263fab8aa065f7972b712287fb674d3626440d898fe2e9aa9b4`. Local development only. No GitHub changes or release publication.

## Hardware implementation
- VS UNROM arcade profile: explicit NES 2.0 single-system mapper 2 and exact identified legacy VS Top Gun image (131088 bytes, stored CRC32 BED1E5B7, SHA-256 e2f2c3573317ad1ad18faf8d24ebc9f14eb7f497a4e1ee446e9bf6bdc170d0bd). Selects RC2C05-04 RGB PPU, fixed four-screen motherboard VRAM, VS idle inputs. UxROM banking retained; unrelated legacy and dual-system images are excluded. Hardware references: NESdev wiki VS System, iNES Mapper 002, NES 2.0 header.
- CP005 stays on TOP GUN / ROM OK through frame 2400. Candidate and clean CP006 reach recognizable INSERT COIN/CREDIT 00 title at frames 2100/2400 with identical candidate/final samples. Two home-console Top Gun controls (U PRG0 and E) match their CP005 600-frame samples exactly.
- New `tests/vs_unrom_board_test.cpp` covers profile isolation, PPU type, four-screen behavior, banking, idle inputs and state. Existing FFE test expanded with soft-reset DRAM/WRAM preservation assertions.

## Compatibility
Mapper 2/16/19/34 archives retrieved and extracted (1076/75/101/36 files respectively). All 62 targeted primary unresolved hashes matched. 94 commercial executions including two known-good controls and follow-ups. 19 new primary passes: mapper 2 +6, mapper 16 +10, mapper 19 +3. One demonstrated hardware fix (VS Top Gun), 18 verification gains (14 directly matching baseline samples, four extended Dragon Ball Z II runs without a comparable baseline milestone). One existing truncated mapper 34 load failure reproduced. See CP006_STARTUP_RETESTS.csv and checkpoint_evidence/cp006_*.jsonl for exact image and frame hashes.

| register | PASS | GRAPHICS_FAIL | LOAD_FAIL | INCONCLUSIVE | total |
|---|---:|---:|---:|---:|---:|
| primary | 5312 | 50 | 18 | 473 | 5853 |
| excluded dump quality | 3483 | 176 | 258 | 1013 | 4930 |

Primary startup compatibility 90.76%; +234 passes from original baseline 5078. 541 primary and 1447 excluded unresolved; 1945 of these were not retested this pass. No gameplay certification implied.

## Accuracy
Clean Linux build succeeded. All 53 ROM-free regression executables pass. AccuracyCoin 147/147 exact 6000-frame reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`; test image SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.

12 additional diagnostic images exercised (candidate cartridge implementation equivalent to final; configured PaddleTest3 probe on clean build). Three MMC3 revision-specific failures reproduced (#3, #3, #2); mapper 28 failure #2 reproduced. NEStress first page 11/11, full failure sequence not independently re-evaluated. PaddleTest3 uses variable $0003; configured disconnection and trigger indications respond correctly, knob samples 82/A0/0A/0A/0A/0A/82/E0 are unstable/nonmonotonic and sometimes outside the displayed range. Historical real-hardware erratic behavior prevents definitive attribution; remains UNVERIFIED. Other visual tests lack independently established criteria. New `tests/accuracy/paddletest3_probe.cpp` reproduces configured sampling. No external diagnostic verdict changes: 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292 NTSC-focused files). 227/237 scored = 95.78%, not overall hardware accuracy. PAL/FDS registers unchanged. See CP006_DIAGNOSTIC_RETESTS.csv, TEST_ROM_RESULTS.csv and ACCURACY.md.

## Documentation and limitations
README, accuracy and compatibility registers, problem worklist, architecture/building/changelog, and diagnostic instructions updated. Preserve exact evidence and exclusions. Remaining VS cabinet controls, security, optional shared RAM and dual-system support incomplete. Old VS Top Gun state semantics under new profile not tested; older incorrect-mapper VS Platoon saves remain incompatible. Datach startup does not certify barcode gameplay. Full diagnostic resweep, GUI/gameplay and physical hardware acceptance remain outstanding. No ROM or BIOS files bundled.
