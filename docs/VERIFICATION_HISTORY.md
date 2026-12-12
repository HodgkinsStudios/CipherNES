# Verification history — v1.3

## CP078 — v1.3 release preparation

CP078 updates version identifiers, runtime storage and release packaging; no emulation algorithm or diagnostic/compatibility verdict changes. See [CP078 report](CP078_REPORT.md) for fresh checks and limitations.

## CP077 — desktop redesign

- New desktop style, six menus, preferences and controller tabs. All 77 prior menu commands retained. Fresh exact AccuracyCoin and 65 ROM-free reruns; existing diagnostic classifications unchanged. [Report](CP077_REPORT.md).

## CP076 — MMC5 third-column trigger verification

- One exact original MMC5 diagnostic confirmed FAIL; 237 PASS/5 FAIL/50 UNVERIFIED primary. The experimental mapper correction was rejected after a long-repeat regression failure. No production changes. All 51 remaining original identities available and hash matched. [Report](CP076_REPORT.md).

## CP075 — PAL window-family raster verification

- Three exact original PAL ROMs now scoped PASS; 24 traced frames, 808 palette writes, reproducible rendered text boxes; PAL 14 PASS/1 FAIL/1 UNVERIFIED. No production changes. [Report](CP075_REPORT.md).

## CP074 — release preparation

- Version, documentation and release packaging synchronized; both builds reproduce exact AccuracyCoin, 65 fresh regressions, 308 LTO differential matches and eight state restores; historical registers retained. [Report](CP074_REPORT.md).

## CP073 — CPU decode optimization

- Predecoded CPU tags; 32,768 matching cycle samples, 65 ROM-free regressions, exact AccuracyCoin, 308 primary/PAL and 56 commercial sample comparisons. [Report](CP073_REPORT.md).

## CP072 — mapper PRG optimization

- Exact-output differential comparisons, independent bank arithmetic regression, cross-version state replay and portable LTO evaluation. [Report](CP072_REPORT.md).

## CP071 — performance optimization

- Lazy PPU open-bus decay, exact composite decode/cache and lossless rewind optimization; 292 primary and 16 PAL exact comparisons, 64 regressions and exact AccuracyCoin. [Report](CP071_REPORT.md).

## CP070 — unverified diagnostic sweep

55 originals, 165 captures, four scoped passes; 51 remain unverified. Clean non-LTO build, 63 regressions and exact 147/147 AccuracyCoin. [Report](CP070_REPORT.md).

## CP069 — exact-hash automatic MMC3 IRQ selection

Fresh 30 MMC3 diagnostic/profile executions, 18 original automatic passes matching CP068; opposite-profile controls retained, exact-hash loader isolation, ZIP checks, 63/63 regressions, 147/147 AccuracyCoin. [Report](CP069_REPORT.md).

## CP068 — intended MMC3 hardware profiles

24 fresh MMC3 profile/control executions covering 18 original files; three scoped original PASS promotions. Automatic NES 2.0 MMC6 alternate IRQ selection and session-wide CLI override. Fresh 63/63 regressions and exact AccuracyCoin. [Report](CP068_REPORT.md).

## CP067 — NEStress and Stars SE

20 original NEStress timing trials; both private corrected setup checks succeed. Stars SE original IRQ loop reproduced and corroborated by historical reports. 16/16 sprite ROMs, 62/62 ROM-free regressions and exact AccuracyCoin. No original promotion or production changes. [Report](CP067_REPORT.md).

## CP066 — optional NTSC composite

Fresh 16 profile/control runs covering all nine prior original failures, two scoped composite PASS results, 61/61 ROM-free tests and exact AccuracyCoin. No commercial, PAL or FDS resweep. [Report](CP066_REPORT.md).

The following checkpoint reports and exact-hash retest CSVs document the cumulative release evidence. The historical development records describe each checkpoint at the time of testing. Original reports, full pending queues, raw probe logs and private storage locations remain in the maintainer’s private checkpoint archives. The current [complete register](COMPATIBILITY.md), [unresolved register](PROBLEM_ROMS.md) and [accuracy register](ACCURACY.md) supersede historical totals.

