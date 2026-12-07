# Targeted accuracy harnesses

Run `CIPHERNES_LTO=0 ./build_ubuntu.sh` from repository root. Each probe includes the core translation unit for read-only diagnostic access. Build e.g. `g++ -std=gnu++17 -O2 -I CipherNES_Core tests/accuracy/probe.cpp $(find build/ubuntu/obj/core -name '*.o' ! -name ciphernes_core.o) -o /tmp/probe`. Run in a fresh working directory, use absolute ROM paths. `probe ROM FRAMES MODE OUTPUT.raw`, modes 0 default, 1 AccuracyCoin Start, 2 protocol, 3 Start, 4 controller sweep, 5 alternate revision. `probe4 ROM FRAMES MODE PREFIX` mode 6 NEStress scripted Start. `nmi_sequence ROM` prints frame and three x positions. `scanline_compare NES UNIF` emits six identical-frame comparisons and raw captures. `trace28 ROM` is diagnostic for the original test28 execution. `regression.py MANIFEST.csv ROM_ROOT /tmp/probe NEW_OUTPUT_DIR` replays compatible archived manifests; visual verdicts require screen review. Extract nested TV archive as `tvpassfail/nested_archive/tv.nes` if needed. No ROMs included.

## Current diagnostic tools

The ROM-free suite is `bash tests/build_all_regressions.sh`. The exact diagnostic file identities and cumulative results are in `docs/TEST_ROM_RESULTS.csv`, `docs/PAL_TEST_ROM_RESULTS.csv`, and `docs/FDS_TEST_ROM_RESULTS.csv`. Historic checkpoint-specific replay scripts and logs are preserved separately from the public release.

- `input_sequence_probe.cpp`: link all core objects; run with ROM path and optional `pal`, commands `frames COUNT PORT1_MASK PORT2_MASK`, `snap OUTPUT.raw`, `attach_pad PORT`, `pad PORT MASK`. Drain audio each frame.
- `build_raster_trace.sh`: compile after a finished production build. `raster_trace ROM TOTAL FIRST LAST INPUT.txt OUTPUT.csv ntsc|pal`; input inclusive frame ranges and decimal masks, max 121 captured frames. `compare_raster_trace.py LEFT RIGHT [--events EVENT ...] [--ignore-tick]` reports first divergence. Raw traces may contain ROM data; keep private.
- `build_external_reference.sh`: builds separate supplied NESRecomp source; no reference implementation or ROM is bundled. Compare visual milestones, not raw cross-core framebuffer hashes.
- `game_genie_boot_probe.cpp` and `game_genie_cartridge_probe.cpp`: use owner-supplied supported firmware and isolated runtime; firmware hashes in `docs/GAME_GENIE_FIRMWARE.csv`. See the user guide for behavior.
- Other focused probes cover NEStress, mapper28, PAL NMI, Vaus, NSF and cartridge-specific diagnosis. Compile internal probes using the object recipe above and public API probes with all core objects. No probe changes production behavior.

- `paddletest3_probe.cpp`: exact PaddleTest3 ROM, output prefix, disconnected then four configured knob positions with both trigger states; observe actual binary $0003 and sprite values. Retain UNVERIFIED until hardware reference is established.
