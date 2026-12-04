<p align="center">
  <img src="assets/brand/ciphernes.png" width="360" alt="CipherNES — HodgkinsStudios NES emulator logo" />
</p>

<h1 align="center">CipherNES</h1>

<p align="center">
  <strong>A native NES / Famicom emulator focused on hardware accuracy.</strong><br />
  One emulation core. Linux desktop frontend. Hardware-oriented implementation.
</p>

<p align="center">
  <img alt="Version 1.1" src="https://img.shields.io/badge/version-1.1-2563eb" />
  <img alt="License MIT" src="https://img.shields.io/badge/license-MIT-22c55e" />
  <img alt="Primary timing NTSC" src="https://img.shields.io/badge/timing-NTSC-64748b" />
  <img alt="Platform Linux" src="https://img.shields.io/badge/platform-Linux-0f172a" />
</p>

<p align="center">
  <a href="#features">Features</a> ·
  <a href="#getting-started">Getting started</a> ·
  <a href="#accuracy-and-validation">Accuracy</a> ·
  <a href="#compatibility">Compatibility</a> ·
  <a href="#documentation">Documentation</a> ·
  <a href="#license">License</a>
</p>

---

## v1.1 — Linux-only release

CipherNES returns to a Linux-only source distribution, with a cleaned native build and a complete fresh startup compatibility register. The CPU, PPU, APU and mapper implementations used for the sweep are preserved. See [release notes](docs/CHANGELOG.md).

## Features

| Area | Included functionality |
| --- | --- |
| **Emulation** | NTSC-targeted CPU, PPU, APU, DMA, interrupts and cartridge-board behavior |
| **Games** | iNES / NES 2.0, supported UNIF and ZIP containers, battery-backed saves |
| **Disk support** | Famicom Disk System with a separately supplied BIOS (firmware not included) |
| **Controls** | Keyboard and gamepad, hot-plugging and remappable inputs |
| **Video** | Windowed, aspect-correct fullscreen and stretched fullscreen |
| **Convenience** | Save/load states, rewind, fast-forward and Game Genie |
| **Advanced** | Input recording (TAS), screenshots, capture utilities and reusable native core API |

Mapper registration is not equivalent to verified compatibility with every board variation. See the [architecture](docs/ARCHITECTURE.md) and [compatibility register](docs/COMPATIBILITY.md) for coverage details.

## Getting started

### Ubuntu / Linux

```bash
sudo apt update
sudo apt install -y build-essential libsdl2-2.0-0 zlib1g zenity
./build_ubuntu.sh
./build/ubuntu/bin/CipherNES
```

Load a legally obtained ROM through **File → Open**. The `run_ciphernes.sh` launcher is also available after building. `kdialog` can replace `zenity` on appropriate desktops. For Code::Blocks, open `CipherNES_Ubuntu.cbp` and select Release. See [building](docs/BUILDING.md).

### Default controls

| Action | Default |
| --- | --- |
| Cycle windowed / fullscreen / stretched fullscreen | `Esc` |
| Rewind (hold) | `R` |
| Fast-forward (hold) | `T` |
| Configure controllers | **Configure → Controller Input** |

## Accuracy and validation

The previous published v1.0.2 README recorded 147/147 AccuracyCoin passes and 197 PASS, 7 FAIL and 70 UNVERIFIED NTSC test-ROM verdicts. These are historical results, **not fresh v1.1 accuracy-suite runs**. The v1.1 source is derived from the CP056 core used in the completed CP067 startup sweep. PAL timing, specialist controllers, analog composite video and some PPU/mapper cases remain incompletely verified.

## Compatibility

The fresh sweep accounted for all **10,783 original ROM candidates**, including variants, hacks, diagnostics, questionable dumps and nonstandard headers. Five non-ROM extras are excluded from the compatibility denominator.

| Startup status | ROMs |
| --- | ---: |
| **PASS** | **8,276** |
| GRAPHICS_FAIL | 282 |
| LOAD_FAIL | 276 |
| INCONCLUSIVE | 1,949 |
| BOOT_FAIL / CRASH / TIMEOUT | 0 |
| **Total** | **10,783** |

**76.75% confirmed startup compatibility** in the recorded sweep. PASS means a verified title screen, menu or equivalent startup milestone, not complete gameplay. Inconclusive entries are not passes; dump-quality flags are not proof of emulator defects.

**[Complete compatibility chart — every tested filename, SHA-256 and status](docs/COMPATIBILITY.md).** Use `sha256sum your-rom.nes` to match the exact original bytes. The complete table is large; if the repository preview truncates it, open the raw Markdown file or download the source archive. Results remain those of the CP056/CP067 baseline; the release cleanup does not constitute a new full sweep.

## Documentation

| Guide | Contents |
| --- | --- |
| [User guide](docs/USER_GUIDE.md) | Controls, file loading, saves and runtime behavior |
| [Building](docs/BUILDING.md) | Linux toolchain and source build |
| [Architecture](docs/ARCHITECTURE.md) | Core, hardware modules and mapper scope |
| [Compatibility](docs/COMPATIBILITY.md) | Complete ROM table, methodology, status and quality summary |
| [Release notes](docs/CHANGELOG.md) | What's included in v1.1 |

## License

CipherNES source code is distributed under the [MIT License](LICENSE). Copyright © 2026 HodgkinsStudios. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, third-party test-ROM binaries, FDS firmware, save files or compiled releases are included in this source distribution.

*Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.*
