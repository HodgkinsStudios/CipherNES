<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Published version v1.2.3" src="https://img.shields.io/badge/version-v1.2.3-2563eb?style=flat-square" /></a>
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
  <a href="docs/CHANGELOG.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## At a glance

CipherNES combines a native C++17 emulation core with an SDL2 desktop frontend. It models CPU, PPU, APU, DMA, bus and cartridge behavior, with an emphasis on reproducible hardware tests and compatibility across original cartridge images and board variants.

| AccuracyCoin (NTSC) | All-ROM startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **147 / 147** | **88.07%** | **60 / 60** |
| Exact reference framebuffer (CP058) | 9,497 of 10,783 original ROMs | Fresh CP058 verification |

**Published release:** [v1.2.3](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v1.2.3) · Verification checkpoint CP058.

The headline compatibility figure includes every registered original, including bad dumps and overdumps. Startup compatibility, diagnostic accuracy and full-game playability are distinct measures.

## Compatibility

| Status | ROMs | Share |
|---|---:|---:|
| PASS | 9,497 | 88.07% |
| GRAPHICS_FAIL | 128 | 1.19% |
| LOAD_FAIL | 200 | 1.85% |
| BAD_ROM | 69 | 0.64% |
| INCONCLUSIVE | 889 | 8.24% |
| BOOT_FAIL | 0 | 0.00% |
| CRASH | 0 | 0.00% |
| TIMEOUT | 0 | 0.00% |
| **Total** | **10,783** | **100.00%** |

All 10,783 exact SHA-256 ROM identities count, including bad dumps and overdumps. A PASS means a recognizable title, menu or equivalent startup milestone, **not full gameplay**. The release register incorporates CP057: all 1,083 former inconclusive originals were executed, with 194 newly verified passes across CP056–CP057. The remaining 889 are not necessarily broken; some require longer execution, different inputs or further review. `BAD_ROM` is reserved for strongly evidenced original-file corruption, not filename labels. The secondary unflagged-only subset is 5,507/5,853 (94.09%). Five non-ROM extras are separately inventoried.

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | BAD_ROM | INCONCLUSIVE | PASS share |
|---|---:|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,507 | 42 | 17 | 0 | 287 | 94.09% |
| Bad dump only | 2,579 | 1,756 | 78 | 181 | 69 | 495 | 68.09% |
| Overdump only | 2,297 | 2,193 | 7 | 2 | 0 | 95 | 95.47% |
| Both labels | 54 | 41 | 1 | 0 | 0 | 12 | 75.93% |
| **All ROMs** | 10,783 | 9,497 | 128 | 200 | 69 | 889 | 88.07% |

There are **1,217 unresolved ROMs** and **69 confirmed BAD_ROM files** (1,286 non-PASS total). Of the unresolved entries, 328 are confirmed startup/load or graphics failures and 889 are inconclusive. All remain in the denominator. The full MMC3 archive has 2,295/2,601 (88.24%) passing. To find a specific image, calculate `sha256sum your-rom.nes` and search the [complete register](docs/COMPATIBILITY.md) (use raw view) or [unified CSV](docs/ROM_STATUS.csv).

[All unresolved ROMs](docs/PROBLEM_ROMS.md) · [Dump-label index](docs/DUMP_QUALITY.md)

<details>
<summary>Historical compatibility investigations</summary>

See [CP057 sweep](docs/CP057_REPORT.md), [CP056 sweep](docs/CP056_REPORT.md), [CP055 inconclusive retests](docs/CP055_REPORT.md), [CP054 paired inconclusive retests](docs/CP054_REPORT.md), [CP053 paired inconclusive retests](docs/CP053_REPORT.md), [CP052 paired inconclusive retests](docs/CP052_REPORT.md), [CP051 paired inconclusive retests](docs/CP051_REPORT.md), [CP050 interior-deletion and FDS audit](docs/CP050_REPORT.md), [CP049 FDS and integrity audit](docs/CP049_REPORT.md), [CP048 PRG/header-variant audit](docs/CP048_REPORT.md), [CP047 aligned-CHR audit](docs/CP047_REPORT.md), [CP046 trainer-tail audit](docs/CP046_REPORT.md) and [CP045 exact-hash integrity audit](docs/CP045_REPORT.md).

