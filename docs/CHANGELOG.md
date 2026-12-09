# CipherNES release notes

Published releases are listed newest first. Historical development evidence is retained in expandable sections and the [verification history](VERIFICATION_HISTORY.md). See [GitHub Releases](https://github.com/HodgkinsStudios/CipherNES/releases) for downloadable artifacts.

## v1.2.2.1

- Incorporates CP008–CP025: MMC3/MMC6 and Action 53 memory geometry, mapper 34 extended BNROM, SS88006 RAM/IRQ, NROM CHR RAM, T9552 address scrambling and standard MMC3 CHR-RAM startup mapping.
- Scoped mapper 198 Waixing-F support for three verified Tenchi title screens; scoped VS Namco 108 (mapper 206), RGB PPU, motherboard RAM and serial Zapper for Freedom Force attract mode; experimental manual Dendy timing.
- Compatibility: **5,460/5,853 (93.29%)**, +148 since v1.2.2; 50 graphics failures, 18 load failures and 325 inconclusive (393 unresolved). MMC3 archive: 1,365/1,406 (97.08%), 41 unresolved. Historical screening plus targeted retests, not a full gameplay sweep.
- CP025 evidence: exact 147/147 AccuracyCoin and 60/60 ROM-free regressions; diagnostic counts unchanged. API 20, state format 23. Back up old states; corrected mapper identities may reject them, and actual legacy-file migration is not certified. Dendy physical hardware, full arcade controls and first Tenchi post-Start graphics remain unresolved or unverified.
- Linux x86-64 source and binary release with checksums; no ROMs or BIOS bundled. See [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md), [verification history](VERIFICATION_HISTORY.md) and [user guide](USER_GUIDE.md).

<details>
<summary>Development history (CP008–CP025)</summary>

### Development CP025

- Verified VS Namco 108 profile (mapper 206), RGB palette, four-screen motherboard RAM, mirrored work RAM, and serial lightgun reports. One new startup PASS: Freedom Force (VS). All 60 ROM-free regressions and exact AccuracyCoin; full cabinet input/play remains unverified.

### Development CP024

- Third Chinese Tenchi variant identified as compatible with mapper 198 from shared PRG banks and controlled runtime tests; exact stored-image metadata normalization only, one new title/menu PASS. First variant post-Start graphics corruption unresolved; 59/59 ROM-free regressions and exact AccuracyCoin.

### Development CP023

- Experimental distinct Dendy timing (manual region selection, 312 lines, 3 PPU dots/CPU cycle, delayed vblank), additive API20 timing functions, state format 23.
- Standard 8 KiB MMC3 CHR-RAM deterministic initial mapping; one original ROM title/menu PASS, 103 matched startup controls, 59/59 ROM-free tests, exact AccuracyCoin. No full gameplay certification.

### Development CP022

- Added scoped 640 KiB mapper 198 Waixing-F support and exact legacy header normalization; two verified original-ROM title passes, 58/58 ROM-free regressions and exact AccuracyCoin. Gameplay remains unverified.

### Previous local CP021

- Added a separate forensic MMC3 integrity register for all 46 remaining primary problems, with exact historical catalogue identities, external hardware metadata and local byte-level evidence. No startup status, exclusion policy or core change.

### Previous local CP020

- Capcom OST functional player startup verified, one confirmed CHR dump graphics defect and two IRQ-sensitive modified ROMs diagnosed. No retained core changes.

### Previous local CP019

- Six additional verified MMC3 title/menu startup passes, using dense extended sampling. No retained core changes.

### Previous local CP018

- All 61 remaining primary MMC3 problem ROMs retested; eight new verified startup passes; no core changes.

### Previous local CP017

- 19 additional verified problem ROM startup gains; no core changes.

### Previous local CP016

- 18 additional verified problem ROM startup gains; no core changes.

### Previous local CP015

- Nine additional verified problem ROM startup gains; no core changes.

### Previous local CP014

- 17 verified problem ROM startup gains; no core changes.

### Previous local CP013

- Explicit mapper 4:5 T9552 address scrambling, mirrored control register, state migration.
- King's Quest V and Kabuki US extended startup verification gains; 57/57 ROM-free regressions and exact 147/147 AccuracyCoin.

### Previous local CP012

- NROM explicit NES 2.0 volatile CHR RAM geometry and physical mirroring; absent CHR RAM undriven, oversized geometry rejected. Legacy iNES behavior preserved.
- 56/56 ROM-free regressions, exact AccuracyCoin reference, three startup verification gains from 119 unresolved NROM images.

### Previous local CP011

- SS88006 mapper 18 PRG RAM geometry and $9002 access/write protection; IRQ asserted on borrow rather than on zero; tagged latch in unused state byte bits with old-state fallback.
- 55/55 ROM-free regressions, exact 147/147 AccuracyCoin. 26 startup verification gains; all 19 primary mapper18 images now have recorded startup passes.

### Previous local CP010

- Optional mapper34 NES 2.0 PRG RAM, NINA register overlay independent of RAM, oversize BNROM full latch and widened bank count.
- 54/54 ROM-free regressions, exact 147/147 AccuracyCoin. 15 new startup passes (one hardware fix; 14 verification gains).

### Previous local CP009

- Action 53 explicit NES 2.0 volatile CHR RAM and optional PRG RAM geometry, physical aliasing and absent-memory behavior; configured geometry retained on state restoration.
- 53/53 ROM-free regressions and exact 147/147 AccuracyCoin on both builds; test28 failure #2 unchanged. 14 startup verification gains, 5,331/5,853 (91.08%). No commercial hardware-caused fix established.

### Previous local CP008

- MMC3 extended bank-count arithmetic and full-width fixed bank indices; MMC6 non-mutating inspection reads reproduce RAM zero/open-bus behavior. State format unchanged.
- 53/53 ROM-free regressions; exact AccuracyCoin 147/147. 17 primary MMC3 images tested against both cores, five verification gains; 5,317/5,853 (90.84%). Nine diagnostic images tested under 13 profiles per build; verdicts unchanged.

</details>

## v1.2.2

### Hardware improvements

- Add partial VS UniSystem support: mapper 99 PRG/CHR socket decoding, mirrored arcade RAM, fixed motherboard mirroring and idle inputs; RGB PPU palettes, emphasis/grayscale, RGB frame timing and 2C05 signatures/register routing.
- Correct exact legacy VS Super Mario Bros., Ninja Jajamaru Kun, VS Platoon (Sunsoft-3) and VS Top Gun (UNROM) board profiles. These images now have verified clean startup milestones. No ROM binaries are changed or distributed.
- Correct NES 2.0 MMC1 volatile CHR RAM geometry and standard MMC3 PRG address-line masking; retain the established extended legacy-clone behavior.
- Implement FFE mapper 6/8 writable PRG DRAM, write protection, reset semantics and state migration. No commercial startup fix has yet been demonstrated for that change.
- Extend startup probes with optional repeated Start input and frame sampling. API 20 and game-state format 22 remain unchanged; keep backups of older VS states.

### Verification and compatibility

- AccuracyCoin: **147/147**, exact native 6,000-frame NTSC framebuffer reference. **53/53** ROM-free regression executables at CP006 and the clean release-preparation rebuild.
- Primary startup compatibility: **5,312/5,853 (90.76%)**, up 234 passes from 5,078/5,853 (86.76%) in v1.2.1. Remaining: 50 GRAPHICS_FAIL, 18 LOAD_FAIL, 473 INCONCLUSIVE. All 10,783 ROM identities retained; 4,930 bad/overdump-labeled entries counted separately. Most gains are extended verification, not distinct core fixes.
- External diagnostic register: 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292); PAL 11 PASS, 1 FAIL, 4 UNVERIFIED (16); FDS 2 UNVERIFIED. These cumulative counts are not a fresh full sweep; CP006 re-exercised 12 diagnostics without changing their verdicts.
- Startup PASS means recognizable expected title/menu/equivalent, not full gameplay. VS cabinet inputs, protection, shared RAM/dual systems, physical peripherals, analog behavior, remaining diagnostic failures and broad gameplay remain unverified or incomplete.
- Linux x86-64 distribution and clean source; no ROMs or BIOS files bundled. See [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md), [user guide](USER_GUIDE.md) and [verification history](VERIFICATION_HISTORY.md).

