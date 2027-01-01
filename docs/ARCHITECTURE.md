# Core architecture and mapper support

**Cold-start profile:** default AUTO selects zero-initialized CPU RAM only for verified exact SHA-256 and size profiles, otherwise the prior Famicom pattern. Explicit manual API values 0 and 1 take precedence; -1 restores auto. No ROM mutation, state format change, or hardware algorithm change. Report.

[Documentation index](README.md) · [Build guide](BUILDING.md) · [Accuracy](ACCURACY.md)

This reference describes the native core, desktop boundary and supported hardware behavior in v0.4.1, with historical sections retained. Board registration is not equivalent to full compatibility.

| Component | Location | Responsibility |
| --- | --- | --- |
| Core API | `CipherNES_Core/ciphernes_core.h` | Native frame, audio, input and state interface |
| Hardware | `CipherNES_Core/` | CPU, PPU, APU, bus and cartridge behavior |
| Cartridge boards | `CipherNES_Core/Mappers/` | Mapper and board-specific memory/IRQ behavior |
| Desktop | `CipherNES_Ubuntu/` | SDL2 frontend and host services |
| Verification | `tests/` | ROM-free tests and external diagnostic harnesses |

**Cabinet input:** `ciphernes_set_vs_cabinet_inputs(handle,dips,coin_contacts,service)` accepts recognized single-system sessions only. The eight DIP bits, independent coin contacts and service line are externally driven and not serialized; new cartridge sessions clear them. Host supplies the coin pulse duration (40–70 ms typical). Current single-console state formats are 28–31; extended-input wrapper is 32. Desktop cabinet controls are implemented; the separate paired API supports two consoles.

## Boundaries

```text
Linux (SDL2) ───► CipherNES_Core (native C++) ───► frame/audio/state
                      └─ CPU · PPU · APU · bus · DMA · cartridge · FDS
```

`CipherNES_Core/ciphernes_core.h` declares the C-compatible public interface; `ciphernes_get_api_version()` should match the header's `CIPHERNES_API_VERSION` (currently **26**). The ABI exposes create/destroy, cartridge and disk loading, frame and clock stepping with controller bytes and per-port Zapper, Vaus and Power Pad/Family Trainer input and mapper 188 microphone input, framebuffer/PCM access, audio settings, resets and state serialization. The core is compiled into the Linux executable. A dynamic shared-library distribution is not implied by this structure. API26 adds explicit cold NTSC measured alignment and separate independent reference variables; neither changes the default Legacy scheduler or serializes the new sub-dot internals. See [clock alignment](NTSC_CLOCK_ALIGNMENT.md).

The frontend owns SDL2 display/audio devices, frame pacing, file dialogs, user controllers, configuration, screenshots, rewind/fast-forward, TAS management, capture and save-file UI. It must not duplicate hardware timing rules.

The desktop frontend uses `CipherNES_Ubuntu/ui/DesktopStyle.h` for shared light/dark palettes, optional Cairo text rendering and an LRU texture cache (512 entries, 8 MiB pixel payload maximum), and `ui/DesktopScreens.inc` for preferences/shortcut rendering and hit geometry. The six menu roots and nested commands route through the existing `App::dispatchCommand`. Input binding and screen geometry share render/hit definitions. Most host services and existing specialist screen layouts still reside in `main_ubuntu.cpp`; this is a staged frontend refactor, not a full replacement of the SDL event/audio/video architecture.


## Optional RGB presentation

The canonical framebuffer is distinct from the host presentation buffer. The latter can apply imported 64/512-color RGB palettes at the physical output-delay stage, or draw extra OAM sprites from a passive CHR row sample. Neither option modifies palette RAM, real sprite evaluation, overflow/sprite-zero status, mapper bus activity, Zapper luminance or serialized state. Direct, observed, latch-triggered and fetch-context CHR mappings are excluded from the supplemental sprite path. The default path remains native; composite and specialized console output remain independent. See [video enhancements](VIDEO_ENHANCEMENTS.md) for supported formats, settings and limitations.

## Region timing and MMC3 startup model

API20 adds `ciphernes_set_timing_region` / `ciphernes_get_timing_region` (0 NTSC, 1 PAL, 2 Dendy), leaving legacy PAL calls intact. Dendy uses 312 scanlines, delayed vblank at 291, 3 PPU dots per CPU cycle and NTSC-style APU sequencing with a Dendy CPU clock. State v23 records the three-region enum in the existing region byte, rejecting cross-region loads. Legacy supported NTSC/PAL state compatibility is intended; synthetic v22 migration tested. Tape timing follows CPU clock; peripheral and clone-specific behavior remain approximate. Standard mapper 4 8 KiB CHR RAM starts with contiguous deterministic CHR bank registers (0,2,4,5,6,7); PRG mapping and subsequent CHR writes unchanged. Excludes MMC6, MC-ACC, T9552, CHR ROM and other geometries. This is not a guarantee of physical power-on values.

