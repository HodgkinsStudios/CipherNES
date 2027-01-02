# Demo Boy II / Demo Vision (experimental)

Development version 0.4.2 adds a separate NTSC kiosk machine. An embedded
Game Boy executes the handheld cartridge, and its LCD shade values are captured
into the inactive kiosk CHR RAM. The imported original NES-side firmware
initializes MMC5, controls reset, selects the capture bank and renders the TV
picture through the normal 2C02 PPU. The desktop does not compose a border
or paste a Game Boy image onto the NES framebuffer. The dedicated MMC5
subclass uses the ordinary mapper capability dispatch: the standard NES
CPU/PPU read, write, IRQ and cycle paths do not inspect kiosk state.

## Requirements and workflow

- Linux x86-64 build with embedded MiloGB. A build with
  `CIPHERNES_MILOGB=0` keeps the ordinary NES emulator available.
- Supply your own original Demo Boy II firmware via Preferences → Firmware.
  The complete-image SHA-256 and the mirrored PRG / border CHR component
  hashes are checked before an installed image can be replaced.
- The kiosk timer defaults to Unlimited. Preferences → Firmware also selects the documented 1, 3, 5, 7 and 12 minute positions; use kiosk reset to let firmware apply a changed setting.
- Open the dedicated **Demo Boy II** sidebar workspace. It is greyed out
  until an accepted original firmware is installed and the MiloGB backend
  is present. **Open GB ROM** opens a cartridge directly through the paired
  machine; there is no global boot toggle. The ordinary Home screen and
  NES Game Library have no GB opening/filter controls.
- The workspace has its own Game Boy library, search, grid/list preferences,
  favourites, game details, artwork, **Return to GB** and **Close GB ROM**.
  Manage scan roots in **Preferences → GB Library**. There is no folder shortcut on the dedicated workspace.
  Successfully opened cartridges are imported as exact local-path/payload
  references and remain available without a configured folder or enabled
  recent history. Folder rescans and history clearing retain these imported
  entries; files remain in their original locations.
- If the installed firmware is removed or becomes invalid, new kiosk
  launches are blocked immediately on validation. An already mounted kiosk
  retains its valid in-memory firmware and can still be returned to or
  closed from the workspace. After closing it, the destination is disabled
  until firmware is reimported. Verified firmware still allows library
  browsing if an incompatible timing, RGB or input configuration blocks
  new launches. The status line explains the prerequisite.
- **Load NES ROM** remains independent and available even when a kiosk is
  mounted. Opening either original Demo Boy II firmware through ordinary
  NES loading is an ordinary iNES Mapper 0 session, not a kiosk request:
  MiloGB is not instantiated, and normal NES tools/state handling remain
  available. No name or firmware hash switches the NES loader into kiosk
  mode. Use the dedicated workspace for GB files; Game Genie and NSF
  routes retain their ordinary behavior.
- Supported media are plain GB / dual-mode DMG-compatible cartridges;
  color-only and unsupported mapper or RAM geometries cannot launch.
  Initial admitted cartridge types are ROM-only, MBC1 (01–03), MBC2 (05–06),
  and non-rumble MBC5 (19–1B); unsupported RAM geometry, RTC, camera and
  color-mode execution are rejected. The integrated core begins from its
  own post-boot DMG state; no original Game Boy boot ROM is executed or bundled.
  Supported Game Boy ZIP archives (stored or DEFLATE) are inspected in memory;
  use **Open GB ROM** in the dedicated workspace for ZIPs. One eligible decoded identity launches directly.
  Multiple eligible identities open an explicit, keyboard/mouse-selectable
  member list; cancel retains the old machine. The chooser verifies the selected
  member's SHA-256 again before mounting it. Duplicate payloads are collapsed per
  archive, and unsupported or corrupt members are not offered. ZIP limits: 64 MiB
  archive, 256 GB file candidates, 8 MiB per candidate, and 128 MiB expanded
  candidate budget. No archive paths are materialized on disk.
- The GB library scans each eligible ZIP member as a distinct exact payload
  identity, alongside raw GB files; favourites, collections and recent history
  remain in the GB index. Right-click a GB library card or open **Game details**
  to import game box, cartridge, title or screenshot artwork. Images are decoded
  and stored atomically under `GBArtwork/<GB SHA-256>/`, separate from NES
  artwork, and share the existing local image viewer, ordering, overwrite
  and removal behavior. No network retrieval or automatic image selection.
