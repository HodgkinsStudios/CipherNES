<a id="ciphernes-startup018-bad-vectors-board-matched-post-and-missing-program-data"></a>
# Bad vectors, board-matched POST and missing program data

The production and test sources are unchanged. AccuracyCoin 147/147 and native regression 119/119 are carried from the same verified STARTUP014 engine.

**10,055 PASS, 477 BAD_ROM, 251 unresolved** (9 graphics, 1 load, 241 inconclusive), of 10,783 exact originals.

- Four normal cartridge originals start with a real instruction fetch from unmapped expansion space rather than their cartridge PRG. This survives paired native zero/patterned cold RAM and differs from strongly matched healthy same-title controls. Both the raw vectors and the actual CPU bus observations were checked.
- Quattro Sports V3 [a1] has its last 72 program bytes replaced (including reset vector) and an unrelated trailing region. The independently catalogued PAL plug-through archive, not a stock USA comparator, reaches the genuine four-item chooser on the appropriate PAL configuration. The defective input fetches from an unmapped cartridge address absent from the identified physical board. This closes the earlier uncertainty about possible ordinary RAM on that board; it makes no claim about the complete four-game compilation.
- Both Cobra Triangle bad variants load the same defective PRG despite different trailing data. The actual reset address is correct, but eleven full program chunks are absent relative to a physical USA ROM fingerprint; both remain flat while the healthy stock control draws the real title. These are two exact source identities, one bad PRG payload.
- Vs. Gradius [b1] has an independently confirmed failed original cabinet POST with the same hardware metadata as the healthy comparison. The official retail PRG has two different bytes; CHR matches. Both later draw matching title art in the explicit cabinet configuration, which does not override the actual ROM 1 OUT result.
- Historical Fire Emblem Gaiden conversions remain held: exact stock traces show an actual patched call into empty work RAM but do not determine the intended external startup package or authentic conversion environment. Cosmo Carrier remains held for a possible intentional variant.

[Per-file identities, controls, raw-chip fingerprints, actual bus and POST evidence](STARTUP018_PROOF.json)
