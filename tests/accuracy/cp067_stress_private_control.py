#!/usr/bin/env python3
"""Create a private diagnostic-only NEStress control; never distribute or score it as the original."""
import argparse, hashlib
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('original',type=Path);p.add_argument('private_output',type=Path);a=p.parse_args()
assert a.original.resolve()!=a.private_output.resolve()
b=bytearray(a.original.read_bytes());assert hashlib.sha256(b).hexdigest()=='971783427c1c52fcffb93c79a6962b165d4b6859fd6accc44ba78958a1f3c09b'
def patch(addr,old,new):
 i=addr-0x8000+16;assert len(old)==len(new) and b[i:i+len(old)]==old;b[i:i+len(new)]=new
# Wait out both status bits, not just VBlank (read clears bit 7 immediately).
patch(0xab0f,bytes.fromhex('ad022030fb'),bytes.fromhex('20d4b1eaea'))
patch(0xb1d4,bytes(8),bytes.fromhex('ad022029c0d0f960'))
# Y=223: visible pixels 224..231, nametable row 28 at columns 12/13 is transparent.
patch(0xaaee,bytes([200]),bytes([223]))
with a.private_output.open('xb') as f:f.write(b)
print(hashlib.sha256(b).hexdigest())
