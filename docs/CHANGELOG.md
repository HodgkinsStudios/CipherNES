# CipherNES release notes

## v1.1 — 2026-12-03

- Return to the native Linux/Ubuntu desktop target and remove non-Linux frontend, build and platform-specific host code.
- Keep the existing Linux build, launcher, Code::Blocks project, native emulation core, runtime features and ROM-free regression sources.
- Publish the complete CP067 startup screening results (10,783 ROM candidates) in `COMPATIBILITY.md`, with original SHA-256 and verdict for every entry.
- Update the application About panel, core version string and VERSION to 1.1; API 12 and state format 16 are unchanged.
- Source-only distribution; no bundled ROMs, BIOS, build products or internal sweep journals.

The compatibility results are inherited from CP056/CP067, not a fresh full sweep of the release tree. No hardware emulation changes were intended during release cleanup. Historical accuracy-suite counts are not newly verified v1.1 measurements.