## NSF playback boundary

`nsf_memory.h` validates NTSC NSF v1, NSF2 and NSFe, linear and 4 KiB banked memory, timing and metadata. `nsf_player.h` owns a separate CPU/bus/APU machine; a reserved driver ($5000, or $4100 with MMC5) executes real INIT/PLAY calls. NSF2 IRQ timing and writable IRQ vectors are modeled; a two-stage INIT can run continuously while PLAY is invoked through an NMI wrapper preserving registers. NSF2 PLAY suppression is honored. Legacy nonreturning diagnostics are not recursively interrupted. `nsf_expansion.h` routes VRC6, VRC7, FDS, MMC5, Namco 163 and Sunsoft 5B audio registers to separate instances of existing mapper synthesis models, never to the game's active cartridge. Expansion signal calibration is not claimed. The shared N163 waveform product is now signed. `nsf_mix.h` supplies optional artistic stereo/gain/solo, raw sample-synchronous scopes and isolated channel/chip PCM. Default base-APU mono keeps the original nonlinear mixer. NSF-specific API functions are unchanged from v1.2; the shared API version is now 20 and game state format 23 in local verification record 23. Seeking re-executes at current timing with bounded cooperative frame budgets; a backward seek restarts the current track and replays to the target. Offline export uses a cloned NSF machine, configured clock/rate, original mono mix, and per-track time/fade or fallback settings; optional stems are isolated outputs, not a summation-exact decomposition of the nonlinear mixer. NSF custom timing does not change game timing; File → Load NSF is the only NSF-specific menubar entry. PAL-only NSF, VT02+/extra audio flags, nonstandard VRC7 patches and unrecognized mandatory chunks are not supported; optional metadata unrelated to the player is ignored. No music-library or playlist management.

### NSF2 metadata

Complete optional NSF2 metadata can end at EOF. Standalone NSFe and required NSF2 metadata retain required termination and existing malformed or unknown-required-chunk rejection. The observed scheduling tests are digital protocol checks, not acoustic conformance.

## Hardware components

- **CPU (Ricoh 2A03):** 6502-family execution, page crossings, interrupt/reset sequencing, unofficial instruction behavior, dummy bus transactions and DMA-related stalls.
- **PPU (Ricoh 2C02):** 256×240 ARGB32 output, scanline/dot timing, background/sprite fetches, VRAM scrolling, palette memory, three-dot palette-address output pipeline (dot 4 through 259), sprite-zero hit/overflow, register side effects, VBL/NMI and open bus.
- **APU:** Two pulse channels, triangle, noise and DMC with frame counter, envelopes, length/sweep controls, sample generation and DMC/IRQ bus interactions.
- **Bus and DMA:** Internal RAM mirrors, CPU/PPU/APU registers, controller serial reads, OAM/DMC DMA arbitration and mapper-visible address activity. verification record 7 routes DMA PUT data through PPU $2004 rendering restrictions and refreshes the PPU I/O latch; the existing blocked-address increment approximation is shared with CPU writes.
- **Cartridge:** iNES, NES 2.0 and selected UNIF board parsing (including standard NROM-128/256), PRG/CHR ROM/RAM, mirroring, battery-backed RAM, mapper/submapper detection, optional FDS disks and BIOS integration.

The core uses PPU-dot scheduling, not host frame duration, for hardware ordering. verification record 8 adds an opt-in PAL 5:16 CPU/PPU divider, 312-line video timing and 2A07 APU timing; NTSC remains the default. Save-state v19 records timing profile before the bus payload and rejects cross-region states. verification record 9 adds a bounded late-vblank PAL OAM refresh restriction, RP2C07 red/green emphasis mapping and region-aware frontend pacing. verification record 10 models PAL DMC read-conflict protection with instruction-boundary arbitration and fixed black output borders (one top row, two side pixels); the physical dummy-cycle address and PAL NMI phase remain unresolved; exact OAM refresh phase and analog RGB are approximate. Timing-sensitive behavior is an ongoing accuracy target; no general statement of complete cycle perfection is implied.

### Zapper peripheral

