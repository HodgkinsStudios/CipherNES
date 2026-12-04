# Core architecture and mapper support

## Boundaries

```text
Linux (SDL2) ───► CipherNES_Core (native C++) ───► frame/audio/state
                      └─ CPU · PPU · APU · bus · DMA · cartridge · FDS
```

`CipherNES_Core/ciphernes_core.h` declares the C-compatible public interface; `ciphernes_get_api_version()` should match the header's `CIPHERNES_API_VERSION` (currently **13**). The ABI exposes create/destroy, cartridge and disk loading, frame and clock stepping with controller bytes and per-port Zapper input, framebuffer/PCM access, audio settings, resets and state serialization. The core is compiled into the Linux executable. A dynamic shared-library distribution is not implied by this structure.

The frontend owns SDL2 display/audio devices, frame pacing, file dialogs, user controllers, configuration, screenshots, rewind/fast-forward, TAS management, capture and save-file UI. It must not duplicate hardware timing rules.

## Hardware components

- **CPU (Ricoh 2A03):** 6502-family execution, page crossings, interrupt/reset sequencing, unofficial instruction behavior, dummy bus transactions and DMA-related stalls.
- **PPU (Ricoh 2C02):** 256×240 ARGB32 output, scanline/dot timing, background/sprite fetches, VRAM scrolling, palette memory, sprite-zero hit/overflow, register side effects, VBL/NMI and open bus.
- **APU:** Two pulse channels, triangle, noise and DMC with frame counter, envelopes, length/sweep controls, sample generation and DMC/IRQ bus interactions.
- **Bus and DMA:** Internal RAM mirrors, CPU/PPU/APU registers, controller serial reads, OAM/DMC DMA arbitration and mapper-visible address activity.
- **Cartridge:** iNES and NES 2.0 parsing, PRG/CHR ROM/RAM, mirroring, battery-backed RAM, mapper/submapper detection, optional FDS disks and BIOS integration.

The core uses an NTSC-oriented master-clock model, not host frame duration, for hardware ordering. Timing-sensitive behavior is an ongoing accuracy target; no general statement of complete cycle perfection is implied.

### Zapper peripheral

`Zapper.h` holds two independent sensor/trigger states in `Bus`. `Bus::clock()` samples the actual visible pixel after its PPU dot only when at least one Zapper is connected. A 9×9 aperture and weighted RGB luma threshold approximate light detection; brighter pixels retain an active-low D3 response for about 19–26 scanlines. D4 represents the mouse trigger. These durations follow [NESdev Zapper documentation](https://www.nesdev.org/wiki/Zapper); aperture, luma thresholds and trigger-switch mechanics are approximations. Reads use the same pin logic for CPU and DMA conflicts; standard serial controller shifting remains intact when Zapper is not selected. Port 2 Zapper takes priority over overlapping Family BASIC keyboard data lines. There is no forced hit or game-specific behavior.

The API exposes `ciphernes_set_zapper_connected` and `ciphernes_set_zapper_input` with zero-based port numbers, native 256×240 coordinates and a Boolean trigger. Off-screen coordinates are represented by (-1,-1). Save-state v17 appends 36 bytes for both devices (connection, trigger, coordinates and sensor expiry); v11–16 remain readable with Zappers disconnected. The desktop retains its configured device types across live sessions and synchronizes them before the next frame.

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
