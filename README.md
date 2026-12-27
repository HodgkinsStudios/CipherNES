<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />C++17 / SDL2</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Source version v0.3.8" src="https://img.shields.io/badge/version-v0.3.8-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/ACCURACY.md"><img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.3.8"><strong>Download v0.3.8 pre-release</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="docs/CHANGELOG.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

CipherNES is an NES and Famicom emulator for Linux written in C++17 with an SDL2 frontend.

**Platform support:** Linux x86-64.

| AccuracyCoin (NTSC) | ROM-free regressions | Startup compatibility |
| :---: | :---: | :---: |
| **147 / 147** | **136 / 136** in scope | **99.50%** excluding confirmed bad dumps |

Source version: **v0.3.8**. Pre-release: **v0.3.8**.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC NES/Famicom; experimental PAL and Dendy | Keyboard/gamepad remapping and fullscreen modes |
| Broad mapper support; iNES, NES 2.0 and supported UNIF | ZIP loading, battery saves, save states, rewind and TAS |
| Famicom Disk System (user-supplied BIOS) | Zapper, Power Pad, Family Trainer, Family BASIC, Data Recorder, Vaus, Miracle Piano, Party Tap, SNES controllers and supported mice |
| Vs. arcade boards and paired DualSystem | Cabinet coins, service/DIP settings and four-port input |
| NTSC NSF, NSF2, NSFe and legacy expansion audio | Audio visualization, mixing, WAV/stem export, screenshots and AVI recording |
| Exact-hash compatibility profiles | Optional Game Genie firmware and codes |

Light, dark and system themes are supported. [Extended input devices](docs/EXTENDED_INPUT.md) lists the distinct serial protocols, configurable host bindings and limitations. Select Settings → Extended input devices.

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="480" alt="Historical AccuracyCoin reference showing 147 of 147 tests passed" /></p>

| Diagnostic collection | Pass | Fail | Unverified | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 240 | 5 | 47 | 292 |
| PAL | 15 | 1 | 0 | 16 |
| FDS | 2 | 0 | 0 | 2 |
| **Total** | **257** | **6** | **47** | **310** |

All 147 scored AccuracyCoin tests passed in both strict mode and enabled-but-unlisted Compatibility Mode. The clean release-source run passed all 136 configured ROM-free native regressions, including five extended input suites and the host monitor. See [extended input qualification](docs/EXTENDED_INPUT_QUALIFICATION.md). The diagnostic table below is a historical register rather than the newer scoped audit. The screenshot shows an earlier verified build, before a subsequent PPU timing correction. The diagnostic table contains cumulative results from multiple test runs.

The table covers 310 diagnostic file entries (307 unique SHA-256 hashes), not individual hardware tests. The [accuracy documentation](docs/ACCURACY.md) lists the test ROMs used, their SHA-256 hashes, individual results, supporting evidence and reproduction procedures.

[Primary test ROM register](docs/ACCURACY.md#full-primary-test-rom-register) · [NTSC results (CSV)](docs/TEST_ROM_RESULTS.csv) · [Core architecture](docs/ARCHITECTURE.md)

## Compatibility

Compatibility testing covers 10,783 unique ROM images. The collection is not exhaustive; additional games, revisions, regional releases, translations and homebrew may remain untested. All percentages refer to this collection only.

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
- **99.50%** excluding confirmed bad ROMs (10,099 / 10,150).
- **29 active cold-start cases** (three have verified normal soft-reset routes), plus four deferred accessory/kiosk titles.

A pass indicates that a ROM reaches its title screen, menu or equivalent. These results do not establish full-game playability. ROMs are counted by unique SHA-256 hash; non-ROM files are excluded. Results are cumulative. See the compatibility documentation for test methodology and verification history.

### Optional compatibility mode

Compatibility Mode is disabled by default. Optional fixes for 16 specific ROM hashes are listed under Settings → Preferences → Advanced. ROM files and strict compatibility results remain unchanged.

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

See the [user guide](docs/USER_GUIDE.md) for configuration, save file locations, peripherals and recording options.

## Known limitations

- PAL and Dendy timing remain experimental. Physical audio, controllers, high-DPI and electrical timing are not fully verified.
- Vs. Namco 126/127 protection responses remain partial. Raid on Bungeling Bay has been tested only with synthetic tests; other DualSystem behavior has been verified on five original pairs.
- FFE converted-ROM support is incomplete. Magic Card 4M has not been verified with original games. Copier BIOS, disk/upload interfaces and FDS cartridge conversion hardware are not fully emulated.
- Core API 25. Save-state format 32 wraps the normal v28–31 state only when extended peripherals are connected; older states may be incompatible when the identified board changes. Back up saves and states before upgrading. Paired states use a separate format.
- Physical peripheral acceptance and original Miracle Piano instrument sample fidelity are not established. The internal piano monitor is generic; the separate UM6578 SoC input controller is unsupported.
- Startup compatibility does not guarantee full-game playability.

## Documentation

| Getting started | Technical reference |
|---|---|
| [User guide](docs/USER_GUIDE.md) | [Core architecture](docs/ARCHITECTURE.md) |
| [Extended input devices](docs/EXTENDED_INPUT.md) | [Peripheral verification](docs/EXTENDED_INPUT_QUALIFICATION.md) |
| [Build and installation](docs/BUILDING.md) | [Accuracy and diagnostics](docs/ACCURACY.md) |
| [Game Genie](docs/GAME_GENIE.md) | [Compatibility](docs/COMPATIBILITY.md) |
| [Release notes](docs/CHANGELOG.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |

[Full documentation index](docs/README.md)

## Reporting issues

Please include the CipherNES version, Linux distribution, timing region, ROM SHA-256, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

Thanks to the following projects and contributors:

| Project | Contribution |
| :--- | :--- |
| [AccuracyCoin](https://github.com/100thCoin/AccuracyCoin) & [TriCNES](https://github.com/100thCoin/TriCNES) — Chris “100th_Coin” Siebert | Hardware tests and PPU, APU and DMA timing references. |
| [AprNes](https://github.com/erspicu/AprNes) — erspicu | DMC and DMA behavior reference. |
| [NESdev](https://www.nesdev.org/wiki/Nesdev_Wiki) — NESdev community | NES hardware and cartridge documentation. |

Thanks also to the NES test ROM authors and preservation community.

For full attribution and licensing information, see [Third-Party Notices](THIRD_PARTY_NOTICES.md).

## License

CipherNES is distributed under the [MIT License](LICENSE). Copyright © 2026 Jacob Hodgkins (HodgkinsStudios). See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, Game Genie firmware, BIOS images or compiled executables are included in the source distribution.

Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.
