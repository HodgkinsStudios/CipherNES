<a id="ciphernes-startup029--independent-archived-programgraphics-layout"></a>
# Independent archived program/graphics layout

**10,071 verified starts, 499 proven defects, 213 open** (203 inconclusive, nine graphics, one loader). This evidence checkpoint does not change the production core. STARTUP028 remains the last full native qualification, with exact 147/147 AccuracyCoin and no skips.

- **Dragon Warrior III (U) [b3][o1].nes**: The official physical NES-SUROM cartridge contains 524,288 PRG bytes and CHR RAM. In this exact dump every one of the 262,144 declared program bytes matches only the first half of that independently identified physical chip. The 128-byte trailer is not its distinct remaining half. A physical-header-only control fails on missing bytes, and the complete unchanged control reaches the authentic startup; mapper changes cannot recreate missing program data.
- **Skate or Die 2 - The Search for Double Trouble (U) [b5].nes**: Verified physical NES-SLROM uses 256 KiB PRG plus 128 KiB CHR. This malformed original has a full overall length but substitutes a CHR page for a PRG page and inserts 16 exact PRG pages into storage where the authentic graphics chip belongs. Giving the exact original the correct physical header alone still leaves it blank, while the unchanged chip-matched control opens normally. The failure is in the stored payload layout, not merely the mapper number or dump label.

Other normalized board descriptors are not verdicts. An experimental WAIXING-PS2 metadata profile and ongoing hardware-signal observations are attached separately; neither changes qualified source or compatibility. DIAG042 remains separately saved and paused at 17 open.

[Physical-chip proof and numeric receipts](STARTUP029_PROOF.json) · [Independent MAME catalog](https://raw.githubusercontent.com/mamedev/mame/master/hash/nes.xml)
