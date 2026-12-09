<p align="center">
  <img src="assets/brand/ciphernes.png" width="160" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>Hardware-focused NES and Famicom emulation for Linux.</strong><br />An independent project by HodgkinsStudios.</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/tag/v1.2.2.1"><img alt="Release v1.2.2.1" src="https://img.shields.io/badge/release-v1.2.2.1-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/ACCURACY.md"><img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/latest"><strong>Download</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="docs/CHANGELOG.md">Release notes</a>
</p>

## Overview

CipherNES combines a native C++17 emulation core with an SDL2 desktop frontend. It models CPU, PPU, APU, DMA, bus and cartridge behavior, with an emphasis on reproducible hardware tests and compatibility across original cartridge images and board variants.

| AccuracyCoin (NTSC) | Primary startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **147 / 147** | **93.29%** | **60 / 60** |
| Exact reference framebuffer | 5,460 of 5,853 ROM candidates | Release baseline |

These are different measurements, not a claim of complete hardware accuracy or full gameplay compatibility.

## Getting started

**Download [CipherNES v1.2.2.1 for Linux x86-64](https://github.com/HodgkinsStudios/CipherNES/releases/download/v1.2.2.1/CipherNES-v1.2.2.1-linux-x86_64.zip)**, extract the archive, open a terminal in its directory and run:

```bash
./run_ciphernes.sh
```

On Ubuntu 24.04, install the required runtime and optional native chooser if needed:

```bash
sudo apt install libsdl2-2.0-0 zlib1g libgtk-3-0t64
```

Older distributions may use `libgtk-3-0` instead; if the binary requires newer system libraries, [build from source](docs/BUILDING.md). Open a legally obtained game with **File → Load ROM**, or music with **File → Load NSF**. No game ROMs, BIOS or firmware are bundled.

<details>
<summary>Build from source on Ubuntu</summary>

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g-dev libgtk-3-0t64
git clone https://github.com/HodgkinsStudios/CipherNES.git
cd CipherNES
./build_ubuntu.sh
./run_ciphernes.sh
```

See the [build guide](docs/BUILDING.md) for Code::Blocks, LTO options, runtime requirements, package verification and tests.

</details>

## Features

| Hardware emulation | Desktop and tools |
| :--- | :--- |
| NTSC; experimental manual PAL and Dendy timing | Keyboard/gamepad input, hot-plugging and configurable bindings |
| iNES, NES 2.0, supported UNIF, ZIP and Famicom Disk System images | Aspect-preserving or stretched fullscreen, windowed mode |
| Cartridge mappers, board variants and battery-backed RAM | Five save-state slots, rewind, fast-forward and TAS input recording |
| Partial VS System arcade hardware | Mouse-controlled Zapper, Power Pad, Family Trainer, Family BASIC keyboard and cassette tools |
| NTSC NSF v1, NSF2, NSFe and six legacy expansion audio adapters | Screenshots, AVI recording, Game Genie codes and optional original firmware boot |

FDS and Game Genie firmware boot require user-supplied verified firmware. Vaus is supported through the core API, not the desktop input menu. Mapper and peripheral coverage is scoped; see [architecture](docs/ARCHITECTURE.md) and [known limitations](#known-limitations).

## What's new in v1.2.2.1

- 148 additional recorded startup passes since v1.2.2, including verified board corrections and extended retesting.
- MMC3/MMC6, Action 53, oversized BNROM, SS88006 and NROM memory geometry or banking corrections; T9552 address scrambling.
- Scoped Waixing-F (mapper 198), VS Namco 108 (mapper 206), RGB PPU and serial Zapper behavior.
- Experimental Dendy timing and corrected deterministic MMC3 CHR-RAM initialization.
- Exact AccuracyCoin reference and all 60 ROM-free regressions retained.

[Full release notes](docs/CHANGELOG.md#v1221) · [Verification history](docs/VERIFICATION_HISTORY.md)

## Accuracy

### AccuracyCoin — 147 / 147

<p align="center">
  <img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="AccuracyCoin final test screen: 147 of 147 tests passed" />
</p>
<p align="center"><em>Original v1.1 reference capture, December 3, 2026; v1.2.2.1 reproduces the exact final native framebuffer.</em></p>

The extended NTSC-focused diagnostic register contains 292 files: 227 PASS, 9 FAIL, 1 LOAD_FAIL and 55 UNVERIFIED. Separate PAL and FDS results are documented. These cumulative verdicts are not a fresh full diagnostic sweep. AccuracyCoin is one file in this register.

[Accuracy register and reproduction notes](docs/ACCURACY.md) · [Diagnostic harnesses](tests/accuracy/README.md)

## Compatibility

| Primary startup result | Count | Share |
| :--- | ---: | ---: |
| **PASS** | **5,460** | **93.29%** |
| GRAPHICS_FAIL | 50 | 0.85% |
| LOAD_FAIL | 18 | 0.31% |
| INCONCLUSIVE | 325 | 5.55% |
| BOOT_FAIL / CRASH / TIMEOUT | 0 | 0.00% |
| **Total** | **5,853** | **100.00%** |

The register preserves 10,783 exact SHA-256 ROM identities, including 4,930 separately counted bad-dump or overdump-labeled images. A PASS means a recognizable title, menu or equivalent startup milestone, **not full gameplay**. Results combine historical screening and targeted retests through CP025. Labels are not proof of corruption; inconclusive entries are not confirmed failures.

The MMC3 archive has 1,365/1,406 (97.08%) recorded startup passes. There are 393 unresolved primary entries overall. To find a specific image, calculate `sha256sum your-rom.nes` and search the [complete register](docs/COMPATIBILITY.md) (use the raw view for the large table).

[Unresolved ROMs](docs/PROBLEM_ROMS.md) · [Excluded dump-label index](docs/DUMP_QUALITY.md)

## NSF music player

<p align="center">
  <img src="assets/screenshots/nsf-mixer.png" width="512" alt="CipherNES NSF Mix and Analysis interface" />
</p>

The six-tab player includes track selection, custom clock and PLAY timing, creative stereo mixing, scopes, WAV recording and offline batch/stem export. NTSC NSF v1, NSF2, NSFe and legacy expansion audio are implemented with focused synthetic coverage; PAL NSF and exhaustive analog or music-file validation remain outstanding.

[Player controls and screenshots](docs/USER_GUIDE.md#nsf-music-player)

## Controls

| Action | Default |
| :--- | :--- |
| Display mode cycle | Esc |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R / T |
| Configure keyboard or controller | Configure → Controller Input |

User data is stored under `~/.local/share/HodgkinsStudios/CipherNES/`. See the [user guide](docs/USER_GUIDE.md) for peripherals, recordings and all controls.

## Known limitations

- PAL and Dendy timing are experimental and manually selected. Physical Dendy accuracy is not certified.
- VS arcade support is partial; complete cabinet input, protection and gameplay remain unverified. Waixing-F support is scoped, and one Tenchi variant still shows post-Start corruption.
- External test failures, analog video/audio, peripheral calibration and full-game compatibility remain under investigation.
- Back up saves and states before upgrading. Game-state format 23 records region; cross-region loads are rejected. Corrected mapper identities can reject older states, and actual legacy-file migration is not certified.

## Documentation

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core architecture and mappers](docs/ARCHITECTURE.md) |
| [Build and installation](docs/BUILDING.md) | [Accuracy and diagnostics](docs/ACCURACY.md) |
| [Game Genie firmware boot](docs/GAME_GENIE.md) | [Compatibility register](docs/COMPATIBILITY.md) |
| [Release notes](docs/CHANGELOG.md) | [Verification history](docs/VERIFICATION_HISTORY.md) |

See the [documentation index](docs/README.md) for peripheral acceptance, dump quality, detailed evidence and troubleshooting. Source is separated into `CipherNES_Core/` (hardware and native API), `CipherNES_Ubuntu/` (SDL2 frontend), and `tests/` (regression harnesses).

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
