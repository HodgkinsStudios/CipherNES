<a id="cp155--partial-full-list-30-second-passive-sweep"></a>
# Partial full-list 30-second passive sweep

Baseline CP154 archive SHA-256 `20e214968cfb7464d24586e52b6eb40ec1604733f785edc76ee867e5dee0f9cb` matched the downloaded source and recorded checksum. Fresh unchanged native core/probe compiled using GNU C++17 -O3 -DNDEBUG, no LTO. Probe SHA-256 `8d8117829b15cd1efe8d235eb3172d6b82c5c61ca10cc0333cbda959081bd8c0`. The target scope comprised all 514 remaining originals; **partial completion only**.

All 514 target originals were located by exact SHA-256, across the required mapper archives. MMC1/MMC3 split archives were reassembled and extracted using libarchive. No originals included in this checkpoint. All 130 previously completed hashes were excluded. A folder-ID transcription error for mapper 65 was corrected and all 14 missing identities verified. Target manifest includes all 514 with execution status, not filesystem paths.

## Execution and results

Four parallel test processes ran the first selected original images without controller input, default timing, isolated run directories. 12 completed 1,803 NTSC frames each, 30.000592 emulated seconds, 204 valid sampled framebuffer hashes, no completed test crashed or timed out. Six had identical uniform screens; six had nonuniform evidence. Four additional runs were interrupted deliberately and do not count as completed. 498 targets were not started. The environment was substantially slower than CP154; no pending execution remains. Elapsed from sweep launch to last completed result was 331.29 seconds (includes initial selection read/worker startup); individual completed wall times 20.665–167.130 s, median 105.374 s. The sweep was stopped after the 12 completed results. This is not a complete 514-ROM run.

Visual review of up to five distinct representative sampled frames per original identified static menus/scenes, partial demo effects and an FDS-style disk/battery error. The music demo has nonzero audio but fidelity/intent was not verified. All 12 remain INCONCLUSIVE. No status changes, no core changes, no fresh full accuracy or regression rerun. Current totals: 9,784 PASS; 85 GRAPHICS_FAIL; 115 LOAD_FAIL; 644 INCONCLUSIVE; 155 BAD_ROM; 10,783 total. Overall 90.74%, excluding damaged 92.06%. 142/644 complete (22.05%); 502 remaining.

[Per-ROM results](INCONCLUSIVE_SWEEP_CP155.csv) · [Frame hashes](CP155_PASSIVE_FRAME_HASHES.csv) · [Full original target manifest](CP155_PASSIVE_TARGETS.csv).

## Resumable tooling

`tests/run_passive_startup_sweep.py` now supports `--all` to require every pending original and `--resume` to retry incomplete captures from a saved schema-2 selection with the identical probe hash. Atomic result JSON, pre/post ROM SHA-256 validation and required full frame captures; no automatic verdict promotion. The ROM-free `tests/test_passive_sweep_resume.py` regression passed exact selection, historical exclusions, missing-input rejection, resume, missing final-frame retry and changed-probe rejection. CP155's actual runs used a temporary equivalent four-worker harness before the updated runner was finalized. The orchestration stub test does not constitute emulator evidence. The recommended subsequent validation uses `--all` with a new output directory and all extracted originals; the CSV ledgers exclude 142 completed hashes. No raw captures, BIOS, ROMs, or build objects are included.
