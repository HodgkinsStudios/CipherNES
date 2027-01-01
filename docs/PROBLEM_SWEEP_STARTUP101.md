<a id="startup101-two-dragon-ball-conversions-verified-bank-latch-and-helper-ram-requirement"></a>
# Two Dragon Ball conversions: verified bank-latch and helper-RAM requirement

These two intact archived versions of Dragon Ball: Shen Long no Nazo are incompatible with the standard Bandai board described by their header. In both strict cold-start traces, the game calls an unmapped helper at $7000; the processor sees open bus and never reaches the title. The supplied helper expects a 32 KiB PRG-bank latch at $4800 and an 8 KiB CHR-bank latch at $4810. Neither the FCG nor LZ93D50 decoding documented for mapper 16 has this wiring. In isolated tests, supplying the helper and PRG switch without the CHR switch gave wrong graphics; providing all three produced a recognizable Dragon Ball title and the illustrated opening with Goku and Bulma. Twelve sampled video frames matched a distinct working conversion through frame 1500. This is evidence about the stated cartridge hardware, not a conclusion about all vintage copier systems or the retail Japanese game, and not a physical-console or whole-game test.

The default remains strict. Only the two exact supplied images (164368 and 268216 bytes respectively), identified by their complete SHA-256, can opt into 512 bytes of helper RAM and two bank latches. The original input is not modified. File and memory loading and renamed files must agree. The separately truncated b2 input does not qualify. Neither workaround counts as an unassisted PASS.

[Trace matrix, independent audiovisual hashes and controls](STARTUP101_PROOF.json).
