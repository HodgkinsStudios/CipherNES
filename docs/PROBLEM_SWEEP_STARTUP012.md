<a id="ciphernes-startup012-two-proven-mapper-193-container-defects"></a>
# Two proven mapper-193 container defects

The emulator and tests are unchanged. AccuracyCoin 147/147 and 118/118 ROM-free regressions remain carried from the independently verified identical engine, not newly measured in this source/doc-only pass.

**10,054 PASS, 415 BAD_ROM, 314 unresolved** (10 graphics, 1 load, 303 inconclusive), of 10,783 exact recorded inputs.

- **Deep Dungeon 4 [T-Eng] (M0193-000001)** declares mapper 193 despite uninterrupted writes to all four MMC1 serial register ranges. Both controls execute the same opening write series. One high-nibble-only header correction to mapper 1, in a separate copy containing the same 262,144 payload bytes, restores the DEEP DUNGEON title and the genuine Continue / Create / Delete menu. Native 12 anchored frames matched the known independent English translation byte for byte (737,280 pixels); all original sampled frames were flat.
- **Fighting Hero 1.1 (M0193-000002)** carries a legacy H arrangement instead of the independently catalogued V arrangement. The unchanged chip payload reconstructs the separately catalogued whole NES 2.0 file, matching its published size, CRC-32, MD5 and SHA-1; both MAME chip-level SHA-1s also match. Actual guest rendering writes the title to $2000, then clears $2400. H aliases and erases the title; ordinary CP011 shows only the cursor or a fighter on a blank backdrop. Reset-only diagnostic V keeps them separate and shows the full authentic 1991 title: 17,574 nondominant pixels versus 36 on H. CP011 hardcodes H even on the verified NES 2.0 reference, so a generic explicit-metadata support candidate is separate, unpromoted. A physically measured *different* TC-112 dump starts H: do not force all mapper 193 cartridges to V.

Both BAD grades concern the submitted exact headered container, not a claim that the contained code/graphics are corrupt, and not a PASS for the original hashes. [Numeric evidence](STARTUP012_HEADER_DEFECTS.json).
