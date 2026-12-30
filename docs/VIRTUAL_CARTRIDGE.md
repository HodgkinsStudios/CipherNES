# Virtual cartridge replacement (advanced)

This laboratory feature is an idealized, stable-power operation inside the emulator. It is intended for authored diagnostic programs that deliberately continue from internal CPU RAM while changing their virtual cartridge. It is not advice to perform a live cartridge exchange on physical hardware.

## Use

1. Run an appropriate diagnostic in the ordinary strict home-console configuration.
2. When its authored RAM-resident waiting condition is reached, open **System**. Gameplay is suspended while viewing that page.
3. Select **Virtual cartridge replacement (advanced)**. The action is available only if the CPU is executing from internal RAM with a safe bus condition. Choose the actual target cartridge or disk image.
4. Review the target name and SHA-256 identity in the confirmation. Confirm **Replace virtually** only for the intended target. The emulator validates the strict target image and its prerequisites before committing the replacement. It may finish the already-started RAM instruction, at most 24 real master dots.
5. The new cartridge identity is displayed and the machine stays paused. Press the normal pause/resume control (Space) to continue the guest's original program. A normal cold ROM load ends this virtual session.

The target is powered up as a new board. CPU registers, internal RAM, PPU and APU state, controllers and clock progression are retained. The target board's own cartridge memory and mapper state are not copied from the old cartridge. In particular, motherboard CIRAM is the same two physical pages even when a target mapper requires a distinct internal storage representation, such as MMC5, N163, mapper 158, 207 or 218. The exact 2 KiB are carried across; no guest display or address is fabricated. Cartridge-owned CHR RAM, ExRAM and external four-screen memory are not transferred.

The old board's persistent data is handled through the existing save mechanism; a known unflushed battery/shared save or a collision in save backing prevents replacement. No ROM image is modified. A target Famicom Disk System image requires the user's valid installed FDS BIOS, as for the ordinary disk loader.

## Boundaries

- Ordinary home-console source, strict mode, default connected standard ports, no conflicting extended devices, no Game Genie, no active TAS or AVI capture. Specialized console boards, ambiguous four-screen state, unsupported target geometry, and replacing from an active FDS session are excluded.
- The CPU must be in ordinary internal RAM execution, without pending DMA, interrupt or board bus transactions. An unsuccessful boundary attempt can execute only the bounded real completion of the current instruction, and reports whether dots advanced.
- This is a single ephemeral replacement session. Existing save-state and CI/FM2/BK2 movie formats cannot represent cartridge exchanges or cross-image state. Rewind history is cleared, state capture/restore, recovery, rewind, TAS and reset controls are unavailable until a normal cold reload. The old cheat mapping is removed and new Game Genie patches are unavailable.
- Ordinary cold loads, states, reset, movie playback and compatibility behavior remain unchanged.

The feature enables authentic execution of the supplied virtual-replacement-dependent test programs. It is not a guarantee of physical electrical hot-swapping, analog audio calibration or complete support for every cartridge assembly. See [new test progress](NEW_TEST_PROGRESS.md) for the exact tested identities, observed guest behavior and remaining physical/measurement limitations.
