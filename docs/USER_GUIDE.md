# User guide

CipherNES v1.2 provides a native SDL2 desktop frontend for Linux, with a refreshed interface adapted from the CipherSMS v0.4 desktop frontend.

## Console timing (experimental PAL)

NTSC remains the default. Start `./run_ciphernes.sh --region=pal game.nes` for PAL timing, or `./run_ciphernes.sh --region=ntsc game.nes` to explicitly select NTSC. The option can also be used without a ROM path before loading via File. The region applies to the entire session; restart the application to change it. Headless example: `./run_ciphernes.sh --validate game.nes 360 --region=pal`. Region is not inferred from ROM headers; choose it manually. Save states from another region are rejected. TAS files do not record region, so replay in the original timing profile. PAL pacing follows nominal PAL frame rate, and AVI capture uses integer 50 FPS instead of 60. PAL accuracy is still in development (see accuracy report).

## Menus

| Menu | Functions |
| --- | --- |
| File | Load ROM, Load NSF, soft/hard reset, FDS eject/next side, import FDS BIOS, quit |
| Input | Controller, Zapper or Unplugged for either NES port |
| Configure | Controller input, fullscreen, stretched fullscreen, windowed, emulator speed |
| System | Pause emulation, save/load state, slots 1–5 |
| Record | Record, screenshot, stop recording, recording toast/timer options, custom/default AVI folder |
| Audio | Mute, individual NES APU channels |
| TAS | Record/replay digital controller inputs and reset option |
| Cheats | Game Genie management, encoder/decoder and global enable |
| Help | About CipherNES |

The native GTK3 file/folder chooser runs in a short-lived helper process. A cancelled dialog leaves the current selection unchanged. Zenity or KDialog can be used as fallback if GTK is unavailable. FDS BIOS import checks the file is exactly 8192 bytes, then installs it in `bios/disksys.rom`; reopen the disk to use it. No BIOS is included.

## NSF music player

Open File → Load NSF, drag an NSF/NSFe/NSF2 file onto the window, or run `./run_ciphernes.sh music.nsf`. Use Load NSF for a mixed ZIP. All NSF-specific controls now live inside the player; File → Load NSF is the only NSF-specific menubar entry.

- **Player:** metadata, elapsed time, play/pause, stop, restart, previous/next, volume slider, mute, channel activity and individual channel switches. Select Track opens Tracks; Record Audio starts/stops WAV capture. Info shows file and playback details.
- **Tracks:** click a numbered row to start that track; Default Track honors the header. File-supplied NSFe/NSF2 labels are displayed when available. Page Up/Down and mouse wheel navigate long lists. Return to Player or select another tab.
- **Recording:** start/stop PCM WAV capture, choose output folder, restore the default `Recordings/Audio` within the runtime directory, or request that the desktop file manager open the folder (`xdg-open`). Folder changes affect subsequent recordings. Export Current / Export All render offline to a unique NSF_export directory using the current clock/PLAY settings and actual output sample rate, but original mono mix (not the creative mix). Stems toggle exports separate five APU voices and a separate output for each active expansion chip. Header track time/fade is used when present; otherwise Settings duration/fade is used. Cancel preserves completed tracks and removes the partial track. The native modal chooser temporarily interrupts playback while open; switching tabs does not.
- **Settings:** autoplay, start at default track, wrap, automatic next track, cycle duration (60/120/180 seconds), fade (0/5/10 seconds), channel activity, and restore defaults. Auto Advance Mode cycles sequential / repeat track / shuffle within this file; wrap on gives sequential file repeat. Duration/fade are disabled when auto-next is off. Defaults: autoplay/default track/wrap/activity on, auto-next off, 120s duration, 5s fade, volume 100%, mute off, all channels on. Settings persist; NSF mute/channel choices are isolated from game audio.

- **Timing & Audio:** Original uses the loaded file’s header PLAY interval and the original 1,789,773 Hz CPU/APU clock. Custom mode allows independent CPU/APU clock (500,000–4,000,000 Hz, integer Hz) and PLAY rate (10–240 Hz, 0.01 Hz exact entry); click/drag the sliders or click a numeric field, type the value, then press Enter (Esc cancels). Presets set the CPU/APU clock to 50/75/100/125/150/200% and enable Custom. Link PLAY rate to clock scales the header cadence by the clock multiplier, bounded to 10–240 Hz; unlink restores the independent selection (header cadence if never edited). Original/Custom switches retain the last custom settings. Restore Original Timing resets the clock, cadence, link and output rate to Auto (except output rate during WAV capture). CPU/APU clock changes pitch and hardware timing; PLAY rate changes routine cadence and typically tempo. Track state and elapsed playback time are preserved. High/low settings may make some music drivers behave unusually.
- **PCM sample rate:** Auto uses the pre-NSF game/device rate (normally 44.1 kHz), or choose 22,050, 32,000, 44,100, 48,000 or 96,000 Hz. Actual device rate is displayed and used for PCM/WAV; the audio device may negotiate another rate, or capture offline if unavailable. Changing the rate reopens the audio device, which may briefly interrupt sound but does not restart the track. Rate changes are locked during WAV recording to maintain a valid single-rate file. All timing controls persist separately from games; original timing is default on new configurations.

