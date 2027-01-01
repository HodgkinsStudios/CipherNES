<a id="startup105--normal-soft-reset-startup-three-doraemon-originals"></a>
# Normal soft-reset startup: three Doraemon originals

**Scope:** The compatibility status and runtime machine code were unchanged in this investigation. These three original images remain INCONCLUSIVE in the cold-start register; this evidence records a distinct usable standard-reset route. This is not an optional compatibility workaround, a hardware-incompatible or BAD verdict, an automatic reset, or a proven complete playthrough.

## How to reproduce

Use the default Automatic RAM profile and strict Compatibility Mode OFF. Open the exact ROM listed below. It initially displays a solid screen. Wait at least one second at the normal NTSC frame rate; the tested waits were 60, 240 and 600 emulated frames (approximately 1, 4 and 10 seconds). Use the existing **Soft Reset** command or F2 (without Shift). Let the title animation complete. The ordinary desktop soft reset calls the same public core API used in the test. The graphical desktop command was independently qualified in the previous v0.3.8 virtual desktop suite; this pass tests the actual core reset route, not a separately driven physical desktop.

- M0008-000001: Doraemon (J) [h2].nes — `088f684b561169a6becf4120c8a8ab77a56ac15ec39f9f48c6f2aa6e535d59ae`
- M0015-000020: Doraemon (J) [hM15].nes — `334b37bef63acb53117c827e6b83ce2223fecfa085a0a4664efdc81ea7a3925d`
- M0015-000021: Doraemon (J) [hM15][T+Eng1.1_Neokid].nes — `28b7001b94844a9a8c39480625ff08c0d4cd8c42255d6c4f40964dda5e4afdeb`


## Evidence

All three were visually inspected: appropriate Japanese title/logo, score and copyright screen; the translated mapper-15 edition identifies its Neokid version. Exact-file and renamed anonymous-memory routes match every video and accumulated PCM hash (9 samples × 3 identities). Reset at 60 or 600 warm frames matches the 240-frame baseline at all 54 sampled video/PCM pairs. No-reset control at the same elapsed time remains single-color; the existing explicit zero-RAM cold route matches 8/9 video samples for the mapper-8 edition and 9/9 for both mapper-15 editions, but the audio history differs. Press Start after the visible 420-frame title and sample subsequent directional/A input. Named file and anonymous-memory input routes match all 36 paired video/audio samples. Relative to the neutral route, 3 or 4 of 12 video samples and 7 of 12 accumulated-audio samples differ per edition. Both eventually enter the attract displays; the tests establish the intended title and an effect of controller input, not completed level gameplay. No source/ROM modification, injected SRAM, driver helper, or new per-ROM compatibility profile is involved.

A normal reset does not establish original physical mapper or loader behavior. The mapper-15 archival conversions' independent hardware fidelity remains unverified. No strict-cold verdict is promoted.

## Other discriminating results

- The same normal reset experiment for a total of nine graphics/conditional cases showed no new ordinary title except these three. Scroll Demo's all-zero-RAM route remains conditional, with changed later hashes after a reset; pattern-RAM remains nonworking.
- Four NROM demos were separately observed with a CPU/APU-only warm reset that preserves the PPU state. This is a local diagnostic of the documented Famicom/top-loader wiring, not a production console setting or fully timed reset circuit. NESdev's physical measurements distinguish both reset wirings (https://www.nesdev.org/wiki/PPU_power_up_state). For Jandar, the diagnostic shows two colors with rectangular blocks, not the intended ship. The other three remain incoherent. No promoted case.
- Seven ordinary archival payloads (Jajamaru, Saiyuuki, Super Chinese 2 L146, Jewelry, both Famicom Jump II archives, Gozonji), plus Sonic mapper-1 and Mortal Kombat mapper-90, had no verified title after ordinary reset or on continuous no-reset controls. All nine are single-color at every sampled frame from frame 420 onward. Jewelry alone has transient corrupted falling-block and scoreboard graphics at sampled frames 60–240 under both routes (6–12 distinct colors); visual inspection confirmed materially corrupted tiles, no recognizable multicart menu, and no proper playfield. It remains INCONCLUSIVE, not an authenticated original menu or a successful boot. The board/loader/provenance evidence is still missing as documented in the preceding validation report.
- The historical standard strict reset routines and hardware comparison are reproducible; no security/accessory/device route was altered or executed.

Fresh same-source qualification: strict and optional-unlisted AccuracyCoin 147/147, with identical native framebuffer and result RAM SHA-256. 122 exact in-scope native binaries independently rerun successfully (three previous out-of-scope tests unchanged). No source runtime code or GitHub change.

Totals unchanged: 10,099 region-aware cold/startup passes, 10,096 default NTSC, 633 proven BAD, 18 hardware-incompatible, 32 actionable unresolved and 1 deferred kiosk. Three of the 32 have qualified normal-reset-required title routes.
