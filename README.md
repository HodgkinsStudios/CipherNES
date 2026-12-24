<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />Independent C++17 core · SDL2 desktop frontend · Reproducible hardware testing</p>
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

CipherNES is an independent NES and Famicom emulator for Linux, with a C++17 hardware core and an SDL2 desktop interface. It emphasizes reproducible hardware testing, accurate timing and compatibility across cartridge board variants.

| AccuracyCoin (NTSC) | Startup compatibility | ROM-free regressions |
| :---: | :---: | :---: |
| **147 / 147** | **93.66%** (10,099 / 10,783) | **122 / 122 in scope** |

## Desktop experience

Six compact menus, Light/Dark/System appearance, unified preferences, flexible controller configuration, save states, rewind, screenshots, AVI capture and an integrated NSF player.

<p align="center"><img src="assets/screenshots/desktop-idle.png" width="700" alt="CipherNES desktop interface" /></p>

[Controller configuration](assets/screenshots/desktop-controller.png) · [Preferences](assets/screenshots/desktop-preferences.png) · [Dark appearance](assets/screenshots/desktop-dark.png)

The interface screenshots illustrate the existing desktop design; they are not new physical-display acceptance captures for this release.

## Compatibility

| Status | ROMs | Share |
|---|---:|---:|
| PASS | 10,099 | 93.66% |
| GRAPHICS_FAIL | 5 | 0.05% |
| LOAD_FAIL | 0 | 0.00% |
| BAD_ROM | 633 | 5.87% |
| INCONCLUSIVE | 28 | 0.26% |
| HARDWARE_INCOMPATIBLE | 18 | 0.17% |
| BOOT_FAIL | 0 | 0.00% |
| CRASH | 0 | 0.00% |
| TIMEOUT | 0 | 0.00% |
| **Total** | **10,783** | **100.00%** |

Every original SHA-256 is unique. Five non-ROM extras remain outside the denominator.

### Dump-label breakdown

Filename labels are independent of actual startup status, not proof of corruption. Both-label images are counted once.

| Dump classification | Total | PASS | GRAPHICS_FAIL | LOAD_FAIL | BAD_ROM | INCONCLUSIVE | HARDWARE_INCOMPATIBLE | PASS share |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| No bad/overdump label | 5,853 | 5,713 | 5 | 0 | 98 | 20 | 17 | 97.61% |
| Bad dump only | 2,579 | 2,050 | 0 | 0 | 520 | 8 | 1 | 79.49% |
| Overdump only | 2,297 | 2,287 | 0 | 0 | 10 | 0 | 0 | 99.56% |
| Both labels | 54 | 49 | 0 | 0 | 5 | 0 | 0 | 90.74% |
| **All ROMs** | 10,783 | 10,099 | 5 | 0 | 633 | 28 | 18 | 93.66% |

A PASS indicates a recognizable title, menu or equivalent startup milestone, not complete gameplay. There are 33 unresolved entries (32 actionable and 1 user-deferred): 28 inconclusive, 5 graphics failures and 0 load failures. All 633 independently proven defective originals remain in the headline denominator; excluding them gives 10,099 / 10,150 (99.50%). The v1.3.1 resweep covered all 1,158 previously non-passing originals. Previously passing entries are carried forward; the entire collection was not freshly retested for this version.

<details>
<summary>Compatibility development history (CP131–STARTUP004)</summary>

STARTUP004: verified Mechanized Attack [b5] title and normal Start transition, with minor pixel differences explicitly retained. [Evidence](docs/PROBLEM_SWEEP_STARTUP004.md).

STARTUP003: two translated images with malformed reset code and one confirmed truncated program dump. [Evidence](docs/PROBLEM_SWEEP_STARTUP003.md).

STARTUP002: two verified startup-equivalent menus and one proved truncated program dump. [Evidence](docs/PROBLEM_SWEEP_STARTUP002.md).

STARTUP001: one loader failure reclassified as confirmed source damage. [Evidence](docs/PROBLEM_SWEEP_STARTUP001.md).

CP185: 2 new verified startup passes and 6 independently supported damaged originals. [Evidence](docs/PROBLEM_SWEEP_CP185.md).

