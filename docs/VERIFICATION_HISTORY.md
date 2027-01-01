# CipherNES verification history

## v0.4.1 pre-release qualification — January 1, 2027

A fresh optimized, portable Linux x86-64 build and independent assertion-enabled core qualification reproduced the established production behavior. The v0.4.1 source version is unchanged.

- **192/192** configured ROM-free native regressions; four original-cartridge-dependent and three separately scoped tests remain excluded.
- Actual AccuracyCoin: **147/147**, zero skipped, independently in strict and enabled-but-unlisted modes. Exact final native framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`; exact result RAM SHA-256 `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`.
- Actual supplied FM2 replay: 6,056 intervals each in ordinary and zero-filled startup RAM modes; exact original reference RAM trace in zero-filled mode, including first victory at boundary 3,456. See [FM2 synchronization](TAS_PLAYBACK.md).
- TAS Studio desktop 38/38; active SDL renderer 48 exact frame/state/per-row PCM/input comparisons; measured clock desktop 68/68, controller hardware 72/72 and virtual cartridge replacement 13/13.
- The current canonical compatibility register contains 15,903 unique ROM hashes; these release regressions do not constitute a new all-ROM sweep or full-game, physical display/audio or peripheral certification.

## v0.4.1 — expanded compatibility and mapper qualification

See [initial source qualification](V041_QUALIFICATION.md), the [expanded follow-up results](COMPATIBILITY_FOLLOWUP_RESULTS.csv), and the [complete cumulative compatibility register](COMPATIBILITY.md). The earlier source-only qualification is retained as historical evidence; the current source incorporates the later expanded startup verification.

## v0.4.0 — desktop and performance qualification

Ordinary portable-LTO and profiled actual executable tests reproduced 147/147 AccuracyCoin independently in strict and enabled-unlisted modes, matching reference RAM and framebuffer SHA-256. Native qualification: 142/142 configured tests; seven explicit fixture-dependent or separately scoped exclusions. The full workspace and extended-device UI checks passed, and both builds produced 3,450 exact per-frame clock, RGB, PCM and state rows. Three alternating headless trials per workload gave 36/36 exact output signatures. All 7,680 measured native-rate forward and reverse frames were presented. See [accuracy](ACCURACY.md), [desktop qualification](UI_OVERHAUL_PROGRESS.md) and [performance](PERFORMANCE_PERF005.md) for scope and limits. Startup status remains cumulative and unchanged; physical target-machine display/audio and peripheral acceptance remain outstanding.


<a id="cp149--v033-release-candidate"></a>
## v0.3.3 release candidate

Supersedes the unpublished CP148 version proposal; the planned v1.3.3 is now v0.3.3 (major number only). The only C++ changes are the core and About-screen version strings. Verified unchanged compilation inputs before reusing CP148 optimized core objects, rebuilt the version translation unit and relinked the native frontend. Fresh optimized AccuracyCoin probe: 6,000 NTSC frames, exact SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147); virtual desktop 18/18, arcade 25/25, runtime storage and resume integration passed. The 103/103 ROM-free regression ledger is carried forward from CP148, not freshly rerun. All prior CSV registers and historical changelog entries are byte-identical. No full ROM collection resweep, physical desktop or hosted CI verification. No GitHub modification.

<a id="cp148--release-preparation"></a>
## Release preparation

CP148 was a release-preparation pass (its proposed public label was subsequently superseded). The release candidate is a version-number reset of the independently verified CP147 source, not an older emulator. Historical release and checkpoint records below remain intact. Core API 24 and save-state format 28 are unchanged. No new ROM verdicts; the entire compatibility and diagnostic CSV archive is byte-identical to CP147 (except the new CP148 regression ledger). The fresh local verification is scoped to a native Linux x86-64 build: 103/103 ROM-free tests, AccuracyCoin 147/147 (6,000 NTSC frames, final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`), desktop UI 18/18 and arcade UI 25/25 using SDL dummy video/audio, isolated runtime storage checks and resumable startup integration. [Regression ledger](CP148_REGRESSION_RESULTS.csv). No fresh full-collection resweep, physical-display or full-game certification. Both native non-LTO and default optimized LTO builds completed; optimized runtime-storage and virtual desktop/arcade tests also passed. The optimized AccuracyCoin probe reproduced the same exact 6,000-frame framebuffer SHA-256. GitHub publication remains pending authorization.

