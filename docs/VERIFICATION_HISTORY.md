# Verification history — v1.2.2.1

The following checkpoint reports and exact-hash retest CSVs document the cumulative release evidence. The historical development records describe each checkpoint at the time of testing. Original reports, full pending queues, raw probe logs and private storage locations remain in the maintainer’s private checkpoint archives. The current [complete register](COMPATIBILITY.md), [unresolved register](PROBLEM_ROMS.md) and [accuracy register](ACCURACY.md) supersede historical totals.

## Release baseline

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

[CP009 diagnostic retests](CP009_DIAGNOSTIC_RETESTS.csv), [CP009 CHR payload comparisons](CP009_CHR_PAYLOAD_COMPARISONS.csv), [CP008 diagnostic retests](CP008_DIAGNOSTIC_RETESTS.csv) and [CP006 diagnostic retests](CP006_DIAGNOSTIC_RETESTS.csv) preserve the exact file hashes, observed outputs and unchanged verdicts. No game ROM, BIOS or raw commercial screenshots are included.

Additional evidence: [CP021 sibling comparisons](CP021_MMC3_SIBLING_COMPARISONS.csv), [CP022 experimental comparisons](CP022_EXPERIMENTAL_COMPARISONS.csv), [CP023 paired CHR controls](CP023_CHR_CONTROL_RESULTS.csv), [CP024 bank comparison](CP024_BANK_COMPARISON.csv), [CP025 control results](CP025_CONTROL_RESULTS.csv) and [CP025 regression results](CP025_REGRESSIONS.csv).
