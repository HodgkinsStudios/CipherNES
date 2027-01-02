# TAS Studio

> Historical v0.4.1 documentation. The editor, its shortcuts, recovery/cache and editor-only tests were removed in v0.4.2. See [current movie playback](TAS_PLAYBACK.md). Results below describe the earlier implementation, not the current UI.

Open a supported cartridge, then choose **TAS → New timeline** or **Open project or movie**. The game picture stays on the left and the controller-input timeline on the right. There is one editor, with no separate tool pages. The normal game is suspended, not replaced. **Esc** leaves Studio; **Resume Studio** returns to the same session.

## Play, record, edit

- **Play** (Space) runs the stored inputs; **Pause** stops on the current image. Play at the end starts again. **Back / Advance** (F6/F7) move exactly one executed interval; **Go to** (Ctrl+G) accepts a frame boundary. Click a row number then press Enter to seek there. Merely moving the row selection does not execute it.
- **Record** (F4) samples the normal controller mappings into the timeline. F4 or Space stops. At the end it appends; in the middle it replaces the rows it reaches without deleting the remaining ending. For a different ending, first save, duplicate the project file under a new name, and open that copy. The input grid never feeds its navigation keys to the game. Losing focus pauses recording and playback.
- Click a controller cell to toggle it. The columns on each port are **A, B, Select, Start, Up, Down, Left, Right**. The last column cycles neutral, soft reset and power. Arrow keys move the selection; T toggles the selected cell. Select multiple rows with Shift+Up/Down. **Add row** (I) inserts before the selected row; **Delete row** (Delete) removes the selected row or range. Ctrl+C copies, Ctrl+V inserts. **Undo** (Ctrl+Z) and Ctrl+Y restore basic edits.
- **Open** (Ctrl+O) accepts a native project or supported movie. **Save** (Ctrl+S) writes the current editable project. New timelines go to a free cartridge-specific name under the runtime's TAS directory; the status line shows the file name. **Export** (Ctrl+E) writes a read-only single-timeline replay beside the project, choosing a fresh name if necessary. Neither format embeds the cartridge.
- Source replays are read-only. Choose **Edit copy** (Ctrl+B) to start a separate editable project. A legacy CI has no bound startup state: choose fresh power-on or the currently suspended game state. This choice cannot establish the original author's start condition.

## Continuous transport performance

Play and Record follow the cartridge's nominal timing using an absolute clock; small scheduling delays no longer accumulate into a slower emulation rate. Every executed row is presented in order. During continuous transport the game viewport updates each row, while the input grid, frame counter and desktop chrome refresh up to fifteen times per second (eight when the transport is already late). Mouse and keyboard interaction, focus changes and resizing immediately invalidate their cached surface. Pause, stepping, editing and screenshots draw the exact current timeline, not a cached one. The cache draws opaque chrome once without redundant alpha blending; text textures keep their normal blend. Renderers without target-texture support use the normal full redraw path.

Playback uses the recorded timing boundary and region. Recording samples controller input at the start of each row. A severely overloaded host still runs more slowly; rows are never skipped to fake the target speed. The viewport's rate and the editor label refresh are intentionally separate. See [measured transport performance](TAS_STUDIO_VALIDATION.md) for controlled results and limitations.

## Earlier projects and recovery

Opening a multi-take, marked or protected M6 project displays its **previously selected take**, read-only. To edit, choose **Edit copy**, then Enter to confirm or Esc to cancel. The new timeline keeps that take's inputs, reset/power events and execution origin, not the other takes or markers. The original file remains intact; use the original M6 Studio to manage its advanced material. Flat replay export similarly exports only the active take. Simple, unprotected single-timeline projects continue to open for ordinary edits.

Edits are autosaved. **TAS → Recover autosave** opens the newest available recovery file; recovery of a simplified-editor autosave uses an alternate destination before an explicit save. The former Studio's autosave is still available and this editor does not overwrite it. Regular saves stage and flush a same-directory file, preserve the previous version as a .bak, rename the replacement, and flush its directory. A failed save keeps the edited timeline in memory. Use a local filesystem supporting atomic rename, hard links and fsync. Private cartridge battery changes never overwrite the normal game's save.

## Execution and limits

Cursor zero means before the first executed row. Each row applies its reset/power command, sets the two pad masks, and runs to the movie's recorded boundary. Power wins if both reset bits are present. FM2 uses CPU-aligned vblank and consumes one neutral lead row. BK2 uses named columns and render-frame boundaries. Native movies preserve their ROM image identity, origin, timing region and connected ports. Unknown foreign sync settings are not emulated. A visual boot alone is not a sync verdict.

Use an ordinary home cartridge, Legacy clock, and standard or absent NES-001 pads. Disk/arcade, replacement cartridges, active substitutions, forced MMC3 IRQ profiles and nonstandard peripherals are outside this editor. The tool rejects mismatches rather than silently changing the user's system configuration. There is no foreign FM2/BK2 export. Native images and execution metadata are documented in [the format reference](TAS_FORMAT.md).

The timeline stores shared 1,024-row chunks and only paints the visible rows. Undo keeps up to 64 transactions within a 64 MiB history budget. RAM snapshots share a 32 MiB budget; manual frame stepping adds a short window of up to eight immediate predecessors. The optional 64 MiB disk cache keeps eligible checkpoints every 1,800 rows under TAS/StudioCache. Cache files are disposable: with the application closed, remove only this cache to reclaim space. An earlier input edit cannot reuse snapshots from its old suffix. Ordinary gameplay does not use the Studio cache.

## Headless verification

From the source directory, build with `./build_ubuntu.sh`. No host audio device is required for the following commands:

```sh
BIN=build/ubuntu/bin/CipherNES
"$BIN" --tas-inspect inputs.fm2
"$BIN" --tas-convert matching.nes inputs.fm2 project.cntas
"$BIN" --tas-replay matching.nes inputs.fm2 --trace=baseline.tsv
"$BIN" --tas-verify matching.nes project.cntas baseline.tsv
"$BIN" --tas-replay matching.nes inputs.fm2 --zero-ram --ram-trace=cpu-ram.bin
```

Use zero RAM only as a labeled diagnostic. The headless verifier reports the first differing boundary/component; there is no verification dashboard. See the [qualification notes](TAS_STUDIO_VALIDATION.md) for test procedures and limits.