## Historical v1.3.1 startup resweep (December 13, 2026)

All 1,158 initially non-passing originals were retested across three batches. SHA-256 identities and original dump labels were preserved. The full register contains 10,783 unique ROM hashes. Results: 77 new passes, three additional failure refinements and 1,078 unchanged statuses. No confirmed bad-ROM labels were removed. Prior PASS originals were carried forward.

| Status | Before resweep | After v1.3.1 resweep |
|---|---:|---:|
| PASS | 9,625 | 9,702 |
| GRAPHICS_FAIL | 112 | 113 |
| LOAD_FAIL | 188 | 187 |
| INCONCLUSIVE | 774 | 697 |
| BAD_ROM | 84 | 84 |

[Full resweep evidence](STARTUP_RESWEEP.csv) · [Changed verdicts](STARTUP_VERDICT_CHANGES.csv) · [Current register](ROM_STATUS.csv)

## v1.3.1 hardware and diagnostics

- AccuracyCoin: 6,000 NTSC frames, Start held at 301–305; exact final native framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147).
- Five original DualSystem pairs reproduced split/combined video, PCM, CPU and shared RAM comparisons. Mahjong RGB identification corrected. Asymmetric Raid board tests used synthetic data only.
- Four protected original arcade images reproduced 40 historical framebuffer samples; Namco 126/127 models remain partial.
- FFE synthetic register matrix and three documented 4M disk layouts verified; no verified original Magic Card 4M game in the available collection. See [FFE scope](FFE_PLAY_MODE_COMPLETENESS.md).
- All 25 header and 14 embedded profiles have original-identity and mutation-rejection coverage. Startup comparison uses exact same-title reference samples. Embedded profiles are not proof of wrapper hardware accuracy.
- Primary, PAL and FDS diagnostic counts are cumulative. See [accuracy register](ACCURACY.md).

## v1.3.1 release validation

Release verification distinguishes ROM-free tests from original-ROM integration and historical diagnostics. Physical hardware, full-game completion, analog A/V and unresolved original files are not certified. The public build does not require private game or firmware data.

| Release validation (local Debian 13 x86-64) | Result |
|---|---|
| Fresh non-LTO Linux build | PASS |
| Optimized LTO core build and executable link | PASS |
| ROM-free regression executables (non-LTO) | 92/92 |
| AccuracyCoin reference (both build configurations) | 147/147 |
| Desktop UI (both build configurations) | 18/18 |
| Arcade UI (both build configurations) | 25/25 |
| Runtime storage (both build configurations) | PASS |
| Public documentation/register reconciliation | PASS |

The 92 ROM-free executables include identity-profile negative controls. Original-image positive controls were verified separately during the compatibility resweep. No proprietary fixture is required in public CI. Local Debian packages are not a substitute for the Ubuntu 24.04 CI artifact.

<a id="cp122--development-version-132-dev"></a>
### Development version 1.3.2-dev

Four FDS cartridge PCB families and a separately scoped historical mapper 100 implementation added; 13 verified exact-identity startup passes (91/91 matching samples), 9715/10783 cumulative. Final non-LTO desktop build, 95/95 synthetic regression executables (one stale SRAM test directory required clean rerun), exact AccuracyCoin 147/147. No full collection retest or LTO/physical hardware acceptance. See [conversion support](CONVERSION_SUPPORT.md) and [verdict evidence](CONVERSION_VERDICT_CHANGES_CP122.csv).

<a id="cp123--broader-problem-rom-development"></a>
### Broader problem-ROM development

13 original SHA-256 identities executed before/after (1200 frames each); four Karaoke Studio startup passes, 81/81 unchanged frame samples across nine other graphics failures. All four new passes repeat at 600 frames (28/28 matching samples). Exact AccuracyCoin 147/147 reference; fresh non-LTO build plus final mapper correction/relink; 96/96 regression executables after updating stale hardcoded API version expectation. No full collection or LTO retest. See [Bandai Karaoke Studio mapper 188 — data register](PROBLEM_SWEEP_CP123.csv).

<a id="cp124--chr-ram-and-mapper-34-conversions"></a>
### CHR RAM and mapper 34 conversions

38 original problem identities replayed, 14 additional verified startups; 98/98 matching experimental samples across those 14. See [CHR RAM and legacy mapper 34 conversions](PROBLEM_SWEEP_CP124.md). Prior diagnostic results remain cumulative.

