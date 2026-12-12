# CipherNES documentation

**Source version: v1.3.** [Project home](../README.md) · [Downloads](https://github.com/HodgkinsStudios/CipherNES/releases/latest) · [Issue tracker](https://github.com/HodgkinsStudios/CipherNES/issues)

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
| [Verification history](VERIFICATION_HISTORY.md) | Indexed verification reports, exact-hash retests and control comparisons. |

## Machine-readable evidence

| Dataset | Coverage |
| --- | --- |
| [All-ROM status](ROM_STATUS.csv) | 10,783 exact SHA-256 ROM entries |
| [All-ROM non-PASS worklist](ROM_PROBLEMS.csv) | 1,258 exact SHA-256 entries |
| [NTSC-focused diagnostic results](TEST_ROM_RESULTS.csv) | 292 entries |
| [PAL diagnostics](PAL_TEST_ROM_RESULTS.csv) | 16 entries, tested separately |
| [FDS diagnostics](FDS_TEST_ROM_RESULTS.csv) | 2 PASS, BIOS required |
| [Load failure evidence](LOAD_FAILURE_EVIDENCE.tsv) | Historical 18 primary load failures |

## Detailed verification reports

| Report or dataset | Scope |
| --- | --- |
| [v1.3 release verification](CP078_REPORT.md) | Release preparation and user-data path audit |
| [Desktop interface redesign](CP077_REPORT.md) | Desktop redesign, frontend tests, fresh exact AccuracyCoin, limitations |
| [MMC5 scanline ruler investigation](CP076_REPORT.md) | MMC5 original trigger, confirmed failure, rejected experimental fix, exact remaining identities |
| [PAL window-family raster verification](CP075_REPORT.md) | Three original PAL window-family raster PASS results |
| [v1.2.3.1 release verification](CP074_REPORT.md) | Release preparation, packaging and verification scope |
| [CPU decode optimization](CP073_REPORT.md) | CPU decode optimization and exact-output verification |
| [Mapper PRG optimization and LTO](CP072_REPORT.md) | Mapper banking optimization and portable LTO evaluation |
| [PPU, composite and rewind optimization](CP071_REPORT.md) | Performance benchmarks and exact-output regression gate |
| [Unverified diagnostic sweep](CP070_REPORT.md) | 55 original diagnostic sweep, four scoped passes |
| [Automatic MMC3 IRQ profile selection](CP069_REPORT.md) | Exact-hash automatic MMC3 IRQ selection, 18 automatic diagnostic passes |
| [MMC3 and MMC6 hardware profiles](CP068_REPORT.md) | Automatic MMC6/NEC profile selection, 3 scoped original PASS, 63 regressions |
| [NEStress and Stars SE investigation](CP067_REPORT.md) | NEStress and Stars SE investigation, 16 dedicated sprite ROMs, 62 regressions |
| [Experimental NTSC composite output](CP066_REPORT.md) | Experimental NTSC composite display, two new diagnostic passes, all nine original failures retested |
| [Diagnostic failure audit](CP065_REPORT.md) | Diagnostic failure audit, one scoped PASS, fresh regression verification |
| [MMC1 interactive retests and missing-data evidence](CP064_REPORT.md) | MMC1 interactive retests and missing-data evidence |
| [MMC1 interactive retests and missing-data evidence — remaining queue](CP064_MMC1_REMAINING.csv) | 72 confirmed MMC1 failures |
| [MMC1 paired startup and CHR integrity](CP063_REPORT.md) | MMC1 paired startup and CHR integrity |
| [MMC1 paired startup and CHR integrity — remaining queue](CP063_MMC1_REMAINING.csv) | 77 confirmed MMC1 failures |
| [MMC1 confirmed-failure investigation](CP062_REPORT.md) | MMC1 confirmed failure investigation and integrity evidence |
| [MMC1 confirmed-failure investigation — remaining queue](CP062_MMC1_REMAINING.csv) | 88 remaining confirmed MMC1 failures |
| [NROM metadata repairs and integrity evidence](CP061_REPORT.md) | Confirmed-failure repairs and integrity evidence |
| [NROM metadata repairs and integrity evidence — known-failure ledger](CP061_KNOWN_FAIL_LEDGER.csv) | Prior confirmed-failure targets and disposition |
| [Paired and extended startup retests](CP060_REPORT.md) | Paired and extended startup tests |
| [Paired and extended startup retests — queue](CP060_INVESTIGATION_QUEUE.csv) | Current unresolved cohort and ledger |
| [Extended startup retests](CP059_REPORT.md) | Extended startup retests and local verification |
| [Extended startup retests — queue](CP059_INVESTIGATION_QUEUE.csv) | Original unresolved cohort and completion ledger |
| [v1.2.3 release verification](CP058_REPORT.md) | Final local packaging and release checks |
| [Inconclusive sweep (completed executions)](CP057_REPORT.md) | 1,083/1,083 fresh original executions; 182 new passes |
| [Inconclusive sweep (completed executions) — sweep queue](CP057_SWEEP_QUEUE.csv) | Complete original target coverage and review state |
| [Inconclusive sweep (completed executions) — startup evidence](CP057_SWEEP_STARTUP.csv) | Exact-hash visually verified promotions |
| [Inconclusive sweep (interim results)](CP056_REPORT.md) | 661/1,083 fresh original executions; 12 new passes |
| [Inconclusive sweep (interim results) — sweep queue](CP056_SWEEP_QUEUE.csv) | Complete original target coverage and review state |
| [Inconclusive sweep (interim results) — startup evidence](CP056_SWEEP_STARTUP.csv) | Exact-hash visually verified promotions |
| [Multi-mapper inconclusive retests](CP055_REPORT.md) | 67 additional startup promotions |
| [Multi-mapper inconclusive retests — paired evidence](CP055_PAIRED_STARTUP.csv) | Exact original and control verification |
| [Multi-mapper inconclusive retests — direct evidence](CP055_DIRECT_STARTUP.csv) | Original-only visible startup milestones |
| [Multi-mapper inconclusive retests — remaining paired queue](CP055_REMAINING_MAPPER_PAIR_QUEUE.csv) | 9 unresolved pairs |
| [Multi-mapper inconclusive retests — remaining direct queue](CP055_REMAINING_DIRECT_QUEUE.csv) | 33 unresolved direct tests |
| [MMC3 exact-image retests (fourth series)](CP054_REPORT.md) | 36 additional inconclusive startup promotions |
| [MMC3 exact-image retests (fourth series) — startup evidence](CP054_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [MMC3 exact-image retests (fourth series) — new mapper pair queue](CP054_NEW_MAPPER_PAIR_QUEUE.csv) | 44 newly identified pairs; not yet tested |
| [MMC3 exact-image retests (fourth series) — remaining pair queue](CP054_REMAINING_PAIR_QUEUE.csv) | 7 remaining exact-image pairs |
| [MMC3 exact-image retests (third series)](CP053_REPORT.md) | 17 additional inconclusive startup promotions |
| [MMC3 exact-image retests (third series) — startup evidence](CP053_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [MMC3 exact-image retests (third series) — remaining pair queue](CP053_REMAINING_PAIR_QUEUE.csv) | 43 remaining exact-image pairs |
| [MMC3 exact-image retests (second series)](CP052_REPORT.md) | 18 additional inconclusive startup promotions |
| [MMC3 exact-image retests (second series) — startup evidence](CP052_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [MMC3 exact-image retests (second series) — remaining pair queue](CP052_REMAINING_PAIR_QUEUE.csv) | 60 remaining exact-image pairs |
| [MMC3 exact-image retests (first series)](CP051_REPORT.md) | 20 inconclusive startup promotions |
| [MMC3 exact-image retests (first series) — startup evidence](CP051_PAIRED_STARTUP.csv) | Exact original/control hashes and milestones |
| [MMC3 exact-image retests (first series) — remaining pair queue](CP051_REMAINING_PAIR_QUEUE.csv) | 78 untested exact-image pairs |
| [Interior CHR deletion and FDS diagnostics](CP050_REPORT.md) | Interior CHR deletion and both FDS IRQ diagnostics |
| [Interior CHR deletion and FDS diagnostics — deletion audit](CP050_INTERNAL_DELETION_AUDIT.csv) | 27 near-complete original files |
| [FDS startup and shortage evidence](CP049_REPORT.md) | FDS startup, two integrity confirmations, fresh verification |
| [FDS startup and shortage evidence — shortage audit](CP049_SHORTAGE_AUDIT.csv) | Five exact-prefix candidates and conservative decisions |
| [FDS startup and shortage evidence — FDS evidence](CP049_FDS_EVIDENCE.csv) | Exact BIOS checksum and original interaction evidence |
| [PRG and header-variant integrity](CP048_REPORT.md) | PRG/header-variant data access and integrity classification |
| [PRG and header-variant integrity — PRG audit](CP048_PRG_AUDIT.csv) | Exact-header missing PRG candidates |
| [PRG and header-variant integrity — header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv) | Legacy header variants, runtime controls, payload-prefix screen |
| [Bank-aligned CHR integrity — aligned CHR audit](CP047_ALIGNED_CHR_AUDIT.csv) | 233 original identities, 22 control traces and 13 initial confirmations |
| [Bank-aligned CHR integrity — extended CHR audit](CP047_EXTENDED_CHR_AUDIT.csv) | Nine extended control traces |
| [Bank-aligned CHR integrity](CP047_REPORT.md) | 14 additional confirmed truncated files, verification and reproduction |
| [Trainer-tail integrity classification — trainer-tail audit](CP046_TRAINER_TAIL_AUDIT.csv) | 73 exact 512-byte-short originals, eight confirmed CHR truncations |
| [Trainer-tail integrity classification](CP046_REPORT.md) | Updated integrity verdicts and verification |
| [Loader integrity classification — integrity audit](CP045_BAD_ROM_AUDIT.csv) | All 270 prior LOAD_FAIL originals, 29 confirmed truncations |
| [Loader integrity classification](CP045_REPORT.md) | Conservative BAD_ROM evidence and fresh rejection checks |
| [Initial v1.2.3 release verification](CP044_REPORT.md) | Local 1.2.3 release preparation and checks |
| [VS derivative metadata](CP043_REPORT.md) | Exact SHA-256 VS RGB metadata profiles; no verdict changes |
| [VS derivative metadata — startup evidence](CP043_STARTUP_RETESTS.csv) | 13 graphics failures, eight passing controls |
| [VS derivative metadata — load payload audit](CP043_LOAD_PAYLOAD_AUDIT.csv) | 45 cumulative loader cases, nine new |
| [Sunsoft-1 hardware correction](CP042_REPORT.md) | Mapper 184 hardware correction and five verified startup passes |
| [Sunsoft-1 hardware correction — startup evidence](CP042_STARTUP_RETESTS.csv) | 22 graphics-failure originals, 18 passing controls |
| [Sunsoft-1 hardware correction — load payload audit](CP042_LOAD_PAYLOAD_AUDIT.csv) | 36 loader failures, read-only exact-hash comparisons |
| [Extended interaction and metadata trials — load triage](CP041_LOAD_FAILURE_TRIAGE.csv) | All 270 historical verification record 41 loader failures retested |
| [Extended interaction and metadata trials — paired retests](CP041_STARTUP_RETESTS.csv) | 25 graphics originals, seven verified passes |
| [Extended interaction and metadata trials](CP041_REPORT.md) | Extended interaction and rejected metadata trials |
| [Cartridge structure and reference comparison — load triage](CP040_LOAD_FAILURE_TRIAGE.csv) | Historical loader evidence and Crawlin retest |
| [Cartridge structure and reference comparison — startup retests](CP040_STARTUP_RETESTS.csv) | 23 metadata trials, 16 verified repairs |
| [Cartridge structure and reference comparison](CP040_REPORT.md) | 156 exact-hash structure inspections, cross-core comparisons and trainer traces |
| [VS VRC1 motherboard — load triage](CP039_LOAD_FAILURE_TRIAGE.csv) | verification record 38 loader evidence preserved, targeted VS diagnosis added |
| [VS VRC1 motherboard — startup retests](CP039_STARTUP_RETESTS.csv) | Seven original interaction probes, four verification gains |
| [Loader and startup retests — load triage](CP038_LOAD_FAILURE_TRIAGE.csv) | All 272 verification record 37 loader failures, baseline/final evidence |
| [Loader and startup retests — startup retests](CP038_STARTUP_RETESTS.csv) | 15 verified repairs |
| [Extended graphics and loader retests — load triage](CP037_LOAD_FAILURE_TRIAGE.csv) | All 275 verification record 36 load failures, baseline/final loader and prefix evidence |
| [Extended graphics and loader retests — graphics/load retests](CP037_STARTUP_RETESTS.csv) | 20 verified promotions, original/control hashes |
| [Graphics and loader retests — load triage](CP036_LOAD_FAILURE_TRIAGE.csv) | 255 previously failing images, baseline and final diagnostics |
| [Graphics and loader retests — graphics/load retests](CP036_STARTUP_RETESTS.csv) | 34 verified promotions, original/control hashes |
| [Game Genie firmware hashes](GAME_GENIE_FIRMWARE.csv) | Verified supported firmware identities |

verification report and CSV filenames remain stable for reproducibility. Historical counts refer to the version tested at that time; use the current accuracy and compatibility registers for release totals.

## Reading the results

AccuracyCoin (147/147) is an NTSC accuracy suite. ROM-free regression tests (65/65) exercise modeled hardware without external ROM files. Startup compatibility (9,525/10,783; 88.33%, verification record 64) establishes title/menu/equivalent behavior, not full gameplay. These measures are distinct. Results combine historical screening with targeted retests; dump labels are not independent proof of corruption. See each reference for scope and limitations.

## Attribution

[MIT license](../LICENSE) · [Third-party notices](../THIRD_PARTY_NOTICES.md). The project does not distribute commercial ROMs or BIOS/firmware images.
