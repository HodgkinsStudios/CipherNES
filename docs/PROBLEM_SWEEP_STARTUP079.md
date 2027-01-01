<a id="ciphernes-startup079--identify-a-complete-mislabeled-dragon-buster-ii-dump-without-changing-emulation"></a>
# Identify a complete mislabeled Dragon Buster II dump without changing emulation

**10,089 verified startup titles/equivalents, 629 proven defective, 2 hardware-incompatible, 63 unresolved** (56 inconclusive, 7 graphics, 0 loader). 62 actionable and 1 explicitly user-deferred.

No production change. STARTUP078 is qualified at 147/147 AccuracyCoin (zero skips), the qualification evidence listed in this checkpoint.

- **Dragon Buster II - Yami no Fuuin (J) [hFFE].nes**: The original is a mislabeled standalone dump, not a defective Dragon Buster II cartridge design. Excluding its unflagged 512-byte prefix, the entire 196,608-byte body including the archival tail exactly equals the different Jewelry Multi Cart [p1] file. The first 98,304 program bytes have only three differences from the physical Dragon Ball 3 chip, and there are two complete Magic Jewelry graphics-chip copies. None of the 24 distinct 8 KiB banks of the documented genuine Dragon Buster II PRG+CHR match anywhere; none of 188 varied 1 KiB reference windows match either. All four unchanged ordinary loads (file and memory; both RAM fills) remained one color with zero PCM through frame 1,050. A known-good complete Dragon Buster II chip pair produced its title and overworld. This verdict applies to the mislabeled hash only; the Jewelry multi remains open.

No other dispositions change. The Jewelry Multi Cart remains open: having the same body as a mislabeled file does not prove that the multi itself was wrong. The Booby Kids [b4] mixture is not a new bad verdict. Stars SE’s exact-hash opt-in mode remains documented, OFF by default; normal strict mode and full STARTUP078 qualification are retained. No emulator code changed. The demo kiosk is still deferred; DIAG042 remains separate.

[Exact proof and evidence hashes](STARTUP079_PROOF.json)
