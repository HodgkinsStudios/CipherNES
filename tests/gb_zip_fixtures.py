#!/usr/bin/env python3
"""Make only original synthetic variants; never touch supplied game files."""
from pathlib import Path
import sys,zipfile,struct
root=Path(sys.argv[1]); root.mkdir(parents=True,exist_ok=True)
a=bytearray(Path(sys.argv[2]).read_bytes())
b=a.copy(); b[-1]^=1
def checksum(x):
    x[0x14d]=0
    for v in x[0x134:0x14d]: x[0x14d]=(x[0x14d]-v-1)&255
bad=a.copy();bad[0x14d]^=1
color=a.copy();color[0x143]=0xc0;checksum(color)
unsupported=a.copy();unsupported[0x147]=0x0f;checksum(unsupported)
(root/'raw.gb').write_bytes(a)
with zipfile.ZipFile(root/'multi.zip','w') as z:
    z.writestr('games/first.gb',a,compress_type=zipfile.ZIP_STORED)
    z.writestr('games/second.gbc',b,compress_type=zipfile.ZIP_DEFLATED)
    z.writestr('copy.gb',a)
    z.writestr('bad.gb',bad)
    z.writestr('color.gbc',color)
    z.writestr('rtc.gb',unsupported)
    z.writestr('readme.txt',b'not a game')
with zipfile.ZipFile(root/'onlybad.zip','w') as z:
    z.writestr('bad.gb',bad);z.writestr('color.gbc',color);z.writestr('rtc.gb',unsupported)
with zipfile.ZipFile(root/'corrupt.zip','w') as z:z.writestr('first.gb',a)
p=root/'corrupt.zip';d=bytearray(p.read_bytes());d[30+len('first.gb')+200]^=1;p.write_bytes(d)
with zipfile.ZipFile(root/'single.zip','w') as z:z.writestr('first.gb',a)
# Archive with central filename disagreeing with the local header.
d=bytearray((root/'single.zip').read_bytes());at=d.index(b'PK\x01\x02');d[at+46]=ord('x');(root/'mismatch.zip').write_bytes(d)
with zipfile.ZipFile(root/'too-many.zip','w') as z:
    for i in range(257):z.writestr(f'{i}.gb',a,compress_type=zipfile.ZIP_DEFLATED)
