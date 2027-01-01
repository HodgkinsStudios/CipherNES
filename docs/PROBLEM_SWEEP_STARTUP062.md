<a id="ciphernes-startup062--verified-simpsons-title-graphicsprogram-defect-confirmed-demo-boy-ii-is-external-kiosk-firmware"></a>
# Verified Simpsons title graphics/program defect; confirmed Demo Boy II is external kiosk firmware

**10,079 verified startup titles/equivalents, 619 proven defective, 85 unresolved** (83 inconclusive, 2 graphics, 0 loader).

No production change. STARTUP047 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **Simpsons 4 (Swamp Thing Hack).nes**: STARTUP062: The exact archive replaces the title background graphics used by the unchanged program’s required PPU sprite-zero hit. Native logical/pin observations show 56 opaque marker opportunities and no nontransparent background overlap, so the title raster is doubled and stays in the hit wait despite ordinary Start in both cold profiles. The licensed control has 17 overlaps and its normal hit at scanline 89 dot 132. An isolated (not distributed) restoration of a single physical CHR plane row allows the archive’s unchanged code to compose the intended single Bart title and advance to its story through the standard controller path. A reverse control removing the contributing graphics on the licensed input reproduces zero overlaps and no status hit in both cold profiles. This proves a content defect in this exact archival release, not who introduced it, that the dump itself is inaccurate to its source, that the licensed game is bad, or that a later hack version is affected.

Demo Boy II [p1] contains the exact 8 KiB kiosk PRG (duplicated in the archive) and border CHR listed by MAME and identified independently on physical hardware, despite its ordinary NROM header. The intended source is a wired Game Boy feeding separate video buffers into an integrated display unit. This is not a bad dump and the stand-alone NES raster is not success; keep it open with that prerequisite. B00DaW, Yoda, Nintendo test layouts and other unresolved archival variants have no additional verdict in this checkpoint. These are evidence and documentation changes only; no new AccuracyCoin run or core changes. DIAG042 remains paused; no GitHub writes.

[Exact proof and evidence hashes](STARTUP062_PROOF.json)
