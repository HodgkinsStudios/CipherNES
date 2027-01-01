<p align="center">
  <img src="assets/brand/ciphernes.png" width="144" alt="CipherNES logo" />
</p>
<h1 align="center">CipherNES</h1>
<p align="center"><strong>NES and Famicom emulation for Linux</strong><br />C++17 / SDL2</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases"><img alt="Version v0.4.2 development" src="https://img.shields.io/badge/development-v0.4.2-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="docs/ACCURACY.md"><img alt="AccuracyCoin 147 of 147" src="https://img.shields.io/badge/AccuracyCoin-147%2F147-16803c?style=flat-square" /></a>
  <a href="LICENSE"><img alt="CipherNES source MIT license; separate MiloGB notice" src="https://img.shields.io/badge/CipherNES%20license-MIT-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.1"><strong>v0.4.1 pre-release packages</strong></a> ·
  <a href="docs/USER_GUIDE.md">User guide</a> ·
  <a href="docs/UI_GUIDE.md">UI guide</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="docs/CHANGELOG.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

CipherNES is an NES and Famicom emulator for Linux written in C++17 with an SDL2 frontend.

| AccuracyCoin (NTSC) | ROM-free regressions | Startup compatibility |
| :---: | :---: | :---: |
| **147 / 147** | **193 / 193** in scope | **94.01%** of evaluated images |

**Current source:** v0.4.2 development. The previous published version is v0.4.1 pre-release. Experimental [Demo Boy II support](docs/DEMO_BOY_II.md), including its own firmware-gated sidebar workspace, independently imported GB library, GB ZIP selection and per-game GB artwork, is developed separately from the qualified NES feature set. See the [v0.4.1 release page](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.1) for Linux x86-64 and source packages and checksums.

Version 0.4.1 includes TAS Studio with corrected FM2 synchronization, BK2 imports and region-paced transport, custom RGB palettes, optional sprite-limit removal, expanded hardware diagnostics and experimental NTSC CPU/PPU clock alignment.

The v0.4 series introduces the redesigned desktop workspace and accuracy-preserving performance improvements. The optional profile-guided build reduced median CPU time by 10.9–26.8% on twelve measured workloads relative to the ordinary v0.4 development build. Native-speed forward and rewind diagnostics presented all 7,680 measured frames at approximately the original console cadence. See [performance and qualification](docs/PERFORMANCE_PERF005.md) for the test scope, exact results and hardware limitations.

Version 0.4.1 also expands cartridge mapper and board support, improves FDS disk handling, adds exact-hash compatibility profiles and supports selected specialized hardware startup paths. See the [changelog](docs/CHANGELOG.md) for details.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| NTSC NES/Famicom; experimental PAL and Dendy | Keyboard/gamepad remapping and fullscreen modes |
| Broad mapper support; iNES, NES 2.0 and supported UNIF | ZIP loading, battery saves, save states, rewind and TAS Studio (.cntas, .cnmovie, .ci, .fm2, .bk2) |
| Famicom Disk System (user-supplied BIOS) | Zapper, Power Pad, Family Trainer, Family BASIC, Data Recorder, Vaus, Miracle Piano, Party Tap, SNES controllers and supported mice |
| Vs. arcade boards and paired DualSystem | Cabinet coins, service/DIP settings and four-port input |
| NTSC NSF, NSF2, NSFe and legacy expansion audio | Audio visualization, mixing, WAV/stem export, screenshots and AVI recording |
| Exact-hash compatibility profiles | Optional Game Genie firmware and codes |

### Desktop workspace

