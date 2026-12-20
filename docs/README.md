# CipherNES documentation

Current v0.3.7 notes: [accuracy](ACCURACY.md), [startup compatibility](COMPATIBILITY.md), [release notes](CHANGELOG.md), [sprite fetching](DIAG011_SPRITE_ADDRESS_SOURCE.md), [OAM behavior](DIAG012_OAM_PRERENDER.md), and [tint timing](DIAG013_PPU_TINT_EDGES.md).

**Version 0.3.6** · [Project home](../README.md) · [Downloads](https://github.com/HodgkinsStudios/CipherNES/releases)

| Guide | Contents |
|---|---|
| [User guide](USER_GUIDE.md) | Controls, preferences, peripherals and data storage |
| [Karaoke Studio](KARAOKE_STUDIO.md) | Mapper 188 input and CHR RAM verification |
| [Conversion support](CONVERSION_SUPPORT.md) | FDS cartridge boards and legacy conversion diagnostics |
| [Build guide](BUILDING.md) | Linux builds, dependencies and release automation |
| [Release notes](CHANGELOG.md) | Changes by version |
| [Game Genie](GAME_GENIE.md) | Firmware import and cheats |
| [Architecture](ARCHITECTURE.md) | Core and cartridge implementation |
| [Accuracy](ACCURACY.md) | Hardware diagnostics and reproduction |
| [Compatibility](COMPATIBILITY.md) | All 10,783 original identities and methodology |
| [Unresolved ROMs](PROBLEM_ROMS.md) | 672 active unresolved and 215 proven defective |
| [Dump quality](DUMP_QUALITY.md) | Independent filename labels and verdicts |
| [Verification history](VERIFICATION_HISTORY.md) | Release evidence and scope |
| [Vs. DualSystem API](VS_DUAL_API.md) | Combined and split loading, paired state, cabinet I/O |
| [Vs. input](VS_DUAL_INPUT.md) | Four-port remapping |
| [Vs. timeline](VS_DUAL_TIMELINE.md) | Paired rewind and movies |
| [FFE hardware](FFE_PLAY_MODE_COMPLETENESS.md) | Converted-ROM implementation and limits |
| [Peripheral acceptance](PERIPHERAL_ACCEPTANCE.md) | Scoped manual tests |
| [Manual test checklist](MANUAL_TEST_CHECKLIST.md) | Acceptance procedure |

## Data registers

[ROM status](ROM_STATUS.csv) · [Problem ROMs](ROM_PROBLEMS.csv) · [Complete startup resweep](STARTUP_RESWEEP.csv) · [Historical changed verdicts](STARTUP_VERDICT_CHANGES.csv) · [CP122 conversion verdicts](CONVERSION_VERDICT_CHANGES_CP122.csv) · [Historical inconclusive snapshot](INCONCLUSIVE_ROMS.csv)

[Primary diagnostics](TEST_ROM_RESULTS.csv) · [PAL diagnostics](PAL_TEST_ROM_RESULTS.csv) · [FDS diagnostics](FDS_TEST_ROM_RESULTS.csv) · [Game Genie firmware identities](GAME_GENIE_FIRMWARE.csv)

[CP125 multicart/GxROM investigation](PROBLEM_SWEEP_CP125.md) · [CP125 problem ledger](PROBLEM_SWEEP_CP125.csv)

[CP126 investigation](PROBLEM_SWEEP_CP126.md) · [CP126 problem ledger](PROBLEM_SWEEP_CP126.csv)

[CP127 investigation](PROBLEM_SWEEP_CP127.md) · [CP127 replay ledger](PROBLEM_SWEEP_CP127.csv)


[CP128 investigation](PROBLEM_SWEEP_CP128.md) · [CP128 replay ledger](PROBLEM_SWEEP_CP128.csv)

[CP129 investigation](PROBLEM_SWEEP_CP129.md) · [CP129 replay ledger](PROBLEM_SWEEP_CP129.csv) · [CP129 frame hashes](CP129_REPLAY_EVIDENCE.csv)

[CP131 investigation](PROBLEM_SWEEP_CP131.md) · [CP131 replay evidence](CP131_REPLAY_EVIDENCE.csv) · [CP131 verdict](PROBLEM_SWEEP_CP131.csv)

[CP132 investigation](PROBLEM_SWEEP_CP132.md) · [CP132 replay evidence](CP132_REPLAY_EVIDENCE.csv) · [CP132 verdict](PROBLEM_SWEEP_CP132.csv)

[CP133 loader diagnostics](LOAD_DIAGNOSTICS_CP133.md) · [Original loader replay](CP133_LOADER_REPLAY.csv)

[CP134 investigation](PROBLEM_SWEEP_CP134.md) · [CP134 framebuffer evidence](CP134_REPLAY_EVIDENCE.csv)

[CP135 investigation](PROBLEM_SWEEP_CP135.md) · [CP135 framebuffer evidence](CP135_REPLAY_EVIDENCE.csv)

[CP136 investigation](PROBLEM_SWEEP_CP136.md) · [CP136 framebuffer evidence](CP136_REPLAY_EVIDENCE.csv)

[CP137 investigation](PROBLEM_SWEEP_CP137.md) · [CP137 framebuffer evidence](CP137_REPLAY_EVIDENCE.csv)

[CP138 investigation](PROBLEM_SWEEP_CP138.md) · [CP138 framebuffer evidence](CP138_REPLAY_EVIDENCE.csv)

[CP139 investigation](PROBLEM_SWEEP_CP139.md) · [CP139 framebuffer evidence](CP139_REPLAY_EVIDENCE.csv)

[CP140 investigation](PROBLEM_SWEEP_CP140.md) · [CP140 framebuffer evidence](CP140_REPLAY_EVIDENCE.csv)

[CP141 investigation](PROBLEM_SWEEP_CP141.md) · [CP141 framebuffer evidence](CP141_REPLAY_EVIDENCE.csv)

[CP142 investigation](PROBLEM_SWEEP_CP142.md) · [CP142 framebuffer evidence](CP142_REPLAY_EVIDENCE.csv)

[CP143 investigation](PROBLEM_SWEEP_CP143.md) · [CP143 framebuffer evidence](CP143_REPLAY_EVIDENCE.csv)

[CP144 investigation](PROBLEM_SWEEP_CP144.md) · [CP144 framebuffer evidence](CP144_REPLAY_EVIDENCE.csv)

[CP145 investigation](PROBLEM_SWEEP_CP145.md) · [CP145 framebuffer evidence](CP145_REPLAY_EVIDENCE.csv)

[CP146 investigation](PROBLEM_SWEEP_CP146.md) · [CP146 framebuffer evidence](CP146_REPLAY_EVIDENCE.csv)

[CP147 investigation](PROBLEM_SWEEP_CP147.md) · [CP147 framebuffer evidence](CP147_REPLAY_EVIDENCE.csv)

[CP147 current load-failure audit](CP147_LOAD_FAIL_AUDIT.csv) · [CP147 confirmed damage evidence](CP147_DAMAGE_EVIDENCE.csv) · [CP147 verdict changes](PROBLEM_SWEEP_CP147.csv)

[CP149 version-only verification](VERIFICATION_HISTORY.md#cp149--v033-release-candidate) · [CP148 release verification](VERIFICATION_HISTORY.md#cp148--release-preparation) · [Fresh ROM-free regression ledger](CP148_REGRESSION_RESULTS.csv)

[CP153 passive sweep batch 1](INCONCLUSIVE_SWEEP_CP153.md) · [CP154 passive sweep batch 2](INCONCLUSIVE_SWEEP_CP154.md) · [CP154 per-ROM ledger](INCONCLUSIVE_SWEEP_CP154.csv)

[CP155 partial full-list sweep](INCONCLUSIVE_SWEEP_CP155.md) · [CP155 per-ROM ledger](INCONCLUSIVE_SWEEP_CP155.csv) · [CP155 full target manifest](CP155_PASSIVE_TARGETS.csv)

[CP156 continued passive sweep](INCONCLUSIVE_SWEEP_CP156.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP156.csv) · [Target manifest](CP156_PASSIVE_TARGETS.csv)

[CP157 continued passive sweep](INCONCLUSIVE_SWEEP_CP157.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP157.csv) · [Target manifest](CP157_PASSIVE_TARGETS.csv)

[CP158 continued passive sweep](INCONCLUSIVE_SWEEP_CP158.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP158.csv) · [Target manifest](CP158_PASSIVE_TARGETS.csv)

[CP159 graphics recovery](PROBLEM_SWEEP_CP159.md) · [Original verdict changes](PROBLEM_SWEEP_CP159.csv) · [Full graphics replay](CP159_GRAPHICS_REPLAY.csv)

[CP160 graphics recovery](PROBLEM_SWEEP_CP160.md) · [Verdict changes](PROBLEM_SWEEP_CP160.csv)

[CP161 graphics recovery](PROBLEM_SWEEP_CP161.md) · [Verdict changes](PROBLEM_SWEEP_CP161.csv)

[CP162 graphics recovery](PROBLEM_SWEEP_CP162.md) · [Verdict changes](PROBLEM_SWEEP_CP162.csv)

[CP163 inconclusive recovery](PROBLEM_SWEEP_CP163.md) · [Verdict changes](PROBLEM_SWEEP_CP163.csv)

[CP164 inconclusive recovery](PROBLEM_SWEEP_CP164.md) · [Verdict changes](PROBLEM_SWEEP_CP164.csv)
