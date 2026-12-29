<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />C++17 / SDL2</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Source version v0.4.1" src="https://img.shields.io/badge/version-v0.4.1-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/ACCURACY.md"><img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.0"><strong>Download v0.4.0 pre-release</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/UI_GUIDE.md">UI guide</a> ·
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
| **147 / 147** | **176 / 176** in scope | **93.93%** of evaluated images |

Source on main: **v0.4.1**. Latest downloadable pre-release: **v0.4.0**. No v0.4.1 release package has been published.

The v0.4 series introduces the redesigned desktop workspace and accuracy-preserving performance improvements. The optional profile-guided build reduced median CPU time by 10.9–26.8% on twelve measured workloads relative to the ordinary v0.4 development build. Native-speed forward and rewind diagnostics presented all 7,680 measured frames at approximately the original console cadence. See [performance and qualification](docs/PERFORMANCE_PERF005.md) for the test scope, exact results and hardware limitations.

The v0.4.1 source adds ordinary cartridge mapper and board support, FDS disk-layout fixes, exact archival compatibility profiles and bounded specialized hardware startup paths. See [changes and limitations](docs/CHANGELOG.md).

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC NES/Famicom; experimental PAL and Dendy | Keyboard/gamepad remapping and fullscreen modes |
| Broad mapper support; iNES, NES 2.0 and supported UNIF | ZIP loading, battery saves, save states, rewind and TAS |
| Famicom Disk System (user-supplied BIOS) | Zapper, Power Pad, Family Trainer, Family BASIC, Data Recorder, Vaus, Miracle Piano, Party Tap, SNES controllers and supported mice |
| Vs. arcade boards and paired DualSystem | Cabinet coins, service/DIP settings and four-port input |
| NTSC NSF, NSF2, NSFe and legacy expansion audio | Audio visualization, mixing, WAV/stem export, screenshots and AVI recording |
| Exact-hash compatibility profiles | Optional Game Genie firmware and codes |

### Desktop workspace

- **Direct sidebar navigation:** Home, Game Library, NSF Library, System, Speed, Save States, capture, Audio, input, Cheats, Data Recorder, TAS, Arcade, Performance and Preferences. Fullscreen controls suspend and resume the current game without unloading it.
- **Local libraries:** exact-image indexing, covers/cartridge/title/screenshot artwork, favourites, persistent grid/list filters, recent history and presentation profiles. [Artwork ZIP packs](docs/ARTWORK_PACK_FORMAT.md) support batch import and validation.
- **Session tools:** thumbnail save manager, optional clean-close recovery, configurable rewind, frame stepping, raw/displayed screenshots, input diagnostics and host performance monitoring.
- **Unified input and appearance:** select **Input Configuration → Controllers** or **Expansion** for device-specific mapping. Dark, light, system and high-contrast appearances follow the shared [Cipher design system](docs/CIPHER_DESIGN_SYSTEM.md).

Explore the [UI guide](docs/UI_GUIDE.md), [desktop qualification](docs/UI_OVERHAUL_PROGRESS.md) and [extended input guide](docs/EXTENDED_INPUT.md).

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="480" alt="Historical AccuracyCoin reference showing 147 of 147 tests passed" /></p>

| Diagnostic collection | Pass | Fail | Unverified | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 240 | 5 | 47 | 292 |
| PAL | 15 | 1 | 0 | 16 |
| FDS | 2 | 0 | 0 | 2 |
| **Total** | **257** | **6** | **47** | **310** |

All 147 scored AccuracyCoin tests passed in strict mode and enabled-but-unlisted Compatibility Mode, with matching reference RAM and framebuffer hashes. The v0.4.1 build passed 176 configured ROM-free native regressions; seven fixture-dependent or separately scoped tests are excluded. Fresh v0.4.1 workspace, desktop, arcade and device UI checks also passed with synthetic fixtures; see [current qualification](docs/V041_QUALIFICATION.md). The table above is a historical external test-ROM register, not a fresh complete sweep. The screenshot is from an earlier verified build. See [accuracy and diagnostics](docs/ACCURACY.md) for the precise scope.

The table covers 310 diagnostic file entries (307 unique SHA-256 hashes), not individual hardware tests. The [accuracy documentation](docs/ACCURACY.md) lists the test ROMs used, their SHA-256 hashes, individual results, supporting evidence and reproduction procedures.

