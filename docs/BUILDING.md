# Building and running CipherNES

The Linux frontend compiles the native source from `CipherNES_Core/`. The core interface is declared in `CipherNES_Core/ciphernes_core.h`; build scripts link the native implementation into the executable. Compiler switches target a C++17-compatible toolchain (the GTK chooser uses std::filesystem).

## Linux / Ubuntu

Install dependencies and build from the source root:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g libgtk-3-0
CIPHERNES_LTO=0 CIPHERNES_JOBS=4 ./build_ubuntu.sh
./build/ubuntu/bin/CipherNES
```

GTK3 is dynamically loaded for the native desktop chooser; `zenity` or `kdialog` is a fallback. `./run_ciphernes.sh` launches an existing build. The Linux executable uses host SDL2/zlib runtime libraries.


Code::Blocks users can open `CipherNES_Ubuntu.cbp` and build Release. Its output is `build/codeblocks/CipherNES`. The shell build enables LTO by default; set `CIPHERNES_LTO=0` for faster local builds.

## Per-user data paths

| Platform | Default directory |
| --- | --- |
| Linux | `~/.local/share/HodgkinsStudios/CipherNES/` |

Linux defaults to the fixed `~/.local/share` directory. `CIPHERNES_RUNTIME_DIR` can redirect the runtime root for **isolated tests**. The application creates save, state, screenshot, recording, TAS, cheat, config, BIOS and log subfolders.

For FDS, place an owner-supplied, legally obtained **8192-byte** `disksys.rom` in the per-user `bios/` subdirectory. Do not bundle firmware with executable or source artifacts.

## Regression tests

Run `CIPHERNES_JOBS=4 bash tests/build_all_regressions.sh` for all 32 ROM-free hardware/runtime tests. Each executable runs in a fresh working directory. Run `bash tests/build_zapper_test.sh` for the focused Zapper regression. These use a non-LTO build. See [accuracy](ACCURACY.md) for exact-hash external test-ROM evidence and [diagnostic harnesses](../tests/accuracy/README.md) for reproduction.

Precompiled Linux release archives include `CipherNES` and a launcher. The manually dispatched `.github/workflows/release-v1.2.yml` workflow targets Ubuntu 24.04 x86-64, runs ROM-free regressions, builds and packages the selected main commit, and publishes only when explicitly dispatched; local builds are recommended for older distributions or incompatible libraries. No compiler is required for the binary archive. Install SDL2 and optional GTK3 runtime dependencies, extract, and run `./CipherNES` (or the included launcher).

## Source hygiene

Keep compiler output (`build/`, `dist/`, `obj/`, executables and libraries), ROMs, BIOS images and generated test results outside the source archive. ROM-independent hardware unit tests in `tests/` remain available for focused development.
