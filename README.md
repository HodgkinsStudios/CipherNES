<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Source version v1.3" src="https://img.shields.io/badge/version-v1.3-2563eb?style=flat-square" /></a>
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
| **147 / 147** | **88.33%** | **65 / 65** |
| Exact reference framebuffer (CP078) | 9,525 of 10,783 original ROMs (historical) | CP078 freshly compiled and passed |

**Source version:** v1.3 · Release verification: CP078. See [GitHub Releases](https://github.com/HodgkinsStudios/CipherNES/releases) for published downloads and [release notes](docs/CHANGELOG.md#v13) for verification scope. Commercial startup results are cumulative through CP064, with targeted differential checks through CP074; the complete collection has not been freshly retested for v1.3.

The headline compatibility figure includes every registered original, including bad dumps and overdumps. Startup compatibility, diagnostic accuracy and full-game playability are distinct measures.

## Desktop interface

v1.3 introduces a compact six-menu desktop layout, antialiased system fonts, Light/Dark/System appearance, optional status bar, unified Preferences and two-port controller tabs. All 77 prior menu commands remain accessible, and the emulation algorithms are unchanged. Game Genie, Family BASIC, Data Recorder, recording, TAS and the six-tab NSF player retain their functions.

<p align="center"><img src="assets/screenshots/desktop-idle.png" width="700" alt="CipherNES CP077 minimal desktop interface" /></p>

[Controller configuration](assets/screenshots/desktop-controller.png) · [Preferences](assets/screenshots/desktop-preferences.png) · [Dark appearance](assets/screenshots/desktop-dark.png) · [File menu](assets/screenshots/desktop-file.png) · [v1.3 verification](docs/CP078_REPORT.md)

## Compatibility

| Status | ROMs | Share |
|---|---:|---:|
| PASS | 9,525 | 88.33% |
| GRAPHICS_FAIL | 116 | 1.08% |
| LOAD_FAIL | 191 | 1.77% |
| BAD_ROM | 81 | 0.75% |
| INCONCLUSIVE | 870 | 8.07% |
| BOOT_FAIL | 0 | 0.00% |
| CRASH | 0 | 0.00% |
| TIMEOUT | 0 | 0.00% |
| **Total** | **10,783** | **100.00%** |

The register includes all 10,783 exact SHA-256 ROM identities, including bad dumps and overdumps. A PASS indicates a recognizable title screen, menu or equivalent startup milestone, **not full gameplay**. `BAD_ROM` requires strong evidence of original-file corruption, not a filename label. The 870 inconclusive entries need additional execution, input or review; they are not necessarily defective. The secondary unflagged-only subset is 5,512/5,853 (94.17%). Five non-ROM extras are inventoried separately. See the historical investigations below for individual transitions.

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | BAD_ROM | INCONCLUSIVE | PASS share |
|---|---:|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,512 | 42 | 16 | 1 | 282 | 94.17% |
| Bad dump only | 2,579 | 1,771 | 68 | 173 | 80 | 487 | 68.67% |
| Overdump only | 2,297 | 2,201 | 5 | 2 | 0 | 89 | 95.82% |
| Both labels | 54 | 41 | 1 | 0 | 0 | 12 | 75.93% |
| **All ROMs** | 10,783 | 9,525 | 116 | 191 | 81 | 870 | 88.33% |

There are **1,177 unresolved ROMs** and **81 confirmed BAD_ROM files** (1,258 non-PASS total). Of the unresolved entries, 307 are confirmed startup/load or graphics failures and 870 are inconclusive. All remain in the denominator. The full MMC3 archive has 2,295/2,601 (88.24%) passing. To find a specific image, calculate `sha256sum your-rom.nes` and search the [complete register](docs/COMPATIBILITY.md) (use raw view) or [unified CSV](docs/ROM_STATUS.csv).

[All unresolved ROMs](docs/PROBLEM_ROMS.md) · [Dump-label index](docs/DUMP_QUALITY.md)

<details>
<summary>Historical compatibility investigations</summary>

[CP064 MMC1 interactive retests](docs/CP064_REPORT.md) · [CP063 MMC1 paired and missing-data investigation](docs/CP063_REPORT.md) · [CP062 MMC1 investigation](docs/CP062_REPORT.md) · See [CP061 known-failure repairs](docs/CP061_REPORT.md), [CP060 paired and extended retests](docs/CP060_REPORT.md), [CP059 extended retests](docs/CP059_REPORT.md), [CP057 sweep](docs/CP057_REPORT.md), [CP056 sweep](docs/CP056_REPORT.md), [CP055 inconclusive retests](docs/CP055_REPORT.md), [CP054 paired inconclusive retests](docs/CP054_REPORT.md), [CP053 paired inconclusive retests](docs/CP053_REPORT.md), [CP052 paired inconclusive retests](docs/CP052_REPORT.md), [CP051 paired inconclusive retests](docs/CP051_REPORT.md), [CP050 interior-deletion and FDS audit](docs/CP050_REPORT.md), [CP049 FDS and integrity audit](docs/CP049_REPORT.md), [CP048 PRG/header-variant audit](docs/CP048_REPORT.md), [CP047 aligned-CHR audit](docs/CP047_REPORT.md), [CP046 trainer-tail audit](docs/CP046_REPORT.md) and [CP045 exact-hash integrity audit](docs/CP045_REPORT.md).

</details>

## Install and play

**Download the [latest published CipherNES release for Linux x86-64](https://github.com/HodgkinsStudios/CipherNES/releases/latest)**, or build the v1.3 source locally. Extract the binary archive, open a terminal in its directory and run:

```bash
./run_ciphernes.sh
```

On Ubuntu 24.04, install the required runtime and optional native chooser if needed:

```bash
sudo apt install libsdl2-2.0-0 zlib1g libgtk-3-0t64
```

Older distributions may use `libgtk-3-0` instead; if the binary requires newer system libraries, [build from source](docs/BUILDING.md). Open a legally obtained game with **File → Open ROM**, or music with **File → Open NSF**. No game ROMs, BIOS or firmware are bundled.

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
| NTSC NSF v1, NSF2, NSFe and six legacy expansion audio adapters | Screenshots, AVI recording, Game Genie codes and optional original ROM boot |

FDS requires a user-supplied BIOS; original Game Genie boot requires a user-supplied supported Game Genie ROM. Vaus is supported through the core API, not the desktop input menu. Mapper and peripheral coverage is scoped; see [architecture](docs/ARCHITECTURE.md) and [known limitations](#known-limitations).

## Release highlights — v1.3

- Redesigned desktop interface with six compact menus, system fonts, light/dark/system appearance and unified preferences.
- Game Genie ROM import wording and centralized default runtime storage, including the temporary ZIP ROM cache. Existing configuration, save files and explicit custom output folders are retained.
- Three additional scoped PAL raster passes and one newly confirmed MMC5 diagnostic failure since CP074.
- 9,525 of 10,783 original ROMs have verified startup milestones (88.33%), up 28 from v1.2.3. Confirmed damaged originals remain in the denominator (81).
- 237/242 scored primary diagnostics pass under intended hardware/display profiles; 5 FAIL and 50 UNVERIFIED remain among 292 files. AccuracyCoin retains 147/147; 65 ROM-free regressions.
- Automatic exact-hash MMC3 IRQ profile selection for three verified legacy diagnostic identities, with NES 2.0 metadata and manual overrides preserved.
- Optional experimental NTSC composite output; default RGB unchanged. Two TV diagnostics pass in composite mode.
- Reduced PPU open-bus bookkeeping, lossless rewind packing overhead and redundant composite decoding; cached MMC1 PRG mapping and simplified MMC3 PRG indexing; predecoded CPU instruction classifications.
- Portable LTO remains the default. CP071–CP073 benchmarks show workload-dependent improvements, not a universal speedup; no hardware cycles or features were removed.
- API 20 and game save-state format 23 retained. Full commercial retesting and new FDS verification remain outstanding.

[Full release notes](docs/CHANGELOG.md#v13) · [Verification history](docs/VERIFICATION_HISTORY.md) · [Performance evidence](docs/CP073_REPORT.md)

## Hardware accuracy

### AccuracyCoin — 147 / 147

<p align="center">
  <img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="AccuracyCoin final test screen: 147 of 147 tests passed" />
</p>
<p align="center"><em>Original v1.1 reference capture, December 3, 2026; v1.3 retains the exact final native framebuffer reference.</em></p>

| Diagnostic collection | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 237 | 5 | 50 | 292 |
| PAL | 14 | 1 | 1 | 16 |
| FDS | 2 | 0 | 0 | 2 |

The primary register contains 237 PASS, 5 FAIL, 0 LOAD_FAIL and 50 UNVERIFIED; PAL records 14 PASS, 1 FAIL, 1 UNVERIFIED. The primary scored pass rate is **97.93% (237/242)** on intended hardware and display profiles. Two TV diagnostics require experimental composite output; automatic IRQ selection with default RGB yields 235/242 using targeted retests and inherited results. All 18 MMC3 diagnostic originals pass under their intended profiles, including three exact-hash automatic selections. The MMC5 ruler discrepancy is a confirmed failure; an unsafe candidate correction was rejected.

CP078 freshly reproduces the AccuracyCoin reference on both LTO and non-LTO builds and passes all 65 ROM-free regressions. Earlier CP074 differential checks match 308 primary/PAL samples; CP075 verifies three PAL raster effects. FDS results remain inherited. These scoped, cumulative results are not a fresh full diagnostic sweep or a physical hardware accuracy percentage.

[MMC3 profiles](docs/CP069_REPORT.md) · [Differential verification](docs/CP074_REPORT.md) · [PAL raster results](docs/CP075_REPORT.md) · [MMC5 investigation](docs/CP076_REPORT.md) · [v1.3 verification](docs/CP078_REPORT.md)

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
| Configure keyboard or controller | Settings → Controller configuration |

Default generated runtime data is stored under `~/.local/share/HodgkinsStudios/CipherNES/`, including saves, states, screenshots, recordings, cheats, BIOS, Game Genie ROM, cassettes, settings and the temporary ZIP ROM cache. Explicit custom recording folders and CLI output paths remain supported. See the [user guide](docs/USER_GUIDE.md) for peripherals, recordings and all controls.

## Known limitations

- The desktop redesign is verified with virtual devices and headless display testing; physical controllers, audio output and high-DPI acceptance remain outstanding.
- PAL and Dendy timing are experimental and manually selected. Physical Dendy accuracy is not certified.
- VS arcade support is partial; complete cabinet input, protection and gameplay remain unverified. Waixing-F support is scoped, and one Tenchi variant still shows post-Start corruption.
- External test failures, analog video/audio, peripheral calibration and full-game compatibility remain under investigation.
- Back up saves and states before upgrading. Game-state format 23 records region; cross-region loads are rejected. Corrected mapper identities can reject older states, and actual legacy-file migration is not certified.

## Documentation and developer resources

| Getting started | Technical reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | [Core architecture and mappers](docs/ARCHITECTURE.md) |
| [Build and installation](docs/BUILDING.md) | [Accuracy and diagnostics](docs/ACCURACY.md) |
| [Game Genie ROM boot](docs/GAME_GENIE.md) | [Compatibility register](docs/COMPATIBILITY.md) |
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
