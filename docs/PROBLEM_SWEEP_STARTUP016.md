<a id="ciphernes-startup016-physical-startup-and-original-archive-layout"></a>
# Physical startup and original archive layout

The production and test sources are byte-identical to STARTUP015 and the verified STARTUP014 engine. AccuracyCoin 147/147 and native suites 119/119 are carried, not fresh runs for this ledger-only pass.

**10,054 PASS, 467 BAD_ROM, 262 unresolved** (9 graphics, 1 load, 252 inconclusive), of 10,783 exact originals.

- Eleven exact originals are defective, independently of visual classifications. The native 2A03 performs real $FFFC/$FFFD reads and its first instruction fetch from internal RAM (or mirrored PPU register space for Zippy Race). In paired zero and patterned cold profiles the healthy same-title control runs from real cartridge ROM. Each pair independently shares at least 75 distinctive 128-byte program blocks, and neither declares a trainer.
- The Gremlins 2 multicart-labelled input is independently a defective headered archive: ordinary iNES loads from offset 16, while both full chip byte ranges catalogued by MAME are present at offset 528 and the following PRG boundary. The unaltered file enters internal RAM and reports different loaded chip fingerprints. Changing only the prefix flag in a separate diagnostic exposes the two known chips, but it does not establish a working startup, an identified physical PCB, or any title pass.
- Two similar multicart files and three homebrew conditions remain held. The Pac-Mania-labelled file already exposes both complete documented chip ranges, so a mere extra archival tail is not evidence of a defective file. Sprite-zero homebrew has only a verified negative condition; NESmas lacks its expected audio in tested regions; Mouser has changing video and sound but no confirmed authored startup/interaction.

[Exact file identities, real bus observations, chip matches and bounded held tests](STARTUP016_PROOF.json)