- In this experimental configuration, save states, rewind, legacy NES movies,
  NES TAS playback, NES cheats, virtual cartridge replacement, and incompatible
  accessories are not available. The paired format has not been qualified;
  the upstream raw snapshot entry point is not exposed by CipherNES.
  Battery saves use the GB cartridge SHA-256 under a separate GBSaves directory.

## Component provenance

The original handwritten assembly core is **MiloGB 0.1.0 (DMG)** by
HodgkinsStudios, upstream [MiloGB](https://github.com/HodgkinsStudios/MiloGB).
Commit: `dc06867fc61a93c44d5c72746ca617fee6b82955`.
The supplied source archive SHA-256 is
`937e1dee9db33857c85d37fd491000e9c7b1b0728db1b091afb1f99dd9ceb14e`.
All 36 archived files matched upstream Git blob identities. Only the assembly
core, definitions and public ABI header are embedded; no original MiloGB
frontend or shared runtime library is used. The separate integration bridge
exports a consumable LCD vblank event and bounded external RAM copies.
See [source manifest](../vendor/MiloGB/PROVENANCE.json). Upstream sources
are unmodified. A reduced-overhead CipherNES-only assembly bridge observes the exact elapsed T cycles, LY and consumable VBlank at the original instruction boundary; the upstream core and ABI remain byte-identical. The copyright holder authorized inclusion in the public development source. The upstream project does not specify a project-wide license; the CipherNES MIT grant does not separately license MiloGB. See [the component notice](../vendor/MiloGB/NOTICE.md).

The recorded upstream diagnostic study, not a fresh general accuracy claim,
reported 128 pass, 11 fail and 3 excluded. It includes a documented
diagnostic-specific workaround. Cartridge startup observations are not
complete gameplay or hardware accuracy guarantees.

## Firmware identities and evidence

Both archival complete-image SHA-256 identities below were verified from
authorized user files; they contain identical duplicated 8 KiB PRG payload and
identical 8 KiB CHR border payload. They differ only in header byte 10. The
loader retains and identifies those files separately, using explicit internal
kiosk mapping rather than treating either as an ordinary NES cartridge.

- M0000-000377: f8f74803bd714a39f87713d47a0524a34469f42fb5b506211dc1f6d392ba5b0e
- M0000-002130: ec282d2b34b84e000f7ec6753a5e39e58b00a4b5d876816d9d43f9e9e424ce13
- PRG: f6246a61c10e3513810677b776da1f8d10fb907d87795a76bb65da0a15cd5a23
- CHR: 2e7ae16d38dccbe8ce3ab91f77faceafc6502d3ac08ac6aa6cb73847bf02fdaf

The headless fixture runs actual original NES-side firmware plus an authored
DMG cartridge. It changes the Game Boy palette on A input and checks the
full 160×144 TV interior against the standalone shade values. Both exact firmware wrappers independently earned 23,040/23,040 matched
pixels with four distinct firmware palette colors after 180 TV frames
(172 genuine Game Boy vblanks after initialization). The native TV frame
changed from FNV-1a 8fa1c53899baabc9 to b0d17994059c8cc9 on mapped A
input. With capture disconnected, the real firmware output remained static
(e902d61548747249) despite the same running handheld/input; the renderer
did not fabricate a live Game Boy image. The IRQ pulse width is an
experimental value within documented software limits; it is not an independent
electrical measurement. The scheduler uses actual elapsed GB T-cycles and
an integer clock ratio, not one handheld frame per TV frame. Region,
LCD-off details, physical reset and timing, cartridge diversity and battery
behavior require broader qualification. No existing ordinary NES compatibility status is altered.

The one-minute DIP expiry was observed in actual firmware at TV frame
3695. An authored MBC1 fixture verified the 8 KiB battery save and a retained
A000 signature across restart; the ASM bridge preserved a complete 32 KiB
external RAM buffer on reset. An authored pulse fixture yielded 75,586
varying PCM samples at a 48 kHz host sample rate over 100 TV frames,
including firmware initialization. These are digital checks, not a physical
acoustic comparison. Six separately supplied DMG Mooneye tests passed the
register completion signature: add_sp_e_timing, boot_regs-dmgABC, daa,
div_timing, intr_timing and reti_intr_timing. No broad Game Boy diagnostic
resweep or universal compatibility claim.

An initial board attachment introduced a measurable ordinary NES CPU cost
regression. It was withdrawn in favor of the isolated mapper subclass.
Fresh non-LTO Bus, PPU and APU objects were byte-identical to the
v0.4.1 baseline. In three matched 600-frame SMB CPU-time pairs, baseline
versus optimized milliseconds per frame were 17.6784/17.5231,
18.6125/18.5364 and 18.3196/22.6870 (the third was under concurrent host
work). Two of three pairs favored the optimized build, median paired
ratio 0.9959; every frame count, audio sample count, master-clock count
and final framebuffer hash matched. Timing on this shared host does not
certify realtime performance on all hardware.

The initial SDL desktop qualification exercised 31 checks, including the
original 17 kiosk checks, explicit ZIP selection and cancellation without
replacing the active session, individual archive-member indexing/launch,
GB game details and local artwork import, decode, display and removal with a
separate GB namespace. A standalone archive/index test passed 17/17
including malformed, CRC-corrupt, unsupported, oversized-candidate-count and
changed-identity cases. The native kiosk PPU screenshot was byte-identical to the initial qualified integration.
The dedicated workspace retains this underlying paired core and adds
explicit navigation and session-routing qualification. See the current
[qualification](DEMO_BOY_II_QUALIFICATION.md) and [workspace guide](DEMO_BOY_II_WORKSPACE.md).

## Performance

The current development build retains each NES dot and each GB instruction,
with a fixed-integer carry for the NTSC-to-DMG ratio and a consolidated
observed-step bridge. Only unused NES-side presentation PCM synthesis is
disabled; the digital firmware APU, mapper clocking, DMA and IRQ logic continue
to execute. The actual audible GB output and native TV pixels remain unchanged.
The steady windowed kiosk reuses static sidebar/status chrome, not a cached
Game Boy capture or guest image. Menus, overlays, paused and fullscreen
views, screenshots and unsupported render targets use the normal renderer.
See [performance and reproducibility](DEMO_BOY_II_PERFORMANCE.md).

## Paired state safety boundary

The embedded core's original `milogb_save_state` copies the entire 0x14000-byte
mapped context, including a live host ROM pointer at offset 0x38.
`milogb_load_state` preserves the live ROM pointer and size after a similarly
unrestricted copy, but does not validate state fields. For example, the APU
mixer indexes a 32-byte duty lookup table directly from restored
`GB_CH1_DUTY_POS` / `GB_CH2_DUTY_POS`; the PPU walks a ten-entry sprite list
using its restored count. A checksum alone is not semantic validation. Neither
this raw representation nor a normal NES state is accepted by kiosk mode.

A complete dedicated format must serialize only explicit pointer-free fields
and bounded memory regions, validate all CPU/timer/PPU/APU/MBC state invariants
before any ASM execution, preserve immutable cartridge-derived configuration,
include the NES bus/PPU/APU/CPU/MMC5 and dedicated capture board, clock ratio,
held reset/IRQ, input, sample phase and pending guest audio, and identify the
exact firmware/GB payload and core/schema revision. Restore into a staged
fresh machine and commit only after full validated restoration; validate
truncation, malformed fields, identity mismatch and deterministic subsequent
RGB/PCM/CPU/GB/IRQ/battery replay. Host presentation queues should be reset on
the commit boundary.

A distinct replay-based recovery mode could avoid importing raw state by
reconstructing from initial battery RAM and a bounded event journal, with
validated machine-state equality before commit. It would require complete
reset/DIP/input/audio/rate event coverage and asynchronous progress/cancel
for long sessions, and would not be equivalent to instant general-purpose
save states. No such recovery mode is exposed in this development build. Battery-backed
cartridge SRAM remains supported.

References: [NESdev hardware notes](https://www.nesdev.org/wiki/Demo_Vision);
[physical board reconstruction](https://github.com/RWeick/Gameboy-Demo-Kiosk-DemoBoy-II-);
[selector equations](https://github.com/RWeick/Gameboy-Demo-Kiosk-DemoBoy-II-/blob/main/demovision.pld).

No original firmware, Game Boy ROM, commercial media or protected test
material is included in the development source or built archive.

## Reproduction

After building the embedded backend, run `tests/run_demoboy_checks.sh /path/to/original-a.nes /path/to/original-b.nes`. The script needs both separately supplied verified images and generates its own GB diagnostic cartridge; it never downloads or modifies firmware. Temporary test SRAM and screenshots are isolated.

See [development qualification](DEMO_BOY_II_QUALIFICATION.md).
