# CipherNES v0.4.1 — Hardware accuracy and diagnostics

The optional v0.4.2 development [Demo Boy II configuration](DEMO_BOY_II.md) has a separate device evidence record. Its two original firmware wrappers and interactive captured display do not alter strict NES compatibility or imply physical device timing certification. The [development qualification](DEMO_BOY_II_QUALIFICATION.md) records the latest 193/193 configured ROM-free tests and both exact 147/147 AccuracyCoin runs.

[Documentation](README.md) · [Reproduction harnesses](../tests/accuracy/README.md)

## AccuracyCoin — 147 / 147

The initial v0.4.1 source qualification reproduced 147/147 in strict and enabled-but-unlisted mode with exact final native framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`; 176/176 configured ROM-free cases passed. See [v0.4.1 qualification](V041_QUALIFICATION.md). The incorporated [Core and expanded startup qualification](CP007_QUALIFICATION.md) subsequently recorded 181/181 native regressions and 147/147 in both modes. TAS import is a frontend-only change; see [movie playback](TAS_PLAYBACK.md). The following earlier v0.4.0 qualification and historical external diagnostics remain distinct.

Fresh 6,000-frame tests on ordinary portable-LTO and profile-guided v0.4 qualification builds reproduced **147/147** in strict and enabled-but-unlisted Compatibility Mode, with identical reference RAM and final framebuffer SHA-256. The full configured native suite passed **142/142**; four original-cartridge-dependent and three separately scoped checks are explicitly excluded. Independent frontend checks passed 172 workspace, 24 desktop, 25 arcade, 37 extended-input, 16 Power Pad and 29 Family BASIC cases, plus controller/TAS/NSF/runtime/storage/artwork checks. Game and music library tests passed 30/30 and 11/11, respectively. A further 3,450 per-frame clock/PCM/RGB/serialized-state rows matched the qualified baseline. See [performance validation](PERFORMANCE_PERF005.md) and [desktop qualification](UI_OVERHAUL_PROGRESS.md).

The original 310-entry external diagnostic register is historical and cumulative. The [combined diagnostic image register](#combined-diagnostic-image-register) includes the subsequent extended and generated phase fixtures by unique executable hash. The release qualification does not represent a fresh complete external sweep, a new startup compatibility verdict or physical accessory/display acceptance.

All 147 scored NTSC tests in AccuracyCoin by Chris Siebert pass. The v1.2.3 release candidate (verification record 58, fresh non-LTO and LTO builds) and earlier preparation build (verification record 44) and historical v1.2.2.1 baseline (verification record 25) reproduce the original reference framebuffer, as did earlier v1.2, v1.2.1 and v1.2.2 builds; AccuracyCoin is one file in the extended register, not 147 additional files.

| Validation | Result |
|---|---|
| ROM | `AccuracyCoin.nes` |
| SHA-256 | `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622` |
| Scored tests | **147 / 147 (100%)** |
| Failed / skipped | 0 / 0 |
| Target | NTSC |
| Core API / game state format | 25 / 32 (extended devices; ordinary states retain 28–31) |
| Historical final native framebuffer SHA-256 | `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f` |

![Actual CipherNES AccuracyCoin reference results screen](../assets/screenshots/accuracycoin-147-of-147.png)

AccuracyCoin does not establish complete hardware accuracy. The screenshot is the historical reference, not a new capture from the release.

<details>
<summary>Reproduction and provenance</summary>

- Original v1.1 reference source: release commit [`db77ef9`](https://github.com/HodgkinsStudios/CipherNES/commit/db77ef9322543b33351a5e0f912c1befecf145be).
- Original v1.1 reference archive SHA-256: `abe3eb5fc04982b2e5ed35d96cd72391c49a31cd11664239422d3cd0b6b29c4d`.
- AccuracyCoin source archive revision: `fa5e13463e497626cc3c460662f9d56a08d75603`.
- Test ROM SHA-256: `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.
- Linux non-LTO builds, default power-on profile and isolated runtime. The v1.1.1 regression includes the Zapper implementation; standard controllers were selected. Headless API ran 6,000 frames with Start held during frames 301–305 to invoke the full suite. Audio generation was enabled and samples drained.
- v1.2.2 final native framebuffer at 6,000 frames: `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. Earlier reference matched at frames 4,800, 5,400 and 6,000. Capture is native 256×240 output enlarged 3× with nearest-neighbor scaling, without retouching.
- Screenshot SHA-256: `4c5992259b15134eb9c694c1a18e7637bb6568502ef3320ba122538b98085b7b`.

</details>


## Super Mario Bros.: 56.839-second TAS replay

CipherNES 0.4.1 development replayed the ratnes project’s **3,416-frame Super Mario Bros. movie** on the matching NTSC World cartridge image. The timed segment runs from the first Start input at boundary 40 to victory at boundary 3,456: **3,416 NTSC intervals, or 56.839 seconds**. This is not the length of the entire file: the FM2 contains 6,057 source rows, of which one neutral lead row is consumed and **6,056 intervals execute**. Counting from power-on, the first completed interval satisfying the run’s victory condition was **3,456** (RAM `$0770 = 2` and `$075F = 7`). The remaining input holds the ending long enough to inspect it.

![Super Mario Bros. closing message supplied by the project owner](../assets/screenshots/tas-mario-3416-ending.png)

*Updated ending screenshot supplied by the project owner. The earlier independent replay capture at executed boundary 6,056 is retained as [qualification evidence](../assets/screenshots/tas-mario-3416-victory.png).*

**Independent check.** With zero-initialized RAM, CipherNES matched the CPU RAM recorded by two locally built ratnes revisions, [`eaa6160`](https://github.com/mikolalysenko/ratnes/commit/eaa616006a6def7265db682e74feafd2327b9e65) and [`0fdd40b`](https://github.com/mikolalysenko/ratnes/commit/0fdd40b49479d6fecdf18e89c2561c63beebe817), byte for byte at all 6,056 executed boundaries: **12,402,688 bytes** (2,048 per interval). Ordinary power-on RAM reached victory at the same boundary but produced a different RAM stream. Agreement here concerns this cartridge, input file, startup profile and CPU RAM observation; it does not prove whole-machine equivalence, independent hardware timing or sync for other movies.

| Reproduction identity | SHA-256 |
|---|---|
| Complete loaded Super Mario Bros. (World) cartridge image | `0b3d9e1f01ed1668205bab34d6c82b0e281456e137352e4f36a9b2cfa3b66dea` |
| Supplied FM2 (`mario-3416.fm2`; 139,546 bytes) | `1bf7fefecce9ec603baccada5c25d371f4add1404445a85749592ff40ba11d4e` |
| CipherNES / ratnes zero-RAM trace | `6a4b8c13188ca20e723f52f4064ae88000c14b3b9f3c5bf4a834c50a78279d74` |
| CipherNES ordinary power-on RAM trace | `88abc52f811ac4c82827ef300bbd68d2dba0fc7ea0874db785175a61c646549a` |
| Earlier independently captured CipherNES closing screen (1488×820 PNG) | `01f9d0a5a48bdb54698c226523125a741b80e1d6d8dadae488e2f169c7add49d` |

**Credits.** The FM2 author field names **ratnes**. The movie and reference emulator are from [Mikola Lysenko’s ratnes project](https://github.com/mikolalysenko/ratnes/tree/eaa616006a6def7265db682e74feafd2327b9e65); CipherNES independently replayed the input, it did not create the speedrun. [Upstream’s movie credits](https://github.com/mikolalysenko/ratnes/blob/eaa616006a6def7265db682e74feafd2327b9e65/README.md#tas-research-and-credits) recognize HappyLee’s World 1-1 bonus-room routing and MrWint’s `smb-opt` for the 1-2 mushroom search; upstream does not identify the contributor of the side-pipe-to-flag segment. The [pinned run notes](https://github.com/mikolalysenko/ratnes/blob/eaa616006a6def7265db682e74feafd2327b9e65/runs/README.md#1-super-mario-bros--mario-3416fm2-3416-frames-056839) describe its timing and route. This is the 3,416-frame movie, not the separate 3,389-frame result.

For reproduction commands, see [TAS Studio qualification](TAS_STUDIO_VALIDATION.md). The ROM, FM2 and raw RAM traces are not included.

## v0.4.1 development — video presentation options

After the custom palette and sprite-limit source changes, the configured native regression list from the expanded qualification plus two new synthetic tests passed **183/183**. Fresh 6,000-frame AccuracyCoin runs in strict and enabled-but-unlisted mode each returned **147/147**, identical native RGB and RAM hashes. The same results and hashes were obtained with **both video options enabled** using the isolated [core API probe](../tests/accuracy/video_options_accuracy_probe.cpp); its presentation hash differed, as expected. The new sprite test includes 16 NROM/MMC3 crowded-scene matrices, a 64th 8×16 sprite, hardware and extra-sprite priority, clipping, flips, a passive-mapping fallback, and byte-identical hardware PPU/mapper state with the enhancement selected. The palette test covers bank mapping, grayscale, PAL border and canonical output/state parity. These are presentation-option checks, not new commercial compatibility verdicts. See [video enhancements](VIDEO_ENHANCEMENTS.md).

## Extended diagnostic baseline — December 2026

A separate [filename-searchable diagnostic baseline](NEW_TEST_BASELINE.md) records tests on the unchanged v0.4.1 development source. [Current development results](NEW_TEST_PROGRESS.md) report 192/192 configured native regressions, actual dual Legacy 147/147 AccuracyCoin, all four optional measured-position 147/147 runs, 65/65 RAMBO-1 guest checks and 34/35 geometry fixtures. The [current filename/hash register](NEW_TEST_CURRENT_FILES.csv) preserves the 145 historical configurations and six additional hardware configurations; the [separate phase register](NEW_TEST_PHASE_RESULTS.csv) records 1,106/1,106 original authored cases in supported measured/reference configurations. Analog, alternative hardware-revision and unsupported geometry criteria remain separate and unqualified. These run and subtest denominators are not added to the historical register or AccuracyCoin total. The separate [combined image register](#combined-diagnostic-image-register) deduplicates executable hashes across the source registers.

## Combined diagnostic image register

| Diagnostic collection (unique SHA-256) | Recorded pass | Scoped pass | Fail | Load rejected | Manual pending | Unverified | Total |
|---|---:|---:|---:|---:|---:|---:|---:|
| Historical primary (NTSC-focused) | 271 | 0 | 4 | 0 | 0 | 14 | 289 |
| Historical PAL | 15 | 0 | 1 | 0 | 0 | 0 | 16 |
| Historical FDS | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| Additional extended diagnostics | 48 | 24 | 3 | 1 | 50 | 0 | 126 |
| Additional generated timing fixtures | 0 | 279 | 0 | 0 | 0 | 0 | 279 |
| **Total** | **336** | **303** | **8** | **1** | **50** | **14** | **712** |

The [combined SHA-256 image register](DIAGNOSTIC_IMAGE_REGISTER.csv) reconciles every executable identity in the five published source registers: [primary NTSC](TEST_ROM_RESULTS.csv), [PAL](PAL_TEST_ROM_RESULTS.csv), [FDS](FDS_TEST_ROM_RESULTS.csv), [extended file/configuration](NEW_TEST_CURRENT_FILES.csv) and [measured timing phases](NEW_TEST_PHASE_RESULTS.csv). It records one row per distinct executable image, not one row per subtest, filename alias, benchmark run, physical criterion or source generator.

- The original 310 file entries contain 307 unique hashes. The current per-file verdicts in the source registers are 291 PASS, 5 FAIL and 14 UNVERIFIED; three duplicate primary hashes are PASS. The old 240-PASS primary summary is superseded by the 274-PASS row-level register below.
- The 151 extended configuration rows cover 135 distinct images. Nine are already in the historical register, leaving 126 additional images. The two `MATCH_NATIVE` identities are among those overlaps. Multiple hardware configurations of the same image are not additional images.
- The 1,106 phase configurations cover 284 distinct executable hashes. Five original console diagnostics are already counted in the historical and extended registers; the other 279 hashes are generated timing fixtures with `PASS_SCOPED` results (201 clock-edge, 75 evaluator-stop, two directed INC/INC,X and one CNROM bank-latch image).
- The baseline file and supplemental revision, deferred-scope and RAMBO-1 registers add no new executable identities. Baseline Python generator hashes are not executable ROM images. All 147 AccuracyCoin test results and the 65 RAMBO-1 individual checks remain separate subtest denominators.

For a repeated hash, this inventory assigns the earliest source collection and its recorded file verdict, while retaining later source-specific statuses and configuration counts in the CSV. All overlapping historical images have a recorded PASS; later scoped or native-match evidence does not replace that verdict or establish additional image passes. `PASS` reflects each register's documented criterion, which may itself be scoped. `PASS_SCOPED` is explicitly scoped in the extended/phase registers. Three alternate physical board failures are retained among the eight failures, the unsupported NROM geometry remains a load rejection, 50 physical/acoustic criteria remain pending and 14 historical images remain unverified. No status was changed merely to reconcile counts, and no new test-ROM sweep was performed.

## Verification scope

CP185 independently decoded 147/147 result rows from emulated RAM with zero skips or failures. The corrected PPU presentation changes the framebuffer, not the decoded result. See [decoded results](CP185_ACCURACY_COUNT.json) and [109 configured headless regressions](CP185_FULL_REGRESSIONS.csv).

CP164, CP163, CP162, CP161 and CP160 local development reproduced the exact 6,000-frame AccuracyCoin 147/147 result and passed 103 assertion-enabled ROM-free regressions. The published v0.3.4 pre-release includes the CP152 and CP159 archival CHR layout corrections. CP159 freshly reproduced the exact AccuracyCoin 147/147 framebuffer reference and passed 103/103 assertions-enabled ROM-free regressions on a native headless non-LTO build. The earlier v0.3.3 release retained the CP147 hardware implementation. CP148 freshly reproduced the exact AccuracyCoin reference (6,000 NTSC frames, both non-LTO and optimized LTO builds) and passed 103/103 assertions-enabled ROM-free regressions. CP149 relinked the optimized version-only build and freshly reproduced the same AccuracyCoin framebuffer; ROM-free regression counts carry forward from CP148. Historical CP130 v1.3.2 verification covered both non-LTO and optimized LTO cores. The primary diagnostic register is cumulative: 274 PASS, 4 FAIL, 14 UNVERIFIED (274/278 raw scored); PAL 15 PASS, 1 FAIL; FDS 2 PASS with user-supplied firmware. Two TV diagnostics require experimental composite output. These are scoped results, not a universal hardware-accuracy percentage or a new complete diagnostic resweep. See [verification history](VERIFICATION_HISTORY.md).

## Extended test ROM register — NTSC-focused

The v1.2 cartridge/NSF manifest contains **308 entries (305 unique SHA-256 hashes)**, including a distinct nested TV diagnostic. PAL-specific entries are separated from the primary register. The supplied archive also contains two BIOS-dependent FDS diagnostics, which were excluded from this manifest; they are preserved in a separate register below. The older v1.1.1 count of 309 consisted of the earlier inventory including those two FDS files but not the nested TV image. In total, 310 distinct file entries (307 unique hashes) are accounted for across the three registers. All 310 original file hashes were checked against the supplied archive. Counts are by file entry, not independent hardware features.

| Status | Files |
|---|---:|
| **PASS** | **274** |
| FAIL | 4 |
| LOAD_FAIL | 0 |
| UNVERIFIED | 14 |
| UNSUPPORTED_FORMAT | 0 |
| **Total** | **292** |

PASS among recorded scored entries: 274/278 (98.56%) on the intended supported hardware/display profiles, with no remaining loader failures. There are 14 entries with no definitive verdict. These counts match the per-file entries below and the machine-readable NTSC register; the older 240 PASS / 5 FAIL / 47 UNVERIFIED summary was superseded by later documented follow-ups. This is **not** a total hardware-accuracy percentage. verification record 70 automatic IRQ/RGB: 235/241; original verification record 69 profile counts below are historical. The pre-verification record 24 baseline was 206 PASS / 6 FAIL / 1 LOAD_FAIL / 79 UNVERIFIED. Results combine targeted runs on successive v1.2 builds and carried-forward observations, not a fresh full test-ROM resweep on the final release. Full machine-readable history: [NTSC CSV](TEST_ROM_RESULTS.csv).

Verification record 70 verified three color-window raster effects and Litewall5 controller-driven pattern changes. Scope and evidence: diagnostic sweep report. All 55 previously unverified files executed successfully; 51 retained UNVERIFIED at verification record 70.

### Failures and unresolved areas

- Stars SE original ROM remains a scoped FAIL. verification record 29 confirms a persistent frame IRQ loop caused by cartridge initialization; a test-only $4017 inhibit restores animation and sound. No production workaround.

- Two original TV pass/fail variants now satisfy the authored flickering-lettering criterion using optional experimental composite output. Default RGB still fails that criterion; historical standard IRQ/RGB count is 228/237. verification record 69 automatic IRQ/RGB count is 231/237 (targeted retests plus inherited results). Three original MMC3-family tests are now scored PASS on the intended alternate IRQ profile, giving 233/237 with all five scoped results included. No calibrated hardware waveform comparison.
- verification record 68 preserves the three default IRQ failures in historical and scoped CSV columns while scoring intended-profile PASS. Legacy iNES headers cannot identify the IRQ revision. verification record 69 now recognizes the three verified original hashes automatically; use `--mmc3-irq=nec` for other ambiguous ROMs when appropriate. NES 2.0 mapper 4 submappers 1 and 4 select alternate IRQ; MC-ACC retains its separate counter. The MMC6-named diagnostic tests IRQ behavior, not RAM protection; independent synthetic tests cover MMC6 RAM. No automatic inference from filenames.
- Mapper 28 legacy `test28.nes` reports failure #2; independent bank, mirroring and bus-conflict regressions pass. verification record 65 read-only trace and private branch-correction trial isolate inverted legacy checks; original verdict remains FAIL.
- NEStress reports legacy sprite collision/limiter errors. verification record 67 reproduces both in 20 input schedules; a private clean-wait and transparent-background setup reaches both success paths. Historical NES-001 scores match, but exact-hash hardware certification remains unavailable. Dedicated sprite-hit/overflow suites freshly pass; original FAIL retained. No inaccurate workarounds applied.
- LINUS.NSF stalls on PLAY on all 45 tracks; independent Game Music Emu reports illegal instruction and silence. verification record 25 identified a defective PLAY address ($9A8B points inside an instruction; source routine starts $9A7B). A temporary diagnostic header correction restored returning PLAY calls on all 45 tracks and nonzero samples on 43 during 120 frames per track. Original FAIL retained; no emulator workaround. LINUSMUS.NES now passes the scoped source-defined audio/track-change criterion using the existing exact signature normalization (verification record 65).
- Two FDS diagnostics are listed separately below; verification record 50 verified both using a user-supplied 8192-byte BIOS. Remaining demos, audio/calibration tests and peripheral tests lack fully validated criteria; the older paddle test remains unverified.
- The 13 NSF entries include 11 author-scored instruction passes, one scoped six-track music pass and one failure. All 62 tracks were exercised. Original timing is used; custom mixing or clocks are not accuracy tests.

### Method and reproducibility

- Input archive SHA-256: `20234b3eda3774f8ee691ddfe9fe2f263240dab7c641fddf9e86f6e66d4593e3`; nested archives `nes-test-roms-master.zip`, `AccuracyCoin-main.zip`. No ROMs or BIOS are distributed.
- Linux C++17 non-LTO core; isolated working directories and runtime data; default hardware timing. AccuracyCoin runs 6,000 frames, Start held 301–305, audio drained. The final result uses the exact reference framebuffer hash above.
- PASS requires documented terminal signature/result, accepted CRC, explicit screen, independently checked source-defined behavior or a stated scoped functional/measurement criterion. Some PCM thresholds are analyst-selected, not calibrated hardware comparisons. Running or displaying a nonblank image alone is not PASS.
- Release preparation on December 5, 2026: all 32 ROM-free regression executables passed in a fresh build, AccuracyCoin reproduced the exact reference framebuffer, and all 13 original NSF diagnostic logs reproduced the prior result. Eleven instruction files ran up to 600 frames; the two multitrack files ran 180 frames per track. The remaining 278 primary and 16 PAL verdicts are carried forward. The synthetic tests include mapper, DMA, PPU, peripheral, PAL and NSF coverage. Extended NSF formats and expansion audio are synthetic-tested, not exhaustively validated. The packaged optimized Linux executable passed 233 desktop control checks across direct NSF, mixed ZIP and the 45-track NSF via a virtual display and dummy audio. No physical audio or complete commercial resweep.
- Run `bash tests/build_all_regressions.sh`; see [diagnostic harness instructions](../tests/accuracy/README.md). Full CSV history retains original observations, scoped verdict changes, alternate revision tests, and carry-forward annotations. The historical release-verification columns describe v1.2, while later verification record columns describe subsequent targeted results.

### Full primary test-ROM register

| ID | ROM path | SHA-256 | Status | Evidence |
|---|---|---|---|---|
| 000 | `AccuracyCoin-main/AccuracyCoin.nes` | `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622` | **PASS** | Fresh clean-build 6000-frame reference reproduced; 147/147. |
| 001 | `nes-test-roms-master/240pee/240pee-bnrom.nes` | `21f3e85683b32d2a6cea7adc134b7811dc94285c1cef5522df13a186995fb71e` | **PASS** | 240p suite BNROM: title/menu entry, gradient color bar selection and return confirmed by scripted A/B/Down input; scoped digital interaction, not analog calibration. |
| 002 | `nes-test-roms-master/240pee/240pee.nes` | `228a370b32daacec4c95927aa18243a57be2d45d1d038479ba9d4bb19d05985e` | **PASS** | 240p suite NROM: title/menu entry, gradient color bar selection and return confirmed by scripted A/B/Down input; scoped digital interaction, not analog calibration. |
| 003 | `nes-test-roms-master/MMC1_A12/mmc1_a12.nes` | `42f622a8f3c5d352cdffdad7e2fdbc982c9ef97cf83e98ac71230df86cc85fc1` | **PASS** | MMC1_A12/mmc1_a12.asm and author discussion https://forums.nesdev.org/viewtopic.php?t=7050: grayscale bar height responds to delay. At frames 60/180/240/300/600, 16/37/61/84/87 grayscale rows (central 240 pixels, >90% gray), upper edge y135. Delay changed $10 to $50. Functional A12/WRAM scanline counting; not exact cycle/height validation. |
| 004 | `nes-test-roms-master/PaddleTest3/PaddleTest.nes` | `3b4ab0f028e6e977a2e8856aa273e2d3452b8bb761ab7aad5a3f95d30fef6a02` | **PASS** | PASS for the calibrated per-port digital paddle protocol, latch/clock routing, trigger and foreground/NMI interaction against an independent pin model; analog calibration not proved (DIAG014). |
| 005 | `nes-test-roms-master/apu_mixer/dmc.nes` | `036e7a3222f56e7a823b693bae0243e6c8c7ae032defbbd15c8631da468d6ea7` | **PASS** | Between tones max 100 ms RMS -23.58 dB relative to opening tone peak; threshold <= -20 dB, analyst selected. |
| 006 | `nes-test-roms-master/apu_mixer/noise.nes` | `47b637cc911dc4416f55891c67976780e0985b6729b339a3f1db277ef6bd4910` | **PASS** | Noise envelope rises then falls; 1 kHz prominence 2.73 dB above local median; criterion <6 dB, analyst selected. RMS thirds 921/1431/699 counts. |
| 007 | `nes-test-roms-master/apu_mixer/square.nes` | `b16e333a2d3698201fc45c21375507a80981928562d3b10f865e23da3922696a` | **PASS** | Between tones max 100 ms RMS -20.59 dB relative to opening tone peak; threshold <= -20 dB, analyst selected. |
| 008 | `nes-test-roms-master/apu_mixer/triangle.nes` | `3756d4be75126ab51b40e013e60a125e0f6f198307dcfb9612cd4477f6762279` | **PASS** | Between tones max 100 ms RMS -32.94 dB relative to opening tone peak; threshold <= -20 dB, analyst selected. |
| 009 | `nes-test-roms-master/apu_reset/4015_cleared.nes` | `ef83bc2831f0ddb9e563ac5cbcfa21b129f092911ef42adabae7d47b3e990d95` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 010 | `nes-test-roms-master/apu_reset/4017_timing.nes` | `0e6072c6dcee98fb73dc7f3af2e48face78be300e8510515ed48dc75d15c1f13` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 011 | `nes-test-roms-master/apu_reset/4017_written.nes` | `022bd3b45a733179d9a0a9bf0311d09ca81419d7e7434e6f559e42650b39616b` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 012 | `nes-test-roms-master/apu_reset/irq_flag_cleared.nes` | `e2435b213bf21065b7c9c645359500c1c860a7395d12d051232ab14dad1b0bb5` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 013 | `nes-test-roms-master/apu_reset/len_ctrs_enabled.nes` | `e05546cbfaa1414d9193b0212084b324ea6b13130af5f171a34c9e574f5ac373` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 014 | `nes-test-roms-master/apu_reset/works_immediately.nes` | `c750113762ee375319b1bfbf65c457875dbb194649d7e7b3594fba38eb8eefa1` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 015 | `nes-test-roms-master/apu_test/apu_test.nes` | `00d4722bae1c82a14528dd3220462d3fb9ce4b14b8cec996619dea23e07fef0a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 016 | `nes-test-roms-master/apu_test/rom_singles/1-len_ctr.nes` | `aacf86c1d773badd11392e54506a43a06a3dd0b67a4c255909d1daf770a4a1e2` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 017 | `nes-test-roms-master/apu_test/rom_singles/2-len_table.nes` | `c002ff1483b4dfb36a6eb004d49739cd58a2dff16e0bac167d5a7c12235caeeb` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 018 | `nes-test-roms-master/apu_test/rom_singles/3-irq_flag.nes` | `dd888551665937391a2d691b1f96d1858316dbfce4951306146e9e396367f079` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 019 | `nes-test-roms-master/apu_test/rom_singles/4-jitter.nes` | `bff573d72d0f134fe307f0bb8b968b8d2ffdb85e8aadad9c152839068d6db32a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 020 | `nes-test-roms-master/apu_test/rom_singles/5-len_timing.nes` | `4d88f8cc0b21303dc151af4d0f4169d79284634a73082d7ea1ae5cfafedd1e46` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 021 | `nes-test-roms-master/apu_test/rom_singles/6-irq_flag_timing.nes` | `fc1daff82dd1a49c7c1242392ffbf1c6f44fb70156868582117f2a844cc4dffd` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 022 | `nes-test-roms-master/apu_test/rom_singles/7-dmc_basics.nes` | `547324867ee0ba2aa11401001d8d1288530aa4e0ecaaac1667ce79980a388ec1` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 023 | `nes-test-roms-master/apu_test/rom_singles/8-dmc_rates.nes` | `5d9a79a505b37fa277cacc95a362f7e2a56e59ace7a698213d78432cc06a8867` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 024 | `nes-test-roms-master/blargg_apu_2005.07.30/01.len_ctr.nes` | `e1e3a29ab5369ab84a6f5f2f426c64bde86b9a1d26a906739d43fbf624bb8829` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 025 | `nes-test-roms-master/blargg_apu_2005.07.30/02.len_table.nes` | `63cc6a57fae3da5e30df9520d02b723c5b93789e8a6eef6793f876345b245b51` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 026 | `nes-test-roms-master/blargg_apu_2005.07.30/03.irq_flag.nes` | `6f71c7e3de4b6c00da92c20a86c1c2095196a55dc201ee3286004ecf33a08c2f` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 027 | `nes-test-roms-master/blargg_apu_2005.07.30/04.clock_jitter.nes` | `46fa69b26fe8c24dc1d0b5908f90ab0141972eeb607bd563d28f53d6f4543fe6` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 028 | `nes-test-roms-master/blargg_apu_2005.07.30/05.len_timing_mode0.nes` | `606802d6849ccfcf74e907a8512c03a50d443752d1f616e62a242a1fa7eca0ff` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 029 | `nes-test-roms-master/blargg_apu_2005.07.30/06.len_timing_mode1.nes` | `0f34e26d56ad235d8d6d63565ed4728fbd0b9b8590a4fd4048eaf64283b429d4` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 030 | `nes-test-roms-master/blargg_apu_2005.07.30/07.irq_flag_timing.nes` | `851c9698941d51da34b4bfbc9644aa08ee41b39c6c814cc9b8412c204ea68085` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 031 | `nes-test-roms-master/blargg_apu_2005.07.30/08.irq_timing.nes` | `0a20a2b9ca9a8e78d65b500b161294c889399f0ff048edd104b07b15255946ca` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 032 | `nes-test-roms-master/blargg_apu_2005.07.30/09.reset_timing.nes` | `bb04f8328a51abb2d17e6e5362b8375f3cbfbf0641733d068b22f23e7dc588e6` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 033 | `nes-test-roms-master/blargg_apu_2005.07.30/10.len_halt_timing.nes` | `cbdaa9a5cf9c19ba2360d3349a47922eec25a3e610374d963c422f2b67c57ac9` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 034 | `nes-test-roms-master/blargg_apu_2005.07.30/11.len_reload_timing.nes` | `40e633285a4a8710780bfd80d346dee62406f4be161eb75615f469cd9e84e132` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 035 | `nes-test-roms-master/blargg_litewall/blargg_litewall-10c.nes` | `8e3e5669e1ca099cfe67b25549e7502fd31f38b9588b2cfedb945e34a2bb9327` | **PASS** | verification record 37: Scoped Litewall-10c black startup and documented-family Right/Right/Left pattern selection, visible 10x8 animated grid. No exact palette/raster certification. |
| 036 | `nes-test-roms-master/blargg_litewall/blargg_litewall-9.nes` | `d6ef2a72c283c26326c26952a9449ae907274e7d099561d27b67c14986c3b3a8` | **PASS** | verification record 37: Scoped Litewall-9 author-defined black startup then Right/Right/Left cycles visible 10x8 grid patterns. No exact palette/raster certification. |
| 037 | `nes-test-roms-master/blargg_litewall/litewall2.nes` | `2e46679309c8c5b696e31f1be374ff973c5efbbe72ae4c622ddc989b4bad8979` | **PASS** | verification record 80 scoped autonomous palette animation: exact binary $816C-$8198, 648 post-init frames; 41,472 RAM and 41,472 digital grid-center checks; 162 state changes, Right-held and neutral identical; 650 default RGB frame hashes match. |
| 038 | `nes-test-roms-master/blargg_litewall/litewall3.nes` | `e5cb07617aa7902fc721507a1f7b682cf04ddfd66f5ad9575f1ba1536e1e2c44` | **PASS** | verification record 80 scoped autonomous spiral/shift palette animation: exact binary $849D-$86A2, 648 post-init frames; 41,472 RAM and 41,472 digital grid-center checks; 228 state changes, Right-held and neutral identical; 650 default RGB frame hashes match. |
| 039 | `nes-test-roms-master/blargg_litewall/litewall5.nes` | `bdfc225989e2ecf1c50c03ecce20a69bb457819471110c8a45e0d9863824e3d4` | **PASS** | verification record 70: Scoped controller-driven pattern selection: two distinct directions and two-button sequences change the rendered grid versus identical-time neutral runs; earlier variants remain unverified. Not full visual or timing certification. |
| 040 | `nes-test-roms-master/blargg_nes_cpu_test5/cpu.nes` | `782b97d45ade98f642893341277bf161d6ff0f973fd0de0de3753d844e931940` | **PASS** | Extended 3600-frame run: all 11 tests complete, no listed failed opcodes |
| 041 | `nes-test-roms-master/blargg_nes_cpu_test5/official.nes` | `5b412b3940abe3f9ed562b86b93cf660688bee95eba927c4dacd53c9da89fe9a` | **PASS** | Extended 3600-frame run: all 11 tests complete, no listed failed opcodes |
| 042 | `nes-test-roms-master/blargg_ppu_tests_2005.09.15b/palette_ram.nes` | `11c1de16c67795b247169819a34b9d4dd46165478d6de19d7cd6e7311e906a80` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 043 | `nes-test-roms-master/blargg_ppu_tests_2005.09.15b/power_up_palette.nes` | `4a02958db36d1e1affb6e6b80d556e4a6840847cc42027d2c875fbe917db9f49` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 044 | `nes-test-roms-master/blargg_ppu_tests_2005.09.15b/sprite_ram.nes` | `81275795ea64dfe22f05e35ef3316e6cf84eba40fc9538fc637a08bf263a3110` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 045 | `nes-test-roms-master/blargg_ppu_tests_2005.09.15b/vbl_clear_time.nes` | `1a1d3ae8062ce0d4f1f3eafa35bf3c3e5df94fe198e7630a09678a60b03b73a0` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 046 | `nes-test-roms-master/blargg_ppu_tests_2005.09.15b/vram_access.nes` | `a0cde2a3c98d9f62afcba62d4e8f4f4228574ff96ce96fbfdc777e1393c16ee6` | **PASS** | Screen result $01 (suite README defines 1 as success) |
| 047 | `nes-test-roms-master/branch_timing_tests/1.Branch_Basics.nes` | `7b69e3044eaeb86317147a900d1f4a467b666f59d375ec1ba6658233f23786cd` | **PASS** | Screen PASSED |
| 048 | `nes-test-roms-master/branch_timing_tests/2.Backward_Branch.nes` | `f7966e9b86b04b4adb987439a442e926e9cfe6bb71436dd5dd56f41f9eb029a4` | **PASS** | Screen PASSED |
| 049 | `nes-test-roms-master/branch_timing_tests/3.Forward_Branch.nes` | `d0fbc6b1899bc948172c45f37a981eb0dade212d7e807cc56efedae93d6f9c9b` | **PASS** | Screen PASSED |
| 050 | `nes-test-roms-master/cpu_dummy_reads/cpu_dummy_reads.nes` | `db4f91b80c5fbc123e7dcb420fb7fea9b8a18613edf4de7f3d1e3ed95e3117c9` | **PASS** | Screen PASSED |
| 051 | `nes-test-roms-master/cpu_dummy_writes/cpu_dummy_writes_oam.nes` | `7c1d71a38b2e873d0874add8b823ff39b99151bb29f50096d8021787020c566c` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 052 | `nes-test-roms-master/cpu_dummy_writes/cpu_dummy_writes_ppumem.nes` | `f59ac329f4872277ccbeff9dd595b901d861af8d53e8a43dcca93bb86752a6b3` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 053 | `nes-test-roms-master/cpu_exec_space/test_cpu_exec_space_apu.nes` | `9036b3d64b7f4e0ac7d44ed85eafb4b2f93ffd2ca2ddecc19f1e0d2bec3574fe` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 054 | `nes-test-roms-master/cpu_exec_space/test_cpu_exec_space_ppuio.nes` | `9f7f24d420033e032f5da0e1eb721cce1d843e032b31973acddb0255ef479251` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 055 | `nes-test-roms-master/cpu_interrupts_v2/cpu_interrupts.nes` | `ccbac4e824eb96ecfe8b82d331a083be186eb6776aa57e25c52251eaf7df9c4f` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 056 | `nes-test-roms-master/cpu_interrupts_v2/rom_singles/1-cli_latency.nes` | `e402d36118f77dcbbe8ddca90c15fc76a46bcb30b25cb028c383e4a621de5fc0` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 057 | `nes-test-roms-master/cpu_interrupts_v2/rom_singles/2-nmi_and_brk.nes` | `6e6bf6205930afcfebdc213c583df53986a688a8b36f8856b805ef4c1853e6eb` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 058 | `nes-test-roms-master/cpu_interrupts_v2/rom_singles/3-nmi_and_irq.nes` | `3008a9524d174a8aca562ff0361eba81da53e38cf1ebb5125322fe151f14d945` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 059 | `nes-test-roms-master/cpu_interrupts_v2/rom_singles/4-irq_and_dma.nes` | `6d7b4c1947ada64679af56cf0c227286b2408afe1747dfaa4dc7363d57ff87f6` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 060 | `nes-test-roms-master/cpu_interrupts_v2/rom_singles/5-branch_delays_irq.nes` | `f9e10b4a24d8f3cd3e51fb7457c72858aab96a6467fdbbd806d0661c2d32fdc7` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 061 | `nes-test-roms-master/cpu_reset/ram_after_reset.nes` | `f1802a5618aaaa0c4d592caa45b0b13c54082af93fc311bda0c27bceacbc7c7f` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 062 | `nes-test-roms-master/cpu_reset/registers.nes` | `a30f33fb6c9f56012fba38dc85ddc3dccc06bfc0b25fef7711b63f8207279715` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 063 | `nes-test-roms-master/cpu_timing_test6/cpu_timing_test.nes` | `6ab4fe8af23b12ca0dfccfc030de3d4069bf2498e3ef20ddcf1ca75555065b85` | **PASS** | Screen PASSED |
| 064 | `nes-test-roms-master/dmc_dma_during_read4/dma_2007_read.nes` | `a2e0fa3f6f155cbe0b8c9517b2f6a57f1fd68f13711c11d6d2fe5676c522d7b2` | **PASS** | CRC 5E3DF9C4 accepted by dmc_dma_during_read4/source/dma_2007_read.s. |
| 065 | `nes-test-roms-master/dmc_dma_during_read4/dma_2007_write.nes` | `54c75d491c685fb4cfff281bcf3e199a41e95f6c523e2b0607d67ba039f19f84` | **PASS** | Screen PASSED |
| 066 | `nes-test-roms-master/dmc_dma_during_read4/dma_4016_read.nes` | `c6af72e11c197b449129921a9992db2351d9121bb593b3d0ab71895b646b0ebe` | **PASS** | Screen PASSED |
| 067 | `nes-test-roms-master/dmc_dma_during_read4/double_2007_read.nes` | `779e6e7db863a7405a3dda8723b8517a23d271e78ce4802970fb0a7d3039ce6b` | **PASS** | CRC 85CFD627 accepted by dmc_dma_during_read4/source/double_2007_read.s; corrects previous transcription 55CFD627. |
| 068 | `nes-test-roms-master/dmc_dma_during_read4/read_write_2007.nes` | `bc5281ca3f12a6d0ac9fe1a5e727ecc3cac5fc6a47f45ac130d644f0dbd522cf` | **PASS** | Screen PASSED |
| 069 | `nes-test-roms-master/dmc_tests/buffer_retained.nes` | `32aaccfa2fda811d1127feeaf4dcf36cf1803cca866800c71815dfb86254daae` | **PASS** | DMC buffer_retained: exact ROM has sample $55 at $E040, enables then disables DMC. One byte fetched at cycle 44848, status clears 44851, DAC still alternates 34/32 eight times at 428-cycle intervals, 47936..50932. Verifies retention after disable, not analog output. |
| 070 | `nes-test-roms-master/dmc_tests/latency.nes` | `346c182ce408280a4fb14513f18ae519b135136a250ed3738abc295a6a1b2208` | **PASS** | Four enables at 44850/56547/68244/79941; first DAC sample rises at 47936/58208/71904/82176 (latencies 3086/1661/3660/2235 cycles). All first bit transitions lie on the 428-cycle timer grid, 424 cycles after the subsequent sample-buffer refill; free-running output timing and phase-dependent latency verified, not exhaustive startup timing. |
| 071 | `nes-test-roms-master/dmc_tests/status.nes` | `ef18582e0625dfe522bdf2f8b0b16cd221c630940fbc97c52c8cf23832ce92bd` | **PASS** | DMC sample length register 1 means 17 bytes. Address advances $E040..$E051, status bit 4 remains set until final fetch at cycle 98872, then clears. No IRQ. Source: ROM code at $E122..$E131; hardware reference https://www.nesdev.org/wiki/DMC. |
| 072 | `nes-test-roms-master/dmc_tests/status_irq.nes` | `81013c38721e966f037969aae7c66a5f904fc706f96437910b93f7262cb77a70` | **PASS** | DMC 17-byte sample with IRQ enabled: at final fetch cycle 98872 $4015 bit 7 set, bit 4 clear, IRQ asserted; at cycle 98889 IRQ handler has cleared flag via $4010. Exact address sequence $E040..$E051. Hardware reference https://www.nesdev.org/wiki/DMC. |
| 073 | `nes-test-roms-master/dpcmletterbox/dpcmletterbox.nes` | `dbf91829a13baa8ab672fb6846be7c5ca8f5e2826ef939c189e261ed9ba43729` | **PASS** | 14 snapshots; window y38..200 inclusive stable; right then left input scrolls and restores text. DMC IRQ letterbox behavior, not exhaustive pixel accuracy. |
| 074 | `nes-test-roms-master/exram/mmc5exram.nes` | `8297cfb986a8393ffbd47549b120d16fac53c1bf96da4f26ceb9ff30ecca50d2` | **PASS** | Moving raster bars and readable text; PC sampled in ExRAM $5C00-$5FFF starting frame 5, 51 distinct PC values from frame 6 onward. Source exram/mmc5exram.asm. |
| 075 | `nes-test-roms-master/full_palette/flowing_palette.nes` | `bcac93cba22243da0625e82126c4c12bf529b20b57dcc626d8cb0776df5156f0` | **PASS** | PASS for exact Flowing Palette original: 245,760 consecutive NTSC digital pixels agree with independent RP2C02G simulation across both field phases after CRAM write-latch correction (DIAG019). |
| 076 | `nes-test-roms-master/full_palette/full_palette.nes` | `7924ba0a808fb1b7029fab5b3fcfe08c8a318a9bdae2948258ffdcbb8d99b657` | **PASS** | Digital palette layout: 384 chromatic hue/luminance/emphasis cells match smooth variant after assembly-defined row permutation across five captures; no analog calibration claim. |
| 077 | `nes-test-roms-master/full_palette/full_palette_smooth.nes` | `cf3dccb3e149d6edfd53d1d020bce988973c732f51e5cfbedac1c69fedec495f` | **PASS** | Digital palette layout: 384 chromatic hue/luminance/emphasis cells match regular variant after assembly-defined row permutation across five captures; no analog calibration claim. |
| 078 | `nes-test-roms-master/instr_misc/instr_misc.nes` | `b6762e20a285216304dfd2b5e1f192459354b23a5e48b2f5f9fb7cb0dac51243` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 079 | `nes-test-roms-master/instr_misc/rom_singles/01-abs_x_wrap.nes` | `892e892b3b5d3526913b5491252f628d987baf44509dd28a7d109efc8a16bacc` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 080 | `nes-test-roms-master/instr_misc/rom_singles/02-branch_wrap.nes` | `2e535f572a16ab0e27bf6e076de6aaa2a9885c9ae1b02acda7853810529b24c5` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 081 | `nes-test-roms-master/instr_misc/rom_singles/03-dummy_reads.nes` | `9210b8a274c060e0abf9cf7a9f4a140598a8fa01ce852b0a9aef500c9728e822` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 082 | `nes-test-roms-master/instr_misc/rom_singles/04-dummy_reads_apu.nes` | `3e4e974a57b82247861576bc855b589fa6d00291ec159f79795c9e3f50c39fef` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 083 | `nes-test-roms-master/instr_test-v3/all_instrs.nes` | `0c276c84b578ac43b7bce7f611c29a4d77e8d06b2336b362ae4024a67fefbe02` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 084 | `nes-test-roms-master/instr_test-v3/official_only.nes` | `5f331a713ff60c496e9d0173332dd37365080c62158ffc71ba2d9f8bbdc62c99` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 085 | `nes-test-roms-master/instr_test-v3/rom_singles/01-implied.nes` | `3093a51eb7f5c7c6af138ab74486e79df2488e6a0814e67e415ae67e1975a367` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 086 | `nes-test-roms-master/instr_test-v3/rom_singles/02-immediate.nes` | `5ce057d05b17f7a1548cbb13c80a22a9e9ed46e715f228110fb3c169f98210c8` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 087 | `nes-test-roms-master/instr_test-v3/rom_singles/03-zero_page.nes` | `cf6b1f841b593a58e80d607dee25d2826cb2a26e39ff4eb082f21cde7946f96e` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 088 | `nes-test-roms-master/instr_test-v3/rom_singles/04-zp_xy.nes` | `248fc480302c9d97aaff693e50fc6658eb3dfc38e17374b91a6b47fcd84d784a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 089 | `nes-test-roms-master/instr_test-v3/rom_singles/05-absolute.nes` | `eb396171be156bdb82caa1f447d883fac95f6e037d25b28c6c1970469caf981b` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 090 | `nes-test-roms-master/instr_test-v3/rom_singles/06-abs_xy.nes` | `9267bde58135ac34b959b0b299f4ac7a65a66813edce2266d9d5532b162afa3f` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 091 | `nes-test-roms-master/instr_test-v3/rom_singles/07-ind_x.nes` | `9640c36982ad8021a69725926adb410370ac630738d2cfce37f9c143d6ee4c19` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 092 | `nes-test-roms-master/instr_test-v3/rom_singles/08-ind_y.nes` | `2154f645e4d58defef3e7023b7456a8d367b381f192a32fcc6a1d7e36c39546e` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 093 | `nes-test-roms-master/instr_test-v3/rom_singles/09-branches.nes` | `1ac05f2864cb72824269e3352d2591ad9cadab8d294bbc883a5ba1c29bd6c1d0` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 094 | `nes-test-roms-master/instr_test-v3/rom_singles/10-stack.nes` | `16c523a892125d3e496c976c1b5ce239b01a630316c57d47999f11d6dd831883` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 095 | `nes-test-roms-master/instr_test-v3/rom_singles/11-jmp_jsr.nes` | `903e341e4e460f8e4633e6bd1d169a865d34008d533fa2561319d88f24d38171` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 096 | `nes-test-roms-master/instr_test-v3/rom_singles/12-rts.nes` | `e6e08c5169adf685188ddef5f36a5b433c628ab2e818a329f9537e3de3fffb69` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 097 | `nes-test-roms-master/instr_test-v3/rom_singles/13-rti.nes` | `5a834bae00aede3ee9e066338207ca4cbf5d91131fe069f1bf498b8be757dd0e` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 098 | `nes-test-roms-master/instr_test-v3/rom_singles/14-brk.nes` | `f803978b90094bda7e7e7194ae7dcb814167733c0baa1e35a6985ee23f650c66` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 099 | `nes-test-roms-master/instr_test-v3/rom_singles/15-special.nes` | `7b2f490c2fadf0e2ff6e1582c857e6a75e7c90405fce2b7131d74f9ab73de45d` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 100 | `nes-test-roms-master/instr_test-v5/all_instrs.nes` | `353870c157242e3d428ef7387109deaee0d2e158bdb432ab9aae4e657072c785` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 101 | `nes-test-roms-master/instr_test-v5/official_only.nes` | `589b8835deb5cbc69618dac193a3dbd675540f7f2794e2d2a92e97beb8abc3cb` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 102 | `nes-test-roms-master/instr_test-v5/rom_singles/01-basics.nes` | `4dd1cdd406bc3f747972e7da314ce8ca89321eb7a836c1ced569ee54ae44a384` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 103 | `nes-test-roms-master/instr_test-v5/rom_singles/02-implied.nes` | `1c4d4fa130cf6feebc072543a5cd3627ae71063b56b08642bf43e9a6c6f44996` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 104 | `nes-test-roms-master/instr_test-v5/rom_singles/03-immediate.nes` | `6f7ad8ff31c762c37deaee0f323df03eb94025cf1f3b0343ebe6fe567da0e943` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 105 | `nes-test-roms-master/instr_test-v5/rom_singles/04-zero_page.nes` | `7a8feada4bb4460250c8f05401e5d728878bbe71956756d0b11d488e57eb12fd` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 106 | `nes-test-roms-master/instr_test-v5/rom_singles/05-zp_xy.nes` | `767f422dc4e651e331456b207f7c6d60d19329fde0c0827e83591dbd91ae5e23` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 107 | `nes-test-roms-master/instr_test-v5/rom_singles/06-absolute.nes` | `98df36dc4fcc4f37d9eb0539c71283020776b1e5dc6a6ce58671739a8d6534af` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 108 | `nes-test-roms-master/instr_test-v5/rom_singles/07-abs_xy.nes` | `9ff58d77d8d384cc918fcd3ed877898c5e7330cd475ed2dafb11cbe80ff32eff` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 109 | `nes-test-roms-master/instr_test-v5/rom_singles/08-ind_x.nes` | `2ec6f5d4a8caee5d8295cebe563f203c26ea9bc05f1dbc967feb88f5dc4f261f` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 110 | `nes-test-roms-master/instr_test-v5/rom_singles/09-ind_y.nes` | `0fbc8b228d5daa83a4a083bf87ae3a61b5247ebdd91a6b91c8cf8c42784804ac` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 111 | `nes-test-roms-master/instr_test-v5/rom_singles/10-branches.nes` | `63ab768e88931db6f7dfcfafe43d5e29ebc3dcb80da8fc7fcda8c930f34aef54` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 112 | `nes-test-roms-master/instr_test-v5/rom_singles/11-stack.nes` | `c534191fe3ea4c8940944fda98dd58eb42710268d453f97e8e2c4ae7f15f9cdb` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 113 | `nes-test-roms-master/instr_test-v5/rom_singles/12-jmp_jsr.nes` | `f5b4652690fc04e6b573a2b3b54a29407ad0615d3c264e7cb618b6694b50de55` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 114 | `nes-test-roms-master/instr_test-v5/rom_singles/13-rts.nes` | `b711d25bc55585c252046a1304a0bc64c13cacce7c96a1bac5c8e91f9fc2597f` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 115 | `nes-test-roms-master/instr_test-v5/rom_singles/14-rti.nes` | `f084b00605be1840946b53935032581e68abe1bb24479942751cfe46ddfcb280` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 116 | `nes-test-roms-master/instr_test-v5/rom_singles/15-brk.nes` | `da7ae9a191c4483b540771e15b1f6f18df68f1d1ecd717b59ea8b1ee3596ec3e` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 117 | `nes-test-roms-master/instr_test-v5/rom_singles/16-special.nes` | `7d03410b61784e49920901e84b00a4f31a19078391f20005c6fac9036d2190f7` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 118 | `nes-test-roms-master/instr_timing/instr_timing.nes` | `3d1bca14266f1e25b75a34ddd29c9df1ce9c6d990c8663a218f72e7861660fb0` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 119 | `nes-test-roms-master/instr_timing/rom_singles/1-instr_timing.nes` | `e260068839fe3d0402376e97e4ee15f5790ee77c701fd0700bba057527910222` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 120 | `nes-test-roms-master/instr_timing/rom_singles/2-branch_timing.nes` | `0afaa393f375844ab98834c1ecba7fa6d8c44880c8b6e738936d0f04a84c8538` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 121 | `nes-test-roms-master/m22chrbankingtest/0-127.nes` | `4d380f263bc5c7571e8607811e3947c3939d5f58fc80aee6bc1bc49bf29ce05c` | **PASS** | 128 CHR-bank glyphs match independently decoded ROM CHR bitplanes in sequence 000..127 then 000 wrap; 16 frames per bank starting frame 9. |
| 122 | `nes-test-roms-master/mmc3_irq_tests/1.Clocking.nes` | `699d0644bd2b6ff4c9ba598c9609f4a3da536594b6363585b2caf82cf337ac88` | **PASS** | Screen PASSED |
| 123 | `nes-test-roms-master/mmc3_irq_tests/2.Details.nes` | `0af95238b69806c072c28aed0fa8ad812157dfee928a6c9cea8d5420268baade` | **PASS** | Screen PASSED |
| 124 | `nes-test-roms-master/mmc3_irq_tests/3.A12_clocking.nes` | `3b936e1079f12bdc5e55aa82def017ddc76fd79e3879ff0478d41ca718302e7c` | **PASS** | Screen PASSED |
| 125 | `nes-test-roms-master/mmc3_irq_tests/4.Scanline_timing.nes` | `3369e8f73a96ec97918c6c9440804a369a19256c57df91e62881555f21528894` | **PASS** | Screen PASSED |
| 126 | `nes-test-roms-master/mmc3_irq_tests/5.MMC3_rev_A.nes` | `6b662c2d08ee4094d89b6d1ddde330e47f81929fb642dc217b6e4c33f8926944` | **PASS** | verification record 68 intended alternate IRQ profile. Fresh author PASSED screen; default FAILED #3; revision B control opposite. |
| 127 | `nes-test-roms-master/mmc3_irq_tests/6.MMC3_rev_B.nes` | `d8a2af42cdafe8046b36109e6f6ff71ca0d7f5d62c7d5953e0aa1d1828a86088` | **PASS** | Screen PASSED |
| 128 | `nes-test-roms-master/mmc3_test/1-clocking.nes` | `57c77c66edde8c45e17bda02691dd3c7fd0b270c1ec024dff4e11a7778dfaa37` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 129 | `nes-test-roms-master/mmc3_test/2-details.nes` | `89e1f16514aafeee90b5ab849dd73dbf1456dbd363ec2e3b798461125a33068a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 130 | `nes-test-roms-master/mmc3_test/3-A12_clocking.nes` | `dc6779b3d64e27b8d3b2b6dee7a1b528b9b6401ac0e6a9a1d5ab928dcd8ad6bb` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 131 | `nes-test-roms-master/mmc3_test/4-scanline_timing.nes` | `0474550dbf811bf1acda2178bf355edd5c100088479a09d881f84994c1690b82` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 132 | `nes-test-roms-master/mmc3_test/5-MMC3.nes` | `f714089b5d056a50d63854a8d13359914d20d6144d8b25e48f880116ae73d8fd` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 133 | `nes-test-roms-master/mmc3_test/6-MMC6.nes` | `e6bdbadf46cc4bf7b26e496ecab44e60a8b1279c1b9cf16df090c9832adf6943` | **PASS** | verification record 68 intended alternate IRQ profile. Fresh stable $6000=0 and Passed text; default #3. IRQ diagnostic only, not MMC6 RAM test. |
| 134 | `nes-test-roms-master/mmc3_test_2/rom_singles/1-clocking.nes` | `b06d8a97f0ca672be92c841d6af7d1e650696e86e9cc0cf6eeb90d67a6ab499b` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 135 | `nes-test-roms-master/mmc3_test_2/rom_singles/2-details.nes` | `e7af16c764b119e60effb7b1cfeec3dd8e2e657041283693cdbbeedb4081f1e3` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 136 | `nes-test-roms-master/mmc3_test_2/rom_singles/3-A12_clocking.nes` | `b375f15b9f9d372c8084b9c50928be9e41a3ac48be831ce82d203c18891433ad` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 137 | `nes-test-roms-master/mmc3_test_2/rom_singles/4-scanline_timing.nes` | `14a220b9d1272acc7a820ab38e9762a7cdf2d54c65e753be87f23dfcaf1bb845` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 138 | `nes-test-roms-master/mmc3_test_2/rom_singles/5-MMC3.nes` | `e0824123d60b83868dac1189b28250f8e10376a01be468a5a74aa59937cb32ca` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 139 | `nes-test-roms-master/mmc3_test_2/rom_singles/6-MMC3_alt.nes` | `56698b6918453d161a8d4e51f66e363d6966b054939c8176c53c401a6b55269b` | **PASS** | verification record 68 intended alternate IRQ profile. Fresh stable $6000=0 and Passed text; default #2. |
| 140 | `nes-test-roms-master/mmc5test/mmc5test.nes` | `540eaebed9d44067c57de352719fbc3582bbea3946ec3d4d1cfd2a6c0a31c819` | **PASS** | Unmodified MMC5 ruler shifts up eight pixels on paused Left and on the right-hand wraparound control; both settle back to the original band and neutral never shifts. (DIAG003.) |
| 141 | `nes-test-roms-master/mmc5test_v2/mmc5test.nes` | `f18f60a27cae9c00b51782caa3b77cf96a11e1c45e4323a9815474728e5b2980` | **PASS** | MMC5 v2 assembly BankOrderData/ReadData and https://www.nesdev.org/wiki/MMC5: calculated last-written bank set independently from four write orders. All eight bank-order/sprite-size combinations match all 8 CPU PPUDATA readbacks (64 combinations of bank position and configuration). Rendering, ExRAM and mirroring options not fully scored. |
| 142 | `nes-test-roms-master/nes15-1.0.0/nes15-NTSC.nes` | `01b0507abdee44e6b78edcbe95f1de951c9d7ec39e7fcc5306f5e06b732ef92c` | **PASS** | Bundled nes15-1.0.0/README: A starts, Select toggles auto-solver. At frame 3600 display reads SOLVED! MOVES 113, with 1..15 in correct positions and blank last. Functional end-to-end input/logic/rendering check; not a dedicated hardware accuracy test. |
| 144 | `nes-test-roms-master/nes_instr_test/nsf_singles/01-implied.nsf` | `cf17aa0c2f40c5fca216c8bf55cc66f3117164d4b30e7a3b7db0759068e0a285` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 145 | `nes-test-roms-master/nes_instr_test/nsf_singles/02-immediate.nsf` | `d39e39146efff54e97a86c842e8f6dcfc139a12d6f9aff95dd08d5e129d721be` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 146 | `nes-test-roms-master/nes_instr_test/nsf_singles/03-zero_page.nsf` | `2445b987a959fae714006c08766d69bcf47dbcb9b8df597b06ed977c8153c98e` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 147 | `nes-test-roms-master/nes_instr_test/nsf_singles/04-zp_xy.nsf` | `fa40d6df05ec2e6f521ea762ace5e177753087be14190ae2c5b97add75587c0a` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 148 | `nes-test-roms-master/nes_instr_test/nsf_singles/05-absolute.nsf` | `7209b13b107ab6d3d90aa68042b9c0791cc96f69cf6cd90993b202c152a71032` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 149 | `nes-test-roms-master/nes_instr_test/nsf_singles/06-abs_xy.nsf` | `ffaad2c325be2c286ba1f555d0370eb8a834bad6677c64e4a701e2378b8275aa` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 150 | `nes-test-roms-master/nes_instr_test/nsf_singles/07-ind_x.nsf` | `32771d87be97228682d32848f02027b97b46f09c113cbda638fbf899d1f5af73` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 151 | `nes-test-roms-master/nes_instr_test/nsf_singles/08-ind_y.nsf` | `f4b66db0e9bf15ce540d4850f6203a0973ccd791ab7e579139a2eea2bdb55536` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 152 | `nes-test-roms-master/nes_instr_test/nsf_singles/09-branches.nsf` | `12a5930ed81e51ff7a688b885123651f147e10729baa427fdd43d4947151a08a` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 153 | `nes-test-roms-master/nes_instr_test/nsf_singles/10-stack.nsf` | `c051de009d7502b43ce92680236faca8098cc689cfd5672baaf565526072549e` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 154 | `nes-test-roms-master/nes_instr_test/nsf_singles/11-special.nsf` | `c5651881b8124d37f6741857149104bce46870beac64e474a153ed74ec21d113` | **PASS** | Author result signature at $6001–$6003, $6000 result 0, diagnostic text Passed; nonreturning diagnostic execution supported. |
| 155 | `nes-test-roms-master/nes_instr_test/rom_singles/01-implied.nes` | `7b2c08954fc82a0cd1796b02ec79afed598d951356921a3a09b47906781ce5f2` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 156 | `nes-test-roms-master/nes_instr_test/rom_singles/02-immediate.nes` | `514f9114a1fe95c2baa086a84a962ae83947997517003da849e336838e841399` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 157 | `nes-test-roms-master/nes_instr_test/rom_singles/03-zero_page.nes` | `1454d1b3b6ba0d3781b9136ba70173590388216790dcbe6f234f6b5507ebfbaf` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 158 | `nes-test-roms-master/nes_instr_test/rom_singles/04-zp_xy.nes` | `e36cba0e33f8b659b7e07911b1e411c5ca8070e7149560ae64e6614e3d5d004a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 159 | `nes-test-roms-master/nes_instr_test/rom_singles/05-absolute.nes` | `d72284f5e2a0b495f50a6207b424bd59b5a1d7bc651ac48a04c761e85442dfb0` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 160 | `nes-test-roms-master/nes_instr_test/rom_singles/06-abs_xy.nes` | `f02d67978b30a693e9d6ebd8a31b9f5dbdf92c180366458e18197024a1e9c108` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 161 | `nes-test-roms-master/nes_instr_test/rom_singles/07-ind_x.nes` | `1b1d89c04ccd7fa938315c6e98dc35d7b943514ed97f501ea6aa1b8091d99597` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 162 | `nes-test-roms-master/nes_instr_test/rom_singles/08-ind_y.nes` | `6e458dbb0f78dd5adcdef20a92a911e58804554478994432fc83e70616296a61` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 163 | `nes-test-roms-master/nes_instr_test/rom_singles/09-branches.nes` | `6d675caa8f29a9c695f616b82b6c7cb968fc7e2ca6282035e7255fe42085c8ff` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 164 | `nes-test-roms-master/nes_instr_test/rom_singles/10-stack.nes` | `799160a3c982702638b41f5a115bc4286a036ac3f233184dd302aefe1afea6b5` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 165 | `nes-test-roms-master/nes_instr_test/rom_singles/11-special.nes` | `1abc8c2164ff09fbaf11e3e302f5783ddef6dea037ba65694fdfd8c5fc8a9966` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 166 | `nes-test-roms-master/nmi_sync/demo_ntsc.nes` | `6f630cf1b37fea5c34d62800855a5384e8bacd578aba3131752f1fb777b4638a` | **PASS** | Middle x80/81 as authored; outer reference x81. Scoped output alignment pass; not comprehensive raster verification. |
| 168 | `nes-test-roms-master/nrom368/fail368.nes` | `add79b68cad5aa849afbe7b34ce33ef160ae43e1b29287d0d5be1fdf524b24ce` | **PASS** | verification record 79 scoped negative control: 14,336 lower addresses unmapped, 32,768 upper PRG bytes exact, authored cross/check grid verified. Not a bad dump. |
| 169 | `nes-test-roms-master/nrom368/test1.nes` | `f81f312e248dd174e2172e29c7d4cc1300f7536eb40af5a82f25dc8b09c94327` | **PASS** | HELLO, WORLD! and all expected text from supplied test1.c displayed |
| 170 | `nes-test-roms-master/ny2011/ny2011.nes` | `13e1bbf14cb678ef78c2e9159c6abddb360ca4e0134482bf177f6d03e2aadf8c` | **PASS** | PASS for the exact NY2011 original normal NTSC digital display and soundtrack: 46 source-timed frames, 2,826,240 exact pixels, 19,712 matching sprite bytes and 51,389 matching authored APU writes (DIAG018). |
| 171 | `nes-test-roms-master/oam_read/oam_read.nes` | `f298973dabeb61ca35007445f7a615f77e87703c958c870986af83b1aabde926` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 172 | `nes-test-roms-master/oam_stress/oam_stress.nes` | `95882d72a7acabe928fd277e3b3e0372f21ef3d41e36d7d8fb17fc017a356f70` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 173 | `nes-test-roms-master/other/2003-test.nes` | `60d231bee53aa50cc44e3a806a8ff4b61caed712fa5e130fb5062cb5d17cfd6d` | **PASS** | Unmodified test reads $00 from OAMDATA and prints 00 after rendering resets OAMADDR; a rendering-off control reads and displays 04. (DIAG004.) |
| 174 | `nes-test-roms-master/other/8bitpeoples_-_deadline_console_invitro.nes` | `17ef31a8f36934994e456797677412f1b9b8c0de8f8fce9e23d9e9e2162a5ce0` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 175 | `nes-test-roms-master/other/BLOCKS.NES` | `24fb6bd84047d6750ab249e73007c28a0d54c1cb05323348f7bde975514a9571` | **PASS** | verification record 37: Scoped animated-background/controller interaction: f660 scene shifted after Right and f720 returns after Left; matched-time neutral run remains unshifted. Not a PPU timing test. |
| 176 | `nes-test-roms-master/other/BladeBuster.nes` | `0195973f2a9783a3642325b30fdbb3bf9da4e70554fb56c2ceb6cb38ccc9930a` | **PASS** | verification record 37: Scoped BladeBuster functionality: Down changes 2-minute to 5-minute mode, Select returns, Start launches game; f600–780 timer counts down and score changes. |
| 177 | `nes-test-roms-master/other/CMC80s.NES` | `2df522ee68039700b69f34d7de3518744f9cb2dc57d90c6824dc66b6582537d7` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 178 | `nes-test-roms-master/other/DROPOFF7.NES` | `1502ed09f95474bfdba10d144e6e58562f07a970412ec3861c5e2c6c25024163` | **PASS** | Authored DMC narration across all 64 physical banks: 4,681,568 independently predicted output bit clocks, no DAC mismatches, and over 6.7M normal PCM samples within one signed-16-bit LSB (DIAG007). |
| 179 | `nes-test-roms-master/other/Duelito.nes` | `ffd2c28639c9c9ec9e5be75fa8a016a1a037e86f1743f5d657e69ee30638e2ec` | **UNVERIFIED** | Duelito: movement/jump OAM changes observed; author warns floor adjusted to NESticle, no validated correct raster reference. |
| 180 | `nes-test-roms-master/other/FLAME.NES` | `e0fabba9989983d0dce75dad704924980930ede84efa17aaceeb2ab6a24e5610` | **PASS** | All 32 authored animation frames in order, each held for 10 NTSC refreshes; 960/960 full frames matched across three loops. Exact author ROM, also matched by Nestopia (DIAG002). |
| 181 | `nes-test-roms-master/other/GENIE.NES` | `d83046ef64bce4aad9c31fd38e4f7925be7a8f6262f634ed07246822967656d9` | **PASS** | verification record 37: Scoped GENIE UI only: Right/A adds E then P, B removes P; f360/420/450 code text confirms editing. Not cheat execution or cartridge passthrough. |
| 182 | `nes-test-roms-master/other/GREYS.NES` | `5da525ec4ebe38d06f80f89d4c84bf38e31bbe5facec47111d95bf2f20ce0787` | **PASS** | Authored portrait and palette matched full framebuffer for 995/995 stable frames. Exact author ROM, also matched by Nestopia (DIAG002). |
| 183 | `nes-test-roms-master/other/LINUS.NSF` | `2cb24bb232b721d611f7824581d61bb2d24c005324dc68c5a17735b1c537e18c` | **FAIL** | Original 45 tracks, 120 frames/track: only one PLAY invocation per track, all silence; verification record 25 incorrect header evidence retained. |
| 184 | `nes-test-roms-master/other/LINUSMUS.NES` | `604f62f39f4212e4719cd12d1ea9e5a3be802e879070a0806e3b0d55a6ff0d4f` | **PASS** | verification record 65 exact original accepted using inherited verification record 38 header repair; sustained audio on three songs and two START-driven track transitions; scoped functional pass. |
| 185 | `nes-test-roms-master/other/MOTION.NES` | `3d9fca4dbc4a942dd52f46d9d8e062ce98e9487b331b1eeb09400052ff078c64` | **PASS** | All 32 authored animation frames in order, each held for 10 NTSC refreshes; 960/960 full frames matched across three loops. Exact author ROM, also matched by Nestopia (DIAG002). |
| 186 | `nes-test-roms-master/other/PCM.demo.wgraphics.nes` | `fa824f67f25be8efd0d330943637f60521c12cee36fed2d2034e15ed9fbbcbf2` | **PASS** | 360-frame source-informed functional PCM/graphics check: 84609 DAC writes, 106 levels, 84608 controller reads, 300/300 visible PCM-active sampled frames, 174 changed frames, 256074 nonzero samples. No analog quality or input-response certification. |
| 187 | `nes-test-roms-master/other/RasterChromaLuma.NES` | `57ec42a70978c8c918c20713a57531b7348f4206fcaa57c29b7864275d982825` | **PASS** | PASS for authored NTSC dynamic raster: 5,181,440 uncropped pixel indices in the active region match the independently decoded palette/loop model across 115 frames, including left-edge transitions. Historical nesicide still hash does not match; absolute physical phase and the unseen screen regions remain unqualified (DIAG009). |
| 188 | `nes-test-roms-master/other/RasterDemo.NES` | `3be513caffcebfea69fc11b05b7127e404bf7b556b1f4dc29def31aef91fb5e2` | **PASS** | PASS for Norix’s authored sprite, leaf and reflection effect after a general sprite-address pin source correction. All 11,723,776 independently predicted pixels over 428 neutral and controlled speed frames match. Historic software golden and physical absolute reset phase remain separate (DIAG011). |
| 189 | `nes-test-roms-master/other/RasterTest1.NES` | `fa87031826cf83d6305bacfd898ccb167c3807d9896910b11f05f28b4b981149` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 190 | `nes-test-roms-master/other/RasterTest2.NES` | `7fb3def096122c398b75495308f19659a8f23156a9be59b638229a83769eb7eb` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 191 | `nes-test-roms-master/other/RasterTest3.NES` | `02744eb1d29518722f73fd99cbf7e769ecfb6e2b1f1ee627c63f82e001a6653b` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 192 | `nes-test-roms-master/other/RasterTest3a.NES` | `c705318820d411750863b8ebba52e0e352b51e60dc45b69421378a6f5f51d4fb` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 193 | `nes-test-roms-master/other/RasterTest3b.NES` | `22aa7b069cb4db6bfabf0e86eb6c4fb0528b7783a3784200e04deff05850d833` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 194 | `nes-test-roms-master/other/RasterTest3c.NES` | `23178021083a9588d5b378e2cad834e71950822a379988991e572c00dcf0aaa6` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 195 | `nes-test-roms-master/other/RasterTest3d.NES` | `127ad65b5e4d5ffaae76f12f45512342a15c22ac499eb4c04c216692efc907ce` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 196 | `nes-test-roms-master/other/RasterTest3e.NES` | `110c3e949b58498e6b45252e02592c85fc15224055c96fa33bcf63c8f93a9a62` | **PASS** | NTSC cold neutral frame 60 matches the published complete-frame RGBA reference exactly; no crop or phase search. Other phases and analog output not certified. (DIAG004.) |
| 198 | `nes-test-roms-master/other/S0.NES` | `1447ca2b5088a97c47d255ca764424ce5db605517d31f93d21652969715bea6d` | **PASS** | PASS for exact S0.NES authored sprite-zero response in scoped scenes: 1,185 hit/miss cases, 735 correct response branches, and 72,382,212 independently reconstructed interior background pixels on DIAG014 (DIAG015). |
| 199 | `nes-test-roms-master/other/SPRITE.NES` | `c4184be1cc3e8517b99aa01609c2d007f705dafbd3a1ddc776c22b60820dd55b` | **PASS** | PASS for the authored scanline-edge sprite demo: exact gate-derived comparator/fetch/shifter behavior and 37,847,040 original-image pixel comparisons with zero discrepancies (DIAG014). |
| 200 | `nes-test-roms-master/other/Sayoonara!.NES` | `2e5fae335ca6f5a3717adf971ea573c6ef8ee347c50301fd9852bf46c4f09c02` | **PASS** | PASS under documented zero-filled startup RAM for exact original Sayoonara five-song rotation and reprise, with original demo controls; patterned cold RAM can correctly silence the original's uninitialized track-state read (DIAG020). |
| 201 | `nes-test-roms-master/other/SimpleParallaxDemo.nes` | `a6aac521725c2244eb0db712c9df5691c50143586e173726b4d59edeb7e8823d` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 202 | `nes-test-roms-master/other/Streemerz_bundle.nes` | `a942a3cd2fdb0dad94bd539e83c0cb06060bb6c339dfe9f13c024a2320a432fe` | **PASS** | verification record 37: Scoped Streemerz bundle menu: Start opens catalog, A details, Right/Left changes selected game and returns. Launch not verified. |
| 203 | `nes-test-roms-master/other/TANESPOT.NES` | `b92d3bb7bd34ec936ebdd6d7cab0a2b65aabf0fb53d6fef4c2716378c5aa2648` | **PASS** | PASS for exact TANESPOT original PAL audiovisual sequence: both full native power profiles independently match the authored competition presentation in timing, scenes and music; physical pixel/analog fidelity is outside scope (DIAG020). |
| 204 | `nes-test-roms-master/other/TEST.NES` | `edaa326c3ac2f5607ade04b436ee978e25fa33472b279a9224bad12eaeff7aa3` | **PASS** | Interactive RAM/register editor matches 116 out of 116 modeled states in two complete identical cross-core input runs, plus actual mapped DAC-write and no-submit controls (DIAG007). |
| 205 | `nes-test-roms-master/other/apocalypse.nes` | `6205195e383354a55213fefbdd8a068dbd5c6da5e8aa01c27f22e38ed3ad6634` | **PASS** | Source-defined frame count and evolving display 240/240 each; 11280/11280 dot tile addresses match after NMI returns to main loop. Scoped functional animation pass. |
| 206 | `nes-test-roms-master/other/blargg_litewall-2.nes` | `b767132c92c2cd91a5cb63da1e47858325a0681a0e9770a190fa8c3057a090bf` | **PASS** | PASS for authored dynamic grid and documented color-emphasis latch edges on exact original Litewall. Scope excludes analog voltage, original startup phase and unrelated reference black gutters (DIAG013). |
| 207 | `nes-test-roms-master/other/blargg_litewall-9.nes` | `d6ef2a72c283c26326c26952a9449ae907274e7d099561d27b67c14986c3b3a8` | **PASS** | verification record 37: Exact duplicate Litewall-9 SHA, independent replay matches ID036 frame hashes; same scoped functional criterion, not another unique hardware test. |
| 208 | `nes-test-roms-master/other/demo jitter.nes` | `1d81594faad17a6a8b849ad4eec50ecc3db07385a9af97ad0e4607ab5707667f` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 209 | `nes-test-roms-master/other/demo.nes` | `bbeaf9989c3e78bbc20516d24d831aa20670ff16108d7ece73e61685c587a2b9` | **PASS** | Authored movement and animation: 917/917 native and 916/916 stock reference states matched the movement model; 908 full displayed rasters matched after one fixed neutral-calibrated offset. Seven early startup differences and the separate #208 variant remain outside this pass. |
| 210 | `nes-test-roms-master/other/dnsf2_enginetest3.nsf` | `6099d8ce63bb764c04bc191096fd6f60bed422ad9a01bfacc5c79eb2b14ec267` | **PASS** | Scoped playback PASS: default track 5; all six tracks return INIT and 179 PLAY calls; 132083 PCM samples each; track 1 silent, tracks 2–6 varying nonzero audio, independently reproduced by Game Music Emu. Not a waveform accuracy test. |
| 211 | `nes-test-roms-master/other/fceuxd.nes` | `3075a440489fc13f0fb47d4258ece42841d63b2dd293c0f83cdfce5142663c25` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 212 | `nes-test-roms-master/other/firefly.nes` | `5c1f822369f43413c994cc15ff335eac33a1c91ab1490dee03ad0e398bb79aea` | **PASS** | 512/512 sprite X increments and wing tile changes; two light levels in 222/222 interior samples, Start shifts light centroid ~23 dots (source seven CPU cycles). Scoped digital animation/raster interaction; not exact analog/pixel timing. |
| 213 | `nes-test-roms-master/other/high-hopes.nes` | `c4ce89b820971ffdc65e7f605d1cd27471fb6351106a997abdc7da04a0f9edb6` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 214 | `nes-test-roms-master/other/logo (E).nes` | `396f9b24c6b4eb64d9cf3de23997bea77050a70f7871216b2e0e8701215015d8` | **PASS** | PASS for original PAL logo demo background pattern-address arbitration: zero mismatches across 368,640 pixels of six complete independent RP2C07-derived frames; 288 ROM-free NTSC/PAL cases include save/load cutpoints (DIAG016). |
| 215 | `nes-test-roms-master/other/manhole.nes` | `6431e37c7e4a31431242da181b55a7622464b55ccb05614f3ef619dc03992bfa` | **PASS** | verification record 37: Scoped manhole title-to-game startup and moving sprites/score change at f660; no full gameplay certification. |
| 216 | `nes-test-roms-master/other/max-300.nes` | `3c2d3faace72728a5cf55da1807daff4466981dd33fc443bdcce472f3ffc09ff` | **PASS** | Exact author MAX 300 release: 396,918/396,918 DMA fetches, 3,175,329/3,175,329 decoded DAC states and 4,600,422 public signed PCM samples within one count of independent playback reconstruction across the original whole song and fade. No analog fidelity claim (DIAG010). |
| 217 | `nes-test-roms-master/other/midscanline.nes` | `97ee5ea681a1cdf6b846a9f5153305e3190bc917e37079605a5492fe92c179cf` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 218 | `nes-test-roms-master/other/minipack.nes` | `2b3c3f706537d3e4bb51cd53d889622438ba235fbe5e2a4c42029f82836e041f` | **PASS** | verification record 37: Scoped Minigame2003 menu Select changes to Escape From Pong; Start enters visible Pong gameplay with moving ball. |
| 219 | `nes-test-roms-master/other/nescafe.nes` | `2621dc92035b8a47aac53a3bc8e6665427880775539cb6abaa88977befd08feb` | **PASS** | Authored NESCafe animation under neutral and input runs: 1804/1804 native modeled states and 252/252 complete rasters under the respective native/reference hardware power profiles. Wrong-profile control differs by up to 5471 pixels. |
| 220 | `nes-test-roms-master/other/nestest.nes` | `f67d55fd6b3cf0bad1cc85f1df0d739c65b53e79cecb7fea8f77ec0eadab0004` | **PASS** | Start at run-all menu: all displayed instruction categories OK (default official instruction selection) |
| 221 | `nes-test-roms-master/other/nestopia.nes` | `6c9f0a6f345f8a04dac86c3645c31c9ae13901e044d8fb5cf20f0e909d1755ef` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 222 | `nes-test-roms-master/other/new-game.nes` | `d335aa8622f97ce9df40d4f2792f3b24af7f3b9e02c4a3e32e35227ee5081109` | **PASS** | The complete authored static scene matched an independent map/palette/sprite renderer and Nestopia: 70/70 full frames each, sampled across 1203 frames. (DIAG003.) |
| 223 | `nes-test-roms-master/other/nintendulator.nes` | `6289dea2162cf62752ab7d0bd6b0a2dad03ece0e4b43672fc74b00f5acf7dc47` | **PASS** | Authored palette/display passes: the original palette writes match each cold-RAM model, and full frames match the independent reference under zero RAM at all four anchors and neighboring samples; nine patterned-RAM pixels remain separately observable (DIAG012). |
| 224 | `nes-test-roms-master/other/oam3.nes` | `b1a00f97c4109cf574b36b0668e86ffea3f118654c043a6d892bb6af2dfd4ade` | **PASS** | Original interactive OAM editor follows independently verified NTSC start-of-render sprite-RAM row transfer prediction in all 2303 sampled ordinary control frames; 512 oriented sprite probes and 112 visible write-threshold controls matched (DIAG012). |
| 225 | `nes-test-roms-master/other/oc.nes` | `6496c116ae99d21cbc99c996595a57862d34af4d86ea88be9dfc6ca66b0ecd1a` | **PASS** | Displays 113.6 cycles/line, 262 lines/frame, NTSC 60, 60.10 FPS and 1.789 MHz, consistent with nominal NTSC NES timing. |
| 226 | `nes-test-roms-master/other/physics.0.1.nes` | `c10a336a66a4703d41886902d6fc4343d0013fb98f5896c2fb74c7e5e198e664` | **PASS** | Author-derived motion recurrence matches 2404/2404 consecutive guest states and 140/140 full-frame predictions under neutral and B controls. Independent emulator matches on its aligned guest inputs (DIAG004). |
| 227 | `nes-test-roms-master/other/pulsar.nes` | `ac05bdf76e35d27fd59cc39b28affe555faf9c98bd11bc0ca179fc9d09c5c458` | **PASS** | Original intentional SXROM battery test: all four 8 KiB banks contain the authored patterns, 32768/32768 bytes match, and a fresh process loads them before guest writes. No claim about later tracker features (DIAG012). |
| 228 | `nes-test-roms-master/other/quantum_disco_brothers_by_wAMMA.nes` | `53582b185aaef646354b1ba15a4ecca70323e0d0ba9a53a4861f256bbed71e1a` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 229 | `nes-test-roms-master/other/rastesam4.nes` | `3299b3a31d25fbfdd01fe29e595431cd927429c4c8d1da3d6e1a1ff08120dcbf` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 230 | `nes-test-roms-master/other/read2004.nes` | `91eb7535c03f112170653d62e43338c5eec92e0485557729ef69ef3522ee6def` | **PASS** | PASS for 245 of 245 overlapping phase-normalized values against the author's physical OAM readout at this measured scenario; independent full guest display lineage. Three hardware tail samples and absolute phase are not certified (DIAG007). |
| 231 | `nes-test-roms-master/other/snow.nes` | `7db551e868b2c0182941bd68adc447c2f0668098a4425e8e170b20e4327b7210` | **PASS** | PASS for the 605-character text scroll and all 13 song patterns: 12,965 observed guest frames matched the original author program model, with 36/36 whole frame matches under zero-RAM state. Patterned RAM imagery and physical DAC output are not claimed identical (DIAG009). |
| 232 | `nes-test-roms-master/other/test001.nes` | `b7b0bb24f7e4c0c66c4d16523af05b00e9792fa4fbbfc34e68b17ffebbf29601` | **UNVERIFIED** | No validated final criterion; see CSV history for observations and prerequisites. |
| 233 | `nes-test-roms-master/other/test28.nes` | `3fca3128bf8f81b41d0b1d661b5de54e617789d60a44a1b4dff3b7d7b71eff66` | **FAIL** | Default run completed 600 frames, previous source-based bank-test #2 failure retained; no new hardware conclusion. |
| 234 | `nes-test-roms-master/other/window2_ntsc.nes` | `a30a3d097369d93f9a428ab9ae1ee76d42b280f34b9e8806656ccf4ab52e9877` | **PASS** | verification record 70: Scoped colored-window raster effect: 32 palette writes match the related author source table at the expected scanlines in three frames; all writes in HBlank, visible text box present. |
| 236 | `nes-test-roms-master/other/window_old_ntsc.nes` | `f1388c215ab9bd6b9abcaf0e7ed7c23013afe6ca76a79f8a75d895e68acae2fd` | **PASS** | verification record 70: Scoped colored-window raster effect: 32 palette writes match the related author source table at the expected scanlines in three frames; all writes in HBlank, visible text box present; initial palette differs from later versions. |
| 248 | `nes-test-roms-master/ppu_open_bus/ppu_open_bus.nes` | `d4208a3ff6340532dd0fced7f9d408d5b6585853a0ddc9c1f64ee1722ef08e67` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 249 | `nes-test-roms-master/ppu_read_buffer/test_ppu_read_buffer.nes` | `230a52fc557c098eba163801d1b6bbf9f57fe8c5ff79a3f968c804dedb1290ba` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 250 | `nes-test-roms-master/ppu_vbl_nmi/ppu_vbl_nmi.nes` | `8dbab1be785585c399cf055ef02147b788ab75fd80e81cf9568a2feafc03fb7d` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 251 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/01-vbl_basics.nes` | `06aea5af4edab4e3141c939cd5ac9936f8758203b25dcaf84ae1a09db49e024a` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 252 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/02-vbl_set_time.nes` | `dd98856130078844e3aa4bd95a9be8ab501ea84c089f1d8ad49a1b20af4b3a80` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 253 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/03-vbl_clear_time.nes` | `787fdaa4dd6c5b6df5f4308fb6d55b57e2c2f69bd5ecdf8ad5c69735db4fcc72` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 254 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/04-nmi_control.nes` | `84722c75b896c47c8642f83220230fe14f0a31e55e26ecb83c400e6a26d91b32` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 255 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/05-nmi_timing.nes` | `72e515d689d7404ae5779b8c9c4c7b3563a755a94bd44864516f1b03df044482` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 256 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/06-suppression.nes` | `811dd5997bbf48c2e5687ab06845f17ea76b2be472786596c334137582cc72aa` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 257 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/07-nmi_on_timing.nes` | `1ed154363660b5775b112ae63ce9bb4e400ebde2afef4d0ac12fc433efda3702` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 258 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/08-nmi_off_timing.nes` | `1d2a4093091c8e58a7f99d6a3531bbc6346b52cfc59bcb17ca04c1f2376cf2fc` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 259 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/09-even_odd_frames.nes` | `1ac04283021ddd9294cc74ee709c55e20a350dc4815c15a8a93b3654837e858d` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 260 | `nes-test-roms-master/ppu_vbl_nmi/rom_singles/10-even_odd_timing.nes` | `7217d2d172ce11ad45c4da40c2f22201cf0eb758bc2cd8dd39d2cf0a7d4ca83e` | **PASS** | Documented result protocol: terminal $6000=0; Passed text |
| 261 | `nes-test-roms-master/read_joy3/count_errors.nes` | `3cfa68394b8202d5fb84b8b0bea9994de70ed7b12ce2f70117edb1e4332cf2ea` | **PASS** | 1000 compensated reads completed; 47 conflicts are diagnostic events, no explicit test_failed result. Author source branches to failure on incorrect compensated read. |
| 262 | `nes-test-roms-master/read_joy3/count_errors_fast.nes` | `6f2899711449e126e0804898c28bc97f993d7802cece30c12e60ee12bd3b0d6e` | **PASS** | Scoped functional DMC/controller diagnostic: completes 1000 intentionally unprotected reads and displays 22 errors at frame 2400; not certification of exact error rate. |
| 263 | `nes-test-roms-master/read_joy3/test_buttons.nes` | `15f53317fd2adf8454256fdafb4ea6c5fb27940166adcdadd17e9e6fb94fdfac` | **PASS** | Scripted A, B, Select, Start, Up, Down, Left, Right presses and releases: test_buttons Passed |
| 264 | `nes-test-roms-master/read_joy3/thorough_test.nes` | `e59de3d542043acd1dbca1e499ea9987b581f8be168ba88603e6e90826f87cf9` | **PASS** | Screen PASSED |
| 265 | `nes-test-roms-master/scanline/scanline.nes` | `cde711acf138fa8287c7173f2d4862ae17f898d76ca282b12511dbeec1c264ff` | **PASS** | Six sampled frames 60,120,180,300,360,600; no error stars in x199..255 y40..231. Source scanline/scanline.asm. |
| 266 | `nes-test-roms-master/scanline/scanline.unif` | `645dafcb0b3efcc61e3f12786e5677d29e184785a4fed4698660ad5fd6ec3243` | **PASS** | Six sampled frames each (60,120,180,300,360,600) identical within format pair. Error-star ROI x199..255,y40..231 is uniformly background in all six captures. |
| 267 | `nes-test-roms-master/scanline-a1/scanline.nes` | `cde711acf138fa8287c7173f2d4862ae17f898d76ca282b12511dbeec1c264ff` | **PASS** | Six sampled frames 60,120,180,300,360,600; no error stars in x199..255 y40..231. Source scanline-a1/scanline.asm. |
| 268 | `nes-test-roms-master/scanline-a1/scanline.unif` | `645dafcb0b3efcc61e3f12786e5677d29e184785a4fed4698660ad5fd6ec3243` | **PASS** | Six sampled frames each (60,120,180,300,360,600) identical within format pair. Error-star ROI x199..255,y40..231 is uniformly background in all six captures. |
| 269 | `nes-test-roms-master/scrolltest/scroll.nes` | `04ebe8b768ffc31fc1fa18a21f2e1884d0d3df2588f5efee53e881a339874db7` | **PASS** | scrolltest/scroll.s uses sprite 0 split at $C0 and distinct panel scroll. Held right then up; upper region y0..189 changes, bottom y200..239 pixel-identical at all sampled frames 120..420. Zero-page scroll X/Y respond to directions. Verifies split panel stability, not full tile-level or timing accuracy. |
| 270 | `nes-test-roms-master/soundtest/SNDTEST.NES` | `baae326d642b95637d56d4964a0bbd93799088aad111a6fb718193d33e6f4d29` | **PASS** | Controller-edited pulse registers $00=BF and $02=FD, bit selector wrap, channels 1/2/3/0; 43967 nonzero samples in 60 frames, range -4358..4358. Scoped functional pass, not analog calibration. |
| 271 | `nes-test-roms-master/sprdma_and_dmc_dma/sprdma_and_dmc_dma.nes` | `db3199bc1b0bdc07a316b3ab999d8fd8bb361456d2154e364c132cb06a26a10f` | **PASS** | Screen PASSED |
| 272 | `nes-test-roms-master/sprdma_and_dmc_dma/sprdma_and_dmc_dma_512.nes` | `3789f5134b0561b4344e3f4ce08b4d2a416f67435e083917a80d87fdb9d3583c` | **PASS** | Screen PASSED |
| 273 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/01.basics.nes` | `51819e8e502bd88fe3b7244198a074dbeef2e848f66c587be04b04f1f0d4bb52` | **PASS** | Screen PASSED |
| 274 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/02.alignment.nes` | `125bbb3ce1e67370f1f4559c2ad3221e52a3e98880b9789400292b5f3a8b39e6` | **PASS** | Screen PASSED |
| 275 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/03.corners.nes` | `9dd57776bc6267fe6183c5521d67cbe3fccc6662ae545eb2c419949bf39644d3` | **PASS** | Screen PASSED |
| 276 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/04.flip.nes` | `5f7142bddb51b7577f93fa22f9f668efebbeea00346d7255089e1863acb9d46a` | **PASS** | Screen PASSED |
| 277 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/05.left_clip.nes` | `69b329658c17b953f149c2f0de77eb272089df22c815bd2fd3d6f43206791c13` | **PASS** | Screen PASSED |
| 278 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/06.right_edge.nes` | `8e6653fcb869e06873e29e5e4423122ea72ba0bf38f3ba9e39f471420db759a4` | **PASS** | Screen PASSED |
| 279 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/07.screen_bottom.nes` | `05849956f80267838c5b6556310266b794078a4300841cbb36339fd141905a0b` | **PASS** | Screen PASSED |
| 280 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/08.double_height.nes` | `127fd966b6b32d6d88a53c5f59d7e938827783c9ad056091f119be1c4ab21c71` | **PASS** | Screen PASSED |
| 281 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/09.timing_basics.nes` | `311698c717e50150edd0b5fd0016c41de686463205c20efb5630d6adb90859fd` | **PASS** | Screen PASSED |
| 282 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/10.timing_order.nes` | `0f36bc07bfe51c416e3cc1a5231053572aa6b15aa60e6d2fd0568be49b6dc2e9` | **PASS** | Screen PASSED |
| 283 | `nes-test-roms-master/sprite_hit_tests_2005.10.05/11.edge_timing.nes` | `5a7c121f6e76617be88a0a7035c0e402293be5c685c95b97190a8d70835736ab` | **PASS** | Screen PASSED |
| 284 | `nes-test-roms-master/sprite_overflow_tests/1.Basics.nes` | `1a6782f63ccb3a3dd1aa6a24272036c9c3aa232c2d1ff0b21e872741a3ee4fe2` | **PASS** | Screen PASSED |
| 285 | `nes-test-roms-master/sprite_overflow_tests/2.Details.nes` | `6405a7ff1042fe7a50d9bfe521e43460a3251799425bd3e1863b29b67e7cd587` | **PASS** | Screen PASSED |
| 286 | `nes-test-roms-master/sprite_overflow_tests/3.Timing.nes` | `2252ec8fc35932b408f409ef9b6863edf084aa871fc10ad180b0ac4c2468ef8c` | **PASS** | Screen PASSED |
| 287 | `nes-test-roms-master/sprite_overflow_tests/4.Obscure.nes` | `aebf2199344321465ae0d8dcd81f6c528c7f661f31f1814711365b4e573a8263` | **PASS** | Screen PASSED |
| 288 | `nes-test-roms-master/sprite_overflow_tests/5.Emulator.nes` | `cf994454219696de82794f0b84f2bd63458444d12a1171c85bba8697ab94acb4` | **PASS** | Screen PASSED |
| 289 | `nes-test-roms-master/spritecans-2011/spritecans.nes` | `87ccbff575df8679b7474688090ba758c50334bcf3a794ec64867fddded2c61d` | **PASS** | Scoped Sprite Cans animation: OAM active sprites ramp 1/2/8/64 at frames 60/120/300/600, 64 distinct coordinates and ongoing animation/audio through frame 1200; no per-scanline fidelity claim. |
| 290 | `nes-test-roms-master/stars_se/StarsSE.NES` | `8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0` | **FAIL** | Original startup enters unacknowledged APU frame IRQ loop (15904 handler entries, 0/240 scroll updates). Diagnostic-only initial $4017=$40 inhibition restores 240/240 scroll updates and audio; original ROM unchanged, cartridge initialization defect strongly supported. |
| 291 | `nes-test-roms-master/stomper/smwstomp.nes` | `df4a0816e040a622dced4eb9f27fa940a6f1bcf4f8dcec098475680454106af3` | **PASS** | All seven source-defined animation modes, 16 transitions in 900 frames; 643911 nonzero PCM samples; six NES/UNIF frame captures pixel-identical. Scoped functional pass. |
| 292 | `nes-test-roms-master/stomper/smwstomp.unif` | `d1358a557f5e48962d628639b6d87b147435c1e6d0791ea71e9e02f0a04971bf` | **PASS** | Same complete animation sequence and audio count as NES version; six pixel-identical frames. Scoped functional pass. |
| 293 | `nes-test-roms-master/stress/NEStress.NES` | `971783427c1c52fcffb93c79a6962b165d4b6859fd6accc44ba78958a1f3c09b` | **FAIL** | Scripted Start repeated graphics checks; PPU register stage 11/11, sprite stage 11/13 and total after vblank 12/14; collision/limiter errors reproduced. |
| 294 | `nes-test-roms-master/tutor/tutor.nes` | `ce737994efc360c6c58335a8de9d0ddd20dab61f0e96d7b163086f3e7a30f621` | **PASS** | tutor/tutorprg.asm react_to_input/update_sprite: OAM Y 112 at frame 120, 102 after 10 up-input frames, 112 after 10 down-input frames. A reverses direction (dx 1 -> $FF), OAM X decreases by 60 between frames 300 and 360. Functional source-based input/sprite check, not exhaustive PPU accuracy. |
| 295 | `nes-test-roms-master/tvpassfail/tv.nes` | `ef6f28af4f9f893f696be477540373d912cc1b873146ba90273d099988d8e0cc` | **PASS** | verification record 66 scoped original composite-mode flickering PASS lettering; default RGB FAIL retained separately. |
| 296 | `nes-test-roms-master/vaus-test/vaus-test.nes` | `0de3f3de7c8c94261b8b280e2e20e3d5ed0d279afd7117385b0ec7bbd19f50cc` | **PASS** | Both identify correct controller type; positions 80/128/192/64 and 8 correct button readings per layout; player follows. Not analog calibration. |
| 297 | `nes-test-roms-master/vbl_nmi_timing/1.frame_basics.nes` | `719bf4b4ea9022aad4216b159f59846ea57f98c8bddc5069b70286f5b810e998` | **PASS** | Screen PASSED |
| 298 | `nes-test-roms-master/vbl_nmi_timing/2.vbl_timing.nes` | `39231f002784b62e5d0ab67735855198b6b62c6c6ef06b0549333cd818879fb2` | **PASS** | Screen PASSED |
| 299 | `nes-test-roms-master/vbl_nmi_timing/3.even_odd_frames.nes` | `268d5e305ab73a29ff524906f92db7da1944763ea3de464e14a44c5b4199049e` | **PASS** | Screen PASSED |
| 300 | `nes-test-roms-master/vbl_nmi_timing/4.vbl_clear_timing.nes` | `8552a65de49b677cdf7fd419f5ac51f96766786e1e1442f6f9d62c87f4c15c2c` | **PASS** | Screen PASSED |
| 301 | `nes-test-roms-master/vbl_nmi_timing/5.nmi_suppression.nes` | `059c8df6a9b41a95e827608f1c0edb496b763e0c2b861f22614f5f228f1e10aa` | **PASS** | Screen PASSED |
| 302 | `nes-test-roms-master/vbl_nmi_timing/6.nmi_disable.nes` | `4573dcff3c57351b0e6ce76d86334586ba3d1cd6d4f9ec014887e94912f543cf` | **PASS** | Screen PASSED |
| 303 | `nes-test-roms-master/vbl_nmi_timing/7.nmi_timing.nes` | `26a2475828ef9ebd6178129f530a8aaa6f9f1ddd493616f1524d8323d6e56a4c` | **PASS** | Screen PASSED |
| 304 | `nes-test-roms-master/volume_tests/volumes.nes` | `36c4628d400212adb61bc08f2f7b32c522e4c2d3ae949d35304ea4b12fed0df8` | **PASS** | All 36 tones within -2.84..+2.82 dB robust peak-to-peak amplitude vs bundled physical NES recording, normalized to tone 3; analyst ±3 dB criterion. Noise RMS 4.36..7.68 dB higher; unresolved spectral difference. |
| 305 | `nes-test-roms-master/window5/colorwin_ntsc.nes` | `1088c837de409db898a60530fbbe65a0ae4d47cf2662c1b3ef10d527ff6d35c8` | **PASS** | verification record 70: Scoped author-source colored-window raster effect: 32 palette writes match ColorTable on expected scanlines in three frames, all in HBlank; visible text box present. No exact hardware waveform certification. |
| 307 | `nes-test-roms-master/tvpassfail/nested_archive/tv.nes` | `13c395e4f783d712cf96cf8cd5bfcafabb52453d18dbbd81ddb63a27b4b43f91` | **PASS** | verification record 66 scoped original composite-mode flickering PASS lettering; default RGB FAIL retained separately. |

## Separate PAL register (experimental; excluded from primary statistics)

| Status | Files |
|---|---:|
| PASS | 15 |
| FAIL | 1 |
| UNVERIFIED | 0 |
| **Total** | **16** |

Ten PAL APU tests pass under the explicit PAL timing profile; the PAL puzzle passes a scoped solver check. Three window-family originals pass scoped source-based palette timing and rendering checks in verification record 75. PAL NMI alignment remains failed. verification record 79 verifies Retrocoders region gating, playback and input response; full raster/audio fidelity is not certified. PAL results combine previous targeted runs, verification record 29 NMI bus trace and verification record 75 exact-hash raster verification; the alignment failure is unresolved. [Full PAL CSV history](PAL_TEST_ROM_RESULTS.csv).

| ID | ROM path | SHA-256 | Status | Evidence |
|---|---|---|---|---|
| 143 | `nes-test-roms-master/nes15-1.0.0/nes15-PAL.nes` | `eae29885ae9b055d8b34d8589065ef112a27fd22c806ba3ea8e2ae97e76dd78b` | **PASS** | SOLVED! displayed; ordered tiles 1–15, blank last, 155 moves. Not comprehensive timing or hardware validation. |
| 167 | `nes-test-roms-master/nmi_sync/demo_pal.nes` | `8848fb7f7a20c9acb58a4cdeae2d04a9fd4a33159524cec1f77c802d36861851` | **FAIL** | Explicit PAL phase 0: grayscale write observed sl121 dots84/86, elapsed 65556/65558 PPU ticks from preceding vblank start; preceding DMA 513/514 CPU cycles. NMI vector entries alternate dots28/30 at sl241. Existing framebuffer alignment criterion still fails; output phase needs hardware evidence. |
| 197 | `nes-test-roms-master/other/Retrocoders - Years behind.NES` | `d78be2829908465ba503a1554643e7c2c619570c455534a83f30f42362bacf3b` | **PASS** | verification record 79 scoped PAL region gate, animated playback, digital audio and Start response; paired NTSC negative controls and matched-time neutral PAL. |
| 235 | `nes-test-roms-master/other/window2_pal.nes` | `933cb7ff699e7136f4ecc9983b12e92b5b2991c2e6874c6e39a4fed8278f9e77` | **PASS** | All 32 source table writes per frame at scanlines 80–123, initial line 79 and restore 128; visible textbox at corresponding height. Earlier variant shares later source sequence, exact older timing reference unavailable. See verification record 75 trace evidence; scoped raster sequence only. |
| 237 | `nes-test-roms-master/other/window_old_pal.nes` | `c4092bd7d3a2a2d7df0e929e2788016d64eacea5d38c2652c242f027e69eea33` | **PASS** | All 32 source table writes per frame at scanlines 128–171, restore 176; visible textbox. Older variant shares later source sequence, exact older timing reference unavailable. See verification record 75 trace evidence; scoped raster sequence only. |
| 238 | `nes-test-roms-master/pal_apu_tests/01.len_ctr.nes` | `5e4a07738703232dfefce6a26f12da304f333008c60224b27e7fbadf4a7cdc0c` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 239 | `nes-test-roms-master/pal_apu_tests/02.len_table.nes` | `ac5537885469a85e733df1a7a6a0a76a76f157f080c60d04f1128902a45423d4` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 240 | `nes-test-roms-master/pal_apu_tests/03.irq_flag.nes` | `e0c04111c61d0fc671990c5c3ac6cb7f57082ad687b5e11d380277c7d75e56d1` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 241 | `nes-test-roms-master/pal_apu_tests/04.clock_jitter.nes` | `dc85b14f7ece5e7bd4010b831f5b796debfdf338837c8a29a1d221de8c63776d` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 242 | `nes-test-roms-master/pal_apu_tests/05.len_timing_mode0.nes` | `04896f081373f5ab6ce83ce115c5fc0ff823acf831f1499d7d406f4a651e7cbc` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 243 | `nes-test-roms-master/pal_apu_tests/06.len_timing_mode1.nes` | `454b1b6339bd2ea27e3f4e8a8de7e2d95e3afc26940a88255e24a033d42d5a05` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 244 | `nes-test-roms-master/pal_apu_tests/07.irq_flag_timing.nes` | `c91aa1fc7bcb2638f3b07996270eb38c67e8b0fefa1a0db02a34b2e2ffd883c7` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 245 | `nes-test-roms-master/pal_apu_tests/08.irq_timing.nes` | `dee9e8fac623327b04e8160456362cc1fe4ca0b2c8e3f45eedcb6851ebb00aae` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 246 | `nes-test-roms-master/pal_apu_tests/10.len_halt_timing.nes` | `c41238ed0e7f4044c21fcd14c99b9e4516611adbee5c5f139d3bb95bebebcec9` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 247 | `nes-test-roms-master/pal_apu_tests/11.len_reload_timing.nes` | `1e94a9c0d829378f93b460c2c5f875418490401afd50c30cd05ea22113819909` | **PASS** | PASSED displayed; exact file SHA-256 verified. Earlier NTSC outcome retained in historical fields. |
| 306 | `nes-test-roms-master/window5/colorwin_pal.nes` | `bdba02466efc8afbf84eb0de8cea418260cccb097f12dd19d8c3add394d8e233` | **PASS** | All 32 authored table writes per frame at scanlines 128–171, initial line 127 and restore 176; visible textbox. Direct window5 source criterion. See verification record 75 trace evidence; scoped raster sequence only. |

## Separate FDS register (BIOS prerequisite; excluded from primary statistics)

Both original disk images match their recorded hashes. verification record 80 freshly matched the verification record 50 framebuffer reference at all three capture frames for each original; missing and short BIOS controls reject loading. verification record 80 evidence. verification record 50 used the independently matched user-supplied BIOS from verification record 49 and verified each diagnostic displays all 21 success markers and matching result values through 3,008 NTSC frames. No BIOS is distributed. The 292-entry primary cartridge/NSF count is unchanged. Evidence.

| ROM path | SHA-256 | Status | Evidence |
|---|---|---|---|
| `fdsirqtests/fdsirqtests.fds` | `38c3ed71d73c71bd09c54e687173bcc2ceea9aa78c78a2813f6c56106814e86b` | **PASS** | 21/21 displayed IRQ cases; verified BIOS required |
| `fdsirqtests/fdsirqtestsV7_patched.fds` | `3ae386ecdf9137c6ba866eb1f2ecbb3d61954f3a2de9441d2b9e60708579a067` | **PASS** | 21/21 displayed IRQ cases; verified BIOS required |

[Machine-readable FDS register](FDS_TEST_ROM_RESULTS.csv).

<a id="cp128-development-verification-v132-dev"></a>
## Development verification (v1.3.2-dev)

Core API 24, state format 28. Final non-LTO build passed 100/100 ROM-free regression executables and the exact 6,000-frame AccuracyCoin reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147 historical scored reference). Two exact archival NROM mirroring corrections; no new physical mapper implementation or change to diagnostic acceptance. See [Independent [p2] NROM archival mirroring corrections](PROBLEM_SWEEP_CP128.md).

<a id="cp129-development-verification"></a>
## Legacy JF/GxROM conversion latch

Legacy JF/GxROM conversion latch: five exact-image partially redirected JF conversions (mapper 66 archival profile) match canonical mapper 140 startup at 20/20 sampled frames each. Standard GNROM unchanged; new synthetic latch/reset/save-state regression; 101/101 ROM-free executables and exact 6,000-frame AccuracyCoin reference preserved. API 24/state 28 unchanged. See [Legacy JF/GxROM conversion latch](PROBLEM_SWEEP_CP129.md).

## v1.3.2 final local release verification

The original AccuracyCoin ROM hash was independently checked; both fresh build configurations completed 6,000 frames with the recorded Start input and reproduced SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. All 101 ROM-free regressions passed against the fresh non-LTO core. The Markdown primary/PAL/FDS register identities and verdicts reconcile exactly with their CSV records. Other diagnostic results are carried forward, not newly recertified. See [verification history](VERIFICATION_HISTORY.md#v132-release-preparation-cp130-december-13-2026).

<a id="cp131-local-profile-verification"></a>
### Exact-image cold-start profile investigation

The final non-LTO core reproduced the exact 6,000-frame AccuracyCoin reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. The assertions-enabled power-on RAM identity regression passed, including the exact newly profiled original and negative header/size/payload controls. Historical diagnostic and 101-ROM-free-suite results are carried forward; only the targeted regression and AccuracyCoin were freshly run. See [Exact-image cold-start profile investigation](PROBLEM_SWEEP_CP131.md).

Bandai EEPROM open-drain acknowledgment: Bandai EEPROM acknowledgment correction verified by new C01/C02 register-level test with mid-ACK state restoration, actual write and busy polling. 102/102 ROM-free tests and exact AccuracyCoin 6,000-frame reference; physical EEPROM timing remains unverified. [Evidence](PROBLEM_SWEEP_CP138.md).

Bandai board metadata, long-intro verification and mapper 163: explicit mapper 163 synthetic board and loader regression, 103/103 ROM-free tests, exact 6,000-frame AccuracyCoin reference hash. [Scope](PROBLEM_SWEEP_CP139.md).

Legacy Vs. console metadata corrections: 103/103 ROM-free regressions freshly passed, exact 6000-frame AccuracyCoin reference (147/147), and resumable startup integration passed. Three exact legacy Vs. metadata corrections verified on original images; native desktop link and virtual Arcade UI 25/25 and Desktop UI 18/18 passed; physical testing outstanding. [Evidence](PROBLEM_SWEEP_CP143.md).

Exact duplicated mapper-245 PRG geometry correction: fresh 103/103 ROM-free regressions and exact AccuracyCoin 6000-frame reference (147/147); one verified exact duplicated PRG geometry correction and 80/80 unaffected original framebuffer samples. [Evidence](PROBLEM_SWEEP_CP144.md).

<a id="diag004-adjudications"></a>
### Raster and motion diagnostic verification

The raw register retains the observed failures of #183 and #233; their exact test inputs have separately proven invalid acceptance cases. The #183 header selects the middle of an instruction in the exact driver payload. #233 rewards the conflict behavior that the reference Action 53 board design rejects. Neither raw failure is counted as an emulator PASS or as evidence of dump corruption.

<a id="startup078-strict-and-compatibility-mode-comparison"></a>
## Strict and compatibility-mode comparison

Two independent native runs of AccuracyCoin ended at 147/147 with zero skipped. With Compatibility Mode OFF and ON the complete 2 KiB result RAM and final native framebuffer were byte-identical to the frozen baseline. AccuracyCoin is unlisted and receives no workaround. 122 ordinary assertions were rebuilt and passed; two unrelated cases were not run. These tests do not certify every hardware behavior or every game. See [the qualification summary](PROBLEM_SWEEP_STARTUP078.md).

<a id="startup080-optional-mmc5-profiles"></a>
### Optional MMC5 profiles

Both mode settings independently reproduced the reference NTSC AccuracyCoin 147/147 result (zero skipped), including the complete result RAM and native framebuffer. 122 ordinary native tests and 25 SDL desktop checks passed. Two nonstandard combinations used by two exact demo originals are opt-in only and never counted as strict hardware passes. [Evidence and limits](PROBLEM_SWEEP_STARTUP080.md).

<a id="startup081-original-hardware-compatibility-classification"></a>
### Original-hardware compatibility classification

Documentation only. Two additional historical releases are hardware-incompatible, not new strict passes; no option was added. Emulator code and the latest 147/147 qualification remain unchanged from STARTUP080. [Per-game evidence](PROBLEM_SWEEP_STARTUP081.md).

[Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

[correct startup adjudication, no emulator-code change](PROBLEM_SWEEP_STARTUP083.md)

[exact archived board identification and regressions](PROBLEM_SWEEP_STARTUP084.md)

[exact boards, regional tests and damage controls](PROBLEM_SWEEP_STARTUP085.md)

[Master Fighter II: lossless archival layout](PROBLEM_SWEEP_STARTUP086.md)

[Peach's Nightmare beta: fixed-bank NROM identification](PROBLEM_SWEEP_STARTUP087.md)

[Jumpy Demo: default-off display workaround](PROBLEM_SWEEP_STARTUP088.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 122 in-scope native regressions and 27 desktop checks. No new strict pass.

[Two expanded Top Secret Chinese translations: optional final program bank](PROBLEM_SWEEP_STARTUP089.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 122 in-scope native regressions and 29 desktop checks. No new strict pass.

[Three Bung Game Doctor disks recovered losslessly](PROBLEM_SWEEP_STARTUP090.md). Three newly verified strict startup/equivalent results; full AccuracyCoin twice 147/147, 122 in-scope native regressions, and 29 desktop checks.

[Documented mapper-34 mismatch: Bio Senshi Dan archival conversion](PROBLEM_SWEEP_STARTUP091.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 122 in-scope native regressions and 30 desktop checks. No new strict pass.

STARTUP093 added one standard NROM address-mirroring test: 123 native tests now pass (two previously excluded remain out of scope), with 147/147 AccuracyCoin in strict and optional-unlisted modes. Two independent small-PRG cartridge checks agree through 3,000 frames; this is not a claim of full game compatibility. [Details](PROBLEM_SWEEP_STARTUP093.md).

[Regional PAL music-player startup](PROBLEM_SWEEP_STARTUP094.md). No core or regression-baseline change.

[mixed cartridge identification](PROBLEM_SWEEP_STARTUP095.md). No core or test-baseline change.

[Subor III: historical educational cartridge conversion](PROBLEM_SWEEP_STARTUP096.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 123 in-scope native regressions and 31 desktop checks. No new strict pass.

[Two MMC3 King of Fighters conversions: cold-start APU IRQ](PROBLEM_SWEEP_STARTUP097.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 123 in-scope native regressions and 33 desktop checks. No new strict pass.

[Nintendo Test Cart composite image](PROBLEM_SWEEP_STARTUP098.md). No core or test-baseline change.

[Three legacy mapper-15 conversions: cartridge RAM wiring](PROBLEM_SWEEP_STARTUP099.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 123 in-scope native regressions and 38 desktop checks. No new strict pass.

[regional Chinese story-selection menu](PROBLEM_SWEEP_STARTUP100.md). No accuracy-baseline or core change.

[Two Dragon Ball conversions: verified bank-latch and helper-RAM requirement](PROBLEM_SWEEP_STARTUP101.md). Strict and optional-unlisted AccuracyCoin 147/147, identical result RAM and final framebuffer; 123 in-scope native regressions and 40 desktop checks. No new strict pass.


**STARTUP103 (commercial ledger only):** no production code changed; the previous exact 147/147 AccuracyCoin qualification is carried forward and was not rerun. A homebrew title was reclassified to a graphics failure, not a diagnostic failure. [Evidence](PROBLEM_SWEEP_STARTUP103.md).

[exact L146 archival cartridge type corrected; title verdict unchanged](PROBLEM_SWEEP_STARTUP104.md).

## Extended input and later scoped audio qualification

See [extended input qualification](EXTENDED_INPUT_QUALIFICATION.md). The independently scoped diagnostic audit of the earlier core recorded 291 positive criteria among 310 paths, 12 valid open criteria, six documented original/criterion exceptions and one unverified accessory editor. It used different scoped criteria from the historical tabular register above and was not rerun in its entirety here. Four authored audio criteria were qualified; the five sampled isolated APU diagnostic signals retained exact PCM hashes on the extended-input core. This is not a claim of analog waveform or universal hardware equivalence. The F003 board correction and 20 original mapper-245 comparison routes are described in [the hardware report](PROBLEM_SWEEP_STARTUP107.md).
