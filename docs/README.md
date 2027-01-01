# CipherNES documentation

[User Interface Guide](UI_GUIDE.md) · [UI documentation maintenance](UI_DOCUMENTATION_MAINTENANCE.md)

**Current source: v0.4.2 development; published version: v0.4.1 pre-release** · [Project home](../README.md) · [Pre-release packages](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.1)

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
| [Demo Boy II](DEMO_BOY_II.md) · [Workspace](DEMO_BOY_II_WORKSPACE.md) · [Qualification](DEMO_BOY_II_QUALIFICATION.md) | Experimental paired GB capture, firmware, independent library, and validation boundaries |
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

[ROM status](ROM_STATUS.csv) · [Problem ROMs](ROM_PROBLEMS.csv) · [Complete startup resweep](STARTUP_RESWEEP.csv) · [Historical changed verdicts](STARTUP_VERDICT_CHANGES.csv) · [Cartridge conversion verification — conversion verdicts](CONVERSION_VERDICT_CHANGES_CP122.csv) · [Historical inconclusive snapshot](INCONCLUSIVE_ROMS.csv)

[Primary diagnostics](TEST_ROM_RESULTS.csv) · [PAL diagnostics](PAL_TEST_ROM_RESULTS.csv) · [FDS diagnostics](FDS_TEST_ROM_RESULTS.csv) · [Game Genie firmware identities](GAME_GENIE_FIRMWARE.csv)

## Historical verification records

<details>
<summary>Cartridge and board verification, replay ledgers and earlier startup investigations</summary>

[Legacy multicart and GxROM compatibility](PROBLEM_SWEEP_CP125.md) · [Problem ledger](PROBLEM_SWEEP_CP125.csv)

[Legacy mapper 227 collection and Namco conversions](PROBLEM_SWEEP_CP126.md) · [Problem ledger](PROBLEM_SWEEP_CP126.csv)

[Exact payload audit and extended startup verification](PROBLEM_SWEEP_CP127.md) · [Replay ledger](PROBLEM_SWEEP_CP127.csv)

[Independent [p2] NROM archival mirroring corrections](PROBLEM_SWEEP_CP128.md) · [Independent [p2] NROM archival mirroring corrections — replay ledger](PROBLEM_SWEEP_CP128.csv)

[Legacy JF/GxROM conversion latch](PROBLEM_SWEEP_CP129.md) · [Replay ledger](PROBLEM_SWEEP_CP129.csv) · [Frame hashes](CP129_REPLAY_EVIDENCE.csv)

[Exact-image cold-start profile investigation](PROBLEM_SWEEP_CP131.md) · [Replay evidence](CP131_REPLAY_EVIDENCE.csv) · [Verdict](PROBLEM_SWEEP_CP131.csv)

[MMC1/MMC3 archival conversion development](PROBLEM_SWEEP_CP132.md) · [Replay evidence](CP132_REPLAY_EVIDENCE.csv) · [Verdict](PROBLEM_SWEEP_CP132.csv)

[Structured cartridge load diagnostics](LOAD_DIAGNOSTICS_CP133.md) · [Original loader replay](CP133_LOADER_REPLAY.csv)

[Targeted historical MMC3 conversion recovery](PROBLEM_SWEEP_CP134.md) · [Framebuffer evidence](CP134_REPLAY_EVIDENCE.csv)

[Focused graphics investigation and proven truncation triage](PROBLEM_SWEEP_CP135.md) · [Framebuffer evidence](CP135_REPLAY_EVIDENCE.csv)

[Targeted UxROM/CNROM conversions](PROBLEM_SWEEP_CP136.md) · [Framebuffer evidence](CP136_REPLAY_EVIDENCE.csv)

[Targeted homebrew startup and CNROM investigation](PROBLEM_SWEEP_CP137.md) · [Framebuffer evidence](CP137_REPLAY_EVIDENCE.csv)

