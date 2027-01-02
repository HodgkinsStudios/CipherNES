# CipherNES release notes

## v0.4.2 — January 1, 2027 (pre-release)

- Experimental Demo Boy II integration with embedded MiloGB, explicit firmware validation, captured Game Boy video through the 2C02 PPU, dedicated firmware-gated sidebar workspace and independent GB library. No global kiosk boot toggle; explicit GB launches automatically mount the paired machine. GB folder management is centralized in Preferences → GB Library; opened games persist outside scanned roots, bounded multi-member ZIP selection and per-payload artwork remain supported, and manually loading either firmware as an NES ROM stays an ordinary Mapper 0 session. Paired save states remain disabled until a pointer-free transactional format is qualified. See [Demo Boy II scope](DEMO_BOY_II.md) for limitations.
- Optimize the experimental Demo Boy II paired scheduler and windowed desktop: exact one-dot clock carry, a consolidated instruction observation ABI, suppression of unconsumed NES-side presentation PCM, and exact cached static chrome. Preserve original MiloGB 0.1.0 assembly, native NES PPU capture, digital IRQ/APU timing, and every guest frame. See [performance qualification](DEMO_BOY_II_PERFORMANCE.md).
- Remove the timeline editor, cache, recovery, editing and editor-only CLI. Keep CI, FM2, BK2, CNMOV and selected CNTAS takes playable in the regular game viewport.
- Add rebindable keyboard/gamepad Take over TAS (default Y). Stop recorded input immediately, freeze the current frame for a centered 3–2–1 countdown, then continue with live controls. Natural EOF returns control without waiting or pausing.
- Record input directly in gameplay and save native replays with an exact state origin. Validate region, topology and native cartridge identity before playback. See [TAS playback](TAS_PLAYBACK.md).
- Previous v0.4.1 pre-release remains unchanged.

## v0.4.1 — January 1, 2027 (pre-release)

- Add TAS Studio with an editable controller timeline alongside the game, native project recovery, independent playback and recording, undo/redo, seeking, and compatible CI, FM2 and BK2 imports.
- Preserve ordinary cartridge battery files through isolated authoring sessions; keep unqualified files and hardware configurations separate from verified replay routes.
- Use absolute nominal-clock transport and independently cached desktop chrome with adaptive refresh; every guest interval executes and is presented. See the [TAS Studio handbook](TAS_STUDIO.md) and [qualification](TAS_STUDIO_VALIDATION.md).
- Add FM2 and BK2 movie import and synchronization, custom RGB palettes and optional eight-sprite-limit removal without changing the default hardware presentation.
- Expand cartridge, FDS, controller and peripheral support; preserve exact-hash optional startup profiles and cold-selectable measured NTSC clock alignment. See [architecture](ARCHITECTURE.md), [controller hardware](CONTROLLER_HARDWARE.md) and [diagnostic results](NEW_TEST_PROGRESS.md).
- Current compatibility inventory: 15,903 unique ROM hashes, 14,944 startup passes, 15,896 evaluated, 149 unresolved and seven unverified. Startup qualification is not a full-playthrough claim. The combined diagnostic register records 639 passes across 712 unique images with separately documented failures and unqualified cases. See [compatibility](COMPATIBILITY.md) and [accuracy](ACCURACY.md).
- Fresh qualification: 192/192 scoped native regressions, dual 147/147 AccuracyCoin, exact 6,056-frame FM2 replays, 38/38 Studio desktop and 48 exact active-renderer comparisons. See [verification history](VERIFICATION_HISTORY.md).
- Linux x86-64 and source ZIPs with SHA-256 checksums, version 0.4.1. Pre-release classification; no ROMs or firmware are bundled. Earlier source-only updates below document the development history.

## v0.4.1 — December 31, 2026 (source update)

- Add explicitly cold-selected experimental NTSC measured clock alignment and independent reference variables, preserving default Legacy timing and state behavior. Qualify 1,106/1,106 authored phase configurations, four separate measured 147/147 AccuracyCoin runs, and narrowly scoped original raster/clock diagnostics.
- Resolve optional measured transient NMI rise and sprite X-load forced-blank race through exact physical event ordering; maintain Legacy dual 147/147 canonical hashes, full configured 192/192 native and real desktop regressions.
- Preserve 50 authored unqualified physical/manual measurements, distinct scoped audio aspects, three alternate hardware variants and deliberate unsupported NROM geometry. Source update only; no new release, tag, or compatibility sweep.

