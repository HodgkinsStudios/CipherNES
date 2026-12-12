# CP040 — Namco board identification and graphics diagnostics

Parent CP039 SHA-256 `1027a915d3840eceaae795f848a2711e4906939a8fcba581730fed052fd4d1fe`; all ten manifest entries verified. No GitHub or version change. Scope: confirmed failures; preserve all 1,241 inconclusive verdicts.

## Results

9,132/10,783 PASS (84.69%), 140 GRAPHICS_FAIL, 270 LOAD_FAIL, 1,241 INCONCLUSIVE; 1,651 unresolved. Unflagged subset 5,490/5,853 (93.80%). Sixteen exact stored-image metadata repairs (header, length, whole-file CRC and payload CRC guarded). No game program or CHR data modified. No general CPU/PPU timing change. Archive group is not runtime mapper.

| Image group | Repairs | Evidence |
|---|---:|---|
| Dream Master | 5 | Namco 175, readable opening and selection menu; 12/15 control samples each |
| Wagyan Land 3 | 5 | Namco 340, recognizable title/menu; 9–15/15 control samples |
| Famista '92 PAL hack | 1 | Namco 340, explicit PAL only, title/menu; 12/15 control samples |
| Galaxian | 1 | PRG geometry, visible selection/initial alien gameplay; logo remains corrupt, 1/15 control samples |
| Mechanized Attack | 1 | PRG geometry, readable stage advance/map; 5/15 control samples, not full gameplay |
| R.B.I. Baseball | 1 | CHR geometry, title/team selection; 15/15 control samples |
| Orb 3D | 1 | Board metadata, title/gameplay; 15/15 control samples |
| Karate Champ | 1 | Board metadata, title/gameplay; 12/15 control samples |

All 16 original hashes on final build reproduce all 15 sampled trial frames each (240/240). Control match counts are not claims of whole-game or full-payload equivalence. Exact variants, headers, CRCs, hashes and match counts: [startup evidence](CP040_STARTUP_RETESTS.csv). Seven unsuccessful trials rejected, including Heisei Tensai Bakabon and Wagyan Land 2 with later corruption despite improved titles. Other rejected candidates: Duck Hunt, Hyper Mario, Final Fantasy III translation, Power Blade, Wing of Madoola. No blanket Namco remapping.

## Diagnostics

Restored 41 archive groups, 10,245 NES files (10,225 unique hashes). All 156 CP039 graphics identities matched for structure inspection; best same-name sibling comparisons in CP040_STRUCTURE.json are heuristic, not proof of damage. 42 selected failures executed in CipherNES and both provided NESRecomp reference implementations (84 reference executions). Some NROM/FDS conversions and Crystalis prototype show corruption in the comparison cores too. Reference implementations share project provenance; palette/timing/PNG encoding differences preclude raw cross-core hash equality claims. Reference trainer loading is not equivalent to CipherNES, so failed trainer conversions are not evidence of corruption by themselves. 19 conversion traces (17 graphics failures, one passing control, one inconclusive control unchanged) show trainer boundary samples and candidate bus writes; not exact instruction retirement. Trace helper in tests/accuracy/cp040_conversion_trace.cpp. No experimental trainer behavior installed. Crawlin: exact original still rejected (exit 3), complete declared 1 MiB PRG contains 104 unique 8 KiB banks and unequal halves; no supported 512 KiB repetition reduction. Loader history preserved in [load triage](CP040_LOAD_FAILURE_TRIAGE.csv); no fresh full loader sweep.

## Verification and documentation

Fresh Linux build, corrected cartridge TU rebuilt and executable relinked; all 60 assertion-enabled ROM-free regressions freshly compiled and executed in isolated clean directories. 330,000 exact-header near-matches rejected. AccuracyCoin ROM SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`, 6,000 NTSC frames, final framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact historical 147/147 reference. README, all-ROM and unresolved CSVs, Markdown register, dump labels, accuracy, changelog, verification history and docs index synchronized. Rebuilt stale priority table and failure section headings; validator independently derives summaries from exact identity rows. No full compatibility resweep, physical hardware certification, full gameplay, GUI or save-state migration verification. No original ROMs, BIOS or raw frames packaged.
