# Targeted accuracy harnesses

Run `CIPHERNES_LTO=0 ./build_ubuntu.sh` from repository root. Each probe includes the core translation unit for read-only diagnostic access. Build e.g. `g++ -std=gnu++17 -O2 -I CipherNES_Core tests/accuracy/probe.cpp $(find build/ubuntu/obj/core -name '*.o' ! -name ciphernes_core.o) -o /tmp/probe`. Run in a fresh working directory, use absolute ROM paths. `probe ROM FRAMES MODE OUTPUT.raw`, modes 0 default, 1 AccuracyCoin Start, 2 protocol, 3 Start, 4 controller sweep, 5 alternate revision. `probe4 ROM FRAMES MODE PREFIX` mode 6 NEStress scripted Start. `nmi_sequence ROM` prints frame and three x positions. `scanline_compare NES UNIF` emits six identical-frame comparisons and raw captures. `trace28 ROM` is diagnostic for the original test28 execution. `regression.py MANIFEST.csv ROM_ROOT /tmp/probe NEW_OUTPUT_DIR` replays compatible archived manifests; visual verdicts require screen review. Extract nested TV archive as `tvpassfail/nested_archive/tv.nes` if needed. No ROMs included.

## Current diagnostic tools

The ROM-free suite is `bash tests/build_all_regressions.sh`. The exact diagnostic file identities and cumulative results are in `docs/TEST_ROM_RESULTS.csv`, `docs/PAL_TEST_ROM_RESULTS.csv`, and `docs/FDS_TEST_ROM_RESULTS.csv`. Historic historical replay scripts and logs are preserved separately from the public release.

- `input_sequence_probe.cpp`: link all core objects; run with ROM path and optional `pal`, commands `frames COUNT PORT1_MASK PORT2_MASK`, `snap OUTPUT.raw`, `attach_pad PORT`, `pad PORT MASK`. Drain audio each frame.
- `build_raster_trace.sh`: compile after a finished production build. `raster_trace ROM TOTAL FIRST LAST INPUT.txt OUTPUT.csv ntsc|pal`; input inclusive frame ranges and decimal masks, max 121 captured frames. `compare_raster_trace.py LEFT RIGHT [--events EVENT ...] [--ignore-tick]` reports first divergence. Raw traces may contain ROM data; keep private.
- `build_external_reference.sh`: builds separate supplied NESRecomp source; no reference implementation or ROM is bundled. Compare visual milestones, not raw cross-core framebuffer hashes.
- `game_genie_boot_probe.cpp` and `game_genie_cartridge_probe.cpp`: use owner-supplied supported firmware and isolated runtime; firmware hashes in `docs/GAME_GENIE_FIRMWARE.csv`. See the user guide for behavior.
- Other focused probes cover NEStress, mapper28, PAL NMI, Vaus, NSF and cartridge-specific diagnosis. Compile internal probes using the object recipe above and public API probes with all core objects. No probe changes production behavior.

- `paddletest3_probe.cpp`: exact PaddleTest3 ROM, output prefix, disconnected then four configured knob positions with both trigger states; observe actual binary $0003 and sprite values. Retain UNVERIFIED until hardware reference is established.

### Mapper 198 payload-read investigation

Build the uninstrumented core with `CIPHERNES_LTO=0 ./build_ubuntu.sh` from the repository root. Run `bash tests/accuracy/build_mapper198_payload_probe.sh /tmp/mapper198_payload_probe`. The script instruments a temporary copy of `cartridge.cpp` only; production objects are not modified. Create a newline-separated file of decimal PRG offsets at which the three verified 640 KiB Waixing-F images differ (exclude the 16-byte iNES header). Run the probe with the original image and offset file, in a new isolated working directory for each image. It captures first/last non-read-only access frames and counts of mapped PRG reads in banks 64/79, and physical CHR write counts for frames 1201–1500. Start is held 1201–1205. Raw output includes observed byte values: keep that output private; publish only offset/count evidence. This probe does not establish CPU instruction causality or physical board accuracy. See [Mapper 198 payload investigation report](../../docs/CP028_REPORT.md).

## Legacy diagnostic investigation

Build `cp067_stress_phase_probe.cpp` using the internal-probe recipe. Run `stress_phase ORIGINAL 120 240` (first/second Start frame); second Start varies 240–251, first 120–128. `cp067_stress_private_control.py ORIGINAL PRIVATE_OUTPUT` creates a hash-guarded diagnostic copy only; never distribute or promote that copy. The `stars_irq_probe` normal/inhibit comparison is diagnostic-only. See `docs/CP067_REPORT.md`.

## CPU decode equivalence

Build `cp073_cpu_cycle_probe.cpp` against all core objects in each of the baseline and candidate trees (same compiler and non-LTO flags). Run both probes, then compare stdout. The probe hashes 32,768 sampled CPU cycles (256 opcodes, eight scenarios, sixteen cycles) including CPU serialized state, CPU bus address/direction prediction, RAM and internal/external bus values. This is a deterministic differential test, not an independent hardware oracle; it intentionally includes undocumented opcode paths. No copyrighted ROM payload is required. Use `cp071_compare.py` for original-ROM comparisons.

## verification record 75 PAL window-family raster verification

Build the separate raster trace and the public input_sequence_probe as described above. Run `python3 tests/accuracy/cp075_pal_window_verify.py ROM_DIR docs/PAL_TEST_ROM_RESULTS.csv /tmp/trace/raster_trace /tmp/input_probe /tmp/window_writes.csv /tmp/window_private` with exact registered ROM names in ROM_DIR. The source-based check validates the 32 palette changes and skipped lines, HBlank writes, initialization/restoration and paired framebuffer SHA-256 across cold runs. Older versions share the source sequence but differ in position/dot phase; no physical reference or analog calibration. Keep private raw traces/frames out of checkpoints.