## v0.4.1 — December 29, 2026 (source only)

### Extended diagnostic and hardware source update

- Correct NSF2 optional metadata termination, explicit NES2 absent WRAM and banked CHR RAM geometry, and measured RAMBO-1 bank/IRQ behavior across mappers 64 and 158. Correct VRC7 digital test-register controls without asserting full physical OPLL fidelity.
- Add cold-selectable NES-101/HVC-001 controller I/O, Four Score four-player mapping, digital Famicom microphone and physical empty-port behavior. Preserve existing default state layout; nondefault controller state v34 and RAMBO-1 v33 require matching topology. See [controller hardware](CONTROLLER_HARDWARE.md).
- Add explicitly confirmed, virtual-only RAM-resident cartridge replacement for supported diagnostic workflows, with an ephemeral timeline and clear state/movie restrictions. See [virtual replacement](VIRTUAL_CARTRIDGE.md).
- Qualified 189/189 configured native regressions, actual dual 147/147 AccuracyCoin, 65/65 RAMBO-1 guest checks and 34/35 geometry fixtures; [current diagnostic results](NEW_TEST_PROGRESS.md) distinguish 145 configurations, six additional supported configurations and unqualified timing, acoustic and alternate-revision cases. No new ROM compatibility sweep.
- Source-development update only; version 0.4.1 unchanged, no tag or package.

### FM2 playback synchronization fix

- Consume the neutral FCEUX power-on lead row in FM2 text/binary imports and step subsequent inputs at the next CPU-aligned vblank boundary. Keep native CI, BK2, normal gameplay, physical PPU behavior and save-state format unchanged. Reject unsupported active lead rows instead of losing input. See [TAS movie playback](TAS_PLAYBACK.md) for verification and limitations.

### Sprite-limit removal source update

- Add an opt-in RGB presentation enhancement for sprites beyond the eight hardware lanes. Preserve native OAM evaluation, overflow, sprite-zero hit, mapper timing and raw output. Support custom palettes in the enhanced display; fall back for special hardware or unsupported CHR mapping. See [video enhancements](VIDEO_ENHANCEMENTS.md).

### Custom palette source update

- Add persistent .pal import, base-bank preview and built-in/custom selection under Preferences → Palette. RGB presentation only; original core frame, Zapper behavior and state format remain unchanged. See [video enhancements](VIDEO_ENHANCEMENTS.md).

### TAS playback source update

- Import FCEUX FM2 (text and binary) and BizHawk BK2 (ZIP) standard-controller input recordings, including two controller ports, recorded reset/power events, frame-cursor rewind, region checks and playback completion. Native CI recording and its file format are retained. See [TAS movie playback](TAS_PLAYBACK.md) for scope and cross-emulator synchronization limitations.
- Incorporate the expanded core qualification: 549/665 follow-up cases qualified, including 397 additional strict startup passes, eight confirmed defective originals and 144 hardware-dependent cases. The register contains 14,944 startup passes, 641 defective, 162 hardware-incompatible, 149 unresolved and seven unverified identities (15,903 total). That qualification recorded 147/147 AccuracyCoin in both modes and 181/181 configured native regressions. See [Core and expanded startup qualification](CP007_QUALIFICATION.md). No compatibility verdicts changed in the TAS feature itself.
- Source update only; no new downloadable release or version change.

### Initial source publication

- Qualify 528 of 665 expanded-sweep follow-ups: 384 additional strict title/startup equivalents, eight proven bad originals, 136 documented hardware-dependent images. Cumulative register: 14,931 startup passes, 641 proven defective, 154 hardware-incompatible, 170 unresolved and seven unverified out of 15,903 identities. Previous results are carried forward, not a full replay or gameplay certification.
- Add and improve ordinary cartridge board decoding, UNIF metadata, FDS disk layout, mapper banking/IRQ and PPU behavior; register additional physical mapper families with actual qualified case evidence.
- Provide 139 default-off exact SHA-256/size compatibility interpretations, including selected separate VT02/VT03 and Waixing host startup paths, and explicitly bounded empty-device/TV/offline hardware models. Strict standard behavior remains distinct; missing firmware/media and unsupported features are not fabricated.
- Preserve API version 25 and ordinary state formats 28–31 / extended 32. Separate profile state markers and new mapper/device state payloads require matching topology; back up states and battery saves.
- Current qualification: 176/176 configured ROM-free native cases; actual 147/147 NTSC AccuracyCoin in strict and enabled-but-unlisted mode. See [qualification](V041_QUALIFICATION.md), [profile register](COMPATIBILITY_PROFILES.csv), [ongoing hardware limitations](SPECIALIZED_HARDWARE_ROADMAP.md).
- Main branch source update only; no tag, new pre-release, release artifacts or binary distribution. The existing v0.4.0 package remains unchanged.