<a id="cp125-development-verification"></a>
## Legacy multicart and GxROM compatibility

Three new original startup passes (one 32-slot multicart and two mapper 66 images). 98/98 ROM-free tests and exact AccuracyCoin reference passed. 45 control ROMs matched 315/315 samples; 20 unchanged problem images matched 140/140 samples. This was an incremental non-LTO build, not full gameplay or physical validation. [Legacy multicart and GxROM compatibility](PROBLEM_SWEEP_CP125.md).

<a id="cp126-development-verification"></a>
## Legacy mapper 227 collection and Namco conversions

Three additional original startup passes, 32/32 multicart slots, 18/18 Namco sibling framebuffer samples. 66 problem and 23 control images replayed; 287 unchanged problem samples and 161 control samples match. See [Legacy mapper 227 collection and Namco conversions](PROBLEM_SWEEP_CP126.md).

<a id="cp127-development-verification"></a>
## Exact payload audit and extended startup verification

100 ROM-free regressions and exact AccuracyCoin 147/147 reference reproduced; 16 extended original runs and 22/22 reference matches across two new passes. See [Exact payload audit and extended startup verification](PROBLEM_SWEEP_CP127.md).

<a id="cp128-development-verification"></a>
## Independent [p2] NROM archival mirroring corrections

One additional startup PASS (Pooyan [p2]), one existing PASS graphics repair (Gyrodine [p2]); exact archival mirroring profiles, final 100/100 ROM-free regressions and exact AccuracyCoin reference. See [Independent [p2] NROM archival mirroring corrections](PROBLEM_SWEEP_CP128.md).

<a id="cp129-development-verification"></a>
## Legacy JF/GxROM conversion latch

CP129: five exact-image partially redirected JF conversions (mapper 66 archival profile) match canonical mapper 140 startup at 20/20 sampled frames each. Standard GNROM unchanged; new synthetic latch/reset/save-state regression; 101/101 ROM-free executables and exact 6,000-frame AccuracyCoin reference preserved. API 24/state 28 unchanged. See [Legacy JF/GxROM conversion latch](PROBLEM_SWEEP_CP129.md).

<a id="v132-release-preparation-cp130-december-13-2026"></a>
## v1.3.2 release preparation (December 13, 2026)

| Local Debian 13 x86-64 validation | Result |
|---|---|
| Fresh non-LTO core and desktop build | PASS |
| Fresh optimized LTO core and desktop link | PASS |
| ROM-free regression executables (fresh non-LTO) | 101/101 PASS |
| AccuracyCoin 6,000-frame reference (non-LTO and LTO) | Exact match, 147/147 reference |
| Desktop UI self-test (both builds) | 18/18 PASS |
| Arcade UI self-test (both builds) | 25/25 PASS |
| Runtime storage test (both builds) | PASS |
| Markdown/CSV register reconciliation and source hygiene | PASS |

The cumulative compatibility register is unchanged from CP129: 9,747 PASS, 97 graphics failures, 187 load failures, 668 inconclusive, 84 confirmed damaged originals (10,783 total). No new ROM verdicts or hardware behavior changes in release preparation. The exact diagnostic ROM SHA-256 and framebuffer reference are in [Accuracy](ACCURACY.md). Physical display/audio/controller testing, a full diagnostic/ROM-collection resweep and official Ubuntu 24.04 CI execution remain outstanding. The source is prepared for publication but no GitHub action, tag or release has been created by this preparation.

<a id="cp131-local-development-verification"></a>
## Exact-image cold-start profile investigation

One new startup-equivalent PASS (YY-SMB2 B1 [a1]), automatic exact SHA-256 zero-RAM profile; five exact movement replay matches, five explicit override matches and five unchanged sibling-control matches. Title-logo defect remains. Fresh baseline non-LTO build, final incremental core/desktop link, targeted identity regression and exact AccuracyCoin 6,000-frame reference PASS. Other historical regressions not recertified here. See [Exact-image cold-start profile investigation](PROBLEM_SWEEP_CP131.md).

<a id="cp132-local-development-verification"></a>
## MMC1/MMC3 archival conversion development

Two new exact-image mapper-100 conversion profiles; 20/20 framebuffer samples match explicit header experiments. Fresh baseline and final 101/101 isolated ROM-free regressions, non-LTO desktop build and exact final AccuracyCoin 6,000-frame hash PASS. See [MMC1/MMC3 archival conversion development](PROBLEM_SWEEP_CP132.md).

