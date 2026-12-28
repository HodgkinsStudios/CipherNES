# CipherNES desktop workspace — v0.4.0

The desktop is a unified native SDL2 workspace, with a consistent sidebar,
dedicated pages for games and music, and the shared [Cipher design
system](CIPHER_DESIGN_SYSTEM.md). See the screen-by-screen [UI
guide](UI_GUIDE.md) for the controls, images and navigation.

## Interface and workflow

| Area | Current implementation |
|---|---|
| Desktop | Home is the unloaded landing page; Return to ROM, Close ROM and supported session actions share a direct navigation path. The 208-pixel windowed rail preserves the previous game viewport. Fullscreen Menu pauses the session and Resume or outside-click restores it without altering a manual pause. |
| Game Library | Recursive local indexing, exact payload identity, persistent grid/list and favourite filters, deduplicated recent history, conditional collections, playtime, and per-image presentation profiles. Root removal does not delete files; offline roots preserve data; cancellation preserves the existing index. |
| Music Library | Separate NSF/NSFe/NSF2 roots, title/artist/track metadata, favourites, recent history, launch and resume; independent game and music settings. |
| Artwork | Exact-hash local box, cartridge, title and ordered screenshot media; image replacement/removal confirmation, fallback modes, ZIP/XML pack import with conflict policy, validation, cancellation and reporting. Optional art decoders and archive libraries load at runtime. |
| Preferences | Categorized General, Game Library, NSF Library, Video, Audio, Input, Emulation, Save Data, Recording, Firmware, Compatibility, Artwork and About controls. Dark, light, system and high-contrast appearances, desktop magnification, aspect/filter, negotiated audio and per-image settings. |
| Saves and capture | Thumbnail save manager, five original state slots, identified sidecar metadata, checksummed import/export, battery backup, opt-in clean-close recovery, raw and displayed screenshots and AVI recording. |
| Input | Unified Controllers and Expansion configuration, device picker, per-device mappings, conflict protection, technical details and Input Test. Family BASIC and tape controls retain their game-session overlays. |
| Specialists | Direct pages for System, Speed, Capture, Audio, Cheats, Data Recorder, TAS, Arcade, Performance and Input Test. Each former command has a direct route or maintained shortcut. |
| Speed and About | Speed uses 100%, 50%, 25%, reset and experimental custom percentage, relative to the native regional rate; NSF timing is independent. Preferences About embeds the shared compact identity card, and the About destination displays full details. |

No screen-specific approximation of the emulator core, reduced rendering fidelity,
or alternate timing engine is introduced. The native game and NSF tool paths retain
their separate capabilities. Artwork ZIP format and dependencies are documented in
[ARTWORK_PACK_FORMAT.md](ARTWORK_PACK_FORMAT.md).

## Current qualification

| Configured check | Result |
|---|---:|
| Workspace | 172/172 |
| Desktop | 24/24 |
| Arcade | 25/25 |
| Extended input | 37/37 |
| Power Pad | 16/16 |
| Family BASIC | 29/29 |
| Local game library | 30/30 |
| Local music library | 11/11 |
| Native configured regressions | 142/142 |
| AccuracyCoin (strict and enabled-unlisted) | 147/147 each |

Ordinary portable-LTO and profiled actual executables passed the combined UI
suite; additional controller, NSF, TAS, paired Vs. input, SDL runtime, storage
and artwork regression checks passed. The original firmware-specific test is
not part of this release's ROM-free gate; earlier qualified local tests are
historical. Profiled and ordinary actual executable per-frame clocks, PCM,
RGB and complete state hashes matched the reference for 3,450 rows. The
current [performance validation](PERFORMANCE_PERF005.md) records all 7,680
native-rate forward/reverse presentations, including PAL/Dendy and the larger
rewind history.

Original synthetic fixtures and the software SDL renderer provide repeatable
layout, input and file-format regression checks. Thirteen semantic palette
roles in each of dark, light and high-contrast appearance are checked against
the native implementation. Actual preview images document the interface, not
physical display/GPU acceptance.

## Historical desktop baseline

- UI019 clean build from source followed by UI020 text-rendering-only relink
  against the same freshly built core. Final executable passed the combined
  `tests/run_workspace_ui_checks.sh` suite with a local accepted Genie firmware.
- Workspace 56/56; library module 15/15; desktop 24/24; arcade 25/25;
  extended 34/34; Power Pad 16/16; Family BASIC 29/29; Game Genie 20/20.
  Virtual controller, NSF (80 PASS lines), TAS branch, Vs. Dual input,
  SDL dynamic runtime and runtime storage checks also passed.
- Native core regression 141/141 using verified unchanged baseline objects.
  The 217-file core hash manifest matches. Fresh UI018 LTO core gate:
  AccuracyCoin 147/147 both strict and compatibility-enabled/unlisted,
  byte-identical RAM SHA-256
  `41a199cf8d412de309abaef875f64ea00f1c65a551b235c64673d600f23fd50e`
  and framebuffer SHA-256
  `ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f`
  to PERF003; core did not change afterward.
- 30 screen captures completed at 900x650, 1280x820 and 1920x1080 in UI018;
  actual UI020 Home, Library, Save manager, Preferences, Diagnostics and
  Performance previews, including 150% high-contrast 1920x1080, recorded with
  original synthetic fixtures. No claim of real HiDPI display verification.
- Firmware is not included; the valid local test image was hash-matched to
  GAME_GENIE_FIRMWARE.csv. No test ROM or BIOS binaries included.

### Frontend performance comparison

Four alternating pairs per ROM, 300 measured frames after 30 warm-up, dummy
SDL audio/video, CPU affinity 2, same unpaced instrumentation on exact PERF003
frontend and UI020; median of each trial's total median and p99 (milliseconds).

| Workload | PERF003 median | UI020 median | Change | PERF003 p99 | UI020 p99 |
|---|---:|---:|---:|---:|---:|
| Synthetic neutral | 3.827 | 3.836 | +0.21% | 4.663 | 6.091 |
| Scroll diagnostic | 6.158 | 6.352 | +3.16% | 8.976 | 9.284 |

Earlier unpinned UI014 and UI018 comparisons are retained in evidence;
the tail results vary across runs. These measurements do not establish
regression-free latency. The neutral median is effectively unchanged;
scroll median is modestly higher, and neutral p99 is higher in the final
sample. Real-device pacing requires separate physical validation. Do not extrapolate two
diagnostics to all games or hardware.

## Limitations and hardware acceptance

- Native GTK dialog behavior, physical controller and accessory acceptance,
  monitor scaling, display timing, audio-device routing and accessibility
  technologies still require hands-on verification.
- Host gain and timing preferences are separate from emulated PCM and clocks.
  Performance diagnostics report observed scheduling costs, not a calibrated
  physical-device underrun counter. Native average cadence and submission of
  every frame do not imply zero physical render/display jitter.
- Imported artwork is local user data; the renderer does not recolour game
  pixels, imported artwork or raw capture. Legacy unidentified NSS files
  require the original ROM and timing. Recovery is opt-in, clean-close only,
  and does not act as a crash journal.
- Cumulative title-screen compatibility is not a complete playthrough guarantee.
  No commercial games, music binaries or firmware are distributed.
