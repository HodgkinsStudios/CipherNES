<a id="ciphernes-startup066--proved-mismatched-north--south-archive-isolated-the-doraemon-power-on-dependency"></a>
# Proved mismatched North & South archive; isolated the Doraemon power-on dependency

**10,080 verified startup titles/equivalents, 624 proven defective, 79 unresolved** (77 inconclusive, 2 graphics, 0 loader). 78 actionable and 1 explicitly user-deferred.

No production change. STARTUP065 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **North & South (U) [b5].nes**: First 96 KiB after the archive trainer contain the complete 32 KiB PRG and 64 KiB CHR independently recorded for Idol Shisen Mahjong on UNL-2208 CNROM, verified byte-for-byte with the separate working input and both archived physical chip hashes. The remaining 64 KiB are partial North & South graphics (64,797 matching bytes in the expected graphics window); none of the actual North & South program’s 16 full 8 KiB blocks occur anywhere in the original mislabeled file. The stored trainer/container stays uniformly blank and silent, while the two exact supplied independent games show coherent, distinct native opening screens. This proves a wrong-packaged archive for its stated title, not an emulator timeout or a negative verdict on either standalone game.

Doraemon archives M0008-000001, M0015-000020 and M0015-000021 are not classified BAD and are not counted as default passes. Passive warm-clock readouts expose identical early code paths in the physical control and all three conversions; the three conversions remain silent/no-image when that power-on RAM cell takes the other value, while the original recovers. 56 exact replay samples in a single-variable reciprocal lab witness establish conditional authentic title/input behavior, not a guess about general RAM guarantees. Demo Boy II remains user-deferred; see the device deferral register. Diagnostics remain paused. No production changes or new AccuracyCoin claim; existing qualified 147/147 engine is STARTUP065. No raw game files, firmware, media, or GitHub edits.

[Exact proof and evidence hashes](STARTUP066_PROOF.json)
