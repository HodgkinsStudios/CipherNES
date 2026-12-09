<p align="center">
  <img src="assets/brand/ciphernes.png" width="220" alt="CipherNES logo" />
</p>

<h1 align="center">CipherNES</h1>

<p align="center">
  <strong>Hardware-focused NES &amp; Famicom emulation for Linux</strong><br />
  Developed by HodgkinsStudios
</p>

<p align="center">
  <a href="docs/CHANGELOG.md"><img alt="Version 1.2.2.1" src="https://img.shields.io/badge/version-v1.2.2.1-2563eb?style=flat-square" /></a>
  <img alt="Linux" src="https://img.shields.io/badge/platform-Linux-475569?style=flat-square" />
  <img alt="C++" src="https://img.shields.io/badge/language-C%2B%2B-00599C?style=flat-square" />
  <img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" />
  <a href="LICENSE"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-64748b?style=flat-square" /></a>
</p>

<p align="center">
  <a href="#overview">Overview</a> &nbsp;·&nbsp;
  <a href="#accuracy">Accuracy</a> &nbsp;·&nbsp;
  <a href="#compatibility">Compatibility</a> &nbsp;·&nbsp;
  <a href="#getting-started">Getting started</a> &nbsp;·&nbsp;
  <a href="#documentation">Documentation</a> &nbsp;·&nbsp;
  <a href="#acknowledgements">Acknowledgements</a>
</p>

---

## Overview

CipherNES is an independent native C++ emulator of the Nintendo Entertainment System and Famicom, built around a hardware-oriented emulation core and a Linux SDL2 desktop frontend. Its focus is faithful CPU, PPU, APU, bus and cartridge behavior, with practical tools for playing, testing and recording games.

