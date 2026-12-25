<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />Hardware-focused C++17 core · SDL2 desktop frontend · Reproducible verification</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Source version v0.3.8" src="https://img.shields.io/badge/version-v0.3.8-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/ACCURACY.md"><img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.3.7"><strong>Download v0.3.7 pre-release</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="docs/CHANGELOG.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

CipherNES is an independent NES and Famicom emulator for Linux, designed around accurate hardware behavior, reproducible testing and broad cartridge compatibility. It combines a C++17 emulation core with an SDL2 desktop frontend.

| AccuracyCoin (NTSC) | ROM-free regressions | Startup compatibility |
| :---: | :---: | :---: |
| **147 / 147** | **122 / 122** in scope | **99.50%** excluding confirmed bad dumps |

Current source: **v0.3.8 (STARTUP104)**. Latest downloadable pre-release: **v0.3.7**.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC NES/Famicom; experimental PAL and Dendy | Keyboard/gamepad remapping and fullscreen modes |
| Broad mapper support; iNES, NES 2.0 and supported UNIF | ZIP loading, battery saves, save states, rewind and TAS |
| Famicom Disk System with owner-supplied BIOS | Zapper, Power Pad, Family Trainer, Family BASIC and Data Recorder |
| Vs. arcade boards and paired DualSystem | Cabinet coins, service/DIP settings and four-port input |
| NTSC NSF, NSF2, NSFe and legacy expansion audio | Music scopes, mixing, WAV/stem export, screenshots and AVI |
| Exact-hash compatibility profiles | Optional Game Genie firmware and codes |

The desktop interface includes unified preferences and Light, Dark and System appearance modes.

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="480" alt="Historical AccuracyCoin reference showing 147 of 147 tests passed" /></p>

| Diagnostic collection | Pass | Fail | Unverified | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 240 | 5 | 47 | 292 |
| PAL | 15 | 1 | 0 | 16 |
| FDS | 2 | 0 | 0 | 2 |
| **Total** | **257** | **6** | **47** | **310** |

CP185 verified all 147 AccuracyCoin result bytes. The image above is a historical reference; a subsequent PPU timing correction changes the final framebuffer. The broader diagnostic register is cumulative and is not a universal accuracy score.

[Accuracy results and reproduction instructions](docs/ACCURACY.md) · [Core architecture](docs/ARCHITECTURE.md)

## Compatibility

| Startup status | ROMs |
|---|---:|
| Passed | 10,099 |
| Graphics failure | 5 |
| Inconclusive | 28 |
| Hardware incompatible | 18 |
| Confirmed bad ROM | 633 |
| Load failure / boot failure / crash / timeout | 0 |
| **Total** | **10,783** |

- **93.66%** across all original ROM images (10,099 / 10,783).
- **99.50%** excluding independently confirmed defective originals (10,099 / 10,150).
- **32 active unresolved cases**, plus one deferred kiosk case.

A pass means reaching a recognizable title, menu or equivalent startup milestone, not completing a game. Each original SHA-256 is unique; five non-ROM extras are excluded. The v1.3.1 resweep covered all 1,158 previously non-passing originals; earlier passing results are carried forward rather than freshly retested.

### Optional compatibility mode

Compatibility Mode is disabled by default. Sixteen exact ROM images have opt-in workarounds, listed under Settings → Preferences → Advanced. These do not modify the original ROM bytes or change strict hardware-incompatible verdicts.

[Complete compatibility register](docs/COMPATIBILITY.md) · [Remaining cases](docs/REMAINING_STARTUP.md) · [Hardware-incompatible evidence](docs/HARDWARE_INCOMPATIBLE.csv) · [Detailed startup evidence and history](docs/STARTUP_EVIDENCE_INDEX.md)

## Getting started

### Download

Download the Linux x86-64 archive and checksum from [GitHub Releases](https://github.com/HodgkinsStudios/CipherNES/releases). Extract the archive, install the runtime dependencies and run the launcher.

```bash
sudo apt install libsdl2-2.0-0 zlib1g libcairo2 libgtk-3-0t64
./run_ciphernes.sh
```

### Build from source

On Ubuntu 24.04, install the build prerequisites and run the build script:

```bash
sudo apt install build-essential zlib1g-dev
./build_ubuntu.sh
```

See the [build guide](docs/BUILDING.md) for complete prerequisites, Code::Blocks and test instructions. Older distributions may use a different GTK runtime package.

## Controls

| Action | Default |
|---|---|
| Display mode cycle | Esc |
| Save / load / next state slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R / T |
| Configure input | Settings → Controller configuration |

Runtime data is stored under `~/.local/share/HodgkinsStudios/CipherNES/`. See the [user guide](docs/USER_GUIDE.md) for configuration, peripherals and recording options.

## Known limitations

- PAL and Dendy timing remain experimental. Physical audio, controllers, high-DPI and electrical timing are not fully verified.
- Vs. Namco 126/127 protection responses remain partial. Raid on Bungeling Bay is synthetic-tested only; other DualSystem behavior has been verified on five original pairs.
- FFE converted-ROM play mode is substantially implemented. Magic Card 4M lacks independently verified original-game evidence. Copier BIOS, disk/upload interfaces and FDS cartridge conversion hardware are not fully emulated.
- Save-state format 28 records hardware configuration; older states may be incompatible when the identified board changes. Back up saves and states before upgrading. Paired states use a separate format.
- Commercial compatibility is startup-based, not full-game playability. No commercial ROMs or firmware are included.

## Documentation

| Getting started | Technical reference |
|---|---|
| [User guide](docs/USER_GUIDE.md) | [Core architecture](docs/ARCHITECTURE.md) |
| [Build and installation](docs/BUILDING.md) | [Accuracy and diagnostics](docs/ACCURACY.md) |
| [Game Genie](docs/GAME_GENIE.md) | [Compatibility](docs/COMPATIBILITY.md) |
| [Release notes](docs/CHANGELOG.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |

[Full documentation index](docs/README.md)

## Reporting issues

Please include the CipherNES version, Linux distribution, timing region, ROM SHA-256, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

CipherNES benefits from independent test suites, reference implementations and the NES hardware documentation community.

| Project | Contribution |
| :--- | :--- |
| [AccuracyCoin](https://github.com/100thCoin/AccuracyCoin) & [TriCNES](https://github.com/100thCoin/TriCNES) — Chris “100th_Coin” Siebert | Independent hardware-accuracy testing and reference behavior for challenging PPU, APU and DMA timing. |
| [AprNes](https://github.com/erspicu/AprNes) — erspicu | Additional behavioral reference for difficult DMC and DMA edge cases. |
| [NESdev](https://www.nesdev.org/wiki/Nesdev_Wiki) — NESdev community | Extensive hardware documentation covering the NES CPU, PPU, cartridge mappers, Famicom Disk System and more. |

Special thanks also go to the authors of independent NES test ROMs and the wider NES emulation and preservation community for sharing their knowledge and research.

For full attribution and licensing information, see [Third-Party Notices](THIRD_PARTY_NOTICES.md).

## License

CipherNES is distributed under the [MIT License](LICENSE). Copyright © 2026 Jacob Hodgkins (HodgkinsStudios). See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, Game Genie firmware, BIOS images or compiled executables are included in the source distribution.

Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.
