# CP044 — CipherNES v1.2.3 release preparation

Parent: CP043, independently verified archive SHA-256 `7700ca32dabf75bda69fafb926b928a1c54ef3dcc778c8e2c16c0f40a25fa406`, 8,242,611 bytes, all ten internal checksums verified. User authorized the v1.2.3 version bump, but not any remote repository operation. No GitHub operations performed.

## Scope and integrity

- Version changed from 1.2.2.1 to 1.2.3 in VERSION, core version string and desktop About screen. API 20 and state format 23 retained. Independent source comparison verified the only changes in the core/frontend tree were those two version strings. No feature removals or new emulator behavior.
- All 10,783 original ROM identities, metadata and verdicts retained. ROM_STATUS.csv, ROM_PROBLEMS.csv and all three diagnostic CSVs are byte-identical to CP043. Dump-label verdicts and historical evidence preserved; no new startup promotions or ROM status changes. The dump-label index introductory prose was refreshed only.
- Current register: 9,144 PASS (84.80%), 128 GRAPHICS_FAIL, 270 LOAD_FAIL, 1,241 INCONCLUSIVE; 1,639 unresolved, 398 confirmed failures. Unflagged subset: 5,490/5,853 (93.80%). All historical release statistics are retained and explicitly scoped.
- Updated README, changelog, accuracy, build and user guides, architecture, documentation index, compatibility and unresolved worklists, verification history, version checks and local link validation. Existing historic evidence remains unchanged. Public source and packages exclude ROMs, BIOS, private checkpoint rules/receipts, build objects and temporary test outputs.
- New local release workflow targets Ubuntu 24.04 and requires an explicit confirmed manual dispatch on main; does not run on source push. Historical workflow files retained. Actual remote CI and publication have not been executed.

## Local verification

- Linux build and complete 60-executable ROM-free regression script passed (assertion-enabled tests; exit 0).
- NTSC AccuracyCoin exact ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; 6,000 frames, Start held 301–305, audio drained; final native framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147 reference). Non-LTO build.
- SDL2 symbol test and virtual-display UI preview using isolated runtime and test ROM succeeded. Not a comprehensive GUI/input/audio/peripheral acceptance sweep.
- This environment is Debian 13 x86-64; the public workflow builds the distribution binary on Ubuntu 24.04. Local binaries are not a substitute for an actual Ubuntu CI run or physical hardware verification.
- Optimized default O3/LTO build also compiled successfully. An independently linked LTO public-API probe reproduced the same 6,000-frame reference SHA-256 byte-for-byte. Both LTO and non-LTO tests used the same original test ROM and input sequence.
- Local document validator passed all current counts and exact-hash evidence checks, plus release-version alignment and all public markdown relative file links. External URLs and anchor fragments were not crawled.
- Source export staged in a temporary local Git repository (no remote), with all 520 intended files included. Both release ZIPs tested by extraction; extracted source passed the full validator and extracted optimized binary passed its internal checksum, SDL2 symbol probe, version/API check, 180-frame headless test with state round-trip and isolated Xvfb UI preview. One binary-package historical documentation link was repaired by including its referenced read-only audit script.
