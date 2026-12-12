# CipherNES — v1.2.3 unified problem ROM worklist

The CP057 register retains all 1,286 non-PASS identities: **1,217 unresolved** (128 graphics failures, 200 load failures, 889 inconclusive) and **69 confirmed BAD_ROM** files. Confirmed broken originals remain counted in the full 10,783-ROM denominator but are not active emulator defects. [Sweep report](CP057_REPORT.md) · [Machine-readable worklist](ROM_PROBLEMS.csv) · [Full register](COMPATIBILITY.md).

## Active investigation notes

CP057: full inconclusive execution sweep complete; 1,083/1,083 original-hash executions recorded, 182 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP057_REPORT.md) · [startup evidence](CP057_SWEEP_STARTUP.csv) · [sweep queue](CP057_SWEEP_QUEUE.csv).

CP056: full inconclusive sweep in progress; 661/1,083 original-hash executions recorded, 12 newly visually verified startup passes. Unreviewed/ambiguous outcomes remain INCONCLUSIVE. No production changes. [Report](CP056_REPORT.md) · [startup evidence](CP056_SWEEP_STARTUP.csv) · [sweep queue](CP056_SWEEP_QUEUE.csv).

CP055: 67 inconclusive originals verified PASS (35 exact-image pairs and 32 direct visual startup retests); no production changes. [Report](CP055_REPORT.md) · [paired evidence](CP055_PAIRED_STARTUP.csv) · [direct evidence](CP055_DIRECT_STARTUP.csv).

CP054: 36 inconclusive MMC3 originals verified PASS with exact declared-image controls; 650 matching sampled frame pairs across 47 paired runs. No production changes. [Report](CP054_REPORT.md) · [startup evidence](CP054_PAIRED_STARTUP.csv) · [remaining pair queue](CP054_REMAINING_PAIR_QUEUE.csv).

CP053: 17 inconclusive MMC3 originals verified PASS with exact declared-image controls; 530 matching sampled frame pairs across 31 paired runs. No production changes. [Report](CP053_REPORT.md) · [startup evidence](CP053_PAIRED_STARTUP.csv) · [remaining pair queue](CP053_REMAINING_PAIR_QUEUE.csv).

CP052: 18 inconclusive MMC3 originals verified PASS with exact declared-image controls; 410 matching sampled frame pairs across 27 paired runs. No production changes. [Report](CP052_REPORT.md) · [startup evidence](CP052_PAIRED_STARTUP.csv) · [remaining pair queue](CP052_REMAINING_PAIR_QUEUE.csv).

CP051: 20 inconclusive MMC3 originals verified PASS with exact declared-image passing controls, 470 matching sampled frame pairs across 29 paired runs (600 or 1,800 NTSC frames). No production changes. [Report](CP051_REPORT.md) · [startup evidence](CP051_PAIRED_STARTUP.csv) · [remaining exact-image queue](CP051_REMAINING_PAIR_QUEUE.csv).

CP050: one exact interior CHR deletion confirmed (54 bytes, shifted accessed graphics data); both separate FDS IRQ diagnostics passed all 21 displayed cases using verified user-supplied BIOS. 9,145 PASS, 200 LOAD_FAIL, 69 BAD_ROM; no production code changes. [Report](CP050_REPORT.md) · [deletion audit](CP050_INTERNAL_DELETION_AUDIT.csv) · [FDS diagnostic evidence](CP050_FDS_IRQ_EVIDENCE.csv).

CP049: verified one FDS startup and initial gameplay using independently checksum-verified user-supplied firmware; two further exact-prefix runtime-backed BAD_ROM classifications. 9,145 PASS, 201 LOAD_FAIL, 68 BAD_ROM; no production code changes. [Report](CP049_REPORT.md) · [shortage audit](CP049_SHORTAGE_AUDIT.csv) · [FDS evidence](CP049_FDS_EVIDENCE.csv).

CP048: 15 additional confirmed missing-data originals; nine exact-header PRG candidates screened (six runtime traces) and 15 header-variant control traces. 66 cumulative BAD_ROM, 204 LOAD_FAIL; no production code changes or startup gains. [Report](CP048_REPORT.md) · [PRG audit](CP048_PRG_AUDIT.csv) · [header-variant audit](CP048_HEADER_VARIANT_AUDIT.csv).

CP047: 14 additional confirmed bank-aligned CHR truncations, 22 fresh original rejections and 600-frame control traces; nine longer control traces. Evidence includes loaded-byte equality, distinctive missing tile reads and uninstrumented framebuffer matches. 51 cumulative BAD_ROM, 219 remaining LOAD_FAIL. [Report](CP047_REPORT.md) · [audit](CP047_ALIGNED_CHR_AUDIT.csv) · [extended audit](CP047_EXTENDED_CHR_AUDIT.csv).

CP046: eight further confirmed truncated CHR tails; 73 exact 512-byte-short files freshly rejected. [Audit](CP046_TRAINER_TAIL_AUDIT.csv). CP046 priority at the time: remaining LOAD_FAIL first; preserve the graphics and inconclusive queues. CP045 examined all 270 previous load failures and confirmed 29 broken files. [Evidence](CP045_BAD_ROM_AUDIT.csv). Two exact SHA-256 VS metadata profiles are corrected, but both graphics verdicts remain unresolved. [CP043 report](CP043_REPORT.md) · [paired evidence](CP043_STARTUP_RETESTS.csv) · [45-case payload audit](CP043_LOAD_PAYLOAD_AUDIT.csv). CP042: corrected mapper 184 upper CHR bank selection and legacy state decoding; five verification-only graphics startup passes. All 39 repeated original/control probes match CP041 samples, including all seven loadable mapper 184 images. Thirty-six loader failures receive structural evidence, no loader verdict changes. [Report](CP042_REPORT.md) · [startup evidence](CP042_STARTUP_RETESTS.csv) · [payload audit](CP042_LOAD_PAYLOAD_AUDIT.csv). CP035 inconclusive queues remain intact.

CP041 prior priority: confirmed graphics and load failures. CP041: seven verification-only graphics startup passes from paired extended and input-sequence tests; all 270 loader failures retested and retained. No production core changes. Residual visual defects and unsuccessful trials are recorded. [Load triage](CP041_LOAD_FAILURE_TRIAGE.csv). CP035 inconclusive queues remain intact.

CP040 prior priority: confirmed graphics and load failures. CP040: 16 exact stored-image metadata repairs (all graphics failures), including 11 Namco 175/340 board declarations. Final originals reproduce all 240 trial framebuffer samples. 42 cross-core comparisons and 19 conversion traces add diagnostic evidence; no load or inconclusive changes. CP035 inconclusive queues remain intact. [Load triage](CP040_LOAD_FAILURE_TRIAGE.csv).

CP039 prior priority: confirmed graphics and load failures. 74 extended graphics probes; four original images now PASS. Namco-to-MMC3 trainer investigations and rejected CHR initialization trial documented. CP035 inconclusive queues remain intact. [Load triage](CP039_LOAD_FAILURE_TRIAGE.csv).

Local CP032: one MMC5 board metadata repair; four unflagged MMC5 archive problems remain. Confirmed CNROM and MMC1 graphics failures unchanged. [Report](CP032_REPORT.md).

Local CP031: all 40 primary MMC1 problems retested, 12 PASS gains including the exact mapper121 repair for Sonic 3D Blast 6. 28 unflagged MMC1 archive problems remain; all three graphics and four load failures remain. [Report](CP031_REPORT.md).

Local CP030: 16 primary originals retested plus eight controlled interaction executions (four passing controls); ten new startup passes. Title anomalies remain documented in [CP030 report](CP030_REPORT.md). Five unflagged MMC5 problems remained at CP030.

Local CP029: all 15 unresolved mapper-3 and mapper-64 originals retested; Motor promoted via exact NROM payload identity, 14 remain unresolved. Several malformed images have demonstrable truncation or program differences; no exclusions changed. [CP029 report](CP029_REPORT.md).

Local CP028 retested all 41 unresolved MMC3 entries; no new clean startup milestone established. Three Tenchi controls matched CP025. See [CP028 report](CP028_REPORT.md) and [startup evidence](CP028_STARTUP_RETESTS.csv).

Prior unflagged priority areas: 41 unresolved MMC3 archive entries, the first Tenchi variant’s post-Start corruption, and remaining startup failures and inconclusive results. See [verification history](VERIFICATION_HISTORY.md) for the evidence trail.

<details>
<summary>Historical investigation notes (CP001–CP025)</summary>

- CP025: Freedom Force (VS) reaches title, credits, score table and INSERT COIN with correct RGB PPU palette; 41 MMC3 archive problems remain. Coin/service/DIP inputs and gameplay are unverified. [Report](CP025_REPORT.md) · [evidence](CP025_STARTUP_RETESTS.csv).

- CP024: third Chinese Tenchi variant now passes title/registration using exact-image mapper 198 recognition; 42 MMC3 archive problems remain. First variant post-Start corruption remains. [Report](CP024_REPORT.md) · [evidence](CP024_STARTUP_RETESTS.csv).

- CP023: San Guo Zhi title/menu repaired via generic standard 8 KiB MMC3 CHR-RAM initialization; 43 MMC3 archive problems remain. Dendy timing implemented experimentally, but timing alone did not resolve the corruption. [Report](CP023_REPORT.md).

- CP022: two exact Tenchi Chinese originals reach title using mapper 198; 44 archive-group problems remain. One variant shows corruption after Start; third unrecognized variant remains inconclusive. [Report](CP022_REPORT.md) · [evidence](CP022_STARTUP_RETESTS.csv).

- CP021: all 46 primary MMC3 problem identities matched against OpenNES by headerless SHA-1, size and CRC32. 27 carry exact bad-dump/redump catalogue flags; these are not all proven physically corrupt. Separate [integrity register](CP021_MMC3_INTEGRITY.csv), [sibling comparisons](CP021_MMC3_SIBLING_COMPARISONS.csv) and [report](CP021_REPORT.md). No exclusions or startup changes.

- CP020: Capcom OST functional player startup PASS; Crystalis prototype CHR stuck bit confirmed, now GRAPHICS_FAIL (remains counted). 46 MMC3 unresolved. Two hacked fighting ROMs freeze with accurate frame IRQ; diagnostic inhibit only, no production hack. [Report](CP020_REPORT.md) · [evidence](CP020_STARTUP_RETESTS.csv) · [payload comparisons](CP020_PAYLOAD_COMPARISONS.csv).

- CP019: six MMC3 startup promotions, 47 remain unresolved. Freedom Force Namco108 arcade board investigation did not resolve graphics and candidate reverted. [Report](CP019_REPORT.md) · [evidence](CP019_STARTUP_RETESTS.csv).

- CP018: all 61 remaining primary MMC3 entries retested, eight startup promotions; 53 remain unresolved. [Report](CP018_REPORT.md) · [evidence](CP018_STARTUP_RETESTS.csv).
- CP017: 19 further MMC3 startup passes. [Report](CP017_REPORT.md) · [evidence](CP017_STARTUP_RETESTS.csv).

- CP016: 18 further MMC3 startup passes. [Report](CP016_REPORT.md) · [evidence](CP016_STARTUP_RETESTS.csv).

- CP015: Nine further MMC3 startup passes; 26 combined with CP014. Russian Kabuki still inconclusive. [Report](CP015_REPORT.md) · [evidence](CP015_STARTUP_RETESTS.csv).

- CP014: 17 additional MMC3 problem ROMs reach title screen or equivalent. No core changes. [Report](CP014_REPORT.md) · [evidence](CP014_STARTUP_RETESTS.csv).

- CP013: T9552 explicit mapper 4:5 address scrambling; King's Quest V and Kabuki US extended title/menu startup verified. [Report](CP013_REPORT.md) · [evidence](CP013_STARTUP_RETESTS.csv).

- CP012: all 119 primary NROM problem entries retested; three demo/test startup promotions, 116 unresolved retained. NROM NES 2.0 CHR RAM correction; 24 paired startup probes identical. [Report](CP012_REPORT.md) · [evidence](CP012_STARTUP_RETESTS.csv).

- CP011: SS88006 PRG RAM decode/protection and IRQ borrow timing; all 22 deferred MMC3 entries and four mapper18 entries verified. All 19 primary mapper18 images now have recorded startup passes. [Report](CP011_REPORT.md) · [evidence](CP011_STARTUP_RETESTS.csv).

- CP010: optional mapper34 NES 2.0 RAM and oversized BNROM PRG latch; 3-D WorldRunner conversion reaches title and initial gameplay, 14 Mega Man translation verification gains. [Report](CP010_REPORT.md) · [evidence](CP010_STARTUP_RETESTS.csv).

- CP009: Action 53 explicit RAM geometry correction; 14 new MMC3 startup milestones; all 15 previous primary MMC3 graphics failures reproduced on CP008; four candidate controls match prior samples. Eight exact conversion/reference CHR payloads are identical; no speculative mapper override. [Report](CP009_REPORT.md) · [evidence](CP009_STARTUP_RETESTS.csv).

- CP008: five startup promotions, all matched CP007 framebuffer samples. Four prior MMC3 conversion graphics failures reproduced. [Report](CP008_REPORT.md) · [evidence](CP008_STARTUP_RETESTS.csv).

- CP006: VS Top Gun now reaches its arcade title using UNROM/RC2C05-04 metadata; 19 primary startup promotions. Datach title screens do not certify barcode behavior. See [CP006 report](CP006_REPORT.md) and [evidence](CP006_STARTUP_RETESTS.csv).

- CP005: FFE6/8 writable PRG DRAM and state migration; nine FFE6 problem images show unchanged sampled startup output; 60 verified primary startup promotions via longer and repeated-input tests. See [CP005 report](CP005_REPORT.md) and [evidence](CP005_STARTUP_RETESTS.csv).

- CP004: VS Platoon alternate now reaches the clean arcade title using the documented Sunsoft-3 profile; 58 primary startup promotions overall. See [CP004 report](CP004_REPORT.md) and [evidence](CP004_STARTUP_RETESTS.csv).

- CP003: 93 exact-hash MMC1/MMC3 startup promotions, mostly longer-run verification; two board geometry corrections. See [CP003 report](CP003_REPORT.md) and [evidence](CP003_STARTUP_RETESTS.csv).

- CP002: three primary VS titles and one excluded variant now pass RGB startup. Tank Demo (Mapper 0 PAL) passes with explicit PAL; YY-SMB2 alternate now has graphics-failure evidence. See [CP002 report](CP002_REPORT.md) and [retest evidence](CP002_STARTUP_RETESTS.csv).

- MMC3 conversions reuse CHR registers across inversion modes; reference comparisons show comparable corruption in several images. No speculative global override.
- Mickey Mouse [a1] writes $4810 rather than the standard CNROM latch; Mississippi alternate has actual GxROM bus conflicts. Intended board identification remains unresolved.
- Chinese Fire Emblem Gaiden has zero selected CHR glyph patterns, reproduced in reference cores. Punch-Out ring/HUD artifacts and NEStress timing criteria remain open.
- VS Platoon alternate now passes startup; VS cabinet input/security and optional shared RAM remain incomplete. Namco 163 non-mutating inspection correction does not resolve its four commercial failures.
- PAL-qualified PASS entries and previously corrected title screens are no longer on this list; see the complete register.

</details>

## Priority by mapper archive (all ROMs)

Use known-good sibling comparisons, header/payload checks and hardware evidence to triage; a filename label alone never proves a file is corrupt.

| Group | Non-PASS | LOAD_FAIL | BAD_ROM | GRAPHICS_FAIL | INCONCLUSIVE |
|---|---:|---:|---:|---:|---:|
| M0004 | 306 | 52 | 30 | 28 | 196 |
| M0001 | 256 | 53 | 23 | 37 | 143 |
| M0000 | 213 | 7 | 1 | 24 | 181 |
| M0002 | 81 | 10 | 1 | 8 | 62 |
| M0003 | 40 | 7 | 4 | 7 | 22 |
| M0017 | 29 | 9 | 1 | 1 | 18 |
| M0006 | 25 | 12 | 0 | 2 | 11 |
| M0034 | 24 | 5 | 0 | 0 | 19 |
| M0066 | 24 | 0 | 0 | 3 | 21 |
| M0007 | 22 | 8 | 0 | 0 | 14 |
| M0015 | 20 | 4 | 1 | 0 | 15 |
| M0099 | 18 | 0 | 0 | 2 | 16 |
| M0016 | 17 | 1 | 0 | 1 | 15 |
| M0019 | 16 | 4 | 2 | 4 | 6 |
| M0005 | 15 | 2 | 2 | 0 | 11 |
| M0064 | 15 | 7 | 0 | 0 | 8 |
| M0065 | 15 | 0 | 0 | 1 | 14 |
| M0071 | 8 | 2 | 0 | 0 | 6 |
| M0011 | 7 | 1 | 0 | 0 | 6 |
| M0090 | 7 | 3 | 1 | 0 | 3 |
| M0151 | 7 | 0 | 0 | 0 | 7 |
| M0245 | 7 | 0 | 0 | 1 | 6 |
| M0010 | 6 | 1 | 0 | 1 | 4 |
| M0032 | 5 | 0 | 0 | 0 | 5 |
| M0068 | 5 | 0 | 0 | 0 | 5 |
| M0140 | 5 | 0 | 0 | 0 | 5 |
| M0228 | 5 | 1 | 0 | 0 | 4 |
| M0018 | 4 | 0 | 0 | 0 | 4 |
| M0021 | 4 | 0 | 0 | 0 | 4 |
| M0033 | 4 | 0 | 0 | 0 | 4 |
| M0082 | 4 | 0 | 0 | 0 | 4 |
| M0185 | 4 | 0 | 0 | 0 | 4 |
| M0188 | 4 | 0 | 0 | 0 | 4 |
| M0022 | 3 | 1 | 0 | 1 | 1 |
| M0080 | 3 | 0 | 0 | 0 | 3 |
| M0184 | 3 | 1 | 0 | 2 | 0 |
| M0008 | 2 | 0 | 0 | 0 | 2 |
| M0012 | 2 | 0 | 0 | 0 | 2 |
| M0070 | 2 | 1 | 0 | 0 | 1 |
| M0075 | 2 | 0 | 0 | 0 | 2 |
| M0078 | 2 | 0 | 0 | 0 | 2 |
| M0088 | 2 | 0 | 1 | 1 | 0 |
| M0091 | 2 | 1 | 1 | 0 | 0 |
| M0098 | 2 | 2 | 0 | 0 | 0 |
| M0189 | 2 | 0 | 0 | 0 | 2 |
| M0193 | 2 | 0 | 0 | 0 | 2 |
| M0232 | 2 | 0 | 0 | 0 | 2 |
| M0240 | 2 | 0 | 0 | 0 | 2 |
| M0249 | 2 | 0 | 0 | 0 | 2 |
| M0255 | 2 | 0 | 0 | 0 | 2 |
| M0009 | 1 | 0 | 0 | 0 | 1 |
| M0025 | 1 | 0 | 1 | 0 | 0 |
| M0051 | 1 | 0 | 0 | 0 | 1 |
| M0052 | 1 | 1 | 0 | 0 | 0 |
| M0057 | 1 | 0 | 0 | 0 | 1 |
| M0067 | 1 | 0 | 0 | 0 | 1 |
| M0074 | 1 | 0 | 0 | 0 | 1 |
| M0076 | 1 | 0 | 0 | 1 | 0 |
| M0079 | 1 | 1 | 0 | 0 | 0 |
| M0107 | 1 | 0 | 0 | 0 | 1 |
| M0113 | 1 | 0 | 0 | 0 | 1 |
| M0117 | 1 | 0 | 0 | 0 | 1 |
| M0120 | 1 | 0 | 0 | 0 | 1 |
| M0164 | 1 | 0 | 0 | 0 | 1 |
| M0166 | 1 | 0 | 0 | 0 | 1 |
| M0182 | 1 | 1 | 0 | 0 | 0 |
| M0187 | 1 | 0 | 0 | 0 | 1 |
| M0195 | 1 | 0 | 0 | 0 | 1 |
| M0210 | 1 | 0 | 0 | 0 | 1 |
| M0225 | 1 | 1 | 0 | 0 | 0 |
| M0227 | 1 | 0 | 0 | 1 | 0 |
| M0233 | 1 | 0 | 0 | 1 | 0 |
| M0241 | 1 | 0 | 0 | 0 | 1 |
| M0251 | 1 | 0 | 0 | 0 | 1 |
| M0252 | 1 | 0 | 0 | 1 | 0 |
| M0254 | 1 | 0 | 0 | 0 | 1 |
| SINVALID | 1 | 1 | 0 | 0 | 0 |

## GRAPHICS_FAIL (128)

| Stable ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000125 | Balloon Fight (JU) [b2].nes | Bad dump only | `cdc048d4a35f0fdb5be503ab6ad1a0575d16070d1839e94da41ae77acc4debf3` | GRAPHICS_FAIL |
| M0000-000286 | Championship Bowling (U) [o1].nes | Overdump only | `9821c9c7a6f2ec0f86772e7fe9e777a80709b348e56769210c373615dc84bd2b` | GRAPHICS_FAIL |
| M0000-000287 | Championship Bowling (U) [o2].nes | Overdump only | `370e6981a522335d98f2ae8de2f09843db2d258781d73315670b624cd17ec5f6` | GRAPHICS_FAIL |
| M0000-000293 | Cheetah Men II (U) [b1].nes | Bad dump only | `eb60e539dea3dc949eb09b181e100d20c811e1be11629b8d42c3954db9738a8a` | GRAPHICS_FAIL |
| M0000-000421 | Donkey Kong (JU) [b2].nes | Bad dump only | `fa7ea5df72ede3dc17be37082b55d555aa6f5b2c3dfcb80ca28282dc18215203` | GRAPHICS_FAIL |
| M0000-000458 | Door Door (J) [b5].nes | Bad dump only | `8f07087e537b1cbda419007a1ba43a8b53ad80f201a6e9ed4584de62aa4cad16` | GRAPHICS_FAIL |
| M0000-000480 | Duck Hunt (JUE) [h1][o1].nes | Overdump only | `da2255a8959ec67acb9879b35043f4298558288401031a6abe600313325f8c32` | GRAPHICS_FAIL |
| M0000-000637 | Ganbare Goemon 2 (J) [hM04][b4].nes | Bad dump only | `c752c6bcac75405a0c40600076f07082e65d40a927d6a19b4c96becc03dc1c15` | GRAPHICS_FAIL |
| M0000-000638 | Ganbare Goemon 2 (J) [hM04][b5].nes | Bad dump only | `1afa824db34630b8eef9302672ab183ce02468ce67abb7db2bdc943597a07911` | GRAPHICS_FAIL |
| M0000-000713 | Hydlide Special (J) [b2].nes | Bad dump only | `af6e6ce5ec04d8c11a0a3482cbab3160032e63c12cc7736865c61bd267deb81d` | GRAPHICS_FAIL |
| M0000-000714 | Hydlide Special (J) [b3].nes | Bad dump only | `6d1e7be731cdb1fcd41714ed3211c0dcb74466de97141bfb232ea51ef2024057` | GRAPHICS_FAIL |
| M0000-000718 | Hyper Mario (Final) (SMB1 Hack) [b1].nes | Bad dump only | `cd12a7a7d7561b496f8716f734674e0a5e0a7475bbf5df997d2bd520dbc751f3` | GRAPHICS_FAIL |
| M0000-000719 | Hyper Mario (Final) (SMB1 Hack) [b1][o1].nes | Both labels | `27c3e59128648c642c96f99d63d38085fdc54629a35e5572cd3d2ed032be04ff` | GRAPHICS_FAIL |
| M0000-000897 | M.U.S.C.L.E. (U) [b5].nes | Bad dump only | `720b974b2fafec29a2d5cd015764b14adbf1c25c99639e22073ee203b50d50fb` | GRAPHICS_FAIL |
| M0000-001022 | Mario Tank & Sub (SMB1 Hack).nes | No bad/overdump label | `6d0d5554b0d3a2f91d753c82866d59fba6c35c158874bb008e901a3c325a2e40` | GRAPHICS_FAIL |
| M0000-001128 | NEStress (PD).nes | No bad/overdump label | `36b3e71d427d61a10d30842b1de8ec09d9696faaf2e56641fce273a4821fbfe0` | GRAPHICS_FAIL |
| M0000-001177 | Othello (J) (FDS Hack).nes | No bad/overdump label | `24293bf81984dc8c9b501433b98ef359e5777b8b25754a834e0385a2474782b0` | GRAPHICS_FAIL |
| M0000-001423 | Soccer (J) (FDS Hack).nes | No bad/overdump label | `4ff11337f285ee61dba6879f1baa67994bd09c78daac0b4f758699dbd376e913` | GRAPHICS_FAIL |
| M0000-001551 | Super Grateful Dead Bros 2 (SMB1 Hack).nes | No bad/overdump label | `9cc559996779a429e91bb8f23c23fe0e60304e38f674ed0762f8b66b313267ee` | GRAPHICS_FAIL |
| M0000-001574 | Super Mario Bros 1.5 V1.0 (SMB1 Hack).nes | No bad/overdump label | `b4e7f71e59d08d0314515feb450b671a0e05512bf71f5745bbd264ba7f63d004` | GRAPHICS_FAIL |
| M0000-001597 | Super Mario Bros. (J) (FDS Hack).nes | No bad/overdump label | `66367a875bb31acbcef128ec68e5ce59936af71e68d748a9c21ff91b22d76798` | GRAPHICS_FAIL |
| M0000-001764 | Unknown Multi Cart 2 [p1].nes | No bad/overdump label | `60d7e1d092b9e4415b272cbeb6e045d7714fa123d140851b8be5cfe3a14eb9e3` | GRAPHICS_FAIL |
| M0000-001790 | Volleyball (J) (FDS Hack).nes | No bad/overdump label | `424fb23e64c96aff70e9fb3d7f27b8c6e023048ae25c07b43fc13800aca75c17` | GRAPHICS_FAIL |
| M0000-001851 | YY-SMB2 B1 Vx.xx (SMB1 Hack) [a1].nes | No bad/overdump label | `ee86b4a12169661f9163dc1973cc91c857ed036a08a8adf2c3ee7df8a565dc55` | GRAPHICS_FAIL |
| M0001-000104 | Adventures of Lolo (U) [bc].nes | Bad dump only | `cc68bdee48de748e65863dc4e7e117a394f0c1c95bb08bb33d646e53e7a8965f` | GRAPHICS_FAIL |

| M0001-000211 | Anticipation (U) [b6].nes | Bad dump only | `58b75ba55090cb5a208365ef12d9defaf9b9cc7e7402d6fe27093ce9125d0cac` | GRAPHICS_FAIL |
| M0001-000660 | Conflict (U) [b1].nes | Bad dump only | `0734dcf0046a9957b0c9f86f301fd0a231017a3627a29852cf8d1e2827795b47` | GRAPHICS_FAIL |
| M0001-000662 | Conflict (U) [b3].nes | Bad dump only | `0351876666fa20b23d6f08955ff922ab2104d4001757757adf115e32656a2b2f` | GRAPHICS_FAIL |
| M0001-000663 | Conflict (U) [o1].nes | Overdump only | `5ddca0d7a415c8d30a2321dd4b07102108783e57471d9c656b731f5d5b8af380` | GRAPHICS_FAIL |
| M0001-000671 | Cosmic Wars (J) [b1].nes | Bad dump only | `2749da4ed2db9383e090a4b9ea4fb46754a855bc1cd44c2a0e4959271891f748` | GRAPHICS_FAIL |
| M0001-000841 | Dr. Mario (JU) [b2].nes | Bad dump only | `03f113b8ae68fcad9f404691fd433f163474d7e3bf7911449d8713f4c8dfa5e4` | GRAPHICS_FAIL |
| M0001-000842 | Dr. Mario (JU) [b3].nes | Bad dump only | `dffb504f028b87158cefb91f4a44f6e4a37b936326cecaa0b9cb7954f8adb25c` | GRAPHICS_FAIL |
| M0001-000843 | Dr. Mario (JU) [b4].nes | Bad dump only | `bf9aa7c54ad2e69f95875576c3d844672e2db233492890c5667ffbe7bdd649cc` | GRAPHICS_FAIL |
| M0001-000857 | Dr. Mario (PC10) [b1].nes | Bad dump only | `1b21ac5eb7632baeeb8f3d5aa8668f870a4a8f0c2dc3b6c901cbe38ca26e8dcb` | GRAPHICS_FAIL |
| M0001-000963 | Dynowarz - Destruction of Spondylus (U) [b4].nes | Bad dump only | `0b343bb81197a4d93e1922b9154649ef6eb59e7277c25f4980e62a1c31d848b0` | GRAPHICS_FAIL |
| M0001-001548 | Legend of the Ghost Lion (U) [b1].nes | Bad dump only | `4b9b9171745cdccc314483a0399e397b0db3a8011da2fcdc5dcab267da9a179a` | GRAPHICS_FAIL |
| M0001-001549 | Legend of the Ghost Lion (U) [b2].nes | Bad dump only | `a333098ce45fe95843acb5c4818c84d1c15fc85032ac829859db31d2e5f264d6` | GRAPHICS_FAIL |
| M0001-001634 | Mechanized Attack (U) [b6].nes | Bad dump only | `1c79bca9b54071e7436e729b315c435f16f83d4162dff42b81db18dcbf41ef64` | GRAPHICS_FAIL |
| M0001-001971 | Predator (U) [b3].nes | Bad dump only | `91553c3983b636565daa63c618bf15854071661a06c0eac871553f9c467a8a2d` | GRAPHICS_FAIL |
| M0001-001976 | Predator - Schwarzenegger - Soon the Hunt Will Begin (Hack).nes | No bad/overdump label | `a33b7d7762ab8e411c34fdff36cd8ae962dc742780559af4e76606cbe5f2c9b5` | GRAPHICS_FAIL |
| M0001-002001 | R.C. Pro-Am (U) (PRG1) [b1].nes | Bad dump only | `c28c3d7ce5915fe9192b40f6f0de7a0bd65f74c34ae31eacbe71bebc97706d38` | GRAPHICS_FAIL |
| M0001-002009 | Racket Attack (U) [b1].nes | Bad dump only | `97e1e3676ccc8f57ce5caa74700e6f7ee130e71c64f5fbc55b66a5b5bdb2e915` | GRAPHICS_FAIL |
| M0001-002015 | Racket Attack (U) [b7].nes | Bad dump only | `50fd9a2f1f2cee8a44f025eccc3a9a8781732d49f053a523b155bddc9a171433` | GRAPHICS_FAIL |
| M0001-002042 | Return of Yoda (Zelda 2 Hack).nes | No bad/overdump label | `abe0bf1639272712bddffee99f75eda7eeb740cbf2a9e5cc6c784173e6520747` | GRAPHICS_FAIL |
| M0001-002129 | Satomi Hakkenden (J) [b1].nes | Bad dump only | `2557db9db23ca78772fa2b9f3796246c46d2ae625cd0b677fa95c025c9f11494` | GRAPHICS_FAIL |
| M0001-002130 | Satomi Hakkenden (J) [b2].nes | Bad dump only | `219901e7038283fb6a7c6645a8c06e384d25434c4faf2418eeaed2bab27fc8b3` | GRAPHICS_FAIL |
| M0001-002133 | Satomi Hakkenden (J) [b5].nes | Bad dump only | `1c5693f7884b0d0ae2b785845c41f6c38f000b7c50b1c974593c9e5271400adb` | GRAPHICS_FAIL |
| M0001-002193 | Simpsons 4 (Swamp Thing Hack).nes | No bad/overdump label | `ad028f786f5d8ec4a33e3f374e2775c6a1e2aebc63e7c09a6fff0edbfeed512e` | GRAPHICS_FAIL |
| M0001-002207 | Skate or Die 2 - The Search for Double Trouble (U) [b8].nes | Bad dump only | `af890f90c4a13491da3473e2891152a4a4a95775c3648188f1f78da9cc715c70` | GRAPHICS_FAIL |
| M0001-002208 | Skate or Die 2 - The Search for Double Trouble (U) [b9].nes | Bad dump only | `dd7cc60edefedc546af8dc59b8f69374792163da218569432925ad123f9840f9` | GRAPHICS_FAIL |
| M0001-002210 | Skate or Die 2 - The Search for Double Trouble (U) [bb].nes | Bad dump only | `ac740375e68f8f82ede31b6ea90d21f8aba2da339df68d1e0207a919d2aff207` | GRAPHICS_FAIL |
| M0001-002211 | Skate or Die 2 - The Search for Double Trouble (U) [bc].nes | Bad dump only | `e100c30882a36cd066d6d251dc59c7f976409d7a1385cce3fc6a1b9b062a3251` | GRAPHICS_FAIL |
| M0001-002226 | Sky Kid (U) [b4].nes | Bad dump only | `26b0dda41efd47dc639ef896fef6644410275b1ea0e3f368fb89d2bd496dfede` | GRAPHICS_FAIL |
| M0001-002259 | Snoopy's Silly Sports Spectacular (U) [b6].nes | Bad dump only | `073f6a306151a7b6d48fdaa8488f78627fe1502c90f578ad769a2bb3a4813ed5` | GRAPHICS_FAIL |
| M0001-002312 | Street Cop (U) [b2].nes | Bad dump only | `c926f538ff3bd9ee30a57a13ddcedba780a111fda762f38afc0b580730606205` | GRAPHICS_FAIL |
| M0001-002345 | Super Jeopardy! (U) [b2].nes | Bad dump only | `3617e8ce19b4e2d3ae10bc9115483a1db99491e5c6c7ec51a0bd833752c30add` | GRAPHICS_FAIL |
| M0001-002364 | Super Xevious (VS) [b1].nes | Bad dump only | `2ee921b48e1899eed716e8e1a1365ba62c5164d3889b8c5e00034afd9cad7c2a` | GRAPHICS_FAIL |
| M0001-002365 | Super Xevious (VS) [b2].nes | Bad dump only | `2580fe4401b74aca58fdb55a36697c99d062dc688e039d3010359b9368f77066` | GRAPHICS_FAIL |
| M0001-002560 | Tsuppari Oozumou (J) [b3].nes | Bad dump only | `47f29254330a5e4342458aceedcaffa27a125a1a05ab69360534a5aacc1bffae` | GRAPHICS_FAIL |
| M0001-002598 | Vegas Connection - Casino Kara Ai wo Komete (J) [b2].nes | Bad dump only | `fd6d206e21481b82dabcb540b958cd73c6ae178bab468ec534f16078f7ddb816` | GRAPHICS_FAIL |
| M0001-002599 | Vegas Connection - Casino Kara Ai wo Komete (J) [b3].nes | Bad dump only | `a45efd60ceec62e2fc8590903a87aea64d556d0c8b6715b88af7317664bcda91` | GRAPHICS_FAIL |
| M0002-000007 | 1943 - The Battle of Midway (U) [b1].nes | Bad dump only | `96cbbd50b15da7e9bf9f57bb8428df02b1c316b05cfbf6d27629ee767d379435` | GRAPHICS_FAIL |
| M0002-000011 | 1943 - The Battle of Midway (U) [b5].nes | Bad dump only | `7e4efd7797dc0938c3231c19971fbcbaea9d587b77531ff2c0a653e048889007` | GRAPHICS_FAIL |
| M0002-000144 | Cadillac (J) [hM02][b1].nes | Bad dump only | `c6a2f1bbb242eb3ba1e84f7f66baf9bd374de919bcb21091b8253dc9812e0cab` | GRAPHICS_FAIL |
| M0002-000598 | Lipple Island (J) [hM02].nes | No bad/overdump label | `e2822862d7cb19a43f2c70287483dcba36d65d3f8effd0de783cf054967d7025` | GRAPHICS_FAIL |
| M0002-000599 | Lipple Island (J) [hM02][b1].nes | Bad dump only | `11612fe520b8db7e982ff84368c87daa148e26c7807084882a200de883415881` | GRAPHICS_FAIL |
| M0002-000648 | Mega Girl V1.0 by Clomax Dominion (Hack) [b1].nes | Bad dump only | `eef147baff3583497ef4cadf75c66a9575ce788603ee22e0ac854dd3fa609654` | GRAPHICS_FAIL |
| M0002-000818 | Rockman (J) [b4].nes | Bad dump only | `3fa8947b2c1b1453a3ff559b6f4955ddb074c2bc2deccf7a47a936e80cb751fc` | GRAPHICS_FAIL |
| M0002-000857 | Salamander (J) [b2].nes | Bad dump only | `f9490cc2bd636c88878552ed4712dae4206e882c423a815abe1349221b63e1a2` | GRAPHICS_FAIL |
| M0003-000052 | Back to the Future (U) [b1].nes | Bad dump only | `243f6a61d02e7ed16540f83071d7ce663922048d55400600c6029f7501036113` | GRAPHICS_FAIL |
| M0003-000054 | Back to the Future (U) [b3].nes | Bad dump only | `0b6cf2e588bc256d7608eb0fa624012bfa1b4d4a4a7191f5cd337d0fb0170f44` | GRAPHICS_FAIL |
| M0003-000297 | Hottaaman no Chitei Tanken (J) [b1].nes | Bad dump only | `cf6c694e8e6af5809761bc482f20d5705539c68d83093399f45fe9039dc6edf4` | GRAPHICS_FAIL |
| M0003-000420 | Mickey Mouse (J) [a1].nes | No bad/overdump label | `e19760b325cd45dcad55236571ac86707ac783007d7ea75bb99e7592150608f8` | GRAPHICS_FAIL |
| M0003-000569 | Smash Ping Pong (J) (FDS Hack).nes | No bad/overdump label | `7f307a53d5704ae3e5291cf665b041767e2f26ef5b325377499ba79f08311254` | GRAPHICS_FAIL |
| M0003-000621 | Super Chinese (J) [hM03][b1].nes | Bad dump only | `89967d4911c397f0f6f657333997eac9fcf9f4dba37619d234e8e04efbc47164` | GRAPHICS_FAIL |
| M0003-000692 | Transformers - Comvoy no Nazo (J) [b1].nes | Bad dump only | `d48859552e10f4f0b9b4c0fef92ec6ca56dd8c3d3eac138ddfe135df9e826c4f` | GRAPHICS_FAIL |
| M0004-000107 | Bakushou!! Jinsei Gekijou 3 (J) [p1][hM04].nes | No bad/overdump label | `95155e10e8de8f80b5df0dd57fbb8b09c969ddc12753762935705989c024399d` | GRAPHICS_FAIL |
| M0004-000108 | Bakushou!! Jinsei Gekijou 3 (J) [p1][hM04][b1].nes | Bad dump only | `b40119da80cd87179e7c481555ee4f0d97e7f5c081201c734b2496541ed6c72d` | GRAPHICS_FAIL |
| M0004-000110 | Bakushou!! Jinsei Gekijou 3 (J) [p1][hM04][b3].nes | Bad dump only | `40af5df2df5b17716c5c917620711f295aa65212a5db359084460894f72cc6f0` | GRAPHICS_FAIL |
| M0004-000244 | Bugs Bunny Birthday Blowout, The (U) [b2].nes | Bad dump only | `af007ba8da409929c43041881c6adee802db96fd34c10b15e7609305bee0dff0` | GRAPHICS_FAIL |
| M0004-000297 | Chibi Maruko-Chan - Uki Uki Shopping (J) [hM04].nes | No bad/overdump label | `b7aceb597a65e5f4acab3d275e664ef4fe5d36565c8fc12be74a9ed9c2c54a7e` | GRAPHICS_FAIL |
| M0004-000299 | Chibi Maruko-Chan - Uki Uki Shopping (J) [hM04][b2].nes | Bad dump only | `2ad8e8ae40cc892082661b58573cdd0726999fba03c8550dde9e0305e277a2b5` | GRAPHICS_FAIL |
| M0004-000300 | Chibi Maruko-Chan - Uki Uki Shopping (J) [hM04][b3].nes | Bad dump only | `c162937f2c4ddb017eb9a689b8512dfc1ab42ce926b18e0e28e68d95505d502d` | GRAPHICS_FAIL |
| M0004-000352 | Crystalis (U) (Prototype).nes | No bad/overdump label | `213b6f47e8efde38064f4ecb98e0892874b24f89c36751d6d8cbe2695f4a19e0` | GRAPHICS_FAIL |
| M0004-000392 | Deja Vu (SW) [b1].nes | Bad dump only | `8ce5471cd73595ed263dced5cee42a85caaed7086dbf0ddb2ec5e23cf0bb3822` | GRAPHICS_FAIL |
| M0004-000507 | Erika to Satoru no Yume Bouken (J) [hM04].nes | No bad/overdump label | `c4324ad1922349eaa29d4c407ff66221dc6f7851592b5f35fb6a2d60e56edf98` | GRAPHICS_FAIL |
| M0004-000542 | Famista '91 (J) [hM04].nes | No bad/overdump label | `f3965547083a2e6514e4217f1ba1c12956f0243cb9953ee3a7bf4ae93fd92f1a` | GRAPHICS_FAIL |
| M0004-000543 | Famista '92 (J) [hM04].nes | No bad/overdump label | `a9a99328a872953c6936f0cfae000dc73a07688659b9a73634179546783678e2` | GRAPHICS_FAIL |
| M0004-000544 | Famista '93 (J) [hM04].nes | No bad/overdump label | `a8a81b2da7f9b752e08e7596c9e19b213860122d2f7346b1fe10ad942ed8d056` | GRAPHICS_FAIL |
| M0004-000546 | Famista '94 (J) [hM04].nes | No bad/overdump label | `407683653970345673d134a76e1ec8dc77fd1526e6b0578587c3548d2de86086` | GRAPHICS_FAIL |
| M0004-000548 | Famista '94 (J) [hM04][t1].nes | No bad/overdump label | `5014735e8daec18263232a209dafdf70d68b5f5eece28a9d32b8dc720c33b189` | GRAPHICS_FAIL |
| M0004-000570 | Final Fantasy III (J) [T+Por1.0_Hexagon][b1].nes | Bad dump only | `14f50301d8d1676aa564d8ff1feb59cfd261c6566b7b8511ec82bee4cdfe78f1` | GRAPHICS_FAIL |
| M0004-000711 | Gorilla Man, The (J) [b1].nes | Bad dump only | `2ce4551bd6f4a9ba1478ad0844cca15da25f73c99dd941d5771fbf9f0bdb0651` | GRAPHICS_FAIL |
| M0004-000965 | King Kong 2 - Ikari no Megaton Punch (J) [hM04].nes | No bad/overdump label | `ffed7374f528b2797f9a5db1af9c08c0a2b746e932d3bb98454392fd6b8362da` | GRAPHICS_FAIL |
| M0004-000966 | King Kong 2 - Ikari no Megaton Punch (J) [hM04][b1].nes | Bad dump only | `53dc00344f63c2afbba6e97dea53a17d364ebcf34be91b8ca746501934f53838` | GRAPHICS_FAIL |
| M0004-001141 | Mario Family 10-in-1 [p1].nes | No bad/overdump label | `e2be32b26d306e1e8f72e87b7b66e3108cfe1a53a05c12a4531a05ed7bfc0ee0` | GRAPHICS_FAIL |
| M0004-001292 | Minelvaton Saga (J) [hM04].nes | No bad/overdump label | `b19f383c3720548a847a5bd82b6704fea29708a0f2248f85ad79a60cd5b66fcb` | GRAPHICS_FAIL |
| M0004-001513 | Power Blade (U) [b3].nes | Bad dump only | `eff6a4f0e1d1c76d8b332d4634bcaab2780fcc223a22c025fa0e57f86c3f59ed` | GRAPHICS_FAIL |
| M0004-001862 | Star Wars (J) (Namco) [hM04].nes | No bad/overdump label | `5f3e67e71783d1de4b9270c3807a1d5be2708ad6ddec3b089f1b6e90a778ea6d` | GRAPHICS_FAIL |
| M0004-002184 | Tecmo NBA Basketball (U) [b2].nes | Bad dump only | `20f99fce8e087c09f3760d9ff74f4ce7a27ef35c0e7798664cdfd5e85755fd30` | GRAPHICS_FAIL |
| M0004-002185 | Tecmo NBA Basketball (U) [b3].nes | Bad dump only | `87799d2acab765d6625e8d3e16d25c2a13d33aaf5bfb2fdb8cf16f13f03d19ab` | GRAPHICS_FAIL |
| M0004-002345 | Tiny Toon Adventures (U) [h1].nes | No bad/overdump label | `69ac604bb670605dba8d3b098a3c7ab0c9c1eb39f138fb8f8386af8e04462cdc` | GRAPHICS_FAIL |
| M0004-002387 | Top Striker (J) [hM04].nes | No bad/overdump label | `4b20c4c61924f68ef04d9655f759884a1ef22c578f552984f9195c721c65faca` | GRAPHICS_FAIL |
| M0004-002594 | Zombie Nation (U) [b3].nes | Bad dump only | `675f3b0845ef28e1d9696db9297eb77b19bd0b1fa03c2a068b9b8f8d784ca752` | GRAPHICS_FAIL |
| M0006-000022 | Dragon Ball - Dai Maou Fukkatsu (J) [hFFE].nes | No bad/overdump label | `1ff428fc194ce43d5a94f8476a019325b9dc7fadc9893334d26f2d716375579f` | GRAPHICS_FAIL |
| M0006-000037 | Garfield - A Week of Garfield (J) [h2].nes | No bad/overdump label | `07435474d824019f9aa90a28c8b561316cb6f80d3712b75c2e0eae16deceb1ba` | GRAPHICS_FAIL |
| M0010-000003 | Famicom Wars (J) [b1].nes | Bad dump only | `53d1fe44b282a78c71b3d62c0e27fbe14cc0c9aff3f79bcfe6ead08ec155b68f` | GRAPHICS_FAIL |
| M0016-000004 | Chess v0.0 by Matrixz (PD).nes | No bad/overdump label | `716f4ed5ffdb48621c06b64c4c5f0bdf6ac3ec2a93282d05f015ab3cebfbbe44` | GRAPHICS_FAIL |
| M0017-000042 | Satomi Hakkenden (J) [hM17].nes | No bad/overdump label | `ee053829de18100456175968967d68878a9c974a536b049f87fdb0a7ffdd96df` | GRAPHICS_FAIL |
| M0019-000021 | Erika to Satoru no Yume Bouken (J) [h1].nes | No bad/overdump label | `49501516b1500cc10d02bc1a7457dba18731a221ad167253905b1d8000c91bbf` | GRAPHICS_FAIL |
| M0019-000022 | Erika to Satoru no Yume Bouken (J) [h1][o1].nes | Overdump only | `920f45136a1474750a043f15b12defa68c409cd457ceeafd06d999ae4972f439` | GRAPHICS_FAIL |
| M0019-000037 | Heisei Tensai Bakabon (J) [b1].nes | Bad dump only | `0af80aacb7841f03538436cbaf6d14b41752d699463e9b6f0faf87b01ee74eb4` | GRAPHICS_FAIL |
| M0019-000087 | Wagyan Land 2 (J) [b1].nes | Bad dump only | `2e855b5477c060f8fcb5ea0c7392215b062ce7af2ad7bdceef23fa2cc9b0194b` | GRAPHICS_FAIL |
| M0022-000006 | TwinBee 3 - Poko Poko Dai Maou (J) [T+Eng1.02_Demiforce][b2].nes | Bad dump only | `562e84d73626c8ccc6dde56947b51e3b4deb7f5b6ef80de76406c1dbef5940af` | GRAPHICS_FAIL |
| M0065-000016 | Nazi Dr. Mario (Dr. Mario Hack) [o1].nes | Overdump only | `bc32c74871a18f3f8a883158c4aa57ab06331f7099eef0f20239fc211d6b1246` | GRAPHICS_FAIL |
| M0066-000015 | Dragon Ball - Shen Long no Nazo (J) [T+Eng].nes | No bad/overdump label | `b9d2d9fe1907097654d49b48edc57f08107ab72f5c63c5418afa0b762f3de34c` | GRAPHICS_FAIL |
| M0066-000037 | Mississippi Satsujin Jiken (J) [a1].nes | No bad/overdump label | `160ffc1b287b1530849651ca2b8ce5eaef05cc086c9c5314aab5667ab147fd37` | GRAPHICS_FAIL |
| M0066-000038 | Mississippi Satsujin Jiken (J) [a1][o1].nes | Overdump only | `f441c4b254a6f9120d31e49a863ce234f15e49fc2537dea8aee33161c7a662ad` | GRAPHICS_FAIL |
| M0076-000002 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b3].nes | Bad dump only | `84f83f817ff24d229f8da25677796d0ab8296b7f90e6e4be30cd44d03b3fbc8b` | GRAPHICS_FAIL |
| M0088-000001 | Devil Man (J) [b1].nes | Bad dump only | `9439e85f638fb5f8b206c3b6f79ef65d538052e4622d714dd681150667af4e43` | GRAPHICS_FAIL |
| M0099-000031 | Super Skater (VS).nes | No bad/overdump label | `e89d2a745beab1979e89ff0e47b38530c17cb4810efd6858850661d2280ddcc2` | GRAPHICS_FAIL |
| M0099-000040 | VS Super Mario Bros. (VS) [b2].nes | Bad dump only | `b020f7f8c31d8292bb9b5279f53ccbe8b0f4a80709128326b3f91f62f74387cb` | GRAPHICS_FAIL |
| M0184-000001 | Atlantis no Nazo (J) [b1].nes | Bad dump only | `bd64d6e976bbea8388b5874cf10c9dbb42e3e9c9015737fb6d3cecd0efc2c647` | GRAPHICS_FAIL |
| M0184-000006 | Wing of Madoola, The (J) [b1].nes | Bad dump only | `b66788e7bd54cd2d8e54001f05748e6ea68522decac9fbf31ce33889f05b91fa` | GRAPHICS_FAIL |
| M0227-000002 | Unknown Multi Cart 3 [p1].nes | No bad/overdump label | `7a3b7469056972c01ba36ef4bd9fc817a65e3a7bafd56c6e6535d6d7497f13c7` | GRAPHICS_FAIL |
| M0233-000002 | Unknown Multi Cart 1 [p1].nes | No bad/overdump label | `87f5111d08640ab2aa4b59a04b733ad2579208e65cd9f34fe5c9f82156729a83` | GRAPHICS_FAIL |
| M0245-000006 | Dragon Quest II (J) [h2].nes | No bad/overdump label | `d8b136b05d1a997cb16f4a08f46a08e5a25c7382a365b5baadee59902bba9290` | GRAPHICS_FAIL |
| M0252-000001 | San Guo Zhi (As) [b1].nes | Bad dump only | `d31f8871c458a15a5428967bb7950baeaed9f8f222a312d83ecb7ae9e0e97640` | GRAPHICS_FAIL |

## LOAD_FAIL (200)

| Stable ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000431 | Donkey Kong 3 (JUE) [b4].nes | Bad dump only | `cd829844603c3a934c83b84d31f55fe9460b47a382484355491754442322cd1b` | LOAD_FAIL |
| M0000-000811 | Kinnikuman - Muscle Tag Match (J) [b5].nes | Bad dump only | `b954efed3b78e0b5f4180908d4bca628d616fa76c6029c01926435abe053e685` | LOAD_FAIL |
| M0000-000962 | Mario 2001 (SMB1 Hack).nes | No bad/overdump label | `f87e97ef2f0a19a070163ac51ef370db10986f1c92c2d8c5c6fe989d740bd99f` | LOAD_FAIL |
| M0000-001015 | Mario Open Golf (J) [b1].nes | Bad dump only | `fdc75c05d035df82a961f967459db4880176916415b384a55b67dbce93dbc6e2` | LOAD_FAIL |
| M0000-001271 | Popeye (JU) (PRG0) [b2].nes | Bad dump only | `940758a20d3f8ac8c058f86702c16710c532a09ae2abab3ad18f0528f19ed6cd` | LOAD_FAIL |
| M0000-001313 | Raid on Bungeling Bay (J) [b1].nes | Bad dump only | `ea6bb97d9b211af0b9dc6b7678db6f8d1d5302627cc761099c7b14f70b109984` | LOAD_FAIL |
| M0000-001753 | Track & Field (U) [b2].nes | Bad dump only | `b91f8021074eaca5c4f98daba9e8ae5542f5af9ea5e18e8f91221a52de65d8dc` | LOAD_FAIL |
| M0001-000008 | 24-in-1 [p1][a4].nes | No bad/overdump label | `1ccfd958285e632de8458294f20fad63020f4f376e888d451f9a52f483810fed` | LOAD_FAIL |
| M0001-000012 | 52 Games [p1][b2].nes | Bad dump only | `6f6d3836816c24bde1bc44e9f0c47b5149578ea9a5c795eded28f8fd89310391` | LOAD_FAIL |
| M0001-000181 | All-Pro Basketball (U) [ba].nes | Bad dump only | `016cccf7247044321ce7704eefb597e97c5ed90d9de5dde01999dc5c7c75e718` | LOAD_FAIL |
| M0001-000226 | Attack of the Killer Tomatoes (U) [b1].nes | Bad dump only | `ba6505c5c65cf78a8d07819695d5a518fd2d01a2a897992694c971cba6bbccd7` | LOAD_FAIL |
| M0001-000227 | Attack of the Killer Tomatoes (U) [b2].nes | Bad dump only | `db1d6a4df6c4b500a682d9b3e1a99ed6767ab1d9a4791b12076170b1a9c25bb1` | LOAD_FAIL |
| M0001-000422 | Boulder Dash (U) [b7].nes | Bad dump only | `d32217aa6de1840d36d2590921bc9dbb2ac41dcad9e0e9f5122e443610cfdc6b` | LOAD_FAIL |
| M0001-000506 | Captain Tsubasa (J) [b2].nes | Bad dump only | `721b4c8e1eaa3ec0764621f32d4070735494db9b86087c0526245bbcda8d2fa8` | LOAD_FAIL |
| M0001-000538 | Castlevania II - Simon's Quest (U) [b7].nes | Bad dump only | `f3cb703728d66732a2993cedc93b1dd25cef868d6ec8c0fb29556939c9e40f86` | LOAD_FAIL |
| M0001-000561 | Caveman Games (U) [b2].nes | Bad dump only | `9631fa2235654fc13c38576710ac304d7369cd2284de6ae36fc0f8368aa2b025` | LOAD_FAIL |
| M0001-000580 | Chiisana Obake - Acchi Socchi Kocchi (J) [b2].nes | Bad dump only | `44d76ef54fe6624c04e4b807228a8f8479bcbc7b5cc162685c111240d9a22d50` | LOAD_FAIL |
| M0001-000597 | Chip 'n Dale Rescue Rangers (U) [b3].nes | Bad dump only | `a86320b7c9d26dc01dfe9d54aea6962a8f85072c29c493e8258ad43b931f69dc` | LOAD_FAIL |
| M0001-000922 | Dragon Warrior IV (U) [o2].nes | Overdump only | `cb35c3022bf07665c54e1d81d4759020c381529d0ebba4cd72ed64b1a3534ace` | LOAD_FAIL |
| M0001-000950 | Dungeon Magic - Sword of the Elements (U) [b1].nes | Bad dump only | `634c564d13093827b807ddc5bbf83ca12377f771e9d0176a2a01a011a279921f` | LOAD_FAIL |
| M0001-000962 | Dynowarz - Destruction of Spondylus (U) [b3].nes | Bad dump only | `0a9ae832bc249c854ba11c8d5f3c8b34ae92dfe6aded1aff6d2c614ddff14109` | LOAD_FAIL |
| M0001-001203 | Godzilla 2 - War of the Monsters (U) [b4].nes | Bad dump only | `ac8d8998854d3569190bf37cb84173f25786ccb2908fe77ba955d1bbab769cf9` | LOAD_FAIL |
| M0001-001212 | Golf '92, The (J) [b1].nes | Bad dump only | `b588d858cfe0d52659a2a2007438abcc3037776adeba7c66ac01129faaf2256e` | LOAD_FAIL |
| M0001-001229 | Golgo 13 - Top Secret Episode (U) [b3].nes | Bad dump only | `086a7eb9d8c984f77bd55a8eaae8ec287124bbfe051676b8ddfd72bb116e5fef` | LOAD_FAIL |
| M0001-001230 | Golgo 13 - Top Secret Episode (U) [b4].nes | Bad dump only | `376679653abe6ad4234e441081b4c034c7ffdc08ed11c19e2b814007ea74e014` | LOAD_FAIL |
| M0001-001277 | Heavy Shreddin' (U) [b3].nes | Bad dump only | `dfd0631f86a9b75bf91f15938c4b9957ec4ec9d436ec51ca487f94dbe4d49457` | LOAD_FAIL |
| M0001-001380 | Igo Shinan '92 (J) [b3].nes | Bad dump only | `61c0590cba8dd829bd9df1d7cf11e750d232149e72daaa61d93a338aa2429be1` | LOAD_FAIL |
| M0001-001536 | Legend of Zelda, The (U) (PRG0) [b5].nes | Bad dump only | `f6c7a7ded43517e0a883df234af2524a6205bad6f434ffa16305147b15a4e518` | LOAD_FAIL |
| M0001-001559 | Lethal Weapon (U) [b1].nes | Bad dump only | `0fe97202221946841901c36b950bf94cb9163ebaebd0a6778c21b600cb45f687` | LOAD_FAIL |
| M0001-001566 | Little League Baseball - Championship Series (U) [b3].nes | Bad dump only | `f482ecb47a0842b2ff3a448778c2991dbea80a15c60fd99116b03ffa30281ca0` | LOAD_FAIL |
| M0001-001567 | Little League Baseball - Championship Series (U) [b4].nes | Bad dump only | `3c2b589bf7828c2301a1363b451cd341861676af4ba84066c8c3dbef2a12270b` | LOAD_FAIL |
| M0001-001585 | Magic Johnson's Fast Break (U) [b4].nes | Bad dump only | `8a1041666663a9dd3dcf835ff3cc16f835824d35f54331faaa4144766e5c7f14` | LOAD_FAIL |
| M0001-001589 | Magic of Scheherazade, The (U) [b2].nes | Bad dump only | `248ee84b93afcdbd9ea538c77bab5e02a01c0edd987d95adc22070fd67c0669d` | LOAD_FAIL |
| M0001-001630 | Mechanized Attack (U) [b2].nes | Bad dump only | `ddfcecde1c5ea24a74d42e9966f46a737fb0f71ed5109b93edddd3d76b116c94` | LOAD_FAIL |
| M0001-001633 | Mechanized Attack (U) [b5].nes | Bad dump only | `7201b7bc9041b6ea2ad34dcd31b9c8e8c07319cec1eff7a4fb17d1cd1891016b` | LOAD_FAIL |
| M0001-001651 | Mega Man 2 (U) [T-Ger][a2].nes | No bad/overdump label | `023b7395ef9f0e429238b82360d0f4952ad17ac65e50362e1e611442ff9cdd04` | LOAD_FAIL |
| M0001-001662 | Mega Man Plus V1.0 by Clomax Dominion (Mega Man Hack).nes | No bad/overdump label | `1a5db7a07dcbd4a0c972114669edce1f00f98fc58f24d9ebf97d164dcc4469d8` | LOAD_FAIL |
| M0001-001879 | Operation Wolf (U) [b1].nes | Bad dump only | `8109263f48f8d712e82b4c965efc24de2d19ed326ed85d94b119baaab971efbc` | LOAD_FAIL |
| M0001-001882 | Operation Wolf (U) [b4].nes | Bad dump only | `f3921361165f9411b13c0a747394a46c0ee567bfd6e3ef1df4084bc2018e0b2b` | LOAD_FAIL |
| M0001-001927 | Peter Pan & The Pirates (U) [b2].nes | Bad dump only | `bade2066fd439c8b9fa52107f3ace7f0bcd8c7727d4fa98672bc4137c56375b7` | LOAD_FAIL |
| M0001-001952 | Pirates! (U) [b3].nes | Bad dump only | `4f6330a08a64604012da75c8ddf63127411b2a538096c2292d8f35c2a2ab3e07` | LOAD_FAIL |
| M0001-001965 | Predator (J) [b1].nes | Bad dump only | `b73baa8799dff029dc213da205dbcb7808e06b2b1bb5242a9a0b43f8c524bd40` | LOAD_FAIL |
| M0001-001966 | Predator (J) [b2].nes | Bad dump only | `0d9a39819052bdabc09d5473fb6c71e3e4f9fc46e3093eeaec96eb8c576247bc` | LOAD_FAIL |
| M0001-001981 | Princess Tomato in Salad Kingdom (U) [b1].nes | Bad dump only | `8949f61f3e7c421760f9e065536d995589732f638710c26deb4c4274ebf5311b` | LOAD_FAIL |
| M0001-001982 | Princess Tomato in Salad Kingdom (U) [b2].nes | Bad dump only | `c7dcc8e3c9f2e5a216809dbb7a4374cb5fd05e2171179fdb78dba70e13ba46ff` | LOAD_FAIL |
| M0001-001985 | Pro Wrestling (U) (PRG0) [b1].nes | Bad dump only | `0f207422d62a7571c3ae2a40fa2346eda3442d1c04dc8c19a495a7ed6f551f77` | LOAD_FAIL |
| M0001-002045 | RoadBlasters (U) [a1].nes | No bad/overdump label | `8db95f46acd1ba98702aac6089043898bd750de2932fd8866311e6794185c119` | LOAD_FAIL |
| M0001-002258 | Snoopy's Silly Sports Spectacular (U) [b5].nes | Bad dump only | `6d2e275de31bef065618dbe534a7236549739f152128a4fb796c5a561ba88fe4` | LOAD_FAIL |
| M0001-002395 | Takahashi Meijin no Bouken Shima (J) [b3].nes | Bad dump only | `46db62607629fbfb34dac6a68baea56ca34c325487ed80cf5330c25e485e7b60` | LOAD_FAIL |
| M0001-002396 | Takahashi Meijin no Bouken Shima (J) [b4].nes | Bad dump only | `83bdeaed20d2950411f9983e734306e49b078075e40e7fc8f408dd94343d843a` | LOAD_FAIL |
| M0001-002447 | Tecmo Cup - Soccer Game (U) [b2].nes | Bad dump only | `ba95f268cddca3c20e8d42737d1dcfe032c1b41631c3564e4f82b983858c31ff` | LOAD_FAIL |
| M0001-002448 | Tecmo Cup - Soccer Game (U) [b3].nes | Bad dump only | `d32256bee69e51397db47a3607abedbb4ba2dbc5f39f9853ff17996d6ec1cd58` | LOAD_FAIL |
| M0001-002508 | Thunderbirds (J) [b1].nes | Bad dump only | `e7fbd6701c9503c91ee13f6bcc8be83d24c96e6b48a1b92ffed4bafac842b37a` | LOAD_FAIL |
| M0001-002511 | Thunderbirds (U) [b1].nes | Bad dump only | `9a5926c98ddc1a35ba9cddb69a5526d0e1613d671804d0e10079ef54c2f14aba` | LOAD_FAIL |
| M0001-002548 | Track & Field 2 (U) [b4].nes | Bad dump only | `b071d765e45b60fdcef5f9f48dea388a5aa78f74adf94d9f4eacb46da4daea3f` | LOAD_FAIL |
| M0001-002591 | Untouchables, The (U) [b2].nes | Bad dump only | `b4239c264ef2eb703a38b0e8d9f50f79bb00f9be8f4a7d99aa46c65c8e112e6f` | LOAD_FAIL |
| M0001-002663 | Yo! Noid (U) [b3].nes | Bad dump only | `920bc4e2cdaf117466e1dcf656555d43a0831cc90135bb4e4cce016bfd17e09c` | LOAD_FAIL |
| M0001-002701 | Zelda II - The Adventure of Link (E) (PRG0) [b1].nes | Bad dump only | `28c3d95732b32180d0400887bbae5448d835de24233a66dad37305ed7c6d8b1a` | LOAD_FAIL |
| M0001-002702 | Zelda II - The Adventure of Link (E) (PRG0) [b2].nes | Bad dump only | `1b7730453d017b636d2783685fa9f4268e06f3d51bd4570dc60759542cd0529d` | LOAD_FAIL |
| M0001-002714 | Zelda II - The Adventure of Link (U) [T+Swe1.01_MH][b1].nes | Bad dump only | `0f38ac16f788d5c9f772830f1f8ef6b9bda5f766ad89664dc47427d87bb7d3c5` | LOAD_FAIL |
| M0002-000134 | Bomberman II (U) [b2].nes | Bad dump only | `26320e0694da2cebfc20421c1b4834afcd7ab9fd1096cd1b484fea5767a23dd1` | LOAD_FAIL |
| M0002-000266 | Double Dribble (U) (PRG0) [b1].nes | Bad dump only | `16e6721d4a665dd6fc71b3d7e92b7c34762e6599c5f3ff3ba238b13fcebfeeab` | LOAD_FAIL |
| M0002-000365 | Final Fantasy II (J) [hM02][b2].nes | Bad dump only | `665067a4becb652811161086fbd0efde780d4ea280265fa8ee6ad26beba20376` | LOAD_FAIL |
| M0002-000557 | Kick Off (E) [b1].nes | Bad dump only | `cce14589ad94eddcb320bb305589b8cac0312af3f438e9a99df8c5ce697791e6` | LOAD_FAIL |
| M0002-000567 | Kujaku Ou (J) [b2].nes | Bad dump only | `bf55717a08a50dac527306954f91cec2df090bc604cba3ce7f8b403f377030e8` | LOAD_FAIL |
| M0002-000703 | Mizushima Shinji no Dai Koushien (J) [p1][o2][t1][hM02].nes | Overdump only | `646ebfad978972b79105d7677ee0739b716c492b7b74b79850964025617efb36` | LOAD_FAIL |
| M0002-000751 | Power Blade (U) [b1].nes | Bad dump only | `5ba8ba1c1b8620881cfa10dcbfb7d28f0fe0d97bdaf806987b43165a418e50ae` | LOAD_FAIL |
| M0002-000761 | Pro Wrestling (U) (PRG0) [b2].nes | Bad dump only | `ce29ef5123bdfa845147f6bff300fdfd4de345cc3c72a97dc4c0f721e45d325e` | LOAD_FAIL |
| M0002-000762 | Pro Wrestling (U) (PRG0) [b3].nes | Bad dump only | `94fa7f9087089d60b2228147c6b7866e3d162ae9ffbe0b64ba48dd1f3721eb0d` | LOAD_FAIL |
| M0002-000854 | Saiyuuki World (J) [b1].nes | Bad dump only | `70ac532fc85d549612dd402b00ddefdc02560492c8c44ced85c9f84449644134` | LOAD_FAIL |
| M0003-000004 | 3-in-1 Supergun [p1][b1].nes | Bad dump only | `af93806c9b3a3b47dd7281d45c694319aa512fe7fe393bd755bbd8ff0f105f04` | LOAD_FAIL |
| M0003-000049 | Atlantis no Nazo (J) [hM03][b1].nes | Bad dump only | `009c61911be55b1708cf0b36c3abe3724827704c67a4b12a6965eb5a50840f0e` | LOAD_FAIL |
| M0003-000418 | Mi Hun Che (As) [hFFE].nes | No bad/overdump label | `641979a2dd88295e741da084e56ef140159ca729835fb623328290ecc1e2a321` | LOAD_FAIL |
| M0003-000510 | Puzzler (Unl).nes | No bad/overdump label | `8984e9d5a747a6e68eacd0df92da674f8348879f299216ba418a54c50cc5c11e` | LOAD_FAIL |
| M0003-000547 | Seifuku Hen - Shisen Mahjong (Unl).nes | No bad/overdump label | `63824ba14b45a96b8ce400ee4f0db0a55a45024c54233311f42c232efdda9874` | LOAD_FAIL |
| M0003-000650 | Tetris (J) [b1].nes | Bad dump only | `88edd4b8ad763e21a4645d31a4ac5b22163194ba6043d56588332154b85021f4` | LOAD_FAIL |
| M0003-000686 | Track & Field (U) [b1].nes | Bad dump only | `be01e519893d12b8974ca7c93a295efd7026a3b0a7be32febc171ca727607c0b` | LOAD_FAIL |
| M0004-000109 | Bakushou!! Jinsei Gekijou 3 (J) [p1][hM04][b2].nes | Bad dump only | `89fc3102d9ed75e82e1c5c308622317a350227fc0f3ddc61059e5c4490917e69` | LOAD_FAIL |
| M0004-000150 | Batman 3 [p1][b2].nes | Bad dump only | `6182442fbc5bd362361140a5fd49de4df5a69bdec3d55cdca6a83672e19a0c5d` | LOAD_FAIL |
| M0004-000298 | Chibi Maruko-Chan - Uki Uki Shopping (J) [hM04][b1].nes | Bad dump only | `f60013178ce842fd19073a4531d2f54f8296557f67c1a503b113dcf38596d85c` | LOAD_FAIL |
| M0004-000360 | Cyberball (U) [b1].nes | Bad dump only | `50e7f181f2a1562506b5df6947659e80d92ccc3d5e4036e1010254327a3ea327` | LOAD_FAIL |
| M0004-000405 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b2].nes | Bad dump only | `c527d1daa5605d0d96fc5b0489317b4c58455f199ed88eb6bda32103f70579c3` | LOAD_FAIL |
| M0004-000412 | Dirty Harry (U) [b2].nes | Bad dump only | `81c14e272f995368f76b72c32ddcc5dea603118f77583af8aeaf012a7088c7b1` | LOAD_FAIL |
| M0004-000414 | Dirty Harry (U) [b4].nes | Bad dump only | `0458f6cd6c603dc1cfe37fb996772ab235ea40f935c84123ddbef298c67c92e9` | LOAD_FAIL |
| M0004-000439 | Double Dragon II - The Revenge (U) [p1][b1].nes | Bad dump only | `58720c716c99d8504fb4b65548b422066af407d5067527d95827a32c6d26257a` | LOAD_FAIL |
| M0004-000450 | Double Dragon III - The Sacred Stones (U) [b4].nes | Bad dump only | `cd5f862773b16190964bff369d4f58c918b35139dad15f49f51250acc68ed78a` | LOAD_FAIL |
| M0004-000545 | Famista '93 (J) [hM04][b1].nes | Bad dump only | `fbf7c9f22e59314ec2a4e3b9711f2b1c505563892660243d0a5d70252c5649a2` | LOAD_FAIL |
| M0004-000547 | Famista '94 (J) [hM04][b1].nes | Bad dump only | `390722899a4ea1312ac7e32573c70679a3aea8b87b6cd4cc5c9e4d8ed817eb72` | LOAD_FAIL |
| M0004-000596 | Final Fantasy III (J) [b3].nes | Bad dump only | `ecc098f1c45df5f713c71c244800ccd5e4c51d85fb41e078ede91f1af5082222` | LOAD_FAIL |
| M0004-000605 | Final Fighty (Hack) [b1].nes | Bad dump only | `6dbf82fbf4e973de40ceb3453fc82015a99c586f1aeb950fbeefe8e5b773b94e` | LOAD_FAIL |
| M0004-000670 | Garou Densetsu Special (As) [b3].nes | Bad dump only | `f660937ca68b907ceddc0352346b0eee9e0a5f3466e04946cbccd3bb321ae182` | LOAD_FAIL |
| M0004-000679 | Gauntlet (Unl) [b2].nes | Bad dump only | `c818fa2cfd562978239a3ef033bdd1734b2117efeec67232d492c23b9ee0b9ce` | LOAD_FAIL |
| M0004-000680 | Gauntlet (Unl) [b3].nes | Bad dump only | `3075f428529230ae1b72531b564e1d44cbedf0e2d3d7cdd93ad3548b826c9fc3` | LOAD_FAIL |
| M0004-000696 | Goal 2 (PAL) (PD).nes | No bad/overdump label | `c10491d334de7f56447da6f6567be5b0e2507c143fb853e8f763bf5447bc8cb2` | LOAD_FAIL |
| M0004-000702 | Gold Medal Challenge '92 (U) [b2].nes | Bad dump only | `4fbfbf95f6abe6182903af310ec0cafbaf1204b2a7a9973a3ec406f2f6ff1cba` | LOAD_FAIL |
| M0004-000718 | Gradius II (J) [hM04][b2].nes | Bad dump only | `2bad9db77d72cce60d55198342f3c0d4fe5e6258abac349edac23df6e8118bb4` | LOAD_FAIL |
| M0004-000726 | Gremlins 2 - The New Batch (U) [b2].nes | Bad dump only | `b1cdd2d3f3978a04a1e7538dcea3570386c257160e1cab94eae9e91cf46d1c98` | LOAD_FAIL |
| M0004-000861 | Jajamaru Ninpou Chou (J) [hM04][b1].nes | Bad dump only | `e22dd938e71edf77ce55f688f67671b72da4b42699e9ffd2a705f1153d6dc49b` | LOAD_FAIL |
| M0004-000927 | Kaijuu Monogatari (J) [hM04][b1].nes | Bad dump only | `699463a269aaccf08a66e6cc3bd681de7625641e5038607acbce9f1d57ead90e` | LOAD_FAIL |
| M0004-000931 | Karnov (J) [b2].nes | Bad dump only | `3645e544f8fcfbc8dfa36fef2aaf8f31048417d104636e88c2e7f0d1ff8f1e5a` | LOAD_FAIL |
| M0004-000967 | King Kong 2 - Ikari no Megaton Punch (J) [hM04][b2].nes | Bad dump only | `007d4f2ddca1f52b427c3bea553959a1ca14766bf504fe6c98d14dff71d61354` | LOAD_FAIL |
| M0004-000986 | Kirby's Adventure (U) (PRG0) [b6].nes | Bad dump only | `f5119c7913215a0352b5419363fa3dd09cd3ea1b1786a024ab04cdd5617f3858` | LOAD_FAIL |
| M0004-000987 | Kirby's Adventure (U) (PRG0) [b7].nes | Bad dump only | `9e0926e9ebfbe66b44ddff58c869dae62348027e136bcc607212d2c8d96e9af6` | LOAD_FAIL |
| M0004-000988 | Kirby's Adventure (U) (PRG0) [b8].nes | Bad dump only | `7018b6e09138390a62e60e90a0e104c74ab0c13d9efd30485352d37dd232ce66` | LOAD_FAIL |
| M0004-001018 | Krusty's Fun House (U) [b2].nes | Bad dump only | `ee87295808beabc6a69c25a1fbf2ddbd58c4606f74f2cc1a204344dc0df3117f` | LOAD_FAIL |
| M0004-001031 | Kyouto Zaiteku Satsujin Jiken (J) [hM04][b1].nes | Bad dump only | `512a58dc7c1875e007a1c5dc5c3a0792921d9b1ef1e1d77b7ba21ffb611907d9` | LOAD_FAIL |
| M0004-001107 | Mafat Conspiracy - Golgo 13 (U) [b1].nes | Bad dump only | `362e15de0a20bedb1fe8026f2941c9479d0b1a133044ff8fd241d662dd291848` | LOAD_FAIL |
| M0004-001110 | Mafat Conspiracy - Golgo 13 (U) [b4].nes | Bad dump only | `c42bd17be070e0e153502ae847f6cdf824f3320064544f4bc360490be6e197cf` | LOAD_FAIL |
| M0004-001153 | Masuzoe Youichi - Icchou Made Famicom (J) [b2].nes | Bad dump only | `da178207f6b4543b57ae004b7cdf74f62882010c5046245aa7df7f307e173719` | LOAD_FAIL |
| M0004-001243 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [b1].nes | Bad dump only | `870347f6205438f5ab41ce1a962ed0ac64dd9d3fc6cba928804d9859752d073a` | LOAD_FAIL |
| M0004-001244 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [b2].nes | Bad dump only | `0a3b6221b9463a528b199ee63c8efbdb0e2e72c897a5154f0286b9ed43dfd6f6` | LOAD_FAIL |
| M0004-001245 | Meimon! Takonishi Ouendan - Kouha 6 Nin Shuu (J) [h1].nes | No bad/overdump label | `4436c07af7f72fe475479b917c0a52906bb15de9945c045b96159ed0f895a561` | LOAD_FAIL |
| M0004-001293 | Minelvaton Saga (J) [hM04][b1].nes | Bad dump only | `07df1aac326c85bd2d2e4257c0f9bb45d588b548021b1897cc38ad6a74888dfc` | LOAD_FAIL |
| M0004-001378 | Nightshade (U) [b2].nes | Bad dump only | `87bf151d14a9738889e022b4727c29d0234988fb5c0af06334912e5f42f75e07` | LOAD_FAIL |
| M0004-001391 | Ningen Heiki - Dead Fox (J) [b1].nes | Bad dump only | `3462466b72d6ec8ff59cec55e23fef9b07ae2f90ec089d3ee318855165d0685f` | LOAD_FAIL |
| M0004-001531 | Probotector II - Return of the Evil Forces (E) [b1].nes | Bad dump only | `b8a484456970328e897b28675ab82051245e8dd5a74e785fa5784ecb7f6dc9b6` | LOAD_FAIL |
| M0004-001666 | Robocop Vs The Terminator (U) (Prototype) [a1].nes | No bad/overdump label | `abdd21a3042e7d279fe74aeaee316e3f24b94c4b9f180a8569257ac9143ff399` | LOAD_FAIL |
| M0004-001719 | Rollergames (U) [b2].nes | Bad dump only | `c3ae16fe65410c25623ba8c4813ec85f9550b198d27d89ae98c58140b4f3e3e4` | LOAD_FAIL |
| M0004-001726 | Roundball - 2-on-2 Challenge (U) [b2].nes | Bad dump only | `7b1ede52978cc4def0df059ddfa04ed6d41d0e7fe0dd541473414cc8fc7b6295` | LOAD_FAIL |
| M0004-001839 | Somari (As) [b4].nes | Bad dump only | `5ba51c0cd395fe0d33ad05f6c2201f1aa638b484f325c179f124f42a33b17cf7` | LOAD_FAIL |
| M0004-001970 | Super Donkey Kong 2 [p1][a1][b2].nes | Bad dump only | `1cead2029e72bd3f115929f13be3e2117ec0d8fc147db2e91479b693978dc600` | LOAD_FAIL |
| M0004-001971 | Super Donkey Kong 2 [p1][b1].nes | Bad dump only | `f9a0bbc57cdff5192ba5f473781570021ccf8c0e126eeaa050c58439ceb86227` | LOAD_FAIL |
| M0004-002100 | Super Spike V'Ball (U) [b1].nes | Bad dump only | `43b7015ff1744fc800aee733da67bf16c3c64f2f9072bb7cd13d21cff81d7311` | LOAD_FAIL |
| M0004-002305 | Terminator 2 - Judgment Day (U) [b2].nes | Bad dump only | `f6e082837f1815aadb6657cb1d9db6f67e3e988e39b2d4fc0c4bf2b6eeaab99d` | LOAD_FAIL |
| M0004-002372 | Tom & Jerry and Tuffy (U) [b1].nes | Bad dump only | `00cf78ed84c67da3544fe30428aacde90c10a6a48bfa01262bb16b53ff3507c5` | LOAD_FAIL |
| M0004-002502 | Where in Time is Carmen Sandiego (U) [b2].nes | Bad dump only | `f8bacdd08d0d801f311cc5f6f8f9d151491a945aa457a5c2090bd2ad4d6d4d3e` | LOAD_FAIL |
| M0004-002503 | Where in Time is Carmen Sandiego (U) [b3].nes | Bad dump only | `590f247251bd3548f79b64e43acd18900332ea24ffadbc937fd1bb6213e12d76` | LOAD_FAIL |
| M0004-002524 | Wizardry - Legacy of Llylgamyn (J) [b2].nes | Bad dump only | `3abbcc6e0cd1d1d4c2782e6f40e93e4b495c1e50651a7f354e3cf6eab8743d16` | LOAD_FAIL |
| M0004-002573 | Yume Penguin Monogatari (J) [b1].nes | Bad dump only | `ba15af8b450c17b37616abc66c67a8c7258210834fef741f23ed73e8b991a424` | LOAD_FAIL |
| M0005-000063 | Romance of the Three Kingdoms II (U) [b1].nes | Bad dump only | `c3cd6ddb0fe0e06c3ed3131d79cde8be70f85132785c40cf856a6ab16846e9c0` | LOAD_FAIL |
| M0005-000067 | Romance of the Three Kingdoms II (U) [h1].nes | No bad/overdump label | `e7560e8608a1747b629f56f9379054491c1ac20bff101cae6402f1a5f4da9544` | LOAD_FAIL |
| M0006-000005 | Arabian Dream Sharazaado (J) [hFFE][b1].nes | Bad dump only | `84e29fae84ff2c9aeff9d543edac530250683ad9e28427a20aa86576e4ac893e` | LOAD_FAIL |
| M0006-000019 | Dokuganryuu Masamune (J) [hFFE][b1].nes | Bad dump only | `9da98da9aff1e27ee289c4fef00b30ef3b2de092014f8ffd087b53b72142dfea` | LOAD_FAIL |
| M0006-000025 | Dragon Scroll - Yomigaerishi Maryuu (J) [hFFE][b1].nes | Bad dump only | `742eb37ceb66816065904135bdf5fed41bcc55f6f417a7dd03ac0d2ed7259066` | LOAD_FAIL |
| M0006-000033 | Ganbare Goemon! - Karakuri Douchuu (J) [hFFE][b1].nes | Bad dump only | `7af7fd4756bca3e5a9e145b09b737745ce4d9dbb6d0f36e9bfb247c125b7d4bd` | LOAD_FAIL |
| M0006-000040 | Gegege no Kitarou 2 - Youkai Gundan no Chousen (J) [hFFE][b1].nes | Bad dump only | `6ec407a25762f3ae7e1431cf21016f0d0fa1877e0febbe384a29945ef3d933b9` | LOAD_FAIL |
| M0006-000063 | Kamen Rider Club (J) [hFFE][b1].nes | Bad dump only | `e7d4fa2718a955ec6932fd4872ab62b829e81c68df7675d1b4a0fa79375bc192` | LOAD_FAIL |
| M0006-000067 | Mito Koumon (J) [hFFE][b1].nes | Bad dump only | `1b876cdc0c7f1ca7b2605659df787d0c6a403a55822f2a6ade07f631e68b58ed` | LOAD_FAIL |
| M0006-000077 | New Ghostbusters II (J) [hFFE][b1].nes | Bad dump only | `c93c09b85723fe438c4666da5e47d31e5077ffddcf021ecfddb6caf0694ccf9c` | LOAD_FAIL |
| M0006-000082 | Saint Seiya - Ougon Densetsu (J) [hFFE][b1].nes | Bad dump only | `0cb54d654f50104eb632fa0c6a166c0022a5a2732311c1e84d774dbf5c9f9197` | LOAD_FAIL |
| M0006-000101 | Wai Wai World (J) [hFFE][T-Eng][b1].nes | Bad dump only | `523da52f4f64fac8887cdf9105451f3cb11af31fd9e9d9c66748506da3bea495` | LOAD_FAIL |
| M0006-000103 | Wai Wai World (J) [hFFE][b1].nes | Bad dump only | `31dd565042726e9ff48192d3dd720827d8ed0d17a4f3f3389c290ed186095bca` | LOAD_FAIL |
| M0006-000104 | Wai Wai World (J) [hFFE][b2].nes | Bad dump only | `92fe7dc10a65d97f1d61676b275d915147760bdbdfef8ce15801e61d4b3687a0` | LOAD_FAIL |
| M0007-000020 | Cabal (U) [b1].nes | Bad dump only | `f4cdd6bb275a169df24b03678c8afeee28ad50b9525ed34ecf8969130ad82bec` | LOAD_FAIL |
| M0007-000021 | Cabal (U) [b2].nes | Bad dump only | `03c7dba32622533459a7660cdc1d28d296be7b16a04ccfecc2bc06d00bbc226a` | LOAD_FAIL |
| M0007-000039 | Commando (U) [hM07][b2].nes | Bad dump only | `8e23c4cab0b4fbdf56e9d4e151763088faa64e668a8dd4c2e4d15fa50e5e4f51` | LOAD_FAIL |
| M0007-000048 | Digger - The Legend of the Lost City (U) [b1].nes | Bad dump only | `07f1dc16b94a70980d81658363e46b7fc590c109eb11e9701e3ef645d17d43e0` | LOAD_FAIL |
| M0007-000049 | Digger - The Legend of the Lost City (U) [b2].nes | Bad dump only | `365659a6204041cf0c9afea7152d5e9a7f6fd2d7b90057fbdba8afcc397fb8c9` | LOAD_FAIL |
| M0007-000119 | WWF Wrestlemania Challenge (U) [hM07][b2].nes | Bad dump only | `9e4c4cd70773f03ecc860a96385c83611e01a6862089c20da0ebafc73e40a8f4` | LOAD_FAIL |
| M0007-000143 | Wizards & Warriors 3 (U) [b1].nes | Bad dump only | `c9ebc2119423486d26930a4effba2d50ad16e6cb42fbfa9ee5299876eb2f82ea` | LOAD_FAIL |
| M0007-000144 | Wizards & Warriors 3 (U) [b2].nes | Bad dump only | `ab32767b086371c99082ebfbcd0ef5affaa77605ab278fbece98b9c949a3512c` | LOAD_FAIL |
| M0010-000019 | Mortal Kombat 4 [p1][b1].nes | Bad dump only | `f0b7879e67dc7611e11a9e75303e2f1c4bee96ebad1934bbe06d0b0f85820d80` | LOAD_FAIL |
| M0011-000052 | Joshua (U) (V6.0) [b2].nes | Bad dump only | `8e35da8880f5afbf20499c99553f27c0767833fc4d5586db66afea2511cb3b5d` | LOAD_FAIL |
| M0015-000009 | 1100-in-1 [p1][b1].nes | Bad dump only | `6bdcb702bb90b961755365b6b41119ddd01837ca975054bed784619564c75bd5` | LOAD_FAIL |
| M0015-000010 | 1100-in-1 [p1][b2].nes | Bad dump only | `382c94a4e4c859366597a1294fd0a4c77485e3fdadbb5d57a859c1ff9f3fec11` | LOAD_FAIL |
| M0015-000028 | Dragon Ball - Shen Long no Nazo (J) [hM15][b3].nes | Bad dump only | `fce4dc2c1d36f4ed899a62db99d84d98c1638bb4f3a20870a1c61d4fd3777097` | LOAD_FAIL |
| M0015-000029 | Dragon Ball - Shen Long no Nazo (J) [hM15][b4].nes | Bad dump only | `da0d078d201a8b312ac1fac377fe1b973d516721a2de0d0c5af044fad99eac9d` | LOAD_FAIL |
| M0016-000023 | Dragon Ball - Shen Long no Nazo (J) [hM16][b2].nes | Bad dump only | `4ab776d088cb49a77fff405915476d376dd9a0e7898e38dd0521ceee47047162` | LOAD_FAIL |
| M0017-000004 | Battle Fleet (J) [hFFE][b2].nes | Bad dump only | `ccaeb1a90d918d7a082f56e131bfc80c9895d419c73840c987d744a616176ea9` | LOAD_FAIL |
| M0017-000005 | Crawlin (PD) [b1].nes | Bad dump only | `3d2b711b83e50c4e54b3ca14d23e11e55f3d8296f5675c4310f5a67fb48dec71` | LOAD_FAIL |
| M0017-000007 | Digital Devil Monogatari - Megami Tensei II (J) [hFFE][b1].nes | Bad dump only | `7601c9fb449a38879a19a5777486c4f4a409a6c71d541d37abd1a90348015bf4` | LOAD_FAIL |
| M0017-000010 | Dragon Ball Z II - Gekishin Freeza!! (J) [hFFE][p1][b1].nes | Bad dump only | `e1451d1e791ad80ee104add64d907ced09eee78252a3a0bf0b5af5586f3f9172` | LOAD_FAIL |
| M0017-000021 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE][b1].nes | Bad dump only | `f344e692291ec597a2ef91caa3642728e47fc605216ab7802b732fc9682b7453` | LOAD_FAIL |
| M0017-000026 | Juvei Quest (J) [hFFE][b1].nes | Bad dump only | `12e0e7b2f2a600c5673a5ceb269c70f115a34c19e8f877fe12a9a82af6b4735d` | LOAD_FAIL |
| M0017-000035 | Parodius da! (J) [hFFE][p1][b1].nes | Bad dump only | `47df969dd76e605d0c9b63259c64e637f7adafb9db18dc1c0a78792d1ca89fd1` | LOAD_FAIL |
| M0017-000041 | Sangokushi 2 - Haou no Tairiku (J) [hFFE][p1][b1].nes | Bad dump only | `19088f0f57d3167e62f3cfa26e31c682a208b7a9b0684783fc63b7eb4b19b269` | LOAD_FAIL |
| M0017-000049 | Top Gun - Dual Fighters (J) [hFFE][p1][b1].nes | Bad dump only | `df81df665123656974cea9b7899ca5535e6c83720e582182a085efc9e60748cc` | LOAD_FAIL |
| M0019-000056 | Mindseeker (J) [b1].nes | Bad dump only | `13be917a26f3de33e398cef068e7d020b953d409eeec73aec55158d9da451f97` | LOAD_FAIL |
| M0019-000063 | Rolling Thunder (J) [b1].nes | Bad dump only | `134b808549c21b5dd17548a4346e63400ed8c2e04f653b462861cbd83da81d92` | LOAD_FAIL |
| M0019-000064 | Rolling Thunder (J) [b2].nes | Bad dump only | `b0d1649ad185af4ef4f944d1e81c46d0a34f2f766628c6bf3c63ffb65b735cbe` | LOAD_FAIL |
| M0019-000091 | Wagyan Land 3 (J) [b3].nes | Bad dump only | `32e0ac6ca3b91f6339054ff4ca3866b57e8fefac82327d936e1771cdf1c044d0` | LOAD_FAIL |
| M0022-000001 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [b1].nes | Bad dump only | `6b9a5d54add634d7e46c6e18a5a09a194e1ef0917933aaf369c91dd1cd94eed4` | LOAD_FAIL |
| M0034-000012 | Dragon Ball - Shen Long no Nazo (J) [hM34][T-Eng].nes | No bad/overdump label | `8efe8273960935a521e2a676b2390e13c0db8404305f769edc3b29c03eb20262` | LOAD_FAIL |
| M0034-000016 | Dragon Ball - Shen Long no Nazo (J) [hM34][b4].nes | Bad dump only | `a217f716df736254c7adab7662dda217582f3e54b43c70eb8b0b3d0a148e523c` | LOAD_FAIL |
| M0034-000018 | Dragon Ball - Shen Long no Nazo (J) [hM34][b6].nes | Bad dump only | `321bb04fcd616d8a0b9f669740a92ca18160d71f850c1c5f9d02fb5f086521d7` | LOAD_FAIL |
| M0034-000019 | Dragon Ball - Shen Long no Nazo (J) [hM34][b7].nes | Bad dump only | `625f275c3e30f2c9d04e58d58ba9c327afc29d43f858756913b0a44e4c16e12a` | LOAD_FAIL |
| M0034-000030 | Mashou (J) [t1][b1].nes | Bad dump only | `180c144c2b47337e16aafe9dae5f531f7ccf8313350e1625e59ae100dbb83bee` | LOAD_FAIL |
| M0052-000002 | Mario 7-in-1 (Mapper 52) [p1][a1].nes | No bad/overdump label | `ce3587e21572a824c19af4c69363df58c79ed9546e0ad81b62c9b263745b4a17` | LOAD_FAIL |
| M0064-000008 | M.U.S.C.L.E. (U) [b2].nes | Bad dump only | `43d16eab83ad4c39b941747834f02f65aad7dabdfa43b84fed78a0a6e273831c` | LOAD_FAIL |
| M0064-000010 | Mario Different Levels (SMB1 Hack) [a2].nes | No bad/overdump label | `2c23bac9c8f60c1a165788b3427c5370147e19f90d61962d41867d07dc534498` | LOAD_FAIL |
| M0064-000011 | Mario Different Levels (SMB1 Hack) [a3].nes | No bad/overdump label | `7ddcf6a75588ad5905c0d435de84d8c749665bf686599ad8d4ca88f930870ace` | LOAD_FAIL |
| M0064-000012 | Mario Different Levels (SMB1 Hack) [a4].nes | No bad/overdump label | `620958575ebfa10ca9273e8f6d921fc6e4d13145d5ac98643e96b3b90884e96f` | LOAD_FAIL |
| M0064-000013 | Mario Open Golf (J) [b2].nes | Bad dump only | `2e3bc70863c412214347313be047d6d335eece681a60ae0efa6859cf2ff7827f` | LOAD_FAIL |
| M0064-000015 | Ninja Hattori Kun (J) [b2].nes | Bad dump only | `b969b84e8cf843eb8bbfd393c331bab1a9e101b8dd0a0ac13c2dc2c535f8c162` | LOAD_FAIL |
| M0064-000021 | Shinobi (U) [b3].nes | Bad dump only | `aa965938d7671e22a935a646b211d242c71275da22a987c017e98fc13ffc7dc9` | LOAD_FAIL |
| M0070-000001 | Arkanoid 2 (J) [b1].nes | Bad dump only | `407ad7698e9631718e7df1a5a8724d5b30e510ccdc2b09d095dc5b43a75ded8a` | LOAD_FAIL |
| M0071-000013 | Fantastic Adventures of Dizzy, The (U) [b1].nes | Bad dump only | `8cff1552be849160d81a32be8d3c708cf072c960037995fd9553a5b668edb547` | LOAD_FAIL |
| M0071-000016 | Fantastic Adventures of Dizzy, The (UE) (Aladdin) [b1].nes | Bad dump only | `268e66d2bdb0eadbe8301dca44cb6ce95285bdb463f5b94bfa64b1ee9dc4ef13` | LOAD_FAIL |
| M0079-000038 | Ultimate League Soccer (U) [b1].nes | Bad dump only | `53bf99b3921403dfafd2af8f245dbf9232a0c0a7990c93b848a70b60789787b5` | LOAD_FAIL |
| M0090-000003 | Mortal Kombat 3 - Special 56 Peoples [p1][b2].nes | Bad dump only | `6f0f2336dfcbd62b1a3ef5f70a63602daa5426a0e68add2c05d0c6c16788de25` | LOAD_FAIL |
| M0090-000008 | Shin Samurai Spirits 2 - Haoumaru Jigoku Hen [p1][b1].nes | Bad dump only | `9b6c445ffdbdfaf68df5ef2ce7bcf157f0d74540dfac46d5d25f1968f86261a4` | LOAD_FAIL |
| M0090-000010 | Shin Samurai Spirits 2 - Haoumaru Jigoku Hen [p1][b3].nes | Bad dump only | `6c4d196b0eb7b31c36e63ec901cad39d8f0abcad77724f5ffc8d5d62c77f994b` | LOAD_FAIL |
| M0091-000008 | Street Fighter 3 [p1][b4].nes | Bad dump only | `97b106767ef37ee779715483f17c94be7d2e6cf10a56f514530d02314fbbcb3e` | LOAD_FAIL |
| M0098-000001 | Final Fantasy II (J) [hM02][b3].nes | Bad dump only | `6ca2a17d91c68e947f57b509003a1c1fe206e6ddb5f4b2951b8896859fbb9ee5` | LOAD_FAIL |
| M0098-000002 | Goonies, The (VS) [b2].nes | Bad dump only | `9449cb4d56875bf90fed570576f4620a52695e1be64f0097a16f88c424be3d4f` | LOAD_FAIL |
| M0182-000003 | Super Donkey Kong [p1][b1].nes | Bad dump only | `4d816705872504ca7f5e0de4c8ecc8a49d5b5a48e7ea342d19b18ffa7b033bbf` | LOAD_FAIL |
| M0184-000002 | Atlantis no Nazo (J) [hM03][b2].nes | Bad dump only | `6501016a73aa4e43d2afbb3893009e0b610bf3b7894fe2530cb70229b317c729` | LOAD_FAIL |
| M0225-000006 | Takahashi Meijin no Bouken Shima (J) [b5].nes | Bad dump only | `6b510eaf23d8016449f0c5ca118f3075c92e3fa2a4d7cbbecd9cf516a42cdd80` | LOAD_FAIL |
| M0228-000005 | Action 52 (U) [b1].nes | Bad dump only | `b58bc9d3f99b9e296c113f6b0a8ecb0fc7b7cffd8b4e693d56eb6433bba62407` | LOAD_FAIL |
| SINVALID-000001 | Home Alone 2 - Lost in New York (U) [b3].nes | Bad dump only | `63a71155720ceaec2e4b549b6dd81f18086079e1c3a733dccd0a06137a2cb2b0` | LOAD_FAIL |

## BAD_ROM (69)

Confirmed truncated original files; all retained in the compatibility denominator. See [CP050 internal deletion](CP050_INTERNAL_DELETION_AUDIT.csv), [CP049 shortage audit](CP049_SHORTAGE_AUDIT.csv), [CP045 byte-level evidence](CP045_BAD_ROM_AUDIT.csv), [CP046 trainer-tail evidence](CP046_TRAINER_TAIL_AUDIT.csv) [CP048 program/header-variant evidence](CP048_REPORT.md) and [CP047 runtime CHR evidence](CP047_ALIGNED_CHR_AUDIT.csv).

| Stable ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-001262 | Pooyan (J) [b5].nes | Bad dump only | `3a1e0e9e2e23ae19cf73d219c088913e708b6d1da4c56a890bfe90c03b500266` | BAD_ROM |
| M0001-000280 | Baseball Star - Mezase Sankanou!! (J) [b1].nes | Bad dump only | `3d98436809985ad594f4ffa251b757dd07700ccdad4b072e4a0190810a27f879` | BAD_ROM |
| M0001-000281 | Baseball Star - Mezase Sankanou!! (J) [b2].nes | Bad dump only | `11fd9120d10803e12bc23a5c46b51736fbd1de5d897079854d8b35e5c36ae3a4` | BAD_ROM |
| M0001-000537 | Castlevania II - Simon's Quest (U) [b6].nes | Bad dump only | `d2a15536d5ee6bedac62fc1bb41327b38d2e6595fbad742edfbf60a69bbfa781` | BAD_ROM |
| M0001-000539 | Castlevania II - Simon's Quest (U) [b8].nes | Bad dump only | `6dc767e25abae394296dbbffe9ad2be9695ee371ed0827fff1c9e7367757ea4a` | BAD_ROM |
| M0001-000542 | Castlevania II - Simon's Quest (U) [bc].nes | Bad dump only | `e3bbf1b0197854afca6858d08db723d50616e24b2c39132db3bd204fd50a465b` | BAD_ROM |
| M0001-000560 | Caveman Games (U) [b1].nes | Bad dump only | `5e10ca4432a0a714f85785d2425c8c7b0795a275da6e40b832f58a3cfc5f8ec9` | BAD_ROM |
| M0001-000595 | Chip 'n Dale Rescue Rangers (U) [b1].nes | Bad dump only | `c30855fd949175c2a4575a7d28861422c31e3500fe069fe7ac3cf8321b1a8ecf` | BAD_ROM |
| M0001-000596 | Chip 'n Dale Rescue Rangers (U) [b2].nes | Bad dump only | `5dd77a8f5bebaf1298bbc5e349280079f9ebda803bd0b072aa4107f42c082896` | BAD_ROM |
| M0001-000707 | Darkwing Duck (U) [b3].nes | Bad dump only | `5216db3a06644844cac6e5b2b5469a065545071c52677eb2ed532f6b44caf477` | BAD_ROM |
| M0001-000714 | Day Dreamin' Davey (U) [b1].nes | Bad dump only | `a11d2c08a39ff09758595203f6d59f6b2e3c8db679e6944a6fbced6b7f1b6766` | BAD_ROM |
| M0001-000717 | Day Dreamin' Davey (U) [b4].nes | Bad dump only | `3929d3d2cbfadb2d6539dd3f0a65793afad8fd2f15a56b8ccc354b7de3ccb9e4` | BAD_ROM |
| M0001-001030 | Faxanadu (U) [b2].nes | Bad dump only | `428ca1a4af308d9e7ddda5620310f00cbdb397a2a5d98a4aa6a781b8415c4047` | BAD_ROM |
| M0001-001031 | Faxanadu (U) [b3].nes | Bad dump only | `9f8ce1270c896133f21d9cebae0aec15c8b3fa551df0d7f5b789106e1d9332d1` | BAD_ROM |
| M0001-001032 | Faxanadu (U) [b4].nes | Bad dump only | `3016a67f38c0d462d4a22c0b7ee02f927f257a27d95e143ce74968bf7fcb9d63` | BAD_ROM |
| M0001-001202 | Godzilla 2 - War of the Monsters (U) [b3].nes | Bad dump only | `9e9f87e2a5b50944fe5530b668bb3be43c0e6a854b7d1f60675efcec217654a4` | BAD_ROM |
| M0001-001204 | Godzilla 2 - War of the Monsters (U) [b5].nes | Bad dump only | `7d1cad063fa6d312a65f202798595554c5d4a590408a7e20dd41350a13d2a8cc` | BAD_ROM |
| M0001-001379 | Igo Shinan '92 (J) [b2].nes | Bad dump only | `9b4e4591e7b9d20f085545e6bf8ff89edf3ba16d78e56973adc8baf7fcd53914` | BAD_ROM |
| M0001-001402 | Ikari Warriors II - Victory Road (U) [b1].nes | Bad dump only | `c3afb2a8f2bdde81e92f49ba5edcf54c90c00af182cf610e2560ed80d9b94935` | BAD_ROM |
| M0001-001541 | Legend of Zelda, The (U) (PRG1) [b1].nes | Bad dump only | `d5d496b383a4f9cf3822154b9d69fc305b475566915ba965f5dddf28c0fadea7` | BAD_ROM |
| M0001-001542 | Legend of Zelda, The (U) (PRG1) [b2].nes | Bad dump only | `b77f9a2b4e65705d6a212f7c18823fe50d81f6c4cd17f9b6ab0ddf620906e713` | BAD_ROM |
| M0001-001864 | Nobunaga's Ambition (U) [b3].nes | Bad dump only | `6f55930f843c744111455fb53630500d81fb3f1f1c360c42b0a3da07ca50971b` | BAD_ROM |
| M0001-002014 | Racket Attack (U) [b6].nes | Bad dump only | `1fb2812b9460221d44c360773875ee9e1932ceeb601054694c2cf4df74a32a67` | BAD_ROM |
| M0001-002569 | Ultima - Exodus (U) [b2].nes | Bad dump only | `c29fcd2745b1508186664b0d27f14b041049e15d23f0d1e51d9c7aa776563e45` | BAD_ROM |
| M0002-000428 | Gun.Smoke (U) [b1].nes | Bad dump only | `8600cca902ef41aa44d8062cfda4c9b3bd76e2f6181e27b4053bdb7c390e6968` | BAD_ROM |
| M0003-000162 | Dragon Quest (J) [b1].nes | Bad dump only | `854af7d93f33e9cb27bb99b91ce1d674f684d9ccc9392da5f08835122e66f555` | BAD_ROM |
| M0003-000190 | Family Trainer - Jogging Race (J) [b1].nes | Bad dump only | `11b7b6e5e1e19e65f72fc2ca10bd3e6a76997a3e2c735d5e859ba60cf234697b` | BAD_ROM |
| M0003-000588 | Space Boy (Metal Fighter Hack) [p1][hM03][b1].nes | Bad dump only | `04b746830785d6db009b2c19e37ed6a439436b865bdbf7388812882d07191198` | BAD_ROM |
| M0003-000644 | Takahashi Meijin no Bouken Shima (J) [b6].nes | Bad dump only | `7ba884d204aaa05b007ff855d20ed283353f0aa0f03e0cb0ee92b8bcb29fc4fd` | BAD_ROM |
| M0004-000057 | Akira (J) [hM04][b1].nes | Bad dump only | `3a3749eb341f356d19ff916375567f480ab3d2be26141e37a06bfe5fd921abf1` | BAD_ROM |
| M0004-000243 | Bugs Bunny Birthday Blowout, The (U) [b1].nes | Bad dump only | `7f9200371a7933a98f6922c5c4c90694cfa37fc27336c0a49f91fa5bc0a7f5a5` | BAD_ROM |
| M0004-000250 | Business Wars (J) [b1].nes | Bad dump only | `5608361a67b1f86b30a0edced248cadf3d6c1af3d8e5b0e2ef485d4c22d78d5a` | BAD_ROM |
| M0004-000259 | Captain America and The Avengers (U) [b1].nes | Bad dump only | `dbc1aae2cc48b5c3e048c5cdeda07c6e3aea44dc6ff49ea4b4032e4f102119cb` | BAD_ROM |
| M0004-000264 | Captain Planet and The Planeteers (U) [b1].nes | Bad dump only | `7810157e0f20ff8fa0bed6b2690cec012c9d2d4eff44bd2d55c95af7041ad4cd` | BAD_ROM |
| M0004-000281 | Carnage 3 (SMB3 Hack) (Old) [b1].nes | Bad dump only | `adb7323bbc9eea74508ef769593c227664c7ad75a4b8dcc50f100fb7df06491c` | BAD_ROM |
| M0004-000282 | Carnage 3 (SMB3 Hack) (Old) [b2].nes | Bad dump only | `97f244a99682d99d10d5db7f985daabdf754620f48d1c516e314d75a28373c8b` | BAD_ROM |
| M0004-000344 | Crisis Force (J) [hM04][b1].nes | Bad dump only | `efac1095fcfccf8e9e45b649df8426c66e9f4d2ff1dbc96a53a75123298d8a48` | BAD_ROM |
| M0004-000448 | Double Dragon III - The Sacred Stones (U) [b2].nes | Bad dump only | `42933b4eeac0af0b348042c8f4c9b51be286f80d540058d80d13142ef6d6ce52` | BAD_ROM |
| M0004-000449 | Double Dragon III - The Sacred Stones (U) [b3].nes | Bad dump only | `9db2851b7d17745d84f9ae67ef101be2489b1f3c90b7f575d908399ab2354167` | BAD_ROM |
| M0004-000502 | Earthbound Zero (Demiforce v1.01 Hack-1) (U) [b1].nes | Bad dump only | `0eaebafd5cecee5d779da59896955003570a7d6eed8b8db416f3d70c8458b899` | BAD_ROM |
| M0004-000662 | Ganbare Goemon 2 (J) [hM04][b1].nes | Bad dump only | `a1f1e01d0aec022ae5efa127c088067115eea728048465d83c32834e0006762c` | BAD_ROM |
| M0004-000701 | Gold Medal Challenge '92 (U) [b1].nes | Bad dump only | `3d6a28114375fe5310f4dd4a5cd5fb6c68acc733b650c461a743711a3b812ba6` | BAD_ROM |
| M0004-000703 | Gold Medal Challenge '92 (U) [b3].nes | Bad dump only | `a79e9a465f8bbb99c42e2f51e7ef64ff9a8aebb1a71fb9851e5cf4aa33fcee44` | BAD_ROM |
| M0004-000727 | Gremlins 2 - The New Batch (U) [b3].nes | Bad dump only | `f2a06a998b29f2f91b94fe4dc8c07926909da794f1c474b42977bb4546d4eaf4` | BAD_ROM |
| M0004-001034 | Kyuukyoku Harikiri Stadium (J) [hM04][b1].nes | Bad dump only | `54beecd22efb0312adc9a0db119cfdb41aaa96a40717cf4eb70e87ec184b8a5f` | BAD_ROM |
| M0004-001345 | Nakajima Satoru - F-1 Hero (J) [b1].nes | Bad dump only | `107ea0f362f19ef3e123bd81dec9334892303c07c3bec8bf99e33340435f88b4` | BAD_ROM |
| M0004-001346 | Nakajima Satoru - F-1 Hero (J) [b2].nes | Bad dump only | `b934c4883d93c4e947a02807d1304f3ccaf1e41b33ab97e43c35c67c24c27a69` | BAD_ROM |
| M0004-001352 | Namcot Mahjong 3 - Mahjong Tengoku (J) [hM04][b1].nes | Bad dump only | `38f2cafb2f46e66335c6eef9877500e56957c126cad24d8d7e9d41f72b3aa154` | BAD_ROM |
| M0004-001457 | North & South (U) [b4].nes | Bad dump only | `2592af48867a4127da05d8d62a9be91fbf464268d34965ff64f4393820994670` | BAD_ROM |
| M0004-001534 | Proto Man (Mega Man 5 Hack) [b1].nes | Bad dump only | `dcb630b6cc8a28e3de07f81775b3b2a2fd73c90ea811328ef05d7206ca4b760e` | BAD_ROM |
| M0004-001626 | Riddler's Escape From Arkham (Mega Man 3 Hack) [b2].nes | Bad dump only | `6b754046753b0b079dae461cc98ed184af26ce3a798afdc218a3844d43f0f1d9` | BAD_ROM |
| M0004-001686 | Rockman 3 - Dr. Wily no Saigo! (J) [p1][b2].nes | Bad dump only | `b34aeaf6e366e69538f01d390ddbc9d0cc932b77b0083be1cd6694de1fe6be55` | BAD_ROM |
| M0004-001687 | Rockman 3 - Dr. Wily no Saigo! (J) [p1][b3].nes | Bad dump only | `97d2444b18b96d8d73196198a4cd325cd7e08c9754acee66cfe3b9c84e87985b` | BAD_ROM |
| M0004-001725 | Roundball - 2-on-2 Challenge (U) [b1].nes | Bad dump only | `597960ef474422a5de47ceaf8ffaa84fbd9cc3883ae3f23f5baf5b3286cbe499` | BAD_ROM |
| M0004-001816 | Simpsons, The - Bartman Meets Radioactive Man (U) [b2].nes | Bad dump only | `671b5527cf45159a9982739ef761d90fcbc34add25513e6e9c2e5fee6473a9df` | BAD_ROM |
| M0004-002032 | Super Mario Bros. 2 (U) (PRG0) [b7].nes | Bad dump only | `9ad8919600dc880cb141139d90696a3f105a325c33af7fe0bf49eae141258f38` | BAD_ROM |
| M0004-002180 | Takeshi no Sengoku Fuuunji (J) [hM04][b1].nes | Bad dump only | `60d3c9bd1e33e5629097890da590ea7972ed7d55d19280f60ef59367634eb16f` | BAD_ROM |
| M0004-002501 | Where in Time is Carmen Sandiego (U) [b1].nes | Bad dump only | `0c58bd256237c604e77a7c7cdde977e85f4c43add7f56a88774f387bcd269d0a` | BAD_ROM |
| M0004-002579 | Yume Penguin Monogatari (J) [p1][b1].nes | Bad dump only | `2c3a26ab1e1ac672a839c673adc4c8bbe2d81d7d46321da66594ab8866a4ec9e` | BAD_ROM |
| M0005-000019 | Castlevania III - Dracula's Curse (U) [b2].nes | Bad dump only | `c840595e98a2f90f080815632a53c4e703770fbb4849e03e09f99a92ac0c9da2` | BAD_ROM |
| M0005-000020 | Castlevania III - Dracula's Curse (U) [b3].nes | Bad dump only | `92474d0d52d1f0a9fed1150e5008d04772ca4f89ef29e5653247be16f5b1e496` | BAD_ROM |
| M0015-000007 | 100-in-1 Contra Function 16 [p1][b6].nes | Bad dump only | `a5b98a4e4710f7c1fc4ac81d0b9ef0645d525fdcf28440bc42bb004cdd745e93` | BAD_ROM |
| M0017-000047 | Street Fighter 2010 (J) [hFFE][p1][b1].nes | Bad dump only | `2f8b74d6f28743e28fa90a30d595ed309971e74a8bd153cf9bfa902f38cdfc63` | BAD_ROM |
| M0019-000090 | Wagyan Land 3 (J) [b2].nes | Bad dump only | `28c4b895be4e074c5977816468b2116ffc16f67d3c9251220434bef61a55549f` | BAD_ROM |
| M0019-000092 | Wagyan Land 3 (J) [b4].nes | Bad dump only | `4ce46ccb31ced918dfb04965d3d82ca9c2ec7a2d2440a6b185553fb049f222bb` | BAD_ROM |
| M0025-000008 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [b5].nes | Bad dump only | `3e44cee6eb73fd576b8ef3ca8b2f0ad2564fff9241b82aab3d914e364c19aaf7` | BAD_ROM |
| M0088-000010 | Quinty (J) [b1].nes | Bad dump only | `8001462b7e98dd3f23301309c76c580661d7aba5dee9618e50e5298125ecf3cf` | BAD_ROM |
| M0090-000004 | Mortal Kombat 3 - Special 56 Peoples [p1][b3].nes | Bad dump only | `5f42638aaa411c1a48455da3dcd372a039d21a8b251a1c5c223d98a36bf8418b` | BAD_ROM |
| M0091-000009 | Street Fighter 3 [p1][b5].nes | Bad dump only | `3cbbd8f5e5de2be977b9287fc99612ac67702c2040f6e6721ba1a0d573d2dacc` | BAD_ROM |
## INCONCLUSIVE (889)

| Stable ID | Original filename | Dump label | SHA-256 | Status |
|---|---|---|---|---|
| M0000-000019 | 24-in-1 [p1][a1].nes | No bad/overdump label | `a27a6755400ca9fa0e7e76f91eb33ba89870f0f76f4d40a0e48a5f16f04ff74e` | INCONCLUSIVE |
| M0000-000020 | 2600 Bros (SMB1 Hack) [o1].nes | Overdump only | `d1dcff84201c8fe89eb8cff54c4c2f5d5cd8e854ce3c6e61db2c29a8e898244f` | INCONCLUSIVE |
| M0000-000021 | 2600 Bros (SMB1 Hack).nes | No bad/overdump label | `ef1708ecdec122bc91218f337416accc9e5a144bf5a54c66e867ee206f7064f1` | INCONCLUSIVE |
| M0000-000039 | AV Poker (Hacker) [b1].nes | Bad dump only | `6b24f9bf41810bf9876c8b8dfd27106fdacbcef708ed84837659e8b9ff5404e8` | INCONCLUSIVE |
| M0000-000040 | AV Poker (Hacker) [b2].nes | Bad dump only | `4dad1570534877dd39ed47918aca3a7a08cbeae6ce4651187103d8941ff11677` | INCONCLUSIVE |
| M0000-000045 | Adventures of Lolo (J) [b1].nes | Bad dump only | `b0692c8b3c8d825ac86a7b207c71d972952dc6171aa6cbcae64dc7d657a82659` | INCONCLUSIVE |
| M0000-000071 | Argus (J) [hM03][o2].nes | Overdump only | `82aa11125ffc6cb2822c9222f72ec9214c75be99c57170c70a5c8531342f6c7c` | INCONCLUSIVE |
| M0000-000104 | BGColor (PD).nes | No bad/overdump label | `e915e2ebc5f1e93661c01ddc75933c2ab3fdd0db410dd3ef851196be35f35537` | INCONCLUSIVE |
| M0000-000110 | Background Music (PD).nes | No bad/overdump label | `e893b878eb86940ef156786de75a9544c248d0302f0c144ebee1df30eaeee0c0` | INCONCLUSIVE |
| M0000-000111 | Bald Mario (SMB1 Hack).nes | No bad/overdump label | `3a4f98d05e884e147b11cff80b7e8526cf0f18208b9db6ed39293cbae5155209` | INCONCLUSIVE |
| M0000-000137 | Balloon Fight (VS) (Player 2 Mode).nes | No bad/overdump label | `8f79a0d0b3b9ca1837015421a049696bfe3ea156cc861de91066c488cf02f576` | INCONCLUSIVE |
| M0000-000142 | Baltron (J) [b2].nes | Bad dump only | `2385423bcabf243319b5251685e52e8cabc2ff94490b599340e24b461921e7e9` | INCONCLUSIVE |
| M0000-000162 | Baseball (VS) (Player 1 Mode).nes | No bad/overdump label | `6c822468796ca47a2a3f283c29745a35d5ff828374c7497e149eb977ca62d1ec` | INCONCLUSIVE |
| M0000-000163 | Baseball (VS) (Player 2 Mode).nes | No bad/overdump label | `6bd8c3a88a2115ccb38a2b855ea5b41d45076f5163cba0a3b3672923eab67320` | INCONCLUSIVE |
| M0000-000183 | Battletank 2000 (PD).nes | No bad/overdump label | `f602158b1657c503651dfadb59f9492532ec064c54e82f0dd02760e7410a7d5b` | INCONCLUSIVE |
| M0000-000189 | Bill World V0.1 by Abonetochew (PD).nes | No bad/overdump label | `2c422bbd429f3c376ec0bc5089a6edd02221a8d43fe97f463dcb3fa6cc20f497` | INCONCLUSIVE |
| M0000-000195 | Bing Kuang Ji Dan Zi - Flighty Chicken (As) [b1].nes | Bad dump only | `4054fd709c78b5301629ffb3d2c536f25064c8b0e03405b42e6194ac932ab1a4` | INCONCLUSIVE |
| M0000-000222 | Boing! Intro by Mankeli (PD).nes | No bad/overdump label | `26378df619b93429d14e242c0ac939007628d50008f35a8a1f1971c1d53795d3` | INCONCLUSIVE |
| M0000-000257 | Boy and His Blob, A - Trouble on Blobolonia (U) [o2].nes | Overdump only | `84250e45dcb580a6b064c0ff338aa4bf494284b1339d89053bfc2b534e70ab6f` | INCONCLUSIVE |
| M0000-000272 | Cadillac (J) [hM02][b2].nes | Bad dump only | `86f4fdfe649627e2718033c01a0f44d21af19d5dcade94bcee2efebe1b925d09` | INCONCLUSIVE |
| M0000-000274 | Capless Mario and the Bottomless Pit (SMB1 Hack).nes | No bad/overdump label | `d30111794116a37a05170af2323061a24cf06ffef57aecab31626fca83e4490c` | INCONCLUSIVE |
| M0000-000312 | Chu Han Zheng Ba - The War Between Chu & Han (As) [b1].nes | Bad dump only | `dd65bd4299daf8281ab796ee440858c5c1747d64aad1e8c1639496c676e389f0` | INCONCLUSIVE |
| M0000-000319 | Chuugoku Janshi Story - Tonpuu (J) [hFFE][b1].nes | Bad dump only | `97f18007c6de9878c0a1afd4ef793aeab12eee503a5997574059bf64137c31a6` | INCONCLUSIVE |
| M0000-000338 | Clu Clu Land (J) (FDS Hack).nes | No bad/overdump label | `e50c4f74b1a89257d774453e0697e32bff8b8969041e5b64cad0a5aa6d412a08` | INCONCLUSIVE |
| M0000-000354 | Cosmic Wars (J) [b2][o1].nes | Both labels | `81ae25c748c009bc590deadb4d9b31630ed2bc882e19718728adbf98b46525bc` | INCONCLUSIVE |
| M0000-000355 | Cosmic Wars (J) [b3].nes | Bad dump only | `e59d5103178e6641ccd42e880ee8eadc8b967069f90924cc7cbd502a417f9f2a` | INCONCLUSIVE |
| M0000-000356 | Crap Demo Shooter by Jandar (PD).nes | No bad/overdump label | `c408c78de15a3696cb2a2a0c3f2643286e00630a08e298cbaac29e0a60443e35` | INCONCLUSIVE |
| M0000-000364 | Datsugoku (J) [hFFE][b2].nes | Bad dump only | `dc3e206b80b5145201789553e81f7415218371bbf6ecd6c25645a0583fc2e545` | INCONCLUSIVE |
| M0000-000377 | Demo Boy 2 [p1].nes | No bad/overdump label | `f8f74803bd714a39f87713d47a0524a34469f42fb5b506211dc1f6d392ba5b0e` | INCONCLUSIVE |
| M0000-000412 | Dokuganryuu Masamune (J) [h1].nes | No bad/overdump label | `0cffbaadab355bed6b3282eecff3c6e200d7b647dd0482970f5e8ba219501ca5` | INCONCLUSIVE |
| M0000-000463 | Doraemon (J) [o2].nes | Overdump only | `3638f90c0fcb364bc66572019f9332f6157a4b8d2aa7c19b38c2ede5e4096272` | INCONCLUSIVE |
| M0000-000469 | Dr. Mario (JU) [p1].nes | No bad/overdump label | `89a7632d201527a87df4f49e0e7deb9d7a341cfd1dec48f6907d8da1f232ad4b` | INCONCLUSIVE |
| M0000-000470 | Dragon Buster II - Yami no Fuuin (J) [hFFE].nes | No bad/overdump label | `bcfc85ee72f7af0e0acd039db834cb2a0237d9438608b1517790e9a552c4e59b` | INCONCLUSIVE |
| M0000-000472 | Dragon Quest II (J) [b2].nes | Bad dump only | `9344b8ab1310fc48e8af6c301083779d4f6d6817bc6ed38027ac02de3673086c` | INCONCLUSIVE |
| M0000-000474 | Dragon, The (As) [b1].nes | Bad dump only | `236581677cd3ed07e70121618cb055219c1ba7df32d749b88167a2fec2993d48` | INCONCLUSIVE |
| M0000-000488 | Duel, The by Bokudono (PD).nes | No bad/overdump label | `ffd2c28639c9c9ec9e5be75fa8a016a1a037e86f1743f5d657e69ee30638e2ec` | INCONCLUSIVE |
| M0000-000503 | Elysion (J) [a1].nes | No bad/overdump label | `9ec40fa26a78f80537bb1932a81fd033072b5504ab7d5f7f64b71ddebf41a09d` | INCONCLUSIVE |
| M0000-000549 | F-15 City War (U) [b3].nes | Bad dump only | `87325172a1da3748d47c39a92bff18005c7a7f0affc29f09b0e6fa7c7443e080` | INCONCLUSIVE |
| M0000-000551 | Famicom Disk System BIOS (J) [b1].nes | Bad dump only | `877422a2fe6aa8e99124d558d027073ae3d37abf109496c77d0918b8f4b5bbc4` | INCONCLUSIVE |
| M0000-000553 | Famicom Yakyuu Han (J) [hFFE][b1].nes | Bad dump only | `38fa846b1400b2de9504f9a4a17540d3b05a5e170d0573f28a5bdbc8b45f6a06` | INCONCLUSIVE |
| M0000-000556 | Family BASIC (J) (V3.0) [b1].nes | Bad dump only | `928621af9316151dad7b7154655d7c912fb82483c2004f4aa7695afd2c44cd97` | INCONCLUSIVE |
| M0000-000559 | Family Tennis (J) [b2].nes | Bad dump only | `99d49d17e43b83216d8356b71709dcc62cffe1c7254c58fccbb7ddf8deada9de` | INCONCLUSIVE |
| M0000-000561 | Fantasy Zone 2 - The Teardrop of Opa-Opa (J) [hFFE].nes | No bad/overdump label | `c3e7dcb9638973cd4e3f7c697c2f2dbf01abc6ff71e77b98571b9e2610292a66` | INCONCLUSIVE |
| M0000-000570 | Final Fantasy Mario (Final) (SMB1 Hack).nes | No bad/overdump label | `7b01d47e10e2dfa0fab3ec658216de6c9a7f598cd50cb3480a58ccc09b1a9f3a` | INCONCLUSIVE |
| M0000-000599 | Fudou Myouou Den (J) [hFFE].nes | No bad/overdump label | `865543214b37ac62f3150e403024d5b8784dc654b71ea8234f6c2ddbe4efed05` | INCONCLUSIVE |
| M0000-000601 | GITS by Sergey Ryumik (PD).nes | No bad/overdump label | `a795e7e0c8713cdb42a8ec6bac2041399b068977a9590313bcef280aaf02730b` | INCONCLUSIVE |
| M0000-000634 | Game Genie Decoder by Chris Covell (PD).nes | No bad/overdump label | `a9411f45ae1acf9bc6ca191f07088998a6d7f92c29c4df25b44d1e466de67696` | INCONCLUSIVE |
| M0000-000635 | Game II (PD).nes | No bad/overdump label | `c7580a714ff74715996d9bb5ad538e3117ce7fd8e4fe0b0de5dbf751da91d9d1` | INCONCLUSIVE |
| M0000-000636 | Game II (Version B) (PD).nes | No bad/overdump label | `375d5ff8a1878ff5ca022825c052f25c412b3d5c88df2933856a27f90cf49844` | INCONCLUSIVE |
| M0000-000670 | Gyrodine (J) [o1].nes | Overdump only | `0dfade5d8fb0a0b10c70e851a62ac7d246665aa875f714688a9b44edf4215f4f` | INCONCLUSIVE |
| M0000-000680 | Hacked Mario Bros (SMB1 Hack).nes | No bad/overdump label | `71406f1c00d3c8590f783ce3abc19fdf4005209149ff9e1be97703af300355f6` | INCONCLUSIVE |
| M0000-000683 | Hammer Bros (Final) (SMB1 Hack) [b1].nes | Bad dump only | `6a7ef93110141920f710021dee284cf36b62f19270a52bfb26f0040c8826c0a1` | INCONCLUSIVE |
| M0000-000684 | Hammer Bros (Final) (SMB1 Hack) [b2].nes | Bad dump only | `a30a429fc3c8393fe812ab872ae6328cb39d04c4898bdfca6dea136b7e0ccc66` | INCONCLUSIVE |
| M0000-000686 | Hansel & Gretel (SMB1 Hack).nes | No bad/overdump label | `6c630485529becf57da730923c6c8f71248261731db7f8234ea884839055a89f` | INCONCLUSIVE |
| M0000-000688 | Happy Mario v1.0 (SMB1 Hack).nes | No bad/overdump label | `3308d912198b0422da389b0f21b738ab883d8a219d479cb9c13b7350d400bebd` | INCONCLUSIVE |
| M0000-000693 | Hector 87 (J) [o2].nes | Overdump only | `f9d08f5f625d42d3ab23a48b16fc99844ce505fefbf8aff19a7ee9ea40325f79` | INCONCLUSIVE |
| M0000-000694 | Hissatsu Shigoto Nin (J) [b2].nes | Bad dump only | `c29ceb2189050697767409cb90a4a1fa6fb31cdea4b51547b37b4f1a0df3213f` | INCONCLUSIVE |
| M0000-000733 | Ice Climber (J) (FDS Hack).nes | No bad/overdump label | `4d6668821a2fdcafa224585a87a35ddd53ccd44f9ef7090f1888a5cb254e3e70` | INCONCLUSIVE |
| M0000-000744 | Ice Hockey (J) (FDS Hack).nes | No bad/overdump label | `34a4eb4ca459f55d213b379af073b5e4cd2e323ce2354d609750b656344a7b36` | INCONCLUSIVE |
| M0000-000769 | Jackie Chan (J) [hFFE][b2].nes | Bad dump only | `9c3ec7fb1089ab4831a9c61f9fea2079deadeac099cc6388ae967771ada9a9d4` | INCONCLUSIVE |
| M0000-000771 | Jajamaru Gekimaden - Maboroshi no Kinmajou (J) [hFFE].nes | No bad/overdump label | `4fbc91e2ca581752e2811891ab9d55acae8db0742fcf458d9dbb7945d4c0bcce` | INCONCLUSIVE |
| M0000-000773 | Jarinko Chie - Bakudan Musume no Shiawase Sagashi (J) [hFFE].nes | No bad/overdump label | `1e6d495b4e79ac92151e6655585e08836f78a4db63b34797a3c6086857b82197` | INCONCLUSIVE |
| M0000-000777 | Jet Fighter Z by Damage X (PD).nes | No bad/overdump label | `f8f4e1a41b6ca092505705f943d651e214043adede4e7ff8ef8b5ec8bad83d0a` | INCONCLUSIVE |
| M0000-000778 | Jetfire (Macross Hack) [o1].nes | Overdump only | `5f8fd4901fc13532bf919a5e729564b7ef49010c3261ace0faabdb86257292c6` | INCONCLUSIVE |
| M0000-000780 | Jikuu Yuuden - Debias (J) [hFFE].nes | No bad/overdump label | `3b8cb584953259658a3b5e0fb5f2842b2f6f513cf43c96eb0baaf81933c5b9ce` | INCONCLUSIVE |
| M0000-000783 | Jongbou (J) [o2].nes | Overdump only | `05490342ab53d77fe114568386cfcc76de8f84d6719bf9a76e604c1887ec3dcb` | INCONCLUSIVE |
| M0000-000789 | Jumpy Demo (PD).nes | No bad/overdump label | `caefffc990a2786e68943d091065108fe0b5972cfce8700601d56ff90755105b` | INCONCLUSIVE |
| M0000-000790 | Junk Demo (PD).nes | No bad/overdump label | `6a21ce50cf80bbc04b41ef15470f2c30f4e535ba6588edc3c2e571b4e9cecca2` | INCONCLUSIVE |
| M0000-000796 | Kanshakudama Nage Kantarou no Toukaidou Gojuusan Tsugi (J) [hM03][o1].nes | Overdump only | `5d9b8d6cfb11b6a8748516bd9e92c220458ecbe51bc4ac14b3da8d4f2fcbaeb6` | INCONCLUSIVE |
| M0000-000805 | King Fuher (Kung-Fu Heroes Hack).nes | No bad/overdump label | `f2d07aa5d4df69eaf7b770098baeb8cdfa79ce107ece9b194e1c00f53cb22882` | INCONCLUSIVE |
| M0000-000806 | King Koopa (Mario Bros Hack).nes | No bad/overdump label | `51fa69f6223fa5351f72cea53971f0831f34049d4ca26a9f8a1859fef52944b8` | INCONCLUSIVE |
| M0000-000808 | King's Knight (J) [o1].nes | Overdump only | `8a185924211bb7c1b73a6558263fa2f54eaf8a379e2c26792dd2e91140a00755` | INCONCLUSIVE |
| M0000-000837 | Last Armageddon (J) [b1].nes | Bad dump only | `76612713d8194a4012767b46aa2e7c1253e709bf9b17d962902a6355dbe81ca5` | INCONCLUSIVE |
| M0000-000838 | Layla (J) [o2].nes | Overdump only | `88d20d7a3b078806db8c2ee56723f06903eac73c9867149b2275d1b7dc5ce512` | INCONCLUSIVE |
| M0000-000862 | Lost Levels 2, The (V03-07-2000) (SMB1 Hack).nes | No bad/overdump label | `ea0d71f810b00903ba6fdfa57d2352d886fca6686993396ea88551e2af1135c4` | INCONCLUSIVE |
| M0000-000893 | Lupin Sansei - Pandora no Isan (J) [hFFE].nes | No bad/overdump label | `b4a7615957a0a94d3470d1f9b8a363c1a05f4503af026015119c994e3d00c693` | INCONCLUSIVE |
| M0000-000905 | MMX Demo (PD).nes | No bad/overdump label | `0747fa7e9e0c0f17298dc6195517d5c28357452eed9fe4000014867c51e82ba0` | INCONCLUSIVE |
| M0000-000918 | Magic John (J) [b1].nes | Bad dump only | `bd39c708823ddd270ff4a6ba875bdbce384e70294640c140b9bcc45d9ee99839` | INCONCLUSIVE |
| M0000-000935 | Mahjong (VS) (Player 1 Mode).nes | No bad/overdump label | `3d6d571f9997fe75029a5424b6d95222c7de9a6ffb3c77fe33124b28c9ba9f03` | INCONCLUSIVE |
| M0000-000936 | Mahjong (VS) (Player 2 Mode).nes | No bad/overdump label | `e7da5a83c3cd5b7628e359bbf419ee9cd869e7ba0371af32c2f721d03fd100fb` | INCONCLUSIVE |
| M0000-000937 | Mahjong (VS) [a1].nes | No bad/overdump label | `4c61d81ef5cf4c95707d5e4987b470e3bbe41799b26638942b0aa9a5e3ee2e19` | INCONCLUSIVE |
| M0000-000938 | Majou Densetsu 2 - Daimashikyou Galious (J) [o3].nes | Overdump only | `af7fdbf8386397530dadbc496a61a576f02a5e38275fea4ff07d972899500aa4` | INCONCLUSIVE |
| M0000-000954 | Marc McGuire Bros (SMB1 Hack).nes | No bad/overdump label | `e430f4b68ffe7fdd1748bc593753636120092e26160e7f1ad4fb3083646133fc` | INCONCLUSIVE |
| M0000-000966 | Mario Ball (SMB1 Hack).nes | No bad/overdump label | `f8287ef111d5181334f61012c9f85eef552d95dddc174793c389b3b4f4ffad8e` | INCONCLUSIVE |
| M0000-000991 | Mario Knight 1 (SMB1 Hack).nes | No bad/overdump label | `dd1323f313ff2e73b8cfb802bd652832fe287f5a8ea209d78c66960d401d0bca` | INCONCLUSIVE |
| M0000-001024 | Mario W-256 (SMB1 Hack) [b1].nes | Bad dump only | `8be7504ae97d3c8f062561530a8fa31669b5cc96f2fc7efe918e21b274031051` | INCONCLUSIVE |
| M0000-001026 | Mario W-256 (SMB1 Hack) [b3].nes | Bad dump only | `c8073aec9ecee9d207af95cc50fda7f7c4b4fad97d4231e6b0007246d304435c` | INCONCLUSIVE |
| M0000-001037 | Mario and Luigi (SMB1 Hack) [a1].nes | No bad/overdump label | `b6d33248ed57f8574b3b05b0c6c4184e2bb1d8b8b9b92ac26ae7ed6fe6d1c770` | INCONCLUSIVE |
| M0000-001042 | Mario's Castle (SMB1 Hack).nes | No bad/overdump label | `369db1338ee3be44f6c115df3a3e064dfd33f2d6c9440f587206ad4661548262` | INCONCLUSIVE |
| M0000-001055 | Mashou (J) [p1].nes | No bad/overdump label | `8612da35620a195c92960a1212be3f61b21d809ddd11d9445520dffe43a689ac` | INCONCLUSIVE |
| M0000-001058 | Matendouji (J) [hFFE][b1].nes | Bad dump only | `89b94749dfd9d3102699b4b77244fc32a35cedeada8aaff7c9625fcd72ad339b` | INCONCLUSIVE |
| M0000-001061 | Maze Demo (PD).nes | No bad/overdump label | `04d9108f16e43470d30bae375471e0aa18a178adab3be470d5f3985dc59fc922` | INCONCLUSIVE |
| M0000-001087 | Minelvaton Saga (J) [hM04][a1].nes | No bad/overdump label | `ac8892d8f45bef53bbe7c7f4562a4711cafc0099fd7870f67dfcd11586fbc9e5` | INCONCLUSIVE |
| M0000-001090 | Moero!! Juudou Warriors (J) [hFFE][b1].nes | Bad dump only | `16755f5877f9c47f02febbd1fc7404ffad3e20f96da5bb236325db5c4a54a781` | INCONCLUSIVE |
| M0000-001091 | Money Game, The (J) [b1].nes | Bad dump only | `992f978570d2d969aa93f8341251bf4744e3781f6d18f800b6c17f8c5cb3f08c` | INCONCLUSIVE |
| M0000-001095 | Mortal Kombat Bros (SMB1 Hack) [a2].nes | No bad/overdump label | `e37975e8bce0d43725b253bea127375e036d31f2415358d3d119639c9123f958` | INCONCLUSIVE |
| M0000-001101 | Mouser (Beta 1.0) (PD) [a1].nes | No bad/overdump label | `6f60fdb4aac370edbdb90501ac2021b11330b427dd47f7ec2170318ccf3e43ee` | INCONCLUSIVE |
| M0000-001102 | Mouser (Beta 1.0) (PD).nes | No bad/overdump label | `40bf806b2cf9021b8d6f4ae5a367fd5d6d94780010af4077c4409d789c425c37` | INCONCLUSIVE |
| M0000-001126 | NESmas '03 by Mic (PD).nes | No bad/overdump label | `12dff501f3fcfa6f6cc60e73b46521d9ce86377c35fd3630124707102f368e99` | INCONCLUSIVE |
| M0000-001127 | NEStress (PD) [a1].nes | No bad/overdump label | `971783427c1c52fcffb93c79a6962b165d4b6859fd6accc44ba78958a1f3c09b` | INCONCLUSIVE |
| M0000-001154 | Ninja Kun - Ashura no Shou (J) [o3].nes | Overdump only | `9e3a2accd0554c8931871fed3ca04e55ff058034e7def1289071a93603c8e8f9` | INCONCLUSIVE |
| M0000-001156 | Nintendo Test Cart (U) [b1].nes | Bad dump only | `b4c046a8bb30077e33968c3463070d73564af9978584ebfd3c367c9f89965f16` | INCONCLUSIVE |
| M0000-001168 | Odd Mario (SMB1 Hack) [o1].nes | Overdump only | `e501e1f67f6c53df4bae4ccf674fac04a45d1b0120a08cd950d126aed07cca9d` | INCONCLUSIVE |
| M0000-001169 | Odd Mario (SMB1 Hack).nes | No bad/overdump label | `7cbc324365af3c154115a81e7be567b90afc0fcfe0c32d84810472846ac2e371` | INCONCLUSIVE |
| M0000-001180 | Our Demo (PD).nes | No bad/overdump label | `bacf87a0b1e784b281ab0739888febf74bbdd79008b228d43e0d01411336f0bf` | INCONCLUSIVE |
| M0000-001181 | Our Demo NEW1 (PD).nes | No bad/overdump label | `f39690a841aa1f819bae562ba24093b2548ec8d7baa49379f0b669aa6221a2db` | INCONCLUSIVE |
| M0000-001182 | Our Demo NEW2 (PD).nes | No bad/overdump label | `ec3fd26ca5644585603c37f586f299e545fd714a65e39123f90eaf8abd072e2e` | INCONCLUSIVE |
| M0000-001183 | Our Demo NEW3 (PD).nes | No bad/overdump label | `b4495d38aab0f1a3837a7f12c67a3b708656d2f96686171451ef156f78e50a73` | INCONCLUSIVE |
| M0000-001185 | PCM Demo (PD).nes | No bad/overdump label | `33220ac0d2c33c8a349f6fe63f7bf4f3d64035672a4fc366502d9ab88a308da0` | INCONCLUSIVE |
| M0000-001189 | Paaman - Enban wo Torikaese!! (J) [b1].nes | Bad dump only | `38a8dd8d296ff5adb49e2cfd9d3af10d48b176a68cf33069f3f3c6c6b9bb8a9a` | INCONCLUSIVE |
| M0000-001218 | Palamedes (J) [p1].nes | No bad/overdump label | `ebdce06184f43cd93daa13f5f50b4c90800157ca76a7ea619a4cf8585136c5e9` | INCONCLUSIVE |
| M0000-001220 | PasoFami Demo 2 (TwinBee) (PD).nes | No bad/overdump label | `3341e1506174087e2f67b80ba6030af92c17093363d2ce24ccd14ff49e255215` | INCONCLUSIVE |
| M0000-001221 | Peach & Daisy - The Royal Quest (Alpha) (SMB1 Hack) [o1].nes | Overdump only | `ee2d86fddf2dc04f8dd6b4d8158c1bf3cd2d2216f6119c039002634451a49411` | INCONCLUSIVE |
| M0000-001222 | Peach & Daisy - The Royal Quest (Alpha) (SMB1 Hack).nes | No bad/overdump label | `dacdfeb8d9289f816a01b33b400604dd6bb6b8922ec8c03413e56f59c2c34a8c` | INCONCLUSIVE |
| M0000-001233 | Pikachu Bros V0.2 (SMB1 Hack).nes | No bad/overdump label | `7981aba38e0f87f54a0341f6234a0714499b378301b0eedc13edc48dbe122889` | INCONCLUSIVE |
| M0000-001234 | Pikachu Bros Vx.x (SMB1 Hack).nes | No bad/overdump label | `f7c53d63c50827ccaaf3a9ed0bc8966a2209bd39173bc116e30e25e17cb36869` | INCONCLUSIVE |
| M0000-001251 | Platoon (U) (PRG0) [b4].nes | Bad dump only | `fa2c6233d18493764bb644aa2b602e605aa0be357992ca2e98e589cbe38d0336` | INCONCLUSIVE |
| M0000-001264 | Pooyan (J) [p2].nes | No bad/overdump label | `7fa30354dcd74cf897fe9832c067542fbff4e14cf1bf16b30a1cb3c7e670c2b2` | INCONCLUSIVE |
| M0000-001267 | Popeye (JU) (PRG0) [T+Ger].nes | No bad/overdump label | `de0116eae71c94c43062134ec43172b69fcc78824d846a35a1f9bfb155cb5bb0` | INCONCLUSIVE |
| M0000-001273 | Popeye (JU) (PRG0) [o1][T+Ger].nes | Overdump only | `6d9b9d3d3585b392c95fb0bf8cdb5b4276ba7e2214028860d3cba52ba07f0aa9` | INCONCLUSIVE |
| M0000-001284 | Portopia Renzoku Satsujin Jiken (J) [h1].nes | No bad/overdump label | `ba119a0f69556f8109ef717d31e73ce48f553fd092ccb6ac300cdd1c29aa93e5` | INCONCLUSIVE |
| M0000-001286 | Portopia Renzoku Satsujin Jiken (J) [h3].nes | No bad/overdump label | `75cf874ba0c347e6a213f3c7e8b0d8c798c55ade1d0d6e4fc3b730fafedd869c` | INCONCLUSIVE |
| M0000-001290 | Pro Action Replay (E) [!].nes | No bad/overdump label | `2016ec641bee31ee2ab586ef60ae5034064111ce09ebbf117b2d2b7a9e03f333` | INCONCLUSIVE |
| M0000-001291 | Pro Action Replay (No Cart Present) (U) [!].nes | No bad/overdump label | `58435f44b3f550ef5b28399c529f0fe08a81390f5885ff10ce9333ac1314d5ad` | INCONCLUSIVE |
| M0000-001292 | Pro Action Replay (Rev B) (U) [!].nes | No bad/overdump label | `aab07891196a3875e384b843145f2212d49232545bca6bd14771defc6fd8e77a` | INCONCLUSIVE |
| M0000-001293 | Pro Yakyuu - Family Stadium '87 (J) [b1].nes | Bad dump only | `5f548af6a28f985c71258fa0abcff58c6f1f4cad3b31f3c0bb0844b04d056c14` | INCONCLUSIVE |
| M0000-001294 | Pro Yakyuu - Family Stadium '87 (J) [b2].nes | Bad dump only | `a389a8dd0f4fdea2aa1aa8a64cff1481e4e78bf4f232e502836f5f524d4558eb` | INCONCLUSIVE |
| M0000-001300 | Punk Bros (SMB1 Hack).nes | No bad/overdump label | `7021a3ff38a19c5371a5514bd2f751f53f9e44be7d07662d34011ebed68bb15e` | INCONCLUSIVE |
| M0000-001308 | R.C. Pro-Am (E) (PRG0) [b1].nes | Bad dump only | `3768b04731a09b0f9a83d12ab0f3a3774eee95cd9d2aff62637e126f84a44575` | INCONCLUSIVE |
| M0000-001322 | Rambo (J) [b2].nes | Bad dump only | `8a6a89279012acb5d92d2a3a2c0ee149425e852f61897a3d7b344b3298fe1092` | INCONCLUSIVE |
| M0000-001323 | Rambo (J) [o2].nes | Overdump only | `a0260331537938810bb321b742730d8e47a85d2d69f889daca2d81f13d4b100c` | INCONCLUSIVE |
| M0000-001324 | Rampage (U) [hFFE].nes | No bad/overdump label | `934a4467b718bfd652c249ea110c921b25303bcfed284192514a3b0876137440` | INCONCLUSIVE |
| M0000-001356 | Rockman 3 - Dr. Wily no Saigo! (J) [hFFE][b1].nes | Bad dump only | `82dc8fa876264ab2ec47c1a568f8455a913a56062218393efc883ec3b92d5f9b` | INCONCLUSIVE |
| M0000-001357 | Rollerball (J) [b1].nes | Bad dump only | `0b757dfa68f07aab31e326b2a2184d558af4aae3ee5bb713d3de9875e9fc37df` | INCONCLUSIVE |
| M0000-001358 | Rolling Thunder (J) [b3].nes | Bad dump only | `2d9965d9fc0bfc4d9276dfd88d026a22487c789bb903aa80142723e1d8e2bf12` | INCONCLUSIVE |
| M0000-001359 | Romancia (J) [p1][b1].nes | Bad dump only | `1f057dafd6a5b2460fba8697c38ef985bc5b8053e03d5fd5e55614f9bca0fe45` | INCONCLUSIVE |
| M0000-001376 | Saiyuuki World 2 - Tenjoukai no Majin (J) [hFFE][p2].nes | No bad/overdump label | `3bc5c24011831db316122a2405b6f7e0dccfd511c39190754988cc31a14edd41` | INCONCLUSIVE |
| M0000-001378 | San Guo Zhi (As) [hFFE].nes | No bad/overdump label | `6f1c9fda3688a240931a82ea737b4d9a0f7859b8fdad8d1dd83ba34334ed3407` | INCONCLUSIVE |
| M0000-001379 | Sansuu 3 Nen - Keisan Game (J) [hM03][o1].nes | Overdump only | `b3b385d7962b703bc61b2cac5594229822522252f3598bc7ea391dd35b16c8e9` | INCONCLUSIVE |
| M0000-001393 | Seikima II - Akuma no Gyakushuu (J) [o2].nes | Overdump only | `b6c7fc4b8174a14c510b13c474c038bcf61862a7bc635f7c7e0fd88bacc00e1c` | INCONCLUSIVE |
| M0000-001394 | Seirei Gari (J) [hFFE][b1].nes | Bad dump only | `ba1de49d2312940b29e2f8bae05e928ea37a786a86f7b828eabb42fb8ce33e4d` | INCONCLUSIVE |
| M0000-001395 | Sesame Street 123 (U) [b2].nes | Bad dump only | `ff4d5fd2348f3fef9f5efd833e60dc5a0988acca46f1beffea5fc5f82acf29fe` | INCONCLUSIVE |
| M0000-001413 | Sky Shark (U) [hFFE].nes | No bad/overdump label | `548bd9ab988fb28ae34a9bea8263deed536fff499a8a900fc98cb6035075fd34` | INCONCLUSIVE |
| M0000-001449 | Sprite 0 Test by Damian Yerrick (PD).nes | No bad/overdump label | `1447ca2b5088a97c47d255ca764424ce5db605517d31f93d21652969715bea6d` | INCONCLUSIVE |
| M0000-001490 | Stars SE Demo (PD).nes | No bad/overdump label | `8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0` | INCONCLUSIVE |
| M0000-001494 | Super 1000000-in-1 [p1][b1].nes | Bad dump only | `533b80707317051dae75b87f5b79e37400b8171f2b2ab3dc13be6d2bb9edd1ba` | INCONCLUSIVE |
| M0000-001512 | Super Ball Bros (SMB1 Hack).nes | No bad/overdump label | `ba9d8034ee1c7a258c53b6697b6b43f85d22d2d8983480b2b24c3cfba9dbb616` | INCONCLUSIVE |
| M0000-001521 | Super Bovine Battle (Final) (SMB1 Hack).nes | No bad/overdump label | `163bae53018d7b98ee98bd11e5aebe4671e9ce297bf85b55b6a66b4f6cf7a3be` | INCONCLUSIVE |
| M0000-001547 | Super Fucked Up Bros (SMB1 Hack).nes | No bad/overdump label | `81140b9089db3362d88d38218a2d600713a32d86ae155af89d29a5e52d8c26fa` | INCONCLUSIVE |
| M0000-001616 | Super Mario Bros. (JU) (PRG0) [b1].nes | Bad dump only | `1081020db7885fc70477d56d1661f017f3af1057ddd467664298493a646c36ab` | INCONCLUSIVE |
| M0000-001649 | Super Mario Bros. 2 (J) (FDS Hack).nes | No bad/overdump label | `7458c17eda715ba0b0d8b278ff91c16c636536fbe4d060bfb6f5153496a29767` | INCONCLUSIVE |
| M0000-001675 | Super Odd N Crappy Mario Bros (SMB1 Hack).nes | No bad/overdump label | `2cd55ed4c7e740fa188f891afc3313058f8f51b3659e6f2287e7403f962b2610` | INCONCLUSIVE |
| M0000-001691 | Super Trent Bros (SMB1 Hack) [o1].nes | Overdump only | `98095f2ee80e3ded5506eb01dbf69038654911fe8ace166bb514252e7f8fd87b` | INCONCLUSIVE |
| M0000-001692 | Super Trent Bros (SMB1 Hack).nes | No bad/overdump label | `93642f17acb23cfec4d48debe9f0477d455e09b4d0cb4e909df7921f75beff59` | INCONCLUSIVE |
| M0000-001703 | Takahashi Meijin no Bouken Shima (J) [b7].nes | Bad dump only | `bb51ddd6d7b9dc7481ae22ce26352de5fec4fef230d8e2a03bf2f2e850d4e50e` | INCONCLUSIVE |
| M0000-001713 | Tenkaichi Bushi - Keru Naguuru (J) [hFFE][b1].nes | Bad dump only | `55cf2c57a06caf731bc1f2bef9409ea0cdb38c2e03e35121ada9984402f1b3df` | INCONCLUSIVE |
| M0000-001728 | Tennis (VS) (Player 2 Mode).nes | No bad/overdump label | `b94000f717a591ed8ae78c0829f12c7b18f794dcc2fd0977be6fe4587ee5c6f4` | INCONCLUSIVE |
| M0000-001731 | Tetris (J) [o2].nes | Overdump only | `26d3de0651743741004496cd42ee3a5bdf6d9fcecb59247c54c98fca5be3b63e` | INCONCLUSIVE |
| M0000-001755 | TwinBee (J) (FDS Hack).nes | No bad/overdump label | `758340262a62e48517fccb5f53e6dcfa59947ca2b5ac7126f3884e452ad9a3d1` | INCONCLUSIVE |
| M0000-001763 | Unknown Demo (PD).nes | No bad/overdump label | `cab6df4b80db3aabce1cfe1a0b0d4a7548412e226f1ff4603e843bb49c067e04` | INCONCLUSIVE |
| M0000-001765 | Unknown Multi Cart 5 [p1].nes | No bad/overdump label | `1588e972698803fcbc8cb0d90592508545b79f68886d380f24b7278ca7e37f57` | INCONCLUSIVE |
| M0000-001766 | Unknown Multi Cart 6 [p1].nes | No bad/overdump label | `8af918fd8396cd61ff9336784a733a45c2735e002d7a8c0cad17e0ce712a4e79` | INCONCLUSIVE |
| M0000-001767 | Unknown Multi Cart w-Back to the Future [hFFE][p1].nes | No bad/overdump label | `fbafc596b8c080009e66aca08f6fe142b258a512f77e5304eb16322d112032de` | INCONCLUSIVE |
| M0000-001768 | Unknown Multi Cart w-Gremlins 2 [p1].nes | No bad/overdump label | `ccd1ed63ae181704ce9d1ea0f5ed6c66ea011ea0271e26092a34dcc1324ef98c` | INCONCLUSIVE |
| M0000-001769 | Unknown Multi Cart w-Pac-Man [p1].nes | No bad/overdump label | `50a7d45d557342d2bbe5395c135a6047d7816c7acd2b4b9d0e32b4bf451aec7e` | INCONCLUSIVE |
| M0000-001770 | Unknown Multi Cart w-Pac-Mania [p1].nes | No bad/overdump label | `bf5b884647adc66f1ef3dd983d9ce6458ecb12ee4a986baaba426b32e6f65149` | INCONCLUSIVE |
| M0000-001771 | Unknown Sachen Cart (Sachen).nes | No bad/overdump label | `63a33784ba6a9bd28110c48a9bded185d1987ea19d53f1b1a928db46ac25b8dc` | INCONCLUSIVE |
| M0000-001776 | Urban Champion (JU) [b3].nes | Bad dump only | `6ed59c47fd474b3b419d77c2411d605fa09db3703a0801f993d68da1b00c06f4` | INCONCLUSIVE |
| M0000-001785 | Valkyrie no Bouken - Toki no Kagi Densetsu (J) [b2].nes | Bad dump only | `ee3cbda79de6cde97e96f95193bfa3bdde1a3aaafc0aadd738c1f1b548b18f78` | INCONCLUSIVE |
| M0000-001786 | Venice Beach Volleyball (U) [b1].nes | Bad dump only | `ce1953d455b8de62178700a4961155c24d659e666772389c68b00ebab5c5bb75` | INCONCLUSIVE |
| M0000-001822 | Wing of Madoola, The (J) [h2].nes | No bad/overdump label | `15ec961082c4fee302a4d0cb20e713e3d212c31353e3d086dc9af7f7ef568db3` | INCONCLUSIVE |
| M0000-001823 | Wizardry - Proving Grounds of the Mad Overlord (J) [hFFE].nes | No bad/overdump label | `47ebf9eac09541b328725e2c8951fd9540ded439a72eeea7960870866ced036c` | INCONCLUSIVE |
| M0000-001838 | Wrecking Crew (VS) (Player 1 Mode).nes | No bad/overdump label | `e96049b3ffda0a3d72006780a7dbf17c416824713be93b45b251972399719099` | INCONCLUSIVE |
| M0000-001839 | Wrecking Crew (VS) (Player 2 Mode).nes | No bad/overdump label | `30dc9f96de04f314126248a1d6e6c9f87916591c3f3439922040821359078fa7` | INCONCLUSIVE |
| M0000-001844 | Xevious (U) [b1].nes | Bad dump only | `6d32c3f6433d9dc01a02ae0a1535c7c61ea5df81d5a37c94fbf015205d6644d9` | INCONCLUSIVE |
| M0000-001847 | Xing Ji Wu Shi - Super Fighter (As) [b1].nes | Bad dump only | `f882e29efd1a700041b494f661b932e0fdc1d3090aae69365a7ae7b5df29cd44` | INCONCLUSIVE |
| M0000-001853 | Yang Jia Jiang - Yang's Troops (As) [b1].nes | Bad dump only | `4360b3b130946696b63e81eceb3fea634eff496cda88eb184781553fb34aa6c0` | INCONCLUSIVE |
| M0000-001860 | Yie Ar Kung-Fu (J) (V1.4) [b5].nes | Bad dump only | `6cc796d6a272563d6a2aa30cb4bec5ad4c4ac1b747acf0d8b92973dc122ad91b` | INCONCLUSIVE |
| M0000-001870 | Zero Pong V3.0 by Zero-Soul (PD).nes | No bad/overdump label | `5768edd28da11bf6b61d1f2f9025db4f6e2a7a17d97bfdb1882414f7c8d0d738` | INCONCLUSIVE |
| M0000-001872 | Zhan Guo Qun Xiong Zhuan (As) [b1].nes | Bad dump only | `0c6a0153cdba67812169e239f3d0b0074e8bbf4fbaf49123a2361bc8e2ea472e` | INCONCLUSIVE |
| M0000-001874 | Zhong Guo Xiang Qi (Chinese Cheese) (Unl) [b1].nes | Bad dump only | `4056a38a2e1336429cca3ed40dd38af641dc47b40c93e21b3a077a8ef349f1d9` | INCONCLUSIVE |
| M0001-000005 | 24-in-1 [p1].nes | No bad/overdump label | `2dda0af1fd0a007801927ec7c0c8cd3adf03df715cd9e3c18e3d32664bf5c982` | INCONCLUSIVE |
| M0001-000006 | 24-in-1 [p1][a2].nes | No bad/overdump label | `a87c10fa44c81ce263f948694f1766dd0cb9ca5d629c6105faf7416ff6598106` | INCONCLUSIVE |
| M0001-000007 | 24-in-1 [p1][a3].nes | No bad/overdump label | `9220317f47917d985c294f330948454321786c1f2d7a0e07b90ec5c23c35029c` | INCONCLUSIVE |
| M0001-000011 | 3D Block [p3].nes | No bad/overdump label | `74fccb8faa22b58bdb3e41f4eab0f56ec8569e9a4a5f915838e8d806402b07c5` | INCONCLUSIVE |
| M0001-000036 | Abadox (U) [b3].nes | Bad dump only | `af1243029e1ebfaf97d45c7ceba03743a2bced928c03dcbeca7b97450b4abd13` | INCONCLUSIVE |
| M0001-000055 | Advanced Dungeons & Dragons - Dragons of Flame (J) [b1].nes | Bad dump only | `6bc0c1e1c5dae0f205749ce1aefc816c1b7a328ffa55371d08b40570d4d69834` | INCONCLUSIVE |
| M0001-000059 | Advanced Dungeons & Dragons - Heroes of the Lance (U) [b1].nes | Bad dump only | `36d504b241db00d9061b7169e000b41e656de15423e88296e3acc78fd877781f` | INCONCLUSIVE |
| M0001-000060 | Advanced Dungeons & Dragons - Heroes of the Lance (U) [b2].nes | Bad dump only | `b445588e55d865e6451c38c0a2a991128aa88f1e45348d3ce8077a40fb55297b` | INCONCLUSIVE |
| M0001-000061 | Advanced Dungeons & Dragons - Heroes of the Lance (U) [b3].nes | Bad dump only | `e5aaca4db9e35405e3c1a1479e1631464c81ad23b844f9257ebeb67f13a91fdf` | INCONCLUSIVE |
| M0001-000062 | Advanced Dungeons & Dragons - Heroes of the Lance (U) [b4].nes | Bad dump only | `f76f7f8d31384d4d52b73dcd2f41b0a909bca3b94067b5920068df583857038a` | INCONCLUSIVE |
| M0001-000078 | Adventures of Bayou Billy, The (U) [b1].nes | Bad dump only | `f4c7369ec8885a11b568d76ddf637a1f36a71a960037150c2e4e2bd732b12bc0` | INCONCLUSIVE |
| M0001-000134 | Ai Sensei no Oshiete - Watashi no Hoshi (J) [o1].nes | Overdump only | `14b141bfe7a676e3cad72b9a1abbe1ca647c1f2eab5f993092367d86f15e2461` | INCONCLUSIVE |
| M0001-000178 | All-Pro Basketball (U) [b7].nes | Bad dump only | `facd035f30d736c4c2d6287fcf643634a3920b3f5722b4eff6b12be88e1424f6` | INCONCLUSIVE |
| M0001-000179 | All-Pro Basketball (U) [b8].nes | Bad dump only | `3084131b0762ee0b6cb7fdb2bdf97365b7af07189a4604b5a926b785a0dacf9f` | INCONCLUSIVE |
| M0001-000180 | All-Pro Basketball (U) [b9].nes | Bad dump only | `ee1d9601329219ba4cb5f8cc181210408456894282c8414f8fa91b6aeb7495cc` | INCONCLUSIVE |
| M0001-000197 | Ankoku Shinwa - Yamato Takeru Densetsu (J) [b1].nes | Bad dump only | `4240a918903e92dc6974d49154ed215874be5d4db5247a90076841297dd106ef` | INCONCLUSIVE |
| M0001-000228 | Attack of the Killer Tomatoes (U) [b3].nes | Bad dump only | `03842edc4e3840d95fa8b41d72110c89cf2b1cd0e91c2f9296459b74f4874ffd` | INCONCLUSIVE |
| M0001-000229 | Attack of the Killer Tomatoes (U) [b4].nes | Bad dump only | `f8159ba5f745e4f793005226113589ac46ccf6b2fa58dd15fe914f0fbce2c469` | INCONCLUSIVE |
| M0001-000230 | Attack of the Killer Tomatoes (U) [b5].nes | Bad dump only | `006470056df71d339034e25ae63fd7b03b1dc82c312196518666eff939558aa5` | INCONCLUSIVE |
| M0001-000231 | Attack of the Killer Tomatoes (U) [b6].nes | Bad dump only | `1f800d8147e906c3f571a661557229942e78e3102306bee52a38ab9656233730` | INCONCLUSIVE |
| M0001-000233 | Attack of the Killer Tomatoes (U) [o2].nes | Overdump only | `9535ba852cfa3b412fb4e30825ebf8989cf215864d402f632288f236556d3b12` | INCONCLUSIVE |
| M0001-000242 | Bad News Baseball (U) [b2].nes | Bad dump only | `55aaaa80c7270a7d250a9f296aead0b89350b0f0e7a48b3e427608199b20e871` | INCONCLUSIVE |
| M0001-000248 | Baken Hisshou Gaku - Gate In (J) [b1].nes | Bad dump only | `90388126a5766307c3790fef2e06b4192d79d92b8ab78d343bc931baffac6ba7` | INCONCLUSIVE |
| M0001-000272 | Barker Bill's Trick Shooting (U) [b2].nes | Bad dump only | `a18170d049db0998547472bcf35a4b452f800c38d1f17f51c1c32ff6ad5fa29a` | INCONCLUSIVE |
| M0001-000375 | Bio Miracle Bokutte Upa (J) [hM01][b1].nes | Bad dump only | `cc98e46abe60d180ca6bf9e78a560297f6ebe03cecfff89ebe17ed9516acd6b1` | INCONCLUSIVE |
| M0001-000389 | Blaster Master (E) [b1].nes | Bad dump only | `ab7eb55d407e73cb5b102c7a82101a1d35e3ad97eeea9ef153f3736da51b4150` | INCONCLUSIVE |
| M0001-000390 | Blaster Master (E) [b2].nes | Bad dump only | `101265cc7c2a51e06f29f4c04ceedc9ffe53cd3dee112674108500737eed9459` | INCONCLUSIVE |
| M0001-000395 | Blaster Master (U) [b2].nes | Bad dump only | `0ae62a58134987e3f4e093db726fc8960bc03a437c96c7556e91aa8b08da6bb5` | INCONCLUSIVE |
| M0001-000396 | Blaster Master (U) [b3].nes | Bad dump only | `170edba55eaf05c324f133b0c59f95da42de5527a521edb788fd9951f3a3c815` | INCONCLUSIVE |
| M0001-000488 | Bugs Bunny Fun House (U) (Prototype) [b2].nes | Bad dump only | `574850c15b1f885a170aed960d4f06284d4ae1a9a5104a8259394b3cfaf14a24` | INCONCLUSIVE |
| M0001-000536 | Castlevania II - Simon's Quest (U) [b5].nes | Bad dump only | `5355c5a6c00e984b6be5a74c1b8ca3304c5c2be7aa0c5f2cbf204ce45f6cea6f` | INCONCLUSIVE |
| M0001-000541 | Castlevania II - Simon's Quest (U) [bb].nes | Bad dump only | `0a61ba38f90cec1d3c09dbcb4959ca3167aa2e1f9a0d0d8b1e020bb9917b662d` | INCONCLUSIVE |
| M0001-000683 | Daiku no Gen San 2 - Akage no Dan no Gyakushuu (J) [b2].nes | Bad dump only | `f5ce7ae429018026ac8197030e73f9fe2e4d2f90fcd7384f03679881aacd4fa0` | INCONCLUSIVE |
| M0001-000775 | Dezaemon (J) [T-Eng0.6a_AGTP].nes | No bad/overdump label | `d615ccd887572b47ae12ab10f3fc03a8755b5d6099fe5f74defb1a8d764d273a` | INCONCLUSIVE |
| M0001-000786 | Dig Dug II (J) [o2].nes | Overdump only | `1b8953d1115eb0b16b02ed5e813808ff343a792f9bc4275dd7bd8f77e6dc3344` | INCONCLUSIVE |
| M0001-000793 | Donald Land (J) [b1].nes | Bad dump only | `e6c5018bb4fb6397b090b8098d1730ec8e6654d81f6981c1b3a706463a434422` | INCONCLUSIVE |
| M0001-000817 | Double Dragon (U) [b2].nes | Bad dump only | `7c921ade4d77d5a50f0b0948dc1dcb31e617eb0b0c1fd58ba796656e808480a8` | INCONCLUSIVE |
| M0001-000818 | Double Dragon (U) [b3].nes | Bad dump only | `3d279072d968b2ae84b00f84bbd1d2d3d2e07b4df1bad1064e2f58715c478c5e` | INCONCLUSIVE |
| M0001-000864 | Dragon Ball Z II - Gekishin Freeza!! (J) [b2].nes | Bad dump only | `b18d0c3bad600bb8bde141413e6afcdbe1a43297c9d05b980ec0739f347fb7b6` | INCONCLUSIVE |
| M0001-000877 | Dragon Quest III (J) [b1].nes | Bad dump only | `66bf84e9704e40104a14a66f9c14e1bd1566dec6405ae80178f615d8d2395bf2` | INCONCLUSIVE |
| M0001-000879 | Dragon Quest IV (J) [b1].nes | Bad dump only | `f7f2755b3255756fd55938e6c983b2e2cf943075dca62f0fa1e690c07c065986` | INCONCLUSIVE |
| M0001-000881 | Dragon Quest IV (J) [b3].nes | Bad dump only | `d97ce43cc7c98d7b4b58d1f59984fc438914fa97384efd56532b63f0b9a3cad0` | INCONCLUSIVE |
| M0001-000911 | Dragon Warrior III (U) [b1].nes | Bad dump only | `075eaea608fbc87d9113b83358e797ceb72f7c08c87ac248a60ef04526ee2a77` | INCONCLUSIVE |
| M0001-000912 | Dragon Warrior III (U) [b2].nes | Bad dump only | `edf5aef667681719e5fbfa1d134541eddf8cd173e9cb4ed43a684a3fc934bab7` | INCONCLUSIVE |
| M0001-000914 | Dragon Warrior III (U) [b5].nes | Bad dump only | `3cfaedf6aed5ff52aa70edaba1a33f5e4efa90f2d9b3632e0491e1fd17585477` | INCONCLUSIVE |
| M0001-000915 | Dragon Warrior III (U) [b6].nes | Bad dump only | `754f17e09da75b619cb5b620915d7226b6fd669041cc61b0368e093ae678210a` | INCONCLUSIVE |
| M0001-000920 | Dragon Warrior IV (U) [b1].nes | Bad dump only | `f8a922923ed1ac67515f76c24f560a8b9d5fabe039b0bbed51072d27a420f2e4` | INCONCLUSIVE |
| M0001-000924 | Dragon Warrior IV (U) [o4].nes | Overdump only | `91f0208b8dc7dc2b1dddca6d97d8bc1874805b73d2d7278316d2fe8376933e1e` | INCONCLUSIVE |
| M0001-001029 | Faxanadu (U) [b1].nes | Bad dump only | `1d8f3338019524eeffaa0962c61f8cde39b4a14c17a7b7dfb6098a2128692872` | INCONCLUSIVE |
| M0001-001055 | Final Fantasy (J) [b2].nes | Bad dump only | `caa5fca4c9820cf1bdf6363dccf108dfa22b376f7349919e4b150c442de5b709` | INCONCLUSIVE |
| M0001-001057 | Final Fantasy (J) [b4].nes | Bad dump only | `8ae01cacee40ea1d26eaa1d596df36d6905f96bd53620ef652bef4dc107fb58f` | INCONCLUSIVE |
| M0001-001058 | Final Fantasy (J) [b5].nes | Bad dump only | `b3b523b28eee65277a552bf26d055816d9207a045de934cb6a732eccef775fb7` | INCONCLUSIVE |
| M0001-001074 | Final Fantasy (U) [T+Spa100%_PaladinKnights].nes | No bad/overdump label | `77e7f8d7e7322c272ea8032c3ab0d6ec199afd27ef292e40af183d73dbb08e58` | INCONCLUSIVE |
| M0001-001118 | Final Fantasy II (J) [T+Eng1.03PasoFami_Demiforce].nes | No bad/overdump label | `eae728d8bb61814b962f48ba63ff9a06a3736d0617bf29a37bbe55c434861525` | INCONCLUSIVE |
| M0001-001144 | Flying Warriors (U) [b1].nes | Bad dump only | `56ded4def7937337eca4cf0d902ed45ea8504e5e3938fa42344c0a3820b89866` | INCONCLUSIVE |
| M0001-001157 | Galg (J) [b2].NES | Bad dump only | `929eeb294661b6b1af6efb781dd1b7712e2e7118b89905021e714f26c952b363` | INCONCLUSIVE |
| M0001-001159 | Gambler Jiko Chuushin Ha 2 (J) [b1].nes | Bad dump only | `8d20eaceef49af011def902e17a89717193290c6b479b8c2adf9b109e832e7cd` | INCONCLUSIVE |
| M0001-001167 | Garfield - A Week of Garfield (J) [h1].nes | No bad/overdump label | `42328f812d6d46350197a4ec011256f6f2f8f2281d706c77cc0037f9659307e7` | INCONCLUSIVE |
| M0001-001218 | Golf Grand Slam (U) [b4].nes | Bad dump only | `b5dbd899a4fcf73e607889462f648d3f04aa825e5838ac7aeffc80b0ca962bc0` | INCONCLUSIVE |
| M0001-001254 | Guevara (J) [b1].nes | Bad dump only | `e0223268b44cb908eabc4f7ff20e8d76afd71e6e8031cd6491a038acffea534b` | INCONCLUSIVE |
| M0001-001255 | Guevara (J) [b2].nes | Bad dump only | `82f14816944d70603f8a35c73a50a69a5da9e80139c16e13da3ba61c7d22e931` | INCONCLUSIVE |
| M0001-001256 | Guevara (J) [b3].nes | Bad dump only | `74e2f78db09d39b849e633d7a1082e449a709e836afb99ddd7e83aaa3c9ed4c5` | INCONCLUSIVE |
| M0001-001266 | Harlem Globetrotters (U) [b1].nes | Bad dump only | `ceb85fcef27f9df61f47e8d1afb5bad0ddc02cea6c1c9d834b6a523f572c4504` | INCONCLUSIVE |
| M0001-001267 | Harlem Globetrotters (U) [b2].nes | Bad dump only | `83caedec29f5d52034a808bef3a95434c422ae22ecd42792b25a780c9f4a6445` | INCONCLUSIVE |
| M0001-001272 | Hatris (U) [b1].nes | Bad dump only | `7f05cb20812d4c602f134fc0c2688e352042e0bdc6480aefe72284e04c93401b` | INCONCLUSIVE |
| M0001-001305 | Hitler no Fukkatsu - Top Secret (J) [T+Chi].nes | No bad/overdump label | `39d25922328d33e322eb3c606914daee70863ee313270d97acd47d1243393db0` | INCONCLUSIVE |
| M0001-001306 | Hitler no Fukkatsu - Top Secret (J) [T+Chi][a1].nes | No bad/overdump label | `590b632e14eac39f425771a5055739b5ff8d033074f80d828012cde62d5fe665` | INCONCLUSIVE |
| M0001-001374 | Igo - Kyuu Roban Taikyoku (J) [o1].nes | Overdump only | `03db2f9012f705fcf593ad2a030d8e8788989d10225b63e88a9f28b6971fd619` | INCONCLUSIVE |
| M0001-001389 | Ikari III (J) [b1].nes | Bad dump only | `075be4b0dc8cec785d65d307b053241ab94beb5404987aa1fd95cac8a4818b80` | INCONCLUSIVE |
| M0001-001390 | Ikari III (J) [b2].nes | Bad dump only | `178aed050a9da5febc203ec1729148092ab09534e25abfd4359e5dd75f432099` | INCONCLUSIVE |
| M0001-001392 | Ikari III (J) [b4].nes | Bad dump only | `819aad93cc8e3840cf25c9693d2e48d7ec4d5aa3fbbb3fedf2c742db3b7e4466` | INCONCLUSIVE |
| M0001-001395 | Ikari III - The Rescue (U) [b1].nes | Bad dump only | `e647afed9c5c0766279864e4862f2bc305da45b586b5a2f519a2002393740d22` | INCONCLUSIVE |
| M0001-001396 | Ikari III - The Rescue (U) [b2].nes | Bad dump only | `ef8386558830df47742112e3cfe403d08b390e52f6e87ed1f83ed414c5188fee` | INCONCLUSIVE |
| M0001-001397 | Ikari III - The Rescue (U) [b3].nes | Bad dump only | `bacbe2a91357df16bdffdfc46347b0192ebf081e909b635222219bbe4144626a` | INCONCLUSIVE |
| M0001-001398 | Ikari III - The Rescue (U) [o1].nes | Overdump only | `16cc1e7d83da0442f8a1f4647a66a4280fa4dbf5128055f76e9a86c857ef4223` | INCONCLUSIVE |
| M0001-001399 | Ikari III - The Rescue (U) [o2].nes | Overdump only | `a0e87540231e8dfd3868907ce58bafbea995a4d9b221603137f9aae918628054` | INCONCLUSIVE |
| M0001-001413 | Insector X (J) [hM01][b1].nes | Bad dump only | `fd668396e46f8a259b1fcc23331670446385b962298bac01dc490f1f1ce5b07e` | INCONCLUSIVE |
| M0001-001414 | Insector X (J) [o1].nes | Overdump only | `6faecddcd2e046b7e93c896cb7dd96c86eac4b0349ab752c17a5af88b907e233` | INCONCLUSIVE |
| M0001-001443 | Kaettekita! Gunjin Shougi - Nanya Sore! (J) [b1].nes | Bad dump only | `4a1f8ba62e96a3926e7fc5be126e225f107a3a7a5db5afae2669b9fb6351106a` | INCONCLUSIVE |
| M0001-001494 | Kujaku Ou (J) [b1].nes | Bad dump only | `141d7c771d196e5340204cc52928999d4815b8a57c571dae514b807c76712555` | INCONCLUSIVE |
| M0001-001495 | Kujaku Ou (J) [b3].nes | Bad dump only | `d324c71b5a0362c257a77bdc54ca5d6776125669583118bf40d3b24dfe39db4c` | INCONCLUSIVE |
| M0001-001498 | Lee Trevino's Fighting Golf (U) [b1].nes | Bad dump only | `840c536afc072389fd45546e2a59ae9d98077fec0bfd1e33f8787baaf2b68d5a` | INCONCLUSIVE |
| M0001-001577 | Magic Darts (U) [b1].nes | Bad dump only | `e73c44f191e9cd925f00427aa86b4a8a2be824bd7f098defbe7c6baa7a4004ea` | INCONCLUSIVE |
| M0001-001578 | Magic Darts (U) [b2].nes | Bad dump only | `fde9dec24f5ac67ab2a0f6ffb3691df080b3556d8790ed00006ac5f8f8ef9d00` | INCONCLUSIVE |
| M0001-001604 | Majin Eiyuu Den Wataru Gaiden (J) [b1].nes | Bad dump only | `651b674386f76ce78cb1554a760f7e97dea912eda474c23aaf3bcfe91ab69bc9` | INCONCLUSIVE |
| M0001-001737 | Mirai Senshi - Lios (J) [b1].nes | Bad dump only | `e943ed685c5d58e51be48f415cefb3a8357f70b8ab333cc4b5e46c40240614a8` | INCONCLUSIVE |
| M0001-001778 | Mother (J) [b1].NES | Bad dump only | `01d4b7c6985417681eb4c9dbb5875cb044c78b973e4a5463bf6849064e210b78` | INCONCLUSIVE |
| M0001-001857 | Ninjara Hoi! (J) [b2].nes | Bad dump only | `d9d8bfba5a0ec436d4fbd10b485e803c5494a9b2560e16699610de3601070886` | INCONCLUSIVE |
| M0001-001990 | Pyramid [p1][b1].nes | Bad dump only | `51b4cf02d07723be04c48d5a05109c8f2485407fb10f987a64fb3a4a518df731` | INCONCLUSIVE |
| M0001-002011 | Racket Attack (U) [b3].nes | Bad dump only | `20949da1464279ff8e3a8ca82eb3ae1a8764c616e5c4cf8641cd957ad76bed64` | INCONCLUSIVE |
| M0001-002013 | Racket Attack (U) [b5].nes | Bad dump only | `e2f98582c272cc999f86531cddc9b8c937129b8d856804819530a26a4689f70a` | INCONCLUSIVE |
| M0001-002022 | Rad Racer (U) [b1].nes | Bad dump only | `3da100d9a23c838be121aa5484ffd2baed3fe4a5dfee74ac32e7909a6070ac18` | INCONCLUSIVE |
| M0001-002048 | RoadBlasters (U) [b4].nes | Bad dump only | `861f84960358202d31b8649c2cf7498cc9c8ff8e80efbf7cf928a15ef960c29b` | INCONCLUSIVE |
| M0001-002135 | Satsui no Kaisou - Power Soft Satsujin Jiken (J).nes | No bad/overdump label | `a005c39d19629150004c90c4b98485a888d494e3987a065696822f0b15440c8a` | INCONCLUSIVE |
| M0001-002136 | Scroll Demo (PD).nes | No bad/overdump label | `b64d32acfbb60015a3f9956392bf0ad6e64c8c891f662483eb981c81c5dc82c2` | INCONCLUSIVE |
| M0001-002170 | Shingen The Ruler (U) [b2].nes | Bad dump only | `c96da478ad3f5c9e8ffe24818214d063fa98ead48e25b75425c8e0a2cf68c6ab` | INCONCLUSIVE |
| M0001-002183 | Shoukoushi Ceddie (J) [b2].nes | Bad dump only | `1ecc6cd661c461fbba418f68edae39ef3f2369156c6d508cf08086da43c5189c` | INCONCLUSIVE |
| M0001-002201 | Skate or Die 2 - The Search for Double Trouble (U) [b1].nes | Bad dump only | `c5c3b042901a2f88f152e4df7dbf6f22c7fc984743580083997791d3e7182fe0` | INCONCLUSIVE |
| M0001-002204 | Skate or Die 2 - The Search for Double Trouble (U) [b4].nes | Bad dump only | `04b1fbf92c6c15176b21a2922677b11441847dbe787ac10d646cbcebe9a684a1` | INCONCLUSIVE |
| M0001-002213 | Skate or Die 2 - The Search for Double Trouble (U) [be].nes | Bad dump only | `7973589be364319ed35b2e1d8a0d4a9a257c1d6a54bb8b20e4ea93f3e7adfe4c` | INCONCLUSIVE |
| M0001-002255 | Snoopy's Silly Sports Spectacular (U) [b2].nes | Bad dump only | `7082668537085da594f678d0d80e972ffc6aa1039546dc450dce810972d1c8b3` | INCONCLUSIVE |
| M0001-002256 | Snoopy's Silly Sports Spectacular (U) [b3].nes | Bad dump only | `55469922b37c44e310fd31e7feceb9cecf957f280e197fa0939ca8b8f88c2ec7` | INCONCLUSIVE |
| M0001-002257 | Snoopy's Silly Sports Spectacular (U) [b4].nes | Bad dump only | `ca5fd4e14e05a5f978e3ff628695a3cdbd66b4f9ff7ec597db008f0ff79275da` | INCONCLUSIVE |
| M0001-002260 | Snoopy's Silly Sports Spectacular (U) [o1].nes | Overdump only | `df4506c5a57ee263f994fe6f9ebde050244a488a27119c0fc08470853b83dae2` | INCONCLUSIVE |
| M0001-002280 | Sonic 3D Blast 6 [p1].nes | No bad/overdump label | `49c13548a2b62e62106112e45bd59b9c21d62f09b5f5e35bb9b3e47c3732b8a2` | INCONCLUSIVE |
| M0001-002291 | Square no Tom Sawyer (J) [b1].nes | Bad dump only | `68ad25b2fb1be92bf12b351b1de10111217eb6c04e992c06196141b4bbd4ea67` | INCONCLUSIVE |
| M0001-002296 | Stealth ATF (U) [b2].nes | Bad dump only | `5a5261b434805ae35b7ebd9fad955b60cfd6b4ac77e797eb3e4b3fff46588b03` | INCONCLUSIVE |
| M0001-002297 | Stealth ATF (U) [b3].nes | Bad dump only | `dd2aa2826a01d275c7de3271c6da9eefeade25bd8aa853b7bd577d2c3eb63772` | INCONCLUSIVE |
| M0001-002298 | Stealth ATF (U) [b4].nes | Bad dump only | `7a1f86d101e80564833e5d8de080978efc4e398864d9d4dc4976ce75b2f33e59` | INCONCLUSIVE |
| M0001-002299 | Stealth ATF (U) [b5].nes | Bad dump only | `3bad12dcf7666817e0dfb468d6381cf0e3cf2e9fffba06e7d32aa840e6196b6d` | INCONCLUSIVE |
| M0001-002322 | Super Black Onyx (J) [h1].nes | No bad/overdump label | `6c7ae881c9bc8e455d554eaa3dee63efc50139890cd53571827fa12348c73d05` | INCONCLUSIVE |
| M0001-002327 | Super Castlevania 2 V0.8 (Hack) [o1].nes | Overdump only | `6f63c50ba6fef3132b96b7b128679f8b43564c442422103e3fc0ead256c97b6d` | INCONCLUSIVE |
| M0001-002328 | Super Castlevania 2 V0.8 (Hack).nes | No bad/overdump label | `21089b9a58e430648eace4f2ccaaca4f2355103499a9d1408a74478fa9b7af64` | INCONCLUSIVE |
| M0001-002331 | Super Chinese 2 - Dragon Kid (J) [hFFE].nes | No bad/overdump label | `4cc82f7741a7badb8af541a3dad436de066a3cec6aeb46388c94db8ec0e51d5e` | INCONCLUSIVE |
| M0001-002388 | Taboo - The Sixth Sense (U) [b2].nes | Bad dump only | `05f8b0fb43f8a6d473a1745bd741fef847130c1d2fa3ab44f5be6fd1d1e429c2` | INCONCLUSIVE |
| M0001-002419 | Target Renegade (U) [b1].nes | Bad dump only | `933b75b55248904ed0b9fbbefa38248a950b686fe22d3a874987b0cb404a60f9` | INCONCLUSIVE |
| M0001-002427 | Tatakae!! Rahmen Man - Sakuretsu Choujin 102 Gei (J) [b1].nes | Bad dump only | `b91ac2e58077684f68bd5f9446791d7ab3f5d8304620e6a403f2e4109acc5834` | INCONCLUSIVE |
| M0001-002428 | Tatakae!! Rahmen Man - Sakuretsu Choujin 102 Gei (J) [b2].nes | Bad dump only | `37ec7e7b50b1e22c9a2a8e93c968f873a50ddd35cf07b00391cf04f70686ade2` | INCONCLUSIVE |
| M0001-002429 | Tatakae!! Rahmen Man - Sakuretsu Choujin 102 Gei (J).nes | No bad/overdump label | `0ad1e1d25245c3f7558c2ea95c697e3fc78fbd9c9cdec2df3ce4188dba6c9e86` | INCONCLUSIVE |
| M0001-002466 | Teenage Mutant Ninja Turtles (U) [b1].nes | Bad dump only | `52c33ea506646165df1328b42c58361bfbd375fdb667114494de2ff3f27dafff` | INCONCLUSIVE |
| M0001-002471 | Teenage Mutant Ninja Turtles (U) [b6].nes | Bad dump only | `4a1bc1c98031afb03d5b916d0503152964d68343eba0b3879018b43200c381fc` | INCONCLUSIVE |
| M0001-002472 | Teenage Mutant Ninja Turtles (U) [b7].nes | Bad dump only | `d8b60d741f2538093b2d1983d809c0d6a3b3d3467ecd212aa844e57d488932d7` | INCONCLUSIVE |
| M0001-002515 | Time Conquest (Hack).nes | No bad/overdump label | `19e637f77325753b5516caba83e1511cee77ca6a9d3ca026d5307d84e12f520b` | INCONCLUSIVE |
| M0001-002528 | Top Rider (J) [p1].nes | No bad/overdump label | `2ba98fe0cc1f583b0ae5dab22d85418dc0b314fbb38a39610c711eb4536c6854` | INCONCLUSIVE |
| M0001-002529 | Top Rider (J) [t1].nes | No bad/overdump label | `55923ca6b8b3a33e159cd8af49e76ea5f190262081a9e8dd7de7a642a6e93bbf` | INCONCLUSIVE |
| M0001-002555 | Triathron, The (J) [b2].nes | Bad dump only | `b856af90407018a5fd14c552ecbd086a0898ca73b919b7b11a5a3516a1ed8c21` | INCONCLUSIVE |
| M0001-002568 | Ultima - Exodus (U) [b1].nes | Bad dump only | `a042a711fee6865af05cc891d730ee31b3c177215c97ff49d920b3068ab2bfd2` | INCONCLUSIVE |
| M0001-002570 | Ultima - Exodus (U) [b3].nes | Bad dump only | `8e5ea3196f0baa9708a75cb25c279ee33d4b5887d24d4e0f4a0544812c4922ba` | INCONCLUSIVE |
| M0001-002571 | Ultima - Exodus (U) [b4].nes | Bad dump only | `855a88377a8e16a2a15178832b5cf7461a524095e6184918c2495a4b6869b9ce` | INCONCLUSIVE |
| M0001-002577 | Ultima - Kyoufu no Exodus (J) [b4].nes | Bad dump only | `d712a9466db6ef506770da8231fd2c2673e5a83035c95b5ed845d092b02efb22` | INCONCLUSIVE |
| M0001-002583 | Ultima - Warriors of Destiny (U) [b1].nes | Bad dump only | `5df54ff6164e88abaac31db64caebe0fb126dce55af669fa799237f507914938` | INCONCLUSIVE |
| M0001-002587 | Unknown Multi Cart 4 [p1].nes | No bad/overdump label | `f3eff3d6908a842c3c338ca22670baa8e06880f8e37d87d4a993a8aa99749f14` | INCONCLUSIVE |
| M0001-002616 | Viva! Las Vegas (J) [b1].nes | Bad dump only | `87136486398548f79e2dc2ddc4ab0c274b9bb6a98fe71bb6186de520b10367ab` | INCONCLUSIVE |
| M0001-002619 | WWF Wrestlemania (U) [b2].nes | Bad dump only | `2f303b0b0e35baec287fdd9d6168c1799ce1490a4ff9a221bceef92f16c1c151` | INCONCLUSIVE |
| M0001-002652 | Xenophobe (U) [b1].nes | Bad dump only | `b17f8504d7ee15207bc065c594bfe1cdd0800761df53c05f5204c5385f3a942b` | INCONCLUSIVE |
| M0001-002664 | Yo! Noid (U) [b4].nes | Bad dump only | `1def75e3c15701debd55dd3779410d40d601d31880dbc4be82c10f10863d14a5` | INCONCLUSIVE |
| M0001-002685 | Ys (J) [b4].nes | Bad dump only | `0829937c0e015da147aea756e31ffa00b27262c8476f21ee92e7a89684d64ded` | INCONCLUSIVE |
| M0001-002722 | Zelda II - The Adventure of Link (U) [b1].nes | Bad dump only | `863242ec41107c0140e109dbb1b18237b8af6e1c5435fe3caf31b8b7ce379e21` | INCONCLUSIVE |
| M0001-002723 | Zelda II - The Adventure of Link (U) [b1][T+Gre1.1_Lugia_13gr].nes | Bad dump only | `c62dbc93661bc88742e7885500cf53e99baf6c49e70a1648a5bcb0066e3cc2fb` | INCONCLUSIVE |
| M0001-002725 | Zelda II - The Adventure of Link (U) [b3].nes | Bad dump only | `ba0f85b22800d30005c801c5693aa5d532545ad240e40a8fe3c264acc145acb1` | INCONCLUSIVE |
| M0001-002746 | Zoids 2 - Zenebasu no Gyakushuu (J) [b1].nes | Bad dump only | `776cc0008422fb0f4cc03b939646239f2f0ac6ea72476b69a106c14d3ab1e7cb` | INCONCLUSIVE |
| M0001-002747 | Zoids 2 - Zenebasu no Gyakushuu (J) [b2].nes | Bad dump only | `52c0fd3d30764a4927418a5d278929f69eb6596aa30afaacbe6e09b5391baa99` | INCONCLUSIVE |
| M0001-002748 | Zoids 2 - Zenebasu no Gyakushuu (J) [b3].nes | Bad dump only | `2044bb687381aee51f567c31ee50e7d4ed49e9d05cf8f7701d523fbe2f9bf3e5` | INCONCLUSIVE |
| M0002-000075 | Attack Animal Gakuen (J) [b1].nes | Bad dump only | `3de61c1640d38ced3d7c5537b5046bcf428eeee3721c64a871ee37a3cd05905c` | INCONCLUSIVE |
| M0002-000249 | Daiva - Imperial of Nirsartia (J) [b1].nes | Bad dump only | `681dbe2824e87fbb11799e26c63d93e50ee0ad9006313dfa624809d4066d19e9` | INCONCLUSIVE |
| M0002-000258 | Densetsu no Kishi - Elrond (J) [b1].nes | Bad dump only | `9f13fcd0760bb1d89807d361b68ce8b169f47690daeb892b1c1321a5ff9123b4` | INCONCLUSIVE |
| M0002-000278 | Dragon Quest II (J) [a1].nes | No bad/overdump label | `1931cea700e5776a998084e712d5acef205054468d2108e8e407e29433d260b7` | INCONCLUSIVE |
| M0002-000283 | Dragon Quest III (J) [hM02][b1].nes | Bad dump only | `d6674e5a53ebe1dbf7d06bca367257ceda19b736c7a17dc3977782eab190665a` | INCONCLUSIVE |
| M0002-000284 | Dragon Quest III (J) [hM02][o1].nes | Overdump only | `88e2e3ff7215db815733c7c7a55e923ae7f82ffc489708aeaf5874d33198b378` | INCONCLUSIVE |
| M0002-000285 | Dragon Quest III (J) [hM02][o2].nes | Overdump only | `be193929c568d745be09265b14531e8ae8a836cd4b8a01bd20bc40287571aadb` | INCONCLUSIVE |
| M0002-000290 | Dragon Warrior III (U) [b3].nes | Bad dump only | `72ddaac3dd983c526170079a5812789b05a65f6dce65b7e75395f1b03a2084f3` | INCONCLUSIVE |
| M0002-000291 | Dragon Warrior III (U) [b3][o1].nes | Both labels | `f4f4470b2cdcd8120cc976fc0be632c49310edda0eeff12841148631af8bae28` | INCONCLUSIVE |
| M0002-000303 | Duck Tales (U) [b2].nes | Bad dump only | `d9906995147488670b7a73da22ba3a10e3d7fc69bc6c06f87e633b5ce16acd3d` | INCONCLUSIVE |
| M0002-000304 | Duck Tales (U) [b3].nes | Bad dump only | `132387b5e55939d1528bb243c9da25f9aecbade16dda722237f0f99d187e52a7` | INCONCLUSIVE |
| M0002-000339 | Final Fantasy II (J) [b1].nes | Bad dump only | `97cb95ab8f4c6422bce67ab84470927099d6a1ba1ab63be46675c49b259c9ad9` | INCONCLUSIVE |
| M0002-000340 | Final Fantasy II (J) [b2].nes | Bad dump only | `9ef89cd8ea91b1147823e781bdddae2b0f6d52ca87e583755e752cbb4df92803` | INCONCLUSIVE |
| M0002-000372 | Flight of the Intruder (U) [b1].nes | Bad dump only | `076433f2c473a8dbefa86e0bb44fcbb96fbf2bbc53484a7e3fa23bd373df4b92` | INCONCLUSIVE |
| M0002-000373 | Flight of the Intruder (U) [o1].nes | Overdump only | `c6f9a93eb3444ea1d749c2c0d402bce72b3da2ee7462c375f92a4f9228551f41` | INCONCLUSIVE |
| M0002-000417 | Guardian Legend, The (U) [b2].nes | Bad dump only | `ed16d443bc6cd04fec84e1255e9189295f710a31620154cc950bb67b6d6ee8de` | INCONCLUSIVE |
| M0002-000435 | Hana no Star Kaidou (J) [b1].nes | Bad dump only | `5122c6d6c8a9c1bbcd752bd38bfecaee763949f48c50c1966ce9a43cfdab8f3d` | INCONCLUSIVE |
| M0002-000436 | Hana no Star Kaidou (J) [b2].nes | Bad dump only | `b48925b50f9ff9b55bd9b75635c42ed95ff71b6f9dd6b5770a14312b6268706a` | INCONCLUSIVE |
| M0002-000470 | Hiryuu no Ken - Ougi no Shou (J) [a1].nes | No bad/overdump label | `bc9a0c1f88c986bf8f6a951591bfd3a7bf634594397299fdd272ab8f8235ed61` | INCONCLUSIVE |
| M0002-000472 | Hiryuu no Ken - Ougi no Shou (J).nes | No bad/overdump label | `bf1bf2268ac04141dc42e62c7ccaa37ea0b0dbac6524d597eef8bb0a954062c0` | INCONCLUSIVE |
| M0002-000486 | Hot Seat Harry by Memblers (PD).nes | No bad/overdump label | `b8594881fbdd7651df0dd1c3c80c1d2003ebaef814eba0fb8138ad6d1d9f053d` | INCONCLUSIVE |
| M0002-000517 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b1].nes | Bad dump only | `499fba3624301870e15976599c953c7f529e4389cc89f9c848b0ccd5e364f3ad` | INCONCLUSIVE |
| M0002-000518 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b2].nes | Bad dump only | `2ad2e8407cd8a3cdacda564e3e49d9a5c715445413958dc050f69bcfaa59ddb9` | INCONCLUSIVE |
| M0002-000520 | Jack Nicklaus' Greatest 18 Holes of Major Championship Golf (U) [b4].nes | Bad dump only | `c74c7cc8542a34d13bfccb915697cec097b1238153503c09e1ef9bc736bbfa87` | INCONCLUSIVE |
| M0002-000533 | Jesus - Kyoufu no Bio Monster (J) [hM02].nes | No bad/overdump label | `7f8199ac4d697862f9115e54018d39ed99349857db3f34eda7744c9720656d4c` | INCONCLUSIVE |
| M0002-000536 | Jesus - Kyoufu no Bio Monster (J) [p1][hM02][b2].nes | Bad dump only | `a91d09811c86edf2da6635a93bb0385a2f0bf8737514c03e747b825b3dca3e21` | INCONCLUSIVE |
| M0002-000547 | Jovial Race (Sachen) [b2].nes | Bad dump only | `b9cb468f88376a70e1c38a6af36442e527e2808e62f60ef3e9d6513af983618e` | INCONCLUSIVE |
| M0002-000562 | Klash Ball (U) [b1].nes | Bad dump only | `73a080a13fa8cd59f41e16288897e197d4e4bf9acd5151ca2c72937d35ec4ef8` | INCONCLUSIVE |
| M0002-000563 | Klash Ball (U) [b2].nes | Bad dump only | `df2af29a2643100e72d81010208c2d02ca8bc72e5220f443738a3d67a423c4d6` | INCONCLUSIVE |
| M0002-000614 | Magic Johnson's Fast Break (U) [b5].nes | Bad dump only | `7d65b57881342946101418a42d136cfb7be62b3aa7d1165506e73d17a4df1c6b` | INCONCLUSIVE |
| M0002-000622 | Majou Densetsu 2 - Daimashikyou Galious (J) [b1].nes | Bad dump only | `163a5ce3a7b61f019e52f719eac745d4af222766c9897436f976f3c136d1c4f5` | INCONCLUSIVE |
| M0002-000623 | Majou Densetsu 2 - Daimashikyou Galious (J) [b3].nes | Bad dump only | `0acc82c776174cbe767105b03541a1f54d1b23a93d1bc66295b80a19188d2bdb` | INCONCLUSIVE |
| M0002-000624 | Majou Densetsu 2 - Daimashikyou Galious (J) [b3][o1].nes | Both labels | `3e0c148767381f7f1649b373725fb654adea6a197439331b07edc309f8e26ddf` | INCONCLUSIVE |
| M0002-000645 | Mashou (J) [hM02][t1][b1].nes | Bad dump only | `80f3524e13939377fa5addfb98672115224f5283fd31631ede3e29e497e55a1e` | INCONCLUSIVE |
| M0002-000666 | Mega Man (U) [b2].nes | Bad dump only | `a7aa143f94ada56963a6be829b707228c8cad287bec0874dd2b36c6084d5432f` | INCONCLUSIVE |
| M0002-000668 | Mega Man (U) [b3].nes | Bad dump only | `ceabe164b228a3fd1f98d6d99a2463ab9ccd59b0468706d36c3d861fe7638928` | INCONCLUSIVE |
| M0002-000669 | Mega Man (U) [b4].nes | Bad dump only | `f840a9d70136f90dc151501878282bad7b31c1bd6ce48e53d0e35c598029b0f0` | INCONCLUSIVE |
| M0002-000712 | Mottomo Abunai Deka (J) [b1].nes | Bad dump only | `9e8596c2a9ceee23ea33a8a468f31dec9f5d0c1f2dceb93c555e155801dbc664` | INCONCLUSIVE |
| M0002-000713 | Mottomo Abunai Deka (J) [b2].nes | Bad dump only | `865b8631899e114d67e01afca1583e6c690227fb8fcdf173de976c30552898bb` | INCONCLUSIVE |
| M0002-000746 | Paperboy 2 (U) [b1].nes | Bad dump only | `edf53e697b4b49cb9a55766f781063795bd191bf77c87849f3fd8ade1f40acd6` | INCONCLUSIVE |
| M0002-000748 | Paperboy 2 (U) [b3].nes | Bad dump only | `ecf65c92acc0733e9e7e29843ff9d89be7561ba06ddff87ff821cd9f38c2a9f1` | INCONCLUSIVE |
| M0002-000754 | Prince of Persia (U) [b1].nes | Bad dump only | `09814e02a7f6830ac5f600aa24542614e00fcdb78ece06e50bea2e0f9b36de8f` | INCONCLUSIVE |
| M0002-000755 | Prince of Persia (U) [b2].nes | Bad dump only | `3281b522fd34f22f15dc3f2cf60cb680b1ed431b5a890fde6f69330a0bdd020b` | INCONCLUSIVE |
| M0002-000756 | Prince of Persia (U) [b3].nes | Bad dump only | `b392327db894f21b5acb5a77342d8ff20d6612f2e77f4603cb60422e97f57be1` | INCONCLUSIVE |
| M0002-000837 | Rush'n Attack (U) [T+Swe1.0_TheTranslator].nes | No bad/overdump label | `16516e5d9b087ccc6e4436883538eb061c66928b4956a551436b889fba9a46b0` | INCONCLUSIVE |
| M0002-000860 | Satsui no Kaisou - Power Soft Satsujin Jiken (J) [hM02].nes | No bad/overdump label | `908497fe785630457eef79f88a8cbc3c77c12f7bc8fbc5a44eed194aa8aa93f9` | INCONCLUSIVE |
| M0002-000865 | Section Z (U) [b3].nes | Bad dump only | `c85c73eb39097f9db57c9eb846f2d867e07fb0da1d0dd085ef1fd34cbeb19f74` | INCONCLUSIVE |
| M0002-000871 | Seirei Gari (J) [b3].nes | Bad dump only | `f11afd30a05a88c2aa25e3c3db2407628398df3c7b1fe12b7a7afad2f09be153` | INCONCLUSIVE |
| M0002-000876 | Senjou no Ookami (J) [hM02][b2].nes | Bad dump only | `f314c42f9de6607249a94c5ae187ce713ec208533a9afda41cc4b356fca316d4` | INCONCLUSIVE |
| M0002-000892 | Side Pocket (U) [o2].nes | Overdump only | `6a97827305cb8a4b781ca5021b0cc5ec2b9464a192dfcbf6949edecbea4d8f04` | INCONCLUSIVE |
| M0002-000941 | Super Momotarou Dentetsu (J) [p1][hM02].nes | No bad/overdump label | `e54294c591d9fd33d0113812de1723cef508352026b15325f44b62ca6346182b` | INCONCLUSIVE |
| M0002-000953 | Super Xevious (VS).nes | No bad/overdump label | `0d752afdf8179933c4c7e9be304db64b6af4937bce77a43b600fb20c92a8dc8c` | INCONCLUSIVE |
| M0002-000960 | Taiyou no Shinden - Asteka 2 (J) [hM02].nes | No bad/overdump label | `40ecfeab139dda52fd90ca4d120f969c7eb384854c05326eccd13b0081cf4c74` | INCONCLUSIVE |
| M0002-000961 | Taiyou no Shinden - Asteka 2 (J) [hM02][b1].nes | Bad dump only | `988e21c78cb91787aac8f1fa4b15ddb590e4b0a9f666ef2af65139a833ad6606` | INCONCLUSIVE |
| M0002-000999 | Top Gun (J) [b1].nes | Bad dump only | `37edb603279eed008d5615fbc71f4b64e028766dc6b479cd9c8fa6e86c4764c3` | INCONCLUSIVE |
| M0002-001017 | Trojan (U) [a1].nes | No bad/overdump label | `d9146b7782ee031c53ad8209c4a428ce1f09e0641d29fceb5120a8db15a364e6` | INCONCLUSIVE |
| M0002-001035 | Ultimate Stuntman (U) [b1].nes | Bad dump only | `872db4e7a8af0551d820d8f87a4c29b681a6b5dfce340fdecdf930f6450d1a20` | INCONCLUSIVE |
| M0002-001036 | VS Castlevania (VS) [b1].nes | Bad dump only | `47807d6cc472cffb880d3411ab9f2d3fc8c3dd392649787d34d230b166b2c0fc` | INCONCLUSIVE |
| M0002-001037 | VS Castlevania (VS) [o1].nes | Overdump only | `3df6e1f900b174c3e0f08991d4ca3948363e8513e33e32ce4a78b5b97a58681f` | INCONCLUSIVE |
| M0002-001042 | WWF Wrestlemania Challenge (J) [b1].nes | Bad dump only | `99ea6febf434c09abf3930b72f34c195a620b7328ecd14b77359e77f9d0550d3` | INCONCLUSIVE |
| M0002-001045 | Wall Street Kid (U) [b1].nes | Bad dump only | `2c3da5fb57dfd231967dfafa1f2f608deb90a89eaa7bff5fd6fd87b15dd586dd` | INCONCLUSIVE |
| M0002-001076 | Zombie Hunter (J) [hM02].nes | No bad/overdump label | `3f6cbf2c240f611cdaac6018bfad80bc42ebe7a1e78a18147520a02928bf2542` | INCONCLUSIVE |
| M0003-000001 | 1991 Du Ma Racing (As) [b1].nes | Bad dump only | `c21f4e3f1d589ef0355a3bb356ca40ec327dddc61854a25ff85ea040943d04c5` | INCONCLUSIVE |
| M0003-000050 | Atlantis no Nazo (J) [hM03][b4].nes | Bad dump only | `1cd17ed638b20b1ec80c13f7952a81f2041f358409edb11d9d28765dfe692e29` | INCONCLUSIVE |
| M0003-000070 | Battle Tank (U) [b1].nes | Bad dump only | `8f57e4bd80b348c873ccdbca875285592fbfe480ca46224873d79cf2db1aff4c` | INCONCLUSIVE |
| M0003-000163 | Dragon Quest (J) [b2].nes | Bad dump only | `3f791607660beef541ca0eae5f7df386fec62fb2be6a2956880b14e150cd78b9` | INCONCLUSIVE |
| M0003-000166 | Dragon Quest II (J) [b1].nes | Bad dump only | `377bf3cbfc764b2ea8bcccab5033081592c9633d29d796e31ef7302acdd39639` | INCONCLUSIVE |
| M0003-000183 | Family Computer - Othello (J) [b2].nes | Bad dump only | `11abf8385d73da8646dbdbc52dc988593e12a2b88913940a4d361894c617ddea` | INCONCLUSIVE |
| M0003-000196 | Firehouse Rescue (U) [b1].nes | Bad dump only | `c7b95bc0a7ec3e355936d36b9a34c3e00a871d150c3a4f6e1ae1ebf5407f6cbb` | INCONCLUSIVE |
| M0003-000279 | Hayauchi Super Igo (J) [p1][b3].nes | Bad dump only | `565d51c54b808e71bb7d3c0515e65597910de86d580bfd45d43b0c49e7645062` | INCONCLUSIVE |
| M0003-000280 | Hayauchi Super Igo (J) [p1][b4].nes | Bad dump only | `39d881194635712a7f6c7da873c9f9b4219b026d17320b513d8a5cdfa75b1005` | INCONCLUSIVE |
| M0003-000406 | Major League Baseball (U) (PRG1) [b1].nes | Bad dump only | `8539195196a0d2ec8e28c9b6c0f1021cfb3bcf3e231c9270a116f2dc56de4f27` | INCONCLUSIVE |
| M0003-000407 | Major League Baseball (U) (PRG1) [b2].nes | Bad dump only | `ea3703169b856b3cc1050b67f69c370cb6fb4abec0d1ace38a03873e1062a83a` | INCONCLUSIVE |
| M0003-000440 | Mindseeker (J) [a1][o1].nes | Overdump only | `45b341780e16e10d3445fa6cdb5b23f033cb41b3010808c686ec4d8b1eea2134` | INCONCLUSIVE |
| M0003-000481 | Orgada (TwinBee Hack) [b1].nes | Bad dump only | `ce398bb1183c907601854cc34d059a18c42d4cacd3bf3d02a1c1d5917a1efc07` | INCONCLUSIVE |
| M0003-000495 | Perfect Fit (U) [b1].nes | Bad dump only | `27afbefe5416bde066e108bfea0dd7a9aa519b2cef8f1d46ae95f0ab49abbc14` | INCONCLUSIVE |
| M0003-000571 | Soap Panic (J) [b2].nes | Bad dump only | `a8ee3cb584587a8c6a937038c0ca63860c9dd3ba44324850c67c97492d1e4894` | INCONCLUSIVE |
| M0003-000624 | Super Fighter Demo (PD) [b1].nes | Bad dump only | `735a7c69a12d3b845e5375dc5a7f25d013c9c5297e0ce5bbfc416d33ed3152df` | INCONCLUSIVE |
| M0003-000646 | Takahashi Meijin no Bugutte Honey (J) [b2].nes | Bad dump only | `e68214986eb139d8e2d90cbd9c388438ce678dfa1b021675b061f6c01163d46e` | INCONCLUSIVE |
| M0003-000669 | Thunder & Lightning (U) [b2].nes | Bad dump only | `15c70dbad8420f0da75c3cb7b44c74b3205cea64c5b4ca1e4172833bbbe713bb` | INCONCLUSIVE |
| M0003-000670 | Thunder & Lightning (U) [b3].nes | Bad dump only | `38b5ec0984f7d5bdd0338a67db045116eeb5b203c1d1a8384c2fc1d48fa3a0ad` | INCONCLUSIVE |
| M0003-000703 | TwinBee (J) [b1].nes | Bad dump only | `800c9ac9bf1f0ce636ae947fa84e8132de168b2c79859f4b8554f959434edf05` | INCONCLUSIVE |
| M0003-000705 | TwinBee (J) [h2].nes | No bad/overdump label | `9e6f7c234d4b1278e42ac2307d276efb43db0b2c11eb5f1130ec51ba5c247806` | INCONCLUSIVE |
| M0003-000706 | TwinBee (J) [h3].nes | No bad/overdump label | `a3d73492f7a44c0ec1603db746f9c6a421f7c47a032614c8207c5c80c7f4be0a` | INCONCLUSIVE |
| M0004-000001 | 1999 - Hore, Mitakotoka! Seikimatsu (J) [b1].nes | Bad dump only | `b233794a91fc4aa2ff13d227a06e96d21a83ea06c1950104492cd36901166c7b` | INCONCLUSIVE |
| M0004-000027 | Advanced Dungeons & Dragons - Hillsfar (J) [b2].nes | Bad dump only | `bc51b6f9ff2be71f97f14d39de60b1ff0da7071f57c006369afd2dd268b4f6f1` | INCONCLUSIVE |
| M0004-000039 | Adventures of Lolo 2 (U) [b2].nes | Bad dump only | `8d9dd3a9c05eee781653c4c027a184f6cab3bd5c1c21717416864a95d3853239` | INCONCLUSIVE |
| M0004-000044 | Adventures of Rocky and Bullwinkle and Friends, The (U) [b2].nes | Bad dump only | `d6ace224c919e7195fb879e8b66cc8063384f60bab527a5dc775846be7c5a56d` | INCONCLUSIVE |
| M0004-000054 | Ai Sensei no Oshiete - Watashi no Hoshi (J) [hM04].nes | No bad/overdump label | `7f93ab72cafe8c686d68475a94f11ae37a2743582fae4521fe45877df50d819b` | INCONCLUSIVE |
| M0004-000055 | Ai Sensei no Oshiete - Watashi no Hoshi (J) [hM04][b1].nes | Bad dump only | `a2a2c6e36acf591472dd3fbeaaa98dd1a2a40a6df10d63d781093b3fed12ecc6` | INCONCLUSIVE |
| M0004-000066 | Alien 3 (U) [b1].nes | Bad dump only | `e4777c574fc99325c3bb0b62c04d78875a51662b595731724ec04469ea3893ac` | INCONCLUSIVE |
| M0004-000067 | Alien 3 (U) [b2].nes | Bad dump only | `fe1a912f50e703641b043069660a8a4f25ef621dcbd13f65598cfcaca9d2838f` | INCONCLUSIVE |
| M0004-000068 | Alien 3 (U) [b3].nes | Bad dump only | `40cd2cbcf334473e702ebeb11077426c178b9700153bdb44748d8392313f05aa` | INCONCLUSIVE |
| M0004-000069 | Alien 3 (U) [o1].nes | Overdump only | `3d051ed972ad75ed6a5b1d3dba6bc524353a0c8757a7c8dd46c7f19718ce2c6c` | INCONCLUSIVE |
| M0004-000089 | Astyanax (U) [b1].nes | Bad dump only | `3894120a810e3a0d34f5b08c538c54ca49a8550992632680c7dc4ef3c9c622d3` | INCONCLUSIVE |
| M0004-000097 | Bad Dudes (U) [b1].nes | Bad dump only | `b229e44fcd92b4425086485e8dd1375f7fa3a649d5ca7d36144b9d97164d63f3` | INCONCLUSIVE |
| M0004-000098 | Bad Dudes (U) [b2].nes | Bad dump only | `0f078084cb06c8c05a3b9696fbd511157e4668162e244eb8600c1561883b0ee7` | INCONCLUSIVE |
| M0004-000099 | Bad Dudes (U) [b3].nes | Bad dump only | `f2954afca08daf99a695ac2c236d314f684a023c92bf9c1b1e329a03bac6954b` | INCONCLUSIVE |
| M0004-000100 | Bad Dudes (U) [b4].nes | Bad dump only | `1ffb162e086870d1ebf8dfc01d1e7d042587f84cb5bae25475b835b2e0120b51` | INCONCLUSIVE |
| M0004-000101 | Bad Dudes (U) [o1].nes | Overdump only | `201a5497bb57157873573b7dcddfcea277592a403bc0b891ee19a1de466cf9d4` | INCONCLUSIVE |
| M0004-000102 | Bad Dudes (U) [o2].nes | Overdump only | `b96cb0bdaf7b206ed3431404b41297c5dc0881bd88d76ba001aed049f3b87c13` | INCONCLUSIVE |
| M0004-000149 | Batman 3 [p1][b1].nes | Bad dump only | `c3444a5c48be5aebec25fdbd15975efe4c44b5368440d21a35a943a6dba2d58c` | INCONCLUSIVE |
| M0004-000151 | Batman 3 [p1][b3].nes | Bad dump only | `ed557b6b5d6475af8651c19300635f3a5984b27a172a53c4771d0ea978a50512` | INCONCLUSIVE |
| M0004-000152 | Batman 3 [p1][o1].nes | Overdump only | `a4ccfa60ecc24f54fdf2df6773c584891ed9cafa0b720c0c3a70de8916c54f41` | INCONCLUSIVE |
| M0004-000155 | Batman Returns (U) [b1].nes | Bad dump only | `02d8eb957d3b1b141cf48bd444f8cd26805c6c82328ede53f583fd039bd3fa95` | INCONCLUSIVE |
| M0004-000156 | Batman Returns (U) [b2].nes | Bad dump only | `e79a1f6dbe31a08fbf28f98ed3d40f2252b079d87592b1f0d22a518e3bbcebcf` | INCONCLUSIVE |
| M0004-000183 | Bloody City (River City Ransom Hack) [b1].nes | Bad dump only | `f8628be70c953c91de0dd4d1f25072a94b39192aedf8392c0d6012121421df65` | INCONCLUSIVE |
| M0004-000185 | Blue Marlin, The (J) [o1].nes | Overdump only | `2cd53a7a88847abb0ea92d6c5ad81a06cadd0dd7178beb805d29592974af1a70` | INCONCLUSIVE |
| M0004-000187 | Blue Marlin, The (U) [b1].nes | Bad dump only | `859f4be7185028d8be29585c518bfc49613464a2705039d7f9ae36f86d0d09c8` | INCONCLUSIVE |
| M0004-000188 | Blue Marlin, The (U) [b2].nes | Bad dump only | `f9c827be7f273c7a1a03249ac16b7a8ee20df7719b02d3566f7cd0286ef055d9` | INCONCLUSIVE |
| M0004-000189 | Blue Marlin, The (U) [o1].nes | Overdump only | `3b932b541e0b929e1c0e2c2067eb90531801218863a96d91924c82666f76aa90` | INCONCLUSIVE |
| M0004-000214 | Bram Stoker's Dracula (U) [b1].nes | Bad dump only | `f4f2a6e65854d03cc18d2886cc033c2aafd43484607339f4ce96ec44d2a030a3` | INCONCLUSIVE |
| M0004-000215 | Bram Stoker's Dracula (U) [b2].nes | Bad dump only | `375e6eb5ff5c7bb7b5b6f9e8d3e252844538fa9d4f56ff0e18d1a3a69a210438` | INCONCLUSIVE |
| M0004-000216 | Bram Stoker's Dracula (U) [o1].nes | Overdump only | `4bb5cde4f9221fd029e0054f370e412fdb4f482165492b384cc6cc235b8492a9` | INCONCLUSIVE |
| M0004-000237 | Bugs Bunny Birthday Bash (U) (Prototype) [a1].nes | No bad/overdump label | `2aeb4b9ae50f9b04c30f5abf9781d436df7dc7f4d0e7589866f829e1b1cf5c93` | INCONCLUSIVE |
| M0004-000238 | Bugs Bunny Birthday Bash (U) (Prototype) [o1].nes | Overdump only | `d43d9e8ee38056fd4f4bad7707c3ebf00d66399778f91d38023abef0c59a9aae` | INCONCLUSIVE |
| M0004-000239 | Bugs Bunny Birthday Bash (U) (Prototype).nes | No bad/overdump label | `df813c29049b422b95c450be84371dc816bda781610bdc968974252d5d447482` | INCONCLUSIVE |
| M0004-000253 | Capcom 30-in-1 [p1][!].nes | No bad/overdump label | `7374952867e1433c661234564943a1aff9aef925f9d01aac0a8adfc068fa7cb3` | INCONCLUSIVE |
| M0004-000273 | Captain Tsubasa Vol. II - Super Striker (J) [b3].nes | Bad dump only | `9ce82f7b05079ba0d5290af5352a85909018ad9891f00165c9172bc6bb26db3f` | INCONCLUSIVE |
| M0004-000274 | Captain Tsubasa Vol. II - Super Striker (J) [b4].nes | Bad dump only | `ef8c4196fa44e7476a880fa8c065d7d23bfc2796be52d92281a0ce0e0dc8485c` | INCONCLUSIVE |
| M0004-000307 | Cliffhanger (U) [b1].nes | Bad dump only | `e5ae05e93c1c5de347c79ad319d4359cf9272c2e4f7b3ecc8fe5ba6755d71569` | INCONCLUSIVE |
| M0004-000308 | Cliffhanger (U) [o1].nes | Overdump only | `706d43127da501162880a8b97f77b691a8682bb120c7e6dfa825d3c7e64df220` | INCONCLUSIVE |
| M0004-000319 | Colour 2001 Streetfighter II (Unl) [!].nes | No bad/overdump label | `0592e242609df48f025af9e591c015cac0f77a9f12be6ff1e05e7d86a44aa2c2` | INCONCLUSIVE |
| M0004-000335 | Cosmic Epsilon (J) [b1].nes | Bad dump only | `9a97709a5c2fdc13d12cf99ce42a3193e7c0f8ac0ed5db83a16fc767b9654b3d` | INCONCLUSIVE |
| M0004-000351 | Crystalis (U) (Prototype) [o1].nes | Overdump only | `4dbfa2f89943e728585e53e24dc717eff81a9e1a886484c2c5204c5da10f6c35` | INCONCLUSIVE |
| M0004-000387 | Defenders of Dynatron City (U) [b1].nes | Bad dump only | `ebf4e5c88cde54cbe672bf81895e488c3bd148cedde7a4fb709e0d4aeea18b16` | INCONCLUSIVE |
| M0004-000388 | Defenders of Dynatron City (U) [b2].nes | Bad dump only | `acece6d9c1d0c57d0d15eea3a25fe7b9b8af99dba816c7d69a300d16cf4b9b80` | INCONCLUSIVE |
| M0004-000389 | Defenders of Dynatron City (U) [b2][o1].nes | Both labels | `960ed80575dab693e620679d2f7ef7c938f87b58be768693f50d2f76d3deee64` | INCONCLUSIVE |
| M0004-000402 | Digital Devil Monogatari - Megami Tensei (J) (J) [hM04][b5].nes | Bad dump only | `88ecacbcf1341a5af682acef49ff086604d22593ba1619bab8e5aedb8a6414f8` | INCONCLUSIVE |
| M0004-000403 | Digital Devil Monogatari - Megami Tensei (J) [hM04].nes | No bad/overdump label | `fc0bababb91628fc1db711b60a03bc233aab6237774d40cbe308b4e4b645f134` | INCONCLUSIVE |
| M0004-000404 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b1].nes | Bad dump only | `c554829c10d1d6a84436f6faf3d3598ae64382e7d23caf1d5874f59c6f433540` | INCONCLUSIVE |
| M0004-000406 | Digital Devil Monogatari - Megami Tensei (J) [hM04][b4].nes | Bad dump only | `1903fbfa09d1dd9f53d07402e7c7ef22228f29fd8c445ddc1434b2ce8e60a66e` | INCONCLUSIVE |
| M0004-000407 | Digital Devil Monogatari - Megami Tensei II (J) [hM04].nes | No bad/overdump label | `31d9b9be6d8adcb2fd61f0af853d37a4b19a3a36543b444155a6d7dfd060fb7e` | INCONCLUSIVE |
| M0004-000422 | Doki! Doki! Yuuenchi (J) [b1].nes | Bad dump only | `3f49c47886de6e82e4fbfdd94146dfec194fc9f0ac16a548b05ecacc4f14603c` | INCONCLUSIVE |
| M0004-000423 | Doki! Doki! Yuuenchi (J) [b1][T+Eng1.1_NoTalent].nes | Bad dump only | `ff3e996a5dad7079dcc9502ea95400ab91fd1b1b2e5a7dade72c1fb952cd7adf` | INCONCLUSIVE |
| M0004-000424 | Doki! Doki! Yuuenchi (J) [b1][T-Eng1.0_NoTalent].nes | Bad dump only | `8dd15202bbb11dc21f21859c91d8a7e51e67479e5b3c51a669ca0d24cd6255cf` | INCONCLUSIVE |
| M0004-000425 | Doki! Doki! Yuuenchi (J) [b1][o1].nes | Both labels | `f08f5564190e49621f812d1f067992fe44f9ffe88c6a267fda3611104c1b8d7a` | INCONCLUSIVE |
| M0004-000426 | Doki! Doki! Yuuenchi (J) [b1][o1][T+Eng1.1_NoTalent].nes | Both labels | `ed14eb29790045564addf103322e2d7f8c3cfd510a094f60836fcd9c90c1dab3` | INCONCLUSIVE |
| M0004-000427 | Doki! Doki! Yuuenchi (J) [b2].nes | Bad dump only | `ce9b3be4beb615f5674ee39dc97ee288d1496f3b3f852bb866adafd0e84cb669` | INCONCLUSIVE |
| M0004-000447 | Double Dragon III - The Sacred Stones (U) [b1].nes | Bad dump only | `582b567382cc203df11f4012101a70598635e1665106ee2f8c1a3d6dc1441750` | INCONCLUSIVE |
| M0004-000451 | Double Dragon III - The Sacred Stones (U) [b5].nes | Bad dump only | `81179d472b943bb5a84b50dea9df169d03d627b575a6ec8e09260a1116dce0f8` | INCONCLUSIVE |
| M0004-000454 | Double Dragon III - The Sacred Stones (U) [o3].nes | Overdump only | `668b8e3aabb11175e9eff3ecd75b3b10f5715de97c98fd78371170ddb4fee447` | INCONCLUSIVE |
| M0004-000469 | Downtown Special - Kunio-kun no Jidaigeki Dayo Zenin Shuugou! (J) [b1].nes | Bad dump only | `da313953499c47dfa011f1dc3165447ba0c0c8182f24c1a366827ab229830727` | INCONCLUSIVE |
| M0004-000480 | Dragon Slayer 4 - Drasle Family (J) [b2].nes | Bad dump only | `eecd38abded96728eee8cfbd86a9b2dd12cef7b28ad66f3862757d947b72c8cf` | INCONCLUSIVE |
| M0004-000533 | Family Pinball (J) [hFFE].nes | No bad/overdump label | `d0b9de71cf860bc184e46ab0580262cb8d610c7569914dc542ea093b8036cc76` | INCONCLUSIVE |
| M0004-000534 | Family Pinball (J) [t1].nes | No bad/overdump label | `ed01347f2e800a56ffd0d085bac16d3f6cc4b9fea856557cd2c019d73abc9000` | INCONCLUSIVE |
| M0004-000536 | Family Tennis (J) [b1].nes | Bad dump only | `a8f4fc390c88950ca4196532e03f3a313f6ad90f76bdc806013f21f39662580d` | INCONCLUSIVE |
| M0004-000595 | Final Fantasy III (J) [b2].nes | Bad dump only | `166e647c9aa1dd63d0b0a2877013fad8a7f578ff4f93cb82986178b2ce812bd9` | INCONCLUSIVE |
| M0004-000609 | Fire Emblem (J) [hM04].nes | No bad/overdump label | `977569968c4122ee86a8d6c1fb6fbfe4ea6667fc3c34b24d464e188e2e36db42` | INCONCLUSIVE |
| M0004-000610 | Fire Emblem (J) [hM04][b1].nes | Bad dump only | `f30f42b68505741950f670f9997cff4a8f20c64296f987784e7b9c64e09f47df` | INCONCLUSIVE |
| M0004-000611 | Fire Emblem Gaiden (J) [hM04].nes | No bad/overdump label | `bd3a88876c4e578685860e1cc2116ba9bd3a92df6df3dc37e421a4e3a93f524e` | INCONCLUSIVE |
| M0004-000612 | Fire Emblem Gaiden (J) [hM04][T-Eng].nes | No bad/overdump label | `71436c4008d2278eb6d829af18821be2744a0dfb63ff0d74c6aeaf80a07ee91b` | INCONCLUSIVE |
| M0004-000647 | G.I. Joe (U) [T+Spa_Chilensis][b1].nes | Bad dump only | `61aaa826ec1fc61fa1d7cffcf08ca6c31513bed177fe50ab4a3034a6de9c31b4` | INCONCLUSIVE |
| M0004-000650 | G.I. Joe - The Atlantis Factor (U) [b1].nes | Bad dump only | `d330ce8d1d34e082de7e6bb8a2ef05d49bd20565fa8b448218cbb44b4450da09` | INCONCLUSIVE |
| M0004-000651 | G.I. Joe - The Atlantis Factor (U) [b2].nes | Bad dump only | `42601885da38caf3bf51809ced686f1cf1718708e3d8b46162eabbe558d26c3a` | INCONCLUSIVE |
| M0004-000655 | Galaxy 5000 (U) [b2].nes | Bad dump only | `bfe189d5ef6b003b9187786b0cbe665cfebbb5c12976fc5735f6b2cbc33046cf` | INCONCLUSIVE |
| M0004-000657 | Galaxy 5000 (U) [b3][o1].nes | Both labels | `dbd12e0939033613d33b13e5b2d900d07a407e04d276907b8b8617890fcb5811` | INCONCLUSIVE |
| M0004-000705 | Golf (JU) [b2].nes | Bad dump only | `c39a07cf287e9d843579ede0f6af1dac3c2f25da80ea26c153fe0ac661afaf15` | INCONCLUSIVE |
| M0004-000706 | Golf (JU) [b3].nes | Bad dump only | `42055f2e7f7bbda7e1c05bd83bbbd6d23e8dadaa8e73dfb546a6d401d9f88dbf` | INCONCLUSIVE |
| M0004-000707 | Golgo 13 - The Riddle of Icarus (J) [b1].nes | Bad dump only | `32c04438b3078c2ea37a9f6421c1ef3e4183e54851a0634d937ce692ea9947f4` | INCONCLUSIVE |
| M0004-000708 | Golgo 13 - The Riddle of Icarus (J) [b2].nes | Bad dump only | `ba70464bf3c4a1b6cc463262c59872f188630d4d3e12222b0e5ac4a7229fbfa1` | INCONCLUSIVE |
| M0004-000709 | Golgo 13 - The Riddle of Icarus (J) [o1].nes | Overdump only | `362ab2a658c878d076be6ba68d6b365467a7fe04a3143160927474ca1842eb1c` | INCONCLUSIVE |
| M0004-000712 | Gorilla Man, The (J) [b2].nes | Bad dump only | `6f10abf48bc3b028029b5fdac37be9cb95eaa609bca430a36a26539d706c4e50` | INCONCLUSIVE |
| M0004-000717 | Gradius II (J) [hM04][b1].nes | Bad dump only | `0375622d25125079f273f45f92dbd775cf05fbac5eef8ef2734b09d85890b3a7` | INCONCLUSIVE |
| M0004-000751 | Hissatsu Shigoto Nin (J) [b1].nes | Bad dump only | `f4912ffa8a660c80e65be8fff0bb09d8a392e311f274ba4537b8eb1ada00993a` | INCONCLUSIVE |
| M0004-000794 | Hunt for Red October, The (U) [b1].nes | Bad dump only | `6658933f23cc1a4ec826cff92a6e091597fc2e34d48a9528fa8736d64c2ff2e5` | INCONCLUSIVE |
| M0004-000795 | Hunt for Red October, The (U) [b2].nes | Bad dump only | `f3996165e4cf8446f88a97bcd17c442224665ccd94843cfd84598aa27abaf47c` | INCONCLUSIVE |
| M0004-000806 | Ikinari Musician (J) [b3].nes | Bad dump only | `578af4f31ad31534fd890c3b2e6459387d25d76b76906d98f28cfc1595c57cff` | INCONCLUSIVE |
| M0004-000848 | Jackie Chan (J) [b1].nes | Bad dump only | `d12904b3002763d40c8a07cea42f08c7863bfc3f39fbb33e4957f19f0afdabd2` | INCONCLUSIVE |
| M0004-000856 | Jackie Chan's Action Kung Fu (U) [b2].nes | Bad dump only | `9d9c00be4e1a13e33baa053b841490961ec0605522352fb8066806c2789d2334` | INCONCLUSIVE |
| M0004-000866 | Jarinko Chie - Bakudan Musume no Shiawase Sagashi (J) [hM04].nes | No bad/overdump label | `7c2c2c808f143fec35cefc88b54481304ac7a466d7e20e28d40361c1130a63c8` | INCONCLUSIVE |
| M0004-000871 | Jewelry Multi Cart [p1].nes | No bad/overdump label | `24dadd7dd415e9d6ebc55c3701e1cea7aa8bc58f6e14cceec89f9dbddfc1195f` | INCONCLUSIVE |
| M0004-000880 | Jovial Race (Sachen) [b1].nes | Bad dump only | `625a980379b2f69e4052772a139e4475c9e8894475902fb6adf908f9d7cd615e` | INCONCLUSIVE |
| M0004-000899 | Jurassic Park (U) [b1].nes | Bad dump only | `3184b150c6e5b2f12d2ba0ffb333d4a92492dd323359d9c12db572eee3c862b0` | INCONCLUSIVE |
| M0004-000904 | Juuouki (J) [b2].nes | Bad dump only | `87357d15b29ce6bdc3d86cbc3639fa0be5652677be4fddb59ba990571cbfc46f` | INCONCLUSIVE |
| M0004-000906 | Juuryoku Soukou Metal Storm (J) [b1].nes | Bad dump only | `9faf96a264fa3103d25049f83065755c7d50a9488858d7cbe0511cc6782159b9` | INCONCLUSIVE |
| M0004-000916 | Kabuki - Quantum Fighter (U) [o1].nes | Overdump only | `6ed9150bb2e1dc2dea9700112dc2a6f8a8842f3e1130dd7df38b27fab143ca36` | INCONCLUSIVE |
| M0004-000926 | Kaijuu Monogatari (J) [hM04].nes | No bad/overdump label | `668368c01bd5b32419edd81cd7a21ec7e2d3d576fb294b3f901ddd0652077238` | INCONCLUSIVE |
| M0004-000930 | Karnov (J) [b1].nes | Bad dump only | `f3036dbbcbcc79709bed5d2cfadf9e7948deb94be5f9d8cda1c922c40e910fda` | INCONCLUSIVE |
| M0004-000953 | Kick Master (U) [b1].nes | Bad dump only | `6ca71bc4f4779f26f2b519937c8723f7084472bda5a3b2e5a6f3afa281bdf649` | INCONCLUSIVE |
| M0004-000968 | King of Fighters 99 [p1].nes | No bad/overdump label | `83f4720296265365e7d8229b25a321119f96028fed0c28d194f90bd2130fd884` | INCONCLUSIVE |
| M0004-000969 | King of Kings (J) [hM04].nes | No bad/overdump label | `5901d5cb012a3d33b957e7de5ac209e52d3d0e5b22158121dfebd1d4a11b7eb2` | INCONCLUSIVE |
| M0004-000970 | King's Quest V (U) [b1].nes | Bad dump only | `c1e25ffe9ef51f719e5bc65bd5e798733c03466d31e4c0ce16a5fe7cb5c3d918` | INCONCLUSIVE |
| M0004-000971 | King's Quest V (U) [b2].nes | Bad dump only | `89b06365ea85cd8667ed0067f45baf2ef2450dbbcf2e5c11c9c0a18d0c3bdaa8` | INCONCLUSIVE |
| M0004-000972 | King's Quest V (U) [b3].nes | Bad dump only | `9cdab1f6c19cf3192fb4eb8644a8c572bb1783fea87b50646fa0ea99a19e9b0a` | INCONCLUSIVE |
| M0004-000973 | King's Quest V (U) [b4].nes | Bad dump only | `5054a9935d519772cbf63922e3bff7b2a49fbb11f3c1e354f6ff24ddc8c1dfb5` | INCONCLUSIVE |
| M0004-000974 | King's Quest V (U) [o1].nes | Overdump only | `61682e675bf9a26f3ddb56b6c7f7f611fc041c6048c7117f418c996e9edc9a69` | INCONCLUSIVE |
| M0004-000998 | Klax (J) [b3].nes | Bad dump only | `fc4332bc31533babfd14711e4f5381670870b655083ac884a506e00039487ee9` | INCONCLUSIVE |
| M0004-001041 | Last Armageddon (J) [h1].nes | No bad/overdump label | `fc72bc311e9ea9161fc293911e4ec8f01949515482caa3f86a24b1ad9b5a83cc` | INCONCLUSIVE |
| M0004-001074 | Little Ninja Brothers (U) [b2].nes | Bad dump only | `2041f87a04913ee5f92a63a5e49386b7e535af459ac976b62263026bc7b47e07` | INCONCLUSIVE |
| M0004-001085 | Long Zhu Ying Xiong (As) [p1].nes | No bad/overdump label | `f2fa5c9e40dc68e25fc9d9a4d5f2d5c9179c393d16c0d4e76f843aa17a6df981` | INCONCLUSIVE |
| M0004-001108 | Mafat Conspiracy - Golgo 13 (U) [b2].nes | Bad dump only | `e758d607826df948ab670f5c24d24b481435e9689045a3354309b07484e720ef` | INCONCLUSIVE |
| M0004-001109 | Mafat Conspiracy - Golgo 13 (U) [b3].nes | Bad dump only | `b7b0f0cbef7580e9ba264fd355706d41be4cca5b0c997d7376ce351d0d8c49b3` | INCONCLUSIVE |
| M0004-001111 | Mafat Conspiracy - Golgo 13 (U) [o1].nes | Overdump only | `e984ead94a6c3229b3e0c0be438469bbfa23da0288f1876c7b56e4f7e0dc4356` | INCONCLUSIVE |
| M0004-001131 | Mappy-Land (J) [b1].nes | Bad dump only | `7ab137d3e89e2bdb02f4ebf915128490ea06a25ec3b824718363c53f3615df9d` | INCONCLUSIVE |
| M0004-001152 | Masuzoe Youichi - Icchou Made Famicom (J) [b1].nes | Bad dump only | `27f4b0bc530d794899ed5b59abe48ab10ec6bcca7d9d0310250a8ee853750c42` | INCONCLUSIVE |
| M0004-001199 | Mega Man 5 (U) [b2].nes | Bad dump only | `68ae6977fa49c0ba1bb74d3c8cb5071c2df0f98b9bde036b868509f9bb990f30` | INCONCLUSIVE |
| M0004-001200 | Mega Man 5 (U) [b3].nes | Bad dump only | `c9fec214baf98115c6ffd6c2ea3bada043d11e55cc6346c49e50f186774c388a` | INCONCLUSIVE |
| M0004-001204 | Mega Man 5 (U) [b7].nes | Bad dump only | `fa2c0b44ac2c93c6adf2567ad3d2034dbfe3c1d08fb9bb7ef79f1006306db9ab` | INCONCLUSIVE |
| M0004-001224 | Mega Man 6 (U) [b3].nes | Bad dump only | `c450c33931862b90f94272aa0aaac4b9a4e96aa5dd6e78d1f658468db0e00947` | INCONCLUSIVE |
| M0004-001225 | Mega Man 6 (U) [b4].nes | Bad dump only | `f6dc5f4ef5cf3a52d766d9a534a5bdcc55cf19ac6a221e846ddfb2a1dbc50e19` | INCONCLUSIVE |
| M0004-001227 | Mega Man 6 (U) [b6].nes | Bad dump only | `e7a25c5004219610271863bf0f13786e9fede7095b19eb546d129b4aac3d7ec0` | INCONCLUSIVE |
| M0004-001229 | Mega Man 6 (U) [b8].nes | Bad dump only | `9858c1049cc1916fe6d3efaed370582ab9fdca6eb2f7cf4bb1445ad1ca4baa2e` | INCONCLUSIVE |
| M0004-001287 | Mighty Final Fight (U) [b1].nes | Bad dump only | `0ea08dbaf23cd4e6997f9c9d4c054426b642e770f3528b35587d0bada3ef83b3` | INCONCLUSIVE |
| M0004-001288 | Mighty Final Fight (U) [b2].nes | Bad dump only | `02006e2dfd1ce4bc791c80a1d000f1357944b13537fea59edadf0b55d537b133` | INCONCLUSIVE |
| M0004-001289 | Mighty Final Fight (U) [b3].nes | Bad dump only | `2a8382b9575e7212f625a96bdc2666523582295262205d408b7e8fe0fe22cf2b` | INCONCLUSIVE |
| M0004-001313 | Momotarou Densetsu Gaiden (J) [o1].nes | Overdump only | `ebe59fb5304fe03f69cbe6a98c4ffd59700b970eb6b8f0741c1a68612519f525` | INCONCLUSIVE |
| M0004-001316 | Monster In My Pocket (U) [b1].nes | Bad dump only | `a1774319141b37d68259ac135799b4d1b0e4d61fdabc618aac0b899411a39985` | INCONCLUSIVE |
| M0004-001317 | Monster In My Pocket (U) [b2].nes | Bad dump only | `acca93ec4ca8316e67712d5a5404bdde6987ddd551fddf8d952447870c4dacec` | INCONCLUSIVE |
| M0004-001339 | My Life My Love - Boku no Yume - Watashi no Negai (J) [b1].nes | Bad dump only | `63be63181cf76bc9f8dba42b24959895deab6c14db7a7aaca7da8f4769c94ef5` | INCONCLUSIVE |
| M0004-001340 | My Life My Love - Boku no Yume - Watashi no Negai (J) [b2].nes | Bad dump only | `37e608686bf984011a9a6625eb0fdafb842c3236b1aceb1593cbedcc6abf5b48` | INCONCLUSIVE |
| M0004-001341 | My Life My Love - Boku no Yume - Watashi no Negai (J) [o1].nes | Overdump only | `bfca57ab8eeb29d0aba162bcd3ae99b514ecc455078de011c2b1099c8790d6c3` | INCONCLUSIVE |
| M0004-001377 | Nightshade (U) [b1].nes | Bad dump only | `e8382824ebaa66deda839b9dc0f22c5b0e30f18b58ef342f1ca9228bbc32dd51` | INCONCLUSIVE |
| M0004-001439 | Nintendo World Cup (U) [b2].nes | Bad dump only | `d3519a9e3c63bd80cc71cece11ee38c5b86bcd95ec42c90373725fad27f16e36` | INCONCLUSIVE |
| M0004-001440 | Nintendo World Cup (U) [b3].nes | Bad dump only | `636e091eac3018e4470e3ad21861c0f4dea281796058d12b9fe79ff736ab3fec` | INCONCLUSIVE |
| M0004-001449 | Noah's Ark (E) [b1].nes | Bad dump only | `eb65c82cf173547c51e82bcb5f0481a051865db52389b5cd73cc9c4a5796e372` | INCONCLUSIVE |
| M0004-001450 | Noah's Ark (E) [b2].nes | Bad dump only | `37cd9c02abbcb25ec53572165b92fbbe67a1a96bd6e9b9c675c324e3e9f325c4` | INCONCLUSIVE |
| M0004-001454 | North & South (U) [b1].nes | Bad dump only | `a53f8ca265a600e6db188710764669afcf65a93619fb71148ca95c3ea65e50ee` | INCONCLUSIVE |
| M0004-001455 | North & South (U) [b2].nes | Bad dump only | `4b028f1238bbfa03860ad5e25dea34dbd53cc8931d0328f3fb1774309f2d5afb` | INCONCLUSIVE |
| M0004-001456 | North & South (U) [b3].nes | Bad dump only | `ae992bcd1e48d1557902417c9cc60c1fcad313d15f19347ff4e7a85bfac2b20d` | INCONCLUSIVE |
| M0004-001477 | Pachio Kun 3 (J) [o1].nes | Overdump only | `27df8ea94ee2b9fefb53cbee1172704c1d8b4ec2cfd983cf5b0fe77cc78b8d50` | INCONCLUSIVE |
| M0004-001479 | Pachio Kun 4 (J) [b1].nes | Bad dump only | `7b662f9094e7960a269273def26a42a33bd4fa322b160a2c57b39db656f0aec0` | INCONCLUSIVE |
| M0004-001480 | Pachio Kun 4 (J) [o1].nes | Overdump only | `9c62a4825a091b9df57f4980655adfa4d2148bcab86bd22a189a509b00050023` | INCONCLUSIVE |
| M0004-001526 | Pro Yakyuu - Family Stadium '88 (J) [b1].nes | Bad dump only | `177e497ceb0ae47bef2e5dc103fd5c42f43ade699ef290120549c85561c9be3d` | INCONCLUSIVE |
| M0004-001527 | Pro Yakyuu - Family Stadium '88 (J) [b2].nes | Bad dump only | `18b4cf49bb580be51b55143b9e810dac1e8d275bfa1910e7246091e37ac2faad` | INCONCLUSIVE |
| M0004-001551 | Questionable Crystalis (Hack).nes | No bad/overdump label | `8c45e08d1c67ceb0e4153a0e4efaced906c164b72e2f3dd76d14c1f301df60a6` | INCONCLUSIVE |
| M0004-001574 | R.B.I. Baseball 2 (U) [b9].nes | Bad dump only | `ec26fd6e02bd2ecd3455b574f3f8e46aa31c21a266ae7f8e8536d1ee2cd48af7` | INCONCLUSIVE |
| M0004-001576 | R.B.I. Baseball 2 (U) [bb].nes | Bad dump only | `21d4de6707ade1964c07c703b371db7b45ad3a3bdf28e3f9d6791e2530f144cd` | INCONCLUSIVE |
| M0004-001588 | RPG Jinsei Game (J) [b1].nes | Bad dump only | `b63f819f2e01bf2c122bdaf465eaab1d12328cf16c223840868eddf088e848d9` | INCONCLUSIVE |
| M0004-001649 | Road Runner (U) [b3].nes | Bad dump only | `0734b833bc837a2c04812e690ddd6075d8664d7d990e6ab1140439baa471892c` | INCONCLUSIVE |
| M0004-001695 | Rockman 4 - Aratanaru Yabou!! (J) [b4].nes | Bad dump only | `23080e359705ee2a6593a1977b389dc9d395a14c4c6e136fd26213c9d847d65c` | INCONCLUSIVE |
| M0004-001727 | Roundball - 2-on-2 Challenge (U) [b3].nes | Bad dump only | `063ad99786f78a2a75f40b472181953692b65fc15e16196fba7a21dcd74e1a3b` | INCONCLUSIVE |
| M0004-001763 | Sansaara Naaga (J) [b2].nes | Bad dump only | `00d5b333ff1319a3f1a16313302ab8afad0e33aac78306ba3761cc9d453dce66` | INCONCLUSIVE |
| M0004-001815 | Simpsons, The - Bartman Meets Radioactive Man (U) [b1].nes | Bad dump only | `75b73ecfc37c3f2dc2e2e57f4e8c9e74c3e58fcaf97947bd4c2ce2d08a60ef68` | INCONCLUSIVE |
| M0004-001820 | Skinhead Fight (Hack) [o1].nes | Overdump only | `9dfe2fb5e9973b9534549dad48d323e0c2c1c43b586e43c61bc2482cb38c86d6` | INCONCLUSIVE |
| M0004-001863 | Star Wars (J) (Victor) [o1].nes | Overdump only | `112588addf1779fe280c376b48e1a7e9b3cc99c0c420ea423b6b21cbd482dcef` | INCONCLUSIVE |
| M0004-001866 | Star Wars (U) [b1].nes | Bad dump only | `9ba0e4c36d5acc1d860d480de2267c4b8a90cc94203dbc941b7beedb18885dc6` | INCONCLUSIVE |
| M0004-001869 | Star Wars - The Empire Strikes Back (J) [o1].nes | Overdump only | `e7aa7010f78fe3c48c6b3f5924dada2cfffd98d94f20585da417f9fd9a896b92` | INCONCLUSIVE |
| M0004-001872 | Star Wars - The Empire Strikes Back (U) [b1].nes | Bad dump only | `826707603d6d2fe0a8fe000800aefb57682558281d4de53f6b7da98a0ecc4823` | INCONCLUSIVE |
| M0004-001873 | Star Wars - The Empire Strikes Back (U) [b2].nes | Bad dump only | `b9b2881e1041bf17d9414cef5f95e94e343dae622791043e6c478f685e3b347b` | INCONCLUSIVE |
| M0004-001874 | Star Wars - The Empire Strikes Back (U) [b3].nes | Bad dump only | `e0db4176c247182638ddbd7a7ba9cb7110cabfffca184961d58dd7f1a3a061e7` | INCONCLUSIVE |
| M0004-001875 | Star Wars - The Empire Strikes Back (U) [b4].nes | Bad dump only | `ac870b31ed4eedc34bf2b7881b96eb108d26134a79194f5f56ea2ce59fbee1e1` | INCONCLUSIVE |
| M0004-001880 | Startropics (U) [b1].nes | Bad dump only | `c05b17e13229cce4e4a6b8fe268a3b12c7a2edffaedcd1ed3e729fc4e286e681` | INCONCLUSIVE |
| M0004-001881 | Startropics (U) [b2].nes | Bad dump only | `bd8f106336e579782efce7ceb6f43f6cefe8fb63d3be1b6d849b0c8ef767001b` | INCONCLUSIVE |
| M0004-001882 | Startropics (U) [o1].nes | Overdump only | `c68e2b828bfc1d7e88d17e49ef9d3e03dea92592177e56de94626768ded3f9ad` | INCONCLUSIVE |
| M0004-001895 | Strange Mario Bros 2 (V06-12-2000) (SMB2 Hack).nes | No bad/overdump label | `fd2b3dcb010eaf81f891173a27d39f6f9696bb238f0d2bc7c38ec4d1db26a983` | INCONCLUSIVE |
| M0004-001904 | Street Fighter 2010 (U) [b4].nes | Bad dump only | `9ca7e926f35a66c760d4e19a24a23ee0dd1f2e0354179768d64c58869250ba4f` | INCONCLUSIVE |
| M0004-001917 | Sugoro Quest - Dice no Senshitachi (J) [b3].nes | Bad dump only | `0e763c88fdd5edbbab3551827211a06e8abadbb140e3608326af3f392f014d32` | INCONCLUSIVE |
| M0004-002006 | Super Mario Bros. 2 (J) [b1].nes | Bad dump only | `4f6325cce85c3e22a92b78196c1ee8184b4e708eeb31d93272fc8e1c05c64d84` | INCONCLUSIVE |
| M0004-002024 | Super Mario Bros. 2 (U) (PRG0) [b1][T+Gre].nes | Bad dump only | `a9886f224efc588a342871f7df253c33e1c42cc9907e1a8ad9f4d8a397042ef4` | INCONCLUSIVE |
| M0004-002035 | Super Mario Bros. 2 (U) (PRG0) [o1][T+Gre1.0_Giama][b1].nes | Both labels | `565698b116894cca865bf36274cd7918aacda0dac77aaf3729eb1a847394d0c9` | INCONCLUSIVE |
| M0004-002069 | Super Mario Bros. 3 (U) (PRG0) [b1].nes | Bad dump only | `a0ae8d5fd1899c5ad1e530900137eebc5b1e42d53f6746871e3a370e0cca862d` | INCONCLUSIVE |
| M0004-002070 | Super Mario Bros. 3 (U) (PRG0) [b2].nes | Bad dump only | `1d03702b88885f20c39c9b743228d92d51343e1e725c1c3d4cb7bc856fe1cdf3` | INCONCLUSIVE |
| M0004-002101 | Super Spike V'Ball (U) [b2].nes | Bad dump only | `e9989b42b6c057462f0ca93ca4de83b6e38348047743053a28367c3e190ec909` | INCONCLUSIVE |
| M0004-002113 | Super Sprint (U) [b5].nes | Bad dump only | `ac39548467770ec810dd52687690224084f098b92d6b6797d49e25610920397f` | INCONCLUSIVE |
| M0004-002115 | Super Sprint (U) [b7].nes | Bad dump only | `492c2d366d444e23f01e5d44cb774966f5a3a1b2aad5f4ecdd30aeae65ad044e` | INCONCLUSIVE |
| M0004-002116 | Super Sprint (U) [b8].nes | Bad dump only | `cd198f1bd0062402e1ab5d967db1e662500d3f6e4b9b45e3b65115fcd7429b6f` | INCONCLUSIVE |
| M0004-002139 | Sword Master (U) [b2].nes | Bad dump only | `2e6aeca08cc261dd1dbb2fd0b033ce386f9e83d175b33cce8b8a4377cb50cf97` | INCONCLUSIVE |
| M0004-002241 | Teenage Mutant Ninja Turtles (J) [b1].nes | Bad dump only | `7e1653119e71cb44301e291e612bcc16c00c8fcf744d08a6d74681490859aa17` | INCONCLUSIVE |
| M0004-002257 | Teenage Mutant Ninja Turtles II - The Arcade Game (U) [b2].nes | Bad dump only | `1fe95dc83fb7231486e4318cd30ed93e9f4901eb8ac9af8d873826fe3c4f0f47` | INCONCLUSIVE |
| M0004-002267 | Teenage Mutant Ninja Turtles III - The Manhattan Project (U) [b2].nes | Bad dump only | `5d4f607a479c1946aab81ae67a2523ad9fff9119369ec1cf7dd2799b2541f490` | INCONCLUSIVE |
| M0004-002304 | Terminator 2 - Judgment Day (U) [b1].nes | Bad dump only | `6899da441571e46ec4320afe98dfdb831051a6792ebeb7ae75fb3c138c91f700` | INCONCLUSIVE |
| M0004-002306 | Terminator 2 - Judgment Day (U) [b3].nes | Bad dump only | `e6b5fee1563885419029236e898a246f3fa52284518728c2143d9f94e8034d99` | INCONCLUSIVE |
| M0004-002324 | Tetris Flash (J) [b1].nes | Bad dump only | `a6f92052d5225bb4ab28a4cf2db10458b9cd617c61c850730e9897809228fbf6` | INCONCLUSIVE |
| M0004-002330 | Tie Fighter 2 (SMB2 Hack) [a1].nes | No bad/overdump label | `8e03e12c3765ff17116e139237a1482693525eb484628fd15885716aa634b8fa` | INCONCLUSIVE |
| M0004-002440 | Vice - Project Doom (U) [b1].nes | Bad dump only | `487e18b38141b0db06cb83c807e95b4404267fd945ac6e2cd136c61fd2a4af99` | INCONCLUSIVE |
| M0004-002463 | WWF Steel Cage Challenge (U) [b3].nes | Bad dump only | `de62edc3d569bf10a844e6f5f56e87b009dc80add6ed243ca33badd5db3ece21` | INCONCLUSIVE |
| M0004-002487 | Wario's Woods (U) [b3].nes | Bad dump only | `6cf555027929b0a54e54ee712ea6aa94d600edd9672910c9383bc924d3cc163c` | INCONCLUSIVE |
| M0004-002489 | Wayne's World (U) [b1].nes | Bad dump only | `f6b9ef08724348812d0af514969b0226dbb34a76edb258c9348498f868d1a141` | INCONCLUSIVE |
| M0004-002490 | Wayne's World (U) [b3].nes | Bad dump only | `0dcd7965bb0270ccf8199c662cf8324466ce9ff30c4f70ebd3ca6994dab31763` | INCONCLUSIVE |
| M0004-002495 | Werewolf - The Last Warrior (U) [b2].nes | Bad dump only | `461d4e537de6d7b63786523b08b5329ed7a4e96e0475c7e974912a766fe7d835` | INCONCLUSIVE |
| M0004-002508 | Where's Waldo (U) [b3].nes | Bad dump only | `0694dedaf3e4d4bf2ea08fd1890028822dea6e8f8589fd9986ba45c11641403e` | INCONCLUSIVE |
| M0004-002530 | Wolverine (U) [b1][o1].nes | Both labels | `40c0f0bd24526531235ab8d6fdd3079c930496abb8753301f9940d0d3e275df8` | INCONCLUSIVE |
| M0004-002536 | World Games (U) [b1].nes | Bad dump only | `3173508ed7574ca614790f90aae1ca43acdf681b22b9792f5a4c4cf4823f0af1` | INCONCLUSIVE |
| M0004-002553 | Young Indiana Jones Chronicles, The (U) [b1].nes | Bad dump only | `cbecf40a61f57533c057ff60faa6f7e0a5c8624e94c7936914745b6af670716b` | INCONCLUSIVE |
| M0004-002554 | Young Indiana Jones Chronicles, The (U) [b2].nes | Bad dump only | `97c29919f0e6f4177f85b80653ba039fe8dff8f56c1d9694f1110c22c83dbf27` | INCONCLUSIVE |
| M0004-002555 | Young Indiana Jones Chronicles, The (U) [b3].nes | Bad dump only | `61cec185aced60880925e176448f7cd47f95fc26febf63949f32d0b40cae7468` | INCONCLUSIVE |
| M0004-002592 | Zombie Nation (U) [b1].nes | Bad dump only | `e7bb519ecb8236e81b4a54ad3ec3cf032f99136c0ea1ab7520633d7a01a0de64` | INCONCLUSIVE |
| M0004-002593 | Zombie Nation (U) [b2].nes | Bad dump only | `ad1de3e0590494abe470b72ff8ea98bdb97ee0a8c74108815001c0fa3a99306d` | INCONCLUSIVE |
| M0004-002595 | Zombie Nation (U) [b4].nes | Bad dump only | `b7640930d1eee531a104838375f4486b44c9631c6b3d84813fd06073090b696c` | INCONCLUSIVE |
| M0005-000002 | BAPSACRSTRKCGTF (Demo Phase 1) (AKA B00daw's Folly) (PD).nes | No bad/overdump label | `2e9330b75d623666cc69d809f4eb3c5f2a883b1cce61a2b8dd1c8bcc5d6426b0` | INCONCLUSIVE |
| M0005-000003 | BAPSACRSTRKCGTF (Demo Phase 2) (AKA B00daw's Folly) (PD).nes | No bad/overdump label | `8bce750ce434dd172ac76a7c30aaaec39823d6d661b19166ad2e3571710d2c81` | INCONCLUSIVE |
| M0005-000004 | Bandit Kings of Ancient China (U) [b1].nes | Bad dump only | `ea2d7e8a3017d68f76d4ccb9f1f9fc5b8fcaef3d4d889e324a86100f72f308a4` | INCONCLUSIVE |
| M0005-000005 | Bandit Kings of Ancient China (U) [b2].nes | Bad dump only | `d44928eb9c4c0cf0ac869eb845fe24967e428bc3b7bd82b9639ffc7bee16bd95` | INCONCLUSIVE |
| M0005-000006 | Bandit Kings of Ancient China (U) [b3].nes | Bad dump only | `f13d77caac054b31a35993eaeeea0850768395923738656cdf3f0cc666f0f7ad` | INCONCLUSIVE |
| M0005-000021 | Castlevania III - Dracula's Curse (U) [b4].nes | Bad dump only | `3ab4a56bba3c4d68f38670d57e2c9cc03a93607d2a936e565e19afc97977891a` | INCONCLUSIVE |
| M0005-000022 | Castlevania III - Dracula's Curse (U) [b5].nes | Bad dump only | `4710060238c573cdd9569921e1fec0f0c842af7ed4bdf3701ebdba0d806d3921` | INCONCLUSIVE |
| M0005-000030 | Daikoukai Jidai (J) [b1].nes | Bad dump only | `173aacb6cef5d167dd2ee0dc1d70392ee27c0c69b0134780a55816ff69dba10b` | INCONCLUSIVE |
| M0005-000032 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [p1].nes | No bad/overdump label | `7d8e4085d6cfc542d8b1f23c553d019c37d6ce555dbe98ffda97a425c993270d` | INCONCLUSIVE |
| M0005-000047 | L'Empereur (U) [o1].nes | Overdump only | `276790d855526de5ba0121aa89cf0e195ef83ee09d619814c3d40c6281ece70c` | INCONCLUSIVE |
| M0005-000059 | Nobunaga's Ambition 2 (U) [b1].nes | Bad dump only | `7691046e3ed3caea9f8e4d4918bd7baced17c6f23348ea42e60284ec5d1babd2` | INCONCLUSIVE |
| M0006-000003 | Airwolf (J) [hFFE][p1].nes | No bad/overdump label | `342340c3c406d53ee0ba2fde27c89b5e40b6f5fa0cc006db745dbc28856b4340` | INCONCLUSIVE |
| M0006-000012 | Booby Kids (J) [b4].nes | Bad dump only | `040824baf6851ad8704d084436633c06f116892bcfa588f53c371a1a1b51abf6` | INCONCLUSIVE |
| M0006-000026 | Dragon Spirit - Aratanaru Densetsu (J) [hFFE].nes | No bad/overdump label | `58f6fd0e32f76ba47ad665f35441dacb27f7ca35233da3f666dd073dd073ee93` | INCONCLUSIVE |
| M0006-000036 | Ganbare Goemon! - Karakuri Douchuu (J) [hFFE][b4].nes | Bad dump only | `e2ff28d198ceaeedd10f7c33f837369dba0574ab628d5a81ada75f3a1be1f361` | INCONCLUSIVE |
| M0006-000044 | Getsufuu Maden (J) [hFFE].nes | No bad/overdump label | `a209a6bc7d623d29cfa4606884b1b8be62e0547a6ef8ae820b7714397e77fe5d` | INCONCLUSIVE |
| M0006-000050 | Gryzor (J) [hM06].nes | No bad/overdump label | `0cf0ffa761fbec1ba586d80b8bd0843fe62c77ed67fbad46742ab39dbde53095` | INCONCLUSIVE |
| M0006-000058 | Jackie Chan (J) [hFFE][b1].nes | Bad dump only | `67bf104dad185bd9adaf63c3ea8b3fa85bdf97b91144de07bb2e1aabdc4d6c07` | INCONCLUSIVE |
| M0006-000059 | Kaiketsu Yanchamaru (J) [hFFE].nes | No bad/overdump label | `ba9d01da61df5b2347001b066105dc1d5c07fbd992bc1fd220c079f968956783` | INCONCLUSIVE |
| M0006-000064 | Kyonshiizu 2 (J) [hFFE].nes | No bad/overdump label | `67d031b96678c66f3bd0a85e55875cae31a5296ec2e6748718301d78bc1c77f0` | INCONCLUSIVE |
| M0006-000078 | North & South (U) [b5].nes | Bad dump only | `8a32b4f421af225ef8ed4427bd07717906128006cfd5883c3340af79fedcef5d` | INCONCLUSIVE |
| M0006-000080 | Quinty (J) [hFFE].nes | No bad/overdump label | `4f6f9f14536626d1adef22a26503a1b5530604013f77f744e1bc88d3fd4e0964` | INCONCLUSIVE |
| M0007-000011 | Battletoads (U) [b1].nes | Bad dump only | `d9a71fa7febd680e3129e4a16f81f5b277e36489affba57a221cfcd058887b43` | INCONCLUSIVE |
| M0007-000012 | Battletoads (U) [b2].nes | Bad dump only | `faa4fd1df1ec2fa75625a4f59e8da71e47ff33cf93a61e38298204801a112325` | INCONCLUSIVE |
| M0007-000024 | Caesars Palace (U) [b1].nes | Bad dump only | `67d08243816f9ec124976b0ae6c42b87848f1f7aa99ccb65a25eba2bace5d7c0` | INCONCLUSIVE |
| M0007-000033 | Cobra Triangle (U) [b1].nes | Bad dump only | `2a5a4987a1b07da540a9cb9b0bd40858c6d65e38ab087a2153cb5c4a68592f9d` | INCONCLUSIVE |
| M0007-000034 | Cobra Triangle (U) [b2].nes | Bad dump only | `6f30d9acaafa4ab9f5fb5f5ad7c2ccc8385db5a8cacb26a30510b5868a430574` | INCONCLUSIVE |
| M0007-000038 | Commando (U) [hM07][b1].nes | Bad dump only | `40b36483b555ba393a2eb15dc3b5186f39fb680e53a168ec567c8ab3b37025e2` | INCONCLUSIVE |
| M0007-000040 | Commando (U) [hM07][b3].nes | Bad dump only | `f22da545017116d6119821926871d9d3f824533e0babb0cdfaa98088b1149cb9` | INCONCLUSIVE |
| M0007-000042 | Commando (U) [hM07][p1][b1].nes | Bad dump only | `1370860c1a1a112ec258e9c7b0c4e4f276d42a611c02988502dd26e5ea2c7bdf` | INCONCLUSIVE |
| M0007-000046 | Deadly Towers (U) [b1].nes | Bad dump only | `ca4a3ff90aaa4bfd82037bcfe707afe20f7cfbeac9a293c99ca5fef3e010f2d9` | INCONCLUSIVE |
| M0007-000055 | Hollywood Squares (U) [b1].nes | Bad dump only | `2723b0d1fa7c990235d39c86d40b51f24e0e09b6101683af4127826b38d11dfc` | INCONCLUSIVE |
| M0007-000079 | Mi Hun Che (As) [hFFE][a1].nes | No bad/overdump label | `5c40e93d1aa468fc4522ed6b98cbca256db3e7d4e2716d64cba4c03991bcb4d1` | INCONCLUSIVE |
| M0007-000122 | Wheel of Fortune (U) (PRG0) [b2].nes | Bad dump only | `8ea1b7c94f66a6aab6f2d54dce3b9030eabd5731840c33bbb66ccfcb439affbe` | INCONCLUSIVE |
| M0007-000123 | Wheel of Fortune (U) (PRG0) [h1].nes | No bad/overdump label | `69b03c01083c8aa13b605a634bdfa254c3dc518be9f22d1d06280495eb1c118a` | INCONCLUSIVE |
| M0007-000131 | Wheel of Fortune Family Edition (U) [b1].nes | Bad dump only | `98fdc1d2d2653e7fb1bb64c3941634196c8b8a79257e8c4f565ff5e041ca1cdc` | INCONCLUSIVE |
| M0008-000001 | Doraemon (J) [h2].nes | No bad/overdump label | `088f684b561169a6becf4120c8a8ab77a56ac15ec39f9f48c6f2aa6e535d59ae` | INCONCLUSIVE |
| M0008-000002 | Doraemon (J) [o1].nes | Overdump only | `6a065a5047e848d59406deabc430cfa4005c8e19dfd42876d402b40e565addbb` | INCONCLUSIVE |
| M0009-000006 | Mike Tyson's Punch-Out!! (U) (PRG0) [b1].nes | Bad dump only | `dafed8da805f34eb057bd8fb11a2349d182f7edd3c189a53984b1667cb3acd82` | INCONCLUSIVE |
| M0010-000010 | Fire Emblem (J) [b1].nes | Bad dump only | `696030a9b98081c7b5553b1143cfb6f29890bad09c4deaec071056961b1f13e7` | INCONCLUSIVE |
| M0010-000012 | Fire Emblem Gaiden (J) [T+Chi].nes | No bad/overdump label | `f7807d1596d5183ee5e4ec8c650d2c847b5917ee82794ad1a37dde0f3195e8b0` | INCONCLUSIVE |
| M0010-000015 | Fire Emblem Gaiden (J) [o1][T+Eng97b2_J2e].nes | Overdump only | `c129fa7170073b8bcc591155357f8284ab8223972274fe86bd1de07af870b8c6` | INCONCLUSIVE |
| M0010-000018 | Mortal Kombat 3 - Special 56 Peoples [p1][b1][o1].nes | Both labels | `16a32c4d5242a71b804a7d1abac53562d4e5f4fccaa1e6163f7a4fc4313731f5` | INCONCLUSIVE |
| M0011-000014 | Bible Adventures (U) (V1.3) [b2].nes | Bad dump only | `40846120bb5066108ea6b73cf13f5624d4488b903e7217e173ddc77f98051ce8` | INCONCLUSIVE |
| M0011-000028 | Chiller (U) [b5].nes | Bad dump only | `bcbbe4095568cd1b625fec3a32431472e7079a85ec571fb92390030d1101cf60` | INCONCLUSIVE |
| M0011-000039 | Death Race (U) [o1].nes | Overdump only | `bf44fc4c5e4c2f2c90f4c295cfa7efc4c6c97e15793a8fd26a37dc763ea86f66` | INCONCLUSIVE |
| M0011-000077 | Moon Ranger (U) [o1].nes | Overdump only | `5f7397476883a409f721073f089a309ef428998291ad1ec8bdb414a58517ab37` | INCONCLUSIVE |
| M0011-000089 | Robodemons (U) [b1].nes | Bad dump only | `14dfeb85c6c25e95ea4a62c3d5638ad409393d35fa55e61e958ccf25e4d14111` | INCONCLUSIVE |
| M0011-000112 | Tagin' Dragon (U) [o1].nes | Overdump only | `51dd9ccd403fc7980cff215fc7979c40349b2db6e169950a0f363c8ad2b136af` | INCONCLUSIVE |
| M0012-000001 | Darkseed (Unl) [b1].nes | Bad dump only | `0418da21b6534786a51b361320f8ce99428d3fe4161b3bedbec9e62f90c3390a` | INCONCLUSIVE |
| M0012-000002 | Dragon Ball Z 5 (Chinese) [p1].nes | No bad/overdump label | `4e8d261a023aa4bd6a4c43a88200f63bd2a0ae9437a5216e016ba4d6713d9cc8` | INCONCLUSIVE |
| M0015-000013 | Bio Hazard (Unl) [!].nes | No bad/overdump label | `67f4b04ffed5e9aa57c25eeebd8e8b56e196ce7610e9fd20eb051dfd4a217250` | INCONCLUSIVE |
| M0015-000014 | Chinese Odyssey, A (AKA Da Hua Xi You) (Unl) [h1].nes | No bad/overdump label | `5b53b17ac042319597bad53dcc09021336cab807f3e28c593967c7504288e76b` | INCONCLUSIVE |
| M0015-000015 | Chinese Odyssey, A (AKA Da Hua Xi You) (Unl).nes | No bad/overdump label | `19e0d37ad013d8bc7942970497a30338c82929a50140367a75b34d6afbcf489a` | INCONCLUSIVE |
| M0015-000016 | Crazy Climber (J) [hM15].nes | No bad/overdump label | `25d345c5ba360a434a3ac1b2db1ab8d02d1d3a77d98d02409fac2787fde22665` | INCONCLUSIVE |
| M0015-000017 | Crazy Climber (J) [hM15][b1].nes | Bad dump only | `0d79c180e39452d141c594512df03c65b1c3b69a56e5d2a6c69dc6928a023414` | INCONCLUSIVE |
| M0015-000018 | Crazy Climber (J) [hM15][b2].nes | Bad dump only | `1a50f16356849173bad1a2ebb0569b55a56759de7ecbd19dfea090846564ad05` | INCONCLUSIVE |
| M0015-000019 | Crazy Climber (J) [hM15][b3].nes | Bad dump only | `46a4a98730db69de0418fe036fbad7bd2fc1413494681b128206b9867eca32af` | INCONCLUSIVE |
| M0015-000020 | Doraemon (J) [hM15].nes | No bad/overdump label | `334b37bef63acb53117c827e6b83ce2223fecfa085a0a4664efdc81ea7a3925d` | INCONCLUSIVE |
| M0015-000021 | Doraemon (J) [hM15][T+Eng1.1_Neokid].nes | No bad/overdump label | `28b7001b94844a9a8c39480625ff08c0d4cd8c42255d6c4f40964dda5e4afdeb` | INCONCLUSIVE |
| M0015-000030 | Fire Hawk (U) [b1].nes | Bad dump only | `664300d03510a977e7898a2a9f441f57d799abb432479c8fa1334a762a611408` | INCONCLUSIVE |
| M0015-000033 | Mobile Suit Z Gundam - Hot Scramble (J) [hM15][b1].nes | Bad dump only | `45188943c8f20f906c9f5d93af15515af26e38648f78dd3e1a517b4e7f62ac9b` | INCONCLUSIVE |
| M0015-000034 | Mobile Suit Z Gundam - Hot Scramble (J) [hM15][b2].nes | Bad dump only | `776ea6bf1a2a5993d595b4e5b4158615e4c4fbf72bd80142a9f290763d95320e` | INCONCLUSIVE |
| M0015-000038 | Pokemon Gold (Mars) [p1][!].nes | No bad/overdump label | `3293a57ee11089c8e3acf82cee6e184fa977385a65f6e437984b85e46b8e033e` | INCONCLUSIVE |
| M0015-000042 | SuporV20 (Unl).nes | No bad/overdump label | `cbf799de012ea596bd0e7955151fe28dd3b19ca5da70fbe3f36828aab14f4202` | INCONCLUSIVE |
| M0015-000043 | Yuefei (Unl).nes | No bad/overdump label | `84d39ba74395ff55e066b5d338fde021c67178e0e616380ed20631b06dcc2ecc` | INCONCLUSIVE |
| M0016-000019 | Dragon Ball - Dai Maou Fukkatsu (J) [t1].nes | No bad/overdump label | `0a7a65a3991bfabcdd1e34f05671ce5124c7103bb236b9f9c0ca738babb00b00` | INCONCLUSIVE |
| M0016-000021 | Dragon Ball - Shen Long no Nazo (J) [hM16].nes | No bad/overdump label | `dfbe3985897881eed2f0fe8fda5125fa8e145af90b34e3b8c368d5c98dbd8109` | INCONCLUSIVE |
| M0016-000022 | Dragon Ball - Shen Long no Nazo (J) [hM16][b1].nes | Bad dump only | `4521db550afe394a4fd1fb10fd5b15b9cac6e864952a243f79464c18723ca745` | INCONCLUSIVE |
| M0016-000046 | Dragon Ball Z II - Gekishin Freeza!! (J) [b1].nes | Bad dump only | `33fab1ea295e95b88f52a566c19818eee58414ddb56940c7c717dca0797b9c8f` | INCONCLUSIVE |
| M0016-000056 | Famicom Jump II - Saikyou no 7 Nin (J) [o1].nes | Overdump only | `d4f07075b6b5ce9de86f75537e4d213c205b05d51a57b10f12f67c3f3d36cc72` | INCONCLUSIVE |
| M0016-000058 | Magical Taruruuto Kun - Fantastic World!! (J) [o1].nes | Overdump only | `e8e1ca1870e499f7c98383f4539a778e1912ffdeb453dc6d894e46e1d49eddb0` | INCONCLUSIVE |
| M0016-000060 | Magical Taruruuto Kun 2 - Mahou Daibouken (J) [o1].nes | Overdump only | `96b70b76f1409989cde950a47293900d27ba931c2e6b6814121197f17bca41eb` | INCONCLUSIVE |
| M0016-000065 | Rokudenashi Blues (J) [o1].nes | Overdump only | `cff052f460283c1107b4b91296d1b4700a7d1c4986e290cdbd7345e781f1e840` | INCONCLUSIVE |
| M0016-000066 | Rokudenashi Blues (J).nes | No bad/overdump label | `16977d896a3413acccc6807558184a4d75c69672ef61e2c3426404f48974f7a1` | INCONCLUSIVE |
| M0016-000067 | SD Gundam Gaiden - Knight Gundam Monogatari (J) [T+Eng0.10_Assassin_Productions].nes | No bad/overdump label | `65f17e1df41bb5ea91c0a16441581a6015db016e8ca4497389bc23ae25d3457b` | INCONCLUSIVE |
| M0016-000068 | SD Gundam Gaiden - Knight Gundam Monogatari (J) [b1].nes | Bad dump only | `3c779b76a942562cd2906bdb5ead37824cea0877d6326917231cb4ed399f39e7` | INCONCLUSIVE |
| M0016-000070 | SD Gundam Gaiden - Knight Gundam Monogatari 2 - Hikari no Kishi (J) [o1].nes | Overdump only | `c6ef3aeb42c30eba2ac7e38d23438bc281fe29f2abdfff63e55faac01d09350d` | INCONCLUSIVE |
| M0016-000071 | SD Gundam Gaiden - Knight Gundam Monogatari 2 - Hikari no Kishi (J).nes | No bad/overdump label | `40f2e9a21f867df73f08b455f5054d57e7a5dd807cfc44b82227d55d099fb40e` | INCONCLUSIVE |
| M0016-000072 | SD Gundam Gaiden - Knight Gundam Monogatari 3 - Densetsu no Kishi Dan (J) [o1].nes | Overdump only | `46928017565020ccc1d46c10da2193711e28201ac74dc46774cbd95e4c0bfdb2` | INCONCLUSIVE |
| M0016-000073 | SD Gundam Gaiden - Knight Gundam Monogatari 3 - Densetsu no Kishi Dan (J).nes | No bad/overdump label | `392239f55a7b47b688d545645100a6f783cca23e40cd53264040dedae2d77d52` | INCONCLUSIVE |
| M0017-000001 | B00DaW's Pokemon Demo (PD).nes | No bad/overdump label | `05cc4623eaf9db0adfa1e11d8f4d7f70cebe6d0776782198c40f0b5b8c58f080` | INCONCLUSIVE |
| M0017-000002 | Battle Fleet (J) [hFFE].nes | No bad/overdump label | `5869e33e97789c5b4da66163048cf230d8069f3059c54abbaca8b145abaf92fc` | INCONCLUSIVE |
| M0017-000003 | Battle Fleet (J) [hFFE][b1].nes | Bad dump only | `55d93ffc6e866edc76ce934853d712eeaf3cd9735ba7157b5981ef02577cce99` | INCONCLUSIVE |
| M0017-000006 | Digital Devil Monogatari - Megami Tensei II (J) [hFFE].nes | No bad/overdump label | `f35a75f245c6e3aac632bacb861aec324630d80e361990d8a8551c87fedcd9d9` | INCONCLUSIVE |
| M0017-000019 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE].nes | No bad/overdump label | `a2c62654cb18bfcc999b82f88732f284f85914bda9a9e705d79c0b950b64847b` | INCONCLUSIVE |
| M0017-000020 | Famicom Jump II - Saikyou no 7 Nin (J) [hFFE][a1].nes | No bad/overdump label | `86a6ea4674c9a4ffbe6b5d852d3b0cf1a8457d5323f862ba36e8adf817029878` | INCONCLUSIVE |
| M0017-000022 | Ganbare Goemon Gaiden - Kieta Ougon Kiseru (J) [hM17].nes | No bad/overdump label | `ed9e9e94c58a8e6f29d039e7dae2b8dd5e2f49a99c69187fb7c0b6b4c1881b62` | INCONCLUSIVE |
| M0017-000023 | Gozonji - Yaji Kita Chin Douchuu (J) [hFFE].nes | No bad/overdump label | `fddbd7f317cb431bf453c067d14f30196290aedb4639f531679a4976ba686e01` | INCONCLUSIVE |
| M0017-000024 | Jovial Race (Sachen) [b3].nes | Bad dump only | `1da88b542cce65aa48de8de9972e49daf37265af6e2a9f6bcd5b29fc17d54e4c` | INCONCLUSIVE |
| M0017-000034 | Parodius da! (J) [hFFE][p1].nes | No bad/overdump label | `04cfc955c37e278088a93a22fdd65cb1be51cae43c9e4aea5987d5ea5e94785f` | INCONCLUSIVE |
| M0017-000036 | Parodius da! (J) [hFFE][p1][b2].nes | Bad dump only | `afe35f6133baecc12bde6499d0b1ed9772a59be7e0e27f342395c527d3c480f3` | INCONCLUSIVE |
| M0017-000037 | Parodius da! (J) [hFFE][p1][b3].nes | Bad dump only | `f529d671fd4258d2485fab0fdde1b811cca0a507475c7069e3f8aad518ab80fa` | INCONCLUSIVE |
| M0017-000040 | Sangokushi 2 - Haou no Tairiku (J) [hFFE][p1].nes | No bad/overdump label | `7caa9427325850af323ae47f637f7bee2646c64a90142c029492cf5911aec5df` | INCONCLUSIVE |
| M0017-000048 | Top Gun - Dual Fighters (J) [hFFE][p1].nes | No bad/overdump label | `c07ed319a416b79fa84db776a7d445134b074cee327e0e18e4be5e85f2205a6d` | INCONCLUSIVE |
| M0017-000050 | Top Gun - Dual Fighters (J) [hFFE][p1][o1].nes | Overdump only | `cf978b49e4ab17b284524a9b665521a5c46d5e48dd4525acdb8546c427ef4878` | INCONCLUSIVE |
| M0017-000051 | Wing of Madoola, The (J) [hFFE][t1].nes | No bad/overdump label | `497bd6e1132c09060a33383edcab8d6f206913032c005c26ad84e8cc4f999bbb` | INCONCLUSIVE |
| M0017-000052 | Wing of Madoola, The (J) [hM02][t1].nes | No bad/overdump label | `fb656253104c8f0d3812951316d8adbbcd36eb3918b8f7feecf1c7fd6c463fc9` | INCONCLUSIVE |
| M0017-000053 | Yong Zhe Dou E Long - Dragon Quest IV (As).nes | No bad/overdump label | `cb2ce07e60e7fcbb1f801d1085e98cf106d55d07c044697298600946f6fa613d` | INCONCLUSIVE |
| M0018-000006 | Magic John (J) [b2].nes | Bad dump only | `2abcdd20e9c657614da123c6d3bb1cc123ff4e022ad94d1bb8ae5698a8c8a6e4` | INCONCLUSIVE |
| M0018-000010 | Moe Pro! '90 - Kandou Hen (J) [b1].nes | Bad dump only | `2ca6d20f457e794d4e56643918ab513b3c17a115e17fb8d3b1d2021fdc893f01` | INCONCLUSIVE |
| M0018-000011 | Moe Pro! '90 - Kandou Hen (J) [b2].nes | Bad dump only | `b6c6f22c1171e3937e76a4708d1d9fdf1a768691ff568c331fed2d02dcbe85ab` | INCONCLUSIVE |
| M0018-000020 | Ninja Jajamaru - Ginga Daisakusen (J) [b2].nes | Bad dump only | `f0728dd336b2af7698f92c33e484a006c2c775af0defcc6c32414a20acb27848` | INCONCLUSIVE |
| M0019-000005 | Digital Devil Monogatari - Megami Tensei II (J) [b1].nes | Bad dump only | `ba2b6fdafcda0c0abdf250ca3cef10dbab2b8f6a6a65f06b4088fbec9dfe5378` | INCONCLUSIVE |
| M0019-000049 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19NESTicle].nes | No bad/overdump label | `7d8476bb23d25bf622c59732d56615bce2bf09645d5b6fb1802aff265153ba92` | INCONCLUSIVE |
| M0019-000050 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19].nes | No bad/overdump label | `03460c35786af8bbf9ff3bba82dbf356e1439ab3b15b2a04b38b3f20c111c5fb` | INCONCLUSIVE |
| M0019-000051 | Kaiketsu Yanchamaru 3 - Taiketsu! Zouringen (J) [hM19][T+Por].nes | No bad/overdump label | `0ce992b0d932cf30bd6fcad3a3239c8cf81c17a435608e9c4948a8a78ac5a65a` | INCONCLUSIVE |
| M0019-000055 | Mindseeker (J) [a1].nes | No bad/overdump label | `5ab8b0d332f9e96d0c02e254629082fa9f92fc3f4d3e6dd800b7d0399d9946a8` | INCONCLUSIVE |
| M0019-000071 | Sangokushi 2 - Haou no Tairiku (J) [b1].nes | Bad dump only | `5a2322e24a348f60b1fe1a6f18a69cbdaf359fd06d3971f9c3086ea4c8837db7` | INCONCLUSIVE |
| M0021-000003 | Ganbare Goemon Gaiden 2 - Tenka no Zaihou (J) [b2].nes | Bad dump only | `4a06cc7d27d0357acb1d1cea00cb9e0eca3431508fbf604c73bf0bbc3976c367` | INCONCLUSIVE |
| M0021-000004 | Ganbare Goemon Gaiden 2 - Tenka no Zaihou (J) [b3].nes | Bad dump only | `c47c9595e64923fe4cf390432c0922706c18fd2d0c7550354886cd9cb4d316c1` | INCONCLUSIVE |
| M0021-000009 | Wai Wai World 2 - SOS!! Paseri Jou (J) [T+Eng100%].nes | No bad/overdump label | `49771d5d5e9083c1baf584b3aac95d5e9eda943c51abdba22f0cd3ac5fa77b3b` | INCONCLUSIVE |
| M0021-000011 | Wai Wai World 2 - SOS!! Paseri Jou (J) [a1].nes | No bad/overdump label | `81b5e50a4a7e1d66be8abf4242582982a8276cced0273028a87f0475ffe10291` | INCONCLUSIVE |
| M0022-000005 | TwinBee 3 - Poko Poko Dai Maou (J) [T+Eng1.02_Demiforce][b1].nes | Bad dump only | `0768ab13b4836e992a19182918b2dc71ee6c397bbf01fa47e80c588a6f5a33a0` | INCONCLUSIVE |
| M0032-000001 | Image Fight (J) [b1].nes | Bad dump only | `a94018991f91d619ca50560c2a18dc1fb1f059605fc68cea915af1ba01941c9e` | INCONCLUSIVE |
| M0032-000002 | Image Fight (J) [o1].nes | Overdump only | `a7322a9b4c61dc5c3826b2048f379e5c6cc7691c9fb8f32c1e626e75577356e9` | INCONCLUSIVE |
| M0032-000003 | Image Fight (J).nes | No bad/overdump label | `79daee6490fa1ab23f430880fc9220c8e516da45dfdeba0ca3d4ab2e02e40c49` | INCONCLUSIVE |
| M0032-000010 | Paaman - Enban wo Torikaese!! (J) [o1].nes | Overdump only | `4ee8e19516fa952add8634f154335c4f119e03e62c19e13dc375e8f59f6b8d61` | INCONCLUSIVE |
| M0032-000011 | Paaman - Enban wo Torikaese!! (J).nes | No bad/overdump label | `04fe4ea091c781c002e5c66a10239b6cbbda765aba2c10291cbf3d7048e7ff5f` | INCONCLUSIVE |
| M0033-000007 | Bakushou!! Jinsei Gekijou (J) [b2].nes | Bad dump only | `7d0d3de329b4f4402ca2e969d0ec0d366887227b3f837f11087577d70cf97c23` | INCONCLUSIVE |
| M0033-000009 | Bakushou!! Jinsei Gekijou (J) [b4].nes | Bad dump only | `7b895440ab6e4f1fb11d07060fa4696f2db4648b9e619c7b031f45b47b160459` | INCONCLUSIVE |
| M0033-000017 | Bakushou!! Jinsei Gekijou 3 (J) [o1].nes | Overdump only | `4b4b58d0396f2b97be432fdb9e44ffa788aed04f98376df6ae6b2df612d66518` | INCONCLUSIVE |
| M0033-000024 | Don Doko Don 2 (J) [o1].nes | Overdump only | `ab77e2f2747ecb0ac5b32f153944dd7caedd937ac06b538af52ee32896a2c1b6` | INCONCLUSIVE |
| M0034-000002 | 3-D Battles of World Runner, The (U) [hM34][b1].nes | Bad dump only | `c0e554fe5db4102d739f9384cca4348d88ccb41a17dc26e0da55b647469be727` | INCONCLUSIVE |
| M0034-000003 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM34].nes | No bad/overdump label | `27bdd982d99250f7ec8f46f66b6912368239cfcae8413e5bcb14b594124c7887` | INCONCLUSIVE |
| M0034-000004 | Darkseed (Unl).nes | No bad/overdump label | `c79d6268a31ad0291a4d9af947b45dfe4eede9a62960a33f34565716ee75ab66` | INCONCLUSIVE |
| M0034-000007 | Dragon Ball - Shen Long no Nazo (J) [hM34].nes | No bad/overdump label | `82f61141da31088645f5fc488b78da0a4010464a38aad95ea10372e36e2a6e94` | INCONCLUSIVE |
| M0034-000008 | Dragon Ball - Shen Long no Nazo (J) [hM34][T+Eng1.11_TransBRC].nes | No bad/overdump label | `73f4b2281b01afd2cfcfd0442ee339a4ac29136ef38d24431cba50d71522324e` | INCONCLUSIVE |
| M0034-000009 | Dragon Ball - Shen Long no Nazo (J) [hM34][T+Por1.00_TransBRC+CBT].nes | No bad/overdump label | `234d0c1265d73469922d2b20c2fdd17fcfb37caf3f9228a5d3b30d5e2a3637a2` | INCONCLUSIVE |
| M0034-000010 | Dragon Ball - Shen Long no Nazo (J) [hM34][T+Por].nes | No bad/overdump label | `7908f62909073424623ebba6eb962194ecbd7d3a611e18d1c0dafe510935553d` | INCONCLUSIVE |
| M0034-000011 | Dragon Ball - Shen Long no Nazo (J) [hM34][T-Eng1.0_TransBRC].nes | No bad/overdump label | `a444dfc6ba811d03dd8cf3ab8c20de8c599d68cf9f848f5ce2deca94b177ec90` | INCONCLUSIVE |
| M0034-000013 | Dragon Ball - Shen Long no Nazo (J) [hM34][b1].nes | Bad dump only | `7d4e0f78a5bb7a8328b1aa28993a8696ad62c5fe790a767ba317de006911227d` | INCONCLUSIVE |
| M0034-000014 | Dragon Ball - Shen Long no Nazo (J) [hM34][b2].nes | Bad dump only | `1d0b0b0ce532f0cde027bb061b6c8dd092505e6f2859433b716258535699e46e` | INCONCLUSIVE |
| M0034-000015 | Dragon Ball - Shen Long no Nazo (J) [hM34][b3].nes | Bad dump only | `b87c0feb75761ff5e21a4d76b6fe907d1d8d7fac34618b5d09a3aeb68b9b210e` | INCONCLUSIVE |
| M0034-000017 | Dragon Ball - Shen Long no Nazo (J) [hM34][b5].nes | Bad dump only | `7fa7e967d941a85b056f8c2065462124199b722b01c25b339eb1aa20492b7436` | INCONCLUSIVE |
| M0034-000020 | Dragon Ball - Shen Long no Nazo (J) [hM34][o1].nes | Overdump only | `d3bd3fab06c4d18f4f6d69932378bf075d7670777de060ab72216b41d9146f3b` | INCONCLUSIVE |
| M0034-000021 | Dragon Ball - Shen Long no Nazo (J) [hM34][o1][T+Eng1.11_TransBRC].nes | Overdump only | `d614909c0802bac0ff2bb3c7e53a2ac2d0f8770df2d0bc6bc4468048fc7a75f8` | INCONCLUSIVE |
| M0034-000032 | Mississippi Satsujin Jiken (J) [hM34].nes | No bad/overdump label | `1af396e3bf0840e062eccb50bef1464d08b5a8152e81f23208b647017b5660c5` | INCONCLUSIVE |
| M0034-000033 | Mississippi Satsujin Jiken (J) [hM34][a1].nes | No bad/overdump label | `1f06aa279a32df55c12f387f78999bbe3d6282266bd2d4ab5831ff20e0c41d31` | INCONCLUSIVE |
| M0034-000034 | SD Gundam - Gachapon Senshi 2 - Capsule Senki (J) [a1].nes | No bad/overdump label | `445445842dcdc06ce63182d93a1775e3c368938863cc2237a392ba7db4cf73d7` | INCONCLUSIVE |
| M0034-000035 | Takahashi Meijin no Bugutte Honey (J) [hM34].nes | No bad/overdump label | `b246d2ac54564b35765a6ac2153c78104d1a479ede6b9750dcc593613754acb7` | INCONCLUSIVE |
| M0034-000036 | Titanic 1812 (As) [p1].nes | No bad/overdump label | `1fecfcf15257496c2b052be4dc127b2d1c41995357b8b3252b91cbfa5a5479d0` | INCONCLUSIVE |
| M0051-000001 | 11-in-1 Ball Games [p1][!].nes | No bad/overdump label | `87267194dcb87f929d0eb1d91a7417168369e77bd470a7c9c2f788f507f7fdbc` | INCONCLUSIVE |
| M0057-000001 | 54-in-1 (Game Star - GK-54) [p1][!].nes | No bad/overdump label | `b51070a33d520d847a4f725c086e25d4e0797b23a50fb0d1adc24bbc19157222` | INCONCLUSIVE |
| M0064-000001 | Castlevania II - Simon's Quest (U) [ba].nes | Bad dump only | `eba9fed810af35d17c487527343d5cbec1af7d2a70d27d7787e8e7459a52675b` | INCONCLUSIVE |
| M0064-000002 | Darkwing Duck (U) [b2].nes | Bad dump only | `c2edcc379e40b6ff998805ffb0880cd9d284907145665af0a58db18f8ab30ed0` | INCONCLUSIVE |
| M0064-000003 | Darkwing Duck (U) [b4].nes | Bad dump only | `c5639eb77d10318c7b71282854e8580d49844c90d641e1ea7c1de97248167c6e` | INCONCLUSIVE |
| M0064-000005 | Golf (VS) [b1].nes | Bad dump only | `abd6da0ff5890c541761ed360def348d8bc997eaf016dc2e6fef4640800855da` | INCONCLUSIVE |
| M0064-000016 | Peach's Nightmare - No Mercy (Beta) (SMB1 Hack).nes | No bad/overdump label | `034b6dc9d814f397b15f207bbf820f6bf856933e1575c9e3633091b43e0a4180` | INCONCLUSIVE |
| M0064-000017 | Punch-Out!! (U) [o2].nes | Overdump only | `b6db624ed168c9f46191066dfb2925a90e088abf3ead53ab64cfbcb7734b4cf3` | INCONCLUSIVE |
| M0064-000027 | Volguard II (J) [b1].nes | Bad dump only | `7782daadd65ca04e7b6d4a5b76938fbb7f6381464519cff6540d63aa941745d8` | INCONCLUSIVE |
| M0064-000028 | Volleyball (U) [b1].nes | Bad dump only | `3132a40970303651a21747e3d4ae6ab019c4a0d5e7e68ceb60cbbe501a9a7a02` | INCONCLUSIVE |
| M0065-000001 | Adventures of Tom Sawyer (U) [b2].nes | Bad dump only | `f46259601df34b3803168d96a4434ef5ba7fed89402d1a18d98994f2e8549414` | INCONCLUSIVE |
| M0065-000005 | Bugs Bunny Crazy Castle, The (U) [o2].nes | Overdump only | `9e8e7821b92605356efaaac5b90c6594fb1081ae130f4424ee3d2e654d2de873` | INCONCLUSIVE |
| M0065-000009 | Golf Grand Slam (U) [b3].nes | Bad dump only | `7bfbe9e47e1d0b98029e953968c83035ac0c47d62b7ae40205244f844185b4cd` | INCONCLUSIVE |
| M0065-000010 | Guerrilla War (U) [b1].nes | Bad dump only | `dd564b2ac496839d997e36387d0da60b1a8ebdfbd670acc50144dacc15ccfeb1` | INCONCLUSIVE |
| M0065-000014 | Knight Rider (U) [b4].nes | Bad dump only | `7b0b7fff8203605264b7ac62b9e3686b5ec98892c5237cfdfd43760f3318a369` | INCONCLUSIVE |
| M0065-000015 | Muppet Adventure - Chaos at the Carnival (U) [b3].nes | Bad dump only | `55ccff9147e8842e5d51c41030fa0fca7c1e36797827f75e27bad07da99469f9` | INCONCLUSIVE |
| M0065-000019 | Phantom Fighter (U) [b3].nes | Bad dump only | `cf05b20f701c9e85abc421976114e9d96a2c2f5ee095fb7e834182606b974e32` | INCONCLUSIVE |
| M0065-000020 | Pictionary (U) [b1].nes | Bad dump only | `252dc02e859c651f94b7002dd22f7b6f79a3e91863eb1235e814e07b8ba76b22` | INCONCLUSIVE |
| M0065-000022 | Skate or Die 2 - The Search for Double Trouble (U) [b5].nes | Bad dump only | `92bb938e5d5a11d7c2d19c2063a8ee34295e3ceb82380c65d9a9294cfc3e2e6e` | INCONCLUSIVE |
| M0065-000024 | Snoopy's Silly Sports Spectacular (U) [b1].nes | Bad dump only | `fa4e0b569b87f1ff70697b75341ee7fea9b3bc057145758dd3e677f3225d848f` | INCONCLUSIVE |
| M0065-000028 | Track & Field 2 (U) [b2].nes | Bad dump only | `842d3bfdcc95d966c0e9af62004d7f0571f04bd29d01c0433323453469a791af` | INCONCLUSIVE |
| M0065-000029 | Warpman (J) [b1].nes | Bad dump only | `f6ffa1a47ea5d2f8cf30ddc32d397280bd5b702b81cf56b60820e13a23dec7bd` | INCONCLUSIVE |
| M0065-000030 | Win, Lose or Draw (U) [b1].nes | Bad dump only | `ce85a6240bedd6f855ffe04ff78dd01fb76f70ace0c6aa2e2891f6d756ab0ff1` | INCONCLUSIVE |
| M0065-000031 | Zippy Race (J) [b1].nes | Bad dump only | `789df9c4224a7916e3ab8ced012d4dd3d664aec5a115c51d3675516124781509` | INCONCLUSIVE |
| M0066-000003 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66].nes | No bad/overdump label | `47dba2f41c1ec8294f2c55f8a93942ee17e06d64ba22e2494360ce9725b264a2` | INCONCLUSIVE |
| M0066-000004 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][b1].nes | Bad dump only | `92ccf4f89668283a38136c7c4f6b45c502d2357ebfe122963cebbf41414aa6cb` | INCONCLUSIVE |
| M0066-000005 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][b2].nes | Bad dump only | `5ba984b26dd3f0e024b3cd0ce5aa853e438ee87894d98634bebf0dc073f381d0` | INCONCLUSIVE |
| M0066-000006 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][b3].nes | Bad dump only | `2f0411efc62bd834af75d356264f09f551dd5a5aff5ab6a64125dc98150dde74` | INCONCLUSIVE |
| M0066-000007 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][b4].nes | Bad dump only | `8ff148065ee03df06102df62f703588dc384c76fcd3d5348be42c4fcc7aa85ad` | INCONCLUSIVE |
| M0066-000008 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][o1].nes | Overdump only | `7a4a477333f814221d3ca4ed90a130284e261e753cd81886023bf824427a3d2e` | INCONCLUSIVE |
| M0066-000026 | Dragon's Lair (U) [b1].nes | Bad dump only | `fcb0ab0b579cd3488170b48c4f00ffecff9c7075c60cb699fc16dff5c51359fe` | INCONCLUSIVE |
| M0066-000027 | Family Block (J) [b1].nes | Bad dump only | `d4984ae1b19c8e95e5c260aaf6b3f346a34f66da136f12f108542b2c46acac5a` | INCONCLUSIVE |
| M0066-000032 | Jajamaru no Daibouken (J) [b1].nes | Bad dump only | `5fafc5e81fe343ca72c777d829dd37490a8132e63cc009ae6581996a55a76a1b` | INCONCLUSIVE |
| M0066-000033 | Jajamaru no Daibouken (J) [o1].nes | Overdump only | `f32d6707703fcfd74cd2ce48177c2a3e5c590114ce5c790b24dfddd463d84e8d` | INCONCLUSIVE |
| M0066-000034 | Jajamaru no Daibouken (J).nes | No bad/overdump label | `5d051b6c131d3d61a7d27fc00092748a66991b6279f80c9472b6938f2db72174` | INCONCLUSIVE |
| M0066-000035 | Loopz (U) [b1].nes | Bad dump only | `698741297a5904377b4eeef9dff04b20816ad51ba945a6f2840893584dfa61a6` | INCONCLUSIVE |
| M0066-000036 | Majou Densetsu 2 - Daimashikyou Galious (J) [b2].nes | Bad dump only | `9b5fa3378f21e771cd5b2aa91fcd6fb9c05b700603505038a5bc0b4244713e22` | INCONCLUSIVE |
| M0066-000041 | Mobile Suit Z Gundam - Hot Scramble (J) [o1].nes | Overdump only | `e6aa51079b7d44729e965f516bfd5f53624149ab66df7c9619cbc40df5743d18` | INCONCLUSIVE |
| M0066-000044 | NFL Football (U) [b2].nes | Bad dump only | `8eda8844a64034814e67b15d97306c8774593928b13c5ac5726309d512ef75d7` | INCONCLUSIVE |
| M0066-000045 | Paris-Dakar Rally Special (J) [b1].nes | Bad dump only | `cfa85425bb8d42a90ba66fb1d65b1ea0144319310334e5ed1c0e7565588e32ad` | INCONCLUSIVE |
| M0066-000048 | Rockman (J) [b1].nes | Bad dump only | `333861a1bd076ade9593b3dc398f4b5009a1c601a4ef9234dd93dc85ecf499e3` | INCONCLUSIVE |
| M0066-000049 | Skate or Die! (U) [b1].nes | Bad dump only | `aa723513fe1ab17a953de41d5a89fc925406318120786479025f009cc5a0679d` | INCONCLUSIVE |
| M0066-000055 | Takahashi Meijin no Bugutte Honey (J) [b1].nes | Bad dump only | `10936fcb4600e7f06afd8c0cc46513ad87d2b0ce25ea75b761fa97825fda434e` | INCONCLUSIVE |
| M0066-000065 | Youkai Kurabu (J) [o1].nes | Overdump only | `136c02a8938121bd050e4f893a60b177123e581693014359414a7a142ee4d5ec` | INCONCLUSIVE |
| M0066-000066 | Youkai Kurabu (J).nes | No bad/overdump label | `72b3dc31f2a4b5ee4e132e508502415924da2f8ed7fabe3c9d1fb3bba9184211` | INCONCLUSIVE |
| M0067-000008 | Urusei Yatsura - Lum no Wedding Bell (J) [hM03][b3].nes | Bad dump only | `44b2a0c7df02dae3501808b9a154dcef431f8c3477de0830ef4b88078a6a4b2f` | INCONCLUSIVE |
| M0068-000012 | Nantettatte!! Baseball (J) [b1].nes | Bad dump only | `9a1a9171bb20dc2ceadb1c7cfa45091af8f2b7cb55aec0c0e40dbb20c848e6ad` | INCONCLUSIVE |
| M0068-000013 | Nantettatte!! Baseball (J).nes | No bad/overdump label | `c59a4af4511d7fb2a190fc55fbfc29b37b441ff8a03a663e47c780896df22e12` | INCONCLUSIVE |
| M0068-000016 | Questionable Crystalis (Hack) [a1].nes | No bad/overdump label | `91f70526864bd5ea01e610fc96d87736ded31eb405ecc0d678f8ba98bee4e991` | INCONCLUSIVE |
| M0068-000017 | Ring King (U) [b2].nes | Bad dump only | `f3489f176d0c0d51fc3721ddde9b198c5aff1c54abb068baddba6394d8f4c68d` | INCONCLUSIVE |
| M0068-000018 | Vindicators (U) [b2].nes | Bad dump only | `13f9ebf143f38e45f942ca65e8c9589ce63790dffd4533e59998fa6e46bff70c` | INCONCLUSIVE |
| M0070-000003 | Family Trainer - Manhattan Police (J).nes | No bad/overdump label | `7825a6aaffd10e82f3b93f5659b93d9a99e48cfaae45e3020f526454a7eaf5cc` | INCONCLUSIVE |
| M0071-000002 | Bee 52 (U).nes | No bad/overdump label | `5d3ac187984e05291dc7cd473586b8184a9881a9b5eb065d61626ecd0d6d5555` | INCONCLUSIVE |
| M0071-000003 | Big Nose Freaks Out (U) (Aladdin).nes | No bad/overdump label | `b06b7258a394cb279979a88d546ab81ad216f2912b6bfdace15aad3c8d982c21` | INCONCLUSIVE |
| M0071-000005 | Big Nose Freaks Out (U).nes | No bad/overdump label | `9a182dd7733ee67b9290332f83c77f69ea97e9d9213f2df1cd464355122d8024` | INCONCLUSIVE |
| M0071-000018 | Fire Hawk (Unl) [b2].nes | Bad dump only | `57fed78fa7397854e0f2f85df55d4317dab66459c359ff2048f81cb865723555` | INCONCLUSIVE |
| M0071-000021 | Linus Spacehead's Cosmic Crusade (Aladdin) (U) [b1].nes | Bad dump only | `8294c40be74a7f9891c665471bf291bbc788d108a5f8c5b4d906f8b9f00bfdc7` | INCONCLUSIVE |
| M0071-000026 | MiG 29 - Soviet Fighter (U).nes | No bad/overdump label | `4b684706acfa3ff6369f886a800ec894a1979ec9a34d0bf6431cbf2152bff77c` | INCONCLUSIVE |
| M0074-000003 | Ji Jia Zhan Shi (As) [b1].nes | Bad dump only | `ddb564513c611b0c32c90ad9d842de59cb185c0103cb75b164089ea75400f348` | INCONCLUSIVE |
| M0075-000007 | Ganbare Goemon! - Karakuri Douchuu (J) [b1][T-Eng1.01_NeoDemiforce].nes | Bad dump only | `1bdfc38887a56eedf5b383e0e796a74ebc808dd3fda4d33ed431acecd4015107` | INCONCLUSIVE |
| M0075-000008 | Ganbare Goemon! - Karakuri Douchuu (J) [b1][o1][T-Eng1.01_NeoDemiforce].nes | Both labels | `965f8ad7788387a2832e8eca12dfe23429caec309da1785b2b8a0ffd5ada7a43` | INCONCLUSIVE |
| M0078-000004 | Uchuusen - Cosmo Carrier (J) [b1].nes | Bad dump only | `58c6c59fa5e1520bbbbc1b243c30b6eefe0ee77f63cd45a936e1efd87f1f98d0` | INCONCLUSIVE |
| M0078-000005 | Uchuusen - Cosmo Carrier (J).nes | No bad/overdump label | `b9f46c956ca652a930d8f4d4d8a9abb23cece8a4b311159069a65cf33eb30b78` | INCONCLUSIVE |
| M0080-000001 | Fudou Myouou Den (J) [o1].nes | Overdump only | `a9687fc4ce29b828f994938b24afa389fc845551b76e0661ece8269caf336bd8` | INCONCLUSIVE |
| M0080-000002 | Fudou Myouou Den (J).nes | No bad/overdump label | `a2465ef086ce3826c2f62d96d044241f2900eca9cbc98b0ebd331802d811a8d1` | INCONCLUSIVE |
| M0080-000003 | Kyonshiizu 2 (J).nes | No bad/overdump label | `8b31c5e7e3fbd749b6ea4a04e3854fdb89865aaa4bd8681c0e05659f438c41de` | INCONCLUSIVE |
| M0082-000001 | Kyuukyoku Harikiri Koushien (J) [b1].nes | Bad dump only | `73b29f2cea69159b8a7326f9181b325c5e005cb4b9c36b7ed0d83271eebf438f` | INCONCLUSIVE |
| M0082-000002 | Kyuukyoku Harikiri Koushien (J) [b1][o1].nes | Both labels | `1de059d61cfa3c531cc5cdceae19a9c90adf029bf1576f8673b77e5723fed4f8` | INCONCLUSIVE |
| M0082-000003 | Kyuukyoku Harikiri Koushien (J) [b2].nes | Bad dump only | `065ffe2677b47a142d9c736a29d01c9fcc0a937d680c054f1d0e131f231adaf9` | INCONCLUSIVE |
| M0082-000004 | Kyuukyoku Harikiri Koushien (J).nes | No bad/overdump label | `fa8d4c5f4a9064851ad1526427d32a0c709a6df57011e9317d2a582d1fa7d761` | INCONCLUSIVE |
| M0090-000002 | Mortal Kombat 3 - Special 56 Peoples [p1][b1].nes | Bad dump only | `f3fc699ff4c034aeaf9a2e6309dc00687fe8a3875f97cf2d75b80be5d683d891` | INCONCLUSIVE |
| M0090-000005 | Mortal Kombat 3 - Special 56 Peoples [p1][b4].nes | Bad dump only | `f023b7feee03ca2517f70abca9f42949db24c566e10fa7505216199d72927bd1` | INCONCLUSIVE |
| M0090-000006 | Mortal Kombat 4 [p1][b2].nes | Bad dump only | `776232e6db32457190c81ea911d7c70ec10e8d8625be37572ee60983c06c44dd` | INCONCLUSIVE |
| M0099-000001 | Balloon Fight (VS) [!].nes | No bad/overdump label | `0974145042174e4bcc4aab67cbbb5c8f95ca6c0008b55f185e498dd9568241b7` | INCONCLUSIVE |
| M0099-000002 | Baseball (VS) (Player 1 Mode) [a1].nes | No bad/overdump label | `b34cfee893d16c1684ccf858786662c9ad415cb55645a802204bc4f5eedc308e` | INCONCLUSIVE |
| M0099-000003 | Baseball (VS) (Player 1 Mode) [a2].nes | No bad/overdump label | `96e79e759b8a72edf71249dfebe7c998714d3d3c8465f20301e25b7519283b4d` | INCONCLUSIVE |
| M0099-000004 | Baseball (VS) (Player 2 Mode) [a1].nes | No bad/overdump label | `944a0272a3e6cd0eb471d0f0b077fc9a308be0fccd5673b3c6fbcd49b5a86ddf` | INCONCLUSIVE |
| M0099-000005 | Baseball (VS) (Player 2 Mode) [a2].nes | No bad/overdump label | `edfef341c6d4346071ff854c3ba8af90d6bf04eb4a138442006c5290f01ed419` | INCONCLUSIVE |
| M0099-000006 | Baseball (VS) [!].nes | No bad/overdump label | `b95791e300e838dcc50104e0bdac492fd84c386da107cfd0c6f1d2b442bbc1ea` | INCONCLUSIVE |
| M0099-000017 | Ice Climber (VS) (Player 1 Mode).nes | No bad/overdump label | `b0281b9df1ffd29d3c8d8548d722857bbfb4b578d6350f83774a77a79bc87612` | INCONCLUSIVE |
| M0099-000018 | Ice Climber (VS) (Player 2 Mode).nes | No bad/overdump label | `d4b5ab9ec5189329ebb412fa9359108a189d6f6600bf4a739eb43df42bfe2c3e` | INCONCLUSIVE |
| M0099-000024 | Mahjong (VS) [!].nes | No bad/overdump label | `a5105974b081bf0e75d5a5d181b0c520cb72c2ce1bb5e7ac77f10934d02ed39d` | INCONCLUSIVE |
| M0099-000032 | Tennis (VS) [!].nes | No bad/overdump label | `e2d3ddc1b7e737e119df24f2d06bc736510e2c48b17d612dfefadf54a9ff073f` | INCONCLUSIVE |
| M0099-000033 | Tennis (VS).nes | No bad/overdump label | `00ec471ceefda2281b4a76d4f6a976cec9767affde8fd9b4c52422e4bb4901e8` | INCONCLUSIVE |
| M0099-000034 | Tetris (VS) [a1].nes | No bad/overdump label | `7f3c775fde46de44f2fc777a89e01226ac805534fb99566077e554fd6be4a6ae` | INCONCLUSIVE |
| M0099-000036 | VS Blink (SMB1 VS Hack) [o1].nes | Overdump only | `d4afc81627d5046cccf0b69c518cd0d6097b25990be6d7291574380795635067` | INCONCLUSIVE |
| M0099-000037 | VS Blink (SMB1 VS Hack).nes | No bad/overdump label | `4f873bc6a4f398b29807031a399bb9b43e8562d3b1259180c204fc732987a5a3` | INCONCLUSIVE |
| M0099-000041 | VS Super Mario Bros. (VS) [o1].nes | Overdump only | `ded9969c877df04c86937a16ac2e959cd3d72bfec05b94f33463442377be6b5a` | INCONCLUSIVE |
| M0099-000043 | Wrecking Crew (VS) [!].nes | No bad/overdump label | `99ff5a1151f8c35e3cf007f8afbc1504e47388fd6aaebbe1270cd004a50dc9b6` | INCONCLUSIVE |
| M0107-000001 | Magic Dragon (Unl).nes | No bad/overdump label | `2264cce2693cf5c9e32070aa61e64c5d491465e144dc78611f82f9ec48c99c2d` | INCONCLUSIVE |
| M0113-000005 | Deathbots (U) [o1].nes | Overdump only | `a2cdaa9e87bbbd9b829cd56d60b307e256686170b7b680d8083721f964ab354a` | INCONCLUSIVE |
| M0117-000001 | San Guo Zhi 4 - Chi Bi Feng Yun (As) [!].nes | No bad/overdump label | `dee4d95f36a621b85cfba3e7ecba7a83cda3814bb0d96f76b6502f616f21c25f` | INCONCLUSIVE |
| M0120-000001 | Doraemon World 3 (Doraemon Hack).nes | No bad/overdump label | `1393d5c7062d82f9d99fc112524321ec78a6cd9ff7692464cf90448804811e64` | INCONCLUSIVE |
| M0140-000001 | Bio Senshi Dan - Increaser Tono Tatakai (J) [!].nes | No bad/overdump label | `2f004789bd07bcb4efd091f2f4e14e8814e76456243aa2fac613356e8a0c04ee` | INCONCLUSIVE |
| M0140-000002 | Bio Senshi Dan - Increaser Tono Tatakai (J) [T+Eng_Abstract_Crouton].nes | No bad/overdump label | `9bf4ef638741a465650a2f91b180e5bd85a1a4e4ae820d916998caf147130d76` | INCONCLUSIVE |
| M0140-000003 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][T+Eng1.5_Abstract_Crouton_Productions].nes | No bad/overdump label | `2f09924ff61adc336c706553c0127b3110220d464db3566e9b9af493b08df8a3` | INCONCLUSIVE |
| M0140-000004 | Bio Senshi Dan - Increaser Tono Tatakai (J) [hM66][o1][T+Eng1.5_Abstract_Crouton_Productions].nes | Overdump only | `2748452d053db5e30ea212a0b157c88f0652f624ba055b3a984706ce7360b17a` | INCONCLUSIVE |
| M0140-000005 | Bio Senshi Dan - Increaser Tono Tatakai (J) [o1][T+Eng_Abstract_Crouton].nes | Overdump only | `be56c972970205461705f2834378d5ae58129c48dbd71c9feecc7caae0221e92` | INCONCLUSIVE |
| M0151-000001 | Goonies, The (VS) [b1].nes | Bad dump only | `bb40be0d68a4245ec6bdb7ad010ac4abf74ec976f61a0d8486287344f9135d8d` | INCONCLUSIVE |
| M0151-000002 | Goonies, The (VS) [o1].nes | Overdump only | `712bbfaad88216f05852d6f452955b3365e8b8997d537dc373eb9f07b4070fe4` | INCONCLUSIVE |
| M0151-000003 | Goonies, The (VS) [o2].nes | Overdump only | `77dc30aaf79f60f794717d55fc48755162d67744406d8a3cad7e63e713c1ac6e` | INCONCLUSIVE |
| M0151-000004 | Gradius (VS) [b1].nes | Bad dump only | `12a5f59924b7a1452ecd0504df275328d6b63f2a1bac5deeaa783c8e5cb3fcf4` | INCONCLUSIVE |
| M0151-000005 | Gradius (VS).nes | No bad/overdump label | `7846c2cbd226a6a6c9d789de987f9d6dd26e6d5d1707e8ba6ad72ac59d6689b1` | INCONCLUSIVE |
| M0151-000006 | VS TKO Boxing (VS) [!].nes | No bad/overdump label | `a6332035a8cb8532132496eccc91d6d46f241eb5c52360b78d31e453b9edbb9e` | INCONCLUSIVE |
| M0151-000007 | VS TKO Boxing (VS) [a1].nes | No bad/overdump label | `3f0e20eed1645f389d377ab209235d10a90aa54bed04dedbb02019e63f709483` | INCONCLUSIVE |
| M0164-000001 | Final Fantasy V (Unl).nes | No bad/overdump label | `5e3f557de5c130cfcfc9c95eccaa075a052f95e1f59b1d85aaafda38740589db` | INCONCLUSIVE |
| M0166-000001 | China Forever (Unl).nes | No bad/overdump label | `fcfbc8a00ef66d4021dbbbfa5d096cb0bd8e7181ec08c50f62daf51fcde928c0` | INCONCLUSIVE |
| M0185-000005 | Banana (J).nes | No bad/overdump label | `41449a160fc1d8af45ed804af8ba193fae9d9a9a24fa3a3c47c2652bfb0cd777` | INCONCLUSIVE |
| M0185-000006 | Bird Week (J) [b1].nes | Bad dump only | `c3d1cb24b8e21bb0bec388354f3aa41a3be09ff6ed4a5500dfc8abe9836938a7` | INCONCLUSIVE |
| M0185-000012 | Sansuu 2 Nen - Keisan Game (J) [b1].nes | Bad dump only | `c33196e08d4940f8710dbf6981263e0fc1a0c802cabe846288220fd18b7731b0` | INCONCLUSIVE |
| M0185-000014 | Sansuu 3 Nen - Keisan Game (J).nes | No bad/overdump label | `d5c8ba1e5242bdbb0570f507226dc99a5180cb683fa2af97b10ff8e83980636a` | INCONCLUSIVE |
| M0187-000002 | Sonic 3D Blast 6 (Unl) [h1].nes | No bad/overdump label | `7c57cdf050755e8ba6e786ff0ef972241269795c8580862f9744b34dc7eaaa2a` | INCONCLUSIVE |
| M0188-000001 | Karaoke Studio (J) [h1].nes | No bad/overdump label | `ab93e0a46597df0af9266947667432317b1bcb1cc7d582e722712842629558fb` | INCONCLUSIVE |
| M0188-000002 | Karaoke Studio (J).nes | No bad/overdump label | `04bcf7f77a943a48bd417a9c45db408d1e6fc04f3c59d0ff0affbd4f61288c6f` | INCONCLUSIVE |
| M0188-000003 | Karaoke Studio Senyou Cassette Vol 1 (J).nes | No bad/overdump label | `a8f9e9b5f7439e0674a1f3aaf40368e716bfa5693ad92682b9c4f48489bb2651` | INCONCLUSIVE |
| M0188-000004 | Karaoke Studio Senyou Cassette Vol 2 (J).nes | No bad/overdump label | `0f29d39217c0be678394ff30ad6c173d15fe14827eb76244c0b813674ad5ccd7` | INCONCLUSIVE |
| M0189-000003 | Master Fighter 2 [p1][a2].nes | No bad/overdump label | `8e37ddeb9385e106a7e7dce3f70bdb4a35404043616c29e78b0bca845cad3b0a` | INCONCLUSIVE |
| M0189-000006 | Thunder Warrior [p1].nes | No bad/overdump label | `6eba6a209e0d60c63d73e2e02b858b9580fd40e719775ffe43ae940a61ba57a2` | INCONCLUSIVE |
| M0193-000001 | Deep Dungeon 4 - Kuro no Youjutsushi (J) [T-Eng].nes | No bad/overdump label | `4fffd21c3798741ff72ef6253df6948acc782314bd92028dc2cce8600e4fde65` | INCONCLUSIVE |
| M0193-000002 | Fighting Hero (Unl).nes | No bad/overdump label | `dc4f118ef1f1a920fb3abcebfff8916a11d6d254a87b3e2ab8292724fa788717` | INCONCLUSIVE |
| M0195-000001 | Choplifter (J) [hM03][o3].nes | Overdump only | `90e0636bec3417ba5a362428acb4846681536ec418b31ae4697c530779560ae3` | INCONCLUSIVE |
| M0210-000001 | Mortal Kombat 2 (Unl).nes | No bad/overdump label | `615bf406b2bc6e4a4d2491d51b9f823859ea66e7519c553c787ed5f403856b71` | INCONCLUSIVE |
| M0228-000001 | Action 52 (E) [b1].nes | Bad dump only | `743c57c2d589ca06fa8aef61f00752983515b129e0f90b0a26324137dd63ec65` | INCONCLUSIVE |
| M0228-000002 | Action 52 (E) [o1].nes | Overdump only | `3f0a111caa012a3b52aced48687e00c7ce32e5821bdfaa7ead08bd1ca391a146` | INCONCLUSIVE |
| M0228-000003 | Action 52 (E).nes | No bad/overdump label | `1c44c940b14f67a5a9135696a16898eeab3ee5b879d50d5ba1eba9a0a9ceb05c` | INCONCLUSIVE |
| M0228-000004 | Action 52 (U) [!].nes | No bad/overdump label | `5d7fcec0fe96796cac020d45b79072d971dc0dd6f8d856ceeb30046ad002e3ce` | INCONCLUSIVE |
| M0232-000004 | Quattro Arcade (U) [b1].nes | Bad dump only | `be6b2be5b686630dc04372199f7d5a3f68b3bd88d968ca1578fa6a1cc1cd7d60` | INCONCLUSIVE |
| M0232-000009 | Quattro Sports (U) (V3 Plug-Thru Cart) [a1].nes | No bad/overdump label | `5017d8e7ac2534e55d8f24e10d6c8747785559f141d43a3b495cdf2d39435822` | INCONCLUSIVE |
| M0240-000002 | Jing Ke Xin Zhuan (As) [a1].nes | No bad/overdump label | `318ef6ec4dc51d03e9b5b1a163b1343bdf6b27d88f4d862e1ed5980c24ff8810` | INCONCLUSIVE |
| M0240-000003 | Jing Ke Xin Zhuan (As).nes | No bad/overdump label | `3ea31a72b1f3ea26dfca4ed3b8642e51db81d551be384056da31c6d16ab8b966` | INCONCLUSIVE |
| M0241-000002 | Gun Hed (J) [b1].nes | Bad dump only | `fcedb84abc2781bcd1d7de98b871699493e34bc0203799f3f3b4b2988e71e0cb` | INCONCLUSIVE |
| M0245-000002 | Dong Fang de Chuan Shuo - The Hyrule Fantasy (As) [b1].nes | Bad dump only | `1477be63003a8c17d89cd3461618619cc9dc4086894da334d24562b53bee6cf8` | INCONCLUSIVE |
| M0245-000004 | Dragon Quest (Unl) [b1].nes | Bad dump only | `ef1901a1d05730033ac15d2321320c5cf9f7a3210c714103d2a290fac24d51f7` | INCONCLUSIVE |
| M0245-000005 | Dragon Quest (Unl).nes | No bad/overdump label | `4329d4670b55da7387e6a5037ce4cf5146922865a7cccc6130185e6bc553c316` | INCONCLUSIVE |
| M0245-000013 | Yong Zhe Dou E Long - Dragon Quest V (As) [b1].nes | Bad dump only | `e4095284b3554073f5707010cf246ceeeb5c0aa61d3816f2b05581809e2165d3` | INCONCLUSIVE |
| M0245-000014 | Yong Zhe Dou E Long - Dragon Quest V (As) [b2].nes | Bad dump only | `f13bc164e07f3bc9f6791f559c8ed8daea8d19d76028c310f86c7b1c289f7e5a` | INCONCLUSIVE |
| M0245-000016 | Yong Zhe Dou E Long - Dragon Quest VII (As) [b1].nes | Bad dump only | `e72ef2c1ac1302c626e620512cb05555e97c4fbfb769c4d895159e0063620ec7` | INCONCLUSIVE |
| M0249-000002 | Duo Bao Xiao Ying Hao - Guang Ming yu An Hei Chuan Shuo (As) [b1].nes | Bad dump only | `9494e80c7d76c062c8e1ecdd74ca4ac10aed3d0c4f8b7389689a6bd4640cab19` | INCONCLUSIVE |
| M0249-000007 | Shui Hu Zhuan (As) [a2].nes | No bad/overdump label | `210ae74863f9649b2059dd1f0e2240a7625deafae0e8dedd39b1274503f0435c` | INCONCLUSIVE |
| M0251-000001 | Super 8-in-1 99 King Fighter [p1].nes | No bad/overdump label | `a3d68ece75f009133e8b9c8210d95cb50cc4a00aaef9c1d7629fb9b48c9eb935` | INCONCLUSIVE |
| M0254-000002 | Pikachu Y2K (Unl) [b1].nes | Bad dump only | `d9c0a056c7ef24d1c94675e49be85b7e284cdf2c82d439bf161cafbc8f56cd7f` | INCONCLUSIVE |
| M0255-000003 | 110-in-1 [p1][b2].nes | Bad dump only | `0a19d07c3d202df23881c5aa4f975b53e29b8c1225fcb78909da42dbeaa93bf8` | INCONCLUSIVE |
| M0255-000004 | 110-in-1 [p1][b3].nes | Bad dump only | `59e1ed097bdbaa75f5faa7d47284672a7c6a33c6dd58f6e6459355374fd95760` | INCONCLUSIVE |
