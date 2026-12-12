# CP034 — Inconclusive overdump retests and integrity triage

Restored CP033 outer SHA-256 `be57e2b16a481dbb8aab917758d2aeede240ad70401d155e47f82c8ca652dbc4`; all 11 inner manifest entries matched. No GitHub, release, version or production code changes. Full scope remains 10,783 ROMs, including all dump labels. 27 promotions; 8,994 PASS (83.41%), 223 GRAPHICS_FAIL, 276 LOAD_FAIL, 1,290 INCONCLUSIVE, 1,789 unresolved. All other verdicts preserved.

## Method and evidence

Five restored archive groups (1, 3, 5, 25, 187), 3,586 exact-hash files matched existing inventory. Structural scan of 292 inconclusive originals found 58 legacy iNES images with byte-identical header, trainer (if present), declared PRG and CHR region compared to a prior PASS sibling; 45 further images have trailing bytes without an established match, 189 have declared length present without an established match. No truncated payload established in this subset; header claims do not prove the data is correct. See [triage](CP034_INTEGRITY_TRIAGE.csv).

Ran all 58 target/control pairs (116 original images) with rebuilt CP033 core, NTSC, 600 frames, single Start pulse frames 301–305, isolated runtime directories, exact SHA-256 verification. All 58 pairs matched all five sampled frame hashes (60, 180, 300, 360, 600), 290 paired comparisons. Reviewed frame 600 for a clean identifiable title/menu/equivalent: 27 promoted; 31 kept INCONCLUSIVE because logos, long introductions or ambiguous screens are insufficient. No ROM files modified, no padding, no inference of full-game integrity. [Paired retests](CP034_PAIRED_STARTUP.csv) and [probe results](CP034_PROBE_RESULTS.jsonl).

## Verification

Fresh non-LTO Linux build succeeded. AccuracyCoin original SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; fresh 6000-frame framebuffer SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact established 147/147 reference. CP032 60/60 ROM-free regression evidence carried forward because production source unchanged; not rerun.

## Next steps

Extend the 31 equivalent-payload pairs to 1800–3600 frames with controlled Start/A/B profiles; expand exact header/payload pairing to mapper 0, 2 and 4; compare nonmatching or stalled originals against independent accurate emulator/reference hardware and known-good siblings. Track structural defects separately from compatibility; even cross-emulator failures are not categorical proof of physical corruption. Maintain every hash and existing baseline. No full resweep, audio, manual GUI or full gameplay verification. No commercial ROMs, BIOS or raw frames packaged.
