<a id="ciphernes-startup005-startup-evidence-and-exact-cartridge-reset-defects"></a>
# Startup evidence and exact cartridge reset defects

The production core, native front end, and all existing regression sources are byte-identical to STARTUP004 and STARTUP003. The exact 147/147 AccuracyCoin and 118/118 ROM-free verification applies to the unchanged engine; neither full suite was rerun in this checkpoint.

**10,044 PASS, 369 BAD_ROM, 370 unresolved** (10 graphics, 1 load, 359 inconclusive), out of 10,783 original identities.

## BGColor: intentional display, not a hang

BGColor's original Mapper 0 program disables rendering, samples an ordinary controller once per vblank in the tested interval, and updates the universal background color modulo 64. The no-input image is supposed to be flat. The unchanged program produces the predicted 24 increments in the tested A/B sequence and no extra increment in the direction-only negative control. The expected six-bit palette value matched both CPU RAM and PPU palette on each of 206 steady frames in three runs. Every visible frame in that interval was uniform as intended, for 37,969,920 checked pixels. A separate native Ubuntu frontend run passed a full save-state round-trip. This is a homebrew startup-equivalent PASS, not a claim about a missing title or analog color accuracy. [Source-program and numeric evidence](STARTUP005_BGCOLOR_EVIDENCE.json).

## Bad originals: displaced hardware reset vectors or structurally incomplete cartridge file

Ten originals were independently verified to contain the recognizable vectors and same-lineage cartridge blocks at wrong physical positions. For nine loadable originals the CPU reset address and actual first fetch show the bad mapping; the fresh probe independently witnessed the expected initial fetch for each passing sibling. These are cartridge defects, not verdicts based on a dump tag or the emulator producing a black image. Final Fighty [b1] is additionally 25,797 bytes below its declared iNES layout; its common program blocks are displaced by progressively larger, non-bank-aligned amounts and its genuine same-lineage fixed-bank vectors occur 68,629 bytes after their declared slot. The original is not a coherent mapper-4 cartridge and fails the loader, not a case for relaxing a size check. [Exact per-hash proof](STARTUP005_RESET_DAMAGE.json).

## Still open

Crawlin is the remaining load failure. Its image contains a large PRG payload exceeding the identified 512 KiB FFE board capacity, but no author-confirmed wiring/container or definite corruption has been found. Keep it open. The exact original hacked Simpsons reaches a readable upper logo but also displays corrupted duplicate art and has not yielded a genuine stage under the tested input schedule. Return of Yoda and Unknown Multi Cart 2 react to input but still display substantial pattern corruption. The Matrixz Chess beta advances on Start but remains heavily garbled. Full-length Mortal Kombat 4 [p1][b2] remains uniformly green through both tested 1,350-frame paths. None of these observations is a PASS or a BAD finding. [Bounded replay measurements and journal](STARTUP005_REPLAY_PROGRESS.json).
