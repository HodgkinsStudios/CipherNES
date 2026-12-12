# CP036 — Graphics and load failure repairs

Restored CP035 outer SHA-256 `168572ac141bd0072f7de44ef876f282afa26327e7e4c70e2ac8060ff94b1540`, verified against Drive metadata; all 12 inner checksums passed. User changed priority to confirmed graphics/load failures before returning to inconclusive. Full collection remains 10,783 original identities.

## Results

**9,077 PASS (84.18%), 190 GRAPHICS_FAIL, 275 LOAD_FAIL, 1,241 INCONCLUSIVE; 1,706 unresolved.** 34 promotions (33 graphics failures and one loader failure). No changes to inconclusive or other prior verdicts.

- Restored 16 mapper archives (9,678 exact inventory hashes); 446 confirmed failures structurally examined (191 graphics and 255 load). The 255 baseline loader rejections were reproduced; 254 remain rejected in the final build, 1 now accepts. Of these remaining rejections 253 are shorter than the legacy header declaration, one (Crawlin PD alternate) has complete declared geometry and requires further investigation. 139 rejected images match a longer passing sibling's entire available post-header byte prefix; 129 also match PRG/CHR counts and trainer flag. This is strong truncation evidence but not a proof of corruption for every case. 21 historical load failures not restored this pass. No padding or missing bytes synthesized.
- Exact stored-image header correction table (26 entries) requires full original header, stored size, full stored CRC32, and canonical declared payload CRC32. 25 graphics fixes and Tekken 2 load repair (wrong CHR count: 64 declared versus 62 complete banks matching passing sibling; no bytes appended). Controls chosen by byte-identical mapped data and verified output. No filenames, emulated instruction hacks, or changes to ROM files. CRC guards are identification checks, not cryptographic guarantees; evidence uses SHA-256 and byte comparisons. Some corrections affect mapper identity or RAM flags, so old save-state compatibility is not certified.
- General Namco 175/340 legacy database lookup now hashes the bounded declared PRG/CHR span even if unused archival trailing bytes exist. Three mapper-19 archive originals (Chibi Maruko-Chan, Family Circuit '91, Heisei Tensai Bakabon) now match the passing controls; their prior header-only trials failed. Existing database keys 0C47946D, C247CC80, 81B7F1A8. Truncated payloads are still rejected. Synthetic zero-filled CRC fixture proves the bounds and tail behavior; no commercial bytes are used in tests.
- Five verification-only promotions: Sqoon, Haja no Fuuin, Sesame Street Countdown, Final Fantasy II translation, Captain Skyhawk. Shin Satomi remains GRAPHICS_FAIL: samples match a passing sibling but no clearly sufficient visual milestone; retained conservatively. 35 initial candidates tested (105 executions), 29 intermediate final/extended executions, 35 combined final executions. All 34 promoted original hashes verified against original inventory and paired controls. [Startup evidence](CP036_STARTUP_RETESTS.csv), [all probe hashes](CP036_PROBE_RESULTS.jsonl), [failure integrity](CP036_FAILURE_INTEGRITY.csv), [baseline/final load evidence](CP036_LOAD_FAILURE_TRIAGE.csv). Controls and trial ROM files are private; no raw frame data packaged.

## Verification

Fresh non-LTO Linux build and incremental rebuild of changed cartridge unit, executable relinked. Final 60/60 ROM-free executables compiled and executed successfully; 114,400 synthetic near-match header guard checks rejected. AccuracyCoin original SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; frame 6000 SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact established 147/147 reference. [Regressions](CP036_REGRESSIONS.csv). Documentation regenerated and validated; no new diagnostic ROM verdict changes. No full resweep, physical hardware, independent reference emulator, GUI, audio, save-state migration or full-game verification. GitHub and release version unchanged.

## Follow-up

CP037: continue graphics/load failures. Retest the 21 missing load-failure archives, investigate complete-length Crawlin alternate, compare graphics failures with exact original/sibling data and independent reference when possible. Use structural evidence separately from startup status. Do not pad truncated images. Preserve CP035's seven tested unresolved and 98 untested MMC3 inconclusive candidates until returning to the inconclusive phase. Existing historical CP035 evidence remains intact.

## Hardware references

- NESdev CNROM hardware: https://www.nesdev.org/wiki/CNROM
- NES Directory mapper 3 board inventory: https://nesdir.github.io/mapper3.html
- Existing `LegacyNamcoBoards.h` database cites Mesen2 metadata; CP036 changes only the bounded payload lookup, not its entries.
