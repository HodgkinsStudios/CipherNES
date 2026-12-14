<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Source version v1.3.2" src="https://img.shields.io/badge/version-v1.3.2-2563eb?style=flat-square" /></a>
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

## Overview

CipherNES is an independent NES and Famicom emulator for Linux, with a C++17 hardware core and an SDL2 desktop interface. It emphasizes reproducible hardware testing, accurate timing and compatibility across cartridge board variants.

| AccuracyCoin (NTSC) | Startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **147 / 147** | **90.39%** (9,747 / 10,783) | **101 / 101** |

## What's new in 1.3.2

This version adds **45 verified startup passes** over v1.3.1, bringing the cumulative total to 9,747 of 10,783 original ROM identities. Improvements focus on cartridge conversion behavior and mapper memory geometry without replacing the independent emulation core.

- Added FDS cartridge conversion mappers 40, 103, 108.1–108.4, 125, 302, 305 and 306, plus a separate experimental legacy mapper 100 implementation and legacy UNIF identifiers.
- Improved CHR RAM backing for GTROM, mapper 160, JY-family boards, mapper 34 conversions and Karaoke Studio; added mapper 188 virtual digital microphone/button input.
- Recovered legacy multicart banking and reset behavior (mappers 227 and 233), Namco 19 conversion mirroring, and two archival NROM mirroring profiles.
- Restored five Bio Senshi Dan conversions using an exact-image dual-range JF latch profile, with four-bit CHR banking; ordinary GNROM is unchanged.
- Core API 24, single-console save-state format 28; older v27 states are accepted where the board configuration is compatible. Restart states for images whose hardware profile changed.

[Full release notes](docs/CHANGELOG.md#v132) · [Conversion support](docs/CONVERSION_SUPPORT.md) · [Verification history](docs/VERIFICATION_HISTORY.md)

## Desktop experience

Six compact menus, Light/Dark/System appearance, unified preferences, flexible controller configuration, save states, rewind, screenshots, AVI capture and an integrated NSF player.

<p align="center"><img src="assets/screenshots/desktop-idle.png" width="700" alt="CipherNES desktop interface" /></p>

[Controller configuration](assets/screenshots/desktop-controller.png) · [Preferences](assets/screenshots/desktop-preferences.png) · [Dark appearance](assets/screenshots/desktop-dark.png)

The interface screenshots illustrate the existing desktop design; they are not new physical-display acceptance captures for this release.

## Compatibility

| Status | ROMs | Share |
|---|---:|---:|
| PASS | 9,747 | 90.39% |
| GRAPHICS_FAIL | 97 | 0.90% |
| LOAD_FAIL | 187 | 1.73% |
| BAD_ROM | 84 | 0.78% |
| INCONCLUSIVE | 668 | 6.19% |
| BOOT_FAIL | 0 | 0.00% |
| CRASH | 0 | 0.00% |
| TIMEOUT | 0 | 0.00% |
| **Total** | **10,783** | **100.00%** |

Every original SHA-256 is unique. Five non-ROM extras remain outside the denominator.

### Dump-label breakdown

Filename labels are independent of actual startup status, not proof of corruption. Both-label images are counted once.

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | BAD_ROM | INCONCLUSIVE | PASS share |
|---|---:|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,584 | 29 | 16 | 1 | 223 | 95.40% |
| Bad dump only | 2,579 | 1,864 | 65 | 169 | 83 | 398 | 72.28% |
| Overdump only | 2,297 | 2,254 | 2 | 2 | 0 | 39 | 98.13% |
| Both labels | 54 | 45 | 1 | 0 | 0 | 8 | 83.33% |
| **All ROMs** | 10,783 | 9,747 | 97 | 187 | 84 | 668 | 90.39% |

A PASS indicates a recognizable title, menu or equivalent startup milestone, not complete gameplay. The 952 active unresolved entries include 668 inconclusive, 187 load failures and 97 graphics failures. All 84 confirmed damaged files remain in the headline denominator; excluding them gives 9,747 / 10,699 (91.10%). The v1.3.1 resweep covered all 1,158 previously non-passing originals. Previously passing entries are carried forward; the entire collection was not freshly retested for this version.

[Complete compatibility register](docs/COMPATIBILITY.md) · [Problem-ROM worklist](docs/PROBLEM_ROMS.md) · [Resweep results](docs/STARTUP_RESWEEP.csv)

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="AccuracyCoin reference: 147 of 147 tests passed" /></p>

| Diagnostic collection | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 240 | 5 | 47 | 292 |
| PAL | 15 | 1 | 0 | 16 |
| FDS | 2 | 0 | 0 | 2 |

AccuracyCoin reproduces the exact 147/147 reference framebuffer. The screenshot is the original reference capture. Primary scored results are 240/245 (97.96%) under intended hardware/display profiles, including two experimental composite diagnostics. Diagnostic registers are cumulative and do not constitute a universal hardware accuracy percentage.

[Accuracy and reproduction](docs/ACCURACY.md)

## Getting started

Download the Linux x86-64 archive and checksum from [Releases](https://github.com/HodgkinsStudios/CipherNES/releases). Extract it, install the runtime dependencies and run `./run_ciphernes.sh`.

```bash
sudo apt install libsdl2-2.0-0 zlib1g libcairo2 libgtk-3-0t64
```

For source builds on Ubuntu 24.04, install `build-essential` and `zlib1g-dev`, then run `./build_ubuntu.sh`. Older distributions may use a different GTK runtime package. [Build guide](docs/BUILDING.md) includes Code::Blocks and test instructions.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC NES/Famicom; experimental PAL and Dendy | Keyboard/gamepad input and remapping; fullscreen modes |
| Broad cartridge mapper support; iNES, NES 2.0 and supported UNIF | ZIP loading; battery saves, save states, rewind and TAS |
| Famicom Disk System with owner-supplied BIOS | Zapper, Power Pad, Family Trainer, Family BASIC and Data Recorder |
| Vs. arcade boards and paired DualSystem | Cabinet coins/service/DIP settings and four-port input |
| NTSC NSF, NSF2, NSFe and legacy expansion audio | Music scopes, mixing, WAV and stem export; screenshots and AVI |
| Exact-hash compatibility profiles and optional Game Genie boot | Game Genie codes and optional original firmware import |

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

