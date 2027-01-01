<a id="ciphernes-startup063--physically-authenticated-vs-castlevania-archive-has-a-stuck-data-line"></a>
# Physically authenticated Vs. Castlevania archive has a stuck data line

**10,079 verified startup titles/equivalents, 620 proven defective, 84 unresolved** (82 inconclusive, 2 graphics, 0 loader).

No production change. STARTUP047 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **VS Castlevania (VS) [b1].nes**: STARTUP063: All 131,072 mapped program bytes in the exact archive equal the physically cataloged Konami mds-cv.u7 program with data bit D3 forced high, changing 74,133 byte positions across all eight banks. Two separate previously passing archive containers have the identical complete authentic payload; it matches the physical EPROM CRC32 and SHA-1 recorded by MAME. Both exact cold runs of the defective copy stay one-color through frame 1,060, while the untouched physical program yields ROM OK and the unmistakable Vs. Castlevania title/credit display under the same standard runner and power profiles. This is device-style archive corruption, not an inference from the bad label or an emulator timeout.

Checked mapped program/graphics integrity using 16 classic stuck-data-line conditions against 239 same-size independently passing local controls. Only the two verified physical Castlevania-related containers identify an exact unresolved payload with all-byte parity under a failed data-line pattern. Other archives are not ruled out defective and no existing verdict or core change is promoted. Arcade pass is only title-stage on the authentic control, no additional palette/coin assertion. Previous private diagnostic pause and 147/147-qualified engine retained.

[Exact proof and evidence hashes](STARTUP063_PROOF.json)
