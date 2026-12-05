# Core architecture and mapper support

## Boundaries

```text
Linux (SDL2) ───► CipherNES_Core (native C++) ───► frame/audio/state
                      └─ CPU · PPU · APU · bus · DMA · cartridge · FDS
```

`CipherNES_Core/ciphernes_core.h` declares the C-compatible public interface; `ciphernes_get_api_version()` should match the header's `CIPHERNES_API_VERSION` (currently **18**). The ABI exposes create/destroy, cartridge and disk loading, frame and clock stepping with controller bytes and per-port Zapper and Vaus input, framebuffer/PCM access, audio settings, resets and state serialization. The core is compiled into the Linux executable. A dynamic shared-library distribution is not implied by this structure.

The frontend owns SDL2 display/audio devices, frame pacing, file dialogs, user controllers, configuration, screenshots, rewind/fast-forward, TAS management, capture and save-file UI. It must not duplicate hardware timing rules.

## NSF playback boundary

`nsf_memory.h` validates NTSC NSF v1, NSF2 and NSFe, linear and 4 KiB banked memory, timing and metadata. `nsf_player.h` owns a separate CPU/bus/APU machine; a reserved driver ($5000, or $4100 with MMC5) executes real INIT/PLAY calls. NSF2 IRQ timing and writable IRQ vectors are modeled; a two-stage INIT can run continuously while PLAY is invoked through an NMI wrapper preserving registers. NSF2 PLAY suppression is honored. Legacy nonreturning diagnostics are not recursively interrupted. `nsf_expansion.h` routes VRC6, VRC7, FDS, MMC5, Namco 163 and Sunsoft 5B audio registers to separate instances of existing mapper synthesis models, never to the game's active cartridge. Expansion signal calibration is not claimed. The shared N163 waveform product is now signed. `nsf_mix.h` supplies optional artistic stereo/gain/solo, raw sample-synchronous scopes and isolated channel/chip PCM. Default base-APU mono keeps the original nonlinear mixer. The NSF core API is 18; game state format remains 20. Seeking re-executes at current timing with bounded cooperative frame budgets; a backward seek restarts the current track and replays to the target. Offline export uses a cloned NSF machine, configured clock/rate, original mono mix, and per-track time/fade or fallback settings; optional stems are isolated outputs, not a summation-exact decomposition of the nonlinear mixer. NSF custom timing does not change game timing; File → Load NSF is the only NSF-specific menubar entry. PAL-only NSF, VT02+/extra audio flags, nonstandard VRC7 patches and unrecognized mandatory chunks are not supported; optional metadata unrelated to the player is ignored. No music-library or playlist management.

## Hardware components

- **CPU (Ricoh 2A03):** 6502-family execution, page crossings, interrupt/reset sequencing, unofficial instruction behavior, dummy bus transactions and DMA-related stalls.
- **PPU (Ricoh 2C02):** 256×240 ARGB32 output, scanline/dot timing, background/sprite fetches, VRAM scrolling, palette memory, three-dot palette-address output pipeline (dot 4 through 259), sprite-zero hit/overflow, register side effects, VBL/NMI and open bus.
- **APU:** Two pulse channels, triangle, noise and DMC with frame counter, envelopes, length/sweep controls, sample generation and DMC/IRQ bus interactions.
- **Bus and DMA:** Internal RAM mirrors, CPU/PPU/APU registers, controller serial reads, OAM/DMC DMA arbitration and mapper-visible address activity. CP007 routes DMA PUT data through PPU $2004 rendering restrictions and refreshes the PPU I/O latch; the existing blocked-address increment approximation is shared with CPU writes.
- **Cartridge:** iNES, NES 2.0 and selected UNIF board parsing (including standard NROM-128/256), PRG/CHR ROM/RAM, mirroring, battery-backed RAM, mapper/submapper detection, optional FDS disks and BIOS integration.

The core uses PPU-dot scheduling, not host frame duration, for hardware ordering. CP008 adds an opt-in PAL 5:16 CPU/PPU divider, 312-line video timing and 2A07 APU timing; NTSC remains the default. Save-state v19 records timing profile before the bus payload and rejects cross-region states. CP009 adds a bounded late-vblank PAL OAM refresh restriction, RP2C07 red/green emphasis mapping and region-aware frontend pacing. CP010 models PAL DMC read-conflict protection with instruction-boundary arbitration and fixed black output borders (one top row, two side pixels); the physical dummy-cycle address and PAL NMI phase remain unresolved; exact OAM refresh phase and analog RGB are approximate. Timing-sensitive behavior is an ongoing accuracy target; no general statement of complete cycle perfection is implied.

### Zapper peripheral

