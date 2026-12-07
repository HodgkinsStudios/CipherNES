# CipherNES v1.2.2 development — CP001

Input: user-supplied CipherNES-main.zip, v1.2.1, archive SHA-256 `5e875fccfcdaa58622dda2d53d933996b601c835aef359506bff97e7519c2388`. No GitHub changes. CP001 timestamp: 2026-12-06 21:44 EST (session start).

## Changes and scope

Mapper 99 fixes PRG socket mapping ($8000 alternate bank for suitable geometry, remaining fixed slots, missing sockets undriven), CHR selection and absent-bank open bus. Explicit mapper-99 VS UniSystem headers activate four-screen mirroring, a 2 KiB mirrored dedicated RAM profile, and idle controller port drive semantics for CPU and DMA read paths. Normal home NES mapping and ports are not globally overridden. State loading preserves configured RAM geometry and fixed mirroring. Added `tests/vs_mapper99_test.cpp`. API 20 and state format 22 unchanged; the new synthetic state round trip passes, but cross-version real VS saves were not tested.

Hardware reference: https://www.nesdev.org/wiki/Vs._System and https://www.nesdev.org/wiki/INES_Mapper_099 . Dedicated single-system RAM jumper is an explicit provisional board-profile assumption. Legacy iNES cannot identify VS PPU/board revisions; no per-title bypass or guessing of a specific RGB PPU. Configurable coin/DIP/service input, VS Zapper, RC2C05 security/register behavior, RGB palette variants, watchdog, dual-system shared RAM arbitration and second CPU are not implemented/validated. Other mapper VS boards are not enabled by this scoped change.

## Startup verification

Five original mapper archives retrieved from the user's ROMDump, exact original ROM SHA-256 matched to register, no ROM modifications. 46 baseline executions (21 M0245, 25 across M0099/M0224/M0227/M0233), 43 candidate M0099 executions, 67 distinct files (32 unresolved: 23 primary, 9 excluded). All 89 executions returned 0; this establishes execution only, not successful startup. The candidate group includes 21 historical PASS entries as controls; not all independently visually re-certified. Four non-99 groups ran on baseline only. 752 primary and 1,439 excluded unresolved entries were not retrieved/retested this pass.

Original probe: `tests/startup_probe.cpp`, 1,200 baseline frames, 600 candidate frames; Start held frames 301–305, other input zero, audio drained, native 256x240 32-bit framebuffer snapshots. Independent working directory per ROM; HOME was not separately isolated for these runs (future runs should use `tests/run_startup_probe.py`). All sampled frame hashes and exit statuses saved in [CP001_STARTUP_RETESTS.csv](CP001_STARTUP_RETESTS.csv). Raw snapshots inspected locally and excluded from archive. The historical pending worklist (private checkpoint) accounts for all 2,223 unresolved originals.

| Stable ID | Old | New | Observation |
|---|---|---|---|
| M0099-000031 | INCONCLUSIVE | GRAPHICS_FAIL | Super Skater: attract/title layout appears, main title tiles corrupt and incorrect palette |
| M0099-000038 | INCONCLUSIVE | GRAPHICS_FAIL | VS Super Mario Bros. [a1]: blank -> readable INSERT COIN title, incorrect RGB colors |
| M0099-000042 | INCONCLUSIVE | GRAPHICS_FAIL | VS Super Mario Bros.: blank -> readable INSERT COIN title, incorrect RGB colors |
| M0099-000039 | INCONCLUSIVE | GRAPHICS_FAIL (excluded) | VS Super Mario Bros. [b1]: blank -> readable INSERT COIN title, incorrect RGB colors |
| M0099-000040 | INCONCLUSIVE | GRAPHICS_FAIL (excluded) | VS Super Mario Bros. [b2]: material misplaced tiles and stripes; dump-label limitation |

These are scoped visible-output failures, not a conclusion that all five ROM dumps are sound or hardware defects are identical. Three have achieved the requested title milestone but not a clean graphics PASS. No PASS promotions. Primary 5,078 PASS, 53 GRAPHICS_FAIL, 18 LOAD_FAIL, 704 INCONCLUSIVE, 5,853 total (86.76%). Excluded 3,482 PASS, 177 GRAPHICS_FAIL, 258 LOAD_FAIL, 1,013 INCONCLUSIVE (4,930 total).

ROM archive retrieval details are retained in the private development checkpoint.

## Accuracy verification

Both full Linux builds successful, non-LTO. Original 47 regressions passed after fresh-directory rerun of MMC5 WRAM (first attempt reused a stale test directory); candidate 48/48 ROM-free regression executables passed in fresh directories. Exact AccuracyCoin NTSC 6,000-frame hash on both builds: `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147 reference). External diagnostic register remains 227 PASS / 9 FAIL / 1 LOAD_FAIL / 55 UNVERIFIED; separate PAL 11/1/4, FDS two unverified. Not a full diagnostic or commercial resweep. Build and regression logs, original archive hashes and JSON frame hash records are in private checkpoint `checkpoint_evidence/`. No physical accessory, GUI, or gameplay acceptance claimed.

## Next priorities

Implement and test genuine RGB PPU model/palette and security/register profiles, resolve legacy VS metadata using documented board identity rather than title-specific hacks, test coin/DIP/service and dual-system prerequisites, then recheck all 43 M0099 images and promote clean startup results. Retrieve remaining primary mapper archives (MMC3, NROM, MMC1 first by volume; small boards for reproducible clustered defects). Compare to reference hardware behavior, identify authored criteria for unresolved diagnostic ROMs, and re-run all 48 regressions and AccuracyCoin after each change. Preserve excluded dump separation. Private development checkpoint rules and raw evidence are retained separately.
