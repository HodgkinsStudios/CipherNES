# TAS recording, playback and takeover

## v0.4.2 workflow

1. Load the matching ordinary NES cartridge in the correct region, using Legacy clock and standard or disconnected NES pads.
2. Open **TAS → Replay CI / FM2 / BK2...** or drag a supported movie onto the window. Native CNTAS, CNMOV and old autosaves are readable; only the selected take plays. Files are not edited by playback.
3. Playback runs on the normal game screen, in the existing display mode. Recorded inputs override both physical pads. Space pauses/resumes playback; rewind and fast-forward are disabled during replay.
4. Press **Y** (default) or select **TAS → Take over / stop replay**. Recorded input terminates at the most recently completed emulated boundary. A centered 3, 2, 1 appears on the frozen game for one second each. The next emulated frame uses live input. Navigating away restarts the visible countdown on return. Repeated takeover presses do not restart it.
5. Natural EOF hands control to the player immediately. No countdown, pause, reset or deliberate audio queue flush occurs.

Rebind Take over TAS under **Input Configuration → Controllers**, on the shortcut binding page. Choose keyboard or gamepad, Save, then Return. Older settings without this binding retain default Y; gamepad is unassigned until configured.

## Recording

Choose Record inputs to start a three-second countdown on the game screen. Reset before recording selects whether the cartridge resets first. Stop recording inputs writes a uniquely named native .cnmovie in the runtime TAS directory with its exact origin snapshot and two controller streams. Legacy CI can still be played; it has no recorded origin, so the reset toggle selects fresh or current-state start. Rewind branches recorded input; incompatible save states and nonstandard controllers are rejected. No timeline editor, seek cache, autosave writer or editor CLI is included.

## Execution and safety

The picker and drop route share the movie parser. Native movies validate SHA-256, region, controller topology, container CRC and origin policy. FM2 and BK2 do not guarantee foreign emulator checksum or sync compatibility. A private cartridge isolates replay from the original battery file. At natural EOF or takeover, validated guest state and the final displayed frame transfer to the original loaded core; subsequent normal gameplay uses ordinary battery persistence. Replacing/closing the ROM before handoff discards the private replay. The source movie is never rewritten. Keep a backup of battery saves before taking over. Native movie rows preserve recorded soft reset/power events and the original frame boundary.

## Qualification

Run the generated fixture tests using tests/run_workspace_ui_checks.sh. They exercise both execution boundaries, state equality, natural and manual handoff, binding persistence and countdown digits. The v0.4.2 local optimized non-LTO build passed 79/79 external TAS assertions and the complete workspace/legacy frontend suite, including 172/172 workspace, 35/35 desktop, 25/25 arcade, 37/37 extended input, 16/16 Power Pad and 29/29 Family BASIC checks. The TAS branch regression passed (state/rewind prefix and native recording export). The optional Game Genie firmware-dependent test was skipped; hosted CI builds the portable LTO release and runs its ROM-free gates. Earlier editor-era synchronization evidence below is historical, not a new commercial movie verification.

## Previous synchronization evidence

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

Both production AccuracyCoin runs, and both non-LTO runs, produced the canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f` and matching RAM SHA-256 `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`. The underlying qualified core sources were unchanged by the initial TAS import. Its 181 native regression results are carried forward rather than a new native-suite run. The firmware-dependent Game Genie frontend test was skipped (no accepted firmware supplied); physical desktop and cross-emulator commercial movie synchronization were not verified in this pass.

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
