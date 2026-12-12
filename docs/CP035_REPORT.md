# CP035 — Extended inconclusive overdump verification and three-mapper triage

Restored CP034 outer SHA-256 `35d3f42a651f94953e6fc49bd4239aa0e68c450b948c76031833614d6b76fd37`; all 12 inner manifest entries matched. Scope remains 10,783 exact original ROM hashes. 49 promotions, no other verdict changes: 9,043 PASS (83.86%), 223 GRAPHICS_FAIL, 276 LOAD_FAIL, 1,241 INCONCLUSIVE, 1,740 unresolved.

## Results and method

All 31 CP034 remaining matched overdump pairs were tested to 1,800 frames with repeated Start pulses; 28 reached visually verified startup milestones. Three more pairs were retested to 3,600 frames using a delayed Start/A/B sequence (see tests/startup_probe_cp035.cpp). Elysion reaches character creation and gameplay; both Lios variants reach Start/Continue. All 31 now PASS. Newly extracted NROM, UxROM and MMC3 archives matched all 5,555 exact inventory hashes; 674 inconclusive originals scanned. Identified 123 new byte-identical header+declared PRG/CHR pairs with prior PASS siblings (1 NROM, 12 UxROM, 110 MMC3); 154 other trailing-byte images and 397 with declared length present but no match; no shorter legacy declarations observed. Structural evidence alone is not a verdict. All 25 selected new pairs tested to 600 frames, 18 promoted following visual review, seven retained pending longer or VS-specific testing. 98 new pairs remain queued. All 1,360 paired sampled framebuffer comparisons matched over 117 individual ROM executions (some controls reused across pairs); sample cadence 60 frames. See [paired evidence](CP035_PAIRED_STARTUP.csv), [probe hashes](CP035_PROBE_RESULTS.jsonl), [integrity triage](CP035_INTEGRITY_TRIAGE.csv) and [queue](CP035_NEW_PAIR_QUEUE.csv). No ROM alterations, padding or runtime hacks. No proof of full gameplay or damaged ROM classification inferred from equivalent data alone.

## Verification

Used unchanged CP034 compiled core objects and startup probe; source trees compared identical. New diagnostic probe linked against those objects. Fresh AccuracyCoin run: original SHA-256 `76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622`; frame 6000 SHA-256 `5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1`, exact established 147/147 reference. CP032 60/60 regression evidence carried forward, not rerun. CP034 Linux executable carried forward unchanged, documentation synchronized. No GitHub, release, version or production code changes. No fresh full resweep, independent reference emulator, physical hardware, GUI, audio or full-game verification.

## Next

CP036: finish seven newly tested unresolved pairs (including VS Castlevania requiring board/coin input and region investigation), run 98 queued MMC3 pairs, and continue exact-hash structural and reference comparisons for unmatched inconclusive images. Preserve every verdict until evidence justifies change; never infer broken ROM from filename labels or a stalled emulator alone. No commercial ROMs, BIOS or raw framebuffer data packaged.
