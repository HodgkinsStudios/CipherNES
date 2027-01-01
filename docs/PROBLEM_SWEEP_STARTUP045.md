<a id="ciphernes-startup045--four-proven-cartridge-archive-defects-established-engine-unchanged"></a>
# Four proven cartridge archive defects; established engine unchanged

**10,077 verified startup titles/equivalents, 565 proven defective, 141 unresolved** (138 inconclusive, 3 graphics, 0 loader).

No production change. STARTUP044 is qualified at 147/147 AccuracyCoin (zero skips), 124 native assertion groups and 18 SDL frontend checks.

- **Deadly Towers (U) [b1].nes**: This exact 128 KiB program is displaced relative to an independently verified same-title conversion, with 112,263 positional differences and fixed reset $A560 instead of $FCFA. On both cold RAM profiles, the whole faulty program reproduces all nine original blank native frames on the healthy board. The reciprocal authentic program in the original-shaped control displays the Deadly Towers title and name-entry sequence and agrees at seven later frame points per profile. This does not rely on a single-page substitution, which produced a different partial logo instead.
- **Commando (U) [hM07][b1].nes**: The 262,160-byte declared image prefix exactly equals the compact patched variant. Its first six 32 KiB PRG pages match verified working Commando; the last two differ by 17,713 and 32,375 bytes. Those two pages alone reproduce all nine blank native frames on the healthy board on each cold RAM profile; restoring them yields the genuine title/menu and first controlled scene with exact nine-frame parity. Classification is for this archive, not for the variant label or its appended bytes alone.
- **Commando (U) [hM07][p1][b1].nes**: This compact variant is byte-identical to the declared 262,160-byte image prefix of the related suspect. Its final 64 KiB, independently isolated from the otherwise authentic Commando program, causes the same reproduced native failure on both cold RAM profiles; substituting only the known-good final 64 KiB yields all nine original title/menu and input-route frames. No original was modified.
- **Chiller (U) [b5].nes**: The entire exact 32 KiB cartridge payload matches Commando PRG bank 0 byte-for-byte, not the first program bank or intended contents of the verified Chiller board. Its original remains blank across nine native snapshots on both RAM profiles; authentic Chiller visibly reaches its own menu and first scene under the same test. This is mislabeled partial foreign-game data, not a compatibility status for authentic Chiller.

No core change. Default unresolved replay samples are observations only. Demo Boy II shows a recognizable surround but repeats surrounding tiles inside its display area; external Game Boy kiosk feed and genuine standby have not been established. Do not promote the isolated Nobunaga II ETROM or Fire Hawk archival transport candidates before their ordinary-loader, cold-start and regression gates. DIAG042 remains paused.

[Exact proof and evidence hashes](STARTUP045_PROOF.json)
