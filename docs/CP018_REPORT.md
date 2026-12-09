# CP018 — all remaining primary MMC3 problem entries

Restored CP017 outer archive SHA-256 7562a31b7bee7ef0e521e23ce2812c9893fbb10835826b78a9c15d261922d083, matching stored metadata. Eight internal manifest entries and source ZIP integrity verified. Reassembled mapper4 archive SHA-256 66e9d61904a408eb68c13402e4972c715d8c6d8d2bb6aad92c68654da7f179ff; all 61 original problem ROM hashes matched. Fresh non-LTO Linux build passed. Core/frontend byte-identical to CP017; no hardware changes, version 1.2.2, no GitHub writes.

61 completed executions: 58 zero exit, three truncated-payload load rejections; 15 prior graphics failures reproduced. Eight INCONCLUSIVE to PASS, 35 retain INCONCLUSIVE. All 61 outcomes recorded by exact original hash, frame hashes, input profile and actual run length. The alternate probe cycles A, B and Start pulses every 120 frames (five frames each), samples 60, 180, every 300 and final frame. Russian Kabuki uses single Start at 301–305; OST no input. Some initial executions exceeded the environment time limit and were restarted with shorter windows; completed results only. Long-intro Golgo variants still inconclusive at 2400; Russian Kabuki at 5400, Robocop prototypes at 1800. No independent audio fidelity test, no speculative mapper changes or full gameplay acceptance. Prior 57/57 regressions and AccuracyCoin 147/147 inherited, not rerun because core unchanged. No raw frames, ROMs or BIOS included.

Primary 5448 PASS / 50 GRAPHICS_FAIL / 18 LOAD_FAIL / 337 INCONCLUSIVE = 5853 (93.08%); 405 unresolved, of which 53 MMC3 (35 inconclusive, 15 graphics, three load). Excluded 1447 and 310 diagnostic verdicts unchanged. Eight new passes are verification gains, not hardware fixes.

## Promoted ROMs
- M0004-000874: Jigoku Gokuraku Maru (J).nes — frame 2400: Recognizable clean Jigoku Gokuraku Maru title and copyright screen.
- M0004-001113: Magic Candle, The (J).nes — frame 1200: Japanese name-entry character grid and input field.
- M0004-001478: Pachio Kun 3 (J).nes — frame 1200: Illustrated opening followed by selectable setup options.
- M0004-001481: Pachio Kun 4 (J).nes — frame 1200: Illustrated intro and multiple selectable Japanese setup options.
- M0004-001482: Pachio Kun 5 (J).nes — frame 1200: Character illustration followed by selectable setup options.
- M0004-001589: RPG Jinsei Game (J).nes — frame 300: RPG Jinsei Game setup menu; name-entry grid at 1200.
- M0004-001921: SuiTang (Unl).nes — frame 1200: Recognizable character selection grid, followed by selection prompts.
- M0004-002477: Wagyan Land 2 (J) [hM04].nes — frame 60: Clean Wagyan Land 2 title and player menu; map at 600.
