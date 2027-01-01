<a id="ciphernes-startup002--wagyan-land-3-program-rom-deficit"></a>
# Wagyan Land 3 program-ROM deficit

## Compatibility

Original `M0019-000091` (`32e0ac6ca3b91f6339054ff4ca3866b57e8fefac82327d936e1771cdf1c044d0`) moves **LOAD_FAIL → BAD_ROM**. All comparisons use private original bytes, no substituted file. This classification is for that exact archival image, not the game.

- The regular no-trainer [iNES header](https://www.nesdev.org/wiki/INES) declares 262,144 PRG and 262,144 CHR bytes. Both hash-verified siblings carry that exact data geometry. The original is 524,301 bytes rather than 524,304, and CipherNES independently rejects it before emulation as a short cartridge (diagnostic 3).
- The first 10,688 program bytes match at the ordinary header boundary, which independently anchors the start. The last 125,457 program bytes, including all six interrupt/reset vector bytes, match the closest sibling at a relative displacement of 3 bytes early. The nominal vector offset does not match. A second full-length sibling corroborates the displaced vector bytes.
- The entire 262,144-byte graphics payload beginning at file offset 262,157 equals the closest sibling, and differs from the second sibling by one byte. This places the deficit inside the program region, not in optional trailing padding, CHR truncation or a missing 512-byte trainer. This does not identify the values or precise insertion offset of the missing program bytes.
- [Numeric witness](STARTUP002_WAGYAN_DAMAGE.json). Filename labels were not used as proof. No repaired dump was built, bundled or counted.

## Two mapper-0 startup equivalents

The exact Mario Tank & Sub and Super Grateful Dead Bros 2 images both show a readable 1/2-player menu before input. The Start pulses at frames 301–305 produce the world card at frame 360 and live stage at frame 600; neutral replay remains at the menu. The held-Right branch from 605–653 changes character position and stage presentation at 660, unlike the Start-only branch. The official Super Mario Bros. image is a control, not a replacement. This establishes normal title-equivalent use on the exact original images.

Complete CHR bytes at the observed menu snapshot match each original source. An independent 2-plane tile/attribute decode of 500 rendered background cells (32,000 pixels) matches every sampled native pixel for each hack; the same decode with the official ROM's CHR matches only 9,992 and 13,588 pixels respectively. The repeating menu patterns are therefore in the supplied cartridge art rather than omitted tile data in the tested output. This does not assert original author intent, hardware video equivalence, or full playability. [Replay hashes and controls](STARTUP002_MAPPER0_MENU.json).

Totals: **10,041 PASS**, **352 BAD_ROM**, **390 unresolved** (12 graphics, 7 load, 371 inconclusive), 10,783 total.

## Mapper 252 work-RAM correction

Mapper 252 now exposes populated PRG RAM through the $6000–$7FFF work-RAM aperture. This is independent of its PRG-ROM banks and is disabled for NES 2.0 images declaring neither volatile nor nonvolatile PRG RAM. The new ROM-free test exercises legacy 8 KiB, absent NES 2.0, mirrored 2 KiB, preservation across bank changes and save-state restore. It failed against unmodified STARTUP001 and passed against STARTUP002. CHR and IRQ timing were not changed.

The retained failed and clean San Guo Zhi inputs had identical original/candidate output at frames 60, 120, 180, 300, 360, 450, 600 and 900: 16/16 native frame pairs exact. This is no startup-status promotion for the outstanding case.

Native desktop frontend linked. **117/117 ROM-free checks** and **147/147 AccuracyCoin**, with three exact final reference frames at 4,800, 5,400 and 6,000, unchanged since STARTUP001. The full retail collection was not rerun.
