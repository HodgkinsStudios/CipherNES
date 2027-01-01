<a id="ciphernes-startup009-original-cartridge-metadata-and-startup-vector-defects"></a>
# Original cartridge metadata and startup-vector defects

The emulator, frontend, and test sources are unchanged. The independently verified 147/147 AccuracyCoin and 118/118 ROM-free results from STARTUP003 are carried forward, not newly measured.

**10,052 PASS, 410 BAD_ROM, 321 unresolved** (10 graphics, 1 load, 310 inconclusive), of 10,783 exact originals.

## Five wrong board declarations

Chu Han Zheng Ba, Dragon Quest II, Rambo, Xing Ji Wu Shi, and Yang Jia Jiang each include more PRG than an NROM board can address while declaring and actually resolving to mapper zero. The stock CPU fetches the bytes at the end of the actual 32 KiB NROM reset window. Each separately verified passing lineage image instead selects a genuine mapper 2 or 245 board and reaches an entry whose vector and 24 matching startup-code bytes remain intact in the defective image beyond that window. The defect is the original file’s board declaration, not a conclusion that its entire PRG is corrupt. No header override or board change was added.

## Missing copier payload or displaced reset code

The incomplete Family Stadium ’87 FFE conversion matches every stored byte of the passing original through the incomplete file’s EOF. The first 512 payload bytes are the intact executable copier trainer, as witnessed by execution at $7003 in the passing counterpart. The actual PRG tail is 512 bytes short after that trainer, including the hardware RESET vector. Do not confuse the missing PRG tail with a missing trainer.

Dragon Warrior III [b1] contains the same independently identified $FFD8 reset handler and six interrupt-vector bytes as the passing counterpart, but both occur 250 bytes beyond the aligned fixed MMC1 power-on window. Stock hardware mapping reads $D5AD from the wrong bytes. The smaller passing variant is a negative control against calling a file bad from PRG bank count alone.

[Per-original hashes, actual reset vectors and controls](STARTUP009_SOURCE_DEFECTS.json). Original data were not changed. Seven representative PAL and Dendy demo replays did not establish intended regional behavior or a title/equivalent verdict. Other less certain board geometry cases and the prior Crawlin board-capacity finding remain open.
