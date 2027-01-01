<a id="ciphernes-startup028--physical-mapper-57-reset-and-archive-layout"></a>
# Physical mapper-57 reset and archive layout

**10,071 verified starts, 497 proven defective exact images, 215 open** (205 inconclusive, 9 graphics, 1 loader).

The only shipping core change is power-on bank selection for hardware mapper 57. Both $8000 and $C000 slots mirror bank 0 at reset. It is a PCB-level behavior, not a conditional tied to a ROM name or checksum. New red/green regression verifies actual mapped offsets, state restoration, and an adjacent mapper control. Neither unverified register/dip changes nor other header experiments are incorporated.

- **Paaman - Enban wo Torikaese!! (J) [b1].nes**: The exact archive has a zero-sized iNES header and a 131,072-byte unrelated/stale block between the authentic IREM-G101 PRG and CHR chips. Both actual chips were independently fingerprinted against the complete working image, but the normal contiguous geometry would read the inserted block as the graphics chip, disagreeing in 119,840 bytes. Unmodified playback stays blank and the header-only control shows malformed art. This proves an archive container defect; neither good chip is missing, and the game itself is not defective.
- **Ninja Jajamaru - Ginga Daisakusen (J) [b2].nes**: Despite this file’s label, all 131,072 payload bytes match only the first program chip of the independently fingerprinted 262,144-byte Hokkaidou Rensa Satsujin HVC-SMROM cartridge. Its distinct equally large second chip is absent. The ordinary unmodified original stays blank while the complete matching two-chip image displays its startup normally. This is a mislabeled, incomplete physical image, not a failure of the actual Ninja Jajamaru title.
- **54-in-1 (Game Star - GK-54) [p1][!].nes**: The exact original file has matching known PRG/CHR chips for the physical BMC-GKA mapper 57. The corrected generic reset now mirrors bank zero across both 16 KiB slots, as independent implementations do; the former mapper placed bank one in the reset-vector slot. The original reaches the readable 54-in-1 selector, accepts genuine Start, draws Battle City and enters its opening stage. The ordinary filename and unrelated-name in-memory routes agree; the native frontend confirms the menu and save-state round trip.

The independent native Ubuntu build, 124 existing assertion groups, focused mapper-57 red/green control, 18 virtual SDL desktop checks, and fresh AccuracyCoin **147/147, zero skipped** passed. The entire native AccuracyCoin scoreboard frame and result RAM match STARTUP024. DIAG042 is paused and preserved at 17 open.

[Exact original receipts](STARTUP028_PROOF.json)
