<a id="ciphernes-startup003--german-popeye-reset-path-damage"></a>
# German Popeye reset-path damage

The two exact German Popeye variants listed in [the evidence](STARTUP003_POPEYE_DAMAGE.json) remain blank with ordinary input. Their complete 16 KiB program and 8 KiB graphics payloads are identical to each other; the second has different archival header/tail bytes. Graphics match the verified English control byte-for-byte.

The reset vector points to $C649 on all three images. The English six-character PLAYER field immediately precedes it, at $C643–$C648. The seven-character SPIELER replacement overflows onto $C649: the final R tile index replaces the one-byte SEI with a three-byte unofficial instruction, consuming the following CLD and LDA opcodes as operands. The remaining byte stream branches into table data (or BRK from the other path) and reaches the IRQ/BRK vector in the pre-title CPU trace. The other 60 bytes differing from the English program are separate game text data, not an alternate startup program.

On private evidence controls, changing only that reset opcode to the known original one-byte instruction restores a readable German title with SPIELER menu and a normal Start-to-stage transition. Replacing it with a one-byte NOP is an instruction-width control and likewise reaches the translated menu. All original bytes except that reset byte are retained. The visible menu remains in German; diagnostic controls are not a clean translation release. Neither control is counted or packaged. The two unchanged archival images are **BAD_ROM** because actual startup program damage is isolated, not because of an emulator hang or an archive filename tag.

## Four-byte Mafat Conspiracy program deficit

The hash-matched [Mafat Conspiracy evidence](STARTUP003_MAFAT_DAMAGE.json) locates four missing bytes inside the physical 128 KiB program region. The exact unchanged cartridge is 262,156 bytes rather than 262,160 and fails its normal load. Three same-game passing archive identities match the first 25,777 program bytes at the normal prefix boundary and the full 24-byte tail including vectors at a displacement of four bytes early. The graphics comparison at that same early boundary matches at least 130,156 of 131,072 bytes and fewer than 33,000 at the header's nominal boundary. This supports missing program data, not simply optional trailer data. No substitute or reconstructed ROM is counted, and no exact missing-byte values are asserted.

**10,042 PASS, 358 BAD_ROM, 383 unresolved** (11 graphics, 3 load, 369 inconclusive), out of 10,783. The title scope is not full playability.

## CPU JAM accuracy candidate

The generic NMOS 2A03 JAM opcodes now keep the CPU halted until reset; previously CipherNES treated them as inert instructions. Initial read cycles expose the next PC, then $FFFF, $FFFE twice and persistent $FFFF, matching all 36 sampled cases from the published NES 6502 SingleStepTests corpus. The staged phase is serialized in otherwise unreachable values of existing CPU state fields, preserving the fixed byte layout for other states and paired Vs. snapshots. Older builds should not be used to restore a new active-JAM state.

The ROM-free test compares predicted and actual bus addresses, verifies NMI/IRQ cannot resume execution, checks all 12 opcodes across 12 save-state cut points, verifies the rest of the system keeps clocking, and checks both reset recovery and an active-JAM whole-bus round trip. It failed against STARTUP002 and passed against the isolated candidate. [Test evidence and reference file hashes](STARTUP003_JAM_EVIDENCE.json). This generic behavior correction is not a compatibility workaround and does not turn any damaged game into a pass.

## Krusty’s Fun House [b2] program and graphics deficit

The unchanged hash-matched original is 512 bytes short, with no trainer declared. In two separately identified booting archive controls, an unambiguous 512-byte final program block includes vectors; that exact block in the original ends 17 bytes before its required boundary, followed immediately by both controls’ exact 901-byte graphics prefix. Across the remainder, 129,592 of the available 130,577 graphics bytes match when aligned at that early boundary. Geometry therefore leaves 17 bytes absent from PRG and 495 from CHR in the original. No assumed repair or substitution was made. [Numeric proof](STARTUP003_KRUSTY_DAMAGE.json).

## Rockman [b4] stage-selector startup equivalent

The original splash still has substantially corrupted artwork (26,592 differing pixels compared with the clean original) and is not accepted as a clean title. Ordinary Start nevertheless advances to the genuine six-stage chooser. The exact original’s chooser has modest label artifacts (160 differing pixels across the matched samples). Right selects GutsMan, then a fresh Start opens his authentic boss intro. Three full-frame comparisons after confirmation (760, 810, 900) are byte-identical to the original retail control taking the same route. Holding no input leaves the corrupted title, while a Start-only route leaves the chooser. This is a valid alternate startup milestone, **not** a claim that the corrupted title has been fixed, that the archival filename is mistaken, or that full gameplay was verified. [Exact input/negative controls and frame hashes](STARTUP003_ROCKMAN_EVIDENCE.json).

## Ninja Hattori Kun [b2] damaged cartridge layout

The unchanged image declares no trainer and is 512 bytes below its declared geometry. The 16-byte header's incorrect mapper indication is not used to infer damage: three separately hashed title variants anchor all six program vector bytes and the immediately following 55 exact graphics bytes at a boundary 111 bytes too early. The preceding shifted 1 KiB program sample shares 866 bytes with all three references. Aligning CHR at that location yields 6,367 matching observed bytes, versus 246 from the nominal header boundary and 212 if treating the entire 512-byte deficit as PRG. This independently supports a 111-byte PRG deficit and a 401-byte graphics deficit in the supplied layout; no donor bytes are substituted. [Numeric proof](STARTUP003_NINJA_DAMAGE.json).

## Mortal Kombat 4 [p1][b1] missing final tile

The original has 655,360 bytes; its exact payload prefix of 655,344 bytes equals the separately hash-verified sibling with complete 655,376-byte geometry. The common iNES counts declare 128 KiB PRG and 512 KiB CHR; the original lacks the final 16 bytes, one graphics tile. Those 16 bytes in the sibling are nonzero and are not a copy of the preceding tile. The stock loader independently rejects the original short payload even after recognizing logical mapper 90. This verifies the missing tile without assuming either version's display behavior; the complete sibling remains **INCONCLUSIVE**, not an emulator pass, and no donor tile is substituted. [Numeric proof](STARTUP003_MK4_DAMAGE.json).

## Open sprite-zero clue, no verdict change

Capless Mario and the Bottomless Pit and Hacked Mario Bros share the original polling loop waiting for PPU sprite zero at $8150/$8153/$8155. Two pre-input snapshots per title show the selected sprite tile is fully transparent; audited background overlaps are exactly zero. The matching program in Mario Tank & Sub selects the same tile index, but its own cartridge data supplies eight opaque sprite pixels, three overlapping opaque background pixels at both pre-input samples. This explains why the two copies stall in the observed program path without showing an emulator sprite-hit defect. It is not proof of a damaged archival dump. Both remain open and no hardware special case is added. [Snapshot-derived numeric checks](STARTUP003_SPRITE0_DIAGNOSIS.json).

Verification: 118/118 ROM-free suites (including the new JAM test), 147/147 on freshly rerun AccuracyCoin with exact matches at frames 4,800, 5,400, and 6,000, and the normal desktop executable linked. The entire commercial collection was not rerun.