[Bandai EEPROM open-drain acknowledgment](PROBLEM_SWEEP_CP138.md) · [Framebuffer evidence](CP138_REPLAY_EVIDENCE.csv)

[Bandai board metadata, long-intro verification and mapper 163](PROBLEM_SWEEP_CP139.md) · [Framebuffer evidence](CP139_REPLAY_EVIDENCE.csv)

[Targeted copier and Namco board investigations](PROBLEM_SWEEP_CP140.md) · [Framebuffer evidence](CP140_REPLAY_EVIDENCE.csv)

[Legacy Vs. VRC1 arcade configuration](PROBLEM_SWEEP_CP141.md) · [Framebuffer evidence](CP141_REPLAY_EVIDENCE.csv)

[Resumable targeted triage](PROBLEM_SWEEP_CP142.md) · [Framebuffer evidence](CP142_REPLAY_EVIDENCE.csv)

[Legacy Vs. console metadata corrections](PROBLEM_SWEEP_CP143.md) · [Framebuffer evidence](CP143_REPLAY_EVIDENCE.csv)

[Exact duplicated mapper-245 PRG geometry correction](PROBLEM_SWEEP_CP144.md) · [Framebuffer evidence](CP144_REPLAY_EVIDENCE.csv)

[FFE trainer and 2M PRG geometry corrections](PROBLEM_SWEEP_CP145.md) · [Framebuffer evidence](CP145_REPLAY_EVIDENCE.csv)

[FFE inverted UNROM initial latch configuration](PROBLEM_SWEEP_CP146.md) · [Framebuffer evidence](CP146_REPLAY_EVIDENCE.csv)

[Bank-aligned LOAD_FAIL investigation](PROBLEM_SWEEP_CP147.md) · [Framebuffer evidence](CP147_REPLAY_EVIDENCE.csv)

[Load-failure audit](CP147_LOAD_FAIL_AUDIT.csv) · [Confirmed damage evidence](CP147_DAMAGE_EVIDENCE.csv) · [Verdict changes](PROBLEM_SWEEP_CP147.csv)

