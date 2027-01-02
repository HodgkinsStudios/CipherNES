# Building and running CipherNES

[Documentation index](README.md) · [User guide](USER_GUIDE.md)

## Run a published binary

For a pre-built package, use the [v0.4.2 Linux x86-64 pre-release page](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.2) and its `SHA256SUMS.txt`. To verify a downloaded archive, run `sha256sum CipherNES-v0.4.2-linux-x86_64.zip` (substitute the actual downloaded version) and compare the result with the corresponding checksum. Extract the verified archive, enter its directory and run `./run_ciphernes.sh`. No compiler is required. On Ubuntu 24.04 install `libsdl2-2.0-0`, `zlib1g` and optionally `libcairo2` for antialiased interface text and `libgtk-3-0t64` for the native chooser. For older distributions with incompatible system libraries, build locally.

## Build from source

The Linux frontend compiles the native source from `CipherNES_Core/`. The core interface is declared in `CipherNES_Core/ciphernes_core.h`; build scripts link the native implementation into the executable. Compiler switches target a C++17-compatible toolchain (the GTK chooser uses std::filesystem).

### Linux / Ubuntu

Install dependencies and build from the source root:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g-dev libcairo2 libgtk-3-0t64
CIPHERNES_LTO=0 CIPHERNES_JOBS=4 ./build_ubuntu.sh
./build/ubuntu/bin/CipherNES
```

The command targets Ubuntu 24.04; older distributions may use `libgtk-3-0` instead of `libgtk-3-0t64`. GTK3 is dynamically loaded for the native desktop chooser; `zenity` or `kdialog` is a fallback. `./run_ciphernes.sh` launches an existing build. The Linux executable uses host SDL2/zlib runtime libraries. The desktop frontend dynamically loads Cairo for system sans-serif text; if unavailable, the existing bitmap font fallback remains usable. GIO is optional for reading the GNOME desktop color-scheme at launch; Light and Dark can be selected explicitly. No font assets or Cairo/GIO development headers are bundled or required.

Code::Blocks users can open `CipherNES_Ubuntu.cbp` and build Release. Its output is `build/codeblocks/CipherNES`. The published Linux binary uses the ordinary portable link-time optimization (LTO) build by default; set `CIPHERNES_LTO=0` for faster local compilation. Controlled performance testing compared both configurations with exact-output probes and headless benchmarks; see the release verification history. No CPU-specific instructions or fast-math are required.

### Optional profile-guided build (GCC)

The standard portable LTO build remains available. To train and consume a fresh
GCC optimization profile on the same machine and the same source tree:

```bash
sudo apt install -y python3
CIPHERNES_JOBS=4 ./build_profiled_ubuntu.sh
```

The helper creates original test fixtures and an isolated SDL runtime, trains
an instrumented build, and rebuilds with GCC's profile-guided optimization.
You may supply additional **local, authorized** training images as arguments.
Profiles are compiler- and build-path-specific; the temporary training
fixtures and profiles are removed after the run. No game image, firmware, or
profile file is shipped. The normal build is not dependent on this procedure.
If training or profile compilation fails, rebuild using `./build_ubuntu.sh`
rather than using an unfinished instrumented executable. Run the ordinary
accuracy and frontend checks before distributing a profiled binary. See
[the measured performance qualification](PERFORMANCE_PERF004.md).

## Per-user data paths

| Platform | Default directory |
| --- | --- |
| Linux | `~/.local/share/HodgkinsStudios/CipherNES/` |

Linux defaults to the fixed `~/.local/share` directory. `CIPHERNES_RUNTIME_DIR` can redirect the runtime root for **isolated tests**. The application creates `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `bios/`, `logs/`, `roms/`, `config/`, `GG/`, `Cassettes/`, `Recordings/Audio/` and `cache/roms/`. `CipherNES.cfg` remains in the root. ZIP extraction is temporary and cleaned on normal completion. Existing data is preserved; explicitly selected output folders and CLI capture destinations are honored. A relative runtime override is resolved at launch. Direct embedders of the independent core still select their own working directory.

