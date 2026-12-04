<p align="center">
  <img src="assets/brand/ciphernes.png" width="220" alt="CipherNES logo" />
</p>

<h1 align="center">CipherNES</h1>

<p align="center">
  <strong>Hardware-focused NES &amp; Famicom emulation for Linux</strong><br />
  Developed by HodgkinsStudios
</p>

<p align="center">
  <a href="docs/CHANGELOG.md"><img alt="Version 1.1.1" src="https://img.shields.io/badge/version-v1.1.1-2563eb?style=flat-square" /></a>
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

**Version 1.1.1** focuses on a frontend refresh for the Linux build, matching the CipherSMS v0.4 desktop menu layout and visual style while preserving the existing NES emulation core except for the Zapper implementation. It also includes selectable mouse-controlled NES Zapper light-gun support on either controller port and preserves the established ROM-by-ROM startup compatibility register.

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
    <td align="center"><strong>10,783</strong><br />ROM candidates screened</td>
    <td align="center"><strong>81.91%</strong><br />Confirmed startup compatibility (excluding bad dumps/overdumps)</td>
  </tr>
</table>

## Features

| Emulation | Desktop experience |
| :--- | :--- |
| NTSC-oriented CPU, PPU, APU, DMA and interrupt behavior | Keyboard, gamepad and mouse-controlled Zapper support, hot-plugging and remappable controls with refreshed frontend presentation |
| Cartridge mappers and board variants, iNES, NES 2.0 and supported UNIF images | Windowed, aspect-correct fullscreen and stretched fullscreen |
| ZIP ROM loading and battery-backed saves | Five persistent save-state slots, rewind and fast-forward |
| Famicom Disk System support with user-supplied BIOS | Game Genie, TAS input recording, screenshots and video capture |
| Native frame, audio and state API | Native file chooser, per-user configuration, saves and recordings |

Mapper registration does not imply verified support for every board variant. See the [core architecture](docs/ARCHITECTURE.md) for implementation details and known limitations.

## Accuracy

### AccuracyCoin — 147 / 147

All 147 scored tests passed on the released **CipherNES v1.1** core using AccuracyCoin by Chris Siebert. A separate regression run on the v1.1.1 core reproduced the same final results screen at frames 4,800, 5,400 and 6,000 with standard controllers selected.

<p align="center">
  <img src="assets/screenshots/accuracycoin-147-of-147.png" width="512" alt="Actual CipherNES v1.1 AccuracyCoin final results screen: Tests passed 147 / 147" />
</p>
<p align="center"><em>Actual emulator framebuffer · full suite · December 3, 2026</em></p>

| Validation | Result |
| :--- | :--- |
| Scored tests | **147 / 147 passed (100%)** |
| Failed / skipped | 0 / 0 |
| Target | NTSC |
| Core API / state format | 13 / 17 (v1.1.1); 12 / 16 (v1.1 reference) |

<details>
<summary>Reproduction and provenance</summary>

