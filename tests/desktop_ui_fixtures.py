#!/usr/bin/env python3
"""Generate original synthetic, minimal BASIC and NSF frontend fixtures."""
import argparse
import struct
from pathlib import Path

p = argparse.ArgumentParser(); p.add_argument('directory', type=Path); args = p.parse_args()
args.directory.mkdir(parents=True, exist_ok=True)
h = bytearray(16 + 16384 + 8192)
h[:4] = b'NES\x1a'; h[4] = h[5] = 1; h[7] = 8; h[15] = 0x23
h[16:19] = b'\x4c\x00\x80'; h[16+0x3ffa:16+0x4000] = b'\x00\x80'*3
(args.directory/'basic.nes').write_bytes(h)
# A no-hint iNES cartridge leaves every accessory selection available.
plain = bytearray(h); plain[7] = plain[15] = 0
(args.directory/'neutral.nes').write_bytes(plain)
n = bytearray(128); n[:5] = b'NESM\x1a'; n[5:8] = bytes([1,12,2])
program = bytes.fromhex('A9018D1540A9308D0040A9008D0240A9088D03406060')
struct.pack_into('<HHH', n, 8, 0x8000, 0x8000, 0x8000+len(program)-1)
n[14:33] = b'UI test soundtrack '
struct.pack_into('<H', n, 110, 16639); struct.pack_into('<H', n, 120, 19997)
(args.directory/'many.nsf').write_bytes(n+program)