[v0.3.3 release candidate](VERIFICATION_HISTORY.md#cp149--v033-release-candidate) · [Release preparation and regression verification](VERIFICATION_HISTORY.md#cp148--release-preparation) · [Fresh ROM-free regression ledger](CP148_REGRESSION_RESULTS.csv)

[Passive startup sweep, batch 1](INCONCLUSIVE_SWEEP_CP153.md) · [Passive startup sweep, batch 2](INCONCLUSIVE_SWEEP_CP154.md) · [Per-rom ledger](INCONCLUSIVE_SWEEP_CP154.csv)

[Partial full-list passive startup sweep](INCONCLUSIVE_SWEEP_CP155.md) · [Per-rom ledger](INCONCLUSIVE_SWEEP_CP155.csv) · [Full target manifest](CP155_PASSIVE_TARGETS.csv)

[Extended passive startup sweep, first continuation](INCONCLUSIVE_SWEEP_CP156.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP156.csv) · [Target manifest](CP156_PASSIVE_TARGETS.csv)

[Extended passive startup sweep, second continuation](INCONCLUSIVE_SWEEP_CP157.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP157.csv) · [Target manifest](CP157_PASSIVE_TARGETS.csv)

[Completed extended passive startup sweep](INCONCLUSIVE_SWEEP_CP158.md) · [Per-ROM ledger](INCONCLUSIVE_SWEEP_CP158.csv) · [Target manifest](CP158_PASSIVE_TARGETS.csv)

[Graphics failure recovery and confirmed original corruption](PROBLEM_SWEEP_CP159.md) · [Original verdict changes](PROBLEM_SWEEP_CP159.csv) · [Full graphics replay](CP159_GRAPHICS_REPLAY.csv)

[Whole-cartridge graphics recovery and verified missing data](PROBLEM_SWEEP_CP160.md) · [Verdict changes](PROBLEM_SWEEP_CP160.csv)

[Copier metadata, long-intro verification and CHR damage isolation](PROBLEM_SWEEP_CP161.md) · [Verdict changes](PROBLEM_SWEEP_CP161.csv)

[Interrupted graphics pass recovered and verified](PROBLEM_SWEEP_CP162.md) · [Verdict changes](PROBLEM_SWEEP_CP162.csv)

[Inconclusive startup recovery](PROBLEM_SWEEP_CP163.md) · [Verdict changes](PROBLEM_SWEEP_CP163.csv)

[Extended startups and exact board/archival profiles](PROBLEM_SWEEP_CP164.md) · [Verdict changes](PROBLEM_SWEEP_CP164.csv)

[commercial workline reconciliation](PROBLEM_SWEEP_STARTUP020.md)

[Proven standalone cartridge defect](PROBLEM_SWEEP_STARTUP021.md)

[Two verified Super Magic Card starts](PROBLEM_SWEEP_STARTUP022.md)

[Verified commercial checkpoint](PROBLEM_SWEEP_STARTUP023.md)

Diagnostic test results are separate from commercial startup compatibility totals.

[Exact commercial startup recovery](PROBLEM_SWEEP_STARTUP024.md)

[Archived-image faults distinguished from emulator behavior](PROBLEM_SWEEP_STARTUP025.md)

[Exact TV utility startup](PROBLEM_SWEEP_STARTUP026.md)

[Physical program chip verification](PROBLEM_SWEEP_STARTUP027.md)

[Physical mapper-57 reset and archive layout](PROBLEM_SWEEP_STARTUP028.md)

[Independent archived program/graphics layout](PROBLEM_SWEEP_STARTUP029.md)

[Exact board population and immutable sprite-zero defects](PROBLEM_SWEEP_STARTUP030.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP031.md)

[Serial MMC1 archival profile and exact program defects](PROBLEM_SWEEP_STARTUP032.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP033.md)

[Exact original failure proofs](PROBLEM_SWEEP_STARTUP034.md)

[Verified physical UxROM mapping and exact translated archive fault](PROBLEM_SWEEP_STARTUP035.md)

[Three exact program-dump failures](PROBLEM_SWEEP_STARTUP036.md)

[Exact Magic Card profile and text-mode archive defect](PROBLEM_SWEEP_STARTUP037.md)

[Three exact startup defects](PROBLEM_SWEEP_STARTUP038.md)

[Four exact native program-data defects](PROBLEM_SWEEP_STARTUP039.md)

[Two proven program faults and one startup-only pass](PROBLEM_SWEEP_STARTUP040.md)

[Six direct proofs of displaced cartridge program data](PROBLEM_SWEEP_STARTUP041.md)

[Four proved disk-firmware images lacking their required cartridge hardware](PROBLEM_SWEEP_STARTUP042.md)

[Fire Emblem Gaiden’s exact original opening scene verified by matched controller replay](PROBLEM_SWEEP_STARTUP043.md)

[Qualified PPU closed-latch VRAM writes and three individually proven archive defects](PROBLEM_SWEEP_STARTUP044.md)

[Four proven cartridge archive defects; established engine unchanged](PROBLEM_SWEEP_STARTUP045.md)

[Two exact zero-geometry cartridge archives proven defective](PROBLEM_SWEEP_STARTUP046.md)

[Fire Hawk and Nobunaga II recovered; two other exact defective builds proven](PROBLEM_SWEEP_STARTUP047.md)

[Nine exact archive defects with native reset or reciprocal proof](PROBLEM_SWEEP_STARTUP048.md)

[Three physically attested archive defects; exact commercial replay complete for the earlier cohort](PROBLEM_SWEEP_STARTUP049.md)

[Four exact cartridge defects isolated from the emulator through same-board or physical controls](PROBLEM_SWEEP_STARTUP050.md)

[8 ordinary cartridge or archive defects proved with independent hardware-layout evidence](PROBLEM_SWEEP_STARTUP051.md)

[Four exact archive defects proved against real startup controls](PROBLEM_SWEEP_STARTUP052.md)

[Three cartridge defects proved with native reset/JAM and independent startup references](PROBLEM_SWEEP_STARTUP053.md)

[Five ordinary archive defects proved through independent program and board controls](PROBLEM_SWEEP_STARTUP054.md)

[Archived NESmas and Swedish Rush’n Attack defects isolated against genuine releases](PROBLEM_SWEEP_STARTUP055.md)

[Seven exact archive defects isolated in fixed program windows, missing startup setup and lost graphics data](PROBLEM_SWEEP_STARTUP056.md)

[Two exact defects: malformed Sky Shark archive envelope and erased MMC3 startup vectors](PROBLEM_SWEEP_STARTUP057.md)

[Archived Dezaemon startup failure isolated to lost APU IRQ initialization in two independent cores](PROBLEM_SWEEP_STARTUP058.md)

[Exact Pikachu v0.2 startup defect isolated behind two unrelated fault paths; warm-reset and graphics evidence preserved](PROBLEM_SWEEP_STARTUP059.md)

[Stronger ordinary-hardware comparison for Magic Jewelry, Gryzor and Top Secret; remaining verdicts unchanged](PROBLEM_SWEEP_STARTUP060.md)

[Measured display preconditions for MMC5 demos and Simpsons title; isolated Yoda tail and Nintendo test provenance](PROBLEM_SWEEP_STARTUP061.md)

[Verified Simpsons title graphics/program defect; confirmed Demo Boy II is external kiosk firmware](PROBLEM_SWEEP_STARTUP062.md)

[Physically authenticated Vs. Castlevania archive has a stuck data line](PROBLEM_SWEEP_STARTUP063.md)

[Documented user-deferred Demo Boy II and proved the broken Mahjong compilation archive receipt](PROBLEM_SWEEP_STARTUP064.md)

### Specialized hardware dependencies

Demo Boy II [p1] is verified original kiosk firmware, not a defective ROM. See the [device deferral register](COMMERCIAL_DEVICE_DEFERRALS.csv): the external Game Boy display link is not a regular NES cartridge component and is outside the active sweep. The experimental [Demo Boy II configuration](DEMO_BOY_II.md) now runs both identified firmware wrappers through the paired capture model. The ordinary NES startup verdict is unchanged; physical kiosk timing remains unqualified.

[Titanic authentic title and playable opening recovered; two omitted-trainer archives proved defective](PROBLEM_SWEEP_STARTUP065.md)

[Proved mismatched North & South archive; isolated the Doraemon power-on dependency](PROBLEM_SWEEP_STARTUP066.md)

[Proved the complete Jovial Race archive has an incompatible declared startup envelope](PROBLEM_SWEEP_STARTUP067.md)

[Recovered the authentic Pyramid startup from a verified complete archival wrapper](PROBLEM_SWEEP_STARTUP068.md)

[Qualified exact cataloged Pac-Mania and Crazy Climber archive startups](PROBLEM_SWEEP_STARTUP069.md)

[Verified the compact Crazy Climber variant by exact repeated-bank reconstruction](PROBLEM_SWEEP_STARTUP070.md)

[Verified the authored one-shot audio-only demo startup](PROBLEM_SWEEP_STARTUP071.md)

[Verified the Mouser alternate’s intentional musical startup](PROBLEM_SWEEP_STARTUP072.md)

[Verified the exact archive’s ordinary Back to the Future title screen](PROBLEM_SWEEP_STARTUP073.md)

[Pinned two exact startup graphics failures and reconciled the compatibility summaries](PROBLEM_SWEEP_STARTUP074.md)

[Qualified two real startup outcomes and identified two reproducible graphics failures](PROBLEM_SWEEP_STARTUP075.md)

[Identified two truncated unrelated games, a missing cartridge bootstrap and two startup graphics failures](PROBLEM_SWEEP_STARTUP076.md)

[Distinguish two original-hardware-incompatible demos without changing strict emulation](PROBLEM_SWEEP_STARTUP077.md)

Historical v0.4.0 baseline hardware-incompatible originals: 18; earlier v0.4.1 register snapshot: 154. These are neither strict startup passes nor damaged dumps. They remain in the overall denominator but are not active emulator failures. See the [per-image hardware evidence and workaround status](HARDWARE_INCOMPATIBLE.csv).

[Identify a complete mislabeled Dragon Buster II dump without changing emulation](PROBLEM_SWEEP_STARTUP079.md)

[B00daw’s Folly, phases 1 and 2](PROBLEM_SWEEP_STARTUP080.md)

[The Duel and Matrixz Chess 0.0](PROBLEM_SWEEP_STARTUP081.md)

[Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

[Time Conquest graphics failure and three controlled leads](PROBLEM_SWEEP_STARTUP083.md)

[Darkseed reaches its opening scene](PROBLEM_SWEEP_STARTUP084.md)

[Two verified titles and two damaged archives](PROBLEM_SWEEP_STARTUP085.md)

[Master Fighter II: lossless archival layout](PROBLEM_SWEEP_STARTUP086.md)

[Peach's Nightmare beta: fixed-bank NROM identification](PROBLEM_SWEEP_STARTUP087.md)

[Jumpy Demo: default-off display workaround](PROBLEM_SWEEP_STARTUP088.md)

[Two expanded Top Secret Chinese translations: optional final program bank](PROBLEM_SWEEP_STARTUP089.md)

[Three Bung Game Doctor disks recovered losslessly](PROBLEM_SWEEP_STARTUP090.md)

[Documented mapper-34 mismatch: Bio Senshi Dan archival conversion](PROBLEM_SWEEP_STARTUP091.md)

[Capcom music player on PAL timing](PROBLEM_SWEEP_STARTUP094.md)

[Mixed Booby Kids archive](PROBLEM_SWEEP_STARTUP095.md)

[Subor III: historical educational cartridge conversion](PROBLEM_SWEEP_STARTUP096.md)

[Two MMC3 King of Fighters conversions: cold-start APU IRQ](PROBLEM_SWEEP_STARTUP097.md)

[Composite Nintendo Test Cart archive](PROBLEM_SWEEP_STARTUP098.md)

[Three legacy mapper-15 conversions: cartridge RAM wiring](PROBLEM_SWEEP_STARTUP099.md)

[Chinese story-selection menu on Dendy timing](PROBLEM_SWEEP_STARTUP100.md)

[Two Dragon Ball conversions: verified bank-latch and helper-RAM requirement](PROBLEM_SWEEP_STARTUP101.md)

</details>

[Remaining startup cases and evidence needed](REMAINING_STARTUP.md) · [Exact per-image worklist](REMAINING_STARTUP.csv)

Current version verification: [Extended input qualification](EXTENDED_INPUT_QUALIFICATION.md), [normal reset routes](PROBLEM_SWEEP_STARTUP105.md), [deferred devices](PROBLEM_SWEEP_STARTUP106.md), [F003 board correction](PROBLEM_SWEEP_STARTUP107.md).

- [Native pacing, lossless rewind and compiler optimization](PERFORMANCE_PERF004.md)
- [Remaining performance review and copyless state capture](PERFORMANCE_PERF005.md)

## Expanded compatibility qualification

- [PAL and monochrome startup qualification](CP002_QUALIFICATION.md)
- [Interrupt startup and compatibility profile qualification](CP003_QUALIFICATION.md)
- [Interactive and audio-demo startup qualification](CP004_QUALIFICATION.md)
- [Timed grayscale and controller startup qualification](CP005_QUALIFICATION.md)
- [Controller, VRAM and audio startup qualification](CP006_QUALIFICATION.md)
- [Core and expanded startup qualification](CP007_QUALIFICATION.md)

The final qualification is incorporated into the v0.4.1 TAS source update.
