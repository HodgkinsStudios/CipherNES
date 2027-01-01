<a id="perf003-performance-qualification"></a>
# Host performance qualification

## Scope

Core performance qualification against the published v0.3.8 baseline, incorporating the optimizations retained for v0.4.0. The tests preserve exact emulation behavior. No new runtime dependencies or ROM-specific performance workarounds.

## Implemented host-side changes

| Area | Change and fidelity boundary |
|---|---|
| PPU sprite shifters | Eight-byte SSE2 lane update/eligibility with scalar fallback. No dot, sprite selection, OAM, priority or state changes. |
| MMC1 CHR | Predecoded physical window offsets, maintained on register/reset/load transitions, including unusual geometry. |
| CPU motherboard reads | Bypass passive mapper's read dispatch only for mirrored internal RAM on capability-guarded boards. Writes still use the original M2 observer path. |
| Frame loop | Hoist invariant loaded-session safety condition out of the master-tick loop; unloaded protective limit retained. |
| NES-001 audio | Extract infrequent FIR decimation from hot half-cycle path without reordering any floating-point accumulation. |
| State capture | Write v32 length-prefixed base state into reusable scratch directly, with the original byte layout. |
| Rewind | Word-at-a-time literal packet scanning, bounded and alignment-safe, with exact old packet representation. |
| PPU RGB | Compile-time 2×16×64 exact home color conversion table; in-flight samples still resolve against live output-mask pins. Vs. RGB model uses original decoder. |
| Composite | Reuse exact previous-frame scanlines or equal full packed rows three lines apart. Complete packed code/phase equality required, original per-line waveform and floating-point prefix computation unchanged. |
| NROM | Fixed PRG address decoding for ordinary 16/32 KiB passive NROM, only within $8000–$FFFF. NROM-368 and other geometry retain general mapping; original bounds semantics retained. |

The earlier passive WRITE shortcut was rejected because MMC1 observes internal motherboard writes. Full CPU/APU/PPU clock ordering, DMA, IRQ/NMI, mapper callbacks, audio sample rate, emulated frame rates, sprite capacity, and save-state format remain unchanged. No fast-math, frameskip, overclocking, or reduced per-dot work.

## Performance evidence

GCC 14.2, C++17, -O3/-DNDEBUG with release LTO and baseline architecture, one pinned logical CPU (Intel Xeon Platinum 8573C virtual environment). Each row is the median of three fresh runs for release and PERF003. Workloads run 180 frames (120 composite) with the same scripted inputs. CPU ms/frame includes core frame execution, PCM drain and composite retrieval where applicable. Wall FPS is unpaced headless throughput, not a display or physical audio measurement. p99 is the median of three per-run wall-clock 99th percentiles. Every workload has identical sampled framebuffer, all streamed PCM, sample count and final serialized-state SHA-256 between all three variants.

| Workload | Release CPU ms/frame | PERF003 CPU ms/frame | CPU time reduction | PERF003 wall FPS | PERF003 wall p99 ms |
|---|---:|---:|---:|---:|---:|
| scroll_ntsc | 8.060 | 6.960 | +13.7% | 143.0 | 13.91 |
| mmc3_ntsc | 7.355 | 6.829 | +7.1% | 137.3 | 14.03 |
| raster_ntsc | 8.547 | 7.456 | +12.8% | 134.0 | 13.40 |
| neutral_ntsc | 4.070 | 4.261 | -4.7% | 234.6 | 8.93 |
| scroll_pal | 8.058 | 7.908 | +1.9% | 125.3 | 12.97 |
| scroll_dendy | 7.858 | 6.924 | +11.9% | 143.0 | 12.73 |
| snes_input | 4.459 | 4.208 | +5.6% | 237.5 | 8.99 |
| apu_volume | 4.027 | 4.226 | -4.9% | 231.1 | 11.65 |
| composite | 9.169 | 8.141 | +11.2% | 122.8 | 15.16 |

Seven of nine rows improved in the three-run matrix. The equally weighted geometric mean CPU-time reduction is 6.3%; workload mix is not representative of every game. The slowest unpaced median throughput was about 123 FPS with composite enabled. This is over twice nominal NTSC speed on this host. Median per-run p99s stay below the corresponding nominal frame budgets (about 16.64 ms NTSC, about 20 ms PAL/Dendy) in this matrix, but individual runs had outliers. **This is not proof of locked full speed on every system**, including low-power hardware, physical displays, audio devices, or all mapper/NSF/dual-system combinations.

The follow-up seven-pair runs on the two initially adverse workloads yielded:
- Neutral: 3.448 → 3.432 ms/frame (0.5% lower). All seven paired results were within 4% and five favored the candidate.
- APU volumes: 3.554 → 3.643 ms/frame (2.5% higher). Pair directions were mixed, with individual variation of roughly -18% to +7%. This small possible regression is not established as repeatable independent of the host; it must remain explicit. The candidate still had over 270 unpaced FPS by CPU time in this focused case.

Rewind packet identity was verified on genuine sampled state/video delta buffers and four synthetic distributions. Actual scroll delta compression median was ~14% faster in the earlier realistic seven-pair comparison; tiny state/neutral group measurements sometimes increased. Retain the bounded, exact scan based on dense-literal gains; do not assert universal packing acceleration. Previous isolated APU and MMC1 CHR microbench results included in PERF001 evidence were bit-identical and faster at their median, but not equivalent to whole-frame speedup.

## Fresh accuracy gates

- AccuracyCoin NTSC strict and enabled-unlisted, 6,000 frames each: 147/147 with zero skipped, exact release full 2 KiB RAM hash `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e` and native framebuffer hash `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`.
- ROM-free native regression: 141/141 configured cases. The one initial MMC5 WRAM test failure in a reused working directory was traced to the previous run's battery save. The identical executable passed twice in genuinely fresh directories; the rerun harness now creates a new directory on every invocation. No source workaround.
- Added/retained equivalence: 1,000,000 sprite-lane vector comparisons; 2,402,928 MMC1 CHR-window comparisons; 81,935 motherboard RAM bus/frame comparisons; 285,616 rewind packet cases; 196,608 NROM read/peek comparisons; composite repeated-row, cross-frame and phase-only changes against the original prefix decoder.
- SDL dummy video/audio runtime: 25 arcade, 24 desktop, 34 extended-input and 16 power-pad assertions (99/99); SDL runtime symbol-resolution test passed.
- Five APU diagnostics (005, 006, 007, 008, 307) freshly matched release PCM byte hashes at the documented register run lengths. These are independent, re-executed schedules; they are not an assertion of the previous archived protocol's different duration-specific hashes.
- Four paddle routes (standard controller, NES Vaus, Famicom Vaus, PaddleTest3) freshly reproduced release sampled registers and RGB hashes on identical schedules. These are differential tests, not new hardware verdicts.
- Historical commercial/diagnostic compatibility registers unchanged; no complete new commercial sweep or real-hardware certification.

## Remaining performance investigation

No further timing shortcuts are justified by these tests. The remaining high-payoff research areas are profile-guided compiler builds, mapper-specific safe bank/window caches, branch/cache profiling on weaker real hardware, dual-system and expansion-audio stress cases, and frontend pacing/rewind/recording under real display and audio load. Test exact state/PCM/render signatures before adopting any of these. The optional native CPU build is separate from the portable release flags. Do not publish or version bump without approval.
