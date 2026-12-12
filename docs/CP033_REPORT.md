# CP033 — Full-collection compatibility register

Scope change requested by maintainer: every ROM counts, regardless of bad-dump or overdump filename labels. No source/emulator behavior change, new ROM execution, verdict promotion, or version change. CP032 checkpoint SHA-256 `f1f840179d06b95d28440fa18d634b1c66e5380af75c83f9cef852a77f192782` matched its Drive record; all 13 inner manifest files passed. Independently downloaded ROMDUMP_MANIFEST.csv (SHA-256 `777740db07f7aea5253b4db2b44f29f5cf63d772112bde8dfb0f52f4e66d9c9c`) matches all 10,788 CP032 inventory hashes and filenames exactly (10,783 ROMs and 5 non-ROM extras); no duplicates, missing entries, or filename mismatches. Mapper archive groups match.

| Status | ROMs | Share |
|---|---:|---:|
| PASS | 8,967 | 83.16% |
| GRAPHICS_FAIL | 223 | 2.07% |
| LOAD_FAIL | 276 | 2.56% |
| INCONCLUSIVE | 1,317 | 12.21% |
| BOOT_FAIL | 0 | 0.00% |
| CRASH | 0 | 0.00% |
| TIMEOUT | 0 | 0.00% |
| **Total** | **10,783** | **100.00%** |

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | INCONCLUSIVE | PASS share |
|---|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,484 | 47 | 18 | 304 | 93.70% |
| Bad dump only | 2,579 | 1,547 | 126 | 254 | 652 | 59.98% |
| Overdump only | 2,297 | 1,899 | 47 | 4 | 347 | 82.67% |
| Both labels | 54 | 37 | 3 | 0 | 14 | 68.52% |
| **All ROMs** | **10,783** | **8,967** | **223** | **276** | **1,317** | **83.16%** |

All 1,816 non-PASS entries are included in the unified problem worklist. 499 confirmed graphics/load failures and 1,317 inconclusive entries. Labels remain independent of actual compatibility. Historical unflagged-only result is retained for trend comparisons (5,484/5,853, 93.70%).

[Unified CSV](ROM_STATUS.csv) · [Worklist CSV](ROM_PROBLEMS.csv). CP032 147/147 AccuracyCoin and 60/60 ROM-free regression results are carried forward, not rerun. No code change warrants a rebuild; the CP032 Linux executable is preserved byte-for-byte in the updated documentation package. No full gameplay verification or new resweep. Future development should include labeled variants, prioritize hardware evidence, and keep all incomplete originals in the register.