## CP065 local diagnostic investigation

Fresh targeted original tests; LINUSMUS functional PASS, alternate MMC3 profile outcomes reproduced, Mapper 28 legacy-check evidence, PAL alignment unresolved. [Report](CP065_REPORT.md).

## CP064 local MMC1 investigation

27 interactive runs and 12 isolated instrumented/plain control comparisons; four startup passes, one damaged original. [Report](CP064_REPORT.md).

## CP063 local MMC1 investigation

Three paired startup promotions and eight missing-data classifications; unchanged production build. [Report](CP063_REPORT.md).

## CP062 local MMC1 investigation

90 known failures retested; two exact-prefix missing-data classifications, no production changes; CP061 verified accuracy and regressions inherited. [Report](CP062_REPORT.md).

## CP061 local confirmed-failure investigation

Two exact legacy NROM metadata corrections, one confirmed replaced CHR, 24 fresh paired loader rejections. Fresh 147/147 AccuracyCoin, 60/60 regressions and affected-state round trips. [Report](CP061_REPORT.md).

## CP060 local paired and extended investigation

15 startup gains in 36 target and seven passing control tests; six exact 30/30 framebuffer sequences; unchanged production code and binary, CP059 accuracy inherited. [Report](CP060_REPORT.md).

## CP059 local extended investigation

Four startup gains in 42 extended original-image tests; fresh 147/147 reference and 60/60 regressions; no production edits. [Report](CP059_REPORT.md).

## CP058 release preparation

Release candidate v1.2.3 uses the CP057 register without verdict changes: 9,497/10,783 startup passes (88.07%), 128 graphics failures, 200 load failures, 69 BAD_ROM and 889 inconclusive. See [CP058 report](CP058_REPORT.md) for exact local release checks and limitations. No remote publication.

## CP057 inconclusive sweep

CP057: full inconclusive execution sweep complete; 1,083/1,083 original-hash executions recorded, 182 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP057_REPORT.md) · [startup evidence](CP057_SWEEP_STARTUP.csv) · [sweep queue](CP057_SWEEP_QUEUE.csv).

## CP056 inconclusive sweep

CP056: full inconclusive sweep in progress; 661/1,083 original-hash executions recorded, 12 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP056_REPORT.md) · [startup evidence](CP056_SWEEP_STARTUP.csv) · [sweep queue](CP056_SWEEP_QUEUE.csv).

## CP055 multi-mapper inconclusive retests

CP055: 67 inconclusive originals verified PASS (35 exact-image pairs and 32 direct visual startup retests); no production changes. [Report](CP055_REPORT.md) · [paired evidence](CP055_PAIRED_STARTUP.csv) · [direct evidence](CP055_DIRECT_STARTUP.csv).

## CP054 inconclusive exact-image retests

CP054: 36 inconclusive MMC3 originals verified PASS with exact declared-image controls; 650 matching sampled frame pairs across 47 paired runs. No production changes. [Report](CP054_REPORT.md) · [startup evidence](CP054_PAIRED_STARTUP.csv) · [remaining pair queue](CP054_REMAINING_PAIR_QUEUE.csv).

## CP053 inconclusive exact-image retests

CP053: 17 inconclusive MMC3 originals verified PASS with exact declared-image controls; 530 matching sampled frame pairs across 31 paired runs. No production changes. [Report](CP053_REPORT.md) · [startup evidence](CP053_PAIRED_STARTUP.csv) · [remaining pair queue](CP053_REMAINING_PAIR_QUEUE.csv).

## CP052 inconclusive exact-image retests

CP052: 18 inconclusive MMC3 originals verified PASS with exact declared-image controls; 410 matching sampled frame pairs across 27 paired runs. No production changes. [Report](CP052_REPORT.md) · [startup evidence](CP052_PAIRED_STARTUP.csv) · [remaining pair queue](CP052_REMAINING_PAIR_QUEUE.csv).

## CP051 inconclusive exact-image retests