`Zapper.h` holds two independent sensor/trigger states in `Bus`. `Bus::clock()` samples the actual visible pixel after its PPU dot only when at least one Zapper is connected. A 9×9 aperture and weighted RGB luma threshold approximate light detection; brighter pixels retain an active-low D3 response for about 19–26 scanlines. D4 represents the mouse trigger. These durations follow [NESdev Zapper documentation](https://www.nesdev.org/wiki/Zapper); aperture, luma thresholds and trigger-switch mechanics are approximations. Reads use the same pin logic for CPU and DMA conflicts; standard serial controller shifting remains intact when Zapper is not selected. Port 2 Zapper takes priority over overlapping Family BASIC keyboard data lines. There is no forced hit or game-specific behavior.

The API exposes `ciphernes_set_zapper_connected` and `ciphernes_set_zapper_input` with zero-based port numbers, native 256×240 coordinates and a Boolean trigger. Off-screen coordinates are represented by (-1,-1). Save-state v17 appends 36 bytes for both devices (connection, trigger, coordinates and sensor expiry); v11–16 remain readable with Zappers disconnected. State v18 appends three pending PPU palette-address bytes after the v17 bus payload; legacy states initialize them to zero. Zapper sampling follows the emitted pixel at dot 4 through 259. The desktop retains its configured device types across live sessions and synchronizes them before the next frame.

## Mapper system

Mapper implementations live in `CipherNES_Core/Mappers/`, registered by the cartridge factory in `CipherNES_Core/cartridge.cpp`. Registration of a mapper ID does not imply complete accuracy for all board variants.

Examples include NROM (0), MMC1/SxROM (1), UxROM (2), CNROM (3), MMC3/MMC6 (4), MMC5 (5), AxROM (7), MMC2 (9), MMC4 (10), VRC6 (24/26), and additional clone/multicart hardware. Supported board paths can model PRG/CHR bank maps, PRG RAM, mirroring, IRQ counters, expansion audio, scanline/fetch-visible behavior and per-mapper persistent state.

**MMC3 hardware variants:** IRQ behavior differs across early/late chip revisions. Select the correct emulator revision profile when running silicon-specific tests; a mismatch of test and profile is not automatically an emulator bug.

### MMC5 implementation and accuracy boundaries

- Legacy DiskDude! headers are normalized and documented MMC5 board geometry is selected using the legacy PRG+CHR CRC database; explicit NES 2.0 metadata takes precedence. Battery persistence preserves the configured physical RAM layout.
- Raster IRQ logic detects repeated nametable reads and observes M2 inactivity and relevant CPU bus transactions. Pending and enable are independent. Extended attributes, ExRAM modes 0/1 PPU writes, CHR-bank selection and vertical split substitution are modeled; split timing still relies partly on PPU fetch position.
- Expansion pulse envelope/length clocks use an M2/7424 divider inferred from die analysis. The length reload table, PCM and multiplier have focused synthetic coverage. Audio phase and amplitude are not calibrated against physical hardware.
- Selective soft reset preserves documented latches and pending state where appropriate. Debug peeks do not acknowledge IRQs, snoop vectors or update PCM. MMC5A timer counts M2 rises (including DMA), asserts its own level IRQ, and supports non-destructive peek. Tagged timer state supports reading the previous timer-less state layout.
- Outstanding hardware questions include startup IRQ phase, split mid-frame writes and independent counters, unusual nametable/CHR and CPU/PPU collisions, partial-bus electrical behavior, revision selection, GPIO/peripheral strobes, abnormal A0/M2 detection, electrical reset/power-on behavior and expansion audio calibration. Default MMC5A revision selection is an assumption, not independently verified for every board.

Run `bash tests/build_mmc5_tests.sh` for the ROM-free synthetic and integration suite in the development source tree. It covers WRAM, raster/registers, CPU/PPU integration, precision, reset/peek/open bus and timer behavior. These checks do not establish hardware-cycle perfection.

### Known accuracy boundaries

Fine scanline rendering, sprite evaluation/overflow, composite-video presentation, rare mapper revisions and certain analog/audio behaviors remain under investigation. There are also original ROM fixtures with contradictory or outdated hardware expectations. 

## Portable timeline

`CipherNES_Core/rewind_history.h` is a platform-independent utility for the frontend's bounded rewind timeline; it stores machine snapshots, XOR-differenced frame images, PCM segments and TAS input cursors. State files and movie formats are versioned; do not rely on compatibility across differently built releases without a specific migration test.

CP011 shares CPU and DMA OAM write-port behavior, including attribute bit masking. Blocked-write address increment remains the earlier approximation because a low-bit-preserving model regressed AccuracyCoin. PAL DMA alias handling suppresses the opposite controller clock on a halted controller read, with bus-data approximation retained.

## Cartridge and peripheral completeness

Mapper 4 honors explicit NES 2.0 volatile CHR RAM sizes when CHR ROM and CHR NVRAM are absent. A missing chip returns open bus, sub-KiB chips mirror physical address lines, and larger chips use the eight 1 KiB bank slots with inversion. Legacy iNES remains 8 KiB; CHR NVRAM and mixed geometry remain outside this correction. Legacy 8 KiB state payloads migrate into installed geometry.

`Vaus.h` models the Arkanoid controller's OUT0-triggered conversion, counter/latch, inverted serial output and independent trigger. The oscillator/RC timing is a deterministic approximation (24 NTSC / 22 PAL CPU cycles per nominal count), not a physical analog model. `ciphernes_set_vaus_connected` and `ciphernes_set_vaus_input` expose NES ports 0/1 (D3 button, D4 serial) and Famicom expansion port 2 ($4016 D1 button, $4017 D1 serial); nominal count 0–511 and boolean fire. CPU and DMA reads share clock logic; peeks do not consume bits. Conflicting Zapper/keyboard selections are rejected. API 15; state v20 appends 39 bytes of Vaus state; v11–19 restore with paddles disconnected. Frontend selection/input mapping and dual-paddle expansion are not implemented. Hardware references: https://www.nesdev.org/wiki/Arkanoid_controller .
