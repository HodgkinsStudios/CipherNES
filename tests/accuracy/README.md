# Targeted accuracy harnesses

The [current extended diagnostic results](../../docs/NEW_TEST_PROGRESS.md) retain the original 145 configuration denominator and exact filename/hash records, with scoped qualifications and explicit physical/analog/timing limitations. The qualified development source includes separate ROM-free controller model, virtual-replacement, NSF2 metadata, RAMBO-1, geometry and VRC7 control regressions. No ROMs, firmware or private diagnostic captures are bundled.

Run `CIPHERNES_LTO=0 ./build_ubuntu.sh` from repository root. Each probe includes the core translation unit for read-only diagnostic access. Build e.g. `g++ -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -I CipherNES_Core tests/accuracy/probe.cpp $(find build/ubuntu/obj/core -name '*.o' ! -name ciphernes_core.o) -o /tmp/probe`. Run in a fresh working directory, use absolute ROM paths. `probe ROM FRAMES MODE OUTPUT.raw`, modes 0 default, 1 AccuracyCoin Start, 2 protocol, 3 Start, 4 controller sweep, 5 alternate revision. `probe4 ROM FRAMES MODE PREFIX` mode 6 NEStress scripted Start. `nmi_sequence ROM` prints frame and three x positions. `scanline_compare NES UNIF` emits six identical-frame comparisons and raw captures. `trace28 ROM` is diagnostic for the original test28 execution. `regression.py MANIFEST.csv ROM_ROOT /tmp/probe NEW_OUTPUT_DIR` replays compatible archived manifests; visual verdicts require screen review. Extract nested TV archive as `tvpassfail/nested_archive/tv.nes` if needed. No ROMs included.

## Current diagnostic tools

The ROM-free suite is `bash tests/build_all_regressions.sh`. The exact diagnostic file identities and cumulative results are in `docs/TEST_ROM_RESULTS.csv`, `docs/PAL_TEST_ROM_RESULTS.csv`, and `docs/FDS_TEST_ROM_RESULTS.csv`. Historical replay scripts and logs are preserved separately from the public release.

- `input_sequence_probe.cpp`: link all core objects; run with ROM path and optional `pal`, commands `frames COUNT PORT1_MASK PORT2_MASK`, `snap OUTPUT.raw`, `attach_pad PORT`, `pad PORT MASK`. Drain audio each frame.
- `build_raster_trace.sh`: compile after a finished production build. `raster_trace ROM TOTAL FIRST LAST INPUT.txt OUTPUT.csv ntsc|pal`; input inclusive frame ranges and decimal masks, max 121 captured frames. `compare_raster_trace.py LEFT RIGHT [--events EVENT ...] [--ignore-tick]` reports first divergence. Raw traces may contain ROM data; keep private.
- `build_external_reference.sh`: builds separate supplied NESRecomp source; no reference implementation or ROM is bundled. Compare visual milestones, not raw cross-core framebuffer hashes.
- `game_genie_boot_probe.cpp` and `game_genie_cartridge_probe.cpp`: use owner-supplied supported firmware and isolated runtime; firmware hashes in `docs/GAME_GENIE_FIRMWARE.csv`. See the user guide for behavior.
- Other focused probes cover NEStress, mapper28, PAL NMI, Vaus, NSF and cartridge-specific diagnosis. Compile internal probes using the object recipe above and public API probes with all core objects. No probe changes production behavior.

- `paddletest3_probe.cpp`: exact PaddleTest3 ROM, output prefix, disconnected then four configured knob positions with both trigger states; observe actual binary $0003 and sprite values. Retain UNVERIFIED until hardware reference is established.

### Mapper 198 payload-read investigation

Build the uninstrumented core with `CIPHERNES_LTO=0 ./build_ubuntu.sh` from the repository root. Run `bash tests/accuracy/build_mapper198_payload_probe.sh /tmp/mapper198_payload_probe`. The script instruments a temporary copy of `cartridge.cpp` only; production objects are not modified. Create a newline-separated file of decimal PRG offsets at which the three verified 640 KiB Waixing-F images differ (exclude the 16-byte iNES header). Run the probe with the original image and offset file, in a new isolated working directory for each image. It captures first/last non-read-only access frames and counts of mapped PRG reads in banks 64/79, and physical CHR write counts for frames 1201–1500. Start is held 1201–1205. Raw output includes observed byte values: keep that output private; publish only offset/count evidence. This probe does not establish CPU instruction causality or physical board accuracy. See Mapper 198 payload investigation report.

## Legacy diagnostic investigation

Build `stress_phase_probe.cpp` using the internal-probe recipe. Run `stress_phase ORIGINAL 120 240` (first/second Start frame); second Start varies 240–251, first 120–128. `stress_private_control.py ORIGINAL PRIVATE_OUTPUT` creates a hash-guarded diagnostic copy only; never distribute or promote that copy. The `stars_irq_probe` normal/inhibit comparison is diagnostic-only.

## CPU decode equivalence

Build `cpu_cycle_probe.cpp` against all core objects in each of the baseline and candidate trees (same compiler and non-LTO flags). Run both probes, then compare stdout. The probe hashes 32,768 sampled CPU cycles (256 opcodes, eight scenarios, sixteen cycles) including CPU serialized state, CPU bus address/direction prediction, RAM and internal/external bus values. This is a deterministic differential test, not an independent hardware oracle; it intentionally includes undocumented opcode paths. No copyrighted ROM payload is required. Use `compare.py` for original-ROM comparisons.

