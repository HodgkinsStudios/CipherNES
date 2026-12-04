# CipherNES release notes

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
