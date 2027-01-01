<a id="ciphernes-startup019-missing-trainer-wrong-chip-geometry-and-cold-interrupt-locks"></a>
# Missing trainer, wrong chip geometry, and cold interrupt locks

The production and test sources are unchanged. AccuracyCoin 147/147 and native regression 119/119 are carried from the same verified STARTUP014 engine.

**10,055 PASS, 482 BAD_ROM, 246 unresolved** (9 graphics, 1 load, 236 inconclusive), of 10,783 exact originals.

- Top Rider [p1] actually executes an uninitialized standard trainer entry. Its entire PRG/CHR payload is byte-identical to a separately archived trainer-bearing version, which executes the supplied bytes rather than zero in both cold RAM profiles. The trainer-bearing version itself still has a separate launch issue and was not promoted.
- Magic Johnson’s Fast Break [b5] contains both exact retail chip payloads but declares a different mapper and swapped program/graphics sizes. The original reads the wrong chip regions and boots into internal RAM. A private header-only test reproduces all eight full-frame canonical samples, including the title and mode menu. The exact original was not changed or called PASS.
- Three Zelda II variants replace the authentic cold reset interrupt-mask instruction with CLI. At the first APU frame interrupt all three enter a normally unused cartridge data area and lock after actual $F2 fetch. Both verified passing references continue normally. Two power profiles per file and a one-byte isolated diagnostic show the same cause; a repaired title is not claimed.
- Graphics holds are better separated. Chess v0.0, Jumpy Demo, and Crap Demo Shooter issue numerous active-display video stores that can interfere with real PPU fetching. The Simpsons 4 and Return of Yoda cases did not show active-display PPUDATA writes on the same bounded trace, so the old-demo explanation does not apply to those measured routes. No authentic demo was declared corrupted merely because of its programming assumptions.

[Verified numeric evidence and exact archive identities](STARTUP019_PROOF.json)
