# CP072 — Mapper PRG mapping optimization and portable LTO evaluation

## Provenance and changes
Continued only from CP071, archive SHA-256 `17274f7915eccbe177445854c3bdd5bdc79e318ae4b68e405297ca0c195bcab0`, matching the previously verified Drive receipt. CP071 checkpoint manifest and all 732 source-manifest entries verified. No GitHub edits, version change, or compatibility verdict promotion.

- MMC1: cache the PRG ROM mapping for both PPU A12 levels. Recompute when registers change, on reset and on successful state restore. Preserve original address arithmetic, including irregular bank sizes and MMC1A restrictions. Invalid state input cannot commit a partial cache. Keep RAM mapping and serial-write timing unchanged.
- MMC3: select the PRG window using its address bits instead of multiple address-range branches. Preserve WRAM handling, fixed/switchable bank behavior and IRQ timing.
- Add independent arithmetic regression covering 20,728,656 mapping checks, including reset, register sequences and state restoration. Add isolated mapper translation benchmark. Keep existing non-LTO and LTO build configurations; no fast-math, processor-specific build flags, skipped hardware cycles or game-specific changes.

## Accuracy and compatibility gate
Both builds are Linux x86-64 local development binaries (GCC 14.2.0). The non-LTO candidate passed 65/65 internal regression executables. Both non-LTO and LTO builds reproduced the exact AccuracyCoin 147/147 reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` after 6,000 frames. All 292 primary diagnostic originals (60 frames each) and all 16 PAL originals (120 frames each) matched CP071 for sampled RGB/composite video, audio, frame clocks and serialized state in both configurations. In addition, 56 selected Mapper 1 originals (120 frames each) matched CP071 on the non-LTO candidate. The selection contains distinct geometries and historical statuses; it is not a full commercial re-sweep. Eight non-LTO cross-version state replay checks in both directions across four workloads passed. The inherited commercial register remains 9,525/10,783 PASS; the diagnostic register remains 237 PASS, 4 FAIL, 51 UNVERIFIED. No new FDS, physical hardware, desktop interaction or whole-library verification is claimed.

## Performance
Median of three 300-frame runs per build and workload; pinned CPU, rotated ordering; local AMD EPYC development container. Values are headless emulated frames/s, not display refresh or user laptop results.

| Workload | CP071 non-LTO | CP072 non-LTO | CP072 LTO |
|---|---:|---:|---:|
| MMC1 A12 | 192.401 | 193.609 | 204.960 |
| Dr. Mario | 191.388 | 191.253 | 215.902 |
| MMC3 scanline | 316.488 | 314.593 | 352.022 |
| AccuracyCoin | 224.936 | 224.919 | 250.804 |
| MMC5 | 179.489 | 167.285 | 197.829 |

All benchmark framebuffer CRCs and clock counts match across builds; all state round trips pass. The separate five-pair MMC5 non-LTO repeat measured 170.678 versus 167.733 FPS (-1.73%). The initial MMC5 difference (-6.8%) did not reproduce at the same magnitude; a small performance regression or host variation remains possible. No MMC5 code changed. Isolated bank translation medians (seven pairs, 20 million iterations each): MMC1 9.494008 -> 2.362266 ns/read; MMC3 8.080458 -> 2.218641 ns/read; identical mapping checksums. These are microbenchmarks, not whole-emulator speedups. The existing LTO configuration was faster on all five measured workloads compared with CP072 non-LTO. LTO was already available at CP071, and no CP071 LTO benchmark was performed, so these are configuration benefits rather than new core improvements. Non-LTO whole-emulator throughput gains from the mapper changes are small or unresolved.

The first LTO build attempt omitted a frontend asset from the separate working copy; restored assets and successfully relinked the freshly compiled LTO objects. This was a build preparation issue, not an emulator error. Preserve the exact regression gates; broader commercial/FDS testing, physical laptop benchmarks, and PGO remain pending. Next: profile CPU/bus dispatch and PPU memory access, measure PGO separately, avoid changing scheduling, and retain full state compatibility.

## Evidence
CSV files beside this report record exact comparisons, mapper ROM selection, cross-state results, regressions and performance. Outer checkpoint includes logs, parent manifest, source ZIP and both Linux build ZIPs. Commercial ROMs, BIOS, raw frames and generated save states are excluded.
