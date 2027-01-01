# Peripheral acceptance and manual testing

The following peripheral results are historical v1.2.1 development evidence (verification record 22), not fresh v0.3.4 physical acceptance. Real-ROM tests exercise the public core API, not injected RAM or patched ROMs. SDL frontend self-tests use synthetic fixtures. No ROMs are distributed with this build.

## Real software checks

| ROM | SHA-256 | Result |
|---|---|---|
| Family BASIC (J) (V2.0a) | bb96bfedbb1096babcf905534da018ec729a0320cea869f3506203013b5c0e18 | Typed and ran `10 PRINT 321`; native SAVE, fresh session LOAD, LIST and RUN restored 321. |
| Family BASIC (J) (V2.1a) | baa034379663be1c748e17573e0d5c7902e98d93cd3b6432601e81e3cfdd7223 | Typed and ran `10 PRINT 321`; native SAVE, fresh session LOAD, LIST and RUN restored 321. |
| Family BASIC (J) (V3.0) | 3756106215ba8e530efcb7a5982da8f1f297a905027738dfae728f4433c6feb4 | Typed and ran `10 PRINT 123`; native and clean WAV round trips restored program and output in fresh sessions. |
| World Class Track Meet (U) | d592d60690234cd9fb6b24a2c566740523bee90bbe7ac1171df3dfbde3ab4e39 | Actual race start and running movement with Power Pad Side B. |
| Family Trainer - Running Stadium (J) | 8e6fdfe31c9507fff55259e17ce42a2907e8611d61dd2db5938ae96360a33b81 | Actual race start, movement and finish using expansion-port mat protocol. |
| Stadium Events (U) [!] | f72b151c4003e82b06b879c56bddc5eeca336039394c3592d275e88eb890fba4 | Track reached; first input sequence did not start race. Inconclusive. |
| Excitebike (JU) [!] | 372654d4c62d214d92200288611ff176ae1727949c6f012e2fc95bf2452a33d7 | Design editor reached, no verified cassette round trip. |

The 34 extracted ROM identities match the ROMDUMP manifest. Not all were executed; other regional variants and games remain unverified. Do not change the historical compatibility register from these narrowly scoped tests. Earlier mat probes used insufficient hold duration; later race tests succeeded without changing hardware code. Early V3 save attempt was stopped before WRITING completed; the successful attempt allowed 4,200 emulated frames. No known blocking defect found in the successful workflows.

## Manual checklist (Ubuntu)

1. Build or extract the release package; supply your own verified test ROMs and launch `./run_ciphernes.sh`. Optionally use an isolated runtime with `CIPHERNES_RUNTIME_DIR="$HOME/.local/share/CipherNES-manual-test" ./run_ciphernes.sh`.
2. Open Family BASIC V3.0. Check Input > Family BASIC Keyboard connection, press F12 to capture if needed. Enter `10 PRINT 123`, Return, `RUN`, Return. Expect `123`. Test virtual keys, simultaneous modifiers and host remapping. On V2.0a/V2.1a, hold T at the initial screen, release and choose 1 for BASIC.
3. Input > Data Recorder > New cassette, Record. Type `SAVE` then Return. Wait for WRITING to finish and OK to appear (allow roughly 70 seconds of emulated time; do not stop prematurely). Stop, confirm numbered CNT in Cassettes. Export WAV if desired.
4. Start fresh, type `NEW` and `LIST`; confirm the program is empty. Open the CNT, rewind, type `LOAD` and Return, then start Play. Wait for OK. `LIST` should restore the line and `RUN` should print 123. Repeat with WAV. Test save states/rewind at a nonzero tape position. Menus pause emulation while open.
5. World Class Track Meet: select Input > Port 2 > Power Pad Side B. Use controller 1 Start, wait for the race screen. Hold keypad 7+8 (or 4+5) until the game starts, then alternate the two keys. Check sensor remapping and real USB mat if available. For Japanese Running Stadium select Family Trainer Side B instead; check that ordinary controller 1 remains functional.
6. Try Stadium Events, Athletic World, Super Team Games, other Family Trainer games, and supported Japanese level-editor cartridges (Excitebike, Wrecking Crew, Lode Runner). Test save/load of a distinguishable custom level, not just menu access. Report exact ROM name/hash and steps for any problem.
7. Switch both ports to ordinary controllers and disconnect Family BASIC before using the original TAS menu. Check ordinary games, hotkeys, audio, fullscreen, gamepad and device conflict messages.

