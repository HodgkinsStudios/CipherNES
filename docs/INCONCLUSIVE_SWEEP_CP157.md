<a id="cp157--continued-extended-passive-startup-sweep"></a>
# Continued extended passive startup sweep

Parent CP156 SHA-256 `c9d14d63e93212b6f72a8865c058f952ab4ebbf394959a1902817d728985a103` matched the recorded checksum; original archive extracted successfully. All 381 remaining hashes were retrieved from existing local mapper archives, including reassembled MMC1/MMC3 parts. Native GNU C++17 headless build used `-O3 -DNDEBUG -march=native -fomit-frame-pointer`, producing the identical CP156 probe SHA-256 `84d2b40f6a1ccf5071dc418104c9844ff73a5ae8f8d830ae7d24658bb766e626`. Four sweep workers; same no-input 30-emulated-second protocol; additional reference probes used the same executable. No core changes.

## Completed evidence

146 validated full runs, 2482 framebuffer samples, 104 identical uniform, 2 changing uniform, 40 nonuniform. Nine new PASS, all with 17/17 exact sampled framebuffers versus six hash-verified passing references (five associated with new PASS verdicts):

| Original | Reference | Result |
|---|---|---|
| Ultima - Exodus (U) [b1].nes | M0001-002573 | 17/17 exact |
| Ultima - Exodus (U) [b3].nes | M0001-002573 | 17/17 exact |
| Batman 3 [p1][b1].nes | M0004-000148 | 17/17 exact |
| Batman 3 [p1][b3].nes | M0004-000148 | 17/17 exact |
| Batman Returns (U) [b1].nes | M0004-000158 | 17/17 exact |
| Batman Returns (U) [b2].nes | M0004-000158 | 17/17 exact |
| Bram Stoker's Dracula (U) [b1].nes | M0004-000217 | 17/17 exact |
| Bram Stoker's Dracula (U) [o1].nes | M0004-000217 | 17/17 exact |
| Hissatsu Shigoto Nin (J) [b1].nes | M0004-000753 | 17/17 exact |

Ultima Exodus [b4] has 8/17 identical samples, and the other nine differ by 28 pixels at the right edge; Dracula [b2] has 15/17 exact and two samples differ by 1,368 pixels during the intro logo. Both retain INCONCLUSIVE pending targeted confirmation. Fire Emblem [hM04][b1] matches 8/17 original mapper-10 reference frames; remaining differences warrant investigation. Zoids 2 variants show advancing narrative but no definitive title by 30 seconds. All other completed results remain INCONCLUSIVE; no automatic status promotion, no original modifications. 4 incomplete/invalid runs require retry and 231 not started; neither counts. Sweep window 407.62 seconds (launch to stop, including reference comparison overhead, excluding extraction and build). Cumulative 409/644 (63.51%); 235 pending. Current compatibility: 9,794 PASS, 85 GRAPHICS_FAIL, 115 LOAD_FAIL, 634 INCONCLUSIVE, 155 BAD_ROM; 10,783 total. 90.83% overall and 92.15% excluding confirmed damaged. Full accuracy, regressions and desktop build not rerun. Resume-tool regression passed.

[Per-ROM evidence](INCONCLUSIVE_SWEEP_CP157.csv) · [Frame hashes](CP157_PASSIVE_FRAME_HASHES.csv) · [Target manifest](CP157_PASSIVE_TARGETS.csv) · [Reference comparisons](CP157_REFERENCE_COMPARISON.csv).

No ROMs, firmware, raw captures or build objects packaged. Continue only remaining untested hashes using the existing resumable runner.
