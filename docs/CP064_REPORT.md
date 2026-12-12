# CP064 — MMC1 paired interactive startup and deletion evidence

Parent CP063: 7,657,295 bytes, SHA-256 `5bf1da1a8905e135bf50be24243c1f4430073d821c6073cd5c651e2b9dd75b2d`; Drive metadata matched, checkpoint and source manifests passed, binary unchanged. Both mapper archive parts and all 2,756 exact original hashes verified. No GitHub changes.

27 completed 1,800-frame interactive runs (48,600 frames, 243 framebuffer samples), 17 targets and 10 canonical passing controls, fresh isolated runtime homes. Nine samples per run. Four Skate or Die 2 variants share exact Level 1 introduction and dialogue screens with canonical control M0001-002217 at frames 1200, 1320, 1560, 1800. Earlier screens still corrupt; full gameplay not certified. 13 other target pairs did not achieve exact matching samples; no promotion. [Runs](CP064_PAIRED_RUNS.jsonl), [matches](CP064_PAIRED_MATCHES.json), [input](CP064_PAIRED_SEQUENCE.txt).

All 45 MMC1 LOAD_FAIL images screened against same-title passing controls for a single exact contiguous payload deletion. Twelve candidates, all fresh loader rejections and 12 isolated traced/plain 1,800-frame comparisons (43,200 control frames). Little League Baseball [b3] exact 189456-byte tail deletion, 179 distinctive missing PRG blocks read and 596 missing CHR tiles with both planes read; same declared geometry, dirty original header; no modification of ROM data. Boulder Dash [b7] has 306 absent CHR tiles read by a larger labeled control, but conflicting canonical smaller geometry; retain LOAD_FAIL pending header/board clarification. Other ten lack distinctive accessed missing data in this run. [Candidates](CP064_DELETION_CANDIDATES.json), [traces](CP064_DELETION_TRACES.json).

- Skate or Die 2 - The Search for Double Trouble (U) [b8].nes (M0001-002207): GRAPHICS_FAIL → PASS. Matching four Level 1 intro/dialogue samples after earlier graphics corruption; not full gameplay.
- Skate or Die 2 - The Search for Double Trouble (U) [b9].nes (M0001-002208): GRAPHICS_FAIL → PASS. Matching four Level 1 intro/dialogue samples after earlier graphics corruption; not full gameplay.
- Skate or Die 2 - The Search for Double Trouble (U) [bb].nes (M0001-002210): GRAPHICS_FAIL → PASS. Matching four Level 1 intro/dialogue samples after earlier graphics corruption; not full gameplay.
- Skate or Die 2 - The Search for Double Trouble (U) [bc].nes (M0001-002211): GRAPHICS_FAIL → PASS. Matching four Level 1 intro/dialogue samples after earlier graphics corruption; not full gameplay.
- Little League Baseball - Championship Series (U) [b3].nes (M0001-001566): LOAD_FAIL → BAD_ROM. Exact 189456-byte missing tail, 596 absent CHR tiles and 179 distinct absent PRG blocks actually read; original rejected.

## Baseline

PASS 9,525/10,783 (88.33%), GRAPHICS_FAIL 116, LOAD_FAIL 191, BAD_ROM 81, INCONCLUSIVE 870. 307 known failures, 1,177 active unresolved, 180 more PASS for 90%. Mapper 1 2,507/2,756 (90.97%), 28 graphics, 44 load, 34 BAD_ROM, 143 inconclusive. [Remaining queue](CP064_MMC1_REMAINING.csv). All original identities remain in denominator.

No production changes or hardware repair claims. CP061 147/147 AccuracyCoin and 60/60 regressions inherited, not freshly run; existing v1.2.3/API20/state23 unchanged. No new GUI, PAL/Dendy or full gameplay verification. Next prioritize reproducible 72 MMC1 failures, especially safe metadata fixes, then 143 inconclusive. No ROMs, saves, or firmware included in checkpoint.
