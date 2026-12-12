# CP059 — extended inconclusive verification (local v1.2.3)

CP058 archive and published source independently verified: exact hashes and sizes, both ZIP integrity checks, all 92 checkpoint manifest entries, exact published Git tree 0345c1b6948a0650890c523d4294df40e9cccaf4 (602 files, 15 executable scripts). No remote writes.

- 9,497 → 9,501/10,783 (88.07% → 88.11%); 128 graphics failures, 200 load failures, 69 BAD_ROM, 885 inconclusive. Unflagged 5,507/5,853 unchanged. Four verification-only gains, zero hardware changes.
- All 889 prior unresolved cases joined to CP057 exact-hash runs; 601 static sampled output, 288 dynamic; no identical full ten-sample sequence to a CP057 verified pass.
- Retrieved Mapper_0000 and Mapper_0003 archives, verified archive SHA-256s against Drive, extracted with directory hierarchy intact. 42 exact-original 1,800-frame executions (mapper 3: 22, mapper 0: 20), 75,600 frames, 1,260 native framebuffer SHA-256 samples, all exited 0. Isolated HOME/XDG and original file hashes checked before/after. Existing CP039 input probe; default NTSC, P1 Start 301–305 and 901–905; A 601–605, 1201–1205, 1500–1510; Right 1300–1450. P2 idle.
- Fresh Linux non-LTO binary exact CP058 SHA-256 a6d329364e7b110847af73feb71b15b70ae6e218ad06b0cf89b2979dec2616c8. AccuracyCoin exact ROM 76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622, NTSC 6000 frames Start 301–305 audio drained, framebuffer 5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1, 147/147. Fresh 60 assertion-enabled regressions compiled and executed using same core objects; all exit zero. No new GUI acceptance, save-state migration or LTO run.

## Promotions

- M0000-000778 Jetfire (Macross Hack) [o1].nes: frame 1800, Jetfire named high-score and Push Start at 300; initial shooter gameplay with score 1000 and ship/enemies at 1800.
- M0003-000070 Battle Tank (U) [b1].nes: frame 1560, Mission 1 tank cockpit gameplay; ammunition and heading change after input.
- M0003-000196 Firehouse Rescue (U) [b1].nes: frame 1020, Firehouse Rescue animated title followed by Game Play/Instructions selection menu.
- M0003-000495 Perfect Fit (U) [b1].nes: frame 1680, Completed Fisher-Price Perfect Fit title with Press Any Button to Continue.

Other runs remain inconclusive; no failure or BAD_ROM inferred from inactivity. NEStress displays partial test results (12/14 on PPU test 3), not an accuracy pass. Demos and apparent hack corruption require expected-output or passing sibling comparisons. The prior contact sheets were recovered; they are triage, not native evidence. No new hardware defect isolated; no region override tested. CP060 should prioritize mapper 0/1/2/4 changing-output candidates and targeted controls, then region-specific and static-output diagnostics.

Evidence: [startup](CP059_STARTUP.csv), [queue](CP059_INVESTIGATION_QUEUE.csv), extended JSONL in docs.
