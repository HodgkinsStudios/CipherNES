# CipherNES documentation

**Source version: v1.3 (CP078 release candidate; local only).** [Project home](../README.md) · [Downloads](https://github.com/HodgkinsStudios/CipherNES/releases/latest) · [Issue tracker](https://github.com/HodgkinsStudios/CipherNES/issues)

## Start here

| Guide | Contents |
| --- | --- |
| [User guide](USER_GUIDE.md) | Launching games and music, controls, menus, region settings, peripherals and data storage. |
| [Build and installation](BUILDING.md) | Dependencies, source builds, Code::Blocks, LTO and regression commands. |
| [Release notes](CHANGELOG.md) | Changes by release, including historical development notes. |
| [Game Genie](GAME_GENIE.md) | Optional firmware import, boot procedure, code handling and limitations. |

## Hardware and verification

| Reference | Contents |
| --- | --- |
| [Core architecture](ARCHITECTURE.md) | Native API, CPU/PPU/APU, cartridge boards, peripherals and accuracy boundaries. |
| [Accuracy](ACCURACY.md) | AccuracyCoin reference, external test-ROM outcomes and reproducibility. |
| [Compatibility](COMPATIBILITY.md) | 10,783 exact ROM identities, startup verdicts, mapper summaries and methodology. Use the raw view for the full table. |
| [Unresolved ROMs](PROBLEM_ROMS.md) | All 1,258 non-PASS entries; 1,177 unresolved and 81 confirmed BAD_ROM. |
| [Dump-label index](DUMP_QUALITY.md) | Original hashes and verdicts for bad/overdump-labeled images counted in the full rate. |
| [Peripheral acceptance](PERIPHERAL_ACCEPTANCE.md) | Scoped actual-cartridge tests and known limitations. |
| [Manual test checklist](MANUAL_TEST_CHECKLIST.md) | Historical manual acceptance procedure; not a certification of completion. |
| [Verification history](VERIFICATION_HISTORY.md) | Indexed checkpoint reports, exact-hash retests and control comparisons. |

## Machine-readable evidence

| Dataset | Coverage |
| --- | --- |
| [All-ROM status](ROM_STATUS.csv) | 10,783 exact SHA-256 ROM entries |
| [All-ROM non-PASS worklist](ROM_PROBLEMS.csv) | 1,258 exact SHA-256 entries |
| [NTSC-focused diagnostic results](TEST_ROM_RESULTS.csv) | 292 entries |
| [PAL diagnostics](PAL_TEST_ROM_RESULTS.csv) | 16 entries, tested separately |
| [FDS diagnostics](FDS_TEST_ROM_RESULTS.csv) | 2 PASS, BIOS required |
| [Load failure evidence](LOAD_FAILURE_EVIDENCE.tsv) | Historical 18 primary load failures |
| [CP078 report](CP078_REPORT.md) | Release preparation and user-data path audit |
| [CP077 report](CP077_REPORT.md) | Desktop redesign, frontend tests, fresh exact AccuracyCoin, limitations |
| [CP076 report](CP076_REPORT.md) | MMC5 original trigger, confirmed failure, rejected experimental fix, exact remaining identities |
| [CP075 report](CP075_REPORT.md) | Three original PAL window-family raster PASS results |
| [CP074 report](CP074_REPORT.md) | Release preparation, packaging and verification scope |
| [CP073 report](CP073_REPORT.md) | CPU decode optimization and exact-output verification |
| [CP072 report](CP072_REPORT.md) | Mapper banking optimization and portable LTO evaluation |
| [CP071 report](CP071_REPORT.md) | Performance benchmarks and exact-output regression gate |
| [CP070 report](CP070_REPORT.md) | 55 original diagnostic sweep, four scoped passes |
| [CP069 report](CP069_REPORT.md) | Exact-hash automatic MMC3 IRQ selection, 18 automatic diagnostic passes |
| [CP068 report](CP068_REPORT.md) | Automatic MMC6/NEC profile selection, 3 scoped original PASS, 63 regressions |
| [CP067 report](CP067_REPORT.md) | NEStress and Stars SE investigation, 16 dedicated sprite ROMs, 62 regressions |
| [CP066 report](CP066_REPORT.md) | Experimental NTSC composite display, two new diagnostic passes, all nine original failures retested |
| [CP065 report](CP065_REPORT.md) | Diagnostic failure audit, one scoped PASS, fresh regression verification |
| [CP064 report](CP064_REPORT.md) | MMC1 interactive retests and missing-data evidence |
| [CP064 remaining queue](CP064_MMC1_REMAINING.csv) | 72 confirmed MMC1 failures |
| [CP063 report](CP063_REPORT.md) | MMC1 paired startup and CHR integrity |
| [CP063 remaining queue](CP063_MMC1_REMAINING.csv) | 77 confirmed MMC1 failures |
| [CP062 report](CP062_REPORT.md) | MMC1 confirmed failure investigation and integrity evidence |
| [CP062 remaining queue](CP062_MMC1_REMAINING.csv) | 88 remaining confirmed MMC1 failures |
| [CP061 report](CP061_REPORT.md) | Confirmed-failure repairs and integrity evidence |
| [CP061 known-failure ledger](CP061_KNOWN_FAIL_LEDGER.csv) | Prior confirmed-failure targets and disposition |
| [CP060 report](CP060_REPORT.md) | Paired and extended startup tests |
| [CP060 queue](CP060_INVESTIGATION_QUEUE.csv) | Current unresolved cohort and ledger |
| [CP059 report](CP059_REPORT.md) | Extended startup retests and local verification |
| [CP059 queue](CP059_INVESTIGATION_QUEUE.csv) | Original unresolved cohort and completion ledger |
| [CP058 release verification](CP058_REPORT.md) | Final local packaging and release checks |
| [CP057 report](CP057_REPORT.md) | 1,083/1,083 fresh original executions; 182 new passes |
| [CP057 sweep queue](CP057_SWEEP_QUEUE.csv) | Complete original target coverage and review state |
| [CP057 startup evidence](CP057_SWEEP_STARTUP.csv) | Exact-hash visually verified promotions |
| [CP056 report](CP056_REPORT.md) | 661/1,083 fresh original executions; 12 new passes |
| [CP056 sweep queue](CP056_SWEEP_QUEUE.csv) | Complete original target coverage and review state |
| [CP056 startup evidence](CP056_SWEEP_STARTUP.csv) | Exact-hash visually verified promotions |
| [CP055 report](CP055_REPORT.md) | 67 additional startup promotions |
| [CP055 paired evidence](CP055_PAIRED_STARTUP.csv) | Exact original and control verification |
| [CP055 direct evidence](CP055_DIRECT_STARTUP.csv) | Original-only visible startup milestones |
| [CP055 remaining paired queue](CP055_REMAINING_MAPPER_PAIR_QUEUE.csv) | 9 unresolved pairs |
| [CP055 remaining direct queue](CP055_REMAINING_DIRECT_QUEUE.csv) | 33 unresolved direct tests |
| [CP054 report](CP054_REPORT.md) | 36 additional inconclusive startup promotions |
| [CP054 startup evidence](CP054_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [CP054 new mapper pair queue](CP054_NEW_MAPPER_PAIR_QUEUE.csv) | 44 newly identified pairs; not yet tested |
| [CP054 remaining pair queue](CP054_REMAINING_PAIR_QUEUE.csv) | 7 remaining exact-image pairs |
| [CP053 report](CP053_REPORT.md) | 17 additional inconclusive startup promotions |
| [CP053 startup evidence](CP053_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [CP053 remaining pair queue](CP053_REMAINING_PAIR_QUEUE.csv) | 43 remaining exact-image pairs |
| [CP052 report](CP052_REPORT.md) | 18 additional inconclusive startup promotions |
| [CP052 startup evidence](CP052_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [CP052 remaining pair queue](CP052_REMAINING_PAIR_QUEUE.csv) | 60 remaining exact-image pairs |
| [CP051 report](CP051_REPORT.md) | 20 inconclusive startup promotions |
| [CP051 startup evidence](CP051_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [CP051 remaining pair queue](CP051_REMAINING_PAIR_QUEUE.csv) | 78 untested exact-image pairs |
| [CP050 report](CP050_REPORT.md) | Interior CHR deletion and both FDS IRQ diagnostics |
| [CP050 deletion audit](CP050_INTERNAL_DELETION_AUDIT.csv) | 27 near-complete original files |
| [CP049 report](CP049_REPORT.md) | FDS startup, two integrity confirmations, fresh verification |
| [CP049 shortage audit](CP049_SHORTAGE_AUDIT.csv) | Five exact-prefix candidates and conservative decisions |
| [CP049 FDS evidence](CP049_FDS_EVIDENCE.csv) | Exact BIOS checksum and original interaction evidence |
| [CP048 report](CP048_REPORT.md) | PRG/header-variant data access and integrity classification |
| [CP048 PRG audit](CP048_PRG_AUDIT.csv) | Exact-header missing PRG candidates |
| [CP048 header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv) | Legacy header variants, runtime controls, payload-prefix screen |
| [CP047 aligned CHR audit](CP047_ALIGNED_CHR_AUDIT.csv) | 233 original identities, 22 control traces and 13 initial confirmations |
| [CP047 extended CHR audit](CP047_EXTENDED_CHR_AUDIT.csv) | Nine extended control traces |
| [CP047 report](CP047_REPORT.md) | 14 additional confirmed truncated files, verification and reproduction |
| [CP046 trainer-tail audit](CP046_TRAINER_TAIL_AUDIT.csv) | 73 exact 512-byte-short originals, eight confirmed CHR truncations |
| [CP046 report](CP046_REPORT.md) | Updated integrity verdicts and verification |
| [CP045 integrity audit](CP045_BAD_ROM_AUDIT.csv) | All 270 prior LOAD_FAIL originals, 29 confirmed truncations |
| [CP045 report](CP045_REPORT.md) | Conservative BAD_ROM evidence and fresh rejection checks |
| [CP044 release verification](CP044_REPORT.md) | Local 1.2.3 release preparation and checks |
| [CP043 report](CP043_REPORT.md) | Exact SHA-256 VS RGB metadata profiles; no verdict changes |
| [CP043 startup evidence](CP043_STARTUP_RETESTS.csv) | 13 graphics failures, eight passing controls |
| [CP043 load payload audit](CP043_LOAD_PAYLOAD_AUDIT.csv) | 45 cumulative loader cases, nine new |
| [CP042 report](CP042_REPORT.md) | Mapper 184 hardware correction and five verified startup passes |
| [CP042 startup evidence](CP042_STARTUP_RETESTS.csv) | 22 graphics-failure originals, 18 passing controls |
| [CP042 load payload audit](CP042_LOAD_PAYLOAD_AUDIT.csv) | 36 loader failures, read-only exact-hash comparisons |
| [CP041 load triage](CP041_LOAD_FAILURE_TRIAGE.csv) | All 270 historical CP041 loader failures retested |
| [CP041 paired retests](CP041_STARTUP_RETESTS.csv) | 25 graphics originals, seven verified passes |
| [CP041 report](CP041_REPORT.md) | Extended interaction and rejected metadata trials |
| [CP040 load triage](CP040_LOAD_FAILURE_TRIAGE.csv) | Historical loader evidence and Crawlin retest |
| [CP040 startup retests](CP040_STARTUP_RETESTS.csv) | 23 metadata trials, 16 verified repairs |
| [CP040 structure and reference report](CP040_REPORT.md) | 156 exact-hash structure inspections, cross-core comparisons and trainer traces |
| [CP039 load triage](CP039_LOAD_FAILURE_TRIAGE.csv) | CP038 loader evidence preserved, targeted VS diagnosis added |
| [CP039 startup retests](CP039_STARTUP_RETESTS.csv) | Seven original interaction probes, four verification gains |
| [CP038 load triage](CP038_LOAD_FAILURE_TRIAGE.csv) | All 272 CP037 loader failures, baseline/final evidence |
| [CP038 startup retests](CP038_STARTUP_RETESTS.csv) | 15 verified repairs |
| [CP037 load triage](CP037_LOAD_FAILURE_TRIAGE.csv) | All 275 CP036 load failures, baseline/final loader and prefix evidence |
| [CP037 graphics/load retests](CP037_STARTUP_RETESTS.csv) | 20 verified promotions, original/control hashes |
| [CP036 load triage](CP036_LOAD_FAILURE_TRIAGE.csv) | 255 previously failing images, baseline and final diagnostics |
| [CP036 graphics/load retests](CP036_STARTUP_RETESTS.csv) | 34 verified promotions, original/control hashes |
| [Game Genie firmware hashes](GAME_GENIE_FIRMWARE.csv) | Verified supported firmware identities |

Checkpoint report and CSV filenames remain stable for reproducibility. Historical counts refer to the version tested at that time; use the current accuracy and compatibility registers for release totals.

## Reading the results

AccuracyCoin (147/147) is an NTSC accuracy suite. ROM-free regression tests (65/65) exercise modeled hardware without external ROM files. Startup compatibility (9,525/10,783; 88.33%, local CP064) establishes title/menu/equivalent behavior, not full gameplay. These measures are distinct. Results combine historical screening with targeted retests; dump labels are not independent proof of corruption. See each reference for scope and limitations.

## Attribution

[MIT license](../LICENSE) · [Third-party notices](../THIRD_PARTY_NOTICES.md). The project does not distribute commercial ROMs or BIOS/firmware images.