<a id="cp133-local-development-verification"></a>
## Structured cartridge load diagnostics and complete failure audit

All 187 LOAD_FAIL originals replayed with structured reasons; fresh non-LTO native build, all 101 ROM-free regression executables and exact 6,000-frame AccuracyCoin reference PASS. No new startup verdicts. [Audit and limits](LOAD_DIAGNOSTICS_CP133.md).

<a id="cp134-local-development-verification"></a>
## Targeted historical MMC3 conversion recovery

Eight new exact-image legacy mapper-100 startup passes, 170 final framebuffer samples checked against experimental or baseline results, 101/101 ROM-free tests, native build and exact AccuracyCoin reference PASS. [evidence and scope](PROBLEM_SWEEP_CP134.md).

<a id="cp135-local-development-verification"></a>
## Focused graphics investigation and proven truncation triage

Native build PASS; 15 default and ten completed alternate RAM replays; 64 existing verified truncation findings reconciled. Core unchanged, historical regression/AccuracyCoin carried forward. [scope](PROBLEM_SWEEP_CP135.md).

<a id="cp136-local-development-verification"></a>
## Targeted UxROM/CNROM conversions

Native non-LTO build and final desktop relink PASS; 101/101 isolated ROM-free regression executables and exact 6000-frame AccuracyCoin reference reproduced. Four additional startup passes; 15 final problem replays and 90 framebuffer comparisons. [scope](PROBLEM_SWEEP_CP136.md) · [Regression ledger](CP136_REGRESSION_RESULTS.csv).

<a id="cp137-local-development-verification"></a>
## Targeted homebrew startup and CNROM investigation

Native non-LTO desktop build and headless probes passed; two new startup passes, 58 completed replays. No hardware changes; prior CP136 AccuracyCoin and regression results carried forward. [Targeted homebrew startup and CNROM investigation](PROBLEM_SWEEP_CP137.md).

<a id="cp138-local-development-verification"></a>
## Bandai EEPROM open-drain acknowledgment

Fresh native build, 102/102 ROM-free regressions, exact AccuracyCoin 6,000-frame reference. Three new mapper-16 startup passes via resolved SDA acknowledgment correction. [Scope](PROBLEM_SWEEP_CP138.md) · [Regression ledger](CP138_REGRESSION_RESULTS.csv).

<a id="cp139-local-development-verification"></a>
## Bandai board metadata, long-intro verification and mapper 163

Fresh native build, 103/103 ROM-free tests, exact 6,000-frame AccuracyCoin reference. Two startup passes. Mapper 163 synthetic board/loader verified; no verified original mapper 163 title yet. [Scope](PROBLEM_SWEEP_CP139.md) · [Regression ledger](CP139_REGRESSION_RESULTS.csv).

<a id="cp140-local-development-verification"></a>
## Targeted copier and Namco board investigations

Fresh native non-LTO build, 103/103 ROM-free regressions and exact AccuracyCoin 6,000-frame reference PASS. One new mapper-12.1 startup pass; 35 completed replays/210 samples. [Scope](PROBLEM_SWEEP_CP140.md) · [Regression ledger](CP140_REGRESSION_RESULTS.csv).

<a id="cp141-local-development-verification"></a>
## Legacy Vs. VRC1 arcade configuration

Incremental native build/link passed; 103/103 fresh ROM-free regressions and exact AccuracyCoin 6,000-frame reference. Four verified Vs. VRC1 startup corrections; 29 completed replays/258 samples. [Scope](PROBLEM_SWEEP_CP141.md) · [Regression ledger](CP141_REGRESSION_RESULTS.csv).

<a id="cp142-local-development-verification"></a>
## Resumable targeted triage

Targeted native headless probe link and execution passed. Resumable startup tooling integration test passed. 39 completed replays and 266 framebuffer samples; no verdict changes. Core and frontend source identical to CP141; prior accuracy/regression results carried forward. [Scope](PROBLEM_SWEEP_CP142.md).

<a id="cp143-local-development-verification"></a>
## Legacy Vs. console metadata corrections

