# TAS Studio execution contract

> Historical v0.4.1 documentation. The editor, its shortcuts, recovery/cache and editor-only tests were removed in v0.4.2. See [current movie playback](TAS_PLAYBACK.md). Results below describe the earlier implementation, not the current UI.

Baseline: CipherNES 0.4.1 development, main 9bc3f2a295466629139b06aca2fa62f15ecbd7d5.
The legacy desktop tests (52 external import assertions and the slot/rewind/.ci branch scenario) passed against this exact build before changes. A title or rendered image alone is not a synchronization test.

An execution cursor is the number of successfully completed movie rows. Cursor zero is the origin. Selected editor rows are not executed until a transport command explicitly runs them. Apply power or reset before setting both controller masks; never advance on a failed boundary. The native boundary is the renderer frame. FM2 v3's first neutral latch row has no executed counterpart and its remaining rows run through the next CPU-aligned vblank edge. BK2 and PIXELCI1 use render frames. Maintain these choices in an editable copy. Lag observations never remove an input row.

Immutable source movie bytes, cartridge image identity, timing region, initial state and input hardware are separate concerns. Never infer a verified initial condition from a filename. Imported movies do not imply synchronization on a foreign emulator. Editing an imported movie requires an explicit editable copy, not a destructive write to the original.

Only ordinary home cartridges with standard two-port pads are in scope. Measured clock experiments, foreign file export, extra peripherals and scripting are not introduced by Studio. Normal saves must not be used for speculative movie execution. A failed open, write or recovery operation must preserve the currently open project.
