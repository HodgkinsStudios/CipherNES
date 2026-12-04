# User guide

CipherNES v1.1.1 provides a native SDL2 desktop frontend for Linux, with a refreshed interface adapted from the CipherSMS v0.4 desktop frontend.

## Menus

| Menu | Functions |
| --- | --- |
| File | Load ROM, soft/hard reset, FDS eject/next side, import FDS BIOS, quit |
| Input | Controller, Zapper or Unplugged for either NES port |
| Configure | Controller input, fullscreen, stretched fullscreen, windowed, emulator speed |
| System | Pause emulation, save/load state, slots 1–5 |
| Record | Record, screenshot, stop recording, recording toast/timer options, custom/default AVI folder |
| Audio | Mute, individual NES APU channels |
| TAS | Record/replay digital controller inputs and reset option |
| Cheats | Game Genie management, encoder/decoder and global enable |
| Help | About CipherNES |

The native GTK3 file/folder chooser runs in a short-lived helper process. A cancelled dialog leaves the current selection unchanged. Zenity or KDialog can be used as fallback if GTK is unavailable. FDS BIOS import checks the file is exactly 8192 bytes, then installs it in `bios/disksys.rom`; reopen the disk to use it. No BIOS is included.

## Core controls

| Action | Default |
| --- | --- |
| Open a ROM or ZIP | File → Load ROM, command-line path, or supported drag-and-drop |
| Controller mapping | Configure → Controller Input |
| Zapper light gun | Input → Port 1 or Port 2 → Zapper; mouse aim, left click |
| Display mode cycle | `Esc`: windowed → aspect-preserving fullscreen → stretched fullscreen |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind | Hold `R` |
| Fast-forward | Hold `T` |
| TAS recording | TAS menu (when enabled) |

Controller Input has separate keyboard and pad cells. Select a cell, press the appropriate key or pad control, then Save. Unassign clears the selected cell only; Reset Defaults restores working mappings; Return discards unsaved edits. Esc cancels capture or closes the panel. Emulation pauses while the menus or panels are active. Controller bindings support keyboard and gamepad buttons, axes, hats and triggers. Hot-plugging and switches between input devices are frontend responsibilities. 

### Zapper light gun

Select **Input → Port 1 → Zapper** or **Input → Port 2 → Zapper** (most NES light-gun games expect Port 2). Move the normal mouse pointer over the NES image to aim and press/release the left mouse button to fire. Letterboxing and areas outside the NES image are dark; clicking a letterbox can simulate an off-screen shot. The menu and configuration screen do not fire the gun. Aim uses the same viewport as rendering in windowed, aspect-correct fullscreen and stretched fullscreen modes. In fullscreen with a Zapper selected, move to the topmost edge to reveal the menu, or use Esc to cycle display modes.

Select **Controller** again to return that port to its keyboard/gamepad mapping. Choose Unplugged in the same port submenu to disconnect it. The peripheral selection is saved in `CipherNES.cfg`; existing configurations default to standard controllers. Both ports may select Zapper independently, but the desktop currently supplies the same mouse to both guns. The opposite standard controller continues to work. Zapper state is included in save states (format 17); older supported states still load. The frontend's selected peripheral remains authoritative when live emulation resumes. TAS `.ci` files store only pad bytes, so TAS recording/playback requires standard controllers; switch back before using it. Switching peripheral type clears rewind history rather than mixing incompatible input histories.

The optical response is an approximation of CRT light persistence using actual beam-timed PPU pixels, not a game-specific hitbox or mouse-coordinate cheat. Real light-gun games and optical calibration still need dedicated validation.

## Emulator features

**Rewind:** Stores bounded frame history, machine state, image deltas, captured PCM and recorded input cursor; reverse audio uses captured samples. Branching backward discards future TAS inputs. The rewind budget is bounded (tested at 600 frames / 64 MiB).

**Fast-forward:** Raises emulation playback to about 150% with continuous audio resampling; it is disabled during active TAS recording. Forward-only AVI capture also limits rewind/fast-forward.

**States and movies:** Save-state and host TAS formats are versioned. Current states may not load in older app builds (or vice versa); keep a backup. Do not load a state without necessary recorded-input history while a TAS recording is active.

**Game Genie:** Cheat input and application are frontend-controlled; test each cheat independently and retain the original ROM.

## Supported files and legal data

The core handles supported NES iNES/NES 2.0, supported UNIF and FDS images; the Linux frontend additionally searches supported `.zip` containers for loadable images. Other disc, audio and unrecognized image formats may not load. FDS play requires an **8192-byte** `disksys.rom` obtained legally by the user and installed under the per-user `bios/` folder listed in the [build guide](BUILDING.md).

No commercial game ROMs, external test binaries or BIOS images are distributed with the project.

## Saving and capturing

The Record menu lets you configure an AVI folder or explicitly restore `Videos/`. The AVI folder, recording toast/timer preferences and save-state slot persist in the existing configuration. Optional toast/timer overlays in captured AVI retain CipherNES behavior.

All user-writable files are kept in the platform's per-user data root, not the executable directory. The application creates directories such as `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `bios/`, `config/` and `logs/` without erasing their contents. See [platform storage](BUILDING.md#per-user-data-paths).

## About CipherNES

Open **Help → About** to see the CipherNES logo, studio name, version and supported platform. The artwork is embedded in the native Linux frontend, so it also works when running without the source tree.