For FDS, place an owner-supplied, legally obtained **8192-byte** `disksys.rom` in the per-user `bios/` subdirectory. Do not bundle firmware with executable or source artifacts. Game Genie boot requires a user-imported verified iNES image; Preferences → Firmware → Import Game Genie ROM installs `GG/GameGenie.nes`. See [firmware hashes](GAME_GENIE_FIRMWARE.csv).

## Regression tests

Run `python3 tests/runtime_storage_check.py build/ubuntu/bin/CipherNES` to check the fixed default data root, existing data preservation, battery saves, ZIP extraction cleanup, and relative CLI output/override paths in a disposable home directory.

Run `CIPHERNES_JOBS=4 bash tests/build_all_regressions.sh` for the configured ROM-free hardware/runtime suite (192 configured passing cases in the previous qualified v0.4.1 source; four exact-original fixture cases and three out-of-scope cases are separately excluded by the script). Each executable runs in a fresh working directory. Run `bash tests/build_zapper_test.sh` for the focused Zapper regression. These use a non-LTO build. External probes linking production core objects must compile with the same `-DCIPHERNES_LAB_NTSC_CLOCK` definition to preserve C++ object layouts. See [accuracy](ACCURACY.md) for exact-hash external test-ROM evidence and [diagnostic harnesses](../tests/accuracy/README.md) for reproduction.

## Release automation

The version-specific v0.4.2 release workflow builds the selected main commit on Ubuntu 24.04; historical workflows are retained. It validates the version and documentation, runs the ROM-free regressions, builds and packages the selected commit on Ubuntu 24.04 x86-64, and publishes Linux and source ZIPs with SHA-256 checksums. Existing releases or tags are not overwritten. On successful publication, the workflow marks v0.4.2 as a pre-release (not latest), preserving the previous stable release. If the target tag already exists, publication must be resolved manually without rewriting history. External ROM fixtures are not bundled or executed by public CI. The workflow itself reports hosted build and publication results; local preparation is not proof of CI success. See [verification history](VERIFICATION_HISTORY.md) for release checks. Local builds are not a substitute for the Ubuntu 24.04 CI package.

## Source hygiene

Keep compiler output (`build/`, `dist/`, `obj/`, executables and libraries), ROMs, BIOS images and generated test results outside the source archive. ROM-independent hardware unit tests in `tests/` remain available for focused development.

## Optional frontend testing

Power Pad frontend regression (requires SDL 2.0.14+ virtual joystick support): `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-mat-test SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --power-pad-test synthetic-controller-fixture.nes --region=ntsc` (use a separate runtime directory for PAL). The background-events variable is for virtual-display tests only. Live input remains focus-gated. The included ROM-free `tests/power_pad_test.cpp` covers exhaustive serial/matrix combinations, CPU polling, API conflicts and save-state migration.

### Desktop redesign regression

Use a new isolated runtime directory: `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-desktop-test SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --desktop-ui-test`. This verifies all 77 previous menu commands, keyboard navigation, preference persistence, hardware selection and both controller ports. Existing specialist UI tests remain available. `CIPHERNES_UI_PREVIEW_SCREEN=controller CIPHERNES_UI_PREVIEW_SIZE=1100x760 CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-preview SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --ui-preview controller.png` writes an actual rendered framebuffer capture before SDL presents the frame. Preview modes include `idle`, `controller`, `preferences`, the six `preferences-*` categories, `shortcuts`, `tools`, `tas`, `cheats`, `genie`, `info` and the six `nsf-*` views (NSF file required). The PNG excludes OS title-bar decorations.

### Arcade frontend verification

The runtime-loaded frontend ordinarily requires no GTK development headers. If a compiler reports missing SDL2 declarations, install the matching SDL2 development package (libsdl2-dev). Run `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-arcade-test SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --arcade-ui-test` with a fresh isolated runtime. This creates synthetic fixtures internally. Optionally set `CIPHERNES_ARCADE_TEST_ROM=/absolute/path/to/owned-vs.nes` for an additional 600-frame original-ROM trial, with private raw captures in the runtime directory. `CIPHERNES_UI_PREVIEW_SCREEN=arcade-settings` renders the panel when a recognized cabinet ROM is loaded.


## Workspace and library qualification

