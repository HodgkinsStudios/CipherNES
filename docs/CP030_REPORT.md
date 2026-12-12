# CP030 — MMC5 startup and CNROM controlled interaction

Restored CP029 only: outer SHA-256 `e51f66a210041d5f2d5735f87bf788349c739fdb5954acd058522bc434244fce`; all 14 manifest entries matched. No production code, version or GitHub changes. Fresh O3 non-LTO build. Primary startup compatibility **5,471/5,853 (93.47%)**, 47 graphics failures, 18 load failures, 317 inconclusive; **382 unresolved**. MMC5 36/41, CNROM 379/386, MMC3 1,365/1,406 unchanged. All 4,930 excluded and 10,783 original identities retained.

## Retests

Private archives: CNROM SHA-256 `f419c7303ade036fe48cb7cfdfa5b67f5e815418b661fffb19c1f6d7000524cf`, MMC5 `851989ae34f6334c6cb8c255b670ba70ba1ce47ceb0c8317a55b0f620445d1ea`. Exact original SHA-256 checked for each execution. 16 targets: 15 successful 1800-frame NTSC runs (450 frame hashes), one loader rejection. Isolated runtime directories, Start pulses at 301–305 and every 180-frame period from 181–185; native frames sampled every 60. Eight additional interaction executions including four passing controls. [Startup CSV](CP030_STARTUP_RETESTS.csv) · [interaction CSV](CP030_INTERACTION.csv).

| Stable ID | Result | Observation |
|---|---|---|
| M0003-000018 | GRAPHICS_FAIL → PASS | Title overlap retained; clean Area 1 movement/jump, four matching gameplay frames against M0003-000305. |
| M0003-000245 | GRAPHICS_FAIL → PASS | Missing title logo retained; clean initial room, four gameplay frame matches each to M0003-000244 and M0003-000237. |
| M0003-000569 | GRAPHICS_FAIL → GRAPHICS_FAIL | Persistent garbled tiles. |
| M0005-000067 | LOAD_FAIL → LOAD_FAIL | Original rejected; declared 524288 payload bytes, actual 192061; no padding. |
| M0005-000002 | INCONCLUSIVE → INCONCLUSIVE | Repeated dotted pattern; intended demo output not established. |
| M0005-000003 | INCONCLUSIVE → INCONCLUSIVE | Repeated dotted pattern; intended demo output not established. |
| M0005-000031 | INCONCLUSIVE → PASS | Readable Japanese new/continue menu at 1200. |
| M0005-000032 | INCONCLUSIVE → INCONCLUSIVE | Uniform green screen. |
| M0005-000035 | INCONCLUSIVE → PASS | Title at 600; scenario menu at 1200. |
| M0005-000040 | INCONCLUSIVE → PASS | Recognizable title and readable name-entry screen after A; malformed obsolete translation menu text retained. |
| M0005-000045 | INCONCLUSIVE → PASS | Japanese scenario menu at 1200. |
| M0005-000046 | INCONCLUSIVE → INCONCLUSIVE | Please play again and publisher logo; no title/menu through 3010 frames with delayed Start. |
| M0005-000049 | INCONCLUSIVE → PASS | Title at 600, scenario menu at 1200. |
| M0005-000056 | INCONCLUSIVE → PASS | Japanese new/continue menu at 1200. |
| M0005-000058 | INCONCLUSIVE → PASS | Japanese new/continue menu at 600. |
| M0005-000070 | INCONCLUSIVE → PASS | Japanese scenario menu at 1200. |

## Interpretation and limits

Ten gains are verification promotions, not core repairs. The two CNROM targets show player movement, jumping and landing with exact frame identity to passing siblings at frames 545, 565, 585, 615. Title anomalies remain open cosmetic/modified-ROM issues; titles were not repaired. Just Breed obsolete translation reaches name entry after Start and A; no evidence its malformed menu text is a hardware defect. Its title/name-entry qualify as a startup milestone. Smash Ping Pong remains graphics-failed. Romance II hacked image remains rejected: 192077 total bytes, 332227 bytes shorter than complete 524304-byte sibling; no unsafe bypass. Remaining MMC5: two demos need intended output reference; Ganbare green screen; L'Empereur alternate stalls at KOEI; malformed Romance II. MMC1 targets not yet retested. No physical hardware, full resweep, GUI/manual or LTO verification. No speculative core changes.

## Regression verification

All 60 ROM-free tests freshly compiled with assertions enabled and executed against fresh O3 core objects; all exited 0. [Regression CSV](CP030_REGRESSIONS.csv). AccuracyCoin SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`, 6000 NTSC frames, Start 301–305: final SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact established 147/147 reference. No other diagnostic verdict changes. No ROMs, BIOS or raw frames packaged.