<details>
<summary>Development history (CP001–CP006)</summary>

### v1.2.2 — development CP006

- VS UNROM arcade profile, RC2C05-04 metadata for exact VS Top Gun legacy image; clean arcade title now verified.
- 53/53 internal regressions; added VS UNROM and dedicated FFE6/8 soft-reset assertions.
- 19 primary startup promotions, 5,312/5,853 (90.76%); 62 problem images, 94 commercial executions including two controls.
- Exact 147/147 AccuracyCoin; 12 additional diagnostic images retested, verdicts unchanged.
- See [CP006 report](CP006_REPORT.md).

### v1.2.2 — development CP005

- FFE6/8 writable PRG DRAM, protection, hard reset and old-state migration; expanded synthetic regression.
- Optional repeated Start startup probe with samples every 60 frames.
- 60 primary startup promotions, 5,293/5,853 (90.43%); 186 distinct problem images, 225 completed executions.
- 52/52 internal regressions, exact 147/147 AccuracyCoin reference.
- See [CP005 report](CP005_REPORT.md).

### v1.2.2 — development CP004

- VS Sunsoft-3 fixed motherboard four-screen VRAM, RGB profile and exact legacy VS Platoon board metadata; new ROM-free regression.
- 58 primary startup promotions; 5,233/5,853 (89.41%). 146 primary exact-hash problem ROMs plus four controls; 194 executions.
- 52/52 internal regressions, exact 147/147 AccuracyCoin reference; no full external diagnostic resweep.
- See [CP004 report](CP004_REPORT.md).