## Remaining limits

Physical hardware and noisy analog tapes were not available; clean generated WAV is not an analog calibration. Keyboard ghosting/electrical settling, mat electrical calibration, long-tape memory/performance, real joystick hardware, full NSF desktop suite, Ubuntu desktop and Code::Blocks IDE launch remain unverified in this pass. Large mapper-1 split archives were not fetched. This is a manual-test candidate, not a published release.

## Automated regression

Clean Linux x86-64 build; 34/34 ROM-free executables, Family BASIC SDL 29/29 in each region, Power Pad SDL 16/16 in each region, original TAS and controller tests passed. AccuracyCoin exact reference framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1` after 6,000 frames with Start 301–305. Logs and diagnostic scripts are in the verification evidence ZIP. Build host Debian 13, glibc 2.38 minimum; Ubuntu 24.04 or newer recommended; source build on older distributions.

## Additional Power Pad test

- [ ] Open `Power Pad Test Program by Tennessee Carmel-Veilleux (PD).nes` (ROMDUMP stable ID M0000-001288; SHA-256 `1c7334cb4e91e5db0c568fc46aeac931b9ae160eb8e0b68e4bfa006a9bf717f8`). Connect Power Pad Side B to port 2. Press every sensor individually: exactly its matching 3×4 O/X cell should change. Press all twelve if possible, then release all. Compare remapped and real mat inputs. Automated verification record 24 full-frame checks: 25 pixels changed in each expected cell, 300 in all cells, release exactly matched neutral.


## Frontend overhaul acceptance (pre-1.0)

- [ ] On the target Ubuntu laptop, launch the Home screen and open raw/ZIP ROM,
  NSF, and owner-provided FDS BIOS/disk image via the native chooser.
- [ ] Add a large test folder, browse/filter/favourite, remove the folder without
  removing files, rescan, import a local PNG and reopen a recent game.
- [ ] Check keyboard navigation, mouse hit targets, light/dark/high-contrast and
  desktop magnification; resize and test actual HiDPI and fullscreen transitions.
- [ ] Verify standard gamepad hotplug/remap, Zapper coordinate offsets, Power Pad,
  Family BASIC, Vaus, SNES controller, Party Tap, supported mice/Miracle Piano and
  the other supported extensions available to the tester. Mark unavailable
  devices unverified rather than inferring physical fidelity from a virtual pad.
- [ ] Test audio playback on each actual output device, negotiated latency,
  focus pause, NSF stereo and WAV capture. Check dropouts with real playback.
- [ ] Verify original save files and settings are preserved; save/load each
  slot, export/import with identity sidecar, backup battery saves, test opt-in
  recovery with same ROM/region, and reject a mismatched identified state.
- [ ] Compare physical-display emulation frame pacing and host CPU performance
  against PERF003 on identical test ROMs, with VSync off/on as appropriate.
- [ ] Verify installation package checksum and launcher on supported Linux
  distributions. Do not retag or publish until approved.

<a id="ui032-follow-up-hardware-acceptance"></a>
## Follow-up hardware acceptance

- [ ] Home with no image: Return to game and missing Game Genie are disabled; Escape stays on Home.
- [ ] Open two owned images, then reopen the first (including ZIP alias); recent history shows each payload once, newest first.
- [ ] Add/remove/rescan roots in Preferences > Game Library, cancel a scan, unplug and reconnect a removable directory; verify no source deletion.
- [ ] Select list/grid and All Games/Favourites, restart, verify remembered selections and MapperN text.
- [ ] From Home and Input preferences, open Extended devices, cycle a selection in both mouse directions, return to origin, then return to the game without stray input.
- [ ] Import accepted local Game Genie, toggle from Home and validate menu synchronization; test FDS/NSF bypass and manually paused game Return.
- [ ] Verify target hardware's real GTK chooser, mouse/paddle, physical MIDI/controller devices, display scaling and audio pacing.