- Original v1.1 reference source: release commit [`db77ef9`](https://github.com/HodgkinsStudios/CipherNES/commit/db77ef9322543b33351a5e0f912c1befecf145be).
- Original v1.1 reference archive SHA-256: `abe3eb5fc04982b2e5ed35d96cd72391c49a31cd11664239422d3cd0b6b29c4d`.
- AccuracyCoin source archive revision: `fa5e13463e497626cc3c460662f9d56a08d75603`.
- Test ROM SHA-256: `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`.
- Linux non-LTO builds, default power-on profile and isolated runtime. The v1.1.1 regression includes the Zapper implementation; standard controllers were selected. Headless API ran 6,000 frames with Start held during frames 301–305 to invoke the full suite. Audio generation was enabled and samples drained.
- Identical final framebuffer at frames 4,800, 5,400 and 6,000. Capture is native 256×240 output enlarged 3× with nearest-neighbor scaling, without retouching.
- Screenshot SHA-256: `4c5992259b15134eb9c694c1a18e7637bb6568502ef3320ba122538b98085b7b`.

</details>

AccuracyCoin is an NTSC hardware-accuracy suite, not a guarantee of complete NES hardware accuracy. The compatibility register is historical; the v1.1.1 AccuracyCoin regression is separate from that startup screening. The Zapper regression uses synthetic tests; commercial light-gun gameplay and analog sensor calibration remain unverified. PAL timing, specialist peripherals, analog video and rare board behaviors remain areas for further verification.

### Extended test ROM baseline — 309 files

| Test ROM result | Files |
| :--- | ---: |
| **PASS** | **174** |
| FAIL | 2 |
| UNVERIFIED | 133 |
| **Total** | **309** |

The December 3, 2026 v1.1.1 baseline includes AccuracyCoin as one ROM (147/147 individual tests), with 174 of 176 scored files passing (98.86%). The two failures are UNIF loader rejections; 133 files remain unverified. This is not an overall hardware-accuracy percentage.

**[Browse the full accuracy register](docs/ACCURACY.md)** — filenames, SHA-256 hashes, individual results, evidence, prerequisites and limitations.

## Compatibility

The completed v1.1 startup screening covers **10,783 original ROM candidates**. Of these, **5,853** have neither a bad-dump nor an overdump label and are included in the primary compatibility chart. Every candidate is identified by filename and SHA-256, allowing exact matching regardless of how a ROM has been renamed.

| Startup result | Count | Share |
| :--- | ---: | ---: |
| **PASS** | **4,794** | **81.91%** |
| GRAPHICS_FAIL | 107 | 1.83% |
| LOAD_FAIL | 18 | 0.31% |
| INCONCLUSIVE | 934 | 15.96% |
| BOOT_FAIL / CRASH / TIMEOUT | 0 | 0.00% |
| **Total** | **5,853** | **100.00%** |

A PASS establishes a recognizable title screen, menu or equivalent startup milestone, not full gameplay. Inconclusive results require further investigation. The primary count does not imply every included ROM is a verified good dump. Five non-ROM extras are separately inventoried and excluded from all ROM counts. These results are inherited from the v1.1 baseline; v1.1.1 has not undergone a new full ROM sweep.

### Bad ROMs — bad dumps and overdumps (excluded)

| Dump classification | Count | PASS | GRAPHICS_FAIL | LOAD_FAIL | INCONCLUSIVE |
| :--- | ---: | ---: | ---: | ---: | ---: |
| Bad dump only | 2,579 | 1,546 | 125 | 254 | 654 |
| Overdump only | 2,297 | 1,899 | 47 | 4 | 347 |
| Both labels | 54 | 37 | 3 | 0 | 14 |
| **Total excluded** | **4,930** | **3,482** | **175** | **258** | **1,015** |

These catalog-labeled bad ROMs or oversized/noncanonical dumps are unsuitable as reliable compatibility references and are excluded from the primary count and percentage. Labels are not independent proof of corrupted cartridge data; neither a PASS nor a failure establishes dump validity or an emulator defect. Files carrying both labels are counted once. Historical results and hashes are retained in the [separate excluded-ROM register](docs/COMPATIBILITY.md#excluded-bad-roms-and-overdumps).

**[Browse the complete compatibility register](docs/COMPATIBILITY.md)** — all filenames, hashes, statuses, mapper summaries and testing methodology. For the large table, use GitHub's raw-file view or download the source archive.

To identify your exact ROM:

```bash
sha256sum your-rom.nes
```

## Getting started

### Linux / Ubuntu

Download and extract the source archive from [Releases](https://github.com/HodgkinsStudios/CipherNES/releases), or clone the repository. From the source directory:

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g libgtk-3-0
./build_ubuntu.sh
./run_ciphernes.sh
```

The executable is written to `build/ubuntu/bin/CipherNES`. The build enables LTO by default; set `CIPHERNES_LTO=0` for faster development builds. Code::Blocks users can open `CipherNES_Ubuntu.cbp` and select Release. The runtime-loaded GTK3 native chooser has a `zenity` / `kdialog` fallback.

Open a legally obtained ROM using **File → Load ROM**. FDS requires a separately supplied, legally obtained 8 KiB BIOS (File → Import FDS BIOS). See the [build guide](docs/BUILDING.md) and [user guide](docs/USER_GUIDE.md).

### Controls

| Action | Default |
| :--- | :--- |
| Display mode cycle | `Esc` |
| Rewind | Hold `R` |
| Fast-forward | Hold `T` |
| Remap input | Configure → Controller Input |
| Zapper | Input → Port 1 / Port 2 → Zapper; mouse aim, left click |

User data is stored under `~/.local/share/HodgkinsStudios/CipherNES/`.

## Architecture

```text
Linux desktop frontend (SDL2)
             |
       CipherNES core
             |
  CPU / PPU / APU / bus / DMA
             |
   Cartridge boards and FDS
```

The frontend manages display, sound devices, input and user-facing tools. Hardware emulation resides in `CipherNES_Core/`, with the native interface declared in `ciphernes_core.h`.

## Documentation

| Document | Reference |
| :--- | :--- |
| [User guide](docs/USER_GUIDE.md) | Controls, storage, save states and recording |
| [Build guide](docs/BUILDING.md) | Dependencies, compiler options and setup |
| [Architecture](docs/ARCHITECTURE.md) | Hardware modules, mapper implementation and limitations |
| [Accuracy](docs/ACCURACY.md) | AccuracyCoin and SHA-256-indexed test ROM baseline |
| [Compatibility](docs/COMPATIBILITY.md) | Complete SHA-256-indexed startup results, with bad ROMs separated |
| [Changelog](docs/CHANGELOG.md) | Version history and release notes |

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

CipherNES is distributed under the [MIT License](LICENSE). Copyright © 2026 HodgkinsStudios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, BIOS images or compiled executables are included in the source distribution.

Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.

---

<p align="center"><strong>HodgkinsStudios</strong><br />CipherNES · Native NES emulation for Linux</p>
