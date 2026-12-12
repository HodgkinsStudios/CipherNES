#!/usr/bin/env python3
"""Read-only PRG truncation audit. Reuses CP047 diagnostic-only trace generation.
Requires identical header geometry, full stored prefix and same revision. Distinct
missing 16-byte program blocks must be accessed, not merely present in a control.
No ROM bytes altered; no promotion based solely on a filename or a reset vector.
"""
import csv,hashlib,json,sys,subprocess,os,re,concurrent.futures
from pathlib import Path
from collections import defaultdict,Counter
root=Path(__file__).resolve().parents[1]
romroot,output,work,plain,trace,geom=map(lambda x:Path(x).resolve(),sys.argv[1:]);work.mkdir(parents=True,exist_ok=False)
sha=lambda b:hashlib.sha256(b).hexdigest()
rows={r['sha256']:r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())}
assert sum(r['status']=='LOAD_FAIL' for r in rows.values())==219
paths={}; complete=defaultdict(list)
for p in romroot.rglob('*'):
 if not p.is_file():continue
 b=p.read_bytes();h=sha(b)
 if h not in rows:continue
 assert len(b)==int(rows[h]['size_bytes']);paths[h]=p
 if b[:4]==b'NES\x1a' and len(b)>=16 and (b[7]&12)!=8 and b[4] and len(b)==16+512*bool(b[6]&4)+b[4]*16384+b[5]*8192:complete[sha(b[16+512*bool(b[6]&4):])].append(h)
assert all(h in paths for h,r in rows.items() if r['status']=='LOAD_FAIL')
records=[];jobs=[]
for x in csv.DictReader((root/'docs/CP045_BAD_ROM_AUDIT.csv').open()):
 h=x['sha256'];r=rows[h]
 if r['status']!='LOAD_FAIL':continue
 rec=dict(stable_id=r['stable_id'],sha256=h,filename=r['original_filename'],missing_prg=x['missing_prg'],missing_chr=x['missing_chr'],control_sha256='',control_tail_sha256='',distinct_missing_blocks='',distinct_accessed_blocks='',distinct_accessed_bytes='',frames='',frame_sha256='',original_exit='',original_diagnostic='',geometry='',status='LOAD_FAIL',reason='outside exact-prefix PRG scope');records.append(rec)
 if not int(x['missing_prg']) or not x['matching_complete_control_sha256']:continue
 b=paths[h].read_bytes();off=16+512*bool(b[6]&4);end=off+b[4]*16384
 equiv=set(sum((complete.get(sha(b[o:]),[]) for o in (0,16,528)),[]));rec['reason']='no qualifying control or complete payload equivalent'
 if equiv:continue
 for ch in x['matching_complete_control_sha256'].split(';'):
  if ch not in paths or rows[ch]['status']!='PASS':continue
  c=paths[ch].read_bytes()
  if b[:10]!=c[:10] or not c[16:].startswith(b[16:]) or len(c)!=end+b[5]*8192:continue
  family=lambda n:re.sub(r'\s*\[b[0-9a-z]+\]','',n,flags=re.I).casefold()
  if family(r['original_filename'])!=family(rows[ch]['original_filename']):continue
  retained=set(b[i:i+16] for i in range(off,len(b)-15,16));positions=[i-off for i in range(off+((len(b)-off+15)//16)*16,end-15,16) if len(set(c[i:i+16]))>=4 and c[i:i+16] not in retained]
  rec.update(control_sha256=ch,control_tail_sha256=sha(c[len(b):end]),distinct_missing_blocks=len(positions),reason='requires runtime access to distinctive missing program data')
  if len(positions)>=4:jobs.append((rec,h,ch,positions));break
print('indexed',len(paths),'runtime jobs',len(jobs),flush=True)
def run(job):
 rec,h,ch,pos=job;d=work/h;d.mkdir();(d/'original.nes').symlink_to(paths[h]);(d/'control.nes').symlink_to(paths[ch]);env=dict(os.environ,HOME=str(d))
 p=subprocess.run([str(plain),'original.nes','1','0','/dev/null'],cwd=d,env=env,capture_output=True,text=True,timeout=10);rec.update(original_exit=p.returncode,original_diagnostic=p.stderr.strip())
 if p.returncode!=3 or 'Truncated cartridge payload' not in p.stderr:return
 g=subprocess.run([str(geom),'control.nes'],cwd=d,env=env,capture_output=True,text=True,timeout=10);rec['geometry']=g.stdout.strip()
 if g.returncode:rec['reason']='control mapped bytes mismatch';return
 p=subprocess.run([str(trace),'control.nes','900','4','trace.raw','reads.bin'],cwd=d,env=env,capture_output=True,text=True,timeout=120)
 if p.returncode or not p.stdout.startswith('FRAMES 900 '):rec['reason']='trace incomplete';return
 bits=(d/'reads.bin').read_bytes()[:8*1024*1024];n=sum(any(bits[i:i+16]) for i in pos);nb=sum(sum(bits[i:i+16]) for i in pos);rec.update(distinct_accessed_blocks=n,distinct_accessed_bytes=nb,frames=900,frame_sha256=sha((d/'trace.raw').read_bytes()))
 if n<4 or nb<16:rec['reason']='insufficient distinctive missing PRG accesses';return
 clean=d/'plain';clean.mkdir();(clean/'control.nes').symlink_to(paths[ch]);p=subprocess.run([str(plain),'control.nes','900','4','plain.raw'],cwd=clean,env=dict(os.environ,HOME=str(clean)),capture_output=True,text=True,timeout=120)
 if p.returncode or sha((clean/'plain.raw').read_bytes())!=rec['frame_sha256']:rec['reason']='trace/plain mismatch';return
 rec.update(status='BAD_ROM',reason='matching complete passing same-revision control, exact stored prefix, no complete equivalent, original rejected; >=4 distinctive absent PRG blocks and >=16 bytes accessed; exact trace/plain framebuffer')
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
 for j,_ in zip(jobs,pool.map(run,jobs)):print(j[0],flush=True)
with output.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=records[0]);w.writeheader();w.writerows(records)
print(Counter(r['status'] for r in records))
