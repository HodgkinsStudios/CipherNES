<a id="startup087-peachs-nightmare-beta-fixed-bank-nrom-identification"></a>
# Peach's Nightmare beta: fixed-bank NROM identification

The original beta now reaches its legible Peach's Nightmare: No Mercy preview title, 1/2-player menu, and playable first level. A stale RAMBO-1 upper mapper nibble misdescribes a 32K fixed PRG/8K CHR board; the working sibling has the identical trainer and reset-vector set, and a reciprocal wrong-board control loses the picture just like the original. Native file and memory video/audio match the one-byte NROM header control at 16 samples through frame 3,000; desktop matches too.

The private NROM and sibling traces span 34 million PPU ticks each with no cartridge-register writes. The beta retains every trainer, PRG and CHR byte; a SHA-256 guard excludes every unrelated ROM.

147/147 in strict and optional-unlisted modes; 122 native and 26 SDL checks passed. [Per-image evidence](STARTUP087_PROOF.json).
