# CP071 — Performance optimization, exact-output differential gate

Parent: CP070 checkpoint SHA-256 `25c5ef3dc2045fa70073090e2435d1b2bb56b3da5eabfc4f84d068da5a3ce322` (matches recorded Drive metadata); parent outer checksums and all 717 original source checksums verified. Version 1.2.3/API20/state23 unchanged; no GitHub edits.

## Implemented changes
- PPU open-bus decay: lazy age materialization at partial bus drives and the earliest active bit expiry. Full-width bus drive resets all ages directly. The PPU clock still executes every dot. Serialized legacy bit-0 age is computed from the pending elapsed dots; legacy load reconstruction remains unchanged. The pre-existing limitation that only bit-0 age is serialized is not changed by this optimization.
- Composite decode: duplicate one phase period in the signal and trigonometric tables, append contiguous waveform segments in the original prefix sum order. Same floating-point operations and pixel results with tested compiler flags. Cache the pure decoder's output using exact input-code equality; no hash collision risk, frame counter or stale reset dependency. Additional bounded cache allocation of 122,880 bytes when composite mode is requested (plus LUT growth).
- Rewind compression: use memcpy-safe 64-bit zero-run scanning with scalar tail; exact packet bytes and memory budget preserved. No lossy encoding.

## Measured performance
Portable non-LTO -O3 Linux builds, same development host, interleaved before/after. Median of 3 runs, 300 emulated frames each, no desktop rendering. CP070 executable SHA-256 `9ae0ad49b6cc94528125108e258a33457e9c2a0aa0b7db1fe149ab1758806d2c` matches the packaged parent binary.

| Workload | CP070 FPS | CP071 FPS | Throughput change |
|---|---:|---:|---:|
| AccuracyCoin | 213.658 | 219.227 | +2.6% |
| MMC3 scanline timing | 235.364 | 314.343 | +33.6% |
| MMC5 | 171.783 | 170.503 | -0.75% |

Host microbenchmarks, median of 5 paired runs: composite 1.327 -> 1.226 ms/frame (-7.6% time); rewind append 0.349 -> 0.223 ms/frame (-36.1% time), identical retained capacity accounting. Repeated getter on the same captured TV diagnostic frame, median of five pairs of 600 requests: 1.383807 -> 0.002184 ms/request (identical checksum), not a whole-frame or gameplay speedup. CPU model and scheduler/load variability make these local measurements, not universal speedups. No physical laptop benchmarks, LTO/PGO or CPU/mapper-dispatch optimization in this pass. The small MMC5 decrease is within observed spread but is not established to be noise; profile again before claiming uniform improvement.

## Verification
- 292/292 primary ROM identities match; 60 frames each, exact SHA-256 comparison of deterministic byte streams: master ticks per frame, drained audio samples, RGB and composite pixels at frames 1/30/60 (including repeated composite getter), serialized state when supported. NSF has no supported state in this probe; emitted audio, timing and video compared. Original nested TV image extracted from supplied nested archive and independently hash-matched.
- 16/16 PAL originals (120 frames, explicit PAL), six additional primary ROMs (600 frames: open bus, APU, MMC3, MMC5, two TV diagnostics), all exact matches. Each paired run uses isolated temporary working directories. These are differential samples, not fresh complete per-ROM verdicts.
- Fresh 6000-frame AccuracyCoin exact reference SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` (147/147).
- 64/64 assertion-enabled internal regressions (63 inherited + new equivalence test). New test compares 24 complete composite frames against CP070 decoder, 4,000 rewind packet streams against CP070 algorithm, and exact PPU decay boundary, partial refresh and legacy state restore. Initial evidence CSV was corrupted by live export; reran comparisons without live file reads. An initial regression rerun reused a battery-save directory and MMC5 WRAM failed; all 64 rerun in fresh temporary directories pass. No production workaround for harness artifacts.
- Six cross-version save-state/replay checks across three ROMs, both directions, pass. Frontend TAS branch test passes under dummy SDL video/audio drivers, not manual physical desktop interaction.
- Commercial 9,525/10,783, primary 237 PASS / 4 FAIL / 51 UNVERIFIED, PAL 11/16 PASS, FDS 2/2 PASS remain historical verdicts; commercial corpus and FDS hardware-dependent tests not fully rerun (FDS BIOS not available locally). No new compatibility promotions. No raw ROM, BIOS, raw framebuffer, save file or audio payload included.

## Reproduction and next steps
`tests/accuracy/cp071_differential.cpp` can be compiled against CP070 and CP071 core object sets with `g++ -std=c++17 -O2 -I CipherNES_Core tests/accuracy/cp071_differential.cpp build/ubuntu/obj/core/*.o -o probe`. For the parent use its own include path/objects and copy only the probe source. `cp071_compare.py` accepts those two probe executables, the extracted ROM root, the register CSV, and output CSV. `--region 1 --frames 120` for PAL; nested archives must first be extracted at the registered relative path. `cp071_host_bench.cpp` and `cp071_composite_cache_bench.cpp` reproduce isolated measurements. Use `--benchmark ROM 300` on the parent/candidate executable with alternating order. Preserve reference CP070. Next: portable LTO/PGO comparisons, profile mapper memory dispatch, and broaden long-run commercial coverage before a release. No speculative core shortcuts, no disabled timers, no fast-math.