## v0.4.0 — December 27, 2026 (pre-release)

- Native Home and library workspace, exact-image startup evidence, recent titles, collections, favourites, local artwork and play history.
- Categorized settings, presentation profiles, high-contrast appearance, adjustable desktop magnification, aspect/filter controls, negotiated host audio, deadzone and input diagnostics.
- Thumbnail save manager, exact-image/checksum sidecars for new states, non-overwriting import/export, battery backup and opt-in recovery. Preserve the underlying NSS format and original five slots.
- Frame stepping, raw and displayed screenshots, performance monitor and configurable rewind memory.
- Unified Input Configuration with Controllers and Expansion tabs, a connection-aware device picker, explicit conflicts, technical details, and live Input Test.
- Configurable Game Library display artwork (game box, cartridge, title screen, rotating screenshots), streamlined Home and conditional collection filter. Artwork ZIP overwrites require confirmation.
- Added the [complete UI guide](UI_GUIDE.md), rendered examples and a [maintenance policy](UI_DOCUMENTATION_MAINTENANCE.md).
- Preferences About now embeds the shared identity card; idle Artwork removes the report filename label, and gameplay Speed keeps only percentage controls and reset. NSF-specific timing remains available.
- Preserve the original emulated CPU/PPU/APU timing and save-state layout while optimizing sprite and RGB paths, passive cartridge reads, MMC1 banking, the audio output path, composite scanline reuse and state capture. See [core optimization](PERFORMANCE_PERF003.md).
- Native-rate forward/rewind presentation preserves deadlines through ordinary scheduling jitter without dropping native-speed frames. Lossless rewind state-page sharing and copy-free frontend capture increase retention and reduce redundant state transfers. See [rewind qualification](PERFORMANCE_PERF004.md).
- Optional portable GCC profile-guided build: 10.9–26.8% lower median CPU cost than ordinary LTO on twelve measured workloads; exact headless signatures in 36/36 pairs and 3,450 exact per-frame clock/RGB/PCM/state rows. Both builds pass 147/147 AccuracyCoin, with all 142 configured native tests passing. 7,680/7,680 paced frames presented; profiled cadence 99.979–100.030% nominal. Physical GPU/audio smoothness remains a target-machine acceptance test. [Performance validation](PERFORMANCE_PERF005.md).
- Preserve the cumulative 10,099/10,783 startup passes and original verdicts, including 29 active and four deferred cases. No new commercial sweep or full-game playability claim.
- Ubuntu 24.04 x86-64 prerelease consists of portable Linux and source ZIPs and SHA-256 checksums. No ROMs, firmware or music binaries. [Desktop qualification](UI_OVERHAUL_PROGRESS.md).

## v0.3.8 — December 27, 2026 (pre-release)

- The qualified cartridge update consolidates qualifying cartridge metadata, mapper, CPU and PPU improvements.
- Default-off per-image Compatibility Mode matches the exact full-file SHA-256 and byte length. Optional workarounds are not strict startup passes.
- Cumulative title/equivalent startup: 10,099 of 10,783, 633 proven damaged, 18 hardware-incompatible, 33 unresolved (29 active, four deferred). [Outstanding evidence](REMAINING_STARTUP.md). No claim of complete gameplay.
- AccuracyCoin 147/147 in strict and unlisted opt-in modes; The corresponding native and desktop validation is documented in [accuracy](ACCURACY.md).
- Correct the exact L146 Super Chinese 2 archival mapper identification; title remains unresolved. Correct F003 mapper-245 wiring and preserve comparison routes.
- Add SNES controller and distinct mouse protocols, Party Tap, expanded Arkanoid Vaus, Miracle Piano input, persistent UI remaps and v32 extended-device states. [Device guide](EXTENDED_INPUT.md).
- Model the NES-001 triangle DAC hold and analog-output mixing path for the documented diagnostic scope; five isolated APU PCM checks matched qualified baseline.
- Reproduce 147/147 AccuracyCoin in both strict and enabled-but-unlisted modes, 136 configured ROM-free native regressions (including piano monitor) and 99 SDL UI checks. Physical accessory and original piano instrument fidelity are not claimed. No ROMs or firmware included.