CP051: 20 inconclusive MMC3 originals verified PASS with exact declared-image passing controls, 470 matching sampled frame pairs across 29 paired runs (600 or 1,800 NTSC frames). No production changes. [Report](CP051_REPORT.md) · [startup evidence](CP051_PAIRED_STARTUP.csv) · [remaining exact-image queue](CP051_REMAINING_PAIR_QUEUE.csv).

## CP050 interior CHR deletion and FDS diagnostic verification

CP050: one exact interior CHR deletion confirmed (54 bytes, shifted accessed graphics data); both separate FDS IRQ diagnostics passed all 21 displayed cases using verified user-supplied BIOS. 9,145 PASS, 200 LOAD_FAIL, 69 BAD_ROM; no production code changes. [Report](CP050_REPORT.md) · [deletion audit](CP050_INTERNAL_DELETION_AUDIT.csv) · [FDS diagnostic evidence](CP050_FDS_IRQ_EVIDENCE.csv).

## CP049 FDS startup and shortage evidence

CP049: verified one FDS startup and initial gameplay using independently checksum-verified user-supplied firmware; two further exact-prefix runtime-backed BAD_ROM classifications. 9,145 PASS, 201 LOAD_FAIL, 68 BAD_ROM; no production code changes. [Report](CP049_REPORT.md) · [shortage audit](CP049_SHORTAGE_AUDIT.csv) · [FDS evidence](CP049_FDS_EVIDENCE.csv).

## CP048 PRG and header-variant integrity

CP048: 15 additional confirmed missing-data originals; nine exact-header PRG candidates screened (six runtime traces) and 15 header-variant control traces. 66 cumulative BAD_ROM, 204 LOAD_FAIL; no production code changes or startup gains. [Report](CP048_REPORT.md) · [PRG audit](CP048_PRG_AUDIT.csv) · [header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv).

## CP047 bank-aligned CHR integrity classification

CP047: 14 additional confirmed bank-aligned CHR truncations, 22 fresh original rejections and 600-frame control traces; nine longer control traces. Evidence includes loaded-byte equality, distinctive missing tile reads and uninstrumented framebuffer matches. 51 cumulative BAD_ROM, 219 remaining LOAD_FAIL. [Report](CP047_REPORT.md) · [audit](CP047_ALIGNED_CHR_AUDIT.csv) · [extended audit](CP047_EXTENDED_CHR_AUDIT.csv).

## CP046 trainer-tail integrity classification

73 exact 512-byte-short originals rejected on a fresh build. Eight have identical complete trainer/PRG and available CHR bytes, unique missing CHR tails and no complete payload match. 37 cumulative BAD_ROM; 233 LOAD_FAIL. [Report](CP046_REPORT.md) · [Audit](CP046_TRAINER_TAIL_AUDIT.csv).

## CP045 loader integrity classification

All 270 prior loader failures checked against exact-hash original bytes. 29 confirmed BAD_ROM, 241 remain LOAD_FAIL. No code changes; 29 fresh rejection checks. [Report](CP045_REPORT.md) · [Audit](CP045_BAD_ROM_AUDIT.csv) · [Retests](CP045_LOADER_REJECTIONS.csv).

## v1.2.3 local release-preparation baseline (historical CP044)

| Verification | Recorded result |
| --- | --- |
| All-ROM startup compatibility | 9,144/10,783 (84.80%); cumulative through CP043 |
| Unflagged-only reference | 5,490/5,853 (93.80%) |
| Unresolved | 1,639 (128 graphics, 270 load, 1,241 inconclusive) |
| AccuracyCoin | 147/147, exact NTSC framebuffer |
| ROM-free regressions | 60/60 |
| Release preparation | [CP044 report](CP044_REPORT.md); remote publication not performed |

## Historical v1.2.2.1 published release baseline

