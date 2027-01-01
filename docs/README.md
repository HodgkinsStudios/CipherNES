# CipherNES documentation

[User Interface Guide](UI_GUIDE.md) · [UI documentation maintenance](UI_DOCUMENTATION_MAINTENANCE.md)

**Version 0.4.1 (source)** · [Project home](../README.md) · [Downloads](https://github.com/HodgkinsStudios/CipherNES/releases)

| Guide | Contents |
|---|---|
| [User guide](USER_GUIDE.md) | Controls, preferences, peripherals and data storage |
| [Cipher design system](CIPHER_DESIGN_SYSTEM.md) | Official shared colour tokens and interface guidelines |
| [Desktop workspace](UI_OVERHAUL_PROGRESS.md) | Desktop interface, feature scope and release qualification |
| [Video enhancements](VIDEO_ENHANCEMENTS.md) | Custom RGB palettes, optional sprite-limit removal and native-output boundaries |
| [Virtual cartridge replacement](VIRTUAL_CARTRIDGE.md) | Advanced RAM-resident diagnostic sessions and state/movie restrictions |
| [Home-console controller I/O](CONTROLLER_HARDWARE.md) | NES-001, NES-101, HVC-001, Four Score, Famicom microphone and state/movie boundaries |
| [TAS Studio](TAS_STUDIO.md) | Timeline editing, recording, playback, seeking, isolated saves and keyboard shortcuts |
| [Native movie format](TAS_FORMAT.md) | CNTAS/CNMOV version 1, execution metadata and migration |
| [Studio validation](TAS_STUDIO_VALIDATION.md) | Acceptance results, synchronization and limits |
| [TAS movie playback](TAS_PLAYBACK.md) | CI, FM2 and BK2 input replay, FM2 synchronization, controls and restrictions |
| [Extended input](EXTENDED_INPUT.md) | Controller and mouse types, host settings, and device limitations |
| [Karaoke Studio](KARAOKE_STUDIO.md) | Mapper 188 input and CHR RAM verification |
| [Conversion support](CONVERSION_SUPPORT.md) | FDS cartridge boards and legacy conversion diagnostics |
| [Build guide](BUILDING.md) | Linux builds, dependencies and release automation |
| [Release notes](CHANGELOG.md) | Changes by version |
| [Game Genie](GAME_GENIE.md) | Firmware import and cheats |
| [Architecture](ARCHITECTURE.md) | Core and cartridge implementation |
| [Accuracy](ACCURACY.md) | Hardware diagnostics and reproduction |
| [Extended diagnostic baseline](NEW_TEST_BASELINE.md) | Immutable initial file, subtest and configuration observations |
| [NTSC clock alignment](NTSC_CLOCK_ALIGNMENT.md) | Optional cold measured positions, strict fallback guards and reference API |
| [Measured phase register](NEW_TEST_PHASE_RESULTS.csv) | 1,106 exact authored phase cases |
| [Original hardware variants](NEW_TEST_REVISION_RESULTS.csv) | Actual 20 revision-specific runs and deferred cases |
| [Deferred physical scope](NEW_TEST_DEFERRED_SCOPE.csv) | Exact acoustic, alternate-revision and geometry criteria |
| [Current extended diagnostic results](NEW_TEST_PROGRESS.md) | Targeted v0.4.1 fixes, actual results and remaining hardware/measurement scope |
| [Current filename/hash register](NEW_TEST_CURRENT_FILES.csv) | Exact 145 baseline configurations plus six separately qualified hardware configurations |
| [Compatibility](COMPATIBILITY.md) | All 15,903 unique identities, including 7 currently unverified, and methodology |
| [Remaining startup cases](REMAINING_STARTUP.md) | 149 unresolved (33 historical, 116 expanded sweep); 641 proven defective; 162 hardware-incompatible |
| [Dump quality](DUMP_QUALITY.md) | Independent filename labels and verdicts |
| [Verification history](VERIFICATION_HISTORY.md) | Release evidence and scope |
| [Vs. DualSystem API](VS_DUAL_API.md) | Combined and split loading, paired state, cabinet I/O |
| [Vs. input](VS_DUAL_INPUT.md) | Four-port remapping |
| [Vs. timeline](VS_DUAL_TIMELINE.md) | Paired rewind and movies |
| [FFE hardware](FFE_PLAY_MODE_COMPLETENESS.md) | Converted-ROM implementation and limits |
| [Peripheral acceptance](PERIPHERAL_ACCEPTANCE.md) | Scoped manual tests |
| [Manual test checklist](MANUAL_TEST_CHECKLIST.md) | Acceptance procedure |

[v0.4.1 follow-up results](COMPATIBILITY_FOLLOWUP_RESULTS.csv) · [147 exact compatibility profiles](COMPATIBILITY_PROFILES.csv) · [Specialized hardware](SPECIALIZED_HARDWARE_ROADMAP.md) · [Conditional startup](CONDITIONAL_STARTUP_EVIDENCE.md) · [Current unresolved investigation](REMAINING_REMEDIATION_EVIDENCE.csv)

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

[STARTUP020 commercial workline reconciliation](PROBLEM_SWEEP_STARTUP020.md)

[STARTUP021 exact-original evidence](PROBLEM_SWEEP_STARTUP021.md)

[STARTUP022 exact-original evidence](PROBLEM_SWEEP_STARTUP022.md)

[STARTUP023 exact-original evidence](PROBLEM_SWEEP_STARTUP023.md)

Separate diagnostic development records are not part of this commercial compatibility baseline; their test counts do not describe this branch.

[STARTUP024 exact-original evidence](PROBLEM_SWEEP_STARTUP024.md)

[STARTUP025 exact-original evidence](PROBLEM_SWEEP_STARTUP025.md)

[STARTUP026 exact-original evidence](PROBLEM_SWEEP_STARTUP026.md)

[STARTUP027 exact-original evidence](PROBLEM_SWEEP_STARTUP027.md)

[STARTUP028 exact-original evidence](PROBLEM_SWEEP_STARTUP028.md)

[STARTUP029 exact-original evidence](PROBLEM_SWEEP_STARTUP029.md)

[STARTUP030 exact-original evidence](PROBLEM_SWEEP_STARTUP030.md)

[STARTUP031 exact-original evidence](PROBLEM_SWEEP_STARTUP031.md)

[STARTUP032 exact-original evidence](PROBLEM_SWEEP_STARTUP032.md)

[STARTUP033 exact-original evidence](PROBLEM_SWEEP_STARTUP033.md)

[STARTUP034 exact-original evidence](PROBLEM_SWEEP_STARTUP034.md)

[STARTUP035 exact-original evidence](PROBLEM_SWEEP_STARTUP035.md)

[STARTUP036 exact-original evidence](PROBLEM_SWEEP_STARTUP036.md)

[STARTUP037 exact-original evidence](PROBLEM_SWEEP_STARTUP037.md)

[STARTUP038 exact-original evidence](PROBLEM_SWEEP_STARTUP038.md)

[STARTUP039 exact-original evidence](PROBLEM_SWEEP_STARTUP039.md)

[STARTUP040 exact-original evidence](PROBLEM_SWEEP_STARTUP040.md)

[STARTUP041 exact-original evidence](PROBLEM_SWEEP_STARTUP041.md)

[STARTUP042 exact-original evidence](PROBLEM_SWEEP_STARTUP042.md)

[STARTUP043 exact-original evidence](PROBLEM_SWEEP_STARTUP043.md)

[STARTUP044 exact-original evidence](PROBLEM_SWEEP_STARTUP044.md)

[STARTUP045 exact-original evidence](PROBLEM_SWEEP_STARTUP045.md)

[STARTUP046 exact-original evidence](PROBLEM_SWEEP_STARTUP046.md)

[STARTUP047 exact-original evidence](PROBLEM_SWEEP_STARTUP047.md)

[STARTUP048 exact-original evidence](PROBLEM_SWEEP_STARTUP048.md)

[STARTUP049 exact-original evidence](PROBLEM_SWEEP_STARTUP049.md)

[STARTUP050 exact-original evidence](PROBLEM_SWEEP_STARTUP050.md)

[STARTUP051 exact-original evidence](PROBLEM_SWEEP_STARTUP051.md)

[STARTUP052 exact-original evidence](PROBLEM_SWEEP_STARTUP052.md)

[STARTUP053 exact-original evidence](PROBLEM_SWEEP_STARTUP053.md)

[STARTUP054 exact-original evidence](PROBLEM_SWEEP_STARTUP054.md)

[STARTUP055 exact-original evidence](PROBLEM_SWEEP_STARTUP055.md)

[STARTUP056 exact-original evidence](PROBLEM_SWEEP_STARTUP056.md)

[STARTUP057 exact-original evidence](PROBLEM_SWEEP_STARTUP057.md)

[STARTUP058 exact-original evidence](PROBLEM_SWEEP_STARTUP058.md)

[STARTUP059 exact-original evidence](PROBLEM_SWEEP_STARTUP059.md)

[STARTUP060 exact-original evidence](PROBLEM_SWEEP_STARTUP060.md)

[STARTUP061 exact-original evidence](PROBLEM_SWEEP_STARTUP061.md)

[STARTUP062 exact-original evidence](PROBLEM_SWEEP_STARTUP062.md)

[STARTUP063 exact-original evidence](PROBLEM_SWEEP_STARTUP063.md)

[STARTUP064 exact-original evidence](PROBLEM_SWEEP_STARTUP064.md)

### Specialized hardware dependencies

Demo Boy II [p1] is verified original kiosk firmware, not a defective ROM. See the [device deferral register](COMMERCIAL_DEVICE_DEFERRALS.csv): the external Game Boy display link is not a regular NES cartridge component and is outside the active sweep. The matching external device and media remain unavailable for verification.

[STARTUP065 exact-original evidence](PROBLEM_SWEEP_STARTUP065.md)

[STARTUP066 exact-original evidence](PROBLEM_SWEEP_STARTUP066.md)

[STARTUP067 exact-original evidence](PROBLEM_SWEEP_STARTUP067.md)

[STARTUP068 exact-original evidence](PROBLEM_SWEEP_STARTUP068.md)

[STARTUP069 exact-original evidence](PROBLEM_SWEEP_STARTUP069.md)

[STARTUP070 exact-original evidence](PROBLEM_SWEEP_STARTUP070.md)

[STARTUP071 exact-original evidence](PROBLEM_SWEEP_STARTUP071.md)

[STARTUP072 exact-original evidence](PROBLEM_SWEEP_STARTUP072.md)

[STARTUP073 exact-original evidence](PROBLEM_SWEEP_STARTUP073.md)

[STARTUP074 exact-original evidence](PROBLEM_SWEEP_STARTUP074.md)

[STARTUP075 exact-original evidence](PROBLEM_SWEEP_STARTUP075.md)

[STARTUP076 exact-original evidence](PROBLEM_SWEEP_STARTUP076.md)

[STARTUP077 exact-original evidence](PROBLEM_SWEEP_STARTUP077.md)

Historical v0.4.0 baseline hardware-incompatible originals: 18; current v0.4.1 register: 154. These are neither strict startup passes nor damaged dumps. They remain in the overall denominator but are not active emulator failures. See the [per-image hardware evidence and workaround status](HARDWARE_INCOMPATIBLE.csv).

[STARTUP079 exact-original evidence](PROBLEM_SWEEP_STARTUP079.md)

[STARTUP080 exact-original evidence](PROBLEM_SWEEP_STARTUP080.md)

[STARTUP081 exact-original evidence](PROBLEM_SWEEP_STARTUP081.md)

[STARTUP082: Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

[STARTUP083 exact-original evidence](PROBLEM_SWEEP_STARTUP083.md)

[STARTUP084 exact-original evidence](PROBLEM_SWEEP_STARTUP084.md)

[STARTUP085 exact-original evidence](PROBLEM_SWEEP_STARTUP085.md)

[STARTUP086 exact-original evidence](PROBLEM_SWEEP_STARTUP086.md)

[STARTUP087 exact-original evidence](PROBLEM_SWEEP_STARTUP087.md)

[STARTUP088 exact-original evidence](PROBLEM_SWEEP_STARTUP088.md)

[STARTUP089 exact-original evidence](PROBLEM_SWEEP_STARTUP089.md)

[STARTUP090 exact-original evidence](PROBLEM_SWEEP_STARTUP090.md)

[STARTUP091 exact-original evidence](PROBLEM_SWEEP_STARTUP091.md)

[STARTUP094 exact-original evidence](PROBLEM_SWEEP_STARTUP094.md)

[STARTUP095 exact-original evidence](PROBLEM_SWEEP_STARTUP095.md)

[STARTUP096 exact-original evidence](PROBLEM_SWEEP_STARTUP096.md)

[STARTUP097 exact-original evidence](PROBLEM_SWEEP_STARTUP097.md)

[STARTUP098 exact-original evidence](PROBLEM_SWEEP_STARTUP098.md)

[STARTUP099 exact-original evidence](PROBLEM_SWEEP_STARTUP099.md)

[STARTUP100 exact-original evidence](PROBLEM_SWEEP_STARTUP100.md)

[STARTUP101 exact-original evidence](PROBLEM_SWEEP_STARTUP101.md)

[Remaining startup cases and evidence needed](REMAINING_STARTUP.md) · [Exact per-image worklist](REMAINING_STARTUP.csv)

Current release details: [Extended input qualification](EXTENDED_INPUT_QUALIFICATION.md), [normal reset routes](PROBLEM_SWEEP_STARTUP105.md), [deferred devices](PROBLEM_SWEEP_STARTUP106.md), [F003 board correction](PROBLEM_SWEEP_STARTUP107.md).

- [PERF004: native pacing, lossless rewind and compiler optimization](PERFORMANCE_PERF004.md)
- [PERF005: remaining performance review and copyless state capture](PERFORMANCE_PERF005.md)


[CP002 historical qualification](CP002_QUALIFICATION.md).

[CP003 historical qualification](CP003_QUALIFICATION.md).

[CP004 historical qualification](CP004_QUALIFICATION.md).

[CP005 historical qualification](CP005_QUALIFICATION.md).

[CP006 historical qualification](CP006_QUALIFICATION.md).

[CP007 qualification](CP007_QUALIFICATION.md), incorporated into the v0.4.1 TAS source update.
