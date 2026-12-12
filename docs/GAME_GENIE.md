# Game Genie boot

Optional original firmware execution is independent of the saved cheats in Tools → Game Genie. See [user guide](USER_GUIDE.md) for controls and [accepted image identities](GAME_GENIE_FIRMWARE.csv) for exact SHA-256 hashes. No firmware is bundled.

## Hardware and lifecycle

The selected cartridge is disconnected while firmware runs. The 4 KiB firmware is mirrored at $C000–$FFFF, with open bus at $8000–$BFFF, generated pattern-table gate logic and vertical CIRAM wiring. The emulator captures decoded registers $8001–$800C and the $8000 control write, then switches the cartridge bus without restarting the CPU. Three temporary slots support replacement and comparison codes; the first enabled matching slot has priority. Comparison uses the value after enabled persistent patches. Neither layer edits ROM bytes. See [NESdev hardware reference](https://www.nesdev.org/wiki/Game_Genie).

Firmware import validates the whole stored image; two accepted oversized historical dumps contain the same firmware as the ordinary dump. Invalid imports cannot overwrite a valid installation. The boot toggle is off at startup and unavailable without validated firmware. Missing or corrupted firmware on load produces a notice and ordinary boot. NSF/FDS and unusual trainer-bootstrap cartridges bypass the overlay.

Temporary codes are never saved or serialized. Soft reset retains them; hard reset reopens the firmware, and new loads/unload/quit discard them. State/rewind is guarded during entry; after handoff state restoration uses the current boot's temporary layer. Legacy input-only TAS is unavailable in Game Genie sessions and remains available on normal loads.

## Verified scope

The three accepted images passed seven real-controller-driven scenarios each in NTSC and PAL, including no-code boot, 6/8-character codes, all three slots, compare hit/miss over persistent codes, reset and state lifecycle. The SDL acceptance suite passed 20 checks plus startup validation in each region. Super Mario Bros. and Captain Skyhawk reached title screens through actual firmware with no codes. ROM-free hardware coverage includes CPU mirror addresses, PPU gate addresses and register/layer/passthrough behavior. See [accuracy](ACCURACY.md). Physical accessory electrical behavior, broad cartridge coverage and physical controller/desktop testing are not certified.