## PAL window-family raster verification

Build the separate raster trace and the public input_sequence_probe as described above. Run `python3 tests/accuracy/pal_window_verify.py ROM_DIR docs/PAL_TEST_ROM_RESULTS.csv /tmp/trace/raster_trace /tmp/input_probe /tmp/window_writes.csv /tmp/window_private` with exact registered ROM names in ROM_DIR. The source-based check validates the 32 palette changes and skipped lines, HBlank writes, initialization/restoration and paired framebuffer SHA-256 across cold runs. Older versions share the source sequence but differ in position/dot phase; no physical reference or analog calibration. Keep private raw traces/frames out of development archives.

## Exact unresolved sweep and scoped controls

Compile `input_sequence_probe.cpp` and `region_music_probe.cpp` against all non-LTO core objects; compile `nrom_negative.cpp` with all except `ciphernes_core.o` (internal recipe at top). Use `-O2 -UNDEBUG`. Run `python3 tests/accuracy/sweep.py ROM_ROOT /absolute/input_sequence_probe /tmp/replay.jsonl --cohort /path/to/archived-diagnostic-cohort.jsonl`. For exact NROM negative control run `nrom_negative /absolute/fail368.nes` in an isolated folder. For region/music, run `region_music_probe /absolute/ROM pal 1`, repeat with `pal 2`, `ntsc 1`, `ntsc 2`, and `pal neutral`, each in its own isolated folder; compare native frame SHA-256 and audio counts. Keep raw frames private. Use the historical hash-verified JSONL cohort supplied by the caller. The negative-control and region/music criteria are scoped, not universal hardware or fidelity claims.

## Early Litewall and FDS

Build the internal `litewall_probe.cpp` with the recipe at the top. Run `probe ORIGINAL 0 STRIDE 1` and `probe ORIGINAL 1 STRIDE 1` in isolated runtime directories, redirecting stdout to `PRIVATE/liteN_0/probe.csv` and `PRIVATE/liteN_1/probe.csv` (N=2, stride=32; N=3, stride=28). Also run `probe ORIGINAL 0 STRIDE 0` for default RGB in `PRIVATE/liteN_rgb/probe.csv`. Run `python3 tests/accuracy/litewall_verify.py ROM_ROOT/nes-test-roms-master/blargg_litewall PRIVATE` to check exact source-defined animation and grid centers. For FDS run `python3 tests/accuracy/fds_verify.py ROM_ROOT /private/disksys.rom /absolute/input_sequence_probe /tmp/fds_retest.csv`. The BIOS must match the historical hash; two valid and four rejection controls are run in separate temporary runtime directories. Never include firmware or raw disk/frame captures in development archives.

<a id="cp125-legacy-multicart-verification"></a>
## Legacy multicart verification

Compile `multicart233_probe.cpp` against all core objects (public API). Run with the exact original `M0233-000002` image and private output prefix in a fresh directory. The harness runs 180 frames per entry and advances by soft reset, emitting native frames at 120 and 180. Compare `docs/MULTICART233_LAYOUT_CP125.csv` for original identity, bank ordering, nearest standalone reference and frame digests. The physical reset circuit is not verified. Keep frame captures private.

<a id="cp131-cold-start-profile-investigation"></a>
## Cold-start profile investigation

The public `tests/startup_probe.cpp` accepts `--zero-ram` or `--pattern-ram`; `tests/run_startup_probe.py` accepts manifest `ram_profile` values `auto`, `zero`, `pattern`. `input_sequence_probe` accepts an optional fourth argument `auto`, `zero`, or `pattern` after region. Profiles are set before loading the ROM; default remains auto. For the precise sequence, original hash, control and residual defect see [Exact-image cold-start profile investigation](../../docs/PROBLEM_SWEEP_CP131.md).

<a id="perf003-differential-performance-qualification"></a>
## Differential performance qualification

The source tree includes `tests/accuracy/perf003/` benchmark and diagnostic sources. Build each checkout with the same release flags via `./build_ubuntu.sh`. Link public-API probes (`frame_benchmark`, `pcm_gate`, `realistic_pack_bench`) with all core objects; link `coin_gate` and `paddle_gate` with all objects except `ciphernes_core.o` because these include the internal implementation. Use the same include flags, compiler, LTO mode and fresh working directories; do not compare instrumented profiles against optimized timing. Supply personally available test ROMs with matching hashes. See [performance qualification](../../docs/PERFORMANCE_PERF003.md) for test scope and host-relative timings.


## Optional video presentation probe

With the exact locally supplied AccuracyCoin ROM listed in [accuracy](../../docs/ACCURACY.md), build the non-LTO core, then compile and run the separate API probe from the repository root:

```sh
CIPHERNES_LTO=0 ./build_ubuntu.sh
g++ -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core tests/accuracy/video_options_accuracy_probe.cpp build/ubuntu/obj/core/*.o -lz -o /tmp/ciphernes-video-options
work="$(mktemp -d)"
CIPHERNES_RUNTIME_DIR="$work" /tmp/ciphernes-video-options /absolute/path/AccuracyCoin.nes strict
CIPHERNES_RUNTIME_DIR="$work" /tmp/ciphernes-video-options /absolute/path/AccuracyCoin.nes enabled-unlisted
```

The probe enables both custom RGB and sprite-limit removal, runs 6,000 frames with the documented diagnostic input, and checks the 147 results and canonical RAM/RGB hashes. No ROM or firmware is distributed.