| Verification | Recorded result |
| --- | --- |
| AccuracyCoin | 147/147, exact NTSC framebuffer |
| ROM-free regressions | 60/60 |
| Primary startup compatibility | 5,460/5,853 (93.29%) |
| GitHub Actions release | [Successful run](https://github.com/HodgkinsStudios/CipherNES/actions/runs/48418338665) |

## Checkpoint evidence

| Checkpoint | Report | Exact-hash startup retests |
|---|---|---|
| CP001 | [Report](CP001_REPORT.md) | [CSV](CP001_STARTUP_RETESTS.csv) |
| CP002 | [Report](CP002_REPORT.md) | [CSV](CP002_STARTUP_RETESTS.csv) |
| CP003 | [Report](CP003_REPORT.md) | [CSV](CP003_STARTUP_RETESTS.csv) |
| CP004 | [Report](CP004_REPORT.md) | [CSV](CP004_STARTUP_RETESTS.csv) |
| CP005 | [Report](CP005_REPORT.md) | [CSV](CP005_STARTUP_RETESTS.csv) |
| CP006 | [Report](CP006_REPORT.md) | [CSV](CP006_STARTUP_RETESTS.csv) |
| CP008 (v1.2.2.1 development) | [Report](CP008_REPORT.md) | [CSV](CP008_STARTUP_RETESTS.csv) |
| CP009 (v1.2.2.1 development) | [Report](CP009_REPORT.md) | [CSV](CP009_STARTUP_RETESTS.csv) |
| CP010 | [Report](CP010_REPORT.md) | [CSV](CP010_STARTUP_RETESTS.csv) |
| CP011 | [Report](CP011_REPORT.md) | [CSV](CP011_STARTUP_RETESTS.csv) |
| CP012 | [Report](CP012_REPORT.md) | [CSV](CP012_STARTUP_RETESTS.csv) |
| CP013 | [Report](CP013_REPORT.md) | [CSV](CP013_STARTUP_RETESTS.csv) |
| CP014 | [Report](CP014_REPORT.md) | [CSV](CP014_STARTUP_RETESTS.csv) |
| CP015 | [Report](CP015_REPORT.md) | [CSV](CP015_STARTUP_RETESTS.csv) |
| CP016 | [Report](CP016_REPORT.md) | [CSV](CP016_STARTUP_RETESTS.csv) |
| CP017 | [Report](CP017_REPORT.md) | [CSV](CP017_STARTUP_RETESTS.csv) |
| CP018 | [Report](CP018_REPORT.md) | [CSV](CP018_STARTUP_RETESTS.csv) |
| CP019 | [Report](CP019_REPORT.md) | [CSV](CP019_STARTUP_RETESTS.csv) |
| CP020 | [Report](CP020_REPORT.md) | [CSV](CP020_STARTUP_RETESTS.csv) |
| CP021 (forensic only) | [Report](CP021_REPORT.md) | [Integrity CSV](CP021_MMC3_INTEGRITY.csv) |
| CP022 (Waixing-F) | [Report](CP022_REPORT.md) | [CSV](CP022_STARTUP_RETESTS.csv) |
| CP023 (local Dendy/MMC3 CHR RAM) | [Report](CP023_REPORT.md) | [CSV](CP023_STARTUP_RETESTS.csv) |
| CP024 (local Waixing-F identification) | [Report](CP024_REPORT.md) | [CSV](CP024_STARTUP_RETESTS.csv) |
| CP025 (local VS Namco 108) | [Report](CP025_REPORT.md) | [CSV](CP025_STARTUP_RETESTS.csv) |
| CP028 (local post-release investigation) | [Report](CP028_REPORT.md) | [CSV](CP028_STARTUP_RETESTS.csv) |
| CP029 (local NROM metadata) | [Report](CP029_REPORT.md) | [CSV](CP029_STARTUP_RETESTS.csv) |
| CP030 (local MMC5/CNROM verification) | [Report](CP030_REPORT.md) | [CSV](CP030_STARTUP_RETESTS.csv) · [interaction](CP030_INTERACTION.csv) |
| CP031 (local MMC1/A9711 verification) | [Report](CP031_REPORT.md) | [CSV](CP031_STARTUP_RETESTS.csv) · [metadata experiments](CP031_METADATA_EXPERIMENTS.csv) |
| CP032 (local MMC5 ETROM) | [Report](CP032_REPORT.md) | [CSV](CP032_STARTUP_RETESTS.csv) · [metadata trials](CP032_METADATA_EXPERIMENTS.csv) |
| CP033 (full collection reporting) | [Report](CP033_REPORT.md) | [Unified status](ROM_STATUS.csv) · [Unified unresolved](ROM_PROBLEMS.csv) |
| CP034 (inconclusive overdump comparison) | [Report](CP034_REPORT.md) | [Paired retests](CP034_PAIRED_STARTUP.csv) · [Integrity triage](CP034_INTEGRITY_TRIAGE.csv) |
| CP035 (extended and new overdump comparison) | [Report](CP035_REPORT.md) | [Paired retests](CP035_PAIRED_STARTUP.csv) · [New pair queue](CP035_NEW_PAIR_QUEUE.csv) |
| CP044 (v1.2.3 release preparation) | [Report](CP044_REPORT.md) | No ROM verdict changes; fresh release checks |
| CP043 (VS RGB metadata and paired graphics) | [Report](CP043_REPORT.md) | [Startup retests](CP043_STARTUP_RETESTS.csv) · [Payload audit](CP043_LOAD_PAYLOAD_AUDIT.csv) · [Regressions](CP043_REGRESSIONS.csv) |
| CP042 (Sunsoft-1 banking and paired graphics verification) | [Report](CP042_REPORT.md) | [Startup retests](CP042_STARTUP_RETESTS.csv) · [Loader payload audit](CP042_LOAD_PAYLOAD_AUDIT.csv) · [Regressions](CP042_REGRESSIONS.csv) |
| CP041 (paired graphics interaction and loader retests) | [Report](CP041_REPORT.md) | [Startup retests](CP041_STARTUP_RETESTS.csv) · [Load triage](CP041_LOAD_FAILURE_TRIAGE.csv) · [Regressions](CP041_REGRESSIONS.csv) |
| CP040 (Namco board metadata and cross-core diagnostics) | [Report](CP040_REPORT.md) | [Startup retests](CP040_STARTUP_RETESTS.csv) · [Load triage](CP040_LOAD_FAILURE_TRIAGE.csv) · [Regressions](CP040_REGRESSIONS.csv) |
| CP039 (VS VRC1 and graphics verification) | [Report](CP039_REPORT.md) | [Startup retests](CP039_STARTUP_RETESTS.csv) · [VS evidence](CP039_VS_VRC1_EVIDENCE.csv) · [Regressions](CP039_REGRESSIONS.csv) |
| CP038 (graphics/load failures) | [Report](CP038_REPORT.md) | [Startup retests](CP038_STARTUP_RETESTS.csv) · [Load triage](CP038_LOAD_FAILURE_TRIAGE.csv) · [Regressions](CP038_REGRESSIONS.csv) |
| CP037 (graphics/load failures) | [Report](CP037_REPORT.md) | [Startup retests](CP037_STARTUP_RETESTS.csv) · [Load triage](CP037_LOAD_FAILURE_TRIAGE.csv) · [Regressions](CP037_REGRESSIONS.csv) |
| CP036 (graphics/load failures) | [Report](CP036_REPORT.md) | [Startup retests](CP036_STARTUP_RETESTS.csv) · [Load triage](CP036_LOAD_FAILURE_TRIAGE.csv) · [Regressions](CP036_REGRESSIONS.csv) |

[CP009 diagnostic retests](CP009_DIAGNOSTIC_RETESTS.csv), [CP009 CHR payload comparisons](CP009_CHR_PAYLOAD_COMPARISONS.csv), [CP008 diagnostic retests](CP008_DIAGNOSTIC_RETESTS.csv) and [CP006 diagnostic retests](CP006_DIAGNOSTIC_RETESTS.csv) preserve the exact file hashes, observed outputs and unchanged verdicts. No game ROM, BIOS or raw commercial screenshots are included.

Additional evidence: [CP021 sibling comparisons](CP021_MMC3_SIBLING_COMPARISONS.csv), [CP022 experimental comparisons](CP022_EXPERIMENTAL_COMPARISONS.csv), [CP023 paired CHR controls](CP023_CHR_CONTROL_RESULTS.csv), [CP024 bank comparison](CP024_BANK_COMPARISON.csv), [CP025 control results](CP025_CONTROL_RESULTS.csv) and [CP025 regression results](CP025_REGRESSIONS.csv).

