# TAS movie playback and synchronization

**Current development workspace:** see the [TAS Studio handbook](TAS_STUDIO.md) for playback, native project editing, isolated battery handling, exact execution boundaries, shortcuts and headless commands. See the [container specification](TAS_FORMAT.md) and [regression results](TAS_STUDIO_VALIDATION.md).

Native projects and flattened replays use the same engine as FM2, BK2 and CI Quick Replay. Open the matching cartridge and choose **TAS → Open project or movie**. At EOF the final image and movie remain available. Escape returns to the suspended ordinary game.

Cross-emulator synchronization is fixture-specific. A working BK2 importer is not an independently verified BizHawk timing model. FM2 v3 consumes a neutral lead row once and steps to CPU-aligned vblank. Sources: [FCEUX FM2](https://fceux.com/web/help/fm2.html), [BizHawk BK2](https://tasvideos.org/Bizhawk/BK2Format).

The following historical results describe the earlier implementation and remain available for comparison.

## Regression validation

Generate test movies and a synthetic controller-polling cartridge (no downloaded game or movie data):

```sh
python3 tests/tas_movie_fixtures.py /tmp/cipher-tas-fixtures
mkdir -p /tmp/cipher-tas-runtime
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
 CIPHERNES_RUNTIME_DIR=/tmp/cipher-tas-runtime \
 build/ubuntu/bin/CipherNES --tas-external-test /tmp/cipher-tas-fixtures/movie.nes
```

The test is also part of `tests/run_workspace_ui_checks.sh`. It checks all eight digital buttons per port, neutral/reset/power FM2 lead rows, rejection of active or missing executable input, text/binary length accounting, separate FM2/BK2 scheduling, first-frame tick counts, consecutive vblank steps in NTSC/PAL/Dendy, frame-state equivalence, reset boundaries, rewind cursor and EOF, malformed inputs, region mismatches, foreign state rejection and ZIP corruption. Commercial TAS synchronization requires separate end-to-end testing on the exact movie and ROM.

### Initial v0.4.1 import validation (December 29, 2026; before the synchronization fix)

The ordinary portable O3 build and default portable O3/LTO build both compiled. The production executable completed:

| Check | Result |
|---|---|
| External TAS synthetic regression | 37/37 |
| Native CI rewind/branch/state/export regression | PASS |
| Full workspace/legacy frontend suite | PASS (172/172 workspace, 24/24 desktop, 25/25 arcade, controller, extended input, Power Pad, Family BASIC, NSF, paired input, SDL, runtime and artwork checks) |
| Game library / NSF library | 33/33 / 11/11 |
| AccuracyCoin (NTSC), strict / enabled-but-unlisted | 147/147 / 147/147 |
| Source and compatibility register consistency | PASS |

Both production AccuracyCoin runs, and both non-LTO runs, produced the CP007 canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f` and matching RAM SHA-256 `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`. The underlying CP007 core sources were unchanged by the initial TAS import. Its 181 native regression results are carried forward rather than a new native-suite run. The firmware-dependent Game Genie frontend test was skipped (no accepted firmware supplied); physical desktop and cross-emulator commercial movie synchronization were not verified in this pass.

### FM2 synchronization regression (v0.4.1 development)

The corrected FM2 path was compared with the independently built ratnes reference using an exact, locally supplied power-on Super Mario Bros. movie and matching cartridge image. Neither the ROM, movie nor generated RAM trace is included in the repository.

- Reference ratnes revision: `eaa616006a6def7265db682e74feafd2327b9e65` (development build, no formal proof check).
- Movie SHA-256: `1bf7fefecce9ec603baccada5c25d371f4add1404445a85749592ff40ba11d4e`.
- ROM SHA-256: `0b3d9e1f01ed1668205bab34d6c82b0e281456e137352e4f36a9b2cfa3b66dea`.
- The first of 6,057 FM2 rows is a neutral power-on lead row; 6,056 hardware frames execute. The reference reaches its victory condition at executed frame 3,456 (3,416 timed frames from Start, 56.839 seconds).
- The corrected CipherNES scheduler reaches that same victory frame with both its normal RAM profile and a diagnostic all-zero RAM profile. With all-zero RAM matching the reference, the entire 6,056-frame trace (12,402,688 bytes, 2 KiB per frame) is identical, SHA-256 `6a4b8c13188ca20e723f52f4064ae88000c14b3b9f3c5bf4a834c50a78279d74`. This verifies the specific movie, not every FM2 recording or all CPU/PPU state.

To reproduce the RAM trace using a user-supplied ROM and FM2, build the ordinary Ubuntu core and compile the optional probe:

```sh
./build_ubuntu.sh
g++ -std=gnu++17 -DCIPHERNES_LAB_NTSC_CLOCK -O2 -UNDEBUG -I CipherNES_Core -I CipherNES_Ubuntu \
 tests/tas_fm2_trace.cpp CipherNES_Ubuntu/tas_movie.cpp \
 CipherNES_Ubuntu/zip_rom_loader.cpp build/ubuntu/obj/core/*.o -lz -o /tmp/tas_fm2_trace
/tmp/tas_fm2_trace /path/to/game.nes /path/to/movie.fm2 /tmp/ciphernes-ram.bin zero
```

Use `default` instead of `zero` to retain the ordinary power-on RAM profile. The probe uses the same importer and frame-step API as the desktop UI, with transient state snapshots to inspect CPU RAM. Normal gameplay and CI/BK2 stepping are not routed through the new API.

Final portable O3/LTO build and integration results:

| Check | Result |
|---|---|
| FM2/BK2 synthetic import, timing and rewind | 52/52 |
| Consecutive vblank stepping | NTSC, PAL, Dendy PASS |
| Full supplied FM2 and default RAM victory | PASS |
| Zero-RAM movie trace vs ratnes | 6,056/6,056 frames identical |
| Native CI timeline/rewind/export | PASS |
| Workspace/legacy frontend suite | PASS (172/172 workspace, 35/35 desktop, 25/25 arcade) |
| AccuracyCoin with both video enhancements enabled | 147/147 strict and 147/147 enabled-unlisted; original canonical RAM and RGB hashes match |
| Documentation and compatibility register reconciliation | PASS |

The PAL check also exercises reset and power commands in a nine-frame synthetic FM2. The firmware-dependent Game Genie test remains skipped without a supplied accepted image. No new commercial PAL/BK2 movie or full native regression sweep is claimed; earlier hardware/compatibility qualification remains historical. The development version remains 0.4.1, without a new release.

The development source also supports [nondefault controller I/O and Four Score](CONTROLLER_HARDWARE.md) and [advanced virtual cartridge replacement](VIRTUAL_CARTRIDGE.md). These are not representable in the existing two-controller movie formats. TAS playback/recording reject incompatible topology and virtual replacement sessions rather than discarding inputs or silently reverting hardware. An ordinary cold load restores the supported timeline.
