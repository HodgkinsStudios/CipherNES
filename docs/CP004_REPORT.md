# CipherNES v1.2.2 CP004 — VS Sunsoft-3 and targeted startup verification

## Restoration and scope

All four CP003 checkpoint SHA-256 entries verified locally before extracting the CP003 source into a new directory. No older source merged and no GitHub operations performed. Mapper 5, 6 and 17 archives downloaded from private ROMDump (79, 108 and 53 extracted files respectively). Previously retrieved mapper 1/4/67/68 archives reused. All primary target identities checked by SHA-256 before executing; no ROM bytes modified or included in the checkpoint.

## Hardware implementation and validation

- Mapper 67 single-system VS profile now selects motherboard fixed four-screen VRAM, VS idle input port bits and explicitly declared supported RGB model; ordinary home-console Sunsoft-3 retains mapper-controlled mirroring. Legacy mapper 99 behavior retained.
- Legacy VS Platoon base and alternate stored images qualified by file length, declared PRG/CHR geometry, original mapper and exact full-image CRC32 (0x0fd24b59 and 0xab4f66e2). Existing Sunsoft-3 mapper 67 and RP2C04-0001 are selected, rather than header-indicated 68 or 1. No execution-dependent logic, ROM patches, or game-code bypass. Bad-labelled variant not remapped; no unsupported assumption about its payload.
- VS Platoon alternate M0001-001960 changes GRAPHICS_FAIL to PASS, with recognizable title and CREDIT 00, matching corrected base M0068-000015 title exactly at frame 600: SHA-256 `908f6045bd5988ccd324c56310e9da19b35e20047ac9e3fa0fa91973d48a06e6`. CP003 alternate visibly corrupted; original base already counted PASS but now corrected to the documented hardware and clean title. Fantasy Zone II and Mito Koumon home-console controls have exact matching sampled frames; excluded bad-labelled VS Platoon control also unchanged.
- The new `vs_sunsoft3_board_test.cpp` verifies NES2 metadata isolation (including rejecting dual profile selection), fixed four-screen overriding mapper writes, home console mirroring, no dedicated RAM by default, idle input port and save-state roundtrip. Prior incompatible mapper-identity states for the two corrected legacy images cannot be restored; no state-format/ABI bump. The current mapper 67 VS profile does not implement optional dedicated shared RAM, explicit RAM cases, coin/service/DIP, dual CPU, watchdog or full protection behavior. No GUI/physical hardware/gameplay certification.
- Clean non-LTO Linux build and 52/52 internal ROM-free regression executables succeeded. Final-build 6000-frame AccuracyCoin exact reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147). External diagnostic register unchanged.

## Targeted retest evidence

86 primary CP003 runs at 1200 frames (21 MMC5, 22 FFE6, 21 FFE17, five MMC1 including corrected NTSC PaladinKnights translation, 15 MMC3 graphics failures, two mapper 68). Candidate: alternate VS Platoon at 1200, four controls at 600 frames on both cores. Final clean CP004 build: 26 selected confirmations at 1200, 13 long follow-ups at 2400 and 60 additional primary MMC3 inconclusive at 1200. 146 distinct primary unresolved images and four controls; 194 startup executions. AccuracyCoin separate. The MMC3 additional selection prioritizes CP003 frame-600 nonuniformity as a triage heuristic, not a verdict. Explicit PAL for region-labelled (E) candidates in this additional selection, otherwise NTSC; no PAL acceptance claim beyond selected title milestones. One existing truncated MMC5 load failure reproduced; no padding. Unclear demos, intros, corrupt conversion variants, missing prerequisites (e.g. Nantettatte Baseball expansion cartridge), and unreviewed output retain previous verdicts. Visual review performed locally; no commercial framebuffer files stored in checkpoint.

58 primary promotions: 1 MMC1 archive (remapped VS Platoon), 29 MMC3, 8 MMC5, 13 FFE6, 7 FFE17. One demonstrated core-caused fix; other promotions are startup verification gains, not proof of new hardware fixes. 25/26 directly comparable promoted milestones match CP003 byte-for-byte (the exception is VS Platoon). Doki! Doki! Yuuenchi FFE17 also changes GRAPHICS_FAIL to PASS based on later clean title; no change to FFE implementation. 56 previous inconclusive promoted. Excluded register unchanged. Exact milestone frames and hashes in `CP004_STARTUP_RETESTS.csv`; remaining rows in `CP004_UNRESOLVED.csv` (archived privately).

| Primary verdict | CP003 | CP004 |
|---|---:|---:|
| PASS | 5175 | 5233 |
| GRAPHICS_FAIL | 52 | 50 |
| LOAD_FAIL | 18 | 18 |
| INCONCLUSIVE | 608 | 552 |

89.41% startup compatibility (5233/5853); 620 primary unresolved, 1447 excluded unresolved, 2067 total. 1979 remaining unresolved not retested this pass. Since v1.2.2 initial baseline, +155 primary PASS. No full commercial resweep or external diagnostic resweep.

## Next

Remaining primary clusters: MMC3 228, NROM 119, MMC1 53, MMC5 13, FFE6 9, FFE17 14, VS mapper99 15. Continue remaining MMC3 candidates and confirmed graphics failures. MMC5 long opening sequences may need further time or controlled input (avoid mistaking an intro for a title). Investigate FFE6/8 writable PRG DRAM and write-protect semantics, 1M/2M mode/trainer behavior; currently mapper 6/8 ignores PRG writes while unprotected, unlike mapper 17's writable DRAM model. Do not make speculative global overrides. FFE source documentation: https://www.nesdev.org/wiki/INES_Mapper_006 and https://www.nesdev.org/wiki/INES_Mapper_017 . VS/Sunsoft documentation: https://www.nesdev.org/wiki/INES_Mapper_067 ; https://www.nesdev.org/wiki/Vs._System ; https://www.nesdev.org/wiki/PPU_palettes .
