# CipherNES user interface guide

CipherNES provides a native Linux desktop interface for NES/Famicom games, Famicom Disk System disks, Vs. System cartridges and supported NSF music files. This reference covers the workspace, configuration and everyday operations. For installation and supported systems, see the [quick-start guide](USER_GUIDE.md) and [build guide](BUILDING.md).

## Contents

- [Getting started](#getting-started)
- [Navigation and display](#navigation-and-display)
- [Home](#home)
- [Game Library](#game-library)
- [Artwork and artwork packs](#artwork-and-artwork-packs)
- [Demo Boy II](#demo-boy-ii)
- [NSF Library and NSF Player](#nsf-library-and-nsf-player)
- [System and Speed](#system-and-speed)
- [Save States](#save-states)
- [Screenshot / Record](#screenshot--record)
- [Audio](#audio)
- [Input Configuration](#input-configuration)
- [Input Test](#input-test)
- [Cheats and Game Genie](#cheats-and-game-genie)
- [Data Recorder and Family BASIC](#data-recorder-and-family-basic)
- [TAS](#tas)
- [Arcade and Vs. DualSystem](#arcade-and-vs-dualsystem)
- [Famicom Disk System](#famicom-disk-system)
- [Performance](#performance)
- [Preferences](#preferences)
- [Keyboard shortcuts](#keyboard-shortcuts)
- [Storage and troubleshooting](#storage-and-troubleshooting)

## Getting started

1. Extract the Linux package or build the source according to [BUILDING.md](BUILDING.md).
2. Launch `./run_ciphernes.sh`.
3. Choose **Home → Load NES ROM** and select a supported cartridge, disk or archive from your own collection. For music, select **Open NSF**.
4. Open **Input Configuration** to assign your preferred keyboard and gamepad controls.
5. For a permanent library, choose **Preferences → NES Library → Add ROM folder** or **Preferences → NSF Library → Add NSF folder**.

The emulator does not include commercial games, music files, Game Genie firmware, Demo Boy II firmware or the FDS BIOS. Existing file-format, mapper and hardware restrictions are documented in [Compatibility](COMPATIBILITY.md) and the [User guide](USER_GUIDE.md).

## Navigation and display

The sidebar provides direct access to Home, Game Library, NSF Library, Demo Boy II, NSF Player, System, Speed, Save States, Screenshot / Record, Audio, Input Configuration, Cheats, Data Recorder, TAS, Arcade, Performance, Input Test, Preferences and About. Session-dependent destinations are disabled when they cannot be used.

- **Windowed:** the navigation rail sits alongside the gameplay viewport.
- **Fullscreen:** preserves the game's aspect ratio.
- **Fullscreen (stretched):** fills the display. Select these modes in **Preferences → Video**, or cycle them with Escape during gameplay.
- **Fullscreen Menu:** pauses console execution and opens the sidebar. Click the same button, Escape or outside the sidebar to dismiss it. Manual pause remains in effect.
- **Fullscreen Home:** opens the workspace while keeping the loaded game or NSF session.
- **Return:** specialist screens restore their originating screen. Home → Return to ROM resumes the loaded gameplay view.
- Use Ctrl+F1 to focus or open the sidebar, then arrow keys and Enter for navigation. Ctrl+H opens Home. Settings screens suspend game execution.

## Home

![Home, with the game-loading and session controls](images/ui/home.png)

| Control | Purpose |
| --- | --- |
| Load NES ROM | Select a cartridge, FDS disk or supported archive. |
| Return to ROM / NSF | Return to the loaded game or music player. Available only with a session loaded. |
| Close ROM / NSF | Unload the current session, returning to Home. |
| Launch ROM through Game Genie | Boot eligible cartridge ROMs via an accepted imported firmware image. Disabled until firmware is installed. Off at application startup. |
| Open Vs. DualSystem | Select both supported Vs. cabinet images. |
| Open NSF | Load an NSF-family music file into the music player. |
| Quit | Close CipherNES, following normal save/recovery handling. |
| Eject disk / Next side | Change FDS disk state. Displayed in an FDS session only. |
| Recently played | Reopen a recent game. Repeat play moves the same SHA-256 identity to the front. |

ROM information for the current session is in **System → ROM information**.

## Game Library

![Game Library](images/ui/game-library.png)

### Adding and browsing games

Open **Preferences → NES Library**:

- **Add ROM folder:** choose a local directory; a background scan indexes supported files.
- **Rescan folders:** refresh the index. **Cancel scan** stops scanning while preserving the prior index.
- **Include subfolders:** controls recursive scans.
- **Scan changed files at startup:** refresh changed sources on launch.
- **Remove:** remove a directory from the library. Original files are preserved.

Duplicate and overlapping roots are rejected. Unavailable roots retain cached entries. NSF files are indexed in the separate NSF Library.

### Library controls

| Control | Behaviour |
| --- | --- |
| All Games / Favourites | Filter by favourite status. |
| Grid view / List view | Choose large cards or compact rows. |
| Search | Search by title or SHA-256; Ctrl+F focuses this field. |
| Collections | Appears beside search when named collections exist; cycle through the available labels or All. |
| Star | Toggle favourite status, shared by exact ROM hash. |
| Previous / Next | Page through results. |
| Game details | View and manage the selected game. Also available through the right-click menu. |
| Select | Single-click to select and show the artwork strip. Double-click or press Enter to launch. |

Set a collection label in Game Details and press Enter to save. Clear the label to remove its assignment. The collection filter is reset when entering a different library. Favourites, view mode, recent history and artwork-display preference are stored locally.

Game Details also shows the ROM format, mapper, SHA-256, accumulated emulated play duration, available artwork and historical startup evidence if the exact image is known. Click Play to launch. Historical startup classifications do not establish full-game compatibility.

## Artwork and artwork packs

CipherNES associates artwork with the SHA-256 of the decoded ROM payload, including the header. Identical raw and archived copies share the same artwork.

### Importing individual images

Right-click a game or open its **Game details** page. Choose **Import game box**, **Import cartridge**, **Import title screen** or **Import screenshots**.

| Artwork type | Images per ROM |
| --- | --- |
| Game box | One |
| Cartridge | One |
| Title screen | One |
| Screenshots | Multiple; duplicate bytes are deduplicated |

Replacing a singleton prompts for permission. Cancel preserves the current image. Use **Manage artwork** or select an image in a preview to view, reorder compatible screenshot entries or remove an image. Removing media does not delete the ROM or source image.

PNG, JPEG and WebP are supported through the local image decoders. Imports are bounded in file size and decoded dimensions. No online artwork service is used.

### Library image preference

Go to **Preferences → NES Library → Library Image**. Activate the row to cycle:

| Setting | Library image |
| --- | --- |
| Game Box (default) | Imported box |
| Cartridge | Imported cartridge |
| Title Screen | Imported title screen |
| Screenshots | Imported gameplay screenshots in saved order |

When the chosen type is absent, the library tries the other available image types before displaying its generic cartridge placeholder. Artwork uses its original aspect ratio. List thumbnails and grid cards follow the same setting; Game Details retains its individual image types.

**Screenshot rotation** in the same preferences category cycles Off, 5, 10 and 15 seconds (default 5). It controls the Screenshots card mode and the selected-game gallery when more than four screenshots exist. With rotation off, the first screenshot is shown in the card.

### Import an artwork ZIP

![Artwork preferences](images/ui/artwork-import.png)

1. Choose **Preferences → Artwork → Import image ZIP (must contain Map.xml)**.
2. Select the local ZIP. CipherNES validates the root manifest, all referenced images, checksums where provided and destination safety.
3. If box, cartridge or title artwork already exists, a confirmation appears in Artwork preferences. Choose **Skip existing artwork**, **Replace existing artwork**, or **Cancel artwork import**. No changes are made before that decision.
4. Wait for the import to finish. New screenshots append to the collection and identical screenshots are skipped. The library refreshes and a summary is saved as `ArtworkImportReport.txt` in the runtime directory. The idle Artwork page shows only the import action; progress and conflicts are shown during an import.

Cancellation during validation leaves existing artwork untouched. Cancellation during writes stops before the next image, retaining the already reported writes. Unknown ROM identities can be imported before the matching ROM is added.

The [artwork pack specification](ARTWORK_PACK_FORMAT.md) documents the complete `Map.xml` format, supported extensions, limits and command-line import and validation options.

## Demo Boy II

On supported Linux x86-64 builds, import your original verified firmware in
**Preferences → Firmware → Import Demo Boy II firmware**. This enables the
separate **Demo Boy II** sidebar workspace. Choose **Open GB ROM** for a
supported DMG cartridge or eligible ZIP member. Opened cartridges remain in
the independent GB library; artwork, favourites and search are local.
Manage GB scan folders in **Preferences → GB Library**. The workspace has
no folder-management button or global boot selector.

**Return to GB** resumes the mounted kiosk. **Close GB ROM** closes it
after battery persistence. The ordinary Home and NES Game Library remain
NES-only; loading the original kiosk firmware as an ordinary NES ROM does
not activate MiloGB. Paired save states, legacy NES rewind, TAS and cheats
are unavailable while the kiosk is mounted. See the [workspace guide](DEMO_BOY_II_WORKSPACE.md)
and [device capabilities and limits](DEMO_BOY_II.md).

## NSF Library and NSF Player

**Preferences → NSF Library → Add NSF folder** adds music directories to a separate local index. Search by title, artist or hash; use All Music, Favourites, Recent, Grid view and List view. Select or launch a track collection as shown by the library controls. Opening another ROM or NSF unloads the current session. **NSF Player** in the sidebar is enabled whenever an NSF is loaded, including after returning Home.

The player has six tabs:

| Tab | Purpose |
| --- | --- |
| Player | Current song metadata, visual display and playback controls. |
| Tracks | Track list, previous/next and direct track selection. |
| Recording | Mix or stems export to WAV, start/stop recording and output location. |
| Settings | Playback behaviour, repeat/shuffle and visualization settings. |
| Timing & Audio | CPU/PLAY timing, region, PCM sample rate and related audio settings. |
| Mix / Analysis | Channel mute/solo and mix settings for supported base and expansion audio. |

Use playback controls to restart, pause, stop and switch tracks. Host volume is adjustable independently of exported PCM. The player accepts supported NSF, NSF2 and NSFe variants; expansion support and timing limitations are described in the [NSF section of the user guide](USER_GUIDE.md#nsf-music-player).

## System and Speed

**NTSC CPU/PPU clock alignment** opens the optional cold-profile page. Close the cartridge before changing the selected position; Legacy is default. Four measured positions are explicitly experimental with strict NROM/CNROM/standard-pad support; incompatible states, media and timeline actions are rejected. See [clock alignment](NTSC_CLOCK_ALIGNMENT.md).

**System** requires a loaded game. It offers:

- **Soft Reset:** reset using the existing console reset path.
- **Hard Reset:** power-cycle the emulated machine.
- **Advance one frame:** execute one emulated video frame while suspended.
- **ROM information:** inspect actual loaded payload identity, mapper, timing and compatibility. The optional exact-image presentation profile stores aspect/filter/host gain settings for this ROM. Clear the profile to restore global settings.

**Speed** controls host frame scheduling:

![Speed screen](images/ui/speed.png)

| Control | Behaviour |
| --- | --- |
| 100% / 50% / 25% | Choose ordinary full, half or quarter speed. |
| Reset speed | Restore 100% and native frame pacing. |
| Custom speed (experimental) | Enter a percentage from 10 to 400 and press Enter. |

All speed percentages scale host scheduling relative to the native cadence of the selected region; they do not change the emulated CPU, PPU or APU clock. At 100% the original cadence is restored. NSF Timing & Audio controls remain independent. Speed and reset actions are restricted during incompatible recording/TAS sessions.

The System page also permits cold selection of the [home-console controller I/O model](CONTROLLER_HARDWARE.md), including when no cartridge is loaded. The explicitly confirmed [virtual cartridge replacement](VIRTUAL_CARTRIDGE.md) action is available only at a validated RAM-execution boundary and creates an ephemeral timeline. In Input Configuration → Controllers, a supported NES Four Score selection exposes Player 1–4; HVC-001 exposes the digital microphone contact and hardwired-pad restrictions.

## Save States

First open a game. Select **Save States** and select one of the five numbered slots. Occupied slots show a timestamp and framebuffer preview where available.

- **Save selected:** saves current state; confirm again before replacing an occupied slot.
- **Load selected:** restores the selected state.
- **Import / Export:** import a compatible NSS envelope into an empty slot or export with the identity sidecar; export refuses to overwrite existing destinations.
- **Load recovery:** restores a separately saved exact-ROM recovery state, if present.
- **Battery backup:** flushes and backs up battery save files where supported.

Recovery can be enabled under **Preferences → Save Data**. It is a clean-close recovery mechanism, not automatic crash recovery. The five numbered slots are independent of the recovery state. Keep the NSS file and adjacent `.identity` together. See the [save-state and storage details](USER_GUIDE.md#saving-and-capturing) for compatibility cautions.

## Screenshot / Record

| Control | Purpose |
| --- | --- |
| Screenshot | Standard screenshot (F9). |
| Raw framebuffer screenshot | Core RGB framebuffer at native dimensions. |
| Displayed viewport screenshot | Rendered viewport at current scaling, including applicable overlays. |
| Start / Stop recording | Begin or end AVI capture. Defaults F10 / F12. |
| Include recording notification / timer | Include the selected presentation overlays in recordings. |
| Choose output folder / Restore default folder | Select output location or return to the runtime Videos folder. |

Game-specific capture actions require a suitable loaded game. Active recording restricts certain session changes. The NSF Player includes its own audio recording/export tools.

## Audio

Mute/unmute, enable/disable all APU channels, or toggle individual Pulse 1, Pulse 2, Triangle, Noise and DMC channels. Volume +/- changes the host playback gain by 5%. Audio settings are mirrored in Preferences → Audio. The output device and latency can be selected before loading a ROM.

## Input Configuration

![Unified Input Configuration](images/ui/input-configuration.png)

Open the sidebar entry or Preferences → Input. The four navigation buttons are **Controllers**, **Expansion**, **Input Test** and **Shortcuts**.

1. Choose Controllers for front ports or Expansion for Famicom expansion connections.
2. Select the port card, then choose **Change**. The picker lists only supported devices for that connection. Use Previous/Next to browse additional choices.
3. Choose a device. Its description, host assignment, options and applicable binding rows appear below the cards.
4. Select a Keyboard or Gamepad binding field and press the desired input. Use Previous/Next to see further binding rows. A captured controller can become the assigned host device. Escape cancels capture. Extended keyboard bindings can also be cleared with Backspace.
5. **Unassign** clears an active capture field. **Reset mappings** requires a second activation and restores default keyboard/gamepad mappings for ordinary and extended devices.
6. Use **Save**, **Save & Return**, or **Return**. Save commits standard mappings. Return discards unsaved ordinary bindings; device choices and extended mappings are saved as they are applied.

Use Tab or arrows to move through the available controls, Enter to activate and Escape to return. Use the arrows beside Change or right-click Change to cycle to the previous compatible device. Disconnect preserves a front port's previous accessory selection and mappings; Reconnect restores it. Remove accessory clears an expansion connection. Device settings are unavailable during incompatible NSF, arcade, TAS or Game Genie sessions.

**Host assignment:** select Host to cycle available attached controllers or automatic assignment. The expansion connections share the corresponding front-port host mappings; four connection selectors do not imply four independently assigned physical controllers. Use Device tools for Family BASIC.

![Device picker](images/ui/device-picker.png)

Shared standard keyboard/gamepad assignments show an asterisk; sharing can be intentional.

**NES 2.0 input hint:** if a loaded cartridge contains a recognized expansion-device identifier, select the displayed recommendation and confirm to request the supported device. Legacy iNES headers may have no hint. If the selection conflicts with another accessory, the conflict screen names the connected devices and asks whether to disconnect them before continuing. Cancel keeps the current configuration. Core conflict checks remain authoritative.

### Device reference

The technical [extended input reference](EXTENDED_INPUT.md) contains exact connection and protocol information, including hardware qualification limitations.

| Device | Configuration and use |
| --- | --- |
| NES Controller | Eight standard buttons; keyboard and gamepad bindings. |
| Zapper | System pointer aims; left click fires. Adjust offsets in Input Test. |
| Power Pad A/B | Twelve sensors; choose the appropriate side and map each sensor. |
| Family Trainer A/B | Expansion floor mat; configured through the second front-port card. |
| SNES Controller | Twelve serial buttons; B/Y use the existing NES A/B mappings, and A/X/L/R are separately mapped. |
| SNES Mouse | Relative movement with two buttons; software sensitivity behaviour. |
| Hyper Click Mouse | Relative mouse with High/Low device sensitivity. |
| Subor Mouse | Relative mouse; select E by movement or E always for compatible software. |
| Macro Winners Mouse | Second-port short-report mouse. |
| Mega Book Mouse | Second-port extended-report mouse. |
| Yuxing Serial Mouse | Serial mouse; compatible clone-system software. |
| Hori Track | Trackball, High/Low speed and Left/Right handedness, plus extra button mappings. The front-port prototype variant is experimental. |
| Party Tap | Six independent buzzer mappings. Default keyboard keys 1–6. |
| Miracle Piano | Virtual keyboard, octave C2–C7 and optional Linux raw MIDI endpoint. |
| Vaus | Horizontal pointer or Left/Right movement; A or left-click fires. Select Typical, Wide or Full raw calibration. |
| Vaus Pair | Two paddles, using player 1 and player 2 host mappings. |
| Vaus Prototype Pair | Experimental alternative paddle wiring. |
| PS/2 Mouse L90 | Three-button mouse with rotated axes. |
| PS/2 Mouse R90 (BBK) | Three-button mouse with alternate orientation/polarity. |
| PS/2 Mouse X Inverted | Three-button mouse with inverted horizontal movement. |

Mouse accessories expose **Assign system mouse**, Pointer speed (1–4), Capture on/off and any device-specific options. Ctrl+F7 toggles relative capture in gameplay. Directions and primary A/B bindings can emulate motion and buttons. PS/2 variants add a configurable middle button. Only one connection receives the physical system mouse at a time.

For Miracle Piano, the adjacent chromatic notes use Z/S/X/D/C/V/G/B/H/N/J/M and Q/2/W/3/E/R/5/T/6/Y/7/U. Space is sustain, Alt+1–8 are front-panel contacts. The tone monitor produces generic synthesized tones. Original piano samples and physical hardware behaviour are not reproduced or certified. Connect a raw MIDI endpoint explicitly if available.

### Expansion

![Expansion input configuration](images/ui/expansion.png)

Expansion 1 represents $4016 D1; Expansion 2 represents the $4017 expansion data lines. Front NES controller ports use $4016 D0 and $4017 D0. Some devices appear on only one connection due to their electrical protocols. Choose No accessory to leave an expansion connection unused. For supported accessory combinations and conflicts, see [Extended input devices](EXTENDED_INPUT.md).

## Input Test

![Input Test](images/ui/input-test.png)

Open **Input Test** from the sidebar, Preferences → Input or Input Configuration. Choose Port 1, Port 2, Expansion 1 or Expansion 2. When a Family BASIC keyboard is active, its test tab is also available.

- NES and SNES controllers, mats and Party Tap show live mapped contacts.
- Mouse/trackball and light-gun tests show the pointer target and button state; Zapper offset controls adjust aim calibration.
- Vaus tests show a simulated paddle position and trigger contact, with independent rows for a pair.
- Miracle Piano shows keyboard-note and sustain activity; Family BASIC shows mapped keyboard activity.
- Tab/Shift+Tab change the selected connection.
- Input Configuration returns to configuration; Return or Escape restores the previous page.

This tests host bindings with console execution suspended. It does not prove exact accessory electrical timing, physical MIDI communication or commercial software compatibility.

## Cheats and Game Genie

Open **Cheats** with a compatible game loaded. Add, edit, remove and individually enable or disable named Game Genie codes. The master Enable cheats toggle is off at startup. Open **Encoder / Decoder** to translate between supported six- or eight-letter codes and the CPU address, replacement byte and optional compare byte. Use in Cheats adds the resulting code to the manager.

**Launch ROM through Game Genie** shares the Home toggle. It requires accepted Game Genie firmware under Preferences → Firmware. That toggle controls the next eligible cartridge boot. The encoder and software cheat manager can be used independently. Firmware must be supplied by the user.

## Data Recorder and Family BASIC

With a compatible cartridge, use **Input Configuration → Device tools** to select Auto (NES 2.0 header), Connect keyboard or Disconnect keyboard. The virtual keyboard and remap actions operate on the gameplay view. F12 switches between PC keyboard capture and host shortcuts while Family BASIC is active.

**Data Recorder** provides cassette New, Open, Save, Play, Record, Stop, Rewind, End, Eject, WAV export and the tape panel. A connected Family BASIC keyboard is required for transport; controls depend on the current tape state. Use CNT or supported WAV input. See [Family BASIC and Data Recorder](USER_GUIDE.md#family-basic-keyboard-and-data-recorder-v121) for details.

## TAS

The TAS page provides **New timeline**, **Open project or movie**, **Resume Studio**, and **Recover autosave**. With a supported cartridge loaded, open Studio to see the game on the left and both controllers' input timeline on the right. Play, record, step, seek, edit rows, undo changes, save, or export the selected timeline. The normal game is suspended, not replaced; Escape returns to it. Continuous play and recording use the cartridge's nominal clock and independently refreshed editor chrome. No executed input row is skipped.

Studio accepts native projects and supported CI, FM2 and BK2 movies, including drag and drop. FM2 consumes its neutral power-on lead row and uses CPU-aligned vblank stepping; BK2 retains render-frame stepping. Read-only or protected takes are opened as separate editable copies. Ordinary cartridges with standard or absent NES-001 pads are supported; unsupported peripherals, arcade contacts, Family BASIC, Game Genie, disk or replacement sessions are excluded from the editor. See [TAS Studio](TAS_STUDIO.md) for current controls and [TAS playback](TAS_PLAYBACK.md) for format and synchronization limits.

## Arcade and Vs. DualSystem

Arcade is available for recognized Vs. single cabinets. Use coin 1, coin 2, service contact, DIP switches, count reset and per-contact keyboard/gamepad mappings. Raw DIP meanings depend on the software. The menu suspends execution. Explicit coin/service actions queue frame-timed contacts when gameplay resumes.

For paired Vs. cabinets, Home → Open Vs. DualSystem selects both supported original images. Known companion images can also be found automatically from the same directory. A paired session has its own controls, four-port assignment, DIP settings, save state and recording timeline. See [Vs. DualSystem input](VS_DUAL_INPUT.md), [timeline](VS_DUAL_TIMELINE.md) and the [user guide](USER_GUIDE.md#vs-dualsystem-paired-cabinet-experimental).

## Famicom Disk System

1. Import your own 8192-byte BIOS in Preferences → Firmware → Import FDS BIOS.
2. Open a supported FDS/QD disk image from Home.
3. Use Home → Eject disk and Next side when prompted by the software.

Disk controls are only available for FDS sessions. Reopen the disk after changing firmware. The status checks file presence and expected size; it is not a complete physical disk qualification.

## Performance

At ordinary native playback speed, the presentation loop submits each completed
game frame in sequence rather than combining multiple emulated frames into one
display update. Hold **Rewind** to traverse the available lossless history at
the console's native cadence; static video and repeated large state pages are
stored more efficiently without changing the serialized state or recorded PCM.
The configured memory and frame limits still bound history length. Explicit
faster-than-native modes retain their presentation batching policy. Host stalls
and underpowered hardware can still interrupt realtime display/audio delivery.
See [performance and validation](PERFORMANCE_PERF005.md).

The Performance page presents measured frame cost, observed speed, missed timing deadlines and frame-budget history from gameplay. The **Performance overlay** preference displays gameplay performance information. These measurements depend on the host, display and workload. Host audio queue observations are not calibrated physical-device underrun measurements.

## Preferences

![Game Library preferences](images/ui/preferences.png)

Preferences are divided by purpose. Use the category rail or Left/Right arrows, select a row with Tab or Up/Down, and Enter to activate. Persistent choices normally save on change. Hardware region, composite decoder and IRQ choices are selected before loading software.

| Category | Available controls and behaviour |
| --- | --- |
| General | System/Light/Dark appearance, Show status bar, Performance overlay, Pause on focus loss, High contrast, Desktop scale 100/125/150/200% (clamped for usable geometry). |
| NES Library | Add/remove folders, rescan/cancel, recursive scan, scan at startup, remember recently played, track playtime, clear recent history with confirmation, screenshot rotation, Library Image. |
| NSF Library | Local music folders, rescan/cancel, recursive scan, scan at startup, history and playtime controls. |
| GB Library | Add/remove local GB folders, rescan/cancel, recursive scan, scan at startup, history and playtime controls. Opened GB cartridges remain available independently of scanned folders. |
| Video | Windowed, Fullscreen, Fullscreen stretched, RGB (default), experimental Composite, Remove sprite limit (RGB; off by default), Integer scaling, 4:3 correction, nearest/linear filters, VSync (restart required), window size. |
| Palette | Import 64/512-color raw RGB .pal, preview base colors and switch built-in/custom. Composite suspends the selection. |
| Audio | Mute, individual APU channels, All on/off, Volume +/-5%, output device (default system), requested latency. NSF playback supplies music-specific controls. |
| Input | Input Configuration, Input Test, Keyboard shortcuts, stick deadzone. |
| Emulation | NTSC (default), experimental PAL/Dendy, MMC3 IRQ automatic/NEC/Sharp, playback speed choices. |
| Save Data | Save state manager, AVI folder, music export folder, rewind memory preset, optional clean-close recovery. |
| Recording | Include recording notification and timer; choose or restore AVI folder. |
| Firmware | Import FDS BIOS, import Game Genie ROM, launch via Game Genie, import Demo Boy II firmware, kiosk timer and refresh status. |
| Compatibility | Opt-in exact-hash workarounds for the listed supported images. Strict mode remains default. |
| Artwork | Import image ZIP containing Map.xml; progress, cancellation and overwrite choices appear during imports. |
| About | Embedded compact version of the sidebar About page: logo, studio, supported platform, version and license. No separate launch button. |

![Embedded About](images/ui/preferences-about.png)

The sidebar **About** destination presents the same information at full size ([preview](images/ui/about.png)).

**Compatibility Mode:** affects only specifically listed images. It may power-cycle a loaded matching game; assisted and strict save states can be separate. See [compatibility scope](COMPATIBILITY.md).

**Experimental controls:** PAL/Dendy, composite video, custom speed and hardware-specific prototype devices have qualification limitations. Features are documented in their corresponding technical references.

## Keyboard shortcuts

Shortcuts operate in the appropriate session, except when an input capture or accessory-specific keyboard mode owns the key.

| Shortcut | Action |
| --- | --- |
| Ctrl+O | Open the ordinary NES chooser, or the GB chooser in the dedicated Demo Boy II workspace |
| Ctrl+F1 | Sidebar |
| Ctrl+H | Home |
| Ctrl+Tab | Sidebar navigation focus |
| Space | Pause/resume gameplay; NSF play/pause |
| F2 / Shift+F2 | Soft / hard reset (NSF F2 restarts track) |
| Escape / F11 | Cycle display mode / toggle fullscreen during gameplay |
| F5 / F8 | Save / load state |
| F6 | Next state slot |
| F9 | Screenshot |
| F10 / F12 | Start / stop AVI (NSF WAV export in player; F12 keyboard capture in Family BASIC) |
| Ctrl+C | Toggle cheats |
| M | Mute |
| 1–5 | Toggle base APU channels in standard gameplay |
| - / = | Decrease / increase game speed; music volume in NSF |
| R / T | Default hold-to-rewind / fast-forward mapped actions |
| Ctrl+F7 | Toggle relative extended mouse capture |
| Ctrl+F | Focus library search |
| Ctrl+1 / Ctrl+2 | All / Favourites in library |
| Ctrl+G / Ctrl+L | Grid / List |
| Shift+F10 | Selected game context menu |
| Tab / arrows / Enter | Navigate applicable workspace controls |
| Shift+Tab | Move backwards |
| Escape | Cancel capture, close a dialog or return from a workspace screen |

Ordinary configurable actions (save/load, slot, screenshot, recording, rewind, fast-forward) are listed beneath controller bindings. Family BASIC, paired Vs. System, NSF and arcade controls also have session-specific shortcuts described in the corresponding sections and [user guide](USER_GUIDE.md).

## Storage and troubleshooting

Default runtime root is `~/.local/share/HodgkinsStudios/CipherNES/`. The executable directory remains separate from per-user saves/configuration. Back up `CipherNES.cfg`, Saves, SaveState, Artwork and library metadata before replacing builds.

| Symptom | Check |
| --- | --- |
| Game absent from library | Check the folder path, supported format, recursion and rescan. Clear search and filters. |
| Artwork absent | Confirm the actual decoded ROM SHA-256 and chosen Library Image type. Check the import report or individual image support. |
| ZIP has existing artwork | Choose Skip, Replace or Cancel in Artwork preferences after validation. |
| Keyboard/gamepad does not respond | Confirm the selected port, accessory and host assignment, and test inputs in Input Test. Ensure the game has focus after returning. |
| Accessory is unavailable | Check connection compatibility, currently attached devices, NES 2.0 hint and session type. |
| NSF Player is disabled | Load a supported music file. |
| No FDS or Game Genie controls | Import accepted firmware and open the appropriate software. |
| File dialog unavailable | Install GTK3 or a supported local chooser fallback (see the build guide). |
| Video/audio problems | Check device/latency, display settings and native speed; review performance measurements. |
| Save state rejected | Use the exact matching image and compatible region/version; retain identity sidecar. |

For hardware-specific behavior, consult [accuracy](ACCURACY.md), [compatibility](COMPATIBILITY.md) and [extended input qualification](EXTENDED_INPUT_QUALIFICATION.md).