**Version 1.2.2** adds partial VS System arcade hardware support (RGB PPU variants, mapper 99, Sunsoft-3 and UNROM motherboard profiles), MMC1 CHR RAM and MMC3 PRG banking corrections, FFE6/8 writable PRG DRAM and enhanced startup verification. The six pre-release development checkpoints added 234 verified primary startup passes (5,312/5,853, 90.76% at release). **Version 1.2.2.1** incorporates CP008–CP025 and adds 148 startup passes since release (5,460/5,853, 93.29%), including a demonstrated oversized BNROM fix and further verification gains, plus SS88006 RAM/IRQ and NROM CHR RAM geometry corrections and T9552 address scrambling; partial mapper 198 Waixing-F support with three verified title passes; verified VS Namco 108 arcade profile with serial Zapper and Freedom Force attract-mode PASS; exact 147/147 AccuracyCoin retained. See [release notes](docs/CHANGELOG.md#v1221) and the [verification history](docs/VERIFICATION_HISTORY.md).

**Version 1.2.1** adds Power Pad, Family Trainer, Family BASIC keyboard and digital Data Recorder support, optional boot through user-imported original Game Genie firmware, cartridge/PPU/IRQ accuracy improvements and expanded exact-hash compatibility verification. It retains the original TAS tools, experimental PAL timing, Zapper and Vaus core support, and the native NSF/NSFe/NSF2 music player introduced in earlier versions.

<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><strong>Browse releases</strong></a>
  &nbsp;·&nbsp;
  <a href="docs/CHANGELOG.md">Release notes</a>
  &nbsp;·&nbsp;
  <a href="docs/COMPATIBILITY.md">Full compatibility register</a>
</p>

<table>
  <tr>
    <td align="center"><strong>147 / 147</strong><br />AccuracyCoin tests passed</td>
    <td align="center"><strong>5,853</strong><br />ROM candidates counted (10,783 screened)</td>
    <td align="center"><strong>93.29%</strong><br />Recorded startup compatibility<br />(historical + targeted retests)</td>
  </tr>
</table>

## Features

| Emulation | Desktop experience |
| :--- | :--- |
| NTSC CPU, PPU, APU, DMA and interrupt behavior; experimental opt-in PAL and Dendy timing | Keyboard, gamepad and mouse-controlled Zapper support, hot-plugging and remappable controls with refreshed frontend presentation |
| Cartridge mappers and board variants, iNES, NES 2.0 and supported UNIF images | Windowed, aspect-correct fullscreen and stretched fullscreen |
| ZIP ROM loading and battery-backed saves | Five persistent save-state slots, rewind and fast-forward |
| Famicom Disk System support with user-supplied BIOS | Game Genie code management and optional original firmware boot, TAS input recording, screenshots and video capture |
| NTSC NSF v1, NSF2 and NSFe playback, bank switching and six expansion audio adapters (synthetic-tested) | Six-tab NSF player with metadata, independent timing, mixer and scopes, seeking, WAV recording, batch export and stems |
| Power Pad, Family Trainer, Family BASIC keyboard and cycle-timed digital Data Recorder | Remappable mat/keyboard inputs, virtual keyboard, native CNT and WAV cassette tools |
| Native frame, audio and state API | Native file chooser, per-user configuration, saves and recordings |

Mapper registration does not imply verified support for every board variant. See the [core architecture](docs/ARCHITECTURE.md) for implementation details and known limitations.

## Accuracy

### AccuracyCoin — 147 / 147

All 147 scored tests pass on the v1.2.2.1 release baseline (CP025) using AccuracyCoin by Chris Siebert. The final native framebuffer exactly matches the earlier v1.1 reference.

<p align="center">
  <img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="Actual CipherNES v1.1 AccuracyCoin final results screen: Tests passed 147 / 147" />
</p>
<p align="center"><em>Actual emulator framebuffer · full suite · December 3, 2026</em></p>

| Validation | Result |
| :--- | :--- |
| Scored tests | **147 / 147 passed (100%)** |
| Failed / skipped | 0 / 0 |
| Target | NTSC (PAL tested separately) |
| Core API / game state format | 20 / 23 (v1.2.2.1) |

<details>
<summary>Reproduction and provenance</summary>

- Original v1.1 reference source: release commit [`db77ef9`](https://github.com/HodgkinsStudios/CipherNES/commit/db77ef9322543b33351a5e0f912c1befecf145be).
- Original v1.1 reference archive SHA-256: `abe3eb5fc04982b2e5ed35d96cd72391c49a31cd11664239422d3cd0b6b29c4d`.
- AccuracyCoin source archive revision: `fa5e13463e497626cc3c460662f9d56a08d75603`.
- Test ROM SHA-256: `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.
- Linux non-LTO builds, default power-on profile and isolated runtime. The v1.1.1 regression includes the Zapper implementation; standard controllers were selected. Headless API ran 6,000 frames with Start held during frames 301–305 to invoke the full suite. Audio generation was enabled and samples drained.
- v1.2.2 final native framebuffer at 6,000 frames: `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`. Earlier reference matched at frames 4,800, 5,400 and 6,000. Capture is native 256×240 output enlarged 3× with nearest-neighbor scaling, without retouching.
- Screenshot SHA-256: `4c5992259b15134eb9c694c1a18e7637bb6568502ef3320ba122538b98085b7b`.

</details>

AccuracyCoin is an NTSC hardware-accuracy suite, not a guarantee of complete NES hardware accuracy. The compatibility register combines historical screening with targeted retests through CP025 (v1.2.2.1); the AccuracyCoin regression is separate from that screening. The Zapper regression uses synthetic tests; commercial light-gun gameplay and analog sensor calibration remain unverified. PAL-specific video and mapper behavior, specialist peripherals, analog video and rare board behaviors remain areas for further verification.

### Extended test ROM baseline — 292 NTSC-focused files

| Test ROM result | Files |
| :--- | ---: |
| **PASS** | **227** |
| FAIL | 9 |
| LOAD_FAIL | 1 |
| UNVERIFIED | 55 |
| UNSUPPORTED_FORMAT | 0 |
| **Total** | **292** |

227 of 237 scored entries pass (95.78%, including one load failure in the denominator); this is not an overall hardware-accuracy percentage. AccuracyCoin counts as one file. All 13 original NSF files were exercised historically (12 PASS, 1 FAIL). CP006 and the clean v1.2.2 release-preparation rebuild pass all 53 ROM-free regressions and exact AccuracyCoin; previous verification includes both-region peripheral/controller checks and six real-firmware Game Genie replay suites. CP025 passed all 60 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; Freedom Force VS title and attract sequence verified. [CP025 report](docs/CP025_REPORT.md). CP024 passed all 59 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; third Tenchi variant now reaches title/menu. [CP024 report](docs/CP024_REPORT.md). CP023 passed all 59 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; added experimental Dendy timing and MMC3 CHR-RAM startup mapping, 103 paired 180-frame controls exactly matched. [CP023 report](docs/CP023_REPORT.md). CP022 passed all 58 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference. [CP022 report](docs/CP022_REPORT.md). CP013 passed all 57 ROM-free regressions and exact 6,000-frame AccuracyCoin; no external diagnostic verdict changes. [CP013 report](docs/CP013_REPORT.md). CP012 passed all 56 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; no external diagnostic verdict changes. [CP012 report](docs/CP012_REPORT.md). CP011 passed all 55 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; no external diagnostic verdict changes. [CP011 report](docs/CP011_REPORT.md). CP010 passed all 54 ROM-free regressions and the exact 6,000-frame AccuracyCoin reference; no external diagnostic verdict changes. [CP010 report](docs/CP010_REPORT.md). CP009 passed all 53 ROM-free regressions and fresh AccuracyCoin on both cores; mapper 28 test28 failure #2 remains exact. [CP009 diagnostic evidence](docs/CP009_DIAGNOSTIC_RETESTS.csv). CP008 independently reran AccuracyCoin and 53 ROM-free regressions; 13 paired diagnostic profile comparisons on nine images exactly matched CP007, with no verdict changes. [CP008 diagnostic evidence](docs/CP008_DIAGNOSTIC_RETESTS.csv). CP006 retested 12 additional diagnostic images without verdict changes; [fresh diagnostic evidence](docs/CP006_DIAGNOSTIC_RETESTS.csv). These are targeted results, not a fresh full diagnostic resweep. PAL-specific tests are excluded: [16 separate entries](docs/PAL_TEST_ROM_RESULTS.csv) (11 PASS, 1 FAIL, 4 UNVERIFIED). [Two FDS diagnostics](docs/FDS_TEST_ROM_RESULTS.csv) remain unverified pending a user-supplied BIOS.

**[Browse the full accuracy register](docs/ACCURACY.md)** — original filenames, SHA-256 hashes, verdicts, evidence, prerequisites and limitations.

## Compatibility

The completed v1.1 startup screening covers **10,783 original ROM candidates**, including variants, hacks, diagnostics and questionable dumps. The v1.2.2.1 quick chart counts **5,853** candidates after excluding **4,930** bad/overdump-labeled originals (overlap counted once). Every candidate remains identified by filename and SHA-256.

| Startup result | Count | Share |
| :--- | ---: | ---: |
| **PASS** | **5,460** | **93.29%** |
| GRAPHICS_FAIL | 50 | 0.85% |
| LOAD_FAIL | 18 | 0.31% |
| INCONCLUSIVE | 325 | 5.55% |
| BOOT_FAIL / CRASH / TIMEOUT | 0 | 0.00% |
| **Total** | **5,853** | **100.00%** |

Mario Runner [p1] now has a verified title and first-stage startup (CP044). Both Captain Skyhawk originals now pass verified title and initial mission startup (CP042); historical graphics verdicts superseded. Tank Demo (Mapper 0 PAL) and Tank Demo (Mapper 1 PAL) are region-qualified PASS entries with explicit PAL timing; both Sweet Home partial translations pass the title only. Pinbot (E) is a region-qualified PASS with explicit PAL timing; NTSC remains a graphics failure. A PASS establishes a recognizable title screen, menu or equivalent startup milestone, not full gameplay. Inconclusive results require further investigation. Dump-quality flags do not establish emulator defects; other malformed files may remain in the count. Five non-ROM extras are separately inventoried and excluded. Results combine the historical v1.1 baseline with documented targeted retests through CP025 (v1.2.2.1), not a fresh full sweep. San Guo Zhi now reaches title/menu with the corrected MMC3 CHR-RAM initialization. See [CP025 evidence](docs/CP025_STARTUP_RETESTS.csv), [CP024 evidence](docs/CP024_STARTUP_RETESTS.csv), [CP023 evidence](docs/CP023_STARTUP_RETESTS.csv), [problem ROMs](docs/PROBLEM_ROMS.md), [CP022 retest evidence](docs/CP022_STARTUP_RETESTS.csv), [CP020 retest evidence](docs/CP020_STARTUP_RETESTS.csv), [CP021 MMC3 ROM integrity evidence](docs/CP021_MMC3_INTEGRITY.csv), and [verification history](docs/VERIFICATION_HISTORY.md).

**393 unresolved primary entries**; 1,365/1,406 (97.08%) of the original MMC3 archive pass startup. Dendy timing, mapper 198 and the scoped VS Namco 108 profile remain experimental or partial; full gameplay is not certified. Back up save states before upgrading: state format is now 23, and corrected mapper identities can reject older states.

### Bad ROMs — bad dumps and overdumps (excluded)

| Dump classification | Files | PASS | GRAPHICS_FAIL | LOAD_FAIL | INCONCLUSIVE |
| :--- | ---: | ---: | ---: | ---: | ---: |
| Bad dump only | 2,579 | 1,547 | 126 | 254 | 652 |
| Overdump only | 2,297 | 1,899 | 47 | 4 | 347 |
| Both labels | 54 | 37 | 3 | 0 | 14 |
| **Total excluded** | **4,930** | **3,483** | **176** | **258** | **1,013** |

These catalog-labeled bad ROMs/overdumps are excluded from primary compatibility statistics. Labels are not independent proof of corruption; all original filenames and hashes remain in the [separate excluded-ROM register](docs/COMPATIBILITY.md#excluded-bad-roms-and-overdumps).

**[Browse the complete compatibility register](docs/COMPATIBILITY.md)** — all filenames, hashes, statuses, mapper summaries and testing methodology. For the large table, use GitHub's raw-file view or download the source archive.

To identify your exact ROM:

```bash
sha256sum your-rom.nes
```

## Getting started

### Linux / Ubuntu

For a precompiled release, download the Linux x86-64 ZIP from [Releases](https://github.com/HodgkinsStudios/CipherNES/releases), extract it and run `./run_ciphernes.sh` or `./CipherNES`. Install the SDL2 runtime and optional GTK3 chooser if needed. If your system libraries are older than those used to build the binary, use the source build below.

Download and extract the source archive from [Releases](https://github.com/HodgkinsStudios/CipherNES/releases), or clone the repository. From the source directory:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g-dev libgtk-3-0t64
./build_ubuntu.sh
./run_ciphernes.sh
```

The executable is written to `build/ubuntu/bin/CipherNES`. The build enables LTO by default; set `CIPHERNES_LTO=0` for faster development builds. Code::Blocks users can open `CipherNES_Ubuntu.cbp` and select Release. The runtime-loaded GTK3 native chooser has a `zenity` / `kdialog` fallback.

Open a legally obtained ROM using **File → Load ROM**, or music via **File → Load NSF**. FDS requires a separately supplied, legally obtained 8 KiB BIOS (File → Import FDS BIOS). To boot through Game Genie, use **File → Import Game Genie ROM** and enable **File → Boot NES ROM thru Game Genie** before loading a game. Firmware is not bundled and the toggle defaults off. See the [build guide](docs/BUILDING.md) and [user guide](docs/USER_GUIDE.md).

### Controls

| Action | Default |
| :--- | :--- |
| Display mode cycle | `Esc` |
| Rewind | Hold `R` |
| Fast-forward | Hold `T` |
| Remap input | Configure → Controller Input |
| Zapper | Input → Port 1 / Port 2 → Zapper; mouse aim, left click |
| Family BASIC / Data Recorder | Input → Family BASIC Keyboard / Data Recorder; virtual keyboard, CNT/WAV tapes, transport panel |
| Power Pad / Family Trainer | Input → Port 1 / Port 2 → Power Pad A/B; Port 2 → Family Trainer A/B; remap 12 cells in Configure → Controller Input |

User data is stored under `~/.local/share/HodgkinsStudios/CipherNES/`.

## NSF music player

<p align="center">
  <img src="assets/screenshots/nsf-mixer.png" width="512" alt="Actual CipherNES v1.2 NSF Mix / Analysis interface" />
</p>

The six-tab player supports track selection, original or custom clock/PLAY timing, PCM sample-rate control, creative stereo mixing, seeking, register logs, DMC extraction, live WAV recording and offline batch/stem export. NTSC NSF v1, NSF2 and NSFe playback and all six legacy expansion adapters are implemented; extended formats and expansion sound have focused synthetic coverage, not exhaustive music-file or analog validation. PAL NSF is deferred. No playlists or favorites. See the [player guide](docs/USER_GUIDE.md#nsf-music-player) for controls and limitations.

## Architecture

```text
Linux desktop frontend (SDL2)
             |
       CipherNES core
             |
  CPU / PPU / APU / bus / DMA
             |
   Cartridge boards and FDS
             + NSF playback machine (separate CPU/APU)
```

The frontend manages display, sound devices, input and user-facing tools. Hardware emulation resides in `CipherNES_Core/`, with the native interface declared in `ciphernes_core.h`.

## Documentation

| Document | Reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | Controls, storage, save states and recording |
| [Build guide](docs/BUILDING.md) | Dependencies, compiler options and setup |
| [Architecture](docs/ARCHITECTURE.md) | Hardware modules, mapper implementation and limitations |
| [Accuracy register](docs/ACCURACY.md) | Detailed test ROM results and verification scope |
| [Manual peripheral testing checklist](docs/MANUAL_TEST_CHECKLIST.md) | Historical CP023 procedure retained unchanged for manual acceptance |
| [Game Genie boot](docs/GAME_GENIE.md) | Firmware import, temporary codes, behavior and limitations |
| [Peripheral acceptance](docs/PERIPHERAL_ACCEPTANCE.md) | Scoped real-cartridge tests and limitations |
| [Compatibility](docs/COMPATIBILITY.md) | Complete SHA-256-indexed startup results |
| [Problem ROMs](docs/PROBLEM_ROMS.md) | Exact-hash unresolved startup worklist |
| [Dump quality](docs/DUMP_QUALITY.md) | Separately indexed bad/overdump-labeled originals |
| [Changelog](docs/CHANGELOG.md) | Version history and release notes |
| [Verification history](docs/VERIFICATION_HISTORY.md) | Checkpoint reports and exact-hash retests |

## Acknowledgements

**A huge thank you** to the developers and community behind these invaluable third-party projects and resources. Their work helped make CipherNES what it is today.

| Project | Contribution |
| :--- | :--- |
| [AccuracyCoin](https://github.com/100thCoin/AccuracyCoin) & [TriCNES](https://github.com/100thCoin/TriCNES) — Chris “100th_Coin” Siebert | Independent hardware-accuracy testing and reference behavior for challenging PPU, APU and DMA timing. |
| [AprNes](https://github.com/erspicu/AprNes) — erspicu | Additional behavioral reference for difficult DMC and DMA edge cases. |
| [NESdev](https://www.nesdev.org/wiki/Nesdev_Wiki) — NESdev community | Extensive hardware documentation covering the NES CPU, PPU, cartridge mappers, Famicom Disk System and more. |

Special thanks also go to the authors of independent NES test ROMs and the wider NES emulation and preservation community for sharing their knowledge and research.

For full attribution and licensing information, see [Third-Party Notices](THIRD_PARTY_NOTICES.md).

## License

CipherNES is distributed under the [MIT License](LICENSE). Copyright © 2026 HodgkinsStudios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, Game Genie firmware, BIOS images or compiled executables are included in the source distribution.

Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.

---

<p align="center"><strong>HodgkinsStudios</strong><br />CipherNES · Native NES emulation for Linux</p>
