<a id="startup093-small-nrom-cartridges"></a>
# Small NROM cartridges

Native NES 2.0 NROM file loading now accepts a physical 8 KiB PRG chip (exponent 13, multiplier 1) on standard mapper 0/submapper 0. CPU A13 and A14 are not decoded on those boards: the physical chip repeats four times over $8000–$FFFF. The loader reads the actual 8,192 program bytes and their following CHR data; its second 8 KiB internal view is a mirror, not data read from the file. Geometry is validated before mirroring. No title identification, firmware or cartridge bytes are patched.

Magic Jewelry and Galaxian each matched all 16 framebuffer and cumulative audio digests through 3,000 frames against their independently supplied mirror-layout cartridge. Normal file and anonymous memory loads agreed. Synthetic checks covered 131,072 CPU addresses and 32,768 CHR addresses across four geometries, four truncated payloads, and five unrelated size/board/console negatives. Desktop Magic Jewelry comparisons also matched. A supplied different mapper-4 archive remains unresolved: its container lacks the catalogued 512-byte R192 disk component, despite containing intact original retail cartridge chips. Booting the complete recovered chip layout is not a pass or bad-dump finding for that archive.

No corpus verdict changed. The physical Game Boy kiosk remains deferred and diagnostics DIAG042 remain parked. No disputed candidate profile was added.

[Reproduction evidence](STARTUP093_PROOF.json) · [Board wiring](https://www.nesdev.org/wiki/NROM) · [Header format](https://www.nesdev.org/wiki/NES_2.0).