- **Mix / Analysis:** click a channel name for its raw waveform (256 most recent samples). Gain ranges 0–200%; pan −100 to +100; Solo isolates one channel. Expansions switches to six chip-level buses (only declared chips available). Mono/Stereo changes the host device channel count and is locked during WAV capture. Restore Mix returns to original mono and unity gain. Pulse/triangle display programmed frequency, nearest equal-tempered note and register latches; not acoustic pitch detection. Start Log begins a bounded per-track write trace (65,536 entries); Stop Log saves a TSV, Save Log saves a snapshot. Track changes reset the trace. Extract DMC saves the currently programmed $4012/$4013 mapped bytes, not a scan of all DMC samples in the file. Stereo/custom mix and isolated stems are creative digital outputs, not hardware stereo or exact analog decomposition.
- **Seeking:** Player −10 SEC / +10 SEC / +60 SEC buttons re-execute the music driver in bounded chunks, with cancellation. Backward seeks restart the current track and replay using the current settings; forward seeks run silently. Disabled during WAV capture. Long seeks can take time; no arbitrary NSF save state or instant scrub cache.

Shortcuts remain Space, Left/Right, F2, S, M, +/−, F9 screenshot, F10/F12 recording and Esc display modes. Game-only actions are disabled while playing NSF, then restored on opening a game. Supports NTSC NSF v1, NSF2 (including synthetic-tested IRQ and non-returning INIT modes), NSFe labels/time/fade/auth and legacy expansion chips VRC6/VRC7/FDS/MMC5/N163/5B. PAL-only NSF, newer expansion flags, custom VRC7 patch variants and unknown mandatory chunks remain unsupported. Embedded playlist ordering is intentionally not used. Analog expansion fidelity and broad real-file compatibility remain unverified.

[Player](../assets/screenshots/nsf-player.png) · [Tracks](../assets/screenshots/nsf-tracks.png) · [Recording](../assets/screenshots/nsf-recording.png) · [Settings](../assets/screenshots/nsf-settings.png) · [Timing & Audio](../assets/screenshots/nsf-timing.png) · [Mix / Analysis](../assets/screenshots/nsf-mixer.png)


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

Select **Controller** again to return that port to its keyboard/gamepad mapping. Choose Unplugged in the same port submenu to disconnect it. The peripheral selection is saved in `CipherNES.cfg`; existing configurations default to standard controllers. Both ports may select Zapper independently, but the desktop currently supplies the same mouse to both guns. The opposite standard controller continues to work. Zapper state has been included since save-state format 17. The current game state format is 20; older supported states retain migration limitations. The frontend's selected peripheral remains authoritative when live emulation resumes. TAS `.ci` files store only pad bytes, so TAS recording/playback requires standard controllers; switch back before using it. Switching peripheral type clears rewind history rather than mixing incompatible input histories.

The optical response is an approximation of CRT light persistence using actual beam-timed PPU pixels, not a game-specific hitbox or mouse-coordinate cheat. Real light-gun games and optical calibration still need dedicated validation.

## Emulator features

**Rewind:** Stores bounded frame history, machine state, image deltas, captured PCM and recorded input cursor; reverse audio uses captured samples. Branching backward discards future TAS inputs. The rewind budget is bounded (tested at 600 frames / 64 MiB).

**Fast-forward:** Raises emulation playback to about 150% with continuous audio resampling; it is disabled during active TAS recording. Forward-only AVI capture also limits rewind/fast-forward.

**States and movies:** Save-state and host TAS formats are versioned. Current states may not load in older app builds (or vice versa); keep a backup. Do not load a state without necessary recorded-input history while a TAS recording is active.

**Game Genie:** Cheat input and application are frontend-controlled; test each cheat independently and retain the original ROM.

## Supported files and legal data

The core handles supported NES iNES/NES 2.0, supported UNIF and FDS images, plus NTSC NSF v1, NSF2 and NSFe in the separate music player; the Linux frontend additionally searches supported `.zip` containers for loadable images. Other disc, audio and unrecognized image formats may not load. Vaus support is core API only, not yet selectable in the desktop input menu. FDS play requires an **8192-byte** `disksys.rom` obtained legally by the user and installed under the per-user `bios/` folder listed in the [build guide](BUILDING.md).

No commercial game ROMs, external test binaries or BIOS images are distributed with the project.

## Saving and capturing

The Record menu lets you configure an AVI folder or explicitly restore `Videos/`. The AVI folder, recording toast/timer preferences and save-state slot persist in the existing configuration. Optional toast/timer overlays in captured AVI retain CipherNES behavior.

All user-writable files are kept in the platform's per-user data root, not the executable directory. The application creates directories such as `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `bios/`, `config/` and `logs/` without erasing their contents. See [platform storage](BUILDING.md#per-user-data-paths).

## About CipherNES

Open **Help → About** to see the CipherNES logo, studio name, version and supported platform. The artwork is embedded in the native Linux frontend, so it also works when running without the source tree.
