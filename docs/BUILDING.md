# Building and running CipherNES

[Documentation index](README.md) · [User guide](USER_GUIDE.md)

## Run a published binary

Download the [Linux x86-64 release](https://github.com/HodgkinsStudios/CipherNES/releases/latest) and its `SHA256SUMS.txt`. To verify a downloaded archive, run `sha256sum CipherNES-v1.2.3-linux-x86_64.zip` (substitute the actual downloaded version) and compare the result with the corresponding checksum. Extract the verified archive, enter its directory and run `./run_ciphernes.sh`. No compiler is required. On Ubuntu 24.04 install `libsdl2-2.0-0`, `zlib1g` and optionally `libgtk-3-0t64` for the native chooser. For older distributions with incompatible system libraries, build locally.

## Build from source

The Linux frontend compiles the native source from `CipherNES_Core/`. The core interface is declared in `CipherNES_Core/ciphernes_core.h`; build scripts link the native implementation into the executable. Compiler switches target a C++17-compatible toolchain (the GTK chooser uses std::filesystem).

### Linux / Ubuntu

Install dependencies and build from the source root:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g-dev libgtk-3-0t64
CIPHERNES_LTO=0 CIPHERNES_JOBS=4 ./build_ubuntu.sh
./build/ubuntu/bin/CipherNES
```

The command targets Ubuntu 24.04; older distributions may use `libgtk-3-0` instead of `libgtk-3-0t64`. GTK3 is dynamically loaded for the native desktop chooser; `zenity` or `kdialog` is a fallback. `./run_ciphernes.sh` launches an existing build. The Linux executable uses host SDL2/zlib runtime libraries.

Code::Blocks users can open `CipherNES_Ubuntu.cbp` and build Release. Its output is `build/codeblocks/CipherNES`. The shell build enables LTO by default; set `CIPHERNES_LTO=0` for faster local builds.

## Per-user data paths

| Platform | Default directory |
| --- | --- |
| Linux | `~/.local/share/HodgkinsStudios/CipherNES/` |

Linux defaults to the fixed `~/.local/share` directory. `CIPHERNES_RUNTIME_DIR` can redirect the runtime root for **isolated tests**. The application creates save, state, screenshot, recording, TAS, cheat, config, BIOS and log subfolders.

For FDS, place an owner-supplied, legally obtained **8192-byte** `disksys.rom` in the per-user `bios/` subdirectory. Do not bundle firmware with executable or source artifacts. Game Genie boot requires a user-imported verified iNES image; File → Import Game Genie ROM installs `GG/GameGenie.nes`. See [firmware hashes](GAME_GENIE_FIRMWARE.csv).

## Regression tests

Run `CIPHERNES_JOBS=4 bash tests/build_all_regressions.sh` for all 60 ROM-free hardware/runtime tests. Each executable runs in a fresh working directory. Run `bash tests/build_zapper_test.sh` for the focused Zapper regression. These use a non-LTO build. See [accuracy](ACCURACY.md) for exact-hash external test-ROM evidence and [diagnostic harnesses](../tests/accuracy/README.md) for reproduction.

## Release automation

The `.github/workflows/release-v1.2.3.yml` workflow is prepared for manual dispatch on main only, after explicit publication authorization. It validates the version and documentation, runs the ROM-free regressions, builds and packages the selected commit on Ubuntu 24.04 x86-64, and publishes Linux and source ZIPs with SHA-256 checksums. An explicit confirmation input is required; existing releases or tags are not overwritten. External ROM fixtures are not bundled or executed by public CI. No remote workflow was run during local preparation. See [CP058 release verification](CP058_REPORT.md) for the final candidate checks. Local builds are not a substitute for the Ubuntu 24.04 CI package.

## Source hygiene

Keep compiler output (`build/`, `dist/`, `obj/`, executables and libraries), ROMs, BIOS images and generated test results outside the source archive. ROM-independent hardware unit tests in `tests/` remain available for focused development.

## Optional frontend testing

Power Pad frontend regression (requires SDL 2.0.14+ virtual joystick support): `CIPHERNES_RUNTIME_DIR=/tmp/ciphernes-mat-test SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 SDL_AUDIODRIVER=dummy xvfb-run -a build/ubuntu/bin/CipherNES --power-pad-test synthetic-controller-fixture.nes --region=ntsc` (use a separate runtime directory for PAL). The background-events variable is for virtual-display tests only. Live input remains focus-gated. The included ROM-free `tests/power_pad_test.cpp` covers exhaustive serial/matrix combinations, CPU polling, API conflicts and save-state migration.