## v0.3.7 — December 19, 2026 (pre-release)

- Improve PPU sprite evaluation, pattern fetching, rendering transitions and output tint timing, and MMC5 raster behavior; add targeted ROM-free regression tests. [Accuracy details](ACCURACY.md).
- The diagnostic qualification recorded 147/147 AccuracyCoin and 116/116 ROM-free checks; the subsequent verification retains the same production core. The historical screenshot is not a capture from this release.
- Carry forward the verified historical startup register: 10,039 of 10,783 identities passed startup. It has not been reswept against this release; startup is not full-playthrough certification. [Compatibility](COMPATIBILITY.md).
- Linux x86-64 prerelease. No game ROMs or firmware are included.

## v0.3.6 — December 18, 2026 (pre-release)

- Restored startup on 143 additional original ROM identities since v0.3.5. The frozen register now has 10,039 of 10,783 verified starts (93.10%), 350 proven damaged images and 394 active unresolved cases (371 inconclusive, 14 graphics and 9 loader). This is not a full-playthrough certification.
- Added independently verified archival cartridge and copier-board profiles, expanded Super Magic Card and Bung handling, and corrected right-edge PPU pixel timing. [Startup recovery and source integrity](PROBLEM_SWEEP_CP185.md).
- The pre-release qualification verified all 147 AccuracyCoin results and 109 configured headless regression checks. The corrected framebuffer differs from the historical reference screenshot. [Verification details](ACCURACY.md).
- Linux x86-64 prerelease. No game ROMs or firmware are included.

## v0.3.5 — December 17, 2026 (pre-release)

**Startup compatibility:** 9,896 of 10,783 original ROM identities pass (91.77%), up 91 from v0.3.4. Graphics failures fell from 77 to 30 and inconclusive entries from 628 to 527. Load failures remain at 115; 215 independently verified bad dumps stay in the denominator. These figures describe startup, not full-game compatibility.

**Cartridge support:** Exact whole-image board and bank-layout profiles recover archival and copier formats without patching game execution. See [Whole-cartridge graphics recovery and verified missing data](PROBLEM_SWEEP_CP160.md), [Copier metadata, long-intro verification and CHR damage isolation](PROBLEM_SWEEP_CP161.md), [Interrupted graphics pass recovered and verified](PROBLEM_SWEEP_CP162.md), [Inconclusive startup recovery](PROBLEM_SWEEP_CP163.md), and [Extended startups and exact board/archival profiles](PROBLEM_SWEEP_CP164.md) for the reproduction evidence.

**Verification:** The final qualification recorded AccuracyCoin 147/147, 103/103 ROM-free regressions, 192 unchanged comparison controls, and four save-state round trips. Core API 24 and state format 28 are unchanged. Physical desktop acceptance was not repeated for this release.

**Packaging:** Ubuntu 24.04 x86-64 pre-release with Linux and source ZIPs and SHA-256 checksums. No ROMs or firmware are distributed.

## v0.3.4 — December 15, 2026 (pre-release)

**Compatibility:** 9,805/10,783 original ROM identities pass startup (90.93%), up 23 from v0.3.3 (9,782). Graphics failures declined from 87 to 77, load failures from 116 to 115, and inconclusive entries from 644 to 628. 158 originals are independently confirmed damaged; excluding them gives 92.28% (9,805/10,625). 820 active unresolved entries remain. These are cumulative startup milestones, not full-game certification.

**Cartridge support:** Recover seven previously failing archival CHR layouts across mappers 1, 4, 10 and 184 using byte-exact existing banks, scoped to whole-image hashes. No game execution patches or general timing changes. Reject incompatible pre-normalization cartridge states. Four damaged originals are now independently supported (verification record 151 and verification record 159).

**Verification:** All 644 originally inconclusive ROMs completed a 30-second passive startup sweep, with 16 newly verified passes. All 85 verification record 158 graphics failures received fresh targeted replays in verification record 159. AccuracyCoin 147/147 and 103/103 ROM-free regressions verified at verification record 159; [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md), [verification history](VERIFICATION_HISTORY.md). Core API 24 and state format 28 are unchanged.

