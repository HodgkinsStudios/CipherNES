# User guide

CipherNES v0.3.8 provides a native SDL2 desktop frontend for Linux, with the redesigned compact desktop interface.

For release verification and the scope of startup compatibility, see [release notes](CHANGELOG.md#v132) and [compatibility](COMPATIBILITY.md). A bad-dump filename label alone is not a reason to reject an image.

## Quick start

1. Download and extract the [Linux release](https://github.com/HodgkinsStudios/CipherNES/releases/latest), or follow the [build guide](BUILDING.md).
2. Run `./run_ciphernes.sh` from the extracted or built directory.
3. Choose **File → Open ROM** or **File → Open NSF**. Configure your controls under **Settings → Controller configuration**.

**On this page:** [Timing](#console-timing-experimental-pal-and-dendy) · [Menus](#menus) · [Controls](#core-controls) · [NSF player](#nsf-music-player) · [Peripherals](#emulator-features) · [Saving and capturing](#saving-and-capturing).

## Console timing (experimental PAL and Dendy)

NTSC is the default. The region applies to the entire session; restart CipherNES to change it. Region is not inferred from ROM headers.

| Region | Launch example | Status |
| --- | --- | --- |
| NTSC | `./run_ciphernes.sh --region=ntsc game.nes` | Default |
| PAL | `./run_ciphernes.sh --region=pal game.nes` | Experimental; 50 FPS AVI capture |
| Dendy | `./run_ciphernes.sh --region=dendy game.nes` | Experimental; 50 FPS AVI capture |

The option also works without a ROM path; then open a game from the File menu. Headless example: `./run_ciphernes.sh --validate game.nes 360 --region=pal`.

**Save-state compatibility:** Format 23 distinguishes all three regions and rejects cross-region loads. Older supported NTSC/PAL states are intended to migrate, but actual legacy-file migration is not certified; older executables cannot read format 23. Corrected mapper identities may reject older states. Back up your saves and states before upgrading. TAS files do not record region, so replay using the original timing profile. Physical Dendy hardware and full gameplay are unverified; see [accuracy](ACCURACY.md).

## MMC3 IRQ hardware profiles

- `./run_ciphernes.sh --mmc3-irq=auto game.nes` (default): select the alternate IRQ behavior for explicitly tagged NES 2.0 mapper 4 submappers 1 (MMC6) and 4 (NEC); for legacy iNES only, consult the exact-image SHA-256 table before falling back to standard IRQ behavior for unknown images. MC-ACC remains a separate fixed counter.
- `./run_ciphernes.sh --mmc3-irq=nec game.nes`: manually select alternate IRQ behavior for standard mapper 4 or MMC6.
- `./run_ciphernes.sh --mmc3-irq=sharp game.nes`: manually select standard IRQ behavior.

The session-wide launch option applies to normal desktop loads (including ZIP) and headless validation, benchmarking and captures. There is no in-app selector or per-game persistent override. Legacy headers do not identify the IRQ revision. The curated cartridge database recognizes three verified diagnostic files by complete original bytes (including header), independently of filename or ZIP container. The database selects IRQ behavior only, not MMC6 RAM wiring. Modified or unknown images are not inferred from names; explicit NES 2.0 board metadata is authoritative and manual overrides retain priority on supported boards. Non-mapper-4 desktop loads are unaffected; headless explicit overrides on non-mapper-4 are rejected. MC-ACC ignores IRQ revision overrides. Choose the same profile when restoring a save state or playing a TAS: profile overrides are not serialized. The MMC6-named test verifies alternate IRQ timing, not MMC6 RAM protection.

## Menus

| Menu | Functions |
| --- | --- |
| File | Open ROM, verified Vs. DualSystem pair or NSF; import FDS BIOS or Game Genie ROM; quit |
| Emulation | Pause/resume, reset, save/load state, slots 1–5, speed, FDS disk controls |
| View | Windowed, fullscreen, stretched fullscreen, status bar, screenshot |
| Settings | Preferences, controller configuration, per-port devices, Family BASIC, mute and APU channels |
| Tools | Video recording, TAS recording/playback, Game Genie (cheats, encoder/decoder and firmware boot), Data Recorder |
| Help | Keyboard shortcuts, About CipherNES |

### Vs. System arcade controls (recognized single-cabinet ROMs only)

An **Arcade** menu appears automatically when the core identifies an active supported Vs. UniSystem cabinet. Ordinary NES/Famicom/NSF sessions retain their existing six menus. Use **Insert Coin 1 (F3)**, **Insert Coin 2 (F4)** or **Service pulse (F7)**. Existing F5 save-state, F6 slot and other reserved shortcuts remain unchanged. One key press sends one frame-timed contact pulse (about 65 ms); held inputs do not repeat, consecutive same-contact pulses are separated by two inactive emulated frames. While paused, menu actions queue a pulse until resume. Focus loss or reset cancels pending contacts.

**Arcade → Cabinet settings** pauses gameplay, shows all eight raw DIP positions, and permits separate keyboard and gamepad-button remapping. Click a key or button field to capture a binding; Backspace clears a keyboard binding and Clear Pad clears the selected gamepad field. Escape cancels capture or closes the panel. Reserved or already bound inputs are rejected; a binding conflicting with later controller changes is ignored while that conflict exists. Gamepad buttons are read from the currently assigned controller ports. All changes save immediately. Raw switch meanings vary by game; all-off is an unverified baseline, not a universal factory default. Reset if a title samples the switches only at boot.

DIP settings and the two software counts of emitted coin pulses are stored in `Arcade/<original SHA-256>.cfg` below the per-user runtime root. A renamed or ZIP-contained identical original shares its settings; different bytes have separate settings. Counts are not physical electromechanical meter emulation or guaranteed game credits. Reset counts only affects the host record. Keyboard/gamepad bindings are global in `CipherNES.cfg`. TAS recording/playback and rewind are unavailable only in recognized arcade sessions because the existing recording/state history format omits cabinet contacts. Manual save states remain available, and loading a state cancels pending pulses; host settings/counters do not rewind. Unrecognized or dual-system images are not forced into cabinet mode. Dual-system cartridges have a separate explicit paired session; cabinet electrical timing remains an open task.

### Vs. DualSystem paired cabinet (experimental)

Open either recognized split-ROM half through File → Open ROM; the other exact SHA-256 companion is discovered in the same directory regardless of filename or extension. Otherwise choose File → Open Vs. DualSystem and select both originals manually, or launch `./run_ciphernes.sh --vs-dual first.nes second.nes`. Balloon Fight, two Baseball revisions, Wrecking Crew and Mahjong are verified. Combined NES 2.0 mapper 99 type 5 images are supported through Open ROM or `--vs-dual-combined path.nes`; asymmetric type 6 is synthetic-tested only. Mixed or altered legacy pairs are rejected. ZIP-member pairing and unverified legacy pairs are not supported.

Both displays retain their original aspect ratio. Each side has two independent controller ports and three cabinet contacts; standard mapped gamepads are assigned in device order to ports 1–4. The keyboard defaults in this session are:

| Port | Directions (up/down/left/right) | A / B / Start / Select |
| --- | --- | --- |
| Primary 1 | Arrow keys | Z / X / Enter / Right Shift |
| Primary 2 | W/S/A/D | Q / E / R / T |
| Secondary 1 | I/K/J/L | U / O / P / H |
| Secondary 2 | 8/5/4/6 (number row) | 7 / 9 / 0 / 1 |

Primary coin 1/coin 2/service use F3/F4/F7; secondary uses F9/F10/F11. F1 opens or closes the DIP panel (click a switch; both screens pause), F2 resets both consoles (Shift+F2 for hard reset), Space pauses, M toggles sound, F5 saves and F6 loads the paired state, and Escape returns to the previous session or exits a command-line paired session. The normal single-console shortcuts remain unchanged outside the paired session. Shared RAM and each cabinet's DIP values and software pulse counters are saved on orderly exit under `Arcade/DualSystem/<primary SHA-256>_<secondary SHA-256>/`. A malformed saved RAM or settings file is rejected without overwriting it. Coin counts are host pulse counts, not mechanical meter emulation. DIP defaults are raw all-off, not verified factory defaults.

F5/F6 use a separate frame-boundary `paired.vds` file in the per-pair directory. Restoration uses the active immutable ROM copies and validates the complete snapshot before replacing the session. DIP/counter settings remain live; pending contacts and queued audio are cleared. Tab opens four-port keyboard/gamepad/raw joystick remapping. F8 records, F12 plays/stops the paired movie and Backspace rewinds one paired frame. See [paired controls](VS_DUAL_INPUT.md) and [timeline](VS_DUAL_TIMELINE.md). Additional cabinet revisions, exact watchdog/arbitration and physical controller/audio validation remain pending. Single-console save states and TAS files are never used for a paired cabinet.

The desktop interface uses system sans-serif fonts when the optional Cairo runtime is present. Appearance defaults to System (launch-time GNOME color-scheme or an environment hint); Settings → Preferences → General permits explicit Light or Dark selection. Theme and status bar settings are saved in `CipherNES.cfg`, without changing existing input or NSF settings. The game viewport remains aspect-preserving except in explicitly stretched mode. Ctrl+F1 opens keyboard menu navigation; arrows select menus/items, Enter activates and Escape dismisses. Ctrl+O opens the ROM chooser. Existing game shortcuts are unchanged. Preferences and configuration panels pause emulation; changes in Preferences apply immediately, while controller mappings retain explicit Save/Return semantics.

Preferences categories: General, Video, Audio, Input, Emulation, Recording and Advanced. The hardware region, composite/RGB decoder and MMC3 IRQ profile can be selected before loading a ROM and remain session-only, matching the existing command-line behavior. Game audio/peripheral controls are disabled during NSF playback; the six-tab music player retains its own settings. Vaus is still core API only.

The native GTK3 file/folder chooser runs in a short-lived helper process. A cancelled dialog leaves the current selection unchanged. Zenity or KDialog can be used as fallback if GTK is unavailable. FDS BIOS import checks the file is exactly 8192 bytes, then installs it in `bios/disksys.rom`; reopen the disk to use it. No BIOS is included.

## NSF music player

Open File → Open NSF, drag an NSF/NSFe/NSF2 file onto the window, or run `./run_ciphernes.sh music.nsf`. Use Open NSF for a mixed ZIP. All NSF-specific controls now live inside the player; File → Open NSF is the only NSF-specific menubar entry.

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
| Open a ROM or ZIP | File → Open ROM, command-line path, or supported drag-and-drop |
| Controller mapping | Settings → Controller configuration |
| Zapper light gun | Settings → Port 1 or Port 2 → Zapper; mouse aim, left click |
| Display mode cycle | `Esc`: windowed → aspect-preserving fullscreen → stretched fullscreen |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind | Hold `R` |
| Fast-forward | Hold `T` |
| TAS recording | Tools → TAS recording / playback (when enabled) |

Controller configuration uses separate Port 1 and Port 2 tabs with keyboard and gamepad binding columns. Select a cell, press the appropriate key or pad control, then Save. Unassign clears the selected cell only; Reset Defaults restores working mappings; Return discards unsaved edits. Esc cancels capture or closes the panel. Emulation pauses while the menus or panels are active. Controller bindings support keyboard and gamepad buttons, axes, hats and triggers. Hot-plugging and switches between input devices are frontend responsibilities. 

### Zapper light gun

Select **Settings → Port 1 → Zapper** or **Settings → Port 2 → Zapper** (most NES light-gun games expect Port 2). Move the normal mouse pointer over the NES image to aim and press/release the left mouse button to fire. Letterboxing and areas outside the NES image are dark; clicking a letterbox can simulate an off-screen shot. The menu and configuration screen do not fire the gun. Aim uses the same viewport as rendering in windowed, aspect-correct fullscreen and stretched fullscreen modes. In fullscreen with a Zapper selected, move to the topmost edge to reveal the menu, or use Esc to cycle display modes.

Select **Controller** again to return that port to its keyboard/gamepad mapping. Choose Unplugged in the same port submenu to disconnect it. The peripheral selection is saved in `CipherNES.cfg`; existing configurations default to standard controllers. Both ports may select Zapper independently, but the desktop currently supplies the same mouse to both guns. The opposite standard controller continues to work. Zapper state has been included since save-state format 17. The current game-state format is 23; older supported states retain migration limitations. The frontend's selected peripheral remains authoritative when live emulation resumes. TAS `.ci` files store only pad bytes, so TAS recording/playback requires standard controllers; switch back before using it. Switching peripheral type clears rewind history rather than mixing incompatible input histories.

The optical response is an approximation of CRT light persistence using actual beam-timed PPU pixels, not a game-specific hitbox or mouse-coordinate cheat. Real light-gun games and optical calibration still need dedicated validation.

## Emulator features

### Power Pad / Family Trainer (v1.2.1)

Choose **Settings → Port 2 → Power Pad Side B** (or Side A, as required by the game). Port 1 is also available. For the Famicom expansion-port protocol, choose **Family Trainer Side A/B** under Port 2; the standard controller D0 line is retained. Select Controller or Unplugged to remove the mat. All selections are manual, including NES 2.0 cartridges.

Default 12-cell keyboard layout (numeric keypad, left to right, top to bottom):

| Row | Left | Left-center | Right-center | Right |
|---|---|---|---|---|
| Top | KP7 | KP8 | KP9 | KP/ |
| Middle | KP4 | KP5 | KP6 | KP* |
| Bottom | KP1 | KP2 | KP3 | KP- |

Side B is numbered 1–12 in row order; Side A reverses each row of physical sensors. All twelve cells are available even where side A lacks printed markings. Simultaneous presses are supported; keyboard hardware rollover can limit which combinations a real keyboard reports. Both ports initially use the same keyboard layout; assign distinct keys for independent simultaneous mats. The default pad bindings are raw joystick buttons 1–12, suitable for a USB mat exposing such buttons. Open **Settings → Controller configuration** after selecting the mat to remap each cell's key and pad input individually, including buttons, axes or hats. Select the host device and Save; Return discards unsaved edits. Standard-controller/special bindings are preserved, and can be edited with Controller selected. Mat keys take precedence over ordinary non-Ctrl keyboard shortcuts; choose nonoverlapping bindings where possible. Mat input is neutral while the configuration screen/menu is open or the window is unfocused. Family Trainer uses port 2's assigned USB device for the mat and retains standard port 2 keyboard input (not that same USB device as a joypad). Port 1 can remain a standard controller.

Power Pad / Family Trainer state (including serial progress and selected rows) was introduced in game state v21 and is retained in format 23. Older supported game states load with mats disconnected; frontend settings are reapplied before live frames. Peripheral changes clear rewind history. The original TAS .ci format remains unchanged and only supports standard controller input: select Controller before recording/playing a movie. The Family Trainer row settling analog behavior, physical mat adapters, automatic header selection, and broad commercial gameplay remain unverified or unimplemented; see [peripheral acceptance](PERIPHERAL_ACCEPTANCE.md).

**Rewind:** Stores bounded frame history, machine state, image deltas, captured PCM and recorded input cursor; reverse audio uses captured samples. Branching backward discards future TAS inputs. The rewind budget is bounded (tested at 600 frames / 64 MiB).

**Fast-forward:** Raises emulation playback to about 150% with continuous audio resampling; it is disabled during active TAS recording. Forward-only AVI capture also limits rewind/fast-forward.

**States and movies:** Save-state and host TAS formats are versioned. Current states may not load in older app builds (or vice versa); keep a backup. Do not load a state without necessary recorded-input history while a TAS recording is active.

**Game Genie (v1.2.1):** Tools → Game Genie manages persistent game-specific codes and master enable. Optional original firmware boot is independent:

1. File → Import Game Genie ROM: select an exact verified iNES image you supply. [Accepted image hashes](GAME_GENIE_FIRMWARE.csv). No firmware included. Import validates the entire file and installs `GG/GameGenie.nes` in the runtime root.
2. Tools → Game Genie → Boot through Game Genie: check to enable for subsequent cartridge loads. Unchecked on every application startup; disabled if missing or invalid. Revalidation on boot prevents loading a corrupt installation.
3. Load a cartridge normally, then use your mapped pad controls to enter up to three 6- or 8-character codes on the authentic firmware screen. Start launches the game, even with no codes.
4. If existing Cheats master enable was active, enabled saved codes for the selected game apply first; the firmware codes compare against and layer over that result. Temporary codes never enter the saved cheat list or state file and never rewrite the ROM.

Soft reset retains temporary codes; hard reset reopens firmware with empty slots, reload/new game/unload/quit discards them. Toggle changes apply to next load. State/rewind unavailable until handoff; subsequent state loads use current boot's codes, never restore a prior boot's temporary codes. Input-only TAS recording/replay is disabled for Genie sessions (not ordinary loads). FDS/NSF bypass; special trainer bootstrap may fall back to normal boot. Physical accessory electrical behavior and broader game coverage remain unverified. See [Game Genie boot details](GAME_GENIE.md).

## Supported files and legal data

The core handles supported NES iNES/NES 2.0, supported UNIF and FDS images, plus NTSC NSF v1, NSF2 and NSFe in the separate music player; the Linux frontend additionally searches supported `.zip` containers for loadable images. Other disc, audio and unrecognized image formats may not load. Vaus support is core API only, not yet selectable in the desktop input menu. FDS play requires an **8192-byte** `disksys.rom` obtained legally by the user and installed under the per-user `bios/` folder listed in the [build guide](BUILDING.md).

No commercial game ROMs, external test binaries or BIOS images are distributed with the project.

## Saving and capturing

Tools → Video recording lets you configure an AVI folder or explicitly restore `Videos/`. The AVI folder, recording toast/timer preferences and save-state slot persist in the existing configuration. Optional toast/timer overlays in captured AVI retain CipherNES behavior.

By default generated runtime files are kept in `~/.local/share/HodgkinsStudios/CipherNES/`, not the executable directory. `CipherNES.cfg` remains at the root for backward compatibility. Explicitly selected AVI/audio output folders and explicit CLI capture paths are exceptions. ZIP ROM extraction uses a private temporary subdirectory of `cache/roms/`, removed on normal load completion. Existing user data is not moved or deleted. The application creates directories such as `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `GG/`, `bios/`, `config/`, `logs/`, `Cassettes/`, `Recordings/Audio/`, `roms/` and `cache/roms/` without erasing their contents. See [platform storage](BUILDING.md#per-user-data-paths).

## About CipherNES

Open **Help → About** to see the CipherNES logo, studio name, version and supported platform. The artwork is embedded in the native Linux frontend, so it also works when running without the source tree.

## Family BASIC keyboard and Data Recorder (v1.2.1)

Load a compatible Family BASIC cartridge (not supplied). Settings → Family BASIC keyboard → Auto honors supported cartridge metadata (NES 2.0 expansion device $23 and known legacy identification); Connect keyboard forces it on; Disconnect keyboard turns it off. Disconnect overlapping peripherals first. The 72-key physical matrix is mapped to PC scancodes rather than text characters. F12 switches between BASIC keyboard capture and host shortcuts when connected (use Tools → Video recording for AVI stop while captured). The ordinary PC letters, numbers, punctuation, F1–F8, arrows, Enter, Shift, Home, Insert, Backspace and Space are mapped. Special defaults: Right Alt = KANA, Left Alt = GRPH, Pause = STOP, grave = @, apostrophe = :, equals = ^, Right Ctrl = _, backslash = YEN. Left Ctrl is CTRL. Select Virtual keyboard for all matrix keys, click a key, or latch modifiers using the displayed Shift controls. Choose Remap virtual key, click a cell and press a host key (F11/F12 reserved); Reset keyboard mappings restores defaults. Mappings and connection mode persist. Release capture with F12 to use host shortcuts; menu-based controls remain available. Input is cleared on focus loss.

**Data Recorder:** With the keyboard connected, Tools → Data Recorder offers New cassette, Open CNT / WAV, Play, Record (append), Stop, Rewind, Fast forward to end, Save cassette copy, Export WAV, Eject, and Recorder panel. The panel also has a clickable position bar. To save a program, make a new cassette, start recording, then use the cartridge's own SAVE workflow. Stop the recorder when finished; the digital recording is saved in the runtime `Cassettes/` folder as `tape_N.cnt`. To load, open a tape or rewind an existing one, start playback at the correct point in the cartridge's LOAD workflow, and stop when complete. The cartridge, not CipherNES, encodes and decodes its own data. Recording only appends at the end of a tape recorded at the current region clock; use New cassette for a fresh recording. Files are never intentionally overwritten; modified tapes get numbered copies on Stop, rewind/seek, eject or ROM switch. Explicit Save cassette copy also writes a copy. Keep important recordings separately from save states. The native CNT1 format stores digital pulse durations at the recording CPU clock; it is a CipherNES-specific format. Maximum one million runs or two hours, whichever comes first. WAV import accepts uncompressed 8/16-bit mono/stereo PCM, 8–192 kHz, with a zero-threshold digital slicer and a roughly 64 MB input limit; WAV export is 96 kHz 16-bit mono with a 32-million-sample limit. WAV conversion is lossy in timing; retain native files for exact digital signal storage. No guarantee of recovery from noisy real cassette recordings. The recorder advances with emulated CPU clocks, not wall time, including during normal speed changes; it stops progressing while emulation is paused. State v22 includes the complete mounted tape, transport position/phase and output level; rewind restores them, and transport commands clear rewind history. Existing supported old state formats migrate without a mounted cassette. Old `.ci` TAS files remain supported only with ordinary digital controllers; no TAS Studio.

## Real-cartridge manual acceptance

See [Peripheral acceptance and manual testing](PERIPHERAL_ACCEPTANCE.md) for exact ROM hashes, verified BASIC tape round trips, mat race input sequences and remaining checks. In older Family BASIC V2.x, hold T during the startup prompt, then select 1. For SAVE, wait until WRITING finishes and OK appears before stopping the recorder. In World Class Track Meet, wait for the race screen and hold the left pair of sensors until the race starts, then alternate them.

## Vs. System hardware scope

Documented RGB PPU variants, selected single-system boards, cabinet coin/service/DIP inputs and separate paired DualSystem are implemented. Namco 126/127 response streams remain partial, Raid on Bungeling Bay is synthetic-tested, and exact electrical timing is not certified. Back up older arcade states before upgrading. See [paired API](VS_DUAL_API.md) and [compatibility](COMPATIBILITY.md).

## Experimental composite video

Launch `./CipherNES --video=composite` (then open a ROM), or use `--video=rgb` for the default. Composite display/capture approximates NTSC 2C02 voltage, phase and chroma/luma crosstalk. PAL and VS use RGB fallback. This does not change CPU/PPU timing or native framebuffer hashes; no calibrated analog accuracy is claimed.

## Karaoke Studio cartridge (introduced in v1.3.2)

The microphone assembly is automatically present on mapper 188. During focused gameplay, hold keyboard 7 for A, 8 for B, 9 for the virtual ADC level. These are separate from the controller ports. This is a digital test input, not microphone audio capture. Legacy two-controller TAS recording/playback is disabled for this board because it cannot represent the additional input lines.

## Optional cartridge workarounds

Settings → Preferences → Advanced → Compatibility Mode is OFF by default. The list immediately below the toggle names each supported image and what changes. Sixteen exact images have optional workarounds: Stars SE inhibits the initial APU frame IRQ; B00daw’s Folly phases 1 and 2 get a line-zero MMC5 IRQ and separate background CHR banks in 8×8 mode; Matrixz Chess v0.0 gets a separate CPU video-write address, initially linear CHR banks and clean sprite RAM on startup/reset. Jumpy Demo uses only a linear video-write port during rendering. The two expanded Top Secret Chinese translations can use logical program bank 17 in the fixed MMC1 mode-3 slot. The Bio Senshi Dan mapper-34 conversion can combine BNROM PRG selection and wide NINA graphics latches. The Subor III educational mapper-15 conversion can use 8 KiB of work RAM and graphics RAM writable in all bank modes. Colour 2001 Streetfighter II and King of Fighters 99 are two King of Fighters 97 conversions that can start with the initial APU frame IRQ inhibited. The two A Chinese Odyssey conversions opt into CPU work RAM and graphics writes in all bank modes. Pocket Monsters Gold (Mars) enables graphics writes only. The on-screen list can be paged with the arrow buttons or N/P on smaller windows. The two Dragon Ball: Shen Long no Nazo conversions get only their supplied helper RAM and two bank latches, with no input changes. All sixteen strict verdicts remain HARDWARE_INCOMPATIBLE. The original ROM bytes never change. Matrixz Chess, Jumpy Demo, both Top Secret translations, the Bio Senshi Dan conversion, the Subor III conversion and both King of Fighters conversions are not profiled in cartridge-passthrough sessions. Zero Pong 3.0 has no workaround. The preference persists between launches. Renaming an original file has no effect; a different file with the same name, or a changed dump, is not matched. Switching modes with the supported cartridge loaded power-cycles it. Its assisted and strict save states are intentionally separate; unlisted games keep their ordinary state format. Use the ordinary cartridge boot path for supported workarounds.

[STARTUP082: Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

Small NES 2.0 mapper 0/submapper 0 cartridges can specify an 8 KiB PRG chip. Use the actual PRG size and store any CHR immediately after it; there is no need to duplicate the chip data. Unrelated boards are not implicitly reinterpreted. [Details](PROBLEM_SWEEP_STARTUP093.md).

## Extended input devices

Open Settings → Extended input devices or Preferences → Input. [Device connection and host mapping guide](EXTENDED_INPUT.md) covers Vaus, SNES controllers, mouse variants, Party Tap, Miracle Piano and other supported inputs. Saved selections are persistent; conflicting electrical connections are rejected. Standard controllers remain the default.