`Zapper.h` holds two independent sensor/trigger states in `Bus`. `Bus::clock()` samples the actual visible pixel after its PPU dot only when at least one Zapper is connected. A 9×9 aperture and weighted RGB luma threshold approximate light detection; brighter pixels retain an active-low D3 response for about 19–26 scanlines. D4 represents the mouse trigger. These durations follow [NESdev Zapper documentation](https://www.nesdev.org/wiki/Zapper); aperture, luma thresholds and trigger-switch mechanics are approximations. Reads use the same pin logic for CPU and DMA conflicts; standard serial controller shifting remains intact when Zapper is not selected. New overlapping Port 2 Zapper / Family BASIC connections are rejected. There is no forced hit or game-specific behavior.

The API exposes `ciphernes_set_zapper_connected` and `ciphernes_set_zapper_input` with zero-based port numbers, native 256×240 coordinates and a Boolean trigger. Off-screen coordinates are represented by (-1,-1). Save-state v17 appends 36 bytes for both devices (connection, trigger, coordinates and sensor expiry); v11–16 remain readable with Zappers disconnected. State v18 appends three pending PPU palette-address bytes after the v17 bus payload; legacy states initialize them to zero. Zapper sampling follows the emitted pixel at dot 4 through 259. The desktop retains its configured device types across live sessions and synchronizes them before the next frame.

## Mapper system

Mapper implementations live in `CipherNES_Core/Mappers/`, registered by the cartridge factory in `CipherNES_Core/cartridge.cpp`. Registration of a mapper ID does not imply complete accuracy for all board variants.

Examples include NROM (0), MMC1/SxROM (1), UxROM (2), CNROM (3), MMC3/MMC6 (4), MMC5 (5), AxROM (7), MMC2 (9), MMC4 (10), VRC6 (24/26), and additional clone/multicart hardware. Supported board paths can model PRG/CHR bank maps, PRG RAM, mirroring, IRQ counters, expansion audio, scanline/fetch-visible behavior and per-mapper persistent state.

**MMC3 hardware variants:** IRQ behavior differs across early/late chip revisions. Select the correct emulator revision profile when running silicon-specific tests; a mismatch of test and profile is not automatically an emulator bug. Explicit NES 2.0 submapper 4:3 selects the Acclaim MC-ACC falling-edge divide-by-eight profile; legacy iNES remains on the default unless externally selected. See verification record 27 findings for timing and state migration limits.

### MMC5 implementation and accuracy boundaries

- **NROM metadata repairs:** exact legacy NROM metadata recognition covers a verified duplicated 16 KiB PRG plus 8 KiB CHR image and a verified hardwired-mirroring mismatch. Stored payload and original ROM are unchanged; unrelated images and explicit valid NES 2.0 metadata remain authoritative. Evidence.
- Legacy DiskDude! headers are normalized and documented MMC5 board geometry is selected using the legacy PRG+CHR CRC database; explicit NES 2.0 metadata takes precedence. Battery persistence preserves the configured physical RAM layout.
- Raster IRQ logic detects repeated nametable reads and observes M2 inactivity and relevant CPU bus transactions. Pending and enable are independent. Extended attributes, ExRAM modes 0/1 PPU writes, CHR-bank selection and vertical split substitution are modeled; split timing still relies partly on PPU fetch position.
- Expansion pulse envelope/length clocks use an M2/7424 divider inferred from die analysis. The length reload table, PCM and multiplier have focused synthetic coverage. Audio phase and amplitude are not calibrated against physical hardware.
- Selective soft reset preserves documented latches and pending state where appropriate. Debug peeks do not acknowledge IRQs, snoop vectors or update PCM. MMC5A timer counts M2 rises (including DMA), asserts its own level IRQ, and supports non-destructive peek. Tagged timer state supports reading the previous timer-less state layout.
- Outstanding hardware questions include startup IRQ phase, split mid-frame writes and independent counters, unusual nametable/CHR and CPU/PPU collisions, partial-bus electrical behavior, revision selection, GPIO/peripheral strobes, abnormal A0/M2 detection, electrical reset/power-on behavior and expansion audio calibration. Default MMC5A revision selection is an assumption, not independently verified for every board.

Run `bash tests/build_mmc5_tests.sh` for the ROM-free synthetic and integration suite in the development source tree. It covers WRAM, raster/registers, CPU/PPU integration, precision, reset/peek/open bus and timer behavior. These checks do not establish hardware-cycle perfection.

### Known accuracy boundaries

Fine scanline rendering, sprite evaluation/overflow, composite-video presentation, rare mapper revisions and certain analog/audio behaviors remain under investigation. There are also original ROM fixtures with contradictory or outdated hardware expectations. 

### RAMBO-1 and qualified board geometry

Mappers 64 and 158 share the measured RAMBO-1 bank and IRQ state model while retaining distinct CIRAM wiring. The new board counter/latch state uses extension v33; older states migrate without reconstructing previously unrecorded internal phase. NES2 mapper 118 respects explicit absent WRAM and supported discrete mapper 11/78.3 CHR RAM geometry uses the board latch rather than an invented generic bank. Fixed NROM remains limited to its physical aperture. See [qualified diagnostics](NEW_TEST_PROGRESS.md).

## Portable timeline

`CipherNES_Core/rewind_history.h` is a platform-independent utility for the frontend's bounded rewind timeline; it stores machine snapshots, XOR-differenced frame images, PCM segments and TAS input cursors. The frontend-only `tas_movie.cpp` parses external FM2/BK2 logs into standard-controller input frames with reset flags, region metadata and an explicit frame-boundary selection. FM2 omits the neutral FCEUX power-on lead row and calls the additive `ciphernes_run_vblank_frame_with_input` API; this steps the existing bus to the next CPU-aligned vblank, including the partial cold frame. Native CI, BK2 and ordinary presentation frames continue through `ciphernes_run_frame_with_input`. The existing bounded ZIP decoder supplies BK2 members without extracting them to disk. The movie cursor and the ordinary serialized PPU/CPU clock position support rewind without adding a new state field. The CI and core-state encodings remain unchanged. State files and movie formats are versioned; do not rely on compatibility across differently built releases without a specific migration test.

verification record 11 shares CPU and DMA OAM write-port behavior, including attribute bit masking. Blocked-write address increment remains the earlier approximation because a low-bit-preserving model regressed AccuracyCoin. PAL DMA alias handling suppresses the opposite controller clock on a halted controller read, with bus-data approximation retained.

## Cartridge and peripheral completeness

Mapper 4 honors explicit NES 2.0 volatile CHR RAM sizes when CHR ROM and CHR NVRAM are absent. A missing chip returns open bus, sub-KiB chips mirror physical address lines, and larger chips use the eight 1 KiB bank slots with inversion. Legacy iNES remains 8 KiB; CHR NVRAM and mixed geometry remain outside this correction. Legacy 8 KiB state payloads migrate into installed geometry.

`Vaus.h` models the Arkanoid controller's OUT0-triggered conversion, counter/latch, inverted serial output and independent trigger. The oscillator/RC timing is a deterministic approximation (24 NTSC / 22 PAL CPU cycles per nominal count), not a physical analog model. `ciphernes_set_vaus_connected` and `ciphernes_set_vaus_input` expose NES ports 0/1 (D3 button, D4 serial) and Famicom expansion port 2 ($4016 D1 button, $4017 D1 serial); nominal count 0–511 and boolean fire. CPU and DMA reads share clock logic; peeks do not consume bits. Conflicting Zapper/keyboard selections are rejected. API 15; state v20 appends 39 bytes of Vaus state; v11–19 restore with paddles disconnected. Frontend selection/input mapping and dual-paddle expansion are not implemented. Hardware references: https://www.nesdev.org/wiki/Arkanoid_controller .

### Power Pad and Family Trainer

`PowerPad.h` implements two distinct electrical protocols. The NES mat replaces the selected controller's D0 data with D3/D4 shift-register pins, strobed by OUT0, clocked through the existing controller/DMA read delay and filled high after the sensor bits. The Famicom mat scans active-low column pins D4..D1 at $4017 according to OUT2..0 row inhibit bits while retaining D0 for the controller. Multi-sensor masks are independent; debugger peeks do not shift. The API uses ports 0/1 for NES and slot 2 for the expansion mat, with a 12-bit physical sensor mask. Side A/B is a host mapping choice rather than a change to wiring. Incompatible shared-line connections are rejected, including the existing Family BASIC keyboard. State v21 adds 16 bytes for the two pads and trainer; supported v11–20 states migrate without mats. The existing original .ci TAS format stays digital-pad-only. Reference: [NESdev Power Pad](https://www.nesdev.org/wiki/Power_Pad). The trainer matrix is a digital model, not an RC settling simulation.

### Family BASIC and Data Recorder

The keyboard model scans nine 8-key rows plus an empty scan row, exposing active-low nibbles through $4017 D1–D4. OUT0 resets row selection, OUT1 selects half/advances the row, and OUT2 enables the interface. `FamilyBasicTape.h` stores cycle-duration runs of OUT0 recorded on $4016, with gated D1 readback at $4016 and a region-aware playback phase. The digital model does not intercept BASIC commands. Native CNT1 is little-endian (magic, CPU Hz, run count, high-bit level / 31-bit duration records, FNV-1a checksum); bounded to one million runs and two hours. State v22 adds mounted tape, transport, output level, cursor and phase; old supported states migrate empty. API 20 exposes keyboard state and recorder transport/import/export. SDL scancode mapping, virtual keys, WAV conversion and storage are frontend-only. References: [NESdev Family BASIC Keyboard](https://www.nesdev.org/wiki/Family_BASIC_Keyboard), [NESdev Data Recorder](https://www.nesdev.org/wiki/Family_BASIC_Data_Recorder). Digital signal behavior only; analog tape response remains unverified.

**AxROM RAM variants (verification record 30):** ordinary legacy mapper 7 remains electrically unmapped at $6000-$7FFF. Legacy explicit trainer conversions map their existing work RAM; NES 2.0 honors declared RAM geometry (zero stays absent). Generic hard-reset trainer preload initializes $7000-$71FF only in mapped RAM. Soft reset retains contents; no register/state format change. This models a conversion extension, not standard licensed AxROM hardware.

## Optional Game Genie cartridge overlay (historical core work)

`game_genie.cpp` validates complete stored images via SHA-256; `Bus` retains selected cartridge during menu and captures the firmware register protocol. PPU patterns are generated from address gates; CPU reads switch to target on actual hardware control write. Temporary compare/replacement layer after existing persistent patches; neither layer edits ROM. API20 additive validation/begin/stage/count functions, state23 in local verification record 23, no temporary slots serialized. Frontend owns import, runtime location, availability and session toggle; state/rewind menu guards and legacy TAS session guard. [Game Genie boot details](GAME_GENIE.md).


## Namco 163 inspection semantics (historical core behavior)

Mapper019 uses a const `cpuPeekDirect` path for host-only inspection. Actual CPU data-port reads still clock the internal sound-RAM address, saturating at $7F. Cartridge read-only dispatch now selects this non-mutating path for mapper 19; no change to normal CPU transactions or state layout.

## Board implementation notes

### VS UniSystem (v1.2.2 verification record 2, partial)

Explicit mapper 99 VS flags activate a dedicated single-system board profile; cartridge controls fixed four-screen mirroring and 2 KiB RAM, Mapper099 handles PRG socket/CHR latch decode, and the bus drives the cabinet input bits (verification record 91 host-controlled levels, inactive by default). Dual systems and other arcade mappers are outside this profile. Security, coin counter and desktop cabinet controls remain open; see verification record 2 report.

verification record 2 adds RGB DAC palettes, fixed RGB frame timing and 2C05 register routing/signatures for the scoped mapper 99 single-system profile. NES 2.0 PPU metadata takes precedence over a small exact legacy stored-image CRC32/size board metadata table; unknown legacy images retain prior composite behavior. No dual system, full cabinet/security, or early RGB PPU quirks are claimed.

### mapper memory geometry

MMC1/155 with explicitly declared NES 2.0 volatile CHR RAM uses physical backing geometry, modulo bank offsets and open-bus handling for absent memory. Explicit volatile geometry is scoped to supported size limits; legacy/NVRAM handling remains unchanged. Mapper 4 explicit volatile CHR RAM backing uses its declared size. Standard MMC3 R6/R7 selection masks the six physical PRG bank address bits; existing oversized legacy-clone behavior is preserved. No game-specific logic. See verification record 3 regression tests.

### VS Sunsoft-3 motherboard

Supported VS mapper 67 single-system profiles select fixed 4 KiB motherboard nametable VRAM, idle VS controller bits and the header-declared supported RGB PPU model. Exact legacy stored-image CRC/geometry qualifies the two established VS Platoon images for Sunsoft-3/RP2C04-0001. The home Sunsoft-3 mapper is unchanged. The arcade mapper 67 profile currently exposes no dedicated shared RAM; optional jumper/explicit RAM cases need further work. Legacy states serialized using the incorrect mapper identity intentionally cannot load under the corrected mapper.

### FFE latch-board PRG DRAM

Mapper 6/8 now maps $8000–$FFFF to writable DRAM separate from the 8 KiB WRAM. In the unprotected mode, writes modify the currently selected bank; protected writes clock the latch as before. Power-on restores original payload, soft reset retains DRAM. Older state vectors containing WRAM only migrate by restoring the initial payload; current vectors serialize DRAM. Existing image-size modulo bank geometry is intentionally retained pending exact board-capacity verification, not claimed as a complete physical SMC model.

### VS UNROM daughterboard

NES 2.0 VS mapper 2 single-system headers now select the arcade motherboard four-screen and RGB path. The exact legacy VS Top Gun image (131088 bytes, stored CRC32 BED1E5B7, SHA-256 e2f2c3573317ad1ad18faf8d24ebc9f14eb7f497a4e1ee446e9bf6bdc170d0bd) selects RC2C05-04. Unknown legacy mapper 2 and DualSystem headers remain outside this profile. No PRG/CHR code modification; existing UxROM banking unchanged. Full cabinet controls and optional RAM remain outside scope. References: https://www.nesdev.org/wiki/NES_2.0 ; https://www.johnsarcade.com/nintendo_vs_ppu_info.php ; https://forums.arcade-museum.com/threads/anyone-working-on-vs-rom-palette-hacks.335366/ .

### MMC3/MMC6 edge cases

MMC3 bank-count and fixed-bank arithmetic is widened; standard six-bit R6/R7 addressing remains unchanged, and the prior legacy eight-bit latch extension remains distinct from physical MMC3 capacity. Legacy serialized cached bytes are retained and full-width indices recomputed on load. MMC6 inspection reads share the side-effect-free direct RAM half decode with CPU reads. No IRQ profile default changed.

### Action 53 memory geometry

Mapper 28 now receives configured PRG and volatile CHR RAM capacities. Physical memory aliases through the fixed aperture and bank latch; unpopulated RAM is undriven. Existing iNES fallback and mapper state byte layout remain. Explicit unsupported dual-chip or oversized PRG RAM declarations are rejected; CHR NVRAM persistence is not implemented.

### mapper 34

Explicit NES 2.0 PRG RAM population maps the unbanked $6000–$7FFF aperture with physical mirrors. NINA register writes are independent of RAM; BNROM remains separate. For oversized BNROM PRG images (greater than 128 KiB), the full eight-bit latch and widened 32 KiB bank count support the documented oversize extension; standard-size two-bit behavior and existing bus-conflict policy remain. State layout unchanged. Mixed/oversized PRG RAM declarations rejected. References: https://www.nesdev.org/wiki/NES_2.0_submappers and https://www.nesdev.org/wiki/Oversize .

### SS88006 (mapper 18)

The $9002 register (mirrored by $F003 decode) now controls optional PRG RAM chip enable (bit 0) and write enable (bit 1). Explicit NES 2.0 single-chip geometry up to 8 KiB is mirrored; absent RAM is unmapped. Legacy RAM allocation and reset accessibility are retained until software writes the register. The IRQ counter asserts on borrow at the selected 4/8/12/16-bit boundary and preserves higher bits. Save-state mapper byte length is unchanged: the old 0–3 IRQ-width byte is tagged in bit 7 to encode RAM control in bits 2–3; old states restore read/write access as before. Older executables cannot reproduce the new latch state. Reference: https://www.nesdev.org/wiki/INES_Mapper_018 . ADPCM expansion audio and physical reset behavior remain unverified.

### NROM CHR RAM

For NES 2.0 mapper 0 images with no CHR ROM or declared CHR NVRAM, byte 11 low nibble sets volatile CHR RAM size (zero or 64 shifted by nibble). Physical RAM aliases through the fixed 8 KiB PPU aperture; absent RAM reads use the existing CHR open-bus model and writes are ignored. Larger declarations are rejected. Legacy iNES and existing CHR NVRAM paths are retained; no new NVRAM persistence. State loading normalizes CHR RAM size to the configured geometry, preserving the low prefix of legacy oversized states; contradictory legacy aliases cannot be reconstructed. No state format version change. References: https://www.nesdev.org/wiki/NES_2.0 and https://www.nesdev.org/wiki/NROM .

### T9552

Explicit NES 2.0 mapper 4:5 enables the Waixing T9552 register throughout $5000-$5FFF. The low three bits select the address permutations, applied to the MMC3 output **before** ROM size folding, relative to canonical pattern 2 file order. Power-on/hard reset pattern 0; soft reset retains the scramble latch while existing MMC3 reset behavior is retained. Tagged latch in discarded PRG cache byte keeps state length and PRG mode unchanged; pre-verification record 13 states restore pattern 2. Older cores cannot represent the new latch. Legacy mapper 249 remains unchanged. Synthetic validation only; physical reset, larger/odd geometry and commercial submapper 5 images not certified. Reference: https://www.nesdev.org/wiki/T9552.

### v1.2.2.1 verification record 22–verification record 25 additions

Scoped Mapper 198 Waixing-F supports the tested 640 KiB geometry, scratch/save RAM and CHR RAM. verification record 23 adds explicit experimental Dendy timing (312 scanlines, three PPU dots per CPU cycle, vblank line 291), state format 23 and contiguous initial standard 8 KiB MMC3 CHR-RAM mapping. verification record 25 adds scoped Mapper 206 Namco 108 arcade banking, four-screen nametables, mirrored 2 KiB RAM, RGB PPU and serial VS Zapper. See verification record 22, verification record 23, verification record 24 and verification record 25. Full mapper coverage, physical hardware and cabinet gameplay are not certified.


### cartridge identification

An exact legacy 40 KiB NROM payload was independently matched to a mapper-64-labelled original. The loader recognizes its complete header, length, payload CRC32 and whole-image CRC32 and uses ordinary mapper 0 handling. No ROM bytes, genuine RAMBO-1 behavior, or NES 2.0 declarations are changed. See verification record 29 evidence.

### explicit VS VRC1 motherboard

Explicit NES 2.0 mapper 75/151 submapper zero, VS single-system hardware type zero, known supported PPU, 2 KiB volatile PRG RAM and no battery/trainer activate the existing four-screen motherboard/RGB/idle-input path and mirrored 2 KiB RAM at $6000–$7FFF. Home/legacy/dual/protected configurations do not select the new profile. No automatic correction for legacy Goonies dumps. Cabinet coin/DIP/service, physical hardware and state migration remain unverified. See verification record 39 report.

### Sunsoft-1 (iNES mapper 184)

The lower 4 KiB CHR window selects banks 0–7 from D0–D2. The upper window selects banks 4–7 from D4–D5 with bit 2 forced, according to the canonical [iNES mapper 184 specification](https://www.nesdev.org/wiki/Sunsoft_1). This replaces the erroneous 0x80 bank bit. PRG, register decoding, CHR RAM behavior and existing reset policy remain unchanged. The reset upper bank is 4. The four-byte mapper state layout is preserved; load normalizes legacy 0x80-based encodings to the corrected hardware range. This is a mapper-model correction, not a measurement of the physical power-on latch. The seven restored loadable mapper 184 images retain all seven sampled framebuffer hashes on the new build.

### exact VS derivative metadata

Two legacy mapper-99 UniSystem images use the RP2C04-0004 RGB PPU: exact original Super Skater and the incomplete VS Super Mario Bros. [b2]. The profile requires exact header, size and full SHA-256; no filename lookup, no payload modification, no new CHR socket. Existing explicit NES 2.0 and prior legacy profiles unchanged. Shared `image_identity.h` retains the existing Game Genie SHA-256 algorithm. Both originals retain GRAPHICS_FAIL; the visual palette correction does not make damaged or modified tiles valid. Report.

### v1.2.3 release candidate (verification record 58)

Production core and SDL2 frontend are unchanged from verification record 57. The verification record 45–verification record 57 integrity and startup verification work changes evidence and verdicts, not modeled hardware. See current verification and [compatibility](COMPATIBILITY.md).


## Optional NTSC presentation decoder (verification record 66)

`ciphernes_enable_composite_video` enables opt-in capture of the original PPU palette/emphasis codes and signal phase. `ciphernes_get_composite_framebuffer` exposes separate decoded presentation pixels, with RGB fallback for unsupported or incomplete frames. Existing native framebuffer and timing interfaces are unchanged. Saved master clock reconstructs phase; state layout remains 23. No calibrated analog model is claimed.

### Vs. cabinet frontend bridge

The additive `ciphernes_get_vs_cabinet_sha256` query returns the exact original image digest for an active recognized cabinet and null outside that session. The frontend uses the existing cabinet-level setter with an emulated-frame pulse scheduler; external levels and host counters are not serialized. At that historical verification point the public API/state versions were 20/23; current versions are 24/28. The `vs_arcade.h` storage and scheduler are host-only; no board recognition predicates or cartridge bus rules were changed.

## Current arcade and copier extensions

API 23 introduced (retained in API 24) combined and split Vs. DualSystem loading, paired frame execution and cabinet coin-output queries. See [paired API](VS_DUAL_API.md), [input configuration](VS_DUAL_INPUT.md) and [timeline](VS_DUAL_TIMELINE.md). Exact Namco 126/127 protection remains partial. [FFE converted-ROM support](FFE_PLAY_MODE_COMPLETENESS.md) includes separate 1M/2M/4M and Super Magic Card memory geometries and trainer execution. Header/payload and RAM profiles match full SHA-256 identities, never filenames.

Mapper 188 uses ordinary fixed 8 KiB CHR RAM, active-low buttons and a one-bit ADC on CPU D0-D2; D3-D7 retain open bus. API 24 exposes the digital input and state v28 packs it into previously unused bits of the mapper mirror byte. See [Karaoke Studio](KARAOKE_STUDIO.md).

### Cartridge conversions (introduced during v1.3.2 development)

See [conversion support](CONVERSION_SUPPORT.md) for discrete FDS conversion boards, mapper 100 and CHR RAM fixes; [Legacy multicart and GxROM compatibility](PROBLEM_SWEEP_CP125.md), [Legacy mapper 227 collection and Namco conversions](PROBLEM_SWEEP_CP126.md), [Independent [p2] NROM archival mirroring corrections](PROBLEM_SWEEP_CP128.md) and [Legacy JF/GxROM conversion latch](PROBLEM_SWEEP_CP129.md) document exact-image archival profiles. The legacy JF latch accepts writes in both $6000–$7FFF and $8000–$FFFF and preserves four CHR bank bits; ordinary mapper 66 is unaffected. These profiles are not claims of physically verified cartridge hardware.

## Nanjing FC-001 (mapper 163, submapper 0)

Explicit mapper support includes mapper 163 PRG banking, resolved protection bit feedback, PPU address-edge CHR latch, battery work RAM and state, for supported 512 KiB/1 MiB/2 MiB PRG and 8 KiB CHR RAM layouts. The voice variant is unsupported. ROM-free direct and loader tests pass; no archival image is automatically remapped to 163. See [Bandai board metadata, long-intro verification and mapper 163](PROBLEM_SWEEP_CP139.md).

Legacy Vs. console metadata corrections: exact full-header/size/SHA-256 profiles restore the missing Vs. console flag semantics and RP2C04-0004 RGB PPU for three mapper-99 legacy VS SMB/VS Blink images. Reuses the existing four-screen, mirrored 2 KiB RAM and cabinet IO model; no payload changes, no fallback for unidentified home images. [Evidence](PROBLEM_SWEEP_CP143.md).

Exact duplicated mapper-245 PRG geometry correction: verified full-image mapper-245 legacy profile suppresses the falsely declared CHR-ROM count where both PRG-sized halves exactly match a known passing CHR-RAM original. Original bytes are untouched and existing mapper-245 CHR-RAM wiring is reused. [Evidence](PROBLEM_SWEEP_CP144.md).

<a id="cp145-legacy-ffe-metadata"></a>
### Legacy FFE metadata

Exact size/header/SHA-256 profiles in `LegacyPayloadProfiles.h` select existing mapper 17.1 trainer placement or mapper 6.1 PRG geometry for verified archival conversions. Generic mapper 17/6 defaults and explicit NES 2.0 inputs remain unchanged. [Replay evidence](PROBLEM_SWEEP_CP145.md).

<a id="cp146-ffe-inverted-unrom-initialization"></a>
### FFE inverted UNROM initialization

A size/header/SHA-256 scoped profile selects existing mapper 6 submapper 3 for a verified legacy conversion that uses the inverted UNROM latch mode. No mapper logic, ROM bytes or generic default altered. [Evidence](PROBLEM_SWEEP_CP146.md).

## Extended controller input

The optional group in `ExtendedInput.h` is clocked by the established CPU controller-read and DMC-aware delay path. Its per-device serial report, paddle converter, Party Tap contacts and Miracle queues are disjoint from default standard NES input. The v32 wrapper preserves the old v28–31 state body and adds a bounded device state; legacy loads clear the group. The Linux screen and generic MIDI monitor are separate host functionality. See [extended input documentation](EXTENDED_INPUT.md) for precise wiring and limitations.


## v0.4.1 qualified board extensions

The [mapper register](MAPPER_SUPPORT_V041.md) lists factory registrations by number, not guaranteed titles or complete board/submapper fidelity. New ordinary board families and FDS parsing are separately scoped by [compatibility follow-up results](COMPATIBILITY_FOLLOWUP_RESULTS.csv). Separate VT02/VT03 shared ROM, legacy Waixing split-ROM, historical network cartridge, StudyBox, Q-Ta, TV-only LCD cartridge and empty Fammy paths have bounded support; [hardware boundaries](SPECIALIZED_HARDWARE_ROADMAP.md). Compatibility profiles use exact full original SHA-256 and byte length and remain disabled by default; [profile register](COMPATIBILITY_PROFILES.csv).