</details>

## Install and play

**Download the [latest published CipherNES release for Linux x86-64](https://github.com/HodgkinsStudios/CipherNES/releases/latest)**, or build the v1.2.3 source locally. Extract the binary archive, open a terminal in its directory and run:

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

## Emulator features

| Hardware emulation | Desktop and tools |
| :--- | :--- |
| NTSC; experimental manual PAL and Dendy timing | Keyboard/gamepad input, hot-plugging and configurable bindings |
| iNES, NES 2.0, supported UNIF, ZIP and Famicom Disk System images | Aspect-preserving or stretched fullscreen, windowed mode |
| Cartridge mappers, board variants and battery-backed RAM | Five save-state slots, rewind, fast-forward and TAS input recording |
| Partial VS System arcade hardware | Mouse-controlled Zapper, Power Pad, Family Trainer, Family BASIC keyboard and cassette tools |
| NTSC NSF v1, NSF2, NSFe and six legacy expansion audio adapters | Screenshots, AVI recording, Game Genie codes and optional original firmware boot |

FDS and Game Genie firmware boot require user-supplied verified firmware. Vaus is supported through the core API, not the desktop input menu. Mapper and peripheral coverage is scoped; see [architecture](docs/ARCHITECTURE.md) and [known limitations](#known-limitations).

## Release highlights — v1.2.3

- Full 10,783-ROM compatibility register now includes bad dumps and overdumps in the headline rate; 9,497 startup passes (88.07%), including 5,507/5,853 unflagged originals (94.09%).
- Exact-image board and cartridge geometry corrections for NROM, MMC1/MMC3 variants, MMC5 ETROM, Namco 175/340 and other documented boards; original ROM payloads remain unchanged.
- VS VRC1 motherboard and trainer behavior, Sunsoft-1 (mapper 184) upper CHR banking and two exact VS RGB palette profiles corrected.
- 69 confirmed broken originals are classified separately as `BAD_ROM`, backed by exact-hash integrity evidence; all still count in the headline rate.
- All 1,083 remaining inconclusive originals at CP055 completed a 600-frame sweep; 194 earned new startup passes. 889 remain inconclusive after review; successful execution alone is not a pass.
- One FDS game startup and both FDS IRQ diagnostics verified with user-supplied BIOS; no BIOS is distributed.
- Extended paired startup and controller-input verification; unresolved graphics and loader anomalies remain documented.
- AccuracyCoin 147/147 and 60 ROM-free regressions retained; Linux-only release packaging and checksums.

[Full release notes](docs/CHANGELOG.md#v123) · [Verification history](docs/VERIFICATION_HISTORY.md)

## Hardware accuracy

### AccuracyCoin — 147 / 147

<p align="center">
  <img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="AccuracyCoin final test screen: 147 of 147 tests passed" />
</p>
<p align="center"><em>Original v1.1 reference capture, December 3, 2026; v1.2.3 reproduces the exact final native framebuffer.</em></p>

The extended NTSC-focused diagnostic register contains 292 files: 227 PASS, 9 FAIL, 1 LOAD_FAIL and 55 UNVERIFIED. Separate PAL results are documented; both BIOS-dependent FDS IRQ diagnostic files now PASS (21/21 displayed cases each). These cumulative verdicts are not a fresh full diagnostic sweep. AccuracyCoin is one file in this register.

[Accuracy register and reproduction notes](docs/ACCURACY.md) · [Diagnostic harnesses](tests/accuracy/README.md)

## NSF music player and analysis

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

## Documentation and developer resources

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
