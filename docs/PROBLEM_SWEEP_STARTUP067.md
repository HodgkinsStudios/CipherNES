<a id="ciphernes-startup067--proved-the-complete-jovial-race-archive-has-an-incompatible-declared-startup-envelope"></a>
# Proved the complete Jovial Race archive has an incompatible declared startup envelope

**10,080 verified startup titles/equivalents, 625 proven defective, 78 unresolved** (76 inconclusive, 2 graphics, 0 loader). 77 actionable and 1 explicitly user-deferred.

No production change. STARTUP065 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **Jovial Race (Sachen) [b3].nes**: The exact file declares Super Magic Card mapper 17 and contains all 512 trainer bytes, unlike [b1]/[b2]. The physical mapper format calls for a hard-reset JMP to the first trainer byte, not a subroutine call. On both cold profiles the untouched original executes its first trainer branch, balances its own stack, then unconditionally returns with no caller at master tick 136. Its first return consumes the unchanged power-fill stack, taking instruction execution to $0001 or $0100 at tick 154 (both BRK). The unchanged original was silent and uniformly blank through 1,803 frames; the separate authentic SA-72008 UNIF board starts and shows the actual race title on the same qualified native frontend. This proves the archive is defective as packaged for the declared mapper, without declaring the source disk or another conversion bad.

Dragon Buster II hFFE not classified: two exact Magic Jewelry display data copies and repeated program blocks show unrelated components embedded, but by themselves cannot exclude an intentional historical envelope. Three Doraemon convertible aliases remain open with documented conditional cold RAM startup behavior; Demo Boy II remains user-deferred and valid. Diagnostics remain paused; no new engine or AccuracyCoin claim, no raw media, no GitHub edits.

[Exact proof and evidence hashes](STARTUP067_PROOF.json)
