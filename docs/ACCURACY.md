# CipherNES v1.1.1 — Accuracy

## AccuracyCoin — 147 / 147

The released v1.1 core passed all 147 scored NTSC AccuracyCoin tests by Chris Siebert. The v1.1.1 regression reproduced the result, and the December 3, 2026 extended baseline below independently confirmed it with zero failures or skipped tests.

| Validation | Result |
|---|---|
| ROM | `AccuracyCoin.nes` |
| SHA-256 | `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622` |
| Scored tests | **147 / 147 (100%)** |
| Failed / skipped | 0 / 0 |
| Target | NTSC |

![Actual CipherNES v1.1 AccuracyCoin final results screen](../assets/screenshots/accuracycoin-147-of-147.png)

The reference screenshot and regression provenance are documented in the [README AccuracyCoin entry](../README.md#accuracycoin--147--147). AccuracyCoin is a hardware-accuracy suite, not a guarantee of complete hardware accuracy.

## Extended test ROM baseline — December 3, 2026

Local baseline from the user-supplied archive, December 3, 2026 (EST). During the baseline run, no emulator fixes or changes to core/frontend were made; testing was performed locally without GitHub or Google Drive changes. All 309 ROM-like files were offered to the unchanged core; 306 unique SHA-256 hashes. Files rather than unique hashes are the primary counting unit. AccuracyCoin counts as one ROM, separately reporting its 147 individual scored cases. No historical results imported from the collection's `status.txt` or `test_roms.xml`.

### Results

| Status | Files |
|---|---:|
| PASS | 174 |
| FAIL | 2 |
| UNVERIFIED | 133 |
| Total | 309 |

Scored file pass rate: 174/176 (98.86%), including the two UNIF loader failures. This is **not** a percentage of all NES hardware accuracy, and manual/blocked/region-mismatched tests are excluded from the scored denominator.

**AccuracyCoin: 147/147, zero failures/skips**, 6000 frames, Start at frames 301–305; confirmed via result tally RAM and final nametable. SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.

#### Scoring categories

| Status | Category | Files |
|---|---|---:|
| FAIL | Loader | 2 |
| PASS | Documented CRC | 2 |
| PASS | Documented visual criterion | 2 |
| PASS | Explicit screen | 38 |
| PASS | Interactive self-scoring | 2 |
| PASS | Legacy completion | 2 |
| PASS | Legacy result code | 16 |
| PASS | Self-scoring | 111 |
| PASS | Source-defined completion | 1 |
| UNVERIFIED | Audio reference required | 4 |
| UNVERIFIED | Demo / no oracle | 1 |
| UNVERIFIED | Diagnostic / no threshold | 1 |
| UNVERIFIED | Display calibration | 3 |
| UNVERIFIED | Invalid source image | 1 |
| UNVERIFIED | Manual / no oracle | 32 |
| UNVERIFIED | Missing prerequisite | 2 |
| UNVERIFIED | Mixed demos / manual diagnostics | 59 |
| UNVERIFIED | PAL target unavailable | 15 |
| UNVERIFIED | Peripheral required | 2 |
| UNVERIFIED | Unsupported format | 13 |

### Failures and unresolved areas

- The two UNIF scanline files reject the unsupported `NES-NROM-128` board, with identical SHA-256. Corresponding iNES versions meet the sampled no-visible-error-stars criterion. This is a loader failure, not a demonstrated PPU timing failure.
- `mmc3_test/6-MMC6.nes`: default MMC3B/C run FAIL #3; alternate IRQ revision PASS, as appropriate to its source-defined silicon behavior. Both runs are retained. No changes made to mapper logic. This legacy ROM tests alternate IRQ behavior, not exhaustive MMC6 RAM/protection.
- PAL-specific files were executed on the NTSC-only core; seven PAL APU files report failures and three pass on NTSC, but none establish PAL accuracy.
- The two FDS tests require an 8192-byte owner-supplied BIOS, not included. NSF files cannot be executed through the cartridge loader. One `.NES` has a malformed header.
- Audio mixer ROMs completed and PCM was captured; their subjective audible criteria were not adjudicated. Other interactive display calibration tests, demos, unsupported peripherals and diagnostic-only ROMs remain unverified, not automatically failed or passed.
- The collection includes old and new revisions, aggregate and individual tests, overlapping tests and exact duplicates. Their results are not independent hardware-feature counts.

### Method and reproducibility

- Source ZIP SHA-256: `a65ed122d300ecb96f5c7d141f8ef97a429fcec5d8957995f761e0d23ebe9e7b`. Archive comment commit: `652d91d3a01dc2b41e25468bf4d65004f6e41ab3`. Version 1.1.1, API 13, state format 17.
- Test ZIP SHA-256: `20234b3eda3774f8ee691ddfe9fe2f263240dab7c641fddf9e86f6e66d4593e3`. Two nested archives: `nes-test-roms-master.zip`, `AccuracyCoin-main.zip`.
- Built all existing core translation units with GNU C++17, `-O2 -DNDEBUG`, non-LTO; headless harness includes the core implementation solely to inspect read-only status/nametable/RAM. Core source unchanged; normal frame API and audio draining used. Default RAM power profile. No game-specific emulator fixes.
- Initial pass used 120 frames for most ROMs, 1500 for longer suites, 6000 for AccuracyCoin, 60 for other formats. Follow-ups extended execution to 900–3600 frames, issued requested soft resets (including two for `4017_written`), selected source-documented IRQ revision, exercised the CPU timing suite with B held and controller test with all eight inputs, and ran both nestest pages.
- Verified modern terminal signature `$6001-$6003=DE B0 61`, final `$6000 < $80`, documented legacy `$01`, explicit screen results, accepted CRCs, and specific interactive/visual criteria. Program completion or a nonblack frame alone is not PASS.
- Runtime evidence contains per-run logs with full internal RAM and four nametables; PCM and selected raw framebuffer captures are separate supplemental evidence. First-run outputs are preserved. The harness evolved between passes to improve test input handling only. `probe3.cpp` contains the final corrected Start-button sequence for nestest; early A-button menu-only trials did not count as pass.
- Limitations: headless core rather than desktop/frontend verification; only deterministic default CPU/PPU startup alignment used; sampled visual rather than exhaustive frame/analog comparison.

### Full test-ROM register

`PASS` / `FAIL` / `UNVERIFIED` refer to the applicable criteria above. Full hash is SHA-256 over the original file bytes.

| ID | ROM path (relative to collection) | SHA-256 | Status | Evidence |
|---|---|---|---|---|
| 000 | `AccuracyCoin.nes` | `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622` | **PASS** | 147/147, 0 skipped; RAM $37=147 total, $38=147 passed, $3F=0 skipped; final nametable confirms 147 / 147. |
| 001 | `240pee/240pee-bnrom.nes` | `21f3e85683b32d2a6cea7adc134b7811dc94285c1cef5522df13a186995fb71e` | **UNVERIFIED** | Interactive video/display calibration suite; no single automatic accuracy result. |
| 002 | `240pee/240pee.nes` | `228a370b32daacec4c95927aa18243a57be2d45d1d038479ba9d4bb19d05985e` | **UNVERIFIED** | Interactive video/display calibration suite; no single automatic accuracy result. |
| 003 | `MMC1_A12/mmc1_a12.nes` | `42f622a8f3c5d352cdffdad7e2fdbc982c9ef97cf83e98ac71230df86cc85fc1` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 004 | `PaddleTest3/PaddleTest.nes` | `3b4ab0f028e6e977a2e8856aa273e2d3452b8bb761ab7aad5a3f95d30fef6a02` | **UNVERIFIED** | Screen says ND (paddle dial could not be read); no supported paddle input exercised. |
| 005 | `apu_mixer/dmc.nes` | `036e7a3222f56e7a823b693bae0243e6c8c7ae032defbbd15c8631da468d6ea7` | **UNVERIFIED** | Program completed with status 0, but author requires audible cancellation/noise assessment; PCM captured, not objectively scored. |
| 006 | `apu_mixer/noise.nes` | `47b637cc911dc4416f55891c67976780e0985b6729b339a3f1db277ef6bd4910` | **UNVERIFIED** | Program completed with status 0, but author requires audible cancellation/noise assessment; PCM captured, not objectively scored. |
| 007 | `apu_mixer/square.nes` | `b16e333a2d3698201fc45c21375507a80981928562d3b10f865e23da3922696a` | **UNVERIFIED** | Program completed with status 0, but author requires audible cancellation/noise assessment; PCM captured, not objectively scored. |
| 008 | `apu_mixer/triangle.nes` | `3756d4be75126ab51b40e013e60a125e0f6f198307dcfb9612cd4477f6762279` | **UNVERIFIED** | Program completed with status 0, but author requires audible cancellation/noise assessment; PCM captured, not objectively scored. |
| 009 | `apu_reset/4015_cleared.nes` | `ef83bc2831f0ddb9e563ac5cbcfa21b129f092911ef42adabae7d47b3e990d95` | **PASS** | Blargg signature DE B0 61, status $00; 4015_cleared  Passed |
| 010 | `apu_reset/4017_timing.nes` | `0e6072c6dcee98fb73dc7f3af2e48face78be300e8510515ed48dc75d15c1f13` | **PASS** | Blargg signature DE B0 61, status $00; Delay after effective $4017 write: 11  4017_timing  Passed |
| 011 | `apu_reset/4017_written.nes` | `022bd3b45a733179d9a0a9bf0311d09ca81419d7e7434e6f559e42650b39616b` | **PASS** | Blargg signature DE B0 61, status $00; 4017_written  Passed |
| 012 | `apu_reset/irq_flag_cleared.nes` | `e2435b213bf21065b7c9c645359500c1c860a7395d12d051232ab14dad1b0bb5` | **PASS** | Blargg signature DE B0 61, status $00; irq_flag_cleared  Passed |
| 013 | `apu_reset/len_ctrs_enabled.nes` | `e05546cbfaa1414d9193b0212084b324ea6b13130af5f171a34c9e574f5ac373` | **PASS** | Blargg signature DE B0 61, status $00; len_ctrs_enabled  Passed |
| 014 | `apu_reset/works_immediately.nes` | `c750113762ee375319b1bfbf65c457875dbb194649d7e7b3594fba38eb8eefa1` | **PASS** | Blargg signature DE B0 61, status $00; works_immediately  Passed |
| 015 | `apu_test/apu_test.nes` | `00d4722bae1c82a14528dd3220462d3fb9ce4b14b8cec996619dea23e07fef0a` | **PASS** | Blargg signature DE B0 61, status $00; 8-dmc_rates  Passed All 8 tests passed |
| 016 | `apu_test/rom_singles/1-len_ctr.nes` | `aacf86c1d773badd11392e54506a43a06a3dd0b67a4c255909d1daf770a4a1e2` | **PASS** | Blargg signature DE B0 61, status $00; 1-len_ctr  Passed |
| 017 | `apu_test/rom_singles/2-len_table.nes` | `c002ff1483b4dfb36a6eb004d49739cd58a2dff16e0bac167d5a7c12235caeeb` | **PASS** | Blargg signature DE B0 61, status $00; 2-len_table  Passed |
| 018 | `apu_test/rom_singles/3-irq_flag.nes` | `dd888551665937391a2d691b1f96d1858316dbfce4951306146e9e396367f079` | **PASS** | Blargg signature DE B0 61, status $00; 3-irq_flag  Passed |
| 019 | `apu_test/rom_singles/4-jitter.nes` | `bff573d72d0f134fe307f0bb8b968b8d2ffdb85e8aadad9c152839068d6db32a` | **PASS** | Blargg signature DE B0 61, status $00; 4-jitter  Passed |
| 020 | `apu_test/rom_singles/5-len_timing.nes` | `4d88f8cc0b21303dc151af4d0f4169d79284634a73082d7ea1ae5cfafedd1e46` | **PASS** | Blargg signature DE B0 61, status $00; 5-len_timing  Passed |
| 021 | `apu_test/rom_singles/6-irq_flag_timing.nes` | `fc1daff82dd1a49c7c1242392ffbf1c6f44fb70156868582117f2a844cc4dffd` | **PASS** | Blargg signature DE B0 61, status $00; 6-irq_flag_timing  Passed |
| 022 | `apu_test/rom_singles/7-dmc_basics.nes` | `547324867ee0ba2aa11401001d8d1288530aa4e0ecaaac1667ce79980a388ec1` | **PASS** | Blargg signature DE B0 61, status $00; 7-dmc_basics  Passed |
| 023 | `apu_test/rom_singles/8-dmc_rates.nes` | `5d9a79a505b37fa277cacc95a362f7e2a56e59ace7a698213d78432cc06a8867` | **PASS** | Blargg signature DE B0 61, status $00; 8-dmc_rates  Passed |
| 024 | `blargg_apu_2005.07.30/01.len_ctr.nes` | `e1e3a29ab5369ab84a6f5f2f426c64bde86b9a1d26a906739d43fbf624bb8829` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 025 | `blargg_apu_2005.07.30/02.len_table.nes` | `63cc6a57fae3da5e30df9520d02b723c5b93789e8a6eef6793f876345b245b51` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 026 | `blargg_apu_2005.07.30/03.irq_flag.nes` | `6f71c7e3de4b6c00da92c20a86c1c2095196a55dc201ee3286004ecf33a08c2f` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 027 | `blargg_apu_2005.07.30/04.clock_jitter.nes` | `46fa69b26fe8c24dc1d0b5908f90ab0141972eeb607bd563d28f53d6f4543fe6` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 028 | `blargg_apu_2005.07.30/05.len_timing_mode0.nes` | `606802d6849ccfcf74e907a8512c03a50d443752d1f616e62a242a1fa7eca0ff` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 029 | `blargg_apu_2005.07.30/06.len_timing_mode1.nes` | `0f34e26d56ad235d8d6d63565ed4728fbd0b9b8590a4fd4048eaf64283b429d4` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 030 | `blargg_apu_2005.07.30/07.irq_flag_timing.nes` | `851c9698941d51da34b4bfbc9644aa08ee41b39c6c814cc9b8412c204ea68085` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 031 | `blargg_apu_2005.07.30/08.irq_timing.nes` | `0a20a2b9ca9a8e78d65b500b161294c889399f0ff048edd104b07b15255946ca` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 032 | `blargg_apu_2005.07.30/09.reset_timing.nes` | `bb04f8328a51abb2d17e6e5362b8375f3cbfbf0641733d068b22f23e7dc588e6` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 033 | `blargg_apu_2005.07.30/10.len_halt_timing.nes` | `cbdaa9a5cf9c19ba2360d3349a47922eec25a3e610374d963c422f2b67c57ac9` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 034 | `blargg_apu_2005.07.30/11.len_reload_timing.nes` | `40e633285a4a8710780bfd80d346dee62406f4be161eb75615f469cd9e84e132` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 035 | `blargg_litewall/blargg_litewall-10c.nes` | `8e3e5669e1ca099cfe67b25549e7502fd31f38b9588b2cfedb945e34a2bb9327` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 036 | `blargg_litewall/blargg_litewall-9.nes` | `d6ef2a72c283c26326c26952a9449ae907274e7d099561d27b67c14986c3b3a8` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 037 | `blargg_litewall/litewall2.nes` | `2e46679309c8c5b696e31f1be374ff973c5efbbe72ae4c622ddc989b4bad8979` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 038 | `blargg_litewall/litewall3.nes` | `e5cb07617aa7902fc721507a1f7b682cf04ddfd66f5ad9575f1ba1536e1e2c44` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 039 | `blargg_litewall/litewall5.nes` | `bdfc225989e2ecf1c50c03ecce20a69bb457819471110c8a45e0d9863824e3d4` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 040 | `blargg_nes_cpu_test5/cpu.nes` | `782b97d45ade98f642893341277bf161d6ff0f973fd0de0de3753d844e931940` | **PASS** | All tests complete; all 11 test names printed, no failed-opcode entries (bundled readme specifies failure listing). |
| 041 | `blargg_nes_cpu_test5/official.nes` | `5b412b3940abe3f9ed562b86b93cf660688bee95eba927c4dacd53c9da89fe9a` | **PASS** | All tests complete; all 11 test names printed, no failed-opcode entries (bundled readme specifies failure listing). |
| 042 | `blargg_ppu_tests_2005.09.15b/palette_ram.nes` | `11c1de16c67795b247169819a34b9d4dd46165478d6de19d7cd6e7311e906a80` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 043 | `blargg_ppu_tests_2005.09.15b/power_up_palette.nes` | `4a02958db36d1e1affb6e6b80d556e4a6840847cc42027d2c875fbe917db9f49` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 044 | `blargg_ppu_tests_2005.09.15b/sprite_ram.nes` | `81275795ea64dfe22f05e35ef3316e6cf84eba40fc9538fc637a08bf263a3110` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 045 | `blargg_ppu_tests_2005.09.15b/vbl_clear_time.nes` | `1a1d3ae8062ce0d4f1f3eafa35bf3c3e5df94fe198e7630a09678a60b03b73a0` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 046 | `blargg_ppu_tests_2005.09.15b/vram_access.nes` | `a0cde2a3c98d9f62afcba62d4e8f4f4228574ff96ce96fbfdc777e1393c16ee6` | **PASS** | On-screen $01; bundled documentation defines $01 as all tests passed. |
| 047 | `branch_timing_tests/1.Branch_Basics.nes` | `7b69e3044eaeb86317147a900d1f4a467b666f59d375ec1ba6658233f23786cd` | **PASS** | Visible result: BRANCH TIMING BASICS / PASSED |
| 048 | `branch_timing_tests/2.Backward_Branch.nes` | `f7966e9b86b04b4adb987439a442e926e9cfe6bb71436dd5dd56f41f9eb029a4` | **PASS** | Visible result: BACKWARD BRANCH TIMING / PASSED |
| 049 | `branch_timing_tests/3.Forward_Branch.nes` | `d0fbc6b1899bc948172c45f37a981eb0dade212d7e807cc56efedae93d6f9c9b` | **PASS** | Visible result: FORWARD BRANCH TIMING / PASSED |
| 050 | `cpu_dummy_reads/cpu_dummy_reads.nes` | `db4f91b80c5fbc123e7dcb420fb7fea9b8a18613edf4de7f3d1e3ed95e3117c9` | **PASS** | Visible result: cpu_dummy_reads / Passed |
| 051 | `cpu_dummy_writes/cpu_dummy_writes_oam.nes` | `7c1d71a38b2e873d0874add8b823ff39b99151bb29f50096d8021787020c566c` | **PASS** | Blargg signature DE B0 61, status $00; ?[1;34m1F?[1;34m3F?[1;34m5F?[1;34m7F?[1;34mDF?[1;34mFF  ?[1;34m03?[1;34m23?[1;34m43?[1;34m63?[1;34mC3?[1;34mE3 ?[1;34m13?[1;34m33?[1;34m53?[1;34m73?[1;34mD3?[1;34mF3  ?[1;34m1B?[1;34m3B?[1;34m5B?[1;34m7B?[1;34mDB?[1;34mFB               ?[0;37m Passed |
| 052 | `cpu_dummy_writes/cpu_dummy_writes_ppumem.nes` | `f59ac329f4872277ccbeff9dd595b901d861af8d53e8a43dcca93bb86752a6b3` | **PASS** | Blargg signature DE B0 61, status $00; ?[1;34m1F?[1;34m3F?[1;34m5F?[1;34m7F?[1;34mDF?[1;34mFF  ?[1;34m03?[1;34m23?[1;34m43?[1;34m63?[1;34mC3?[1;34mE3 ?[1;34m13?[1;34m33?[1;34m53?[1;34m73?[1;34mD3?[1;34mF3  ?[1;34m1B?[1;34m3B?[1;34m5B?[1;34m7B?[1;34mDB?[1;34mFB               ?[0;37m Passed |
| 053 | `cpu_exec_space/test_cpu_exec_space_apu.nes` | `9036b3d64b7f4e0ac7d44ed85eafb4b2f93ffd2ca2ddecc19f1e0d2bec3574fe` | **PASS** | Blargg signature DE B0 61, status $00; ?40E8 ?????40E9 ?????40EA ?????40EB ?????40EC ?????40ED ?????40EE ?????40EF ?????40F0 ?????40F1 ?????40F2 ?????40F3 ?????40F4 ?????40F5 ?????40F6 ?????40F7 ?????40F8 ?????40F9 ?????40FA ?????40FB ?????40FC ?????40FD ?????40FE ?????40FF ?[0;37m Passed |
| 054 | `cpu_exec_space/test_cpu_exec_space_ppuio.nes` | `9f7f24d420033e032f5da0e1eb721cce1d843e032b31973acddb0255ef479251` | **PASS** | Blargg signature DE B0 61, status $00;  I/O space.  In addition, it will be tested that an RTS instruction does a dummy read of the byte that immediately follows the instructions.  ?[0;37m?[1;34mJSR+RTS TEST OK JMP+RTS TEST OK RTS+RTS TEST OK JMP+RTI TEST OK JMP+BRK TEST OK ?[0;37m Passed |
| 055 | `cpu_interrupts_v2/cpu_interrupts.nes` | `ccbac4e824eb96ecfe8b82d331a083be186eb6776aa57e25c52251eaf7df9c4f` | **PASS** | Blargg signature DE B0 61, status $00; 00  03 03 00  04 02 00  05 01 00  06 04 03  07 03 03  08 02 03  09 01 03   test_branch_taken T+ CK PC 00 02 04  01 01 04  02 03 07  03 02 07  04 05 0A  05 04 0A  06 03 0A  07 02 0A  08 01 0A  09 03 0A    5-branch_delays_irq  Passed All 5 tests passed |
| 056 | `cpu_interrupts_v2/rom_singles/1-cli_latency.nes` | `e402d36118f77dcbbe8ddca90c15fc76a46bcb30b25cb028c383e4a621de5fc0` | **PASS** | Blargg signature DE B0 61, status $00; 1-cli_latency  Passed |
| 057 | `cpu_interrupts_v2/rom_singles/2-nmi_and_brk.nes` | `6e6bf6205930afcfebdc213c583df53986a688a8b36f8856b805ef4c1853e6eb` | **PASS** | Blargg signature DE B0 61, status $00; NMI BRK 00 27  36  00  26  36  00  26  36  00  36  00  00  36  00  00  36  00  00  36  00  00  36  00  00  27  36  00  27  36  00   2-nmi_and_brk  Passed |
| 058 | `cpu_interrupts_v2/rom_singles/3-nmi_and_irq.nes` | `3008a9524d174a8aca562ff0361eba81da53e38cf1ebb5125322fe151f14d945` | **PASS** | Blargg signature DE B0 61, status $00; NMI BRK 23  00  21  00  21  00  20  00  20  00  20  00  20  00  20  00  20  00  20  00  25  20  25  20   3-nmi_and_irq  Passed |
| 059 | `cpu_interrupts_v2/rom_singles/4-irq_and_dma.nes` | `6d7b4c1947ada64679af56cf0c227286b2408afe1747dfaa4dc7363d57ff87f6` | **PASS** | Blargg signature DE B0 61, status $00; 0 +0 1 +1 1 +2 2 +3 2 +4 4 +5 4 +6 7 +7 7 +8 7 +9 7 +10 8 +11 8 +12 8 +13 ... 8 +524 8 +525 8 +526 9 +527  4-irq_and_dma  Passed |
| 060 | `cpu_interrupts_v2/rom_singles/5-branch_delays_irq.nes` | `f9e10b4a24d8f3cd3e51fb7457c72858aab96a6467fdbbd806d0661c2d32fdc7` | **PASS** | Blargg signature DE B0 61, status $00; D  01 01 0D  02 04 00  03 03 00  04 02 00  05 01 00  06 04 03  07 03 03  08 02 03  09 01 03   test_branch_taken T+ CK PC 00 02 04  01 01 04  02 03 07  03 02 07  04 05 0A  05 04 0A  06 03 0A  07 02 0A  08 01 0A  09 03 0A    5-branch_delays_irq  Passed |
| 061 | `cpu_reset/ram_after_reset.nes` | `f1802a5618aaaa0c4d592caa45b0b13c54082af93fc311bda0c27bceacbc7c7f` | **PASS** | Blargg signature DE B0 61, status $00; ram_after_reset  Passed |
| 062 | `cpu_reset/registers.nes` | `a30f33fb6c9f56012fba38dc85ddc3dccc06bfc0b25fef7711b63f8207279715` | **PASS** | Blargg signature DE B0 61, status $00; A  X  Y  P  S 34 56 78 FF 0F   registers  Passed |
| 063 | `cpu_timing_test6/cpu_timing_test.nes` | `6ab4fe8af23b12ca0dfccfc030de3d4069bf2498e3ef20ddcf1ca75555065b85` | **PASS** | Default official-only mode PASSED; separate B-held official + undocumented mode also PASSED. |
| 064 | `dmc_dma_during_read4/dma_2007_read.nes` | `a2e0fa3f6f155cbe0b8c9517b2f6a57f1fd68f13711c11d6d2fe5676c522d7b2` | **PASS** | Observed 5E3DF9C4; source accepts 159A7A8F, 5E3DF9C4. |
| 065 | `dmc_dma_during_read4/dma_2007_write.nes` | `54c75d491c685fb4cfff281bcf3e199a41e95f6c523e2b0607d67ba039f19f84` | **PASS** | Visible result: 11 11 AA 33 44 55 66 77 / 11 11 AA 33 44 55 66 77 / 11 11 AA 33 44 55 66 77 / 11 11 AA 33 44 55 66 77 / 11 11 AA 33 44 55 66 77 / dma_2007_write / Passed |
| 066 | `dmc_dma_during_read4/dma_4016_read.nes` | `c6af72e11c197b449129921a9992db2351d9121bb593b3d0ab71895b646b0ebe` | **PASS** | Visible result: 08 08 07 08 08 / dma_4016_read / Passed |
| 067 | `dmc_dma_during_read4/double_2007_read.nes` | `779e6e7db863a7405a3dda8723b8517a23d271e78ce4802970fb0a7d3039ce6b` | **PASS** | Observed 85CFD627; source accepts 85CFD627, F018C287, 440EF923, E52F41A5. |
| 068 | `dmc_dma_during_read4/read_write_2007.nes` | `bc5281ca3f12a6d0ac9fe1a5e727ecc3cac5fc6a47f45ac130d644f0dbd522cf` | **PASS** | Visible result: 33 11 22 33 09 55 66 77 / 33 11 22 33 09 55 66 77 / read_write_2007 / Passed |
| 069 | `dmc_tests/buffer_retained.nes` | `32aaccfa2fda811d1127feeaf4dcf36cf1803cca866800c71815dfb86254daae` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 070 | `dmc_tests/latency.nes` | `346c182ce408280a4fb14513f18ae519b135136a250ed3738abc295a6a1b2208` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 071 | `dmc_tests/status.nes` | `ef18582e0625dfe522bdf2f8b0b16cd221c630940fbc97c52c8cf23832ce92bd` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 072 | `dmc_tests/status_irq.nes` | `81013c38721e966f037969aae7c66a5f904fc706f96437910b93f7262cb77a70` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 073 | `dpcmletterbox/dpcmletterbox.nes` | `dbf91829a13baa8ab672fb6846be7c5ca8f5e2826ef939c189e261ed9ba43729` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 074 | `exram/mmc5exram.nes` | `8297cfb986a8393ffbd47549b120d16fac53c1bf96da4f26ceb9ff30ecca50d2` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 075 | `fdsirqtests/fdsirqtests.fds` | `38c3ed71d73c71bd09c54e687173bcc2ceea9aa78c78a2813f6c56106814e86b` | **UNVERIFIED** | Load refused: required 8192-byte disksys.rom FDS BIOS absent. |
| 076 | `fdsirqtests/fdsirqtestsV7_patched.fds` | `3ae386ecdf9137c6ba866eb1f2ecbb3d61954f3a2de9441d2b9e60708579a067` | **UNVERIFIED** | Load refused: required 8192-byte disksys.rom FDS BIOS absent. |
| 077 | `full_palette/flowing_palette.nes` | `bcac93cba22243da0625e82126c4c12bf529b20b57dcc626d8cb0776df5156f0` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 078 | `full_palette/full_palette.nes` | `7924ba0a808fb1b7029fab5b3fcfe08c8a318a9bdae2948258ffdcbb8d99b657` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 079 | `full_palette/full_palette_smooth.nes` | `cf3dccb3e149d6edfd53d1d020bce988973c732f51e5cfbedac1c69fedec495f` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 080 | `instr_misc/instr_misc.nes` | `b6762e20a285216304dfd2b5e1f192459354b23a5e48b2f5f9fb7cb0dac51243` | **PASS** | Blargg signature DE B0 61, status $00; 04-dummy_reads_apu  Passed All 4 tests passed |
| 081 | `instr_misc/rom_singles/01-abs_x_wrap.nes` | `892e892b3b5d3526913b5491252f628d987baf44509dd28a7d109efc8a16bacc` | **PASS** | Blargg signature DE B0 61, status $00; 01-abs_x_wrap  Passed |
| 082 | `instr_misc/rom_singles/02-branch_wrap.nes` | `2e535f572a16ab0e27bf6e076de6aaa2a9885c9ae1b02acda7853810529b24c5` | **PASS** | Blargg signature DE B0 61, status $00; 02-branch_wrap  Passed |
| 083 | `instr_misc/rom_singles/03-dummy_reads.nes` | `9210b8a274c060e0abf9cf7a9f4a140598a8fa01ce852b0a9aef500c9728e822` | **PASS** | Blargg signature DE B0 61, status $00; 03-dummy_reads  Passed |
| 084 | `instr_misc/rom_singles/04-dummy_reads_apu.nes` | `3e4e974a57b82247861576bc855b589fa6d00291ec159f79795c9e3f50c39fef` | **PASS** | Blargg signature DE B0 61, status $00; 04-dummy_reads_apu  Passed |
| 085 | `instr_test-v3/all_instrs.nes` | `0c276c84b578ac43b7bce7f611c29a4d77e8d06b2336b362ae4024a67fefbe02` | **PASS** | Blargg signature DE B0 61, status $00; All 15 tests passed |
| 086 | `instr_test-v3/official_only.nes` | `5f331a713ff60c496e9d0173332dd37365080c62158ffc71ba2d9f8bbdc62c99` | **PASS** | Blargg signature DE B0 61, status $00; All 15 tests passed |
| 087 | `instr_test-v3/rom_singles/01-implied.nes` | `3093a51eb7f5c7c6af138ab74486e79df2488e6a0814e67e415ae67e1975a367` | **PASS** | Blargg signature DE B0 61, status $00; 01-implied  Passed |
| 088 | `instr_test-v3/rom_singles/02-immediate.nes` | `5ce057d05b17f7a1548cbb13c80a22a9e9ed46e715f228110fb3c169f98210c8` | **PASS** | Blargg signature DE B0 61, status $00; 02-immediate  Passed |
| 089 | `instr_test-v3/rom_singles/03-zero_page.nes` | `cf6b1f841b593a58e80d607dee25d2826cb2a26e39ff4eb082f21cde7946f96e` | **PASS** | Blargg signature DE B0 61, status $00; 03-zero_page  Passed |
| 090 | `instr_test-v3/rom_singles/04-zp_xy.nes` | `248fc480302c9d97aaff693e50fc6658eb3dfc38e17374b91a6b47fcd84d784a` | **PASS** | Blargg signature DE B0 61, status $00; 04-zp_xy  Passed |
| 091 | `instr_test-v3/rom_singles/05-absolute.nes` | `eb396171be156bdb82caa1f447d883fac95f6e037d25b28c6c1970469caf981b` | **PASS** | Blargg signature DE B0 61, status $00; 05-absolute  Passed |
| 092 | `instr_test-v3/rom_singles/06-abs_xy.nes` | `9267bde58135ac34b959b0b299f4ac7a65a66813edce2266d9d5532b162afa3f` | **PASS** | Blargg signature DE B0 61, status $00; 06-abs_xy  Passed |
| 093 | `instr_test-v3/rom_singles/07-ind_x.nes` | `9640c36982ad8021a69725926adb410370ac630738d2cfce37f9c143d6ee4c19` | **PASS** | Blargg signature DE B0 61, status $00; 07-ind_x  Passed |
| 094 | `instr_test-v3/rom_singles/08-ind_y.nes` | `2154f645e4d58defef3e7023b7456a8d367b381f192a32fcc6a1d7e36c39546e` | **PASS** | Blargg signature DE B0 61, status $00; 08-ind_y  Passed |
| 095 | `instr_test-v3/rom_singles/09-branches.nes` | `1ac05f2864cb72824269e3352d2591ad9cadab8d294bbc883a5ba1c29bd6c1d0` | **PASS** | Blargg signature DE B0 61, status $00; 09-branches  Passed |
| 096 | `instr_test-v3/rom_singles/10-stack.nes` | `16c523a892125d3e496c976c1b5ce239b01a630316c57d47999f11d6dd831883` | **PASS** | Blargg signature DE B0 61, status $00; 10-stack  Passed |
| 097 | `instr_test-v3/rom_singles/11-jmp_jsr.nes` | `903e341e4e460f8e4633e6bd1d169a865d34008d533fa2561319d88f24d38171` | **PASS** | Blargg signature DE B0 61, status $00; 11-jmp_jsr  Passed |
| 098 | `instr_test-v3/rom_singles/12-rts.nes` | `e6e08c5169adf685188ddef5f36a5b433c628ab2e818a329f9537e3de3fffb69` | **PASS** | Blargg signature DE B0 61, status $00; 12-rts  Passed |
| 099 | `instr_test-v3/rom_singles/13-rti.nes` | `5a834bae00aede3ee9e066338207ca4cbf5d91131fe069f1bf498b8be757dd0e` | **PASS** | Blargg signature DE B0 61, status $00; 13-rti  Passed |
| 100 | `instr_test-v3/rom_singles/14-brk.nes` | `f803978b90094bda7e7e7194ae7dcb814167733c0baa1e35a6985ee23f650c66` | **PASS** | Blargg signature DE B0 61, status $00; 14-brk  Passed |
| 101 | `instr_test-v3/rom_singles/15-special.nes` | `7b2f490c2fadf0e2ff6e1582c857e6a75e7c90405fce2b7131d74f9ab73de45d` | **PASS** | Blargg signature DE B0 61, status $00; 15-special  Passed |
| 102 | `instr_test-v5/all_instrs.nes` | `353870c157242e3d428ef7387109deaee0d2e158bdb432ab9aae4e657072c785` | **PASS** | Blargg signature DE B0 61, status $00; All 16 tests passed |
| 103 | `instr_test-v5/official_only.nes` | `589b8835deb5cbc69618dac193a3dbd675540f7f2794e2d2a92e97beb8abc3cb` | **PASS** | Blargg signature DE B0 61, status $00; All 16 tests passed |
| 104 | `instr_test-v5/rom_singles/01-basics.nes` | `4dd1cdd406bc3f747972e7da314ce8ca89321eb7a836c1ced569ee54ae44a384` | **PASS** | Blargg signature DE B0 61, status $00; 01-basics  Passed |
| 105 | `instr_test-v5/rom_singles/02-implied.nes` | `1c4d4fa130cf6feebc072543a5cd3627ae71063b56b08642bf43e9a6c6f44996` | **PASS** | Blargg signature DE B0 61, status $00; 02-implied  Passed |
| 106 | `instr_test-v5/rom_singles/03-immediate.nes` | `6f7ad8ff31c762c37deaee0f323df03eb94025cf1f3b0343ebe6fe567da0e943` | **PASS** | Blargg signature DE B0 61, status $00; 03-immediate  Passed |
| 107 | `instr_test-v5/rom_singles/04-zero_page.nes` | `7a8feada4bb4460250c8f05401e5d728878bbe71956756d0b11d488e57eb12fd` | **PASS** | Blargg signature DE B0 61, status $00; 04-zero_page  Passed |
| 108 | `instr_test-v5/rom_singles/05-zp_xy.nes` | `767f422dc4e651e331456b207f7c6d60d19329fde0c0827e83591dbd91ae5e23` | **PASS** | Blargg signature DE B0 61, status $00; 05-zp_xy  Passed |
| 109 | `instr_test-v5/rom_singles/06-absolute.nes` | `98df36dc4fcc4f37d9eb0539c71283020776b1e5dc6a6ce58671739a8d6534af` | **PASS** | Blargg signature DE B0 61, status $00; 06-absolute  Passed |
| 110 | `instr_test-v5/rom_singles/07-abs_xy.nes` | `9ff58d77d8d384cc918fcd3ed877898c5e7330cd475ed2dafb11cbe80ff32eff` | **PASS** | Blargg signature DE B0 61, status $00; 07-abs_xy  Passed |
| 111 | `instr_test-v5/rom_singles/08-ind_x.nes` | `2ec6f5d4a8caee5d8295cebe563f203c26ea9bc05f1dbc967feb88f5dc4f261f` | **PASS** | Blargg signature DE B0 61, status $00; 08-ind_x  Passed |
| 112 | `instr_test-v5/rom_singles/09-ind_y.nes` | `0fbc8b228d5daa83a4a083bf87ae3a61b5247ebdd91a6b91c8cf8c42784804ac` | **PASS** | Blargg signature DE B0 61, status $00; 09-ind_y  Passed |
| 113 | `instr_test-v5/rom_singles/10-branches.nes` | `63ab768e88931db6f7dfcfafe43d5e29ebc3dcb80da8fc7fcda8c930f34aef54` | **PASS** | Blargg signature DE B0 61, status $00; 10-branches  Passed |
| 114 | `instr_test-v5/rom_singles/11-stack.nes` | `c534191fe3ea4c8940944fda98dd58eb42710268d453f97e8e2c4ae7f15f9cdb` | **PASS** | Blargg signature DE B0 61, status $00; 11-stack  Passed |
| 115 | `instr_test-v5/rom_singles/12-jmp_jsr.nes` | `f5b4652690fc04e6b573a2b3b54a29407ad0615d3c264e7cb618b6694b50de55` | **PASS** | Blargg signature DE B0 61, status $00; 12-jmp_jsr  Passed |
| 116 | `instr_test-v5/rom_singles/13-rts.nes` | `b711d25bc55585c252046a1304a0bc64c13cacce7c96a1bac5c8e91f9fc2597f` | **PASS** | Blargg signature DE B0 61, status $00; 13-rts  Passed |
| 117 | `instr_test-v5/rom_singles/14-rti.nes` | `f084b00605be1840946b53935032581e68abe1bb24479942751cfe46ddfcb280` | **PASS** | Blargg signature DE B0 61, status $00; 14-rti  Passed |
| 118 | `instr_test-v5/rom_singles/15-brk.nes` | `da7ae9a191c4483b540771e15b1f6f18df68f1d1ecd717b59ea8b1ee3596ec3e` | **PASS** | Blargg signature DE B0 61, status $00; 15-brk  Passed |
| 119 | `instr_test-v5/rom_singles/16-special.nes` | `7d03410b61784e49920901e84b00a4f31a19078391f20005c6fac9036d2190f7` | **PASS** | Blargg signature DE B0 61, status $00; 16-special  Passed |
| 120 | `instr_timing/instr_timing.nes` | `3d1bca14266f1e25b75a34ddd29c9df1ce9c6d990c8663a218f72e7861660fb0` | **PASS** | Blargg signature DE B0 61, status $00; 2-branch_timing  Passed All 2 tests passed |
| 121 | `instr_timing/rom_singles/1-instr_timing.nes` | `e260068839fe3d0402376e97e4ee15f5790ee77c701fd0700bba057527910222` | **PASS** | Blargg signature DE B0 61, status $00; Instruction timing test  Takes about 25 seconds. Doesn't time the 8 branches and 12 illegal instructions.  Official instructions...  NOPs and alternate SBC...  Unofficial instructions...  1-instr_timing  Passed |
| 122 | `instr_timing/rom_singles/2-branch_timing.nes` | `0afaa393f375844ab98834c1ecba7fa6d8c44880c8b6e738936d0f04a84c8538` | **PASS** | Blargg signature DE B0 61, status $00; 2-branch_timing  Passed |
| 123 | `m22chrbankingtest/0-127.nes` | `4d380f263bc5c7571e8607811e3947c3939d5f58fc80aee6bc1bc49bf29ce05c` | **UNVERIFIED** | Bank number 006 visible at frame 120; all 128 banks not verified against expected sequence. |
| 124 | `mmc3_irq_tests/1.Clocking.nes` | `699d0644bd2b6ff4c9ba598c9609f4a3da536594b6363585b2caf82cf337ac88` | **PASS** | Visible result: MMC3 IRQ COUNTER / PASSED |
| 125 | `mmc3_irq_tests/2.Details.nes` | `0af95238b69806c072c28aed0fa8ad812157dfee928a6c9cea8d5420268baade` | **PASS** | Visible result: MMC3 IRQ COUNTER DETAILS / PASSED |
| 126 | `mmc3_irq_tests/3.A12_clocking.nes` | `3b936e1079f12bdc5e55aa82def017ddc76fd79e3879ff0478d41ca718302e7c` | **PASS** | Visible result: MMC3 IRQ COUNTER A12 / PASSED |
| 127 | `mmc3_irq_tests/4.Scanline_timing.nes` | `3369e8f73a96ec97918c6c9440804a369a19256c57df91e62881555f21528894` | **PASS** | Visible result: MMC3 IRQ TIMING / PASSED |
| 128 | `mmc3_irq_tests/5.MMC3_rev_A.nes` | `6b662c2d08ee4094d89b6d1ddde330e47f81929fb642dc217b6e4c33f8926944` | **PASS** | Visible result: MMC3 IRQ COUNTER REVISION A / PASSED Alternate IRQ revision selected as required by suite. |
| 129 | `mmc3_irq_tests/6.MMC3_rev_B.nes` | `d8a2af42cdafe8046b36109e6f6ff71ca0d7f5d62c7d5953e0aa1d1828a86088` | **PASS** | Visible result: MMC3 IRQ COUNTER REVISION B / PASSED |
| 130 | `mmc3_test/1-clocking.nes` | `57c77c66edde8c45e17bda02691dd3c7fd0b270c1ec024dff4e11a7778dfaa37` | **PASS** | Blargg signature DE B0 61, status $00; 1-clocking  Passed |
| 131 | `mmc3_test/2-details.nes` | `89e1f16514aafeee90b5ab849dd73dbf1456dbd363ec2e3b798461125a33068a` | **PASS** | Blargg signature DE B0 61, status $00; 2-details  Passed |
| 132 | `mmc3_test/3-A12_clocking.nes` | `dc6779b3d64e27b8d3b2b6dee7a1b528b9b6401ac0e6a9a1d5ab928dcd8ad6bb` | **PASS** | Blargg signature DE B0 61, status $00; 3-A12_clocking  Passed |
| 133 | `mmc3_test/4-scanline_timing.nes` | `0474550dbf811bf1acda2178bf355edd5c100088479a09d881f84994c1690b82` | **PASS** | Blargg signature DE B0 61, status $00; 4-scanline_timing  Passed |
| 134 | `mmc3_test/5-MMC3.nes` | `f714089b5d056a50d63854a8d13359914d20d6144d8b25e48f880116ae73d8fd` | **PASS** | Blargg signature DE B0 61, status $00; 5-MMC3  Passed |
| 135 | `mmc3_test/6-MMC6.nes` | `e6bdbadf46cc4bf7b26e496ecab44e60a8b1279c1b9cf16df090c9832adf6943` | **PASS** | Blargg signature DE B0 61, status $00; 6-MMC6  Passed Default MMC3B/C run failed #3 at frame 27; alternate silicon selection passed at frame 23. Legacy iNES header does not identify alternate silicon. No code change. |
| 136 | `mmc3_test_2/rom_singles/1-clocking.nes` | `b06d8a97f0ca672be92c841d6af7d1e650696e86e9cc0cf6eeb90d67a6ab499b` | **PASS** | Blargg signature DE B0 61, status $00; 1-clocking  Passed |
| 137 | `mmc3_test_2/rom_singles/2-details.nes` | `e7af16c764b119e60effb7b1cfeec3dd8e2e657041283693cdbbeedb4081f1e3` | **PASS** | Blargg signature DE B0 61, status $00; 2-details  Passed |
| 138 | `mmc3_test_2/rom_singles/3-A12_clocking.nes` | `b375f15b9f9d372c8084b9c50928be9e41a3ac48be831ce82d203c18891433ad` | **PASS** | Blargg signature DE B0 61, status $00; 3-A12_clocking  Passed |
| 139 | `mmc3_test_2/rom_singles/4-scanline_timing.nes` | `14a220b9d1272acc7a820ab38e9762a7cdf2d54c65e753be87f23dfcaf1bb845` | **PASS** | Blargg signature DE B0 61, status $00; 4-scanline_timing  Passed |
| 140 | `mmc3_test_2/rom_singles/5-MMC3.nes` | `e0824123d60b83868dac1189b28250f8e10376a01be468a5a74aa59937cb32ca` | **PASS** | Blargg signature DE B0 61, status $00; 5-MMC3  Passed |
| 141 | `mmc3_test_2/rom_singles/6-MMC3_alt.nes` | `56698b6918453d161a8d4e51f66e363d6966b054939c8176c53c401a6b55269b` | **PASS** | Blargg signature DE B0 61, status $00; 6-MMC3_alt  Passed Alternate IRQ revision selected as required by suite. |
| 142 | `mmc5test/mmc5test.nes` | `540eaebed9d44067c57de352719fbc3582bbea3946ec3d4d1cfd2a6c0a31c819` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 143 | `mmc5test_v2/mmc5test.nes` | `f18f60a27cae9c00b51782caa3b77cf96a11e1c45e4323a9815474728e5b2980` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 144 | `nes15-1.0.0/nes15-NTSC.nes` | `01b0507abdee44e6b78edcbe95f1de951c9d7ec39e7fcc5306f5e06b732ef92c` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 145 | `nes15-1.0.0/nes15-PAL.nes` | `eae29885ae9b055d8b34d8589065ef112a27fd22c806ba3ea8e2ae97e76dd78b` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: ROM ran; timing correctness not scored. |
| 146 | `nes_instr_test/nsf_singles/01-implied.nsf` | `cf17aa0c2f40c5fca216c8bf55cc66f3117164d4b30e7a3b7db0759068e0a285` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 147 | `nes_instr_test/nsf_singles/02-immediate.nsf` | `d39e39146efff54e97a86c842e8f6dcfc139a12d6f9aff95dd08d5e129d721be` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 148 | `nes_instr_test/nsf_singles/03-zero_page.nsf` | `2445b987a959fae714006c08766d69bcf47dbcb9b8df597b06ed977c8153c98e` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 149 | `nes_instr_test/nsf_singles/04-zp_xy.nsf` | `fa40d6df05ec2e6f521ea762ace5e177753087be14190ae2c5b97add75587c0a` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 150 | `nes_instr_test/nsf_singles/05-absolute.nsf` | `7209b13b107ab6d3d90aa68042b9c0791cc96f69cf6cd90993b202c152a71032` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 151 | `nes_instr_test/nsf_singles/06-abs_xy.nsf` | `ffaad2c325be2c286ba1f555d0370eb8a834bad6677c64e4a701e2378b8275aa` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 152 | `nes_instr_test/nsf_singles/07-ind_x.nsf` | `32771d87be97228682d32848f02027b97b46f09c113cbda638fbf899d1f5af73` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 153 | `nes_instr_test/nsf_singles/08-ind_y.nsf` | `f4b66db0e9bf15ce540d4850f6203a0973ccd791ab7e579139a2eea2bdb55536` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 154 | `nes_instr_test/nsf_singles/09-branches.nsf` | `12a5930ed81e51ff7a688b885123651f147e10729baa427fdd43d4947151a08a` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 155 | `nes_instr_test/nsf_singles/10-stack.nsf` | `c051de009d7502b43ce92680236faca8098cc689cfd5672baaf565526072549e` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 156 | `nes_instr_test/nsf_singles/11-special.nsf` | `c5651881b8124d37f6741857149104bce46870beac64e474a153ed74ec21d113` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 157 | `nes_instr_test/rom_singles/01-implied.nes` | `7b2c08954fc82a0cd1796b02ec79afed598d951356921a3a09b47906781ce5f2` | **PASS** | Blargg signature DE B0 61, status $00; 01-implied  Passed |
| 158 | `nes_instr_test/rom_singles/02-immediate.nes` | `514f9114a1fe95c2baa086a84a962ae83947997517003da849e336838e841399` | **PASS** | Blargg signature DE B0 61, status $00; 02-immediate  Passed |
| 159 | `nes_instr_test/rom_singles/03-zero_page.nes` | `1454d1b3b6ba0d3781b9136ba70173590388216790dcbe6f234f6b5507ebfbaf` | **PASS** | Blargg signature DE B0 61, status $00; 03-zero_page  Passed |
| 160 | `nes_instr_test/rom_singles/04-zp_xy.nes` | `e36cba0e33f8b659b7e07911b1e411c5ca8070e7149560ae64e6614e3d5d004a` | **PASS** | Blargg signature DE B0 61, status $00; 04-zp_xy  Passed |
| 161 | `nes_instr_test/rom_singles/05-absolute.nes` | `d72284f5e2a0b495f50a6207b424bd59b5a1d7bc651ac48a04c761e85442dfb0` | **PASS** | Blargg signature DE B0 61, status $00; 05-absolute  Passed |
| 162 | `nes_instr_test/rom_singles/06-abs_xy.nes` | `f02d67978b30a693e9d6ebd8a31b9f5dbdf92c180366458e18197024a1e9c108` | **PASS** | Blargg signature DE B0 61, status $00; 06-abs_xy  Passed |
| 163 | `nes_instr_test/rom_singles/07-ind_x.nes` | `1b1d89c04ccd7fa938315c6e98dc35d7b943514ed97f501ea6aa1b8091d99597` | **PASS** | Blargg signature DE B0 61, status $00; 07-ind_x  Passed |
| 164 | `nes_instr_test/rom_singles/08-ind_y.nes` | `6e458dbb0f78dd5adcdef20a92a911e58804554478994432fc83e70616296a61` | **PASS** | Blargg signature DE B0 61, status $00; 08-ind_y  Passed |
| 165 | `nes_instr_test/rom_singles/09-branches.nes` | `6d675caa8f29a9c695f616b82b6c7cb968fc7e2ca6282035e7255fe42085c8ff` | **PASS** | Blargg signature DE B0 61, status $00; 09-branches  Passed |
| 166 | `nes_instr_test/rom_singles/10-stack.nes` | `799160a3c982702638b41f5a115bc4286a036ac3f233184dd302aefe1afea6b5` | **PASS** | Blargg signature DE B0 61, status $00; 10-stack  Passed |
| 167 | `nes_instr_test/rom_singles/11-special.nes` | `1abc8c2164ff09fbaf11e3e302f5783ddef6dea037ba65694fdfd8c5fc8a9966` | **PASS** | Blargg signature DE B0 61, status $00; 11-special  Passed |
| 168 | `nmi_sync/demo_ntsc.nes` | `6f630cf1b37fea5c34d62800855a5384e8bacd578aba3131752f1fb777b4638a` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 169 | `nmi_sync/demo_pal.nes` | `8848fb7f7a20c9acb58a4cdeae2d04a9fd4a33159524cec1f77c802d36861851` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: ROM ran; timing correctness not scored. |
| 170 | `nrom368/fail368.nes` | `add79b68cad5aa849afbe7b34ce33ef160ae43e1b29287d0d5be1fdf524b24ce` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 171 | `nrom368/test1.nes` | `f81f312e248dd174e2172e29c7d4cc1300f7536eb40af5a82f25dc8b09c94327` | **UNVERIFIED** | Expected HELLO, WORLD! text present in nametable using source-defined ASCII-minus-$20 encoding; not a self-scoring accuracy test. |
| 172 | `ny2011/ny2011.nes` | `13e1bbf14cb678ef78c2e9159c6abddb360ca4e0134482bf177f6d03e2aadf8c` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 173 | `oam_read/oam_read.nes` | `f298973dabeb61ca35007445f7a615f77e87703c958c870986af83b1aabde926` | **PASS** | Blargg signature DE B0 61, status $00; ----------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ----------------  oam_read  Passed |
| 174 | `oam_stress/oam_stress.nes` | `95882d72a7acabe928fd277e3b3e0372f21ef3d41e36d7d8fb17fc017a356f70` | **PASS** | Blargg signature DE B0 61, status $00; --------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ---------------- ----------------  oam_stress  Passed |
| 175 | `other/2003-test.nes` | `60d231bee53aa50cc44e3a806a8ff4b61caed712fa5e130fb5062cb5d17cfd6d` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: TEST 1 READY / 00 |
| 176 | `other/8bitpeoples_-_deadline_console_invitro.nes` | `17ef31a8f36934994e456797677412f1b9b8c0de8f8fce9e23d9e9e2162a5ce0` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: `abcdefghijklmnopqrstuvwxyz{\|}~ / " %"# / & / '() *+ / ST UVWXYZ / [\]^_ / 0123456789:;<=> |
| 177 | `other/BLOCKS.NES` | `24fb6bd84047d6750ab249e73007c28a0d54c1cb05323348f7bde975514a9571` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 178 | `other/BladeBuster.nes` | `0195973f2a9783a3642325b30fdbb3bf9da4e70554fb56c2ceb6cb38ccc9930a` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 179 | `other/CMC80s.NES` | `2df522ee68039700b69f34d7de3518744f9cb2dc57d90c6824dc66b6582537d7` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: *** NINTENDO NES BASIC V.2 *** |
| 180 | `other/DROPOFF7.NES` | `1502ed09f95474bfdba10d144e6e58562f07a970412ec3861c5e2c6c25024163` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 181 | `other/Duelito.nes` | `ffd2c28639c9c9ec9e5be75fa8a016a1a037e86f1743f5d657e69ee30638e2ec` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: q |
| 182 | `other/FLAME.NES` | `e0fabba9989983d0dce75dad704924980930ede84efa17aaceeb2ab6a24e5610` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 183 | `other/GENIE.NES` | `d83046ef64bce4aad9c31fd38e4f7925be7a8f6262f634ed07246822967656d9` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 184 | `other/GREYS.NES` | `5da525ec4ebe38d06f80f89d4c84bf38e31bbe5facec47111d95bf2f20ce0787` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 185 | `other/LINUS.NSF` | `2cb24bb232b721d611f7824581d61bb2d24c005324dc68c5a17735b1c537e18c` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 186 | `other/LINUSMUS.NES` | `604f62f39f4212e4719cd12d1ea9e5a3be802e879070a0806e3b0d55a6ff0d4f` | **UNVERIFIED** | Rejected malformed header NES 1B (expected NES 1A); input was not modified. |
| 187 | `other/MOTION.NES` | `3d9fca4dbc4a942dd52f46d9d8e062ce98e9487b331b1eeb09400052ff078c64` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 188 | `other/PCM.demo.wgraphics.nes` | `fa824f67f25be8efd0d330943637f60521c12cee36fed2d2034e15ed9fbbcbf2` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: 01234@AB / R / Q / !"#$%&'()*+,-  a / p    56789:;<=> q / p   DEFGH  KLMNO / p   TUVWX |
| 189 | `other/RasterChromaLuma.NES` | `57ec42a70978c8c918c20713a57531b7348f4206fcaa57c29b7864275d982825` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 190 | `other/RasterDemo.NES` | `3be513caffcebfea69fc11b05b7127e404bf7b556b1f4dc29def31aef91fb5e2` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: !"#$%&'()*+,-./ / 0123456789:;<=>? / @ABCDEFGHIJKLMNO / PQRSTUVWXYZ[\]^_ / `abcdefghijklmn |
| 191 | `other/RasterTest1.NES` | `fa87031826cf83d6305bacfd898ccb167c3807d9896910b11f05f28b4b981149` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 192 | `other/RasterTest2.NES` | `7fb3def096122c398b75495308f19659a8f23156a9be59b638229a83769eb7eb` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 193 | `other/RasterTest3.NES` | `02744eb1d29518722f73fd99cbf7e769ecfb6e2b1f1ee627c63f82e001a6653b` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 194 | `other/RasterTest3a.NES` | `c705318820d411750863b8ebba52e0e352b51e60dc45b69421378a6f5f51d4fb` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 195 | `other/RasterTest3b.NES` | `22aa7b069cb4db6bfabf0e86eb6c4fb0528b7783a3784200e04deff05850d833` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 196 | `other/RasterTest3c.NES` | `23178021083a9588d5b378e2cad834e71950822a379988991e572c00dcf0aaa6` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 197 | `other/RasterTest3d.NES` | `127ad65b5e4d5ffaae76f12f45512342a15c22ac499eb4c04c216692efc907ce` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 198 | `other/RasterTest3e.NES` | `110c3e949b58498e6b45252e02592c85fc15224055c96fa33bcf63c8f93a9a62` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 199 | `other/Retrocoders - Years behind.NES` | `d78be2829908465ba503a1554643e7c2c619570c455534a83f30f42362bacf3b` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 200 | `other/S0.NES` | `1447ca2b5088a97c47d255ca764424ce5db605517d31f93d21652969715bea6d` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 201 | `other/SPRITE.NES` | `c4184be1cc3e8517b99aa01609c2d007f705dafbd3a1ddc776c22b60820dd55b` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: 64 SPRITE DEMO WITH SORTING / AND FLICKER REDUCTION / MUSIC WRITTEN BY RAY LYNCH / `abcdef |
| 202 | `other/Sayoonara!.NES` | `2e5fae335ca6f5a3717adf971ea573c6ef8ee347c50301fd9852bf46c4f09c02` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 203 | `other/SimpleParallaxDemo.nes` | `a6aac521725c2244eb0db712c9df5691c50143586e173726b4d59edeb7e8823d` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: 9:9:9:9:9:9:9:9:9:9:9:9:9:9:9:9: / ;<;<;<;<;<;<;<;<;<;<;<;<;<;<;<;< / 9:9:9:9:9:9:9:9:9:9: |
| 204 | `other/Streemerz_bundle.nes` | `a942a3cd2fdb0dad94bd539e83c0cb06060bb6c339dfe9f13c024a2320a432fe` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: !"#$%&'()*+, / -. /0123456789:;<= / >? @ABCDEFGHIJKLMN / OPQRSTUVWXYZ[\]^_` / a    bc  def |
| 205 | `other/TANESPOT.NES` | `b92d3bb7bd34ec936ebdd6d7cab0a2b65aabf0fb53d6fef4c2716378c5aa2648` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: Jonathan och / Presente |
| 206 | `other/TEST.NES` | `edaa326c3ac2f5607ade04b436ee978e25fa33472b279a9224bad12eaeff7aa3` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: NES TEST PROGRAM / BY MEMBLERS |
| 207 | `other/apocalypse.nes` | `6205195e383354a55213fefbdd8a068dbd5c6da5e8aa01c27f22e38ed3ad6634` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: 7 / & / Z / \ n          ^ / N / C / V           c / E / h            = / N   . / J / Z / |
| 208 | `other/blargg_litewall-2.nes` | `b767132c92c2cd91a5cb63da1e47858325a0681a0e9770a190fa8c3057a090bf` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 209 | `other/blargg_litewall-9.nes` | `d6ef2a72c283c26326c26952a9449ae907274e7d099561d27b67c14986c3b3a8` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 210 | `other/demo jitter.nes` | `1d81594faad17a6a8b849ad4eec50ecc3db07385a9af97ad0e4607ab5707667f` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: EXTRA SPACE AT THE TOP! / VIT     BLAH BLAH ETC. ETC. / EXP       ICONS GO HERE / `abc |
| 211 | `other/demo.nes` | `bbeaf9989c3e78bbc20516d24d831aa20670ff16108d7ece73e61685c587a2b9` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: EXTRA SPACE AT THE TOP! / VIT     BLAH BLAH ETC. ETC. / EXP       ICONS GO HERE / `abc |
| 212 | `other/dnsf2_enginetest3.nsf` | `6099d8ce63bb764c04bc191096fd6f60bed422ad9a01bfacc5c79eb2b14ec267` | **UNVERIFIED** | NSF sound-file format rejected by cartridge loader; not a NES cartridge accuracy result. |
| 213 | `other/fceuxd.nes` | `3075a440489fc13f0fb47d4258ece42841d63b2dd293c0f83cdfce5142663c25` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 214 | `other/firefly.nes` | `5c1f822369f43413c994cc15ff335eac33a1c91ab1490dee03ad0e398bb79aea` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 215 | `other/high-hopes.nes` | `c4ce89b820971ffdc65e7f605d1cd27471fb6351106a997abdc7da04a0f9edb6` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: !"#$%&'(%)*+ / ,-./0..12..34..56789:; / <=>?@ABCDEFGHIJKHLMNOP / QRSTUVWXYZ[\]^V_`abcde / |
| 216 | `other/logo (E).nes` | `396f9b24c6b4eb64d9cf3de23997bea77050a70f7871216b2e0e8701215015d8` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: (08@HPX`hpx / !)19AIQYaiqy / "*2:BJRZbjrz / #+3;CKS[cks{ / $,4<DLT\dlt\| / %-5=EMU]emu} / & |
| 217 | `other/manhole.nes` | `6431e37c7e4a31431242da181b55a7622464b55ccb05614f3ef619dc03992bfa` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: @AB / CD E GHIJ / KLM  NOPQRSTUb / VWXYZ[ \ ]^___`ab / cde   fgh ij_kl__mn / opqrstuvwxyz{ |
| 218 | `other/max-300.nes` | `3c2d3faace72728a5cf55da1807daff4466981dd33fc443bdcce472f3ffc09ff` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 219 | `other/midscanline.nes` | `97ee5ea681a1cdf6b846a9f5153305e3190bc917e37079605a5492fe92c179cf` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 220 | `other/minipack.nes` | `2b3c3f706537d3e4bb51cd53d889622438ba235fbe5e2a4c42029f82836e041f` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: MINIGAME / BOXBOY / ESCAPE FROM PONG / MUNCHIE ATTACK / BOMBER  K / GALAXY PATROL |
| 221 | `other/nescafe.nes` | `2621dc92035b8a47aac53a3bc8e6665427880775539cb6abaa88977befd08feb` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: !"#$%&'()*+,-./0123456789:;<=>? / @ABCDEFGHIJKLMNOPQRSTUVWXYZ[\]^_ / `abcdefghijklmnopqrst |
| 222 | `other/nestest.nes` | `f67d55fd6b3cf0bad1cc85f1df0d739c65b53e79cecb7fea8f77ec0eadab0004` | **PASS** | Both normal and invalid-opcode menu pages show OK for Run all tests and every listed group. |
| 223 | `other/nestopia.nes` | `6c9f0a6f345f8a04dac86c3645c31c9ae13901e044d8fb5cf20f0e909d1755ef` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 224 | `other/new-game.nes` | `d335aa8622f97ce9df40d4f2792f3b24af7f3b9e02c4a3e32e35227ee5081109` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 225 | `other/nintendulator.nes` | `6289dea2162cf62752ab7d0bd6b0a2dad03ece0e4b43672fc74b00f5acf7dc47` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 226 | `other/oam3.nes` | `b1a00f97c4109cf574b36b0668e86ffea3f118654c043a6d892bb6af2dfd4ade` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 227 | `other/oc.nes` | `6496c116ae99d21cbc99c996595a57862d34af4d86ea88be9dfc6ca66b0ecd1a` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 228 | `other/physics.0.1.nes` | `c10a336a66a4703d41886902d6fc4343d0013fb98f5896c2fb74c7e5e198e664` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 229 | `other/pulsar.nes` | `ac05bdf76e35d27fd59cc39b28affe555faf9c98bd11bc0ca179fc9d09c5c458` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 230 | `other/quantum_disco_brothers_by_wAMMA.nes` | `53582b185aaef646354b1ba15a4ecca70323e0d0ba9a53a4861f256bbed71e1a` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: de  `a`a  hi  de / tu  pqpq  xy  tu |
| 231 | `other/rastesam4.nes` | `3299b3a31d25fbfdd01fe29e595431cd927429c4c8d1da3d6e1a1ff08120dcbf` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 232 | `other/read2004.nes` | `91eb7535c03f112170653d62e43338c5eec92e0485557729ef69ef3522ee6def` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 233 | `other/snow.nes` | `7db551e868b2c0182941bd68adc447c2f0668098a4425e8e170b20e4327b7210` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 234 | `other/test001.nes` | `b7b0bb24f7e4c0c66c4d16523af05b00e9792fa4fbbfc34e68b17ffebbf29601` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 235 | `other/test28.nes` | `3fca3128bf8f81b41d0b1d661b5de54e617789d60a44a1b4dff3b7d7b71eff66` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. Screen: B                 d / C                 e / @      @   @ @ / A      A   A A / \@@  @ |
| 236 | `other/window2_ntsc.nes` | `a30a3d097369d93f9a428ab9ae1ee76d42b280f34b9e8806656ccf4ab52e9877` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 237 | `other/window2_pal.nes` | `933cb7ff699e7136f4ecc9983b12e92b5b2991c2e6874c6e39a4fed8278f9e77` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: ROM ran; timing correctness not scored. |
| 238 | `other/window_old_ntsc.nes` | `f1388c215ab9bd6b9abcaf0e7ed7c23013afe6ca76a79f8a75d895e68acae2fd` | **UNVERIFIED** | Ran 120 frames; no test-specific validated terminal criterion. |
| 239 | `other/window_old_pal.nes` | `c4092bd7d3a2a2d7df0e929e2788016d64eacea5d38c2652c242f027e69eea33` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: ROM ran; timing correctness not scored. |
| 240 | `pal_apu_tests/01.len_ctr.nes` | `5e4a07738703232dfefce6a26f12da304f333008c60224b27e7fbadf4a7cdc0c` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU LENGTH COUNTER / PASSED |
| 241 | `pal_apu_tests/02.len_table.nes` | `ac5537885469a85e733df1a7a6a0a76a76f157f080c60d04f1128902a45423d4` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU LENGTH TABLE / PASSED |
| 242 | `pal_apu_tests/03.irq_flag.nes` | `e0c04111c61d0fc671990c5c3ac6cb7f57082ad687b5e11d380277c7d75e56d1` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU FRAME IRQ FLAG / PASSED |
| 243 | `pal_apu_tests/04.clock_jitter.nes` | `dc85b14f7ece5e7bd4010b831f5b796debfdf338837c8a29a1d221de8c63776d` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU CLOCK JITTER / FAILED: #2 |
| 244 | `pal_apu_tests/05.len_timing_mode0.nes` | `04896f081373f5ab6ce83ce115c5fc0ff823acf831f1499d7d406f4a651e7cbc` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU MODE 0 LENGTH TIMING / FAILED: #2 |
| 245 | `pal_apu_tests/06.len_timing_mode1.nes` | `454b1b6339bd2ea27e3f4e8a8de7e2d95e3afc26940a88255e24a033d42d5a05` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU MODE 1 LENGTH TIMING / FAILED: #2 |
| 246 | `pal_apu_tests/07.irq_flag_timing.nes` | `c91aa1fc7bcb2638f3b07996270eb38c67e8b0fefa1a0db02a34b2e2ffd883c7` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU FRAME IRQ FLAG TIMING / FAILED: #2 |
| 247 | `pal_apu_tests/08.irq_timing.nes` | `dee9e8fac623327b04e8160456362cc1fe4ca0b2c8e3f45eedcb6851ebb00aae` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU FRAME IRQ TIMING / FAILED: #3 |
| 248 | `pal_apu_tests/10.len_halt_timing.nes` | `c41238ed0e7f4044c21fcd14c99b9e4516611adbee5c5f139d3bb95bebebcec9` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU LENGTH HALT TIMING / FAILED: #2 |
| 249 | `pal_apu_tests/11.len_reload_timing.nes` | `1e94a9c0d829378f93b460c2c5f875418490401afd50c30cd05ea22113819909` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: APU LENGTH RELOAD TIMING / FAILED: #2 |
| 250 | `ppu_open_bus/ppu_open_bus.nes` | `d4208a3ff6340532dd0fced7f9d408d5b6585853a0ddc9c1f64ee1722ef08e67` | **PASS** | Blargg signature DE B0 61, status $00; ppu_open_bus  Passed |
| 251 | `ppu_read_buffer/test_ppu_read_buffer.nes` | `230a52fc557c098eba163801d1b6bbf9f57fe8c5ff79a3f968c804dedb1290ba` | **PASS** | Blargg signature DE B0 61, status $00; ?[0;37mTEST:test_ppu_read_buffer ----------------------------- Testing basic PPU memory I/O. ?[0;37mPerforming tests that combine sprite 0 hit flag, $4014 DMA and the |
| 252 | `ppu_vbl_nmi/ppu_vbl_nmi.nes` | `8dbab1be785585c399cf055ef02147b788ab75fd80e81cf9568a2feafc03fb7d` | **PASS** | Blargg signature DE B0 61, status $00; 08 08 09 07  10-even_odd_timing  Passed All 10 tests passed |
| 253 | `ppu_vbl_nmi/rom_singles/01-vbl_basics.nes` | `06aea5af4edab4e3141c939cd5ac9936f8758203b25dcaf84ae1a09db49e024a` | **PASS** | Blargg signature DE B0 61, status $00; 01-vbl_basics  Passed |
| 254 | `ppu_vbl_nmi/rom_singles/02-vbl_set_time.nes` | `dd98856130078844e3aa4bd95a9be8ab501ea84c089f1d8ad49a1b20af4b3a80` | **PASS** | Blargg signature DE B0 61, status $00; T+ 1 2 00 - V 01 - V 02 - V 03 - V 04 - - 05 V - 06 V - 07 V - 08 V -  02-vbl_set_time  Passed |
| 255 | `ppu_vbl_nmi/rom_singles/03-vbl_clear_time.nes` | `787fdaa4dd6c5b6df5f4308fb6d55b57e2c2f69bd5ecdf8ad5c69735db4fcc72` | **PASS** | Blargg signature DE B0 61, status $00; 00 V 01 V 02 V 03 V 04 V 05 V 06 - 07 - 08 -  03-vbl_clear_time  Passed |
| 256 | `ppu_vbl_nmi/rom_singles/04-nmi_control.nes` | `84722c75b896c47c8642f83220230fe14f0a31e55e26ecb83c400e6a26d91b32` | **PASS** | Blargg signature DE B0 61, status $00; 04-nmi_control  Passed |
| 257 | `ppu_vbl_nmi/rom_singles/05-nmi_timing.nes` | `72e515d689d7404ae5779b8c9c4c7b3563a755a94bd44864516f1b03df044482` | **PASS** | Blargg signature DE B0 61, status $00; 00 4 01 4 02 4 03 3 04 3 05 3 06 3 07 3 08 3 09 2  05-nmi_timing  Passed |
| 258 | `ppu_vbl_nmi/rom_singles/06-suppression.nes` | `811dd5997bbf48c2e5687ab06845f17ea76b2be472786596c334137582cc72aa` | **PASS** | Blargg signature DE B0 61, status $00; 00 - N 01 - N 02 - N 03 - N 04 - - 05 V - 06 V - 07 V N 08 V N 09 V N  06-suppression  Passed |
| 259 | `ppu_vbl_nmi/rom_singles/07-nmi_on_timing.nes` | `1ed154363660b5775b112ae63ce9bb4e400ebde2afef4d0ac12fc433efda3702` | **PASS** | Blargg signature DE B0 61, status $00; 00 N 01 N 02 N 03 N 04 N 05 - 06 - 07 - 08 -  07-nmi_on_timing  Passed |
| 260 | `ppu_vbl_nmi/rom_singles/08-nmi_off_timing.nes` | `1d2a4093091c8e58a7f99d6a3531bbc6346b52cfc59bcb17ca04c1f2376cf2fc` | **PASS** | Blargg signature DE B0 61, status $00; 03 - 04 - 05 - 06 - 07 N 08 N 09 N 0A N 0B N 0C N  08-nmi_off_timing  Passed |
| 261 | `ppu_vbl_nmi/rom_singles/09-even_odd_frames.nes` | `1ac04283021ddd9294cc74ee709c55e20a350dc4815c15a8a93b3654837e858d` | **PASS** | Blargg signature DE B0 61, status $00; 00 01 01 02  09-even_odd_frames  Passed |
| 262 | `ppu_vbl_nmi/rom_singles/10-even_odd_timing.nes` | `7217d2d172ce11ad45c4da40c2f22201cf0eb758bc2cd8dd39d2cf0a7d4ca83e` | **PASS** | Blargg signature DE B0 61, status $00; 08 08 09 07  10-even_odd_timing  Passed |
| 263 | `read_joy3/count_errors.nes` | `3cfa68394b8202d5fb84b8b0bea9994de70ed7b12ce2f70117edb1e4332cf2ea` | **PASS** | Completed 1000 iterations; 47 compensated conflicts; source immediately fails if compensated read is incorrect. |
| 264 | `read_joy3/count_errors_fast.nes` | `6f2899711449e126e0804898c28bc97f993d7802cece30c12e60ee12bd3b0d6e` | **UNVERIFIED** | Completed 1000 iterations; 22/1000 fast-read errors. Source intentionally demonstrates DMC interference; no acceptance threshold. |
| 265 | `read_joy3/test_buttons.nes` | `15f53317fd2adf8454256fdafb4ea6c5fb27940166adcdadd17e9e6fb94fdfac` | **PASS** | All eight indicated buttons pressed/released; final screen test_buttons / Passed. |
| 266 | `read_joy3/thorough_test.nes` | `e59de3d542043acd1dbca1e499ea9987b581f8be168ba88603e6e90826f87cf9` | **PASS** | Visible result: thorough_test / Passed |
| 267 | `scanline/scanline.nes` | `cde711acf138fa8287c7173f2d4862ae17f898d76ca282b12511dbeec1c264ff` | **PASS** | Rendered screen has no visible error stars in the three test areas at frame 120 (criterion printed by ROM); sampled visual check only. |
| 268 | `scanline/scanline.unif` | `645dafcb0b3efcc61e3f12786e5677d29e184785a4fed4698660ad5fd6ec3243` | **FAIL** | UNIF load rejected: unsupported board NES-NROM-128 (same SHA-256 as other scanline UNIF entry). |
| 269 | `scanline-a1/scanline.nes` | `cde711acf138fa8287c7173f2d4862ae17f898d76ca282b12511dbeec1c264ff` | **PASS** | Rendered screen has no visible error stars in the three test areas at frame 120 (criterion printed by ROM); sampled visual check only. |
| 270 | `scanline-a1/scanline.unif` | `645dafcb0b3efcc61e3f12786e5677d29e184785a4fed4698660ad5fd6ec3243` | **FAIL** | UNIF load rejected: unsupported board NES-NROM-128 (same SHA-256 as other scanline UNIF entry). |
| 271 | `scrolltest/scroll.nes` | `04ebe8b768ffc31fc1fa18a21f2e1884d0d3df2588f5efee53e881a339874db7` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 272 | `soundtest/SNDTEST.NES` | `baae326d642b95637d56d4964a0bbd93799088aad111a6fb718193d33e6f4d29` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 273 | `sprdma_and_dmc_dma/sprdma_and_dmc_dma.nes` | `db3199bc1b0bdc07a316b3ab999d8fd8bb361456d2154e364c132cb06a26a10f` | **PASS** | Blargg signature DE B0 61, status $00; T+ Clocks (decimal) 00 527 01 528 02 527 03 528 04 527 05 526 06 525 07 526 08 525 09 526 0A 525 0B 526 0C 525 0D 526 0E 525 0F 526  SPRDMA and DMC DMA  Passed |
| 274 | `sprdma_and_dmc_dma/sprdma_and_dmc_dma_512.nes` | `3789f5134b0561b4344e3f4ce08b4d2a416f67435e083917a80d87fdb9d3583c` | **PASS** | Blargg signature DE B0 61, status $00; T+ Clocks (decimal) 00 525 01 526 02 525 03 526 04 524 05 525 06 526 07 527 08 527 09 528 0A 526 0B 527 0C 527 0D 528 0E 527 0F 528  SPRDMA and DMC DMA  Passed |
| 275 | `sprite_hit_tests_2005.10.05/01.basics.nes` | `51819e8e502bd88fe3b7244198a074dbeef2e848f66c587be04b04f1f0d4bb52` | **PASS** | Visible result: SPRITE HIT BASICS / PASSED |
| 276 | `sprite_hit_tests_2005.10.05/02.alignment.nes` | `125bbb3ce1e67370f1f4559c2ad3221e52a3e98880b9789400292b5f3a8b39e6` | **PASS** | Visible result: SPRITE HIT ALIGNMENT / PASSED |
| 277 | `sprite_hit_tests_2005.10.05/03.corners.nes` | `9dd57776bc6267fe6183c5521d67cbe3fccc6662ae545eb2c419949bf39644d3` | **PASS** | Visible result: SPRITE HIT CORNERS / PASSED |
| 278 | `sprite_hit_tests_2005.10.05/04.flip.nes` | `5f7142bddb51b7577f93fa22f9f668efebbeea00346d7255089e1863acb9d46a` | **PASS** | Visible result: SPRITE HIT FLIPPING / PASSED |
| 279 | `sprite_hit_tests_2005.10.05/05.left_clip.nes` | `69b329658c17b953f149c2f0de77eb272089df22c815bd2fd3d6f43206791c13` | **PASS** | Visible result: SPRITE HIT LEFT CLIPPING / PASSED |
| 280 | `sprite_hit_tests_2005.10.05/06.right_edge.nes` | `8e6653fcb869e06873e29e5e4423122ea72ba0bf38f3ba9e39f471420db759a4` | **PASS** | Visible result: SPRITE HIT RIGHT EDGE / PASSED |
| 281 | `sprite_hit_tests_2005.10.05/07.screen_bottom.nes` | `05849956f80267838c5b6556310266b794078a4300841cbb36339fd141905a0b` | **PASS** | Visible result: SPRITE HIT SCREEN BOTTOM / PASSED |
| 282 | `sprite_hit_tests_2005.10.05/08.double_height.nes` | `127fd966b6b32d6d88a53c5f59d7e938827783c9ad056091f119be1c4ab21c71` | **PASS** | Visible result: SPRITE HIT DOUBLE HEIGHT / PASSED |
| 283 | `sprite_hit_tests_2005.10.05/09.timing_basics.nes` | `311698c717e50150edd0b5fd0016c41de686463205c20efb5630d6adb90859fd` | **PASS** | Visible result: SPRITE HIT TIMING / PASSED |
| 284 | `sprite_hit_tests_2005.10.05/10.timing_order.nes` | `0f36bc07bfe51c416e3cc1a5231053572aa6b15aa60e6d2fd0568be49b6dc2e9` | **PASS** | Visible result: SPRITE HIT ORDER / PASSED |
| 285 | `sprite_hit_tests_2005.10.05/11.edge_timing.nes` | `5a7c121f6e76617be88a0a7035c0e402293be5c685c95b97190a8d70835736ab` | **PASS** | Visible result: SPRITE HIT EDGE TIMING / PASSED |
| 286 | `sprite_overflow_tests/1.Basics.nes` | `1a6782f63ccb3a3dd1aa6a24272036c9c3aa232c2d1ff0b21e872741a3ee4fe2` | **PASS** | Visible result: SPRITE OVERFLOW BASICS / PASSED |
| 287 | `sprite_overflow_tests/2.Details.nes` | `6405a7ff1042fe7a50d9bfe521e43460a3251799425bd3e1863b29b67e7cd587` | **PASS** | Visible result: SPRITE OVERFLOW DETAILS / PASSED |
| 288 | `sprite_overflow_tests/3.Timing.nes` | `2252ec8fc35932b408f409ef9b6863edf084aa871fc10ad180b0ac4c2468ef8c` | **PASS** | Visible result: SPRITE OVERFLOW TIMING / PASSED |
| 289 | `sprite_overflow_tests/4.Obscure.nes` | `aebf2199344321465ae0d8dcd81f6c528c7f661f31f1814711365b4e573a8263` | **PASS** | Visible result: SPRITE OVERFLOW OBSCURE / PASSED |
| 290 | `sprite_overflow_tests/5.Emulator.nes` | `cf994454219696de82794f0b84f2bd63458444d12a1171c85bba8697ab94acb4` | **PASS** | Visible result: SPRITE OVERFLOW EMULATION / PASSED |
| 291 | `spritecans-2011/spritecans.nes` | `87ccbff575df8679b7474688090ba758c50334bcf3a794ec64867fddded2c61d` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 292 | `stars_se/StarsSE.NES` | `8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 293 | `stomper/smwstomp.nes` | `df4a0816e040a622dced4eb9f27fa940a6f1bcf4f8dcec098475680454106af3` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 294 | `stomper/smwstomp.unif` | `d1358a557f5e48962d628639b6d87b147435c1e6d0791ea71e9e02f0a04971bf` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 295 | `stress/NEStress.NES` | `971783427c1c52fcffb93c79a6962b165d4b6859fd6accc44ba78958a1f3c09b` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 296 | `tutor/tutor.nes` | `ce737994efc360c6c58335a8de9d0ddd20dab61f0e96d7b163086f3e7a30f621` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 297 | `tvpassfail/tv.nes` | `ef6f28af4f9f893f696be477540373d912cc1b873146ba90273d099988d8e0cc` | **UNVERIFIED** | Interactive video/display calibration suite; no single automatic accuracy result. |
| 298 | `vaus-test/vaus-test.nes` | `0de3f3de7c8c94261b8b280e2e20e3d5ed0d279afd7117385b0ec7bbd19f50cc` | **UNVERIFIED** | Vaus/paddle test requires peripheral input. |
| 299 | `vbl_nmi_timing/1.frame_basics.nes` | `719bf4b4ea9022aad4216b159f59846ea57f98c8bddc5069b70286f5b810e998` | **PASS** | Visible result: PPU FRAME BASICS / PASSED |
| 300 | `vbl_nmi_timing/2.vbl_timing.nes` | `39231f002784b62e5d0ab67735855198b6b62c6c6ef06b0549333cd818879fb2` | **PASS** | Visible result: VBL TIMING / PASSED |
| 301 | `vbl_nmi_timing/3.even_odd_frames.nes` | `268d5e305ab73a29ff524906f92db7da1944763ea3de464e14a44c5b4199049e` | **PASS** | Visible result: EVEN ODD FRAMES / PASSED |
| 302 | `vbl_nmi_timing/4.vbl_clear_timing.nes` | `8552a65de49b677cdf7fd419f5ac51f96766786e1e1442f6f9d62c87f4c15c2c` | **PASS** | Visible result: VBL CLEAR TIMING / PASSED |
| 303 | `vbl_nmi_timing/5.nmi_suppression.nes` | `059c8df6a9b41a95e827608f1c0edb496b763e0c2b861f22614f5f228f1e10aa` | **PASS** | Visible result: NMI SUPPRESSION / PASSED |
| 304 | `vbl_nmi_timing/6.nmi_disable.nes` | `4573dcff3c57351b0e6ce76d86334586ba3d1cd6d4f9ec014887e94912f543cf` | **PASS** | Visible result: NMI DISABLE / PASSED |
| 305 | `vbl_nmi_timing/7.nmi_timing.nes` | `26a2475828ef9ebd6178129f530a8aaa6f9f1ddd493616f1524d8323d6e56a4c` | **PASS** | Visible result: NMI TIMING / PASSED |
| 306 | `volume_tests/volumes.nes` | `36c4628d400212adb61bc08f2f7b32c522e4c2d3ae949d35304ea4b12fed0df8` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 307 | `window5/colorwin_ntsc.nes` | `1088c837de409db898a60530fbbe65a0ae4d47cf2662c1b3ef10d527ff6d35c8` | **UNVERIFIED** | No documented terminal pass/fail established in this run. |
| 308 | `window5/colorwin_pal.nes` | `bdba02466efc8afbf84eb0de8cea418260cccb097f12dd19d8c3add394d8e233` | **UNVERIFIED** | NTSC-only core; PAL target not exercised. Observed on NTSC: ROM ran; timing correctness not scored. |
