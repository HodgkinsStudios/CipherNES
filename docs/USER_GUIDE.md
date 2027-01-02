# User guide

For the complete screen-by-screen reference, see the [User Interface Guide](UI_GUIDE.md).

CipherNES v0.4.2 provides a native SDL2 desktop frontend for Linux. The desktop includes a local game library, a separate music library, an experimental Demo Boy II workspace and dedicated sidebar tools.

For release verification and the scope of startup compatibility, see [release notes](CHANGELOG.md) and [compatibility](COMPATIBILITY.md). A bad-dump filename label alone is not a reason to reject an image.

## Quick start

1. Download and extract the [Linux release](https://github.com/HodgkinsStudios/CipherNES/releases/tag/v0.4.2), or follow the [build guide](BUILDING.md).
2. Run `./run_ciphernes.sh` from the extracted or built directory.
3. Choose **Home → Load NES ROM** for games, or **Home → Open NSF** for NSF music. Configure your controls under **Input Configuration**.
4. To browse a collection, open **Preferences → NES Library → Add ROM folder**. The local index scans supported game formats in the background. For music, use Preferences → NSF Library → Add NSF folder. Select a card and press Enter or double-click it to launch.

## Desktop workspace

- **Home:** open a game, use **Return to ROM** to return to the loaded session (preserving manual pause), use **Close ROM** to unload, or reopen a recent file. **Launch ROM through Game Genie** is disabled until an accepted firmware image is imported; it is unchecked at application startup. Home is the first sidebar destination.
- **Game Library:** independent **All Games / Favourites** and **Grid view / List view** selectors, search by title or content SHA-256, collection labels and local play history. Both selectors are remembered. Mapper classification uses the format e.g. iNES / Mapper118. Recent entries are unique by loaded payload SHA-256 (normalised path fallback for unidentified records); replay moves the entry to the front. Folder management is in Preferences, not the library.
  Right-click a game to import a game box, cartridge, title screen or multiple screenshots. Select a tile once to reveal the artwork strip; double-click or Enter to launch. Game Details includes import buttons, a favourite toggle and Manage artwork. Artwork is copied into the runtime `Artwork/<SHA-256>/` directory; aliases, including raw and ZIP payloads, share media. One box, cartridge and title image are allowed per hash, with confirmation before replacement. Screenshots may be added repeatedly, reordered and removed through the viewer; identical bytes are deduplicated. The four preview slots rotate when more images exist (Preferences → NES Library → Screenshot rotation: off, 5, 10 or 15 seconds). Missing slots remain blank. PNG, JPEG and WebP are supported where runtime decoders are installed; imports are limited to 32 MiB and bounded dimensions. Existing `Artwork/<hash>.png` covers remain readable. Bulk ZIP packs can be imported under Preferences → Artwork; see the [Map.xml format and headless commands](ARTWORK_PACK_FORMAT.md). Metadata comes from file headers and the exact-hash historical startup report, not an online service.
- **Demo Boy II:** import verified original firmware in Preferences → Firmware, then launch supported GB cartridges or ZIP members from the dedicated sidebar workspace. Configure scan folders only in Preferences → GB Library. The ordinary NES library and loader remain independent. See [Demo Boy II workspace](DEMO_BOY_II_WORKSPACE.md) and [performance and limitations](DEMO_BOY_II_PERFORMANCE.md).
- **Preferences:** General, NES Library, NSF Library, GB Library, Video, Palette, Audio, Input, Emulation, Save Data, Recording, Firmware, Compatibility, Artwork and About. The NES Library category contains folder add/remove/rescan, include-subfolders, scan-on-start, history and playtime controls. Removing folders never deletes files. Duplicate and overlapping roots are rejected; remove an overlapping root first if necessary. Unavailable roots retain cached entries, and cancelling a scan preserves its prior index. Clear recent history requires confirmation and does not erase favourites or play duration. Firmware shows existing FDS BIOS size/readability, accepted Game Genie hash status and verified Demo Boy II firmware status, with import controls. Dark, light, system and high-contrast
  appearances are available. Desktop magnification offers 100%, 125%, 150% and 200%, clamped to the minimum usable layout; gameplay stays at physical-pixel resolution. Home is always the unloaded start screen; the old idle interface is no longer available. Keyboard navigation uses Ctrl+F1 for the sidebar, Ctrl+H for Home,
  arrows/Enter for sidebar or preference selection, and Ctrl+F for library search. Ctrl+1/2 select All Games/Favourites and Ctrl+G/L select Grid/List. Tab moves through Home actions; Ctrl+Tab focuses sidebar navigation. Escape from the library goes to Home; specialist pages return to their origin. Preferences folder rows support arrow navigation and Delete to remove a selected root (not its files).
- **ROM details:** actual loaded payload identity, mapper information where
  available, timing and compatibility mode. Historical startup results are
  exact-hash matches, not guarantees of complete gameplay. Create an optional
  per-image presentation profile (aspect, filter, host gain); changes to
  these settings affect the active profile until you choose global defaults.
- **Input Test:** inspect host inputs while console execution is
  suspended. Stick deadzone, duplicate-binding indicators, peripheral selection,
  and Zapper coordinate-offset controls are available without new core behavior.
- **Performance:** observed frame wall cost, speed, presentation rate, pacing
  deadlines and approximate queue observations. Queue-empty observations are
  not a calibrated real-device underrun measurement.

Windowed mode keeps a 208-pixel navigation rail beside the original gameplay viewport; it does not reduce the game area. Fullscreen and stretched fullscreen have the same upper-right Menu and Home controls. Menu suspends execution and opens the sidebar; click Resume, Escape or outside the sidebar to continue. An existing manual pause is preserved. Home opens the desktop workspace without unloading. Buttons auto-hide after pointer inactivity and return on movement. The existing integer scaling and fullscreen cycle remain available. Ctrl+F7 is also available for relative-mouse capture (release Family BASIC keyboard capture with F12 before using host shortcuts).
Video preferences add optional 4:3 correction, nearest/linear filtering,
window presets and restart-required VSync. Audio device and requested latency
can change before a ROM is loaded; the panel reports the negotiated buffer.
Master gain affects host playback only, not captured or emulated PCM.

**On this page:** [Timing](#console-timing-experimental-pal-and-dendy) · [Sidebar](#sidebar) · [Controls](#core-controls) · [NSF player](#nsf-music-player) · [Peripherals](#emulator-features) · [Saving and capturing](#saving-and-capturing).

## Console timing (experimental PAL and Dendy)

NTSC is the default. The region applies to the entire session; restart CipherNES to change it. Region is not inferred from ROM headers.

| Region | Launch example | Status |
| --- | --- | --- |
| NTSC | `./run_ciphernes.sh --region=ntsc game.nes` | Default |
| PAL | `./run_ciphernes.sh --region=pal game.nes` | Experimental; 50 FPS AVI capture |
| Dendy | `./run_ciphernes.sh --region=dendy game.nes` | Experimental; 50 FPS AVI capture |

The option also works without a ROM path; then open a game from the Home screen. Headless example: `./run_ciphernes.sh --validate game.nes 360 --region=pal`.

**Save-state compatibility:** Format 23 distinguishes all three regions and rejects cross-region loads. Older supported NTSC/PAL states are intended to migrate, but actual legacy-file migration is not certified; older executables cannot read format 23. Corrected mapper identities may reject older states. Back up your saves and states before upgrading. Legacy CI files do not record region. Native Studio projects record it; foreign movies must match the loaded region. Physical Dendy hardware and full gameplay are unverified; see [accuracy](ACCURACY.md).

## Home-console controller models and advanced diagnostics

Close the ROM before selecting NES-001 (default), NES-101 or HVC-001 I/O in System. Supported NES models can connect a Four Score adapter in Input Configuration → Controllers, with four independently mapped logical players. HVC-001 has hardwired controllers and a digital microphone contact; it does not record host microphone audio. [Controller model and movie/state limitations](CONTROLLER_HARDWARE.md).

While unloaded, **System → NTSC CPU/PPU clock alignment** offers four optional measured cold profiles (strict ordinary NTSC NROM/CNROM and standard/absent NES-001 pads). Legacy remains default; measured state, movies, rewind, reset, recording and accessory restrictions are explicit. [Clock alignment guide](NTSC_CLOCK_ALIGNMENT.md).

System also exposes [virtual cartridge replacement](VIRTUAL_CARTRIDGE.md) for authored RAM-resident diagnostics at a validated safe virtual boundary. This is not physical hot-swap support. Ordinary cold loads retain their normal behavior; a confirmed replacement disables incompatible timeline features until the next cold load.

## MMC3 IRQ hardware profiles

- `./run_ciphernes.sh --mmc3-irq=auto game.nes` (default): select the alternate IRQ behavior for explicitly tagged NES 2.0 mapper 4 submappers 1 (MMC6) and 4 (NEC); for legacy iNES only, consult the exact-image SHA-256 table before falling back to standard IRQ behavior for unknown images. MC-ACC remains a separate fixed counter.
- `./run_ciphernes.sh --mmc3-irq=nec game.nes`: manually select alternate IRQ behavior for standard mapper 4 or MMC6.
- `./run_ciphernes.sh --mmc3-irq=sharp game.nes`: manually select standard IRQ behavior.

The session-wide launch option applies to normal desktop loads (including ZIP) and headless validation, benchmarking and captures. The override can also be selected in Preferences → Emulation; there is no per-game persistent override. Legacy headers do not identify the IRQ revision. The curated cartridge database recognizes three verified diagnostic files by complete original bytes (including header), independently of filename or ZIP container. The database selects IRQ behavior only, not MMC6 RAM wiring. Modified or unknown images are not inferred from names; explicit NES 2.0 board metadata is authoritative and manual overrides retain priority on supported boards. Non-mapper-4 desktop loads are unaffected; headless explicit overrides on non-mapper-4 are rejected. MC-ACC ignores IRQ revision overrides. Choose the same profile when restoring an ordinary save state; Studio currently requires the cartridge-default IRQ profile. The MMC6-named test verifies alternate IRQ timing, not MMC6 RAM protection.

## Sidebar

| Direct sidebar destination | Functions |
| --- | --- |
| Home | Load NES ROM, Vs. DualSystem, NSF, return/close session, Game Genie boot, FDS eject/next side, quit |
| Game Library | Browse cartridges/disks; favourites, search, details and local artwork |
| NSF Library / NSF Player | Separate local music index, history and favourites; return to the loaded player |
| Demo Boy II | Experimental firmware-gated GB workspace, direct cartridge launch and separate mini library |
| System | Soft/Hard Reset, frame advance, ROM information, cold console I/O, virtual replacement and NTSC CPU/PPU clock alignment |
| Speed | 100%, 50%, 25%, reset; experimental custom percentage |
| Save States | Five slots, save/load, import/export, backup and optional recovery |
| Screenshot / Record | Standard, raw and displayed screenshots; AVI recording and output options |
| Audio | Mute, five APU channels, all on/off, volume |
| Input Configuration | Standard and extended device bindings, port disconnect/reconnect, Family BASIC, shortcuts |
| Cheats | Game Genie manager, enable cheats, boot through Game Genie, encoder/decoder |
| Data Recorder / TAS | Cassette transport and TAS recording and direct movie playback, respectively |
| Arcade | Vs. cabinet inputs, counters, DIPs and bindings; disabled for other sessions |
| Performance / Input Test | Live metrics, input status and calibration |
| Preferences / About | Persistent configuration, folders, firmware, artwork packs and application information |

Every sidebar destination is a screen rather than a dropdown. System, Speed,
Save States and NSF Player are gated by session type. Pause/resume remains a
gameplay keyboard shortcut. Speed percentages scale host frame scheduling
relative to native region timing without altering the emulated CPU/PPU/APU clock or region.

### Vs. System arcade controls (recognized single-cabinet ROMs only)

The **Arcade** sidebar destination becomes active when the core identifies a supported Vs. UniSystem cabinet. It is disabled for ordinary NES/Famicom/NSF sessions. Use **Insert Coin 1 (F3)**, **Insert Coin 2 (F4)** or **Service pulse (F7)**. Existing F5 save-state, F6 slot and other reserved shortcuts remain unchanged. One key press sends one frame-timed contact pulse (about 65 ms); held inputs do not repeat, consecutive same-contact pulses are separated by two inactive emulated frames. While paused, menu actions queue a pulse until resume. Focus loss or reset cancels pending contacts.

**Arcade** pauses gameplay, shows all eight raw DIP positions, and permits separate keyboard and gamepad-button remapping. Click a key or button field to capture a binding; Backspace clears a keyboard binding and Clear Pad clears the selected gamepad field. Escape cancels capture or closes the panel. Reserved or already bound inputs are rejected; a binding conflicting with later controller changes is ignored while that conflict exists. Gamepad buttons are read from the currently assigned controller ports. All changes save immediately. Raw switch meanings vary by game; all-off is an unverified baseline, not a universal factory default. Reset if a title samples the switches only at boot.

DIP settings and the two software counts of emitted coin pulses are stored in `Arcade/<original SHA-256>.cfg` below the per-user runtime root. A renamed or ZIP-contained identical original shares its settings; different bytes have separate settings. Counts are not physical electromechanical meter emulation or guaranteed game credits. Reset counts only affects the host record. Keyboard/gamepad bindings are global in `CipherNES.cfg`. TAS recording/playback and rewind are unavailable only in recognized arcade sessions because the existing recording/state history format omits cabinet contacts. Manual save states remain available, and loading a state cancels pending pulses; host settings/counters do not rewind. Unrecognized or dual-system images are not forced into cabinet mode. Dual-system cartridges have a separate explicit paired session; cabinet electrical timing remains an open task.

### Vs. DualSystem paired cabinet (experimental)

Open either recognized split-ROM half through Home → Load NES ROM; the other exact SHA-256 companion is discovered in the same directory regardless of filename or extension. Otherwise choose Home → Open Vs. DualSystem and select both originals manually, or launch `./run_ciphernes.sh --vs-dual first.nes second.nes`. Balloon Fight, two Baseball revisions, Wrecking Crew and Mahjong are verified. Combined NES 2.0 mapper 99 type 5 images are supported through Load NES ROM or `--vs-dual-combined path.nes`; asymmetric type 6 is synthetic-tested only. Mixed or altered legacy pairs are rejected. ZIP-member pairing and unverified legacy pairs are not supported.

Both displays retain their original aspect ratio. Each side has two independent controller ports and three cabinet contacts; standard mapped gamepads are assigned in device order to ports 1–4. The keyboard defaults in this session are:

| Port | Directions (up/down/left/right) | A / B / Start / Select |
| --- | --- | --- |
| Primary 1 | Arrow keys | Z / X / Enter / Right Shift |
| Primary 2 | W/S/A/D | Q / E / R / T |
| Secondary 1 | I/K/J/L | U / O / P / H |
| Secondary 2 | 8/5/4/6 (number row) | 7 / 9 / 0 / 1 |

Primary coin 1/coin 2/service use F3/F4/F7; secondary uses F9/F10/F11. F1 opens or closes the DIP panel (click a switch; both screens pause), F2 resets both consoles (Shift+F2 for hard reset), Space pauses, M toggles sound, F5 saves and F6 loads the paired state, and Escape returns to the previous session or exits a command-line paired session. The normal single-console shortcuts remain unchanged outside the paired session. Shared RAM and each cabinet's DIP values and software pulse counters are saved on orderly exit under `Arcade/DualSystem/<primary SHA-256>_<secondary SHA-256>/`. A malformed saved RAM or settings file is rejected without overwriting it. Coin counts are host pulse counts, not mechanical meter emulation. DIP defaults are raw all-off, not verified factory defaults.

F5/F6 use a separate frame-boundary `paired.vds` file in the per-pair directory. Restoration uses the active immutable ROM copies and validates the complete snapshot before replacing the session. DIP/counter settings remain live; pending contacts and queued audio are cleared. Tab opens four-port keyboard/gamepad/raw joystick remapping. F8 records, F12 plays/stops the paired movie and Backspace rewinds one paired frame. See [paired controls](VS_DUAL_INPUT.md) and [timeline](VS_DUAL_TIMELINE.md). Additional cabinet revisions, exact watchdog/arbitration and physical controller/audio validation remain pending. Single-console save states and TAS files are never used for a paired cabinet.

The desktop interface uses system sans-serif fonts when the optional Cairo runtime is present. Appearance defaults to System (launch-time GNOME color-scheme or an environment hint); Preferences → General permits explicit Light or Dark selection. Theme and status bar settings are saved in `CipherNES.cfg`, without changing existing input or NSF settings. The game viewport remains aspect-preserving except in explicitly stretched mode. Ctrl+F1 opens keyboard sidebar navigation; arrows select destinations, Enter activates and Escape dismisses. Ctrl+O opens the ROM chooser. Existing game shortcuts are unchanged. Preferences and configuration panels pause emulation; changes in Preferences apply immediately, while controller mappings retain explicit Save/Return semantics.

To reduce sprite-limit flicker, enable **Preferences → Video → Remove sprite limit (RGB)**. This optional visual enhancement retains the hardware limit in the emulated PPU; some mapper/console variants and composite mode retain native output. For custom RGB colors, open **Preferences → Palette**, adjacent to Video. See [palette formats and behavior](VIDEO_ENHANCEMENTS.md).

Preferences categories are listed in the [UI guide](UI_GUIDE.md). The hardware region, composite/RGB decoder and MMC3 IRQ profile can be selected before loading a ROM and remain session-only, matching the existing command-line behavior. Game audio/peripheral controls are disabled during NSF playback; the six-tab music player retains its own settings. Vaus and other supported accessories are configurable from Input Configuration.

The native GTK3 file/folder chooser runs in a short-lived helper process. A cancelled dialog leaves the current selection unchanged. Zenity or KDialog can be used as fallback if GTK is unavailable. FDS BIOS import checks the file is exactly 8192 bytes, then installs it in `bios/disksys.rom`; reopen the disk to use it. No BIOS is included.

## NSF music player

Choose Home → Open NSF, drag an NSF/NSFe/NSF2 file onto the window, or run `./run_ciphernes.sh music.nsf`. Use Open NSF for a mixed ZIP. All NSF-specific controls now live inside the player; NSF Library can launch indexed music with a single click; NSF Player returns to the loaded music session without reloading. Music and game folders, recent history and favourites are separate. Search by title, artist or content hash.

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
| Open a ROM or ZIP | Home → Load NES ROM, command-line path, or supported drag-and-drop |
| Controller mapping | Input Configuration |
| Zapper light gun | Input Configuration → Port 1 or Port 2 → Zapper; mouse aim, left click |
| Display mode cycle | `Esc`: windowed → aspect-preserving fullscreen → stretched fullscreen |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind | Hold `R` |
| Fast-forward | Hold `T` |
| TAS recording | TAS (when enabled) |

Controller configuration uses separate Port 1 and Port 2 tabs with keyboard and gamepad binding columns. Select a cell, press the appropriate key or pad control, then Save. Unassign clears the selected cell only; Reset Defaults restores working mappings; Return discards unsaved edits. Esc cancels capture or closes the panel. Emulation pauses while the menus or panels are active. Controller bindings support keyboard and gamepad buttons, axes, hats and triggers. Hot-plugging and switches between input devices are frontend responsibilities.

### Zapper light gun

Select **Input Configuration → Port 1 → Zapper** or **Input Configuration → Port 2 → Zapper** (most NES light-gun games expect Port 2). Move the normal mouse pointer over the NES image to aim and press/release the left mouse button to fire. Letterboxing and areas outside the NES image are dark; clicking a letterbox can simulate an off-screen shot. The menu and configuration screen do not fire the gun. Aim uses the same viewport as rendering in windowed, aspect-correct fullscreen and stretched fullscreen modes. In fullscreen with a Zapper selected, move the pointer to reveal the upper-right Menu button, or use Esc to cycle display modes.

Select **Controller** again to return that port to its keyboard/gamepad mapping. Use the Disconnect toggle in Input Configuration to unplug the port without losing its selected device or bindings. The peripheral selection is saved in `CipherNES.cfg`; existing configurations default to standard controllers. Both ports may select Zapper independently, but the desktop currently supplies the same mouse to both guns. The opposite standard controller continues to work. Zapper state has been included since save-state format 17. The current game-state format is 23; older supported states retain migration limitations. The frontend's selected peripheral remains authoritative when live emulation resumes. TAS `.ci` files store only pad bytes, so TAS recording/playback requires standard controllers; switch back before using it. Switching peripheral type clears rewind history rather than mixing incompatible input histories.

The optical response is an approximation of CRT light persistence using actual beam-timed PPU pixels, not a game-specific hitbox or mouse-coordinate cheat. Real light-gun games and optical calibration still need dedicated validation.

## Emulator features

### Power Pad / Family Trainer (v1.2.1)

Choose **Input Configuration → Port 2 → Power Pad Side B** (or Side A, as required by the game). Port 1 is also available. For the Famicom expansion-port protocol, choose **Family Trainer Side A/B** under Port 2; the standard controller D0 line is retained. Select Standard controller or use Disconnect to remove the mat. All selections are manual, including NES 2.0 cartridges.

Default 12-cell keyboard layout (numeric keypad, left to right, top to bottom):

| Row | Left | Left-center | Right-center | Right |
|---|---|---|---|---|
| Top | KP7 | KP8 | KP9 | KP/ |
| Middle | KP4 | KP5 | KP6 | KP* |
| Bottom | KP1 | KP2 | KP3 | KP- |

Side B is numbered 1–12 in row order; Side A reverses each row of physical sensors. All twelve cells are available even where side A lacks printed markings. Simultaneous presses are supported; keyboard hardware rollover can limit which combinations a real keyboard reports. Both ports initially use the same keyboard layout; assign distinct keys for independent simultaneous mats. The default pad bindings are raw joystick buttons 1–12, suitable for a USB mat exposing such buttons. Open **Input Configuration** after selecting the mat to remap each cell's key and pad input individually, including buttons, axes or hats. Select the host device and Save; Return discards unsaved edits. Standard-controller/special bindings are preserved, and can be edited with Controller selected. Mat keys take precedence over ordinary non-Ctrl keyboard shortcuts; choose nonoverlapping bindings where possible. Mat input is neutral while the configuration screen/menu is open or the window is unfocused. Family Trainer uses port 2's assigned USB device for the mat and retains standard port 2 keyboard input (not that same USB device as a joypad). Port 1 can remain a standard controller.

Power Pad / Family Trainer state (including serial progress and selected rows) was introduced in game state v21 and is retained in format 23. Older supported game states load with mats disconnected; frontend settings are reapplied before live frames. Peripheral changes clear rewind history. The original TAS .ci format remains unchanged and only supports standard controller input: select Controller before recording/playing a movie. The Family Trainer row settling analog behavior, physical mat adapters, automatic header selection, and broad commercial gameplay remain unverified or unimplemented; see [peripheral acceptance](PERIPHERAL_ACCEPTANCE.md).

**Rewind:** Stores bounded frame history, machine state, image deltas, captured PCM and recorded input cursor; reverse audio uses captured samples. Movie playback and its countdown disable rewind; new rewind history starts when live control returns. Recording permits rewind and branches the input prefix. The rewind budget is bounded (tested at 600 frames / 64 MiB).

**Fast-forward:** Raises emulation playback to about 150% with continuous audio resampling; it is disabled during TAS recording, playback and countdowns. Forward-only AVI capture also limits rewind/fast-forward.

**External TAS playback:** Load the exact matching NES ROM and region, then choose **TAS → Replay CI / FM2 / BK2...** (native CNTAS/CNMOV are accepted) or drop a movie onto the window. Playback uses the ordinary game screen. FM2 consumes its neutral lead row and executes at vblank; BK2 retains rendering-frame stepping. At EOF live input resumes immediately without pausing. Press **Y** (default) or the configured Take over TAS binding to freeze the current frame for a centered 3–2–1 countdown, then resume live control. Rebind via Input Configuration → Controllers → Take over TAS; keyboard and gamepad are supported. Record inputs starts a countdown and Stop recording saves a native .cnmovie to TAS/. See [TAS movie playback](TAS_PLAYBACK.md).

**States and movies:** Save-state and host TAS formats are versioned. Current states may not load in older app builds (or vice versa); keep a backup. Do not load a state without necessary recorded-input history while a TAS recording is active.

**Game Genie (v1.2.1):** Cheats manages persistent game-specific codes and master enable. Optional original firmware boot is independent:

1. Preferences → Firmware → Import Game Genie ROM: select an exact verified iNES image you supply. [Accepted image hashes](GAME_GENIE_FIRMWARE.csv). No firmware included. Import validates the entire file and installs `GG/GameGenie.nes` in the runtime root.
2. Cheats → Launch ROM through Game Genie: check to enable for subsequent cartridge loads. Unchecked on every application startup; disabled if missing or invalid. Revalidation on boot prevents loading a corrupt installation.
3. Load a cartridge normally, then use your mapped pad controls to enter up to three 6- or 8-character codes on the authentic firmware screen. Start launches the game, even with no codes.
4. If existing Cheats master enable was active, enabled saved codes for the selected game apply first; the firmware codes compare against and layer over that result. Temporary codes never enter the saved cheat list or state file and never rewrite the ROM.

Soft reset retains temporary codes; hard reset reopens firmware with empty slots, reload/new game/unload/quit discards them. Toggle changes apply to next load. State/rewind unavailable until handoff; subsequent state loads use current boot's codes, never restore a prior boot's temporary codes. Input-only TAS recording/replay is disabled for Genie sessions (not ordinary loads). FDS/NSF bypass; special trainer bootstrap may fall back to normal boot. Physical accessory electrical behavior and broader game coverage remain unverified. See [Game Genie boot details](GAME_GENIE.md).

## Supported files and legal data

The core handles supported NES iNES/NES 2.0, supported UNIF and FDS images, plus NTSC NSF v1, NSF2 and NSFe in the separate music player; the Linux frontend additionally searches supported `.zip` containers for loadable images. Other disc, audio and unrecognized image formats may not load. Vaus and the other supported extended devices are selectable under Input Configuration → Controllers or Expansion. FDS play requires an **8192-byte** `disksys.rom` obtained legally by the user and installed under the per-user `bios/` folder listed in the [build guide](BUILDING.md).

No commercial game ROMs, external test binaries or BIOS images are distributed with the project.

## Saving and capturing

The save manager shows the original five slots and saved framebuffer previews
where the state contains a valid preview, with modification timestamps. Select
a slot to save or load; replacing an occupied slot in the manager requires a
second confirmation. Newly created states include an adjacent .identity file with the loaded image
SHA-256 and state checksum. Keep both files together when moving states.
Import accepts a valid CipherNES NSS envelope into an empty slot without
restoring it; export carries the identity sidecar and refuses to overwrite a
destination file. Mismatched image identity or checksum is rejected. Legacy
NSS files remain readable but do not carry exact identity: use them only with
the original ROM and timing configuration. Battery backup flushes live
battery RAM through the existing core save path, then copies Saves/ files.

**Optional recovery:** enable clean-close recovery in Save Data. A separate
state keyed by exact loaded image hash is written when leaving an ordinary
game; the five numbered slots are never replaced. After relaunching the same
image, select Load recovery in the manager. Recovery is not automatic at
launch, is not a crash-proof journal, and excludes active recording, TAS,
NSF and Game Genie sessions.

F9 keeps the original native presentation screenshot. Raw framebuffer capture
writes the core RGB image; displayed viewport capture records the rendered
game area at its current display size (including any gameplay overlays).

Screenshot / Record lets you configure an AVI folder or explicitly restore `Videos/`. The AVI folder, recording toast/timer preferences and save-state slot persist in the existing configuration. Optional toast/timer overlays in captured AVI retain CipherNES behavior.

By default generated runtime files are kept in `~/.local/share/HodgkinsStudios/CipherNES/`, not the executable directory. `CipherNES.cfg` remains at the root for backward compatibility. Explicitly selected AVI/audio output folders and explicit CLI capture paths are exceptions. ZIP ROM extraction uses a private temporary subdirectory of `cache/roms/`, removed on normal load completion. Existing user data is not moved or deleted. The application creates directories such as `Saves/`, `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, `Cheats/`, `GG/`, `bios/`, `config/`, `logs/`, `Cassettes/`, `Recordings/Audio/`, `roms/` and `cache/roms/` without erasing their contents. See [platform storage](BUILDING.md#per-user-data-paths).

## About CipherNES

Open **About** in the sidebar or **Preferences → About** to see the CipherNES logo, studio name, version, license and supported platform. Preferences embeds the same card in a smaller layout. The artwork is embedded in the native Linux frontend, so it also works when running without the source tree.

## Family BASIC keyboard and Data Recorder (v1.2.1)

Load a compatible Family BASIC cartridge (not supplied). Input Configuration → Device tools → Auto (NES 2.0 header) honors supported cartridge metadata (NES 2.0 expansion device $23 and known legacy identification); Connect keyboard forces it on; Disconnect keyboard turns it off. Disconnect overlapping peripherals first. The 72-key physical matrix is mapped to PC scancodes rather than text characters. F12 switches between BASIC keyboard capture and host shortcuts when connected (use Screenshot / Record for AVI stop while captured). The ordinary PC letters, numbers, punctuation, F1–F8, arrows, Enter, Shift, Home, Insert, Backspace and Space are mapped. Special defaults: Right Alt = KANA, Left Alt = GRPH, Pause = STOP, grave = @, apostrophe = :, equals = ^, Right Ctrl = _, backslash = YEN. Left Ctrl is CTRL. Select Virtual keyboard for all matrix keys, click a key, or latch modifiers using the displayed Shift controls. Choose Remap virtual key, click a cell and press a host key (F11/F12 reserved); Reset keyboard mappings restores defaults. Mappings and connection mode persist. Release capture with F12 to use host shortcuts; menu-based controls remain available. Input is cleared on focus loss.

**Data Recorder:** With the keyboard connected, Data Recorder offers New cassette, Open CNT / WAV, Play, Record (append), Stop, Rewind, Fast forward to end, Save cassette copy, Export WAV, Eject, and Recorder panel. The panel also has a clickable position bar. To save a program, make a new cassette, start recording, then use the cartridge's own SAVE workflow. Stop the recorder when finished; the digital recording is saved in the runtime `Cassettes/` folder as `tape_N.cnt`. To load, open a tape or rewind an existing one, start playback at the correct point in the cartridge's LOAD workflow, and stop when complete. The cartridge, not CipherNES, encodes and decodes its own data. Recording only appends at the end of a tape recorded at the current region clock; use New cassette for a fresh recording. Files are never intentionally overwritten; modified tapes get numbered copies on Stop, rewind/seek, eject or ROM switch. Explicit Save cassette copy also writes a copy. Keep important recordings separately from save states. The native CNT1 format stores digital pulse durations at the recording CPU clock; it is a CipherNES-specific format. Maximum one million runs or two hours, whichever comes first. WAV import accepts uncompressed 8/16-bit mono/stereo PCM, 8–192 kHz, with a zero-threshold digital slicer and a roughly 64 MB input limit; WAV export is 96 kHz 16-bit mono with a 32-million-sample limit. WAV conversion is lossy in timing; retain native files for exact digital signal storage. No guarantee of recovery from noisy real cassette recordings. The recorder advances with emulated CPU clocks, not wall time, including during normal speed changes; it stops progressing while emulation is paused. State v22 includes the complete mounted tape, transport position/phase and output level; rewind restores them, and transport commands clear rewind history. Existing supported old state formats migrate without a mounted cassette. Old `.ci` TAS files remain supported only with ordinary digital controllers; [TAS Studio](TAS_STUDIO.md) covers standard digital controllers.

## Real-cartridge manual acceptance

See [Peripheral acceptance and manual testing](PERIPHERAL_ACCEPTANCE.md) for exact ROM hashes, verified BASIC tape round trips, mat race input sequences and remaining checks. In older Family BASIC V2.x, hold T during the startup prompt, then select 1. For SAVE, wait until WRITING finishes and OK appears before stopping the recorder. In World Class Track Meet, wait for the race screen and hold the left pair of sensors until the race starts, then alternate them.

## Vs. System hardware scope

Documented RGB PPU variants, selected single-system boards, cabinet coin/service/DIP inputs and separate paired DualSystem are implemented. Namco 126/127 response streams remain partial, Raid on Bungeling Bay is synthetic-tested, and exact electrical timing is not certified. Back up older arcade states before upgrading. See [paired API](VS_DUAL_API.md) and [compatibility](COMPATIBILITY.md).

## Experimental composite video

Launch `./CipherNES --video=composite` (then open a ROM), or use `--video=rgb` for the default. Composite display/capture approximates NTSC 2C02 voltage, phase and chroma/luma crosstalk. PAL and VS use RGB fallback. This does not change CPU/PPU timing or native framebuffer hashes; no calibrated analog accuracy is claimed.

## Karaoke Studio cartridge (introduced in v1.3.2)

The microphone assembly is automatically present on mapper 188. During focused gameplay, hold keyboard 7 for A, 8 for B, 9 for the virtual ADC level. These are separate from the controller ports. This is a digital test input, not microphone audio capture. Legacy two-controller TAS recording/playback is disabled for this board because it cannot represent the additional input lines.

## Optional cartridge workarounds

Preferences → Compatibility → Compatibility Mode is OFF by default. The list immediately below the toggle names each supported image and what changes. Sixteen exact images have optional workarounds: Stars SE inhibits the initial APU frame IRQ; B00daw’s Folly phases 1 and 2 get a line-zero MMC5 IRQ and separate background CHR banks in 8×8 mode; Matrixz Chess v0.0 gets a separate CPU video-write address, initially linear CHR banks and clean sprite RAM on startup/reset. Jumpy Demo uses only a linear video-write port during rendering. The two expanded Top Secret Chinese translations can use logical program bank 17 in the fixed MMC1 mode-3 slot. The Bio Senshi Dan mapper-34 conversion can combine BNROM PRG selection and wide NINA graphics latches. The Subor III educational mapper-15 conversion can use 8 KiB of work RAM and graphics RAM writable in all bank modes. Colour 2001 Streetfighter II and King of Fighters 99 are two King of Fighters 97 conversions that can start with the initial APU frame IRQ inhibited. The two A Chinese Odyssey conversions opt into CPU work RAM and graphics writes in all bank modes. Pocket Monsters Gold (Mars) enables graphics writes only. The on-screen list can be paged with the arrow buttons or N/P on smaller windows. The two Dragon Ball: Shen Long no Nazo conversions get only their supplied helper RAM and two bank latches, with no input changes. All sixteen strict verdicts remain HARDWARE_INCOMPATIBLE. The original ROM bytes never change. Matrixz Chess, Jumpy Demo, both Top Secret translations, the Bio Senshi Dan conversion, the Subor III conversion and both King of Fighters conversions are not profiled in cartridge-passthrough sessions. Zero Pong 3.0 has no workaround. The preference persists between launches. Renaming an original file has no effect; a different file with the same name, or a changed dump, is not matched. Switching modes with the supported cartridge loaded power-cycles it. Its assisted and strict save states are intentionally separate; unlisted games keep their ordinary state format. Use the ordinary cartridge boot path for supported workarounds.

[Matrixz Chess opt-in profile and verification](PROBLEM_SWEEP_STARTUP082.md)

Small NES 2.0 mapper 0/submapper 0 cartridges can specify an 8 KiB PRG chip. Use the actual PRG size and store any CHR immediately after it; there is no need to duplicate the chip data. Unrelated boards are not implicitly reinterpreted. [Details](PROBLEM_SWEEP_STARTUP093.md).

## Extended input devices

Open **Input Configuration** from the sidebar or Preferences → Input. Select a front port in Controllers or a Famicom expansion connection in Expansion, then choose Change. Device-specific mappings and options appear below. Input Test previews host input without running the console. Use Save & Return to save changes and return to the originating screen.

See the [UI guide](UI_GUIDE.md#input-configuration) for navigation and the [technical accessory reference](EXTENDED_INPUT.md) for protocol details and qualification limits.


### v0.4.1 compatibility and special hardware

Preferences → Compatibility is off by default. Its 147 exact full-file SHA-256/size profiles select optional interpretations only for listed originals. Standard strict verdicts and original bytes remain unchanged; some specialized modes require closing and reloading the ROM. Back up states and battery saves before upgrading. Read the [compatibility profile list](COMPATIBILITY_PROFILES.csv) and [hardware boundaries](SPECIALIZED_HARDWARE_ROADMAP.md).
