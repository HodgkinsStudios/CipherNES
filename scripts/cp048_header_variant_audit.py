#!/usr/bin/env python3
"""Compare exact stored prefixes across legacy header variants, without editing ROMs.
The same nominal mapper, PRG size and trainer declaration are required; only
mirroring/battery differences, dirty reserved header bytes, or a CHR count
mismatch when the original lacks PRG bytes are admitted. Runtime access and
control byte identity are required before any BAD_ROM verdict.
"""
import csv,hashlib,re,subprocess,sys,os,concurrent.futures
from pathlib import Path
from collections import defaultdict,Counter
root=Path(__file__).resolve().parents[1]
romroot,out,work,plain,trace,geom=map(lambda x:Path(x).resolve(),sys.argv[1:]);work.mkdir(parents=True,exist_ok=False)
sha=lambda b:hashlib.sha256(b).hexdigest();family=lambda r:re.sub(r'\s*\[b[0-9a-z]+\]','',r['original_filename'],flags=re.I).casefold()
R={r['sha256']:r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())};assert sum(r['status']=='LOAD_FAIL' for r in R.values())==219
paths={};controls=defaultdict(list);complete=defaultdict(list);prefix=defaultdict(list)
for p in romroot.rglob('*'):
 if not p.is_file():continue
 b=p.read_bytes();h=sha(b)
 if h not in R:continue
 assert len(b)==int(R[h]['size_bytes']);paths[h]=p
 if len(b)<16 or b[:4]!=b'NES\x1a' or (b[7]&12)==8 or not b[4]:continue
 off=16+512*bool(b[6]&4);n=b[4]*16384+b[5]*8192
 if len(b)==off+n:
  complete[sha(b[off:])].append(h)
  if R[h]['status']=='PASS':controls[family(R[h])].append(h)
 if len(b)>=off+n and R[h]['status']=='PASS':prefix[b[off:off+1024]].append((h,off,n))
assert all(h in paths for h,r in R.items() if r['status']=='LOAD_FAIL')
records=[];jobs=[]
for h,r in R.items():
 if r['status']!='LOAD_FAIL':continue
 b=paths[h].read_bytes();rec=dict(stable_id=r['stable_id'],sha256=h,filename=r['original_filename'],original_header=b[:16].hex(),control_sha256='',control_header='',missing_prg='',missing_chr='',tail_sha256='',kind='',distinct_missing_blocks='',accessed_blocks='',accessed_bytes='',control_frames='',frame_sha256='',original_exit='',original_diagnostic='',geometry='',complete_prefix_matches='',status='LOAD_FAIL',reason='no admissible header-variant same-revision control');records.append(rec)
 matches=[]
 for o in (0,15,16,17,528):
  for ch,co,n in prefix.get(b[o:o+1024],[]):
   if len(b)>=o+n and b[o:o+n]==paths[ch].read_bytes()[co:co+n]:matches.append(f'{ch}:{o}:{len(b)-o-n}')
 rec['complete_prefix_matches']=';'.join(matches)
 if matches:rec['reason']='declared passing payload prefix exists; may be shorter/incorrect control, no override justified';continue
 if len(b)<16 or b[:4]!=b'NES\x1a' or (b[7]&12)==8 or not b[4]:continue
 off=16+512*bool(b[6]&4);end=off+b[4]*16384
 if len(b)<off+1024 or len(b)>=end+b[5]*8192:continue
 for ch in controls[family(r)]:
  c=paths[ch].read_bytes()
  if b[:10]==c[:10] or b[4]!=c[4] or (b[6]&0xfc)!=(c[6]&0xfc) or r['mapper']!=R[ch]['mapper'] or (b[7]&0x0f)!=(c[7]&0x0f) or (b[5]!=c[5] and len(b)>=end) or len(c)-len(b)<1024 or not c[16:].startswith(b[16:]):continue
  if not any(b[10:16]) and not any(c[10:16]) and b[7]!=c[7]:continue
  if not any(b[10:16]) and not any(c[10:16]) and b[8:10]!=c[8:10]:continue
  if any(complete.get(sha(b[o:]),[]) for o in (0,16,528)):continue
  prg=len(b)<end;start=off if prg else end;stop=end if prg else len(c);retained=set(b[i:i+16] for i in range(start,min(len(b),stop)-15,16));positions=[i-start for i in range(start+((len(b)-start+15)//16)*16,stop-15,16) if len(set(c[i:i+16]))>=4 and c[i:i+16] not in retained]
  rec.update(control_sha256=ch,control_header=c[:16].hex(),missing_prg=max(0,end-len(b)),missing_chr=min(len(c)-end,len(c)-len(b)),tail_sha256=sha(c[len(b):]),kind='PRG' if prg else 'CHR',distinct_missing_blocks=len(positions),reason='requires runtime access to distinctive missing data')
  if len(positions)>=(4 if prg else 16):jobs.append((rec,h,ch,positions,prg));break
print('indexed',len(paths),'jobs',len(jobs),flush=True)
def run(job):
 rec,h,ch,pos,prg=job;d=work/h;d.mkdir();(d/'original.nes').symlink_to(paths[h]);(d/'control.nes').symlink_to(paths[ch]);env=dict(os.environ,HOME=str(d))
 p=subprocess.run([str(plain),'original.nes','1','0','/dev/null'],cwd=d,env=env,capture_output=True,text=True,timeout=10);rec.update(original_exit=p.returncode,original_diagnostic=p.stderr.strip())
 if p.returncode!=3 or 'Truncated cartridge payload' not in p.stderr:return
 g=subprocess.run([str(geom),'control.nes'],cwd=d,env=env,capture_output=True,text=True,timeout=10);rec['geometry']=g.stdout.strip()
 if g.returncode:rec['reason']='control mapped bytes mismatch';return
 p=subprocess.run([str(trace),'control.nes','900','4','trace.raw','reads.bin'],cwd=d,env=env,capture_output=True,text=True,timeout=120)
 if p.returncode or not p.stdout.startswith('FRAMES 900 '):rec['reason']='trace incomplete';return
 raw=(d/'reads.bin').read_bytes();bits=raw[:8*1024*1024] if prg else raw[8*1024*1024:];n=sum(any(bits[i:i+16]) if prg else any(bits[i+j] and bits[i+j+8] for j in range(8)) for i in pos);nb=sum(sum(bits[i:i+16]) for i in pos);rec.update(accessed_blocks=n,accessed_bytes=nb,control_frames=900,frame_sha256=sha((d/'trace.raw').read_bytes()))
 if n<(4 if prg else 16) or nb<16:rec['reason']='insufficient distinctive missing data accesses';return
 clean=d/'plain';clean.mkdir();(clean/'control.nes').symlink_to(paths[ch]);p=subprocess.run([str(plain),'control.nes','900','4','plain.raw'],cwd=clean,env=dict(os.environ,HOME=str(clean)),capture_output=True,text=True,timeout=120)
 if p.returncode or sha((clean/'plain.raw').read_bytes())!=rec['frame_sha256']:rec['reason']='trace/plain mismatch';return
 rec.update(status='BAD_ROM',reason='matching same-revision stored prefix and compatible nominal mapper/PRG/trainer geometry; original rejected; distinctive missing data accessed; exact trace/plain framebuffer')
with concurrent.futures.ThreadPoolExecutor(max_workers=5) as pool:
 for j,_ in zip(jobs,pool.map(run,jobs)):print(j[0]['filename'],j[0]['kind'],j[0]['accessed_blocks'],j[0]['status'],flush=True)
with out.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=records[0]);w.writeheader();w.writerows(records)
print(Counter(r['status'] for r in records))
