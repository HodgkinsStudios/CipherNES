# CipherNES release notes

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
