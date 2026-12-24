# Building and running CipherNES

[Documentation index](README.md) · [User guide](USER_GUIDE.md)

## Run a published binary

Download the [Linux x86-64 release](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.3.7) and its `SHA256SUMS.txt`. To verify a downloaded archive, run `sha256sum CipherNES-v0.3.7-linux-x86_64.zip` (substitute the actual downloaded version) and compare the result with the corresponding checksum. Extract the verified archive, enter its directory and run `./run_ciphernes.sh`. No compiler is required. On Ubuntu 24.04 install `libsdl2-2.0-0`, `zlib1g` and optionally `libcairo2` for antialiased interface text and `libgtk-3-0t64` for the native chooser. For older distributions with incompatible system libraries, build locally.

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

Code::Blocks users can open `CipherNES_Ubuntu.cbp` and build Release. Its output is `build/codeblocks/CipherNES`. The shell build enables portable link-time optimization (LTO) by default; set `CIPHERNES_LTO=0` for faster local compilation. Controlled performance testing compared both configurations with exact-output probes and headless benchmarks; see the release verification history. No CPU-specific instructions or fast-math are required.

## Per-user data paths

| Platform | Default directory |
| --- | --- |
| Linux | `~/.local/share/HodgkinsStudios/CipherNES/` |

Linux defaults to the fixed `~/.local/share` directory. `CIPHERNES_RUNTIME_DIR` can redirect the runtime root for **isolated tests**. The application creates `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `bios/`, `logs/`, `roms/`, `config/`, `GG/`, `Cassettes/`, `Recordings/Audio/` and `cache/roms/`. `CipherNES.cfg` remains in the root. ZIP extraction is temporary and cleaned on normal completion. Existing data is preserved; explicitly selected output folders and CLI capture destinations are honored. A relative runtime override is resolved at launch. Direct embedders of the independent core still select their own working directory.

For FDS, place an owner-supplied, legally obtained **8192-byte** `disksys.rom` in the per-user `bios/` subdirectory. Do not bundle firmware with executable or source artifacts. Game Genie boot requires a user-imported verified iNES image; File → Import Game Genie ROM installs `GG/GameGenie.nes`. See [firmware hashes](GAME_GENIE_FIRMWARE.csv).

## Regression tests

Run `python3 tests/runtime_storage_check.py build/ubuntu/bin/CipherNES` to check the fixed default data root, existing data preservation, battery saves, ZIP extraction cleanup, and relative CLI output/override paths in a disposable home directory.

Run `CIPHERNES_JOBS=4 bash tests/build_all_regressions.sh` for all 103 ROM-free hardware/runtime tests. Each executable runs in a fresh working directory. Run `bash tests/build_zapper_test.sh` for the focused Zapper regression. These use a non-LTO build. See [accuracy](ACCURACY.md) for exact-hash external test-ROM evidence and [diagnostic harnesses](../tests/accuracy/README.md) for reproduction.

## Release automation

The `.github/workflows/release-v0.3.7.yml` workflow is retained for the historical v0.3.7 release and now has manual dispatch only; no release is published by a v0.3.8 source push. It validates the version and documentation, runs the ROM-free regressions, builds and packages the selected commit on Ubuntu 24.04 x86-64, and publishes Linux and source ZIPs with SHA-256 checksums. Existing releases or tags are not overwritten. On successful publication, the workflow marks v0.3.7 as a pre-release (not latest), preserving the previous stable release. If the v0.3.7 tag already exists, publication must be resolved manually without rewriting history. External ROM fixtures are not bundled or executed by public CI. The workflow itself reports hosted build and publication results; local preparation is not proof of CI success. See [verification history](VERIFICATION_HISTORY.md) for release checks. Local builds are not a substitute for the Ubuntu 24.04 CI package.

## Source hygiene

Keep compiler output (`build/`, `dist/`, `obj/`, executables and libraries), ROMs, BIOS images and generated test results outside the source archive. ROM-independent hardware unit tests in `tests/` remain available for focused development.

## Optional frontend testing

Power Pad frontend regression (requires SDL 2.0.14+ virtual joystick support): `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-mat-test SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --power-pad-test synthetic-controller-fixture.nes --region=ntsc` (use a separate runtime directory for PAL). The background-events variable is for virtual-display tests only. Live input remains focus-gated. The included ROM-free `tests/power_pad_test.cpp` covers exhaustive serial/matrix combinations, CPU polling, API conflicts and save-state migration.

### Desktop redesign regression

Use a new isolated runtime directory: `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-desktop-test SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --desktop-ui-test`. This verifies all 77 previous menu commands, keyboard navigation, preference persistence, hardware selection and both controller ports. Existing specialist UI tests remain available. `CIPHERNES_UI_PREVIEW_SCREEN=controller CIPHERNES_UI_PREVIEW_SIZE=1100x760 CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-preview SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --ui-preview controller.png` writes an actual rendered framebuffer capture before SDL presents the frame. Preview modes include `idle`, `controller`, `preferences`, the six `preferences-*` categories, `shortcuts`, `tools`, `tas`, `cheats`, `genie`, `info` and the six `nsf-*` views (NSF file required). The PNG excludes OS title-bar decorations.

### Arcade frontend verification

No SDL2 or GTK development headers are required by the runtime-loaded frontend. Run `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-arcade-test SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --arcade-ui-test` with a fresh isolated runtime. This creates synthetic fixtures internally. Optionally set `CIPHERNES_ARCADE_TEST_ROM=/absolute/path/to/owned-vs.nes` for an additional 600-frame original-ROM trial, with private raw captures in the runtime directory. `CIPHERNES_UI_PREVIEW_SCREEN=arcade-settings` renders the panel when a recognized cabinet ROM is loaded. 