CP184: 11 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP183: 18 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP181: 2 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP180: 4 new verified startup passes and 6 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP179: 3 new verified startup passes and 4 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP178: 5 new verified startup passes and 19 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP177: 9 new verified startup passes and 1 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP176: 7 new verified startup passes and 8 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP175: 5 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP174: 2 new verified startup passes and 6 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP173: 4 new verified startup passes and 1 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP172: 8 new verified startup passes and 7 independently supported damaged originals, and 1 other scoped verdict change(s). ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP171: 13 new verified startup passes and 10 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP170: 12 new verified startup passes and 13 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP169: 6 new verified startup passes and 10 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP168: 5 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP167: 14 new verified startup passes and 5 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP166: 7 new verified startup passes and 11 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP165: 6 new verified startup passes and 2 independently supported damaged originals. ([checkpoint summary](docs/PROBLEM_SWEEP_CP185.md)).

CP164: 26 startup recoveries (15 exact metadata/archival profiles and 11 extended interactive starts), one demonstrated graphics failure; inconclusive 554 → 527. [Evidence](docs/PROBLEM_SWEEP_CP164.md).

CP163: 56 startup recoveries (33 exact archival bank views and 23 input-driven startups) and 18 independently supported damaged originals; inconclusive 628 → 554. [Evidence](docs/PROBLEM_SWEEP_CP163.md).

CP162: recovered one archival CHR layout and classified six independently proven damaged originals; graphics failures 36 → 29. [Evidence](docs/PROBLEM_SWEEP_CP162.md).

CP161: one FFE copier-board startup recovery, one long-intro false positive resolved, 17 proven defective originals (including one faulty software conversion); two partially improved copier cases remain open. [Evidence](docs/PROBLEM_SWEEP_CP161.md).

CP160: all 77 prior graphics failures freshly replayed; six exact-image bank/socket-order recoveries and 16 independently proven damaged originals. [Evidence](docs/PROBLEM_SWEEP_CP160.md).

CP131 local development: one additional gameplay-equivalent PASS via an exact-image zero-RAM profile; residual title-logo corruption is documented. [CP131 findings](docs/PROBLEM_SWEEP_CP131.md).

CP134 local development: eight additional historical MMC3 conversions pass using exact-image mapper-100 profiles, including six trainerless layouts. [CP134 findings](docs/PROBLEM_SWEEP_CP134.md).

CP133 local development: all 187 loader failures hash-verified and replayed; new structured loader diagnostics, 184 size-short, 64 exact passing-prefix matches, no verdict changes. [CP133 findings](docs/LOAD_DIAGNOSTICS_CP133.md).

CP132 local development: two further legacy MMC3 conversions reach startup via exact-image mapper-100 profiles. [CP132 findings](docs/PROBLEM_SWEEP_CP132.md).

CP135 local development: 64 confirmed truncations removed from the active worklist, with no new startup passes. [CP135 findings](docs/PROBLEM_SWEEP_CP135.md).

CP136: four additional startup passes, including two exact-image TwinBee mirroring corrections, a mapper-240 Super Chinese conversion and interactive Hot Seat Harry. [Evidence](docs/PROBLEM_SWEEP_CP136.md).

CP137: two mislabeled homebrew images verified at actual startup/gameplay; no emulator hardware changes. [Evidence](docs/PROBLEM_SWEEP_CP137.md).

CP138: corrected Bandai EEPROM resolved-bus ACK handling; three new startup passes. [Evidence](docs/PROBLEM_SWEEP_CP138.md).

CP139: two additional startup passes, one exact-image mapper-159 correction; new explicit mapper-163 FC-001 implementation with synthetic board verification. [Evidence](docs/PROBLEM_SWEEP_CP139.md).

CP140: one verified Magic Card 4M mapper-12.1 startup correction. [Evidence](docs/PROBLEM_SWEEP_CP140.md).

CP141: four verified Vs. VRC1 arcade configuration corrections. [Evidence](docs/PROBLEM_SWEEP_CP141.md).

CP142: resumable startup batch tooling and targeted triage; no verdict changes. [Evidence](docs/PROBLEM_SWEEP_CP142.md).

CP143: three exact-image Vs. console/RGB metadata corrections verified at startup and gameplay. [Evidence](docs/PROBLEM_SWEEP_CP143.md).

CP144: one verified original mapper-245 CHR-RAM geometry correction; archival Dragon Quest II label actually contains exact doubled Dragon Quest V PRG. [Evidence](docs/PROBLEM_SWEEP_CP144.md).

