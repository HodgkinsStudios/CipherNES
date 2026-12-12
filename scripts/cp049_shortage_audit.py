#!/usr/bin/env python3
"""Exact original/control prefix audit with runtime confirmation for narrow header and trainer variants.
Usage: cp049_shortage_audit.py ROM_ROOT OUTPUT.csv WORK_DIR PLAIN TRACE GEOMETRY
No payload mutation, no padding, no production loader change. Output only hashes and diagnostic counts.
"""
import csv, hashlib, os, subprocess, sys, concurrent.futures
from pathlib import Path
root=Path(__file__).resolve().parents[1]
romroot,out,work,plain,trace,geom=map(lambda s:Path(s).resolve(),sys.argv[1:]);work.mkdir(parents=True,exist_ok=False)
sha=lambda b:hashlib.sha256(b).hexdigest()
rows={r['sha256']:r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())}; byname={r['original_filename']:h for h,r in rows.items()}; paths={}
for p in romroot.rglob('*'):
 if p.is_file():
  b=p.read_bytes();h=sha(b)
  if h in rows:
   assert len(b)==int(rows[h]['size_bytes']); paths[h]=p
assert all(h in paths for h,r in rows.items() if r['status']=='LOAD_FAIL')
# Selected from byte-prefix scan; exact same-title controls, excluding cross-title matches.
pairs=[("Castlevania II - Simon's Quest (U) [b8].nes","Castlevania II - Simon's Quest (U).nes"),("Castlevania III - Dracula's Curse (U) [b3].nes","Castlevania III - Dracula's Curse (U) [!].nes"),("Mashou (J) [t1][b1].nes","Mashou (J) [t1].nes"),("Super Donkey Kong [p1][b1].nes","Super Donkey Kong [p1][!].nes"),("Boulder Dash (U) [b7].nes","Boulder Dash (U) [b1].nes")]
print('Indexed',len(paths),'exact identities',flush=True)
def run(pair):
 name,control=pair;h,ch=byname[name],byname[control];o,c=paths[h].read_bytes(),paths[ch].read_bytes();assert sha(o)==h and sha(c)==ch and rows[ch]['status']=='PASS'
 off=16+512*bool(c[6]&4);pe=off+16384*c[4];end=pe+8192*c[5]; assert end==len(c) and o[16:]==c[16:len(o)] and bool(o[6]&4)==bool(c[6]&4)
 mp=max(0,pe-len(o));mc=end-max(pe,len(o)); prg=mp>0;start=off if prg else pe;stop=pe if prg else end
 retained={o[i:i+16] for i in range(start,min(len(o),stop)-15,16)}
 pos=[i-start for i in range(start+max(0,(len(o)-start+15)//16)*16,stop-15,16) if len(set(c[i:i+16]))>=4 and c[i:i+16] not in retained]
 rec=dict(stable_id=rows[h]['stable_id'],sha256=h,filename=name,control_sha256=ch,control_filename=control,original_header=o[:16].hex(),control_header=c[:16].hex(),missing_prg=mp,missing_chr=mc,tail_sha256=sha(c[len(o):]),distinct_blocks=len(pos),accessed_blocks='',accessed_bytes='',frames='',original_exit='',original_diagnostic='',geometry='',frame_sha256='',plain_match='',status='LOAD_FAIL',reason='not yet verified')
 # Reject questionable expanded Boulder control; original normal board geometry differs.
 if name.startswith('Boulder'):
  rec['reason']='control is a differently expanded bad-dump layout, not canonical geometry';return rec
 if len(pos)<(4 if prg else 16):
  rec['reason']='insufficient distinctive missing blocks (uniform tail is not evidence)';return rec
 d=work/h;d.mkdir();(d/'original.nes').symlink_to(paths[h]);(d/'control.nes').symlink_to(paths[ch]);env=dict(os.environ,HOME=str(d))
 a=subprocess.run([str(plain),'original.nes','1','0','/dev/null'],cwd=d,env=env,capture_output=True,text=True,timeout=20);rec.update(original_exit=a.returncode,original_diagnostic=a.stderr.strip());
 if a.returncode!=3 or 'Truncated cartridge payload' not in a.stderr:rec['reason']='original rejection not reproduced';return rec
 g=subprocess.run([str(geom),'control.nes'],cwd=d,env=env,capture_output=True,text=True,timeout=20);rec['geometry']=g.stdout.strip()
 if g.returncode:rec['reason']='control mapped bytes mismatch';return rec
 t=subprocess.run([str(trace),'control.nes','900','4','trace.raw','reads.bin'],cwd=d,env=env,capture_output=True,text=True,timeout=180)
 if t.returncode or not t.stdout.startswith('FRAMES 900 '):rec['reason']='trace incomplete';return rec
 bitmap=(d/'reads.bin').read_bytes();bits=bitmap[:8*1024*1024] if prg else bitmap[8*1024*1024:];n=sum(any(bits[i:i+16]) if prg else any(bits[i+j] and bits[i+j+8] for j in range(8)) for i in pos);nb=sum(sum(bits[i:i+16]) for i in pos)
 rec.update(accessed_blocks=n,accessed_bytes=nb,frames=900,frame_sha256=sha((d/'trace.raw').read_bytes()))
 if n<(4 if prg else 16) or nb<16:rec['reason']='insufficient distinctive missing-data accesses';return rec
 q=d/'plain';q.mkdir();(q/'control.nes').symlink_to(paths[ch]);p=subprocess.run([str(plain),'control.nes','900','4','plain.raw'],cwd=q,env=dict(os.environ,HOME=str(q)),capture_output=True,text=True,timeout=180)
 match=p.returncode==0 and p.stdout.startswith('FRAMES 900 ') and sha((q/'plain.raw').read_bytes())==rec['frame_sha256'];rec['plain_match']=str(match)
 if match:rec.update(status='BAD_ROM',reason='exact retained body prefix and actual distinctive missing-data accesses with verified control geometry and matching uninstrumented frame')
 else:rec['reason']='uninstrumented control mismatch'
 return rec
with concurrent.futures.ThreadPoolExecutor(max_workers=3) as ex:results=list(ex.map(run,pairs))
with out.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=results[0]);w.writeheader();w.writerows(results)
for r in results:print(r,flush=True)
