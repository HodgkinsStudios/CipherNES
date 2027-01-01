# CipherNES v0.4.2 development — Demo Boy II qualification

**Development source; no v0.4.2 pre-release has been published.**

Qualified Linux x86-64 executable SHA-256: a9523b582656fab4d6c917c570d95fd734aed2be376dbdb071f07a9a4a7d8b05.

The dedicated Demo Boy II workspace provides automatic explicit GB launches
through the paired firmware/handheld machine. Its former GB folder shortcut
has been removed, including the duplicate empty-index control; scan folder
management is centralized in **Preferences → GB Library**. Previously
opened entries, artwork, favourites, search, ZIP member selection, return
and close remain available. Home and the NES Game Library remain ordinary
NES-only routes. Loading the original firmware manually as a NES ROM does
not instantiate the handheld and retains normal NES state/tool support.

The capture board, firmware validation, rational clock, core C++ source
and all compiled emulator-core and assembly objects remain byte-identical
to the preceding qualified workspace build. Every original upstream
MiloGB assembly/header digest and documented integration digest has been
independently verified. No ordinary NES compatibility verdict changed.

## Fresh development verification

| Gate | Result |
|---|---|
| Actual desktop workspace, both original firmware wrappers | 78/78 each through actual mouse/keyboard/command entrypoints |
| Folder controls | Former shortcut and empty-index hit areas inert; actual Preferences → GB Library remains available |
| Firmware import, absence/corruption/removal, reimport | Validated; mounted-session management remains safe; new opens disabled |
| Manual original firmware as NES | Both wrappers loaded before import and after GB; ordinary Mapper 0, real NES save manager and exact normal state roundtrip |
| GB↔NES/NSF, transaction rejection and cancellation | Actual button and keyboard routes; invalid ROM/member/configuration rejected without replacing previous machine |
| GB ZIP/index and migration | 17/17 and 15/15 using unchanged qualified test binaries in fresh isolated runtimes |
| Native core regressions | 193/193 in fresh isolated runtimes |
| Independent AccuracyCoin | 147/147 strict and 147/147 enabled-unlisted, zero skips; canonical RAM/RGB hashes exact |
| Independent supplied FM2 | 6,056/6,056 intervals in both RAM initializations; exact traces; victory boundary 3,456 |
| TAS Studio desktop | 38/38 |
| Actual SDL realtime renderer/cache | 48 exact full desktop images, state and per-row PCM; all 48 target-cache passes |
| Studio session/cache and neighbors | 385 session checks, sparse/hot cache and 212 exact neighboring state/display comparisons |
| Ordinary workspace, desktop, arcade, accessories, audio, NSF, library | 172/172 workspace; 35/35 desktop; 33/33 NES and 11/11 NSF library; other scoped frontend gates passed |
| Clock alignment, controller hardware, virtual swap | 68/68, 36/36 each configuration, 13/13 virtual swap |
| Native kiosk TV output | Authored synthetic GB fixture with both original firmware variants, pixel-identical to previous qualified capture |
| Documentation, source and compatibility register | Passed; historical verdicts remain unchanged |

The ordinary NES-only backend was independently built and validated in the
previous workspace qualification (120 frames and exact state restore). This
release-development pass does not modify the NES-only backend. The desktop
self-test injects one-shot native chooser responses only during its explicit
isolated test entrypoint and uses the same production click, keyboard, loader,
renderer and state paths. Native GTK dialog appearance was not independently
automated. The exact supplemental renderer, cache and neighbor harnesses
were rebuilt using a single relocatable native object produced from the same
qualified O3/LTO core inputs; the test frontend was compiled without
optimization to avoid repeated compiler work. The production executable and
its objects were unchanged. These are correctness gates, not performance claims.

## Remaining scope

The paired configuration remains experimental NTSC Legacy RGB DMG emulation.
An independently validated pointer-free transactional paired state format is
not available; the upstream raw context loader restores unvalidated ASM fields.
Ordinary NES save states, rewind, TAS and cheats remain available for ordinary
NES sessions. A verified local Game Genie firmware was not available for a fresh
firmware-specific UI test; ordinary Game Genie routing is unchanged. Electrical
capture/IRQ timing, alternate kiosk revisions, PAL, analog audio response and
universal handheld compatibility are not certified.

No original firmware, Game Boy or NES ROM, protected diagnostic material, or
recorded music is included. The original MiloGB source remains statically
linked and attributed to its exact supplied source archive and upstream
commit. See [the MiloGB component notice](../vendor/MiloGB/NOTICE.md) for its
copyright and separate licensing scope.

See [the workspace guide](DEMO_BOY_II_WORKSPACE.md) and [device evidence and
limitations](DEMO_BOY_II.md).