Fresh non-LTO headless core build and final candidate link passed. 103/103 ROM-free regressions and exact 6000-frame AccuracyCoin reference; resumable startup integration test passed. Three verified original Vs. metadata startup corrections, 35 bounded replay attempts and 304 framebuffer samples. Native desktop link, original-ROM UI preview, Arcade UI 25/25 and Desktop UI 18/18 passed under Xvfb/dummy audio; physical tests outstanding. [Scope](PROBLEM_SWEEP_CP143.md) · [Regression ledger](CP143_REGRESSION_RESULTS.csv).

<a id="cp144-local-development-verification"></a>
## Exact duplicated mapper-245 PRG geometry correction

23 isolated 1200-frame runs and 184 native framebuffer digests. Native Linux link, virtual Arcade UI 25/25, Desktop UI 18/18, original UI preview, resume integration and documentary validator passed. Exact original geometry correction, eight matching reference frames, 80/80 unaffected samples, 103/103 ROM-free regressions and exact 6000-frame AccuracyCoin reference. [Scope](PROBLEM_SWEEP_CP144.md) · [Regression ledger](CP144_REGRESSION_RESULTS.csv).

<a id="cp145-local-development-verification"></a>
## FFE trainer and 2M PRG geometry corrections

Two exact FFE metadata corrections; 49 isolated completed 1200-frame replays/392 digests. 152/152 unaffected pre/post samples, 16/16 explicit-header reference samples. Native non-LTO link, virtual Arcade UI 25/25, Desktop UI 18/18, preview, resumable testing and documentary validation passed. Fresh 103/103 ROM-free regressions and exact AccuracyCoin reference. [Scope](PROBLEM_SWEEP_CP145.md) · [Regression ledger](CP145_REGRESSION_RESULTS.csv).

<a id="cp146-local-development-verification"></a>
## FFE inverted UNROM initial latch configuration

One exact FFE mode-3 startup correction. 29 completed isolated replays, 232 framebuffer digests, 104 unaffected matching samples, eight matching explicit-header samples. Fresh 103/103 ROM-free regressions, exact 6000-frame AccuracyCoin reference, native non-LTO link, virtual Arcade UI 25/25, Desktop UI 18/18, resume and documentary validation passed. [Scope](PROBLEM_SWEEP_CP146.md) · [Regression ledger](CP146_REGRESSION_RESULTS.csv).

<a id="cp147-local-development-verification"></a>
## Bank-aligned LOAD_FAIL investigation

One exact MMC3 PRG count correction; six original images with exact same-header nonzero-containing contiguous deletions proven against complete passing references. 115 original loader comparisons (39 problem, 76 references), 114 unchanged; 22 isolated startup replays with 176 framebuffer hashes and 80 unaffected samples. Fresh 103/103 ROM-free regressions, exact AccuracyCoin 147/147, native Linux link, virtual Arcade UI 25/25 and Desktop UI 18/18, resume and documentary validation. [Scope and evidence](PROBLEM_SWEEP_CP147.md).

<a id="cp151-local-development-verification"></a>
## 512-byte loader discrepancy investigation

Native non-LTO Linux build passed. Sixteen hash-verified original loader replays, one same-header 512-byte deletion proven, three header-mismatched exact payload deletion relations retained unresolved. Documentary and source hygiene validation passed. Prior accuracy and regression scores carried forward, not rerun. [Scope and evidence](PROBLEM_SWEEP_CP151.md).

<a id="cp152-local-development-verification"></a>
## Mapper 184 archival CHR layout recovery

38 isolated 600-frame headless runs, two exact original layout recoveries with six of six matching reference framebuffers each, 102 unchanged baseline/final frames for 17 other originals and controls. Fresh exact 147/147 AccuracyCoin, three targeted ROM-free test executables, two original profile and cartridge-state checks. Incremental native core link and documentary validation passed; remaining regression tests and desktop relink not repeated. [Scope and evidence](PROBLEM_SWEEP_CP152.md).

<a id="cp153-local-development-verification"></a>
## Passive startup sweep, batch 1

CP153: 30 original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. 614 of the original 644 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP153.md). 510 framebuffer samples; unchanged core.

<a id="cp154-local-development-verification"></a>
## Passive startup sweep, batch 2

CP154: 100 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. Cumulative 130/644 tested; 514 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP154.md). 1,700 framebuffer samples; unchanged core; fresh headless build.


<a id="cp155-local-development-verification"></a>
## Partial full-list passive startup sweep

CP155: 12 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. All 514 pending identities were retrieved and hash-matched, but local execution throughput prevented completing the requested full batch. Cumulative 142/644 tested; 502 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP155.md). 204 framebuffer samples; unchanged core; native headless probe rebuilt. Resumable sweep orchestration regression passed.