[Primary test ROM register](docs/ACCURACY.md#full-primary-test-rom-register) · [NTSC results (CSV)](docs/TEST_ROM_RESULTS.csv) · [Core architecture](docs/ARCHITECTURE.md)

## Compatibility

The v0.4.1 source qualifies 528 of 665 tested follow-up cases: 384 additional strict startup passes, 8 proven defective originals and 136 documented hardware-dependent programs. 137 remain open; seven untested originals remain UNVERIFIED. The existing v0.4.0 pre-release and its initial sweep remain historical.

The compatibility register contains **15,903 unique ROM images**, of which 15,896 have a startup/classification verdict and 7 remain UNVERIFIED. The collection is not exhaustive; additional games, revisions, regional releases, translations and homebrew may remain untested.

| Status | ROMs | Share of inventory |
| --- | --- | --- |
| PASS | 14,931 | 93.89% |
| GRAPHICS_FAIL | 12 | 0.08% |
| LOAD_FAIL | 7 | 0.04% |
| BAD_ROM | 641 | 4.03% |
| INCONCLUSIVE | 151 | 0.95% |
| HARDWARE_INCOMPATIBLE | 154 | 0.97% |
| UNVERIFIED | 7 | 0.04% |
| **Total** | **15,903** | **100.00%** |

- **93.66%** across the previously evaluated collection (10,099 / 10,783).
- **99.50%** excluding the 633 confirmed bad ROMs from that evaluated collection (10,099 / 10,150).
- **93.89%** of the full inventory has a recorded startup pass (14,931 / 15,903).
- **93.93%** of evaluated identities pass (14,931 / 15,896), or **97.88%** excluding proven defective originals (14,931 / 15,255).
- **170 unresolved evaluated identities** (33 historical, 137 newly tested).
- 1,520 alternate filenames match existing hashes and do not increase the unique-image count.

A pass indicates a title screen, menu or independently corroborated startup equivalent, including intentional audio-only and diagnostic programs. These results do not establish full-game playability. ROMs are counted by unique SHA-256 hash; non-ROM files are excluded. The December 29, 2026 sweep tested 5,113 of the 5,120 newly cataloged originals on the unchanged v0.4.0 release. It recorded 4,448 startup passes (86.99% of those tested): 3,855 through passive release execution, 561 through independently matched controller routes, 29 through corroborated normal FDS side changes, and three through keyboard routes. Of the 665 remaining tested cases, 371 are inconclusive, 262 were rejected by the loader, and 32 show material graphics failures. Seven oversized UNIF originals could not be transferred for testing and remain UNVERIFIED. The initial sweep preserved earlier verdicts; the subsequent follow-up qualified 528 of the 665 new problems. Controller and device routes establish a headless core milestone, not desktop or physical hardware validation. [Per-image observations](docs/INVENTORY_SWEEP_PROGRESS.csv) · [test method](docs/INVENTORY_SWEEP_METHOD.md).

[Unverified ROM queue](docs/ROM_UNVERIFIED.csv) · [Filename aliases](docs/ROM_FILENAME_ALIASES.csv)

### Optional compatibility mode

Compatibility Mode is disabled by default. Optional startup interpretations for 139 exact ROM hashes and byte lengths are listed under Preferences → Compatibility. ROM files and strict compatibility results remain unchanged. [All exact profiles](docs/COMPATIBILITY_PROFILES.csv). Twenty of these profiles cover separately selected VT02/VT03 or legacy Waixing video modes; incomplete hardware and peripheral support remain explicitly scoped.

[Complete compatibility register](docs/COMPATIBILITY.md) · [Remaining cases](docs/REMAINING_STARTUP.md) · [Hardware-incompatible evidence](docs/HARDWARE_INCOMPATIBLE.csv) · [Detailed startup evidence and history](docs/STARTUP_EVIDENCE_INDEX.md)

## Getting started

### Download

Download the existing v0.4.0 Linux x86-64 archive and checksum from [GitHub Releases](https://github.com/HodgkinsStudios/CipherNES/releases). Extract the archive, install the runtime dependencies and run the launcher.

```bash
sudo apt install libsdl2-2.0-0 zlib1g libcairo2 libgtk-3-0t64 libgdk-pixbuf-2.0-0 libwebp7 libarchive13t64 libxml2
./run_ciphernes.sh
```

### Build from source

On Ubuntu 24.04, install the build prerequisites and run the build script:

```bash
sudo apt install build-essential zlib1g-dev
./build_ubuntu.sh
```

See the [build guide](docs/BUILDING.md) for complete prerequisites, Code::Blocks, the optional GCC profile-guided build and test instructions. Older distributions may use a different GTK runtime package.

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
- Specialized hardware support is scoped: StudyBox empty-media, Fammy empty-intermediary, Q-Ta/VRC5, mapper400 TV-only, historical RAINBOW512 offline and selected VT02/VT03 titles. Authentic cassette, external Game Boy, hotel-console, PowerPak, network/font, LCD and other dependencies remain incomplete. [Hardware boundaries](docs/SPECIALIZED_HARDWARE_ROADMAP.md).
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