**Packaging:** Ubuntu 24.04 x86-64 pre-release, built and published by the main-branch GitHub Actions workflow with Linux and source ZIP archives and SHA-256 checksums. Earlier releases remain unchanged. The release is not marked latest.

- Graphics failure recovery and confirmed original corruption: five exact archival CHR bank-layout corrections and three proven damaged originals; all 85 prior graphics failures replayed. [Evidence](PROBLEM_SWEEP_CP159.md).

- Completed extended passive startup sweep: 235 additional original inconclusive ROMs completed the 30-second passive startup sweep; 6 new PASS. Cumulative 644/644 tested; 0 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP158.md).

- Extended passive startup sweep, second continuation: 146 additional original inconclusive ROMs completed the 30-second passive startup sweep; nine new PASS (two each of Ultima - Exodus, Batman 3, Batman Returns and Bram Stoker’s Dracula, plus Hissatsu Shigoto Nin; all 17/17 exact reference frames). Cumulative 409/644 tested; 235 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP157.md).

- Extended passive startup sweep, first continuation: 121 additional original inconclusive ROMs completed the 30-second passive startup sweep; one new PASS (Flying Warriors (U) [b1], matching known-good reference). Cumulative 263/644 tested; 381 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP156.md).

- Partial full-list passive startup sweep: 12 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. All 514 pending identities were retrieved and hash-matched, but local execution throughput prevented completing the full batch. Cumulative 142/644 tested; 502 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP155.md).

- Passive startup sweep, batch 2: 100 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. Cumulative 130/644 tested; 514 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP154.md).

- Passive startup sweep, batch 1: 30 original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. 614 of the original 644 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP153.md).

- Mapper 184 archival CHR layout recovery: two exact-hash mapper-184 CHR bank-layout fixes; preserve original data and reject incompatible old cartridge states. [Evidence](PROBLEM_SWEEP_CP152.md).

- 512-byte loader discrepancy investigation: verified one additional 512-byte truncation against a complete same-header passing reference; 16 targeted original loader replays. No new startup passes or core changes. See [512-byte loader discrepancy investigation](PROBLEM_SWEEP_CP151.md).

## v0.3.3 — December 14, 2026 (release candidate)

**Versioning:** The next planned version, v1.3.3, is now v0.3.3: only the major release number changes from 1 to 0. This supersedes the unpublished v0.1 proposal. No feature rollback, repository-history rewrite or historical release deletion is intended. All earlier changelog entries remain verbatim. Core API 24 and save-state format 28 are unchanged.

**Compatibility:** 9,782/10,783 original identities pass startup (90.72%), **35 more than v1.3.2**. Excluding 154 confirmed damaged images: 92.03%. Active unresolved: 847 (87 graphics failures, 116 load failures, 644 inconclusive), down from 952. Seventy additional damaged images were classified only on direct byte-comparison evidence (64 in verification record 135 and 6 in verification record 147). Startup verification is cumulative; it is not full-game certification or a complete new collection sweep.

### Hardware accuracy and cartridge support

- Correct Bandai serial EEPROM open-drain/resolved-SDA acknowledgement handling and add a ROM-free regression (verification record 138).
- Add explicit mapper 163 FC-001 board support and a synthetic regression; commercial mapper-163 validation remains outstanding (verification record 139).
- Verify mapper-159 identity, Magic Card 4M mapper-12.1 geometry, and exact-image FFE trainer destination (17.1), Magic Card 2M PRG layout (6.1), and inverted UNROM latch mode (6.3) (verification record 139–verification record 140, verification record 145–verification record 146).
- Restore four exact Vs. VRC1 arcade configurations and three legacy mapper-99 Vs. console/RGB PPU configurations, including verified interactive gameplay (verification record 141, verification record 143).
- Correct duplicate PRG misdeclared as CHR ROM on one mapper-245 conversion (actual Dragon Quest V contents), and correct Super Spike V'Ball's overstated PRG count (verification record 144, verification record 147).
- Add verified exact-image legacy mapper-100 conversions, zero-RAM startup profile, cartridge mirroring/mapper configuration corrections, and original-image homebrew/intro verification (verification record 131–verification record 137). Unknown images retain strict loader validation; no arbitrary ROM padding or game-specific execution patches.

