import csv,hashlib,re,subprocess,sys,os,concurrent.futures
from pathlib import Path
from collections import defaultdict,Counter
# Run from the source root; the base register must be CP046 (233 LOAD_FAIL).
if len(sys.argv)!=7: raise SystemExit('Usage: audit.py ROM_ROOT OUTPUT.csv WORK_DIR PLAIN_PROBE TRACE_PROBE GEOMETRY_PROBE')
rom_root,output,workdir,plain,trace,geometry=map(lambda x:Path(x).resolve(),sys.argv[1:])
R={r['sha256']:r for r in csv.DictReader(open('docs/ROM_STATUS.csv'))}
assert sum(r['status']=='LOAD_FAIL' for r in R.values())==233
sha=lambda b:hashlib.sha256(b).hexdigest(); family=lambda r:re.sub(r'\s*\[b[0-9a-z]+\]','',r['original_filename'],flags=re.I).casefold()
paths={};controls=defaultdict(list); payloads=defaultdict(list)
for p in rom_root.rglob('*'):
 if not p.is_file():continue
 b=p.read_bytes();h=sha(b)
 if h not in R:continue
 assert len(b)==int(R[h]['size_bytes']);paths[h]=p
 if b[:4]==b'NES\x1a' and len(b)>=16 and b[7]&12!=8 and b[4] and len(b)==16+512*bool(b[6]&4)+b[4]*16384+b[5]*8192:
  payloads[sha(b[16+512*bool(b[6]&4):])].append(h)
  if R[h]['status']=='PASS':controls[(family(R[h]),b[:10])].append(h)
print('indexed',len(paths),'complete controls',sum(map(len,controls.values())),flush=True)
work=workdir;work.mkdir(parents=True,exist_ok=False)
records=[];jobs=[]
for h,r in R.items():
 if r['status']!='LOAD_FAIL':continue
 assert h in paths,h
 b=paths[h].read_bytes(); rec=dict(stable_id=r['stable_id'],sha256=h,filename=r['original_filename'],header_hex=b[:16].hex(),actual_bytes=len(b),declared_bytes='',missing_bytes='',control_sha256='',complete_payload_matches='',control_tail_sha256='',unique_missing_tiles='',control_frames='',trace_unique_tiles_read='',control_frame_sha256='',original_exit='',original_diagnostic='',control_geometry='',new_status='LOAD_FAIL',reason='outside aligned CHR scope');records.append(rec)
 if b[:4]!=b'NES\x1a' or len(b)<16 or b[7]&12==8 or b[6]&4 or not b[5]:continue
 off=16+b[4]*16384; required=off+b[5]*8192;short=required-len(b);rec.update(declared_bytes=required,missing_bytes=short)
 if short<1024 or short%1024 or len(b)<off:continue
 rec['reason']='no strict exact-prefix same-revision control'
 equiv=sorted(set(payloads.get(sha(b[16:]),[])+payloads.get(sha(b[528:]),[])+payloads.get(sha(b),[])));rec['complete_payload_matches']=';'.join(equiv)
 if equiv:rec['reason']='complete payload equivalence; investigate geometry';continue
 for ch in controls[(family(r),b[:10])]:
  c=paths[ch].read_bytes()
  if b[16:]!=c[16:len(b)]:continue
  # Only tiles containing nonuniform, distinctive graphics and absent from all retained aligned tiles.
  retained=set(b[i:i+16] for i in range(off,len(b)-15,16));unique=[i-off for i in range(len(b),len(c),16) if len(set(c[i:i+16]))>=4 and c[i:i+16] not in retained]
  rec.update(control_sha256=ch,control_tail_sha256=sha(c[len(b):]),unique_missing_tiles=len(unique),reason='requires runtime reads of distinctive absent tiles')
  if len(unique)>=16:jobs.append((rec,h,ch,unique));break
print('runtime candidates',len(jobs),flush=True)
def run(t):
 rec,h,ch,unique=t;d=work/h;d.mkdir(exist_ok=True);o=d/'original.nes';c=d/'control.nes';o.symlink_to(paths[h]);c.symlink_to(paths[ch]);
 try:
  p=subprocess.run([str(plain),str(o),'1','0','/dev/null'],cwd=d,capture_output=True,text=True,timeout=10);rec.update(original_exit=p.returncode,original_diagnostic=p.stderr.strip())
  if p.returncode!=3 or 'Truncated cartridge payload' not in p.stderr:return
  # 600 frames, Start 120-124 (mode 3). Check output against uninstrumented control.
  p=subprocess.run([str(trace),str(c),'600','3',str(d/'trace.raw'),str(d/'reads.bin')],cwd=d,capture_output=True,text=True,timeout=90)
  if p.returncode!=0 or not p.stdout.startswith('FRAMES 600 '):rec['reason']='control trace failed';return
  g=subprocess.run([str(geometry),str(c)],cwd=d,capture_output=True,text=True,timeout=10)
  rec['control_geometry']=g.stdout.strip()
  if g.returncode!=0:rec['reason']='loaded control payload does not exactly match stored bytes';return
  raw=(d/'reads.bin').read_bytes()[8*1024*1024:]; n=sum(any(raw[i+j] and raw[i+j+8] for j in range(8)) for i in unique);rec.update(control_frames=600,trace_unique_tiles_read=n,control_frame_sha256=sha((d/'trace.raw').read_bytes()))
  if n<16:rec['reason']='insufficient observed distinct missing tile accesses';return
  clean=d/'plain';clean.mkdir(); cc=clean/'control.nes';cc.symlink_to(paths[ch])
  p=subprocess.run([str(plain),str(cc),'600','3',str(d/'plain.raw')],cwd=clean,capture_output=True,text=True,timeout=90)
  if p.returncode!=0 or sha((d/'plain.raw').read_bytes())!=rec['control_frame_sha256']:rec['reason']='diagnostic control framebuffer mismatch';return
  rec.update(new_status='BAD_ROM',reason='same-revision complete control; identical full PRG and available CHR, bank-aligned missing tail; >=16 unique absent pattern tiles accessed (both planes), no equivalent complete payload; original rejected; trace/plain framebuffer exact match')
 finally:
  print(rec['stable_id'],rec['filename'],rec['trace_unique_tiles_read'],rec['new_status'],flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as e:list(e.map(run,jobs))
with output.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=records[0]);w.writeheader();w.writerows(records)
print(Counter(r['new_status'] for r in records),flush=True)
