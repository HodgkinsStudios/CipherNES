# TAS movie playback

CipherNES can replay its native `.ci` recordings, FCEUX `.fm2` movies, and BizHawk `.bk2` movies.

## Play a movie

1. Open the exact NES cartridge image used to create the movie, including its revision and region. A ROM inside a ZIP is supported.
2. Select ordinary controllers in Input Configuration. Disable cheats, Game Genie boot and unsupported accessories. Back up battery saves before playing a movie that writes SRAM.
3. Open **TAS → Replay CI / FM2 / BK2...**, or drop the movie file onto the CipherNES window.
4. Playback starts automatically. FM2/BK2 start on a freshly loaded machine, regardless of the native recording reset toggle. FM2 uses the FCEUX power-on lead-row convention: the neutral first row is consumed as metadata, and subsequent rows supply both controller masks from one vblank boundary to the next (the initial hardware frame is partial). BK2 and native CI retain the existing rendering-frame boundary. Reset and power commands in executed rows are applied before that frame.
5. Pause with Space or use the usual speed/rewind controls. Rewind restores the movie cursor together with machine state while playback is active. Stop replay returns control to the user. External movies pause when the last input frame has executed; press Space to resume normal play.

## Supported formats

| Format | Supported playback |
|---|---|
| CI | Existing native two-pad recording and playback; no file-format change |
| FM2 | Version 3 text and binary records; one or two ordinary pads, unplugged ports, NTSC/PAL metadata, declared frame length (including the power-on lead row), soft reset and power, vblank-aligned playback |
| BK2 | ZIP with `Header.txt` and `Input Log.txt`, explicit NES digital `LogKey:`, NesHawk/QuickNES or unspecified core, one or two standard pads, reset/power and supported region metadata; stored and DEFLATE ZIP entries with CRC validation |

FM2 requires a neutral first row: its reset/power flags are part of the power-on lead convention and are not executed on the fresh machine. A movie with controller input on that lead row or no executable rows is rejected rather than silently discarding input. Both text and binary FM2 use this rule. BK2 columns are mapped by name, including reordered controller groups. A missing pad is neutral. A region mismatch is rejected before resetting or changing the active timeline; reopen the cartridge using the movie's region. The external movie's ROM name is displayed when it differs; foreign ROM checksums are not validated by this importer. The user must select the correct exact revision manually.

## Compatibility limits

- These are frame-input importers, not the originating emulators. FM2 has a dedicated vblank-aligned scheduler, but cross-emulator reset timing, power-on RAM, PPU timing, core-specific sync settings, ROM revisions and SRAM can still produce desynchronization. BK2 timing has not been independently calibrated to BizHawk. Successful import does not certify every TAS completion.
- Foreign starts from savestates or SaveRAM, FDS disk events, Vs. inputs, Four Score, Zapper, analog/expansion devices and subframe input logs are unsupported. Explicit named standard-pad BK2 columns are required; an empty LogKey is rejected. Other emulator-specific sync settings are not imported.
- Movie power commands use the existing core's hard-reset semantics; soft reset uses its regular reset-line model. Battery saves are handled normally and are not isolated from the selected game.
- Files are capped at 64 MiB and 3,000,000 input frames. Invalid inputs and malformed/unsupported ZIP content report errors rather than partially executing a movie. Input logs are never extracted to disk.
- Import is playback-only. Recording still produces .ci; no FM2/BK2 exporter or TAS editor is included. Foreign state files are not loaded.
- Existing state-loading restrictions during playback still apply. After a movie has ended/stopped, ordinary rewind no longer reactivates that movie.

References: [FCEUX FM2 format](https://fceux.com/web/help/fm2.html), [BizHawk BK2 format](https://tasvideos.org/Bizhawk/BK2Format).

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
