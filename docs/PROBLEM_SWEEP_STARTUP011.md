<a id="ciphernes-startup011-boings-original-curved-sprite-intro"></a>
# Boing’s original curved-sprite intro

The emulator sources are unchanged. The independently verified AccuracyCoin 147/147 and native 118/118 results are carried forward because the tested engine is identical.

**10,054 PASS, 413 BAD_ROM, 316 unresolved** (10 graphics, 1 load, 305 inconclusive), of 10,783 original identities.

Boing’s animated intro is the published program’s operational equivalent. The moving figures follow a curved path in both stock RAM initialization controls. Independent bitplane decoding of the exact original CHR, wired sprite palette and documented blue emphasis matched 8,318 of 8,346 eligible foreground pixels across 26 native frames. Wrong positions matched only 442; reading the later sprite table without respecting scanout framing matched 1,916. The native frontend save-state round-trip succeeded. Preserve the 28 residual sampled pixels as a limitation rather than claiming exact output.

The exact Crap Demo Shooter does respond in its sprite-table data, but a corresponding visible player witness was not established. Its verdict remains open. [Animation evidence](STARTUP011_BOING_ANIMATION.json).

The replay journal covers 316 of the 316 still-open originals. Complete bounded runs are not a genuine title outcome by themselves. [Bounded route evidence](STARTUP011_BOUNDED_JOURNAL.json).
