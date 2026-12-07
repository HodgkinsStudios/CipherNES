# CipherNES v1.2.2 CP003 — targeted MMC1/MMC3 development

## Authoritative input and outputs

CP002 archive independently verified against all four stored checksum entries; no merge or restart. CP003 source, documentation and binaries local only; GitHub unchanged. ROMDump mapper 1 and 4 archives were reassembled from their two Drive parts (all 404 targeted primary unresolved hashes matched). Mapper 67/68 archives retrieved for VS research only. No ROMs, BIOS, or commercial framebuffer images included.

## Changes

- MMC1/155: explicit NES 2.0 volatile CHR RAM size, physical mirroring/bank geometry, CHR open bus when absent. Mapper 4 declared volatile backing size respected. Existing legacy and NVRAM behavior retained. Scope size limits documented in source.
- MMC3: six-bit R6/R7 PRG register addressing on standard geometry; retain legacy extended bank behavior for >64 8-KiB PRG banks. Synthetic regression isolates these corrections; no claim they caused the commercial promotions.
- Added `mmc1_chr_ram_geometry_test.cpp`, `mmc3_prg_address_lines_test.cpp`. 51/51 ROM-free tests, clean non-LTO Ubuntu build, exact 6000-frame AccuracyCoin final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147 reference). External diagnostic tables unchanged. No GUI/gameplay certification.

## Compatibility evidence

404 distinct primary unresolved images: 107 mapper 1, 297 mapper 4. 404 CP002-core 600-frame baseline runs (seven loader rejections reproduced), then 103 loadable mapper 1 on CP003 candidate at 1200 frames, 44 selected mapper 4 candidate at 600 frames. 551 executions total. Start pulse at frame 301; isolated runtime directories, exact SHA-256 checks; sampled native frame SHA-256 in CSV/raw JSONL. Manual visual adjudication of candidate title, menu, or equivalent only. 93 primary startup PASS promotions (53 MMC1, 40 MMC3); 70/70 directly comparable same-timing/same-frame promoted milestones match CP002 framebuffer byte-for-byte. Most are verification gains rather than demonstrated fixes. All other verdicts retained. Excluded-dump register unchanged. Explicit PAL for Action in New York (E) and Retrocoders demo; PAL was unintentionally selected for the PaladinKnights translation by substring, no promotion and must retest NTSC. Other region-labelled titles tested NTSC only, not PAL acceptance. No claim of sound, peripheral, or gameplay completeness. Screenshots reviewed locally, hashes preserved rather than commercial frames. Seven known truncated load failures remain unchanged; no padding fabricated.

| Primary | CP002 | CP003 |
|---|---:|---:|
| PASS | 5,082 | 5,175 |
| GRAPHICS_FAIL | 52 | 52 |
| LOAD_FAIL | 18 | 18 |
| INCONCLUSIVE | 701 | 608 |

Compatibility 88.42% (5,175/5,853). Remaining 678 primary, 1,447 excluded, 2,125 combined unresolved. Of those 1,814 were not retested CP003. See exact rows and frame milestones in `CP003_STARTUP_RETESTS.csv` and `CP003_UNRESOLVED.csv` (archived privately).

## Open tasks and decisions

VS Platoon archive variants: legacy mapper 1 alternate and mapper 68 base/bad-labelled images share PRG CRC32 e2c0a2be. The base CHR CRC32 689df57d matches documented arcade ROM set; alternate CHR differs by four bytes, bad-labelled variant by 242. Documented hardware is Sunsoft-3/mapper 67 with RP2C04-0001. No remap or speculative arcade-board change shipped. Investigate real board metadata, cabinet RAM and mirroring with controls before changing verdicts. Three exact stored-image hashes: alternate `6578bc336a82046faeabdd7ea6d900a919e1f860687daa82a41c6753828bbec5`; base `f29b8cda9f057971b3fd6e7c9a23f05c4aca542d675c783975bad72437758b6f`; bad-labelled `67d43b6dc06deb6e8000972f6f8460d601fbb4790eef4c966a613d0fd41cee2c`. Next prioritize remaining mapper 4/1 cases, extended region-specific runs, other mapper clusters and external diagnostic failures. Full VS cabinet/security/DualSystem, commercial gameplay, PAL behavior, and full diagnostic sweep still open.

References for board behavior: https://www.nesdev.org/wiki/MMC1 ; https://www.nesdev.org/wiki/MMC3 ; https://www.nesdev.org/wiki/INES_Mapper_067 ; https://www.nesdev.org/wiki/Vs._System .
