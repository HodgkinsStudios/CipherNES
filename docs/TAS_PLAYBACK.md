# TAS movie playback

CipherNES can replay its native `.ci` recordings, FCEUX `.fm2` movies, and BizHawk `.bk2` movies.

## Play a movie

1. Open the exact NES cartridge image used to create the movie, including its revision and region. A ROM inside a ZIP is supported.
2. Select ordinary controllers in Input Configuration. Disable cheats, Game Genie boot and unsupported accessories. Back up battery saves before playing a movie that writes SRAM.
3. Open **TAS → Replay CI / FM2 / BK2...**, or drop the movie file onto the CipherNES window.
4. Playback starts automatically. FM2/BK2 start on a freshly loaded machine, regardless of the native recording reset toggle. Each movie row supplies both controller masks for one emulated frame; reset and power commands are applied before that frame.
5. Pause with Space or use the usual speed/rewind controls. Rewind restores the movie cursor together with machine state while playback is active. Stop replay returns control to the user. External movies pause when the last input frame has executed; press Space to resume normal play.

## Supported formats

| Format | Supported playback |
|---|---|
| CI | Existing native two-pad recording and playback; no file-format change |
| FM2 | Version 3 text and binary records; one or two ordinary pads, unplugged ports, NTSC/PAL metadata, declared frame length, soft reset and power |
| BK2 | ZIP with `Header.txt` and `Input Log.txt`, explicit NES digital `LogKey:`, NesHawk/QuickNES or unspecified core, one or two standard pads, reset/power and supported region metadata; stored and DEFLATE ZIP entries with CRC validation |

BK2 columns are mapped by name, including reordered controller groups. A missing pad is neutral. A region mismatch is rejected before resetting or changing the active timeline; reopen the cartridge using the movie's region. The external movie's ROM name is displayed when it differs; foreign ROM checksums are not validated by this importer. The user must select the correct exact revision manually.

## Compatibility limits

- These are frame-input importers, not the originating emulators. Cross-emulator frame alignment, power-on RAM, PPU timing, core-specific sync settings, ROM revisions and SRAM can produce desynchronization; successful import does not certify a particular TAS completion.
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

The test is also part of `tests/run_workspace_ui_checks.sh`. It checks all eight digital buttons per port, native core frame-state equivalence, reset boundaries, rewind cursor and EOF, malformed inputs, region mismatches, foreign state rejection and ZIP corruption. Commercial TAS synchronization requires separate end-to-end testing on the exact movie and ROM.

### v0.4.1 source validation (December 29, 2026)

The ordinary portable O3 build and default portable O3/LTO build both compiled. The production executable completed:

| Check | Result |
|---|---|
| External TAS synthetic regression | 37/37 |
| Native CI rewind/branch/state/export regression | PASS |
| Full workspace/legacy frontend suite | PASS (172/172 workspace, 24/24 desktop, 25/25 arcade, controller, extended input, Power Pad, Family BASIC, NSF, paired input, SDL, runtime and artwork checks) |
| Game library / NSF library | 33/33 / 11/11 |
| AccuracyCoin (NTSC), strict / enabled-but-unlisted | 147/147 / 147/147 |
| Source and compatibility register consistency | PASS |

Both production AccuracyCoin runs, and both non-LTO runs, produced the CP007 canonical framebuffer SHA-256 `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f` and matching RAM SHA-256 `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`. The underlying CP007 core sources are unchanged by the TAS import. Its 181 native regression results are carried forward rather than a new native-suite run. The firmware-dependent Game Genie frontend test was skipped (no accepted firmware supplied); physical desktop and cross-emulator commercial movie synchronization were not verified in this pass.