<a id="cp156-local-development-verification"></a>
## Extended passive startup sweep, first continuation

CP156: 121 additional original inconclusive ROMs completed the 30-second passive startup sweep; one new PASS (Flying Warriors (U) [b1], matching known-good reference). Cumulative 263/644 tested; 381 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP156.md). 2057 framebuffer samples; unchanged core; native headless build and resume-tool regression passed.

<a id="cp157-local-development-verification"></a>
## Extended passive startup sweep, second continuation

CP157: 146 additional original inconclusive ROMs completed the 30-second passive startup sweep; nine new PASS (two each of Ultima - Exodus, Batman 3, Batman Returns and Bram Stoker’s Dracula, plus Hissatsu Shigoto Nin; all 17/17 exact reference frames). Cumulative 409/644 tested; 235 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP157.md). 2482 framebuffer samples; identical headless probe SHA-256 and unchanged core; resume regression passed.

<a id="cp158-local-development-verification"></a>
## Completed extended passive startup sweep

CP158: 235 additional original inconclusive ROMs completed the 30-second passive startup sweep; 6 new PASS. Cumulative 644/644 tested; 0 remain untested under this protocol. [Evidence](INCONCLUSIVE_SWEEP_CP158.md). 3995 framebuffer samples; unchanged core; identical headless probe and successful resume-tool regression.

<a id="cp159-local-development-verification"></a>
## Graphics failure recovery and confirmed original corruption

Five exact archival CHR layout recoveries; three confirmed damaged originals. All 85 original graphics failures freshly replayed; five corrected originals match all 40 reference frame hashes; ten controls match all 70 samples. Clean native headless build, 103/103 ROM-free regressions and exact 147/147 AccuracyCoin result. [Evidence](PROBLEM_SWEEP_CP159.md).

<a id="cp160-local-development-verification"></a>
## Whole-cartridge graphics recovery and verified missing data

CP160: all 77 prior graphics failures freshly replayed; six exact-image bank/socket-order recoveries and 16 independently proven damaged originals. [Evidence](PROBLEM_SWEEP_CP160.md). All 462 baseline samples reproduced CP159; 52 post-fix reference samples matched; exact AccuracyCoin 147/147 and 103 ROM-free regression executables passed.

<a id="cp161-local-development-verification"></a>
## Copier metadata, long-intro verification and CHR damage isolation

CP161: one FFE copier-board startup recovery, one long-intro false positive resolved, 17 proven defective originals (including one faulty software conversion); two partially improved copier cases remain open. [Evidence](PROBLEM_SWEEP_CP161.md). Exact AccuracyCoin 147/147 framebuffer reproduced; all four copier originals passed state replay.

<a id="cp162-local-development-verification"></a>
## Interrupted graphics pass recovered and verified

CP162: recovered one archival CHR layout and classified six independently proven damaged originals; graphics failures 36 → 29. [Evidence](PROBLEM_SWEEP_CP162.md). Exact AccuracyCoin 147/147 framebuffer reproduced; Predator state replay matched video and audio.

<a id="cp163-local-development-verification"></a>
## Inconclusive startup recovery

CP163: 56 startup recoveries (33 exact archival bank views and 23 input-driven startups) and 18 independently supported damaged originals; inconclusive 628 → 554. [Evidence](PROBLEM_SWEEP_CP163.md). Exact AccuracyCoin 147/147 framebuffer reproduced; All 103 regression tests passed; representative archival-profile state replay matched video and audio.

<a id="cp164-local-development-verification"></a>
## Extended startups and exact board/archival profiles

CP164: 26 startup recoveries (15 exact metadata/archival profiles and 11 extended interactive starts), one demonstrated graphics failure; inconclusive 554 → 527. [Evidence](PROBLEM_SWEEP_CP164.md). Exact AccuracyCoin 147/147 framebuffer reproduced; All 103 regression tests passed; four representative profile save-state round trips matched post-restore framebuffers.

<a id="cp185-prerelease-verification"></a>
## Startup recovery and source integrity

[Checkpoint report](PROBLEM_SWEEP_CP185.md) · [AccuracyCoin decoded results](CP185_ACCURACY_COUNT.json) · [109 ROM-free and supporting checks](CP185_FULL_REGRESSIONS.csv).
