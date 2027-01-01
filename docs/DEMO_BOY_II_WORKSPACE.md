# Demo Boy II workspace

CipherNES 0.4.2 development isolates the experimental handheld kiosk in a
dedicated workspace. Normal NES and NSF loading paths remain independent.

## User workflow

1. Open **Preferences → Firmware** and import an accepted original Demo Boy II
   NES firmware file supplied by the user. The installed copy is verified
   before replacing any previous firmware.
2. Select **Demo Boy II** in the sidebar. The destination is disabled before
   successful import, or when the embedded backend is unavailable. The grey
   row indicates an import is required.
3. Use **Open GB ROM** to choose a supported .gb, .gbc or .zip file.
   ZIPs with multiple eligible distinct payloads show an explicit member
   picker. Confirm a member to mount it; cancel leaves the existing machine
   unchanged. No boot-mode checkbox is required.
4. The GB library lists opened games and scanned folders. Manage scan roots
   in **Preferences → GB Library**; the Demo Boy II page has only its
   own Open, Return and Close controls. Double-click a game or select it and
   press Enter to launch. Game Details and right-click expose per-game local
   artwork, favourites and collections. GB grid/list and filters are
   independent from the NES library.
5. **Return to GB** resumes the mounted kiosk; **Close GB ROM** closes it
   after battery persistence succeeds. Navigation suspends the guest without
   replacing it. While the kiosk is mounted, ordinary NES-only save states,
   rewind, TAS, cheats and incompatible peripherals remain unavailable.

Opening an NES ROM or NSF replaces the kiosk through the original explicit
normal loader, once the existing battery data has been flushed. Loading the
Demo Boy firmware file itself using **Home → Load NES ROM** is deliberately
a normal NES Mapper 0 session. The firmware identity is used only by explicit
kiosk import/launch, never to infer a machine type inside ordinary NES loading.
Normal NES tool eligibility is therefore independent of whether the same bytes
are installed as kiosk firmware.

The physical kiosk model, rational clock ratio, native MMC5/PPU capture path,
firmware identities and embedded MiloGB assembly remain unchanged. The
optimized integration reduces host-side instruction-observation and desktop
chrome work without skipping guest events. The paired save-state safety gate
remains closed. See [device details](DEMO_BOY_II.md) and [performance](DEMO_BOY_II_PERFORMANCE.md).

## Local data and compatibility

Existing GbLibrary.v1 records, GB artwork, GB battery saves and
exact-payload metadata remain usable. The updated index persists explicitly
opened games with I records in addition to scanned entries and recent
history. Existing recent records are migrated into imported references when
no import records exist. Rescan or clear recent history does not remove the
explicitly imported references. Original files are not copied or removed.

GB index and history, artwork and per-image presentation profiles use their
own content namespace. NES Game Library remains NES-only, and NSF Library
retains its own index.

If firmware disappears or becomes invalid after a kiosk has already started,
the mounted machine retains its validated original bytes. The dedicated page
remains accessible only for library/return/close management; the Open GB ROM
button rejects new launches until a valid image is reimported. After closing
that session, the sidebar destination disables. The user may also open an
ordinary NES/NSF file. A valid firmware installation alone enables browsing;
the launch still requires the experimental NTSC Legacy RGB / standard input
configuration. No unsupported option is silently applied.

For the source/reproducible verification commands and release-readiness
boundaries, see [qualification](DEMO_BOY_II_QUALIFICATION.md).