### Diagnostics and testing

- Add structured cartridge-loader rejection diagnostics and reason-specific desktop errors; investigate all 187 original LOAD_FAIL identities (verification record 133).
- Add reusable targeted replay registers, deterministic homebrew input probing, resumable startup batches with isolated per-ROM retries, and bank-aligned payload comparison evidence (verification record 135, verification record 137, verification record 142, verification record 147).
- Preserve the frozen historical INCONCLUSIVE_ROMS.csv and startup resweep; maintain ROM_PROBLEMS.csv and ROM_STATUS.csv as the current registers.
- Preserve the exact 147/147 AccuracyCoin reference and 103/103 ROM-free regression baseline; The release preparation verified both non-LTO and optimized LTO Linux builds, virtual desktop 18/18, arcade 25/25, runtime storage and documentation consistency. See [verification history](VERIFICATION_HISTORY.md) and [accuracy](ACCURACY.md) for the scope of each run.

### Release preparation

- Clean the Linux source/package layout; update README, About screen, version identifiers, compatibility and accuracy documentation. Keep historical validation evidence and local validation archives separate from distributed source.
- Publish v0.3.3 as a pre-release through GitHub Actions after the authorized main-branch version/workflow push passes CI. Preserve the previous stable latest release and never overwrite existing tags. Manual confirmed retries remain available.
- No additional ROM verdicts or emulation behavior changes during release preparation. Physical desktop and hosted Ubuntu CI verification remain outstanding. See [compatibility](COMPATIBILITY.md) and the individual verification records below.

<a id="post-v132-local-development-cp147"></a>
## Post-v1.3.2 — Bank-aligned LOAD_FAIL investigation

- Correct Super Spike V'Ball exact-image PRG count; six independently proven missing-data originals classified BAD_ROM. [Evidence](PROBLEM_SWEEP_CP147.md).

<a id="post-v132-local-development-cp146"></a>
## Post-v1.3.2 — FFE inverted UNROM initial latch configuration

- Exact original mapper 6.3 inverted UNROM latch profile; one new startup pass. [Evidence](PROBLEM_SWEEP_CP146.md).

<a id="post-v132-local-development-cp145"></a>
## Post-v1.3.2 — FFE trainer and 2M PRG geometry corrections

- Correct two exact FFE images: Super Magic Card trainer destination (17.1) and Magic Card 2M PRG layout (6.1). Two verified startup passes. [Evidence](PROBLEM_SWEEP_CP145.md).

<a id="post-v132-local-development-cp144"></a>
## Post-v1.3.2 — Exact duplicated mapper-245 PRG geometry correction

- Correct one exact mapper-245 image with duplicate PRG misdeclared as CHR ROM; actual stored Dragon Quest V title and menu verified. Extend single-original profile testing. [Evidence](PROBLEM_SWEEP_CP144.md).

<a id="post-v132-local-development-cp143"></a>
## Post-v1.3.2 — Legacy Vs. console metadata corrections

- Restore the missing Vs. console/RGB board metadata for three exact legacy mapper-99 identities; verified original startup and gameplay, 103/103 ROM-free regressions and exact AccuracyCoin reference. [Evidence](PROBLEM_SWEEP_CP143.md).

<a id="post-v132-local-development-cp142"></a>
## Post-v1.3.2 — Resumable targeted triage

- Add durable per-ROM startup probe resume and isolated retries; 16 targeted problem originals investigated without new verdict changes. [Evidence](PROBLEM_SWEEP_CP142.md).

<a id="post-v132-local-development-cp141"></a>
## Post-v1.3.2 — Legacy Vs. VRC1 arcade configuration

- Four exact-image Vs. VRC1 arcade configurations verified at startup; three Goonies variants enter gameplay. [Evidence](PROBLEM_SWEEP_CP141.md).

<a id="post-v132-local-development-cp140"></a>
## Post-v1.3.2 — Targeted copier and Namco board investigations

- One exact-image Magic Card 4M mapper-12.1 metadata correction verified at title/menu/game scene. [Evidence](PROBLEM_SWEEP_CP140.md).

<a id="post-v132-local-development-cp139"></a>
## Post-v1.3.2 — Bandai board metadata, long-intro verification and mapper 163

