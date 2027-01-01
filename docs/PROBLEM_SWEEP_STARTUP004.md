<a id="ciphernes-startup004--mechanized-attack-startup-verification"></a>
# Mechanized Attack startup verification

The exact Mechanized Attack [b5] image presents the complete readable Mechanized Attack logo, Start/trigger prompt and credits from cold boot. Across nine no-input frame samples, the original differs from the verified retail control by only 21 of 61,440 native pixels each frame. A regular Start press at frames 301–305 advances both copies to the real “Advance to the next stage!” screen by frame 360. No-input remains on the title, and all matched later samples differ by only 12 pixels. This validates a startup PASS despite the small remaining CHR art differences and does not claim light-gun playthrough, complete art fidelity, or repair of the stored graphics. [Exact inputs and frame hashes](STARTUP004_MECHANIZED_EVIDENCE.json).

**10,043 PASS, 359 BAD_ROM, 381 unresolved** (10 graphics, 2 load, 369 inconclusive), out of 10,783.

## Mega Man Plus v1.0 program truncation

The exact image is 496 bytes short in an iNES layout declaring PRG only and no trainer or CHR ROM. The loader rejects it. Two full-length, passing Mega Man 2 versions independently establish the physical split: 699 or 700 unique 128-byte blocks match at their ordinary early offset; 935 or 939 unique later blocks match only 496 bytes early, through the last bank. All six correctly aligned vector bytes appear at the actual end of the short file. This is a concrete missing program region, not an inferred graphics problem or alternative mapper fix. The archive filename is retained and no bytes from the controls were substituted. [Numerics](STARTUP004_MEGAPLUS_DAMAGE.json).

## Five FDS-derived cart conversions are still open

Through 18,000,000 NTSC master ticks each, the exact cart conversions produced the same passive CPU/PPU trace: 112 PPU NMI edges and 112 matching CPU NMI vector reads, no disk IRQ vector read, no game-window opcode fetch, and no execution of the additional patched callback. Thus the earlier BIOS wait is not an NMI-delivery failure in this observed scope. Do not add an undocumented mapper or fabricate a disk-ready response. The correct medium or conversion convention is not yet established. [Numeric trace](STARTUP004_FDS_TRACE.json).
