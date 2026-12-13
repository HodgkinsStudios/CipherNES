#!/usr/bin/env python3
"""Replay early Litewall authored palette transformations against probe CSV.
Exact ROM hashes required. Digital sample centers only; no analog/edge fidelity claim.
"""
import csv, hashlib, pathlib, sys

def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
# Source: original v3 binary $8514-$8690, sequence of absolute RAM transfers.
SPIRAL=[0x38,0x39,0x3a,0x3b,0x3c,0x3d,0x3e,0x3f,0x37,0x2f,0x27,0x1f,0x17,0x0f,0x07,0x06,0x05,0x04,0x03,0x02,0x01,0x00,0x08,0x10,0x18,0x20,0x28,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x2e,0x26,0x1e,0x16,0x0e,0x0d,0x0c,0x0b,0x0a,0x09,0x11,0x19,0x21,0x29,0x2a,0x2b,0x2c,0x2d,0x25,0x1d,0x15,0x14,0x13,0x12,0x1a,0x22,0x23,0x24,0x1c,0x1b]
HASH={2:'2e46679309c8c5b696e31f1be374ff973c5efbbe72ae4c622ddc989b4bad8979',3:'e5cb07617aa7902fc721507a1f7b682cf04ddfd66f5ad9575f1ba1536e1e2c44'}
TABLE=[v for v in range(64) if v%16<=12] # exact $86D3 table, confirmed below

def run(n,rom,a,b):
 assert sha(rom)==HASH[n]
 # Palette table is sequential 0..12, 16..28, 32..44, 48..60, omitting invalid hues.
 if n==3: assert rom.read_bytes()[16+0x6d3:16+0x6d3+52]==bytes(TABLE)
 assert a.read_bytes()==b.read_bytes(), 'neutral versus right-held output differs'
 rows=list(csv.DictReader(a.open()));assert len(rows)==650
 p=([15,11,33,48]+[0]*60) if n==2 else [15]*64
 c=22 if n==2 else 0; idx=0; tick=0; ram_checks=0; center_checks=0; transitions=0; fails=[]
 assert bytes(p).hex()==rows[1]['palette_ram'] and int(rows[1]['counter'])==c
 for row in rows[2:]:
  f=int(row['frame']);prev=p[:]; c=(c+1)&255
  if n==2:
   if c%4==0:p[8:15]=p[9:16];p[15]=(p[15]-1)&255
   if c%16==0:p[1:8]=p[:7];p[0]=(p[0]+1)&255
  else:
   tick+=1
   if (tick>>8)&1:
    if c%8==0:p[1:]=p[:-1];p[0]=p[63] # $84F1 copies after the shift
   elif c%2==0:
    for dst,src in zip(SPIRAL,SPIRAL[1:]):p[dst]=p[src]
    p[SPIRAL[-1]]=TABLE[idx];idx=(idx+1)%52
  assert int(row['counter'])==c and bytes(p).hex()==row['palette_ram'],(n,f,c,row['counter'])
  if n==3:assert int(row['index'])==idx and int(row['lo'])==tick%256 and int(row['hi'])==tick//256
  ram_checks+=64;transitions+=p!=prev
  # At API return the displayed frame uses the prior NMI palette data.
  expected=[v&63 for v in prev]
  if n==2:
   expected=expected[:16]+[prev[9-(x+y)%2]&63 for y in range(6) for x in range(8)]
  actual=[int(row['center_codes'][i:i+3],16) for i in range(0,len(row['center_codes']),3)]
  if actual!=expected:fails.append((f, sum(x!=y for x,y in zip(actual,expected))))
  else:center_checks+=64
 print(n,ram_checks,center_checks,transitions,len(fails),fails[:12],sha(a))
 assert not fails and ram_checks==center_checks==41472
 return n,ram_checks,center_checks,transitions,fails
if __name__=='__main__':
 root,private=map(pathlib.Path,sys.argv[1:3]);
 for n in (2,3):run(n,root/f'litewall{n}.nes',private/f'lite{n}_0/probe.csv',private/f'lite{n}_1/probe.csv')
