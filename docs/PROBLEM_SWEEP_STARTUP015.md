<a id="ciphernes-startup015-demonstrated-graphicsboard-geometry-defects"></a>
# Demonstrated graphics/board-geometry defects

The exact production and test sources remain byte-identical to STARTUP014. AccuracyCoin 147/147 and 119/119 native regressions are carried from that independently verified build and should not be described as freshly rerun for a ledger-only pass.

**10,054 PASS, 455 BAD_ROM, 274 unresolved** (9 graphics, 1 load, 264 inconclusive), of 10,783 exact originals.

- **San Guo Zhi [b1]** contains all the verified comparator’s 128 unique character pages, but not one is in its correct slot. Merely putting the exact existing pages in the verified order restores 15 byte-exact intro/early-route rasters across both RAM profiles (including genuine publisher artwork) with unchanged game CPU/audio traces. On both non-mutating tests the supplied PRG then actually fetches $02 at $A028 from physical PRG page 7; the confirmed fresh control remains responsive. This proves two independent defects rather than a suspected Mapper 252 WRAM issue. The selected original is BAD, not a fake pass based on a changed copy.
- **Seven impossible original NROM descriptions** are now BAD: Flighty Chicken, The Dragon, Dokuganryuu Masamune, R.C. Pro-Am, Rolling Thunder, Romancia, and Valkyrie no Bouken. Native reset and visual traces are paired with real same-title board controls, distinctive program-body matches, and geometry beyond the NROM chip selects. For Flighty Chicken and The Dragon every 1 KiB graphics page matches the respective reference multiset despite the different stored order. Header-only re-tagging trials for three cases still fail and are not published as fixes.
- **Still held**: Jajamaru and Ji Jia have structural leads, not validated normal title results; a graphics rearrangement alone did not restore either. Return of Yoda’s proposed CHR tail addition changed none of 12 captured frames. Crap Demo Shooter’s two exceptionally early register writes ground a cold-start investigation, not a compatibility pass or defective-file verdict.

All classifications are per exact submitted file. [Numerical and visual-hash evidence](STARTUP015_LAYOUT_PROOF.json)
