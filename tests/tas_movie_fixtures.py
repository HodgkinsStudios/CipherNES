#!/usr/bin/env python3
"""Original synthetic pad movies; no third-party ROMs or TAS inputs."""
import sys
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED, ZIP_STORED

root = Path(sys.argv[1])
root.mkdir(parents=True, exist_ok=True)
# ROM reads both joypads in a loop and stores their serial data in CPU RAM.
rom = bytearray(16 + 16384 + 8192)
rom[:4] = b'NES\x1a'
rom[4:6] = b'\x01\x01'
program = bytes.fromhex(
    '78 A901 8D1640 A900 8D1640 A208 '
    'AD1640 4A 2600 AD1740 4A 2601 CA D0F1 4C0180'
)
rom[16:16+len(program)] = program
rom[16+0x3ffa:16+0x4000] = b'\x00\x80'*3
(root/'movie.nes').write_bytes(rom)

# Each row: command, pad 1 (FM2 bit order), pad 2.
rows = [(0, 0x01, 0x80), (0, 0x02, 0x40), (1, 0x04, 0x20),
        (0, 0x08, 0x10), (2, 0x10, 0x08), (0, 0x20, 0x04),
        (0, 0x40, 0x02), (0, 0x80, 0x01), (0, 0xFF, 0)]
header = 'version 3\nemuVersion 22020\nromFilename movie.nes\nport0 1\nport1 1\nport2 0\n'
def fm2pad(bits):
    return ''.join(c if bits & (1 << (7-i)) else '.' for i,c in enumerate('RLDUTSBA'))
def textrows():
    return ''.join(f'|{c}|{fm2pad(p1)}|{fm2pad(p2)}||\n' for c,p1,p2 in rows)
lead = '|1|........|........||\n'
(root/'movie.fm2').write_text(header+lead+textrows())
(root/'binary.FM2').write_bytes((header+'binary 1\nlength 10\n|').encode()+bytes([2,0,0])+bytes(v for row in rows for v in row))
(root/'pal.fm2').write_text(header+'palFlag 1\n'+lead+textrows())
(root/'bad.fm2').write_text(header+'|0|A|........||\n')
(root/'state.fm2').write_text(header+'savestate 0x00\n'+lead+textrows())
(root/'fds.fm2').write_text(header+'|4|........|........||\n')
(root/'truncated.fm2').write_bytes((header+'binary 1\n|').encode()+bytes([0,1]))
(root/'length.fm2').write_text(header+'length 2\n'+lead+textrows()+'ignored tail\n')
(root/'none.fm2').write_text(header.replace('port1 1','port1 0')+'|0|........|||\n|0|.......A|||\n')
(root/'neutral-lead.fm2').write_text(header+'|0|........|........||\n'+textrows())
(root/'active-lead.fm2').write_text(header+textrows())
(root/'active-lead-binary.fm2').write_bytes((header+'binary 1\n|').encode()+bytes(v for row in rows for v in row))
(root/'lead-only.fm2').write_text(header+lead)
(root/'short-length.fm2').write_text(header+'length 3\n'+lead+textrows().splitlines()[0]+'\n')

# Deliberately change both the order of system buttons and pad columns.
keys = 'LogKey:#Reset|Power|#P2 A|P2 B|P2 Select|P2 Start|P2 Up|P2 Down|P2 Left|P2 Right|#P1 A|P1 B|P1 Select|P1 Start|P1 Up|P1 Down|P1 Left|P1 Right|'
def bkpad(bits):
    return ''.join(c if bits & (1<<i) else '.' for i,c in enumerate('ABSTUDLR'))
log = '[Input]\n'+keys+'\n'+''.join(f'|{"R" if c&1 else "."}{"P" if c&2 else "."}|{bkpad(p2)}|{bkpad(p1)}|\n' for c,p1,p2 in rows)+'[/Input]\n'
def bk2(name, h='Platform NES\nCore NesHawk\nGameName movie\n', data=log, mode=ZIP_DEFLATED, extras=None):
    with ZipFile(root/name,'w',mode) as z:
        z.writestr('Header.txt',h)
        z.writestr('Input Log.txt',data)
        for k,v in (extras or {}).items(): z.writestr(k,v)
bk2('movie.bk2')
bk2('stored.BK2',mode=ZIP_STORED)
bk2('wrong.bk2',h='Platform SNES\n')
bk2('state.bk2',extras={'Core.bin':b'synthetic'})
bk2('bad.bk2',data=log.replace('P2 Right','P3 Right'))
bk2('width.bk2',data=log.replace('|.......R|A.......|','|.......|A.......|',1))
bk2('pal.bk2',extras={'SyncSettings.json':'{"RegionOverride":"PAL"}'})
bk2('duplicate.bk2',extras={'other/Header.txt':b'Platform NES'})
bk2('crc.bk2',mode=ZIP_STORED)
p=root/'crc.bk2'
b=p.read_bytes().replace(b'[Input]',b'[InpuX]',1)
p.write_bytes(b)