- Two startup passes including verified mapper-159 identity correction and Bio Hazard extended intro; added explicit mapper-163 FC-001 board and ROM-free test. [Evidence](PROBLEM_SWEEP_CP139.md).

<a id="post-v132-local-development-cp138"></a>
## Post-v1.3.2 — Bandai EEPROM open-drain acknowledgment

- Fix Bandai serial EEPROM resolved-SDA acknowledgment handling; three new startup passes and a ROM-free regression. [Evidence](PROBLEM_SWEEP_CP138.md).

<a id="post-v132-local-development-cp137"></a>
## Post-v1.3.2 — Targeted homebrew startup and CNROM investigation

- Two original images verified at recognizable actual startup/gameplay despite archival filename mismatches; added deterministic homebrew control probe. [Evidence](PROBLEM_SWEEP_CP137.md).

<a id="post-v132-local-development-cp136"></a>
## Post-v1.3.2 — Targeted UxROM/CNROM conversions

- Three exact-image cartridge metadata profiles and one verified homebrew startup; four new passes. [Evidence](PROBLEM_SWEEP_CP136.md).

<a id="post-v132-local-development-cp135"></a>
## Post-v1.3.2 — Focused graphics investigation and proven truncation triage

- Reclassified 64 exact-prefix truncations based on verification record 133 verified evidence; 877 active unresolved. Added explicit register reuse for targeted startup replays. No new startup passes or core changes. [Focused graphics investigation and proven truncation triage](PROBLEM_SWEEP_CP135.md).

<a id="post-v132-local-development-cp134"></a>
## Post-v1.3.2 — Targeted historical MMC3 conversion recovery

- Eight exact-image historical mapper-100 conversions pass startup, including six trainerless variants. Strict explicit mapper-100 validation is retained for unknown images. [Targeted historical MMC3 conversion recovery](PROBLEM_SWEEP_CP134.md).

<a id="post-v132-local-development-cp133"></a>
## Post-v1.3.2 — Structured cartridge load diagnostics and complete failure audit

- Added structured per-attempt cartridge loader diagnostics and desktop reason-specific error messages; all 187 LOAD_FAIL originals hash-verified and replayed. No startup verdict or release version change. See [Structured cartridge load diagnostics and complete failure audit](LOAD_DIAGNOSTICS_CP133.md).

<a id="post-v132-local-development-cp132"></a>
## Post-v1.3.2 — MMC1/MMC3 archival conversion development

- Two exact-image legacy mapper-100 conversion profiles for Ai Sensei and Minelvaton Saga; 9,750/10,783 startup PASS (90.42%). No release change.

<a id="post-v132-local-development-cp131"></a>
## Post-v1.3.2 — Exact-image cold-start profile investigation

- Exact-image zero-RAM startup profile for YY-SMB2 B1 [a1]; interactive World 1-1 verified, residual title-logo corruption documented. 9,748/10,783 startup PASS (90.40%). No release version change.

## v1.3.2

**Compatibility:** 9,747/10,783 original identities pass startup (90.39%), 45 more than v1.3.1. Excluding 84 confirmed damaged originals: 91.10%. Remaining active unresolved: 952 (97 graphics, 187 load, 668 inconclusive). The registers are cumulative; no full-game or full-collection recertification is claimed.

- Added discrete FDS cartridge conversion support (40, 103, 108.1–108.4), legacy mapper 108 identification and synthetic hardware regressions.
- Added explicit trainer-size diagnostic and read-only exact-identity cohort audit; malformed images remain rejected.
- Added mapper 125, 302, 305 and 306, including legacy UNIF aliases, and experimental mapper 100 for software conversions. Thirteen original images now reach recognizable startup with exact-hash profiles; normal MMC3 remains unchanged.

- Fixed mapper 188 CHR RAM and digital microphone/button bus, with 4 original Karaoke Studio startup passes. API 24; state v28 accepts older v27 states. Virtual microphone input only; no audio capture.

- CHR RAM and legacy mapper 34 conversions: corrected GTROM and CHR RAM fallback paths; added 14 exact legacy mapper 34 conversion profiles. See [CHR RAM and legacy mapper 34 conversions](PROBLEM_SWEEP_CP124.md).

- Legacy multicart and GxROM compatibility: added exact legacy reset-selected 32-game multicart layout, two additional GxROM compatibility profiles and a 32-slot synthetic regression. Three additional original startup passes; see [Legacy multicart and GxROM compatibility](PROBLEM_SWEEP_CP125.md).