Generate neutral, Family BASIC and NSF fixtures locally; no external game
binaries are required. Use a fresh isolated runtime directory for each run:

```sh
fixture="$(mktemp -d)"
python3 tests/desktop_ui_fixtures.py "$fixture"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  CIPHERNES_RUNTIME_DIR="$(mktemp -d)" \
  build/ubuntu/bin/CipherNES --workspace-ui-test "$fixture/neutral.nes"
```

Run all isolated desktop checks using `tests/run_workspace_ui_checks.sh`. Optionally supply the executable and an accepted owner-supplied Game Genie image as its second argument to include firmware boot verification.

The workspace test covers navigation, background indexing, launch, saves,
frame step, presentation profiles, recovery, capture, input settings and
diagnostics. Preview modes also include `home`, `library`, `library-list`, `preferences-library` (also `folders`), `preferences-firmware`, `extended`,
`save-manager`, `rom-details`, `input-diagnostics`, and `performance`.
For a paired unpaced host-frame benchmark, start with a ROM using
`CIPHERNES_FRONTEND_BENCHMARK=300` and identical renderer/audio settings;
measure the baseline and candidate alternately. Dummy SDL is useful for
regression comparisons, not for certifying real-device latency or frame pacing.

For paced measurements of the actual event/render/audio loop, use a new
isolated runtime and one of `CIPHERNES_PACED_FORWARD_BENCHMARK=240` or
`CIPHERNES_REWIND_BENCHMARK=240`. These are explicit diagnostic modes that exit
after the requested sequence; rewind requires that the configured history can
retain that many frames. They report emulated/presented counts, native cadence,
thread CPU and wall-clock p99, and host queue recoveries. The `--region=pal` or
`--region=dendy` options select timing before loading the image. For all
measurements use identical display/audio settings and a local permitted image.
A cloud-host wall-clock pause is not an emulation accuracy failure, and a
100% average cadence does not guarantee zero display or audio jitter.

The actual executable can also run the previously qualified, exact-hash local
AccuracyCoin diagnostic through its normal loading path:

```bash
CIPHERNES_RUNTIME_DIR="$(mktemp -d)" CIPHERNES_ACCURACYCOIN_GATE=strict \
  build/ubuntu/bin/CipherNES --validate /absolute/path/to/AccuracyCoin.nes 6000
CIPHERNES_RUNTIME_DIR="$(mktemp -d)" CIPHERNES_ACCURACYCOIN_GATE=enabled-unlisted \
  build/ubuntu/bin/CipherNES --validate /absolute/path/to/AccuracyCoin.nes 6000
```

The flags accept only the qualified original NTSC diagnostic SHA-256 and
return its test count and full RAM/framebuffer hashes. For a separately
selected permitted cartridge, the isolated `CIPHERNES_FRAME_IDENTITY=1`
flag emits per-frame state/PCM/picture hashes during headless validation;
do not use that hash-heavy mode for CPU timing. See
[Performance and validation for v0.4.0](PERFORMANCE_PERF005.md).


The read-only compatibility lookup is generated by
`python3 scripts/generate_compatibility_index.py` from `docs/ROM_STATUS.csv`.
Its embedded records describe historical startup evidence, not new results.

### Optional artwork pack support

Artwork ZIP validation/import dynamically loads libarchive.so.13 and libxml2.so.2, in addition to the PNG/JPEG/WebP decoders. Install the corresponding runtime packages for your distribution (Ubuntu 24.04: libarchive13t64 and libxml2; older Ubuntu versions use libarchive13). No development headers or new link-time dependency are required. The emulator and individual artwork import remain usable without the pack-specific runtimes.


The v0.4.2 release workflow publishes only after validation and packaging succeed. Private test images are never included.

## Experimental embedded MiloGB (0.4.2 development)

On Linux x86-64, GNU assembler (`as`) builds the verified MiloGB assembly source into object files that link directly into the CipherNES executable. No separate Game Boy shared library is required. Set `CIPHERNES_MILOGB=0` before `./build_ubuntu.sh` to build without this optional backend; ordinary NES operation remains available. See [Demo Boy II](DEMO_BOY_II.md) for firmware and qualification details.