CP145: two verified FFE conversion corrections: mapper 17.1 trainer address and mapper 6.1 PRG geometry. [Evidence](docs/PROBLEM_SWEEP_CP145.md).

CP146: one verified FFE inverted UNROM reset-latch configuration (mapper 6.3); original title and gameplay restored. [Evidence](docs/PROBLEM_SWEEP_CP146.md).

CP147: one verified MMC3 PRG geometry correction (Super Spike V'Ball) and six proven missing-data images; 39 original loader failures freshly compared. [Evidence](docs/PROBLEM_SWEEP_CP147.md).

CP151 local development: one proven 512-byte truncation; no new startup passes. [Evidence](docs/PROBLEM_SWEEP_CP151.md).

CP152: two mapper-184 graphics failures restored by exact original CHR bank-layout selection. [Evidence](docs/PROBLEM_SWEEP_CP152.md).

CP153: 30 original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. 614 of the original 644 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP153.md).

CP154: 100 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. Cumulative 130/644 tested; 514 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP154.md).

CP155: 12 additional original inconclusive ROMs completed the 30-second passive startup sweep; no verdict changes. All 514 pending identities were retrieved and hash-matched, but local execution throughput prevented completing the requested full batch. Cumulative 142/644 tested; 502 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP155.md).

CP156: 121 additional original inconclusive ROMs completed the 30-second passive startup sweep; one new PASS (Flying Warriors (U) [b1], matching known-good reference). Cumulative 263/644 tested; 381 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP156.md).

CP157: 146 additional original inconclusive ROMs completed the 30-second passive startup sweep; nine new PASS (two each of Ultima - Exodus, Batman 3, Batman Returns and Bram Stoker’s Dracula, plus Hissatsu Shigoto Nin; all 17/17 exact reference frames). Cumulative 409/644 tested; 235 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP157.md).

CP159: five graphics recoveries from exact archival CHR bank layouts and three confirmed damaged files. [Evidence](docs/PROBLEM_SWEEP_CP159.md).

CP158: 235 additional original inconclusive ROMs completed the 30-second passive startup sweep; 6 new PASS. Cumulative 644/644 tested; 0 remain untested under this protocol. [Evidence](docs/INCONCLUSIVE_SWEEP_CP158.md).

</details>

Current main source is v0.3.8, prepared from STARTUP104; the latest downloadable prerelease remains v0.3.7. [Remaining startup cases](docs/REMAINING_STARTUP.md) documents the 32 active unresolved identities and one separately deferred kiosk. No full-playthrough or 100% accuracy certification is claimed.

[Complete compatibility register](docs/COMPATIBILITY.md) · [Problem-ROM worklist](docs/PROBLEM_ROMS.md) · [Resweep results](docs/STARTUP_RESWEEP.csv)

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="AccuracyCoin reference: 147 of 147 tests passed" /></p>

| Diagnostic collection | PASS | FAIL | UNVERIFIED | Total |
|---|---:|---:|---:|---:|
| Primary (NTSC-focused) | 240 | 5 | 47 | 292 |
| PAL | 15 | 1 | 0 | 16 |
| FDS | 2 | 0 | 0 | 2 |

CP185 verified all 147 AccuracyCoin result bytes. The PPU timing correction changes the final framebuffer; the screenshot above is the historical reference, not a new capture. The broader diagnostic register is cumulative, not a universal accuracy score.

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


[STARTUP021 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP021.md)

[STARTUP022 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP022.md)

[STARTUP023 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP023.md)

[STARTUP024 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP024.md)

[STARTUP025 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP025.md)

[STARTUP026 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP026.md)

[STARTUP027 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP027.md)

[STARTUP028 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP028.md)

[STARTUP029 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP029.md)

[STARTUP030 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP030.md)

[STARTUP031 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP031.md)

[STARTUP032 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP032.md)

[STARTUP033 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP033.md)

[STARTUP034 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP034.md)

[STARTUP035 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP035.md)

[STARTUP036 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP036.md)

[STARTUP037 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP037.md)

[STARTUP038 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP038.md)

[STARTUP039 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP039.md)

[STARTUP040 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP040.md)

[STARTUP041 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP041.md)

[STARTUP042 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP042.md)

[STARTUP043 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP043.md)

[STARTUP044 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP044.md)

[STARTUP045 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP045.md)

[STARTUP046 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP046.md)

[STARTUP047 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP047.md)

[STARTUP048 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP048.md)

