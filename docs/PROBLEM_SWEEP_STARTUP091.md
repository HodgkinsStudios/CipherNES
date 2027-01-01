<a id="startup091-documented-mapper-34-mismatch-bio-senshi-dan-archival-conversion"></a>
# Documented mapper-34 mismatch: Bio Senshi Dan archival conversion

The original licensed mapper-140 game is separate and already works. This exact archival mapper-34 conversion writes program-bank numbers 0–3 to $8000, not the $7FFD latch on standard or oversize NINA-001. It also writes independently banked graphics at $7FFE/$7FFF (including banks 16–31 after geometry masking), which BNROM cannot provide. Stock NINA, widened NINA, stock BNROM and a RAM-equipped BNROM with conflicts stayed blank. The RAM-equipped conflict-free BNROM and narrow hybrid produced the wrong title graphics. Only the separately tested wide hybrid showed the authentic Japanese opening, title/START and first-stage scene matching the licensed reference. Hardware-incompatible with the documented mapper-34 boards; not bad data and not a claim about all custom flash devices. No physical-hardware or playthrough claim.

An exact length and complete original SHA-256, never the filename, gates the default-off optional profile. It adds BNROM program switching to NINA and widens the graphics latches for this image only. Original bytes are untouched. The unmodified strict verdict is not a PASS; other cartridges and cartridge-passthrough sessions retain their normal behavior.

[Detailed independent traces, 16 matched video/PCM samples and controls](STARTUP091_PROOF.json).
