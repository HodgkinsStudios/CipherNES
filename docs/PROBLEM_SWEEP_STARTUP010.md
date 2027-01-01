<a id="ciphernes-startup010-rampage-startup-and-cartridge-layout-defects"></a>
# Rampage startup and cartridge layout defects

The engine, frontend and test sources are unchanged. Independently verified AccuracyCoin 147/147 and 118/118 native results are carried from STARTUP003, not freshly rerun.

**10,053 PASS, 413 BAD_ROM, 317 unresolved** (10 graphics, 1 load, 306 inconclusive), of 10,783 originals.

The exact Rampage FFE conversion boots to the true publisher/logo screen. Normal Start reaches the mutant selector; four full frames match the original retail control pixel-for-pixel. The native emulator frontend completed a save-state round-trip. The conversion’s first-city graphics remain visibly incomplete, so only startup is marked PASS.

Three separately SHA-checked original files place the intended RESET code or vector at offsets the selected hardware cannot address at reset: Golgo 13: The Riddle of Icarus [b2], Robodemons [b1], and Vindicators [b2]. Proof uses actual CPU reset reads and fetched instructions, exact authentic boot signatures, and verified independently passing lineage controls. No guessing from old dump labels or loading screen behavior.

Longer Fighting Hero, Jewelry Multi Cart, and translated G.I. Joe routes still show only partial screens. Sky Shark’s executable prefix suggests a copier layout; no BAD finding was made from its 256-byte prefix. GITS’s authored Dendy timing is established and its controls respond, but the tested settled output is still missing expected visual scope. [Per-original numeric evidence and controls](STARTUP010_EVIDENCE.json).