### v1.2.2 — development CP003

- NES 2.0 MMC1 CHR RAM geometry and standard MMC3 PRG address-line behavior; two new regression executables.
- 93 primary startup promotions; 5,175/5,853 (88.42%). 404 distinct exact-hash ROMs, 551 executions.
- 51/51 internal regressions, exact 147/147 AccuracyCoin reference; no full external diagnostic resweep.
- See [CP003 report](CP003_REPORT.md).

### v1.2.2 — development CP002

- Scoped VS RGB PPU variants, grayscale/emphasis and 2C05 register behavior; exact legacy metadata where known.
- Four primary and one excluded startup passes, one new confirmed graphics failure; 5,082/5,853 primary passes (86.83%).
- 49/49 internal regression executables and exact 147/147 AccuracyCoin reference; external diagnostic register unchanged.
- 167 distinct ROMs retested, no full commercial resweep; [CP002 report](CP002_REPORT.md).

### v1.2.2 — development CP001

- Correct mapper 99 PRG sockets and CHR open-bus/latch behavior; explicit VS UniSystem cartridges use four-screen mirroring, mirrored dedicated RAM and scoped idle input bits.
- Three formerly blank VS Super Mario Bros. images reach recognizable titles but RGB palettes remain incorrect; five inconclusive startup verdicts refined to GRAPHICS_FAIL (three primary, two excluded). No new clean PASS.
- 48/48 ROM-free regression executables and exact 147/147 AccuracyCoin reference; external diagnostic register unchanged.
- Local checkpoint only; no GitHub publishing. See [CP001 report](CP001_REPORT.md).

</details>

## v1.2.1

### Peripherals and desktop

- NES Power Pad and Famicom Family Trainer sides A/B, twelve simultaneous sensors and remapping. Family BASIC 72-key keyboard, virtual keys, digital Data Recorder with CNT1 and WAV interchange.
- Optional authentic Game Genie firmware boot: hash-verified user import, three temporary code slots layered above enabled persistent cheats, no firmware bundled. Original TAS unchanged; boot sessions cannot record/play legacy TAS.
- API 20 and save-state format 22; keep backups of previous states.

### Hardware accuracy and completeness

- Extended UxROM and AxROM bank selection, AxROM trainer/declared RAM, explicit MMC3 MC-ACC IRQ prescaler, MMC1 hardwired nametable variant, MMC2/MMC4 CHR latch timing and RAM decode.
- Rendering-time PPUDATA scrolling, legacy Sachen CHR image layout, exact fixed-mirroring and MMC1 metadata corrections, NeCo/WIN legacy header handling, Sunsoft-3 IRQ acknowledge decoding and non-mutating Namco 163 inspection.
- Opt-in CPU/PPU/mapper tracing and external reference replay harnesses for diagnosing remaining failures.

### Validation and limitations

- 147/147 AccuracyCoin, exact reference hash; 47 ROM-free regression executables; scoped Game Genie, peripheral and controller acceptance. Release preparation repeats the exact AccuracyCoin run, all 47 regressions and eight frontend acceptance runs. Historical NSF results unchanged.
- 5,078/5,853 recorded startup passes (86.76%), 50 GRAPHICS_FAIL, 18 LOAD_FAIL, 707 INCONCLUSIVE; 4,930 excluded dump-label entries and all 10,783 exact identities retained. Compared with v1.2: +268 passes, 45 fewer graphics failures and 223 fewer inconclusive entries.
- Primary diagnostic register: 227 PASS, 9 FAIL, 1 LOAD_FAIL, 55 UNVERIFIED (292); PAL 11 PASS, 1 FAIL, 4 UNVERIFIED; FDS two UNVERIFIED. Cumulative, not a fresh full sweep.
- Physical hardware, analog timing/output, broad Game Genie gameplay, cross-version real states and full gameplay remain outstanding. See [Accuracy](ACCURACY.md), [Compatibility](COMPATIBILITY.md) and [User guide](USER_GUIDE.md).

## v1.2

### NSF music player

- Add standard NTSC NSF v1, NSF2 and NSFe playback, bank switching, header-defined default tracks and extended labels/time/fade metadata; model NSF2 IRQ and non-returning INIT/PLAY modes.
- Reuse six legacy expansion synthesis adapters (VRC6, VRC7, FDS, MMC5, Namco 163 and Sunsoft 5B); fix signed N163 waveform arithmetic in the shared mapper model.
- Integrate six player tabs, direct/ZIP loading, multitrack playback, channel activity, playback settings and WAV capture. File → Load NSF is the sole NSF-specific menubar entry.
- Independent live CPU/APU clock and PLAY frequency, linked presets, exact inputs, output sample-rate negotiation, isolated persistent preferences.
- Add optional stereo gain/pan/solo, raw channel scopes, programmed note/register display, register logging, mapped DMC extraction, replay-based seeking, within-file repeat/shuffle, batch WAV and isolated channel/chip stems. No playlists or favorites; offline exports use original mono mixing.