- Legacy mapper 227 collection and Namco conversions: exact legacy mapper 227 collection and fixed vertical Namco 19 profiles restore three further original startups. See [Legacy mapper 227 collection and Namco conversions](PROBLEM_SWEEP_CP126.md).

- Exact payload audit and extended startup verification: exact Gyrodine mirroring metadata correction and extended Gundam startup verification; added a read-only declared-payload sibling audit. Two additional original startup passes. See [Exact payload audit and extended startup verification](PROBLEM_SWEEP_CP127.md).

- Independent [p2] NROM archival mirroring corrections: exact-image vertical mirroring corrections for two independent [p2] conversions; one additional startup PASS (Pooyan) and one existing PASS repaired (Gyrodine). See [Independent [p2] NROM archival mirroring corrections](PROBLEM_SWEEP_CP128.md).

- Legacy JF/GxROM conversion latch: five exact-image partially redirected JF conversions (mapper 66 archival profile) match canonical mapper 140 startup at 20/20 sampled frames each. Standard GNROM unchanged; new synthetic latch/reset/save-state regression; 101/101 ROM-free executables and exact 6,000-frame AccuracyCoin reference preserved. API 24/state 28 unchanged. See [Legacy JF/GxROM conversion latch](PROBLEM_SWEEP_CP129.md).

- Final local release preparation: fresh non-LTO and optimized LTO builds reproduce the exact AccuracyCoin reference; 101/101 ROM-free regressions and 18/18 desktop and 25/25 arcade UI checks pass. Official Ubuntu release packaging is reserved for the confirmed manual workflow.

## v1.3.1

### Hardware and compatibility

- Expanded Vs. UniSystem RGB PPU behavior, cabinet input and mirrored coin-output registers, Namco 126/127 partial protection and Super Xevious protection.
- DualSystem supports five verified original pairs, automatic hash-based partner detection, combined NES 2.0 type 5 images and synthetic-tested asymmetric type 6 Raid hardware. Paired state, rewind, TAS and four-port remapping are available.
- Expanded FFE Magic Card 1M/2M/4M and Super Magic Card converted-ROM banking, DRAM, trainers, interrupts and state validation. Original Magic Card 4M and Raid game verification remain outstanding.
- Exact identity profiles for legacy header corrections (25), embedded cartridge payload selection (14), and power-on RAM selection. No modification of original ROM files.
- Complete problem-ROM resweep: 1,158 original identities, 77 new startup passes and three additional failure refinements. Current total 9,702/10,783 (89.97%), including 84 confirmed damaged originals; 697 inconclusive remain.
- Native API 23; single-console state format 27. Paired VDS1 state format remains separate. Back up existing states before upgrading.

### Verification and distribution

- AccuracyCoin retains 147/147 with exact reference framebuffer on both non-LTO and optimized LTO builds. All 92 ROM-free regression executables passed; primary/PAL/FDS registers are cumulative. See [verification history](VERIFICATION_HISTORY.md) for current test coverage.
- Linux x86-64 source and executable packages, checksum manifest and guarded release workflow. No proprietary ROMs or firmware bundled.

## v1.3

- Desktop interface refresh, system fonts, light/dark themes, unified preferences and controller configuration.
- Centralized default runtime storage and Game Genie firmware import.
- Improved PAL raster diagnostics and retained CPU/PPU/mapper performance optimizations.

## v1.2.3.1

- CPU decode, mapper indexing, PPU/composite and rewind optimizations; optional NTSC composite output and automatic MMC3 IRQ profiles.

## v1.2.3

- Expanded compatibility screening, cartridge metadata and mapper support. Historical startup baseline: 9,497/10,783.

## v1.2.2.1

- Experimental Dendy timing, expanded mapper and peripheral verification, legacy cartridge geometry corrections.

## v1.2.2

- Further mapper, timing and cartridge corrections.

## v1.2.1

- NSF/NSFe expansion audio, Family BASIC, Data Recorder and controller peripheral support.

## v1.2

- Experimental PAL timing and expanded diagnostic coverage.

## v1.1.1

- Linux desktop and compatibility improvements.

## v1.1 — 2026-12-03

- AccuracyCoin 147/147 reference result.

Earlier detailed release records are available through the project's published release history.
