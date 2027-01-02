# TAS Studio qualification

> Historical v0.4.1 documentation. The editor, its shortcuts, recovery/cache and editor-only tests were removed in v0.4.2. See [current movie playback](TAS_PLAYBACK.md). Results below describe the earlier implementation, not the current UI.

Studio uses a separate machine for authoring and the normal emulator for cartridge execution. A deterministic replay, foreign-core agreement, and physical-console accuracy are different claims. This page distinguishes them.

[Victory screen, timing and movie credits](ACCURACY.md#super-mario-bros-56839-second-tas-replay)

## Current development source qualification — January 1, 2027

The current Linux x86-64 development executable (portable optimized O3/LTO) has SHA-256 `6da13380dd2262549e13b1b31b0b5a8e350e15c9ab2a6d44bc612dbce2337a44`. The simplified, adaptive-cached TAS implementation and existing emulator core were requalified without changing the version or save-state format.

| Gate | Result |
|---|---|
| Configured native regressions | 192/192 |
| Actual SDL TAS Studio | 38/38 |
| Active renderer comparison | 48 exact full desktop images, native states and per-row PCM streams |
| Studio session / neighbor cache | 385 assertions / 212 exact state and displayed-image comparisons |
| Workspace and legacy frontend, controller hardware, measured-clock, virtual replacement, game and NSF libraries | Passed |
| Strict and enabled-unlisted AccuracyCoin | 147/147 each; canonical RAM and RGB digests |
| Matching reference FM2, ordinary and zero-RAM origins | 6,056 executed intervals each; identical prior CPU RAM hashes and first victory at 3,456 |
| Ordinary execution, generated fixture and matching NTSC World cartridge | 600 frames per route; identical master clocks, RGB CRC, PCM sample statistics, state size and successful round-trip compared with the previous optimized executable |

The source digest and file-level checks retain the exact prior core and TAS implementation; the user documentation now reflects the simplified timeline controls. The native state layout, original CI handling, standard controller paths and experimental measured-clock restrictions are preserved. No new ROM compatibility sweep or physical-console certification is asserted.

## Independent FM2 comparison

The historical gate uses the matching reference movie and cartridge image. They are not included in the repository. The movie has 6,057 source rows: the first neutral latch row is consumed, leaving 6,056 executed intervals. The ordinary and diagnostic zero-RAM initializations both reach the same documented victory condition at executed boundary **3,456**. Only the zero-RAM run agrees with the independent reference at every sampled byte.

| Identity | SHA-256 |
|---|---|
| Exact loaded cartridge image | `0b3d9e1f01ed1668205bab34d6c82b0e281456e137352e4f36a9b2cfa3b66dea` |
| Exact FM2 input file | `1bf7fefecce9ec603baccada5c25d371f4add1404445a85749592ff40ba11d4e` |
| CPU RAM, matched zero-RAM origin | `6a4b8c13188ca20e723f52f4064ae88000c14b3b9f3c5bf4a834c50a78279d74` |
| CPU RAM, ordinary origin | `88abc52f811ac4c82827ef300bbd68d2dba0fc7ea0874db785175a61c646549a` |

Each CPU RAM stream contains 2,048 bytes × 6,056 = **12,402,688 bytes**, in executed order. The original ratnes revision `eaa616006a6def7265db682e74feafd2327b9e65` and later revision `0fdd40b49479d6fecdf18e89c2561c63beebe817` were independently built and agreed byte-for-byte on the zero-RAM trace. Victory here means the first sampled boundary meeting the upstream run's documented RAM predicate, not a game-specific emulator hook. This test does not compare whole-machine state across different emulators, certify analog audio/video, or establish independent BK2 or PAL synchronization.

## How to repeat the public gates

From the project root on supported Ubuntu systems:

```sh
./build_ubuntu.sh
bash tests/run_workspace_ui_checks.sh build/ubuntu/bin/CipherNES
bash tests/run_tas_studio_checks.sh build/ubuntu/bin/CipherNES
bash tests/run_library_checks.sh
python3 scripts/verify_release_docs.py
python3 scripts/verify_startup_register.py
```

The Studio checks build generated cartridge images and movie inputs locally. They compare the actual emulated state and the 256×240 displayed pixels, rather than just checking that a file parses. They cover FM2 text and binary, named/reordered BK2 columns, render and vblank boundaries, PAL/NTSC and native Dendy, unplugged versus connected pads, reset/power, backwards seeking, forks, origin validation and recovery. The desktop tests exercise native SDL events including a virtual joystick and dropped file. Existing native CI branch/slot behavior remains under its historical acceptance test.

For generated performance fixtures use `bash tests/benchmark_tas_studio_idle.sh` or `python3 tests/benchmark_tas_ordinary.py BEFORE AFTER SYNTHETIC_ROM`; align compiler/optimization settings when comparing executables. Production timing is unchanged by these opt-in harnesses. Headless SDL figures characterize the test host, not a promise about physical frame pacing or input latency on another machine.

## Continuous Studio playback and recording (real-time optimization)

Historical optimized Linux executable SHA-256 `35ff56e931a7b660e6fec1babea2cddd8c2e50cf31dbd236e88e80e923f02b37` (0.4.1 development). This pass retains the simplified interface and unchanged emulation core. The old editor reset its frame deadline relative to the current time and polled it against the display timer, compounding host jitter. It also rebuilt the desktop on every guest frame. Absolute nominal-clock pacing now wakes at the earlier game/display deadlines and presents every executed row. An offscreen renderer target caches only desktop chrome and the visible grid. The game is updated at the original cadence; editor labels refresh 15 Hz, or 8 Hz when already late. Opaque chrome does not perform redundant alpha blending or duplicate background fills. Text alpha blending is retained. Interactions invalidate the cached page and pause/stepping/screenshots draw the exact row. Renderers without target textures safely fall back to full drawing.

### Actual paced SDL comparisons

Portable O2 frontend test harnesses with identical core object bytes, same host/CPU affinity and SDL dummy video/audio. Each sample measured 360 genuine intervals after 30 warmup intervals. Normal/Play/Record used the same generated neutral/polling cartridge and render-frame boundary. The separately supplied FM2 used its original input route and CPU-aligned vblank timing. Every trial executed and presented all 360 measured rows. Audio generation and host audio queue were enabled; output was not recorded. “Late” means an interval over 110% of one nominal frame, not a skipped guest frame. Raw receipts retain full CPU occupancy and p50/p95/p99 measurements; these tables show medians of runs.

**Stage 1 — original simplified Studio versus fixed 15 Hz cached editor.** Some native compilation was running concurrently, so these timings show a variable-load host.

| Mode | Pairs | Median FPS before → after | Final interval p50/p95/p99 (ms) | Final emulation work p50/p95/p99 (ms) | Render p95 before, after (ms) | Late intervals before, after |
|---|---:|---:|---:|---:|---:|---:|
| normal | 3 | 58.00 → 60.10 | 16.58/22.43/39.30 | 9.52/16.21/25.05 | 6.05, 5.11 | 64, 38 |
| play | 3 | 17.71 → 41.55 | 14.41/62.23/130.66 | 9.67/19.07/28.17 | 52.53, 43.80 | 360, 133 |
| record | 3 | 16.15 → 54.96 | 12.58/33.49/64.96 | 9.39/12.35/20.27 | 42.93, 21.46 | 360, 90 |
| fm2 | 3 | 17.72 → 44.44 | 15.46/42.22/83.91 | 12.73/16.61/26.53 | 32.56, 24.73 | 360, 119 |


**Stage 2 — fixed 15 Hz cache versus adaptive/opaque-redraw promotion.** Three alternating paired samples of each playback route after regressions and prior timing jobs completed. All six paired comparisons favored the promoted renderer; it reached nominal 60.10 FPS on all three generated PLAY runs and 58.80–60.10 FPS on the actual FM2 route.

| Mode | Pairs | Median FPS before → after | Final interval p50/p95/p99 (ms) | Final emulation work p50/p95/p99 (ms) | Render p95 before, after (ms) | Late intervals before, after |
|---|---:|---:|---:|---:|---:|---:|
| play | 3 | 56.52 → 60.10 | 16.55/19.10/42.21 | 7.36/13.09/21.72 | 30.14, 5.61 | 91, 25 |
| fm2 | 3 | 56.21 → 59.99 | 16.57/22.66/48.74 | 10.58/17.79/30.03 | 25.16, 5.02 | 95, 48 |


**Stage 3 — direct simplified Studio versus final promoted build.** Same harness, pinning and fixtures, after independent qualification. This includes repeated actual record and normal-mode comparison, and direct paired play/FM2 confirmation. A single confirming pair is reported where shown, not a three-pair median.

| Mode | Pairs | Median FPS before → after | Final interval p50/p95/p99 (ms) | Final emulation work p50/p95/p99 (ms) | Render p95 before, after (ms) | Late intervals before, after |
|---|---:|---:|---:|---:|---:|---:|
| normal | 3 | 60.02 → 56.84 | 16.55/24.84/33.41 | 10.88/17.35/24.15 | 6.67, 6.81 | 53, 95 |
| play | 1 | 21.54 → 54.18 | 17.27/30.76/44.77 | 12.49/21.76/33.55 | 33.33, 8.86 | 360, 155 |
| record | 3 | 20.82 → 59.89 | 16.44/25.43/35.47 | 9.84/18.27/26.32 | 32.31, 6.25 | 360, 74 |
| fm2 | 1 | 17.35 → 49.53 | 16.84/36.43/51.41 | 12.59/27.87/43.15 | 42.04, 6.89 | 360, 150 |


The final adaptive renderer reduces UI cost without altering guest data or batching/omitting frames. Input is sampled per row, not per editor refresh. Unstable host performance, other renderers, monitor/audio drivers, cartridge complexity or very large edit histories can still reduce cadence. These are dummy-SDL cloud results on specific fixtures, not a guarantee of 60 FPS on all systems. The secondary fixed-cache replication and session-only cost profile are retained as diagnostic evidence and are not a causal FPS claim.

### Correctness

The final executable passed 38/38 real SDL Studio checks. The active-render test compared 48 entire SDL desktop images, exact core state and per-row PCM with full uncached and independent linear execution, using the actual renderer target; controller press/release reached immediately following guest rows, and record/pause/save/reopen succeeded. Full legacy CI/FM2/BK2, 212 near-seek state/image comparisons, 385 session cases, recovery and private battery safety, workspace, extended device/controller, measured-clock and replacement restrictions were requalified. The scoped 192 native checks ran against the exact unchanged core and identical test sources; all 256 core sources, 77 LTO release core objects and 275 native test sources were hash-matched between the fixed and promoted renderer. Both independent final executable AccuracyCoin runs scored 147/147 with canonical hashes. Both full 6,056-interval native FM2 RAM streams and victory boundary 3,456 were identical to prior results, including exact zero-RAM equality with ratnes. See [the accuracy writeup](ACCURACY.md) for the supplied movie's victory screenshot, timings and author credit.

Reproduce the timing benchmark with `python3 tests/benchmark_tas_transport.py /path/to/CP003 /path/to/matching/non-LTO/core-objects --output pairs.json`; optionally provide matching cartridge and movie inputs via `--rom` and `--movie`. The harness instruments a temporary copy of the actual production event loop. It never rewrites the original source tree or adds performance shortcuts to the shipping binary.

<a id="historical-cp003-simplified-studio-qualification"></a>
## Historical simplified Studio qualification

The Linux x86-64 portable O3/LTO binary is SHA-256 `d2e9c0ddcf99aba1bf5ec55f5c7227e413ac7cc6e942172364b140c189720d97` (0.4.1 development). No version bump or public release.

- **38/38 real SDL editor checks**, including direct input editing, playback/EOF, record/stop, drop/open, conversion cancellation and byte-for-byte preservation of a marked multi-take M6 file after saving its editable copy.
- **385** retained session assertions; **212** independent linear-witness state and displayed-image comparisons exercising backwards movement, reset, nearby cache boundaries, edit invalidation, undo/redo and older internal branch history. All five persistence-process groups and the sparse-checkpoint corruption/stale-prefix tests passed.
- **192/192** scoped native tests; **172/172** desktop workspace checks; **52/52** legacy movie-import assertions plus the legacy CI rewind/slot scenario. Measured-clock restrictions **68/68**, two controller suites **36/36 each**, virtual replacement **13/13**, and game/music library **33/33 + 11/11**. The optional physical firmware case was not run.
- On the actual 6,056-interval FM2, zero-RAM and normal runs reproduced the hashes listed above and both first reached the victory predicate at boundary **3,456**. Strict and enabled-but-unlisted NTSC AccuracyCoin both reproduced **147/147** with no skips and the canonical RAM/RGB digests. These are specific fixtures, not universal synchronization claims.

### Paired M6 comparison (M6 → simplified)

| Workload | Median before → after |
|---|---:|
| Twelve successive Back commands, boundaries 109 through 98 | 21.14 → 4.17 s |
| Fresh forward seek to interval 2,030 | 25.98 → 22.39 s |
| Same forward seek from a previously warmed disk cache | 2.22 → 2.34 s |
| Paused SDL CPU, 16 rows (percent of one core) | 11.42 → 10.96% |
| Paused SDL CPU, 1,000,000 rows | 14.25 → 13.69% |
| Whole-process peak RSS on million-row idle trial | 30,864 → 30,912 KiB |
| Redraw / scroll thread CPU, 16 rows | 20.33 → 18.70 ms |
| Redraw / scroll thread CPU, 1,000,000 rows | 21.06 → 19.17 ms |

Three alternated pairs per row, same host, authored polling cartridge, portable O2 harness and identical emulator core objects. Idle samples last four seconds; each redraw sample renders and presents the real SDL workspace 100 times. A disk-warm trial starts a new process, not a warmed session. All seek cases matched complete native state and displayed pixels. The frame-back fixture also compared the sum of sampled intermediate pixels, and the separate 212-comparison suite checked intermediate images in full. Dummy SDL and a variable-load cloud host do not predict desktop compositor or hardware performance.

The median paired improvement for repeated frame-back was **6.06×**. The tested hot-state footprint at the end of the scrub was **269,143 → 2,427,735 bytes**; instant nearby steps cost memory, within the existing 32 MiB limit. Long seeks still emulate the outstanding intervals. Small changes in timings, CPU and RSS on these short runs are not claimed as general improvements.

With Studio closed, eight alternating shipping-executable pairs (180 frames after warmup) measured median frame-plus-render **17.42 → 14.92 ms**; candidate lower in 6/8. The ordinary engine is unchanged, cloud jitter was substantial, and this is not an ordinary-gameplay FPS claim. Raw trial receipts are retained in the non-distributed validation records.

To rerun the editor comparison, use `python3 tests/benchmark_tas_simple.py /path/to/M6 /path/to/matching/non-LTO/core-objects --output pairs.json`. The frame-back and redraw fixtures use generated software only.

## Historical M6 measurements (full-featured Studio)

The earlier M6 portable O3/LTO Linux x86-64 executable has SHA-256 `31a303537c5d52e8a8b527a0615fa076a1fd6877e4fc87d1d485e3993c0615fa`. The public version remains 0.4.1 development; no public release was created.

| Gate | Result and limits |
|---|---|
| Interactive Studio | **29/29** actual SDL assertions. Edit/record one row, navigate backwards, use a virtual joystick, fork, autosave, recover, drop a flattened movie, pause at EOF and export. Native CI-derived movies preserve their chosen origin and do not change their port wiring during Quick Replay. |
| Session and persistence | **385 assertions**, including independent cold branch comparisons and a real private CPU SRAM write across hard reset, seek and destruction. A normal cartridge using the identical save identity independently confirmed the sentinel was its real battery image. |
| Process and file safety | **5 groups**: fresh-process save/reopen/verify; bounds, required/optional chunks and truncation; first divergent row/component; interrupt an active SRAM writer without changing the normal save; interrupt atomic publication without leaving a partial project. |
| Cable and clock guards | Measured-clock desktop **68/68**; physical controller model combinations on the two exact allpads diagnostics **36/36 each** via SDL virtual devices; virtual cartridge replacement desktop **13/13** on a RAM-resident synthetic program. These remain unsupported Studio origins, not newly supported movie devices. |
| Ordinary desktop and libraries | Workspace **172/172**, legacy desktop **35/35**, arcade **25/25**, extended input **37/37**, Power Pad **16/16**, Family BASIC **29/29**, external TAS **52/52**; legacy CI slot/rewind branch also passed. Game library **33/33**, NSF library **11/11**. The optional Game Genie firmware-only desktop gate was not run without a locally provided accepted firmware image. |
| Native regressions | **192/192 configured ROM-free native programs**, including the measured-clock rejection and ordinary state gates. The pre-existing release exclusions are unchanged: four require original cartridge fixtures; three are outside that release suite. |
| Legacy AccuracyCoin | **147/147, zero skips** in each actual 6,000-frame run, strict and compatibility enabled with no listed substitution. Canonical CPU RAM SHA-256 `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`; native framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`. This is the existing ordinary-emulation gate, not a special TAS ROM path. |

### Cache, viewport and ordinary performance

On the tested host, a generated 2,030-row seek took **20.57 s cold vs 2.19 s from a sparse checkpoint**, producing identical native state and displayed pixels. One useful disk record took 269,968 bytes; the tested hot cache occupied 4,586,327 bytes. Editing an earlier input invalidated a stale sparse record. Corrupting the disposable record instead forced replay and produced the same correct state. The million-row test forked and replaced a middle row without altering the source; 100,000 indexed lookups took 0.30 ms on that run. This lookup figure excludes rendering and is not game speed.

The paused desktop fixture drives the real event loop. Across three four-second samples per mode, process CPU used **13.08% of one core on Home, 13.07% on a 16-row project, and 13.39% on a 1,000,000-row project** (medians, dummy SDL). Peak whole-process RSS for the million-row run was up to 30,676 KiB; it includes import and program startup. Only visible rows are drawn. No claim is made about hardware GPU use or desktop compositor overhead.

For ordinary play with Studio closed, eight alternating baseline/candidate pairs on the same pinned CPU measured 180 frames each after 30 warmup frames. The median of per-run median frame-plus-render times was **12.465 ms before vs 12.455 ms after**. The candidate won 5/8 median pairs; P99 wins split 4/8 and varied widely. No repeatable ordinary-play regression or speedup was established. This measurement used portable non-LTO development builds, not the user-facing LTO binary, with a generated two-pad polling ROM.

## Scope

Only supported Legacy-clock home-cartridge sessions with standard or disconnected controller ports qualify. Read-only CI/FM2/BK2 imports do not automatically imply sync with their authoring emulator. The native project's cartridge identity and explicit origin remain binding even if the movie originally came from a CI file. Unsupported devices, foreign export, measured-clock state/rewind, scripting, debugging and input search are outside this implementation.