### Hardware accuracy and completeness

- Add a three-dot PPU video-output pipeline and align Zapper sampling; unify CPU and DMA OAM writes with rendering restrictions and open-bus handling.
- Support standard NROM-128/256 UNIF declarations, validate complete cartridge payloads and improve targeted board identification (NINA-06, CNROM, legacy headers and PlayChoice-10 instruction payloads); correct mapper 113 PRG mirroring and Sachen register inspection.
- Honor explicit mapper-4 volatile CHR RAM geometry; add core-level NES/Famicom Vaus controller protocol. Desktop paddle controls are not implemented.
- Experimental selectable PAL timing: 312 scanlines, 5:16 CPU/PPU divider, PAL APU periods/sequencer, OAM refresh restrictions, color emphasis, fixed video borders, DMA/controller protection and region-aware frontend pacing. NTSC remains default; PAL NMI alignment and analog details remain unresolved.
- Core API 18 and game save-state format 20. Older supported state formats retain their documented migration limits; states across different regions are rejected. Keep backups.

### Validation and limitations

- AccuracyCoin 147/147, exact final reference framebuffer; 32 ROM-free regression executables pass. Original 13 NSF diagnostics and 62 tracks exercised; 12 NSF entries pass and LINUS.NSF retains FAIL. 233 frontend control checks on a virtual display/dummy audio in the packaged optimized Linux build.
- Primary test register: 206 PASS, 6 FAIL, 1 LOAD_FAIL, 79 UNVERIFIED (292 entries); PAL register separate (16 entries); two additional FDS diagnostics are separately recorded as BIOS-blocked and unverified. Scoped tests are not a guarantee of complete hardware accuracy.
- Historical startup compatibility 4,810/5,853 (82.18%) after 16 documented targeted promotions from the v1.1 baseline. All 10,783 original hashes retained; 4,930 catalog-labeled bad ROMs/overdumps reported separately. No fresh full commercial sweep.
- Extended NSF/expansion conformance and analog output are not exhaustive. PAL-only NSF, uncommon extended flags, some optional metadata and per-expansion-voice mixing remain unsupported. See [Accuracy](ACCURACY.md), [Compatibility](COMPATIBILITY.md) and [User guide](USER_GUIDE.md).

## v1.1.1

### Desktop frontend

- Adopt the CipherSMS-inspired nine-menu desktop layout, refreshed visual style, responsive panels and edge-clamped submenus.
- Add separate keyboard and gamepad remapping cells, independent Unassign, Save and discard-on-Return behavior, and pause while configuring input.
- Add explicit Windowed and Pause Emulation commands, five persistent save-state slots, a native GTK3 file chooser with fallbacks, FDS BIOS import, and persistent video-recording preferences.
- Preserve NES Game Genie, FDS disk controls, digital TAS, screenshots, AVI capture, rewind and fast-forward.

### NES Zapper

- Select a standard controller, mouse-controlled Zapper or unplugged device on either port. Aim with the mouse and fire with the left button.
- Approximate optical response with beam-timed PPU pixels, active-low light sensing and active-high trigger bits. No game-specific hit detection.
- Core API 13 and save-state format 17 add Zapper state. Older supported state formats 11–16 remain readable. Digital TAS files remain pad-only.

### Validation and limitations

- AccuracyCoin regression matched the 147/147 reference result. ROM-free peripheral tests passed.
- Startup compatibility results are inherited from v1.1; no new full commercial ROM sweep was performed. Commercial Zapper gameplay and hardware calibration remain unverified.

## v1.1 — 2026-12-03

- Return to the native Linux/Ubuntu desktop target and remove non-Linux frontend, build and platform-specific host code.
- Keep the existing Linux build, launcher, Code::Blocks project, native emulation core, runtime features and ROM-free regression sources.
- Publish the complete CP067 startup screening results (10,783 ROM candidates) in `COMPATIBILITY.md`, with original SHA-256 and verdict for every entry.
- Update the application About panel, core version string and VERSION to 1.1; API 12 and state format 16 are unchanged.
- Source-only distribution; no bundled ROMs, BIOS, build products or internal sweep journals.

The compatibility results are inherited from CP056/CP067, not a fresh full sweep of the release tree. No hardware emulation changes were intended during release cleanup. Historical accuracy-suite counts are not newly verified v1.1 measurements.
