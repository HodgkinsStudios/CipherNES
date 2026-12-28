#!/usr/bin/env python3
"""Generate original diagnostic cartridges, not commercial game images."""
import random, sys
from pathlib import Path
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)

def make(name, mapper, chr_banks, code, seed):
    h=bytearray(16);h[:4]=b'NES\x1a';h[4]=2;h[5]=chr_banks;h[6]=(mapper&15)<<4;h[7]=mapper&0xf0
    p=bytearray([0xea])*32768
    # Fixed last 8 KiB window for the ordinary MMC3, and the same physical
    # $E000 entry on NROM. An original 6502 loop writes scroll/mask registers.
    p[0x6000:0x6000+len(code)]=bytes(code)
    p[-6:]=b'\x00\xe0'*3
    rng=random.Random(seed);c=bytes(rng.randrange(256) for _ in range(chr_banks*8192))
    (out/name).write_bytes(h+p+c)

# Reset, disable IRQ/APU, wait for vblank, initialize display. Repeatedly
# sample vblank, increment scroll X, write both scroll latch halves.
program=[
  0x78,0xd8,0xa2,0xff,0x9a,0xa9,0x00,0x8d,0x00,0x20,0x8d,0x01,0x20,
  0x8d,0x15,0x40,0x2c,0x02,0x20,0x10,0xfb,0xa9,0x1e,0x8d,0x01,0x20,
  0xa2,0x00,
  0x2c,0x02,0x20,0x10,0xfb,0xe8,0x8e,0x05,0x20,0xa9,0x00,0x8d,0x05,0x20,
  0x4c,0x1c,0xe0]
make('large-mmc3.nes',4,32,program,0x20261228)
# Same original large CHR fixture but leave scroll stationary. This isolates
# repeated immutable state pages from changing video packet costs.
stationary=program[:28]+[0x2c,0x02,0x20,0x10,0xfb,0x4c,0x1c,0xe0]
make('large-mmc3-static.nes',4,32,stationary,0x20261228)
make('raster-nrom.nes',0,1,program,0x2801)
