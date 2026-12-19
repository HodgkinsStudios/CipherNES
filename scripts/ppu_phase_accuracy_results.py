#!/usr/bin/env python3
"""Parse the exact target ROM's 22 actual page tables, not a different release's source or the old PNG."""
import argparse,hashlib,json,struct
from pathlib import Path
ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('rom',type=Path);ap.add_argument('ram',type=Path);a=ap.parse_args()
bc=a.rom.read_bytes();rb=a.ram.read_bytes()
def ck(ok,msg):
 if not ok:raise ValueError(msg)
ck(hashlib.sha256(bc).hexdigest()=='76081aeafa8e0df857eb7cace90a826cb562282aabed3b42123d5b8bd9a9d622' and len(rb)==2048,'wrong ROM or RAM size')
# First page is the target's actual public menu title. Page table precedes it.
s=bc.find(b'CPU Behavior\xff');ck(s>=60,'table missing');ps=struct.unpack_from('<22H',bc,s-44)
seen=[];skipped_display=0
for k,pc in enumerate(ps):
 i=bc.index(255,pc-0x8000+16)+1
 while bc[i]!=255:
  j=bc.index(255,i);addr,func=struct.unpack_from('<HH',bc,j+1);ck(0x8000<=func<=0xffff,'bad function');i=j+5
  if addr==0x3ff:skipped_display+=1;continue
  ck(0x400<=addr<=0x498,'unexpected result RAM address');seen.append(addr)
 if k<21:ck(i+1==ps[k+1]-0x8000+16,'table transition boundary')
ck(skipped_display==5 and len(seen)==len(set(seen))==147,'unexpected result table geometry')
rs=[rb[x] for x in seen];p=sum(v!=0xff and (v&1)==1 for v in rs);skip=rs.count(0xff)
ck([rb[0x37],rb[0x38],rb[0x3f]]==[len(rs),p,skip],'independent aggregate disagrees with RAM results')
out={'rom_sha256':hashlib.sha256(bc).hexdigest(),'pages':len(ps),'result_rows':len(seen),'draw_only':skipped_display,'pass':p,'fail':len(rs)-p-skip,'skip':skip,'rom_aggregate_total_pass_skip':[rb[0x37],rb[0x38],rb[0x3f]],'result_bytes_sha256':hashlib.sha256(bytes(rs)).hexdigest(),'cpu_ram_sha256':hashlib.sha256(rb).hexdigest()}
print(json.dumps(out,indent=2));ck(p==147 and not skip,'not a perfect result')