- **Direct sidebar navigation:** Home, Game Library, NSF Library, Demo Boy II, System, Speed, Save States, capture, Audio, input, Cheats, Data Recorder, TAS, Arcade, Performance and Preferences. Fullscreen controls suspend and resume the current game without unloading it.
- **Local libraries:** exact-image indexing, covers/cartridge/title/screenshot artwork, favourites, persistent grid/list filters, recent history and presentation profiles. [Artwork ZIP packs](docs/ARTWORK_PACK_FORMAT.md) support batch import and validation.
- **Demo Boy II (experimental):** on Linux x86-64 with the separately attributed MiloGB 0.1.0 DMG assembly core, import your verified original firmware in **Preferences → Firmware**, then open GB files through the dedicated Demo Boy II tab. Manage GB folders only in **Preferences → GB Library**. Normal NES loading and tools remain independent. The paired scheduler uses a reduced-overhead observed-step bridge and windowed gameplay caches only unchanged desktop chrome; no guest frames or audio are skipped. [Workspace guide](docs/DEMO_BOY_II_WORKSPACE.md) · [performance and measurements](docs/DEMO_BOY_II_PERFORMANCE.md) · [qualification and limits](docs/DEMO_BOY_II_QUALIFICATION.md).
- **Session tools:** thumbnail save manager, optional clean-close recovery, configurable rewind, frame stepping, raw/displayed screenshots, input diagnostics and host performance monitoring.
- **Unified input and appearance:** select **Input Configuration → Controllers** or **Expansion** for device-specific mapping. Dark, light, system and high-contrast appearances follow the shared [Cipher design system](docs/CIPHER_DESIGN_SYSTEM.md).
- **Home-console controller hardware:** explicit NES-101 and HVC-001 controller I/O models, a four-logical-pad Four Score adapter and digital Famicom microphone contact. See [controller hardware and limitations](docs/CONTROLLER_HARDWARE.md).
- **Virtual cartridge replacement:** the source supports explicitly confirmed, stable-power replacement of supported virtual cartridges during RAM-resident diagnostic execution, with a distinct ephemeral timeline. See [operation and limits](docs/VIRTUAL_CARTRIDGE.md).
- **Sprite-limit removal:** Preferences → Video → Remove sprite limit (RGB) reduces hardware-limit flicker on supported ordinary NES/Famicom cartridges without changing PPU state or bus timing. Off by default. [Video enhancements](docs/VIDEO_ENHANCEMENTS.md).
- **Custom RGB palettes:** Import 64-color or 512-color raw RGB .pal files in Preferences → Palette (next to Video). Toggle custom colors without changing hardware emulation. [Palette guide](docs/VIDEO_ENHANCEMENTS.md).
- **TAS Studio:** Record or edit both controllers’ inputs on one timeline beside the game. Play at the cartridge’s nominal cadence, step either direction, seek, undo edits, and save or export without touching the normal game’s battery. Continuous transport caches editor chrome separately from live game frames; no guest row is skipped. CI, FM2, BK2 and older native projects remain readable; protected takes are edited as separate copies. [Studio handbook](docs/TAS_STUDIO.md) · [56.839-second TAS replay](docs/TAS_VICTORY.md) · [native format](docs/TAS_FORMAT.md) · [validation](docs/TAS_STUDIO_VALIDATION.md).

Explore the [UI guide](docs/UI_GUIDE.md), [desktop qualification](docs/UI_OVERHAUL_PROGRESS.md) and [extended input guide](docs/EXTENDED_INPUT.md).

## Hardware accuracy

<p align="center"><img src="assets/screenshots/accuracycoin-147-of-147.png" width="480" alt="Historical AccuracyCoin reference showing 147 of 147 tests passed" /></p>

| Diagnostic collection | Pass | Fail | Load rejected | Manual pending | Unverified | Total |
|---|---:|---:|---:|---:|---:|---:|
| Primary (NTSC-focused) | 271 | 4 | 0 | 0 | 14 | 289 |
| PAL | 15 | 1 | 0 | 0 | 0 | 16 |
| FDS | 2 | 0 | 0 | 0 | 0 | 2 |
| Extended diagnostics | 72 | 3 | 1 | 50 | 0 | 126 |
| Generated timing fixtures | 279 | 0 | 0 | 0 | 0 | 279 |
| **Total** | **639** | **8** | **1** | **50** | **14** | **712** |

