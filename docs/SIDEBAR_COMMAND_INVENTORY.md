# Desktop command migration

The old horizontal menubar has been removed. The sidebar uses the existing command registry to generate categorized, scrollable command drawers. Nested menu actions are flattened with their category prefix; check states and enablement continue to use the underlying emulator command logic.

| Previous location | New location and retained functionality |
|---|---|
| File | Home; Open / session: open/close ROM, open Vs. DualSystem, open NSF, import FDS BIOS and Game Genie ROM, quit |
| Emulation | Emulation: pause/resume, soft/hard reset, save/load state, save manager, advance one frame, five slots, speed, FDS eject/next side |
| View | Display / capture: windowed, fullscreen, stretched fullscreen, status bar, performance overlay, standard/raw/displayed screenshots |
| Settings | Input / audio: Preferences, controller bindings, both controller ports (standard, disconnected, Zapper, Power Pad, Trainer where valid), BASIC auto/connect/disconnect/capture/virtual keyboard/remap/defaults, mute, all five APU channel toggles, extended input |
| Tools | Tools: ROM information, performance, input diagnostics, video start/stop/notifications/timer/output, TAS record/reset/stop/replay/stop replay, Game Genie manage cheats/encoder/enable/boot, Data Recorder tape create/open/play/record/stop/rewind/end/save/eject/WAV/panel |
| Arcade (conditional) | Arcade: both coin contacts, service pulse, cabinet settings and bindings |
| Help | Help: keyboard shortcuts and About |
| Existing workspace | Home, Game Library, Preferences, Save states, ROM details, Performance, Input diagnostics remain direct sidebar destinations |
| Specialized screens | Controller mapping, Extended input, Cabinet, Cheats, Game Genie encoder, About, and Preferences/Shortcuts use the shared rail. NSF controls stay in the player; Family BASIC/tape accessory panels retain their interactive overlays. |
| Home | Open ROM, Return to ROM, Close ROM, Game Genie launch toggle (disabled without accepted firmware), recent games |
| Game Library | Grid/list and all/favourites selectors, search and collection, right-click artwork imports, game details, local artwork viewer |
| Preferences | Library folder administration, history and rotation; firmware imports; video, audio, input, emulation, recording, save data, compatibility and appearance settings |

All prior registry commands are checked against the actual flattened drawer action list in the desktop self-test. Conditional actions remain disabled or hidden in incompatible sessions. Fullscreen Menu and Home are host navigation controls and do not emit emulator input. Ctrl+F1 opens or dismisses the drawer, Ctrl+H suspends to Home, and Escape retains its display-cycle behavior in uninterrupted gameplay.