[STARTUP049 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP049.md)

[STARTUP050 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP050.md)

[STARTUP051 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP051.md)

[STARTUP052 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP052.md)

[STARTUP053 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP053.md)

[STARTUP054 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP054.md)

[STARTUP055 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP055.md)

[STARTUP056 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP056.md)

[STARTUP057 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP057.md)

[STARTUP058 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP058.md)

[STARTUP059 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP059.md)

[STARTUP060 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP060.md)

[STARTUP061 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP061.md)

[STARTUP062 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP062.md)

[STARTUP063 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP063.md)

[STARTUP064 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP064.md)

[STARTUP065 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP065.md)

[STARTUP066 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP066.md)

[STARTUP067 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP067.md)

[STARTUP068 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP068.md)

[STARTUP069 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP069.md)

[STARTUP070 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP070.md)

[STARTUP071 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP071.md)

[STARTUP072 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP072.md)

[STARTUP073 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP073.md)

[STARTUP074 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP074.md)

[STARTUP075 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP075.md)

[STARTUP076 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP076.md)

[STARTUP077 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP077.md)

Hardware-incompatible originals: 18. These are neither strict startup passes nor damaged dumps. They remain in the overall denominator but are not active emulator failures. See the [per-image hardware evidence and workaround status](docs/HARDWARE_INCOMPATIBLE.csv).

### Optional compatibility mode

Settings → Preferences → Advanced → Compatibility Mode is OFF by default. The list immediately below the toggle names each supported image and what changes. Sixteen exact images have optional workarounds: Stars SE inhibits the initial APU frame IRQ; B00daw’s Folly phases 1 and 2 get a line-zero MMC5 IRQ and separate background CHR banks in 8×8 mode; Matrixz Chess v0.0 gets a separate CPU video-write address, initially linear CHR banks and clean sprite RAM on startup/reset. Jumpy Demo uses only a linear video-write port during rendering. The two expanded Top Secret Chinese translations can use logical program bank 17 in the fixed MMC1 mode-3 slot. The Bio Senshi Dan mapper-34 conversion can combine BNROM PRG selection and wide NINA graphics latches. The Subor III educational mapper-15 conversion can use 8 KiB of work RAM and graphics RAM writable in all bank modes. Colour 2001 Streetfighter II and King of Fighters 99 are two King of Fighters 97 conversions that can start with the initial APU frame IRQ inhibited. The two A Chinese Odyssey conversions opt into CPU work RAM and graphics writes in all bank modes. Pocket Monsters Gold (Mars) enables graphics writes only. The on-screen list can be paged with the arrow buttons or N/P on smaller windows. The two Dragon Ball: Shen Long no Nazo conversions get only their supplied helper RAM and two bank latches, with no input changes. All sixteen strict verdicts remain HARDWARE_INCOMPATIBLE. The original ROM bytes never change. Matrixz Chess, Jumpy Demo, both Top Secret translations, the Bio Senshi Dan conversion, the Subor III conversion and both King of Fighters conversions are not profiled in cartridge-passthrough sessions. Zero Pong 3.0 has no workaround. [User guide](docs/USER_GUIDE.md).

[STARTUP079 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP079.md)

[STARTUP080 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP080.md)

[STARTUP081 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP081.md)

[STARTUP082: Matrixz Chess opt-in profile and verification](docs/PROBLEM_SWEEP_STARTUP082.md)

[STARTUP083 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP083.md)

[STARTUP084 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP084.md)

[STARTUP085 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP085.md)

[STARTUP086 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP086.md)

[STARTUP087 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP087.md)

[STARTUP088 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP088.md)

[STARTUP089 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP089.md)

[STARTUP090 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP090.md)

[STARTUP091 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP091.md)

[STARTUP094 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP094.md)

[STARTUP095 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP095.md)

[STARTUP096 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP096.md)

[STARTUP097 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP097.md)

[STARTUP098 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP098.md)

[STARTUP099 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP099.md)

[STARTUP100 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP100.md)

[STARTUP101 exact-original evidence](docs/PROBLEM_SWEEP_STARTUP101.md)

[STARTUP103: verified homebrew graphics failure; startup pass total unchanged](docs/PROBLEM_SWEEP_STARTUP103.md)

[STARTUP104: exact L146 archival cartridge type corrected; title verdict unchanged](docs/PROBLEM_SWEEP_STARTUP104.md).