*Pass includes 336 recorded PASS and 303 scoped PASS results. Scoped results meet documented criteria for the tested profile or configuration; they do not imply complete physical hardware validation. Each diagnostic image is counted once by its SHA-256 hash.*

All **147/147** scored AccuracyCoin tests passed in strict mode and enabled-but-unlisted Compatibility Mode, with matching reference RAM and framebuffer hashes. The current TAS Studio development build also passed:

- 192/192 configured native regressions.
- 38/38 desktop Studio checks, 48 exact active-render comparisons, 385 session assertions and 212 neighbor-cache comparisons.
- Exact reference FM2 RAM streams across all 6,056 executed intervals in both supported startup origins.

See [TAS Studio qualification](docs/TAS_STUDIO_VALIDATION.md), [core qualification](docs/CP007_QUALIFICATION.md) and [video-enhancement validation](docs/ACCURACY.md#v041-development--video-presentation-options) for the measured scope and earlier results.

The table combines the recorded results for **712 unique diagnostic ROM, NSF and FDS images**, including generated timing fixtures. It deduplicates the original 310 file entries (307 unique hashes), 135 extended diagnostic identities (126 additional hashes), and 284 measured-timing fixture identities (279 additional hashes). Counts retain the original register's recorded verdict when an identical image appears in a later register; the later configurations remain documented separately. These are cumulative documented results, not a fresh complete sweep or a universal hardware-accuracy percentage. The screenshot is from an earlier verified build. [Combined image register (CSV)](docs/DIAGNOSTIC_IMAGE_REGISTER.csv) · [Counting method and evidence](docs/ACCURACY.md#combined-diagnostic-image-register).

The separate [extended diagnostic baseline](docs/NEW_TEST_BASELINE.md) covers 135 executable identities and 145 initial configuration runs. Including six subsequent scoped hardware configurations, the [extended diagnostic results](docs/NEW_TEST_PROGRESS.md) now account for 151 configuration runs: 52 PASS, 43 scoped PASS, 2 native matches, 3 deferred alternative-revision failures, 1 deliberate geometry rejection and 50 manual/acoustic measurements. RAMBO-1 passes 65/65 actual guest checks; Holy Mapperel passes 34/35 fixtures. All 19 previous virtual replacement dependencies have operational paths, not 19 full passes. The six additional virtual console/controller configurations use already-counted images. The optional [measured NTSC cold alignment](docs/NTSC_CLOCK_ALIGNMENT.md) matches all 1,106 formerly unavailable authored phase configurations and four separately measured 147/147 AccuracyCoin runs. Legacy remains default, with dual strict/enabled-unlisted 147/147 and 192/192 native configured regressions. [Exact file register](docs/NEW_TEST_CURRENT_FILES.csv) · [Phase register](docs/NEW_TEST_PHASE_RESULTS.csv) · [Deferred physical scope](docs/NEW_TEST_DEFERRED_SCOPE.csv). This is current-model digital/visual evidence, not acoustic fidelity or complete alternate-hardware compatibility.

[Primary test ROM register](docs/ACCURACY.md#full-primary-test-rom-register) · [NTSC results (CSV)](docs/TEST_ROM_RESULTS.csv) · [Core architecture](docs/ARCHITECTURE.md)

## Compatibility

The compatibility register contains **15,903 unique ROM images**, of which 15,896 have a startup/classification verdict and 7 remain UNVERIFIED. The collection is not exhaustive; additional games, revisions, regional releases, translations and homebrew may remain untested.

| Status | ROMs | Share of inventory |
| --- | --- | --- |
| PASS | 14,944 | 93.97% |
| GRAPHICS_FAIL | 12 | 0.08% |
| LOAD_FAIL | 7 | 0.04% |
| BAD_ROM | 641 | 4.03% |
| INCONCLUSIVE | 130 | 0.82% |
| HARDWARE_INCOMPATIBLE | 162 | 1.02% |
| UNVERIFIED | 7 | 0.04% |
| **Total** | **15,903** | **100.00%** |

- **94.01%** of evaluated identities pass (14,944 / 15,896).
- **97.96%** of evaluated identities pass when proven defective originals are excluded (14,944 / 15,255).
- **149 unresolved evaluated identities** and **7 unverified originals** remain.

A pass indicates a title screen, menu or independently corroborated startup equivalent, including intentional audio-only and diagnostic programs. These results do not establish full-game playability. ROMs are counted by unique SHA-256 hash; non-ROM files are excluded. Controller and device routes establish headless startup compatibility, not desktop or physical-hardware validation. Historical sweep methods, per-image observations and previous results are documented in the [startup evidence archive](docs/STARTUP_EVIDENCE_INDEX.md).

[Unverified ROM queue](docs/ROM_UNVERIFIED.csv)

### Optional compatibility mode

Compatibility Mode is disabled by default. Optional startup interpretations for 147 exact ROM hashes and byte lengths are listed under Preferences → Compatibility. ROM files and strict compatibility results remain unchanged. [All exact profiles](docs/COMPATIBILITY_PROFILES.csv). Twenty of these profiles cover separately selected VT02/VT03 or legacy Waixing video modes; incomplete hardware and peripheral support remain explicitly scoped.

[Complete compatibility register](docs/COMPATIBILITY.md) · [Remaining cases](docs/REMAINING_STARTUP.md) · [Hardware-incompatible evidence](docs/HARDWARE_INCOMPATIBLE.csv) · [Detailed startup evidence and history](docs/STARTUP_EVIDENCE_INDEX.md)

## Getting started

### Download

Visit the [v0.4.1 pre-release page](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.1) for the Linux x86-64 archive and its checksum. Extract the archive, install the runtime dependencies and run the launcher.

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
- Core API 26. Legacy state formats v28–31 remain; extended input v32, RAMBO-1 v33, and optional controller hardware v34 require matching topology. Measured NTSC clock mode has no supported state/movie/rewind representation. Close and select Legacy for those features. Back up saves and states before upgrading. Paired states use a separate format.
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

[Core and expanded compatibility qualification](docs/CP007_QUALIFICATION.md). The [historical verification index](docs/README.md#expanded-compatibility-qualification) provides the earlier reports.

## Reporting issues

Please include the CipherNES version, Linux distribution, timing region, ROM SHA-256, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/CipherNES/issues) first. Do not attach copyrighted ROMs or firmware.

## Acknowledgements

Thanks to the following projects and contributors:

| Project | Contribution |
| :--- | :--- |
| [AccuracyCoin](https://github.com/100thCoin/AccuracyCoin) & [TriCNES](https://github.com/100thCoin/TriCNES) — Chris “100th_Coin” Siebert | Hardware tests and PPU, APU and DMA timing references. |
| [AprNes](https://github.com/erspicu/AprNes) — erspicu | DMC and DMA behavior reference. |
| [NESdev](https://www.nesdev.org/wiki/Nesdev_Wiki) — NESdev community | NES hardware and cartridge documentation. |
| [RATNES](https://github.com/mikolalysenko/ratnes) — Mikola Lysenko | Additional test ROM sources and an independent reference for TAS replay verification. |

Special thanks to the developers and maintainers of all test ROMs and diagnostic suites used to validate CipherNES. Their work is invaluable to emulator accuracy and hardware research.

Thanks also to the NES preservation community.

For full attribution and licensing information, see [Third-Party Notices](THIRD_PARTY_NOTICES.md).

## License

CipherNES-authored source and documentation are distributed under the [MIT License](LICENSE). Copyright © 2026 Jacob Hodgkins (HodgkinsStudios). The separately authored, embedded [MiloGB component](vendor/MiloGB/NOTICE.md) has its own copyright notice and is not separately licensed by the CipherNES MIT grant. See [third-party notices](THIRD_PARTY_NOTICES.md). No commercial game ROMs, external test-ROM binaries, Game Genie or Demo Boy II firmware, BIOS images or compiled executables are included in the source distribution.

Nintendo, NES and Famicom are trademarks of their respective owners. CipherNES is an independent project and is not affiliated with or endorsed by Nintendo.
