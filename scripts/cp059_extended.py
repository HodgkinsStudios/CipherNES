#!/usr/bin/env python3
"""Resumable isolated 1800-frame CP039 input probe, exact original hashes; no automatic verdicts."""
import argparse,csv,json,hashlib,pathlib,subprocess,concurrent.futures,os,time
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--queue',type=pathlib.Path,required=True);p.add_argument('--rom-root',type=pathlib.Path,required=True);p.add_argument('--probe',type=pathlib.Path,required=True);p.add_argument('--out',type=pathlib.Path,required=True);p.add_argument('--group',required=True);p.add_argument('--limit',type=int,default=40);p.add_argument('--jobs',type=int,default=3);a=p.parse_args()
h=lambda b:hashlib.sha256(b).hexdigest(); probe=a.probe.resolve(); build=h(probe.read_bytes()); out=a.out.resolve();out.mkdir(parents=True,exist_ok=True)
files={}
for f in a.rom_root.resolve().rglob('*.nes'):
 if f.is_file():files.setdefault(h(f.read_bytes()),[]).append(f)
with a.queue.open(newline='') as f:q=[r for r in csv.DictReader(f) if r['archive_group']==a.group]
def run(r):
 w=out/r['stable_id'];w.mkdir(exist_ok=True);result=w/'result.json';expected=r['sha256'];candidates=[f for f in files.get(expected,[]) if f.name==r['original_filename']]
 if not candidates: return print(r['stable_id'],'MISSING_EXACT_ORIGINAL',flush=True)
 rom=candidates[0];assert h(rom.read_bytes())==expected
 if result.exists():
  prior=json.loads(result.read_text())
  if prior['sha256']==expected and prior['probe_sha256']==build and prior['exit']==0:return
 for f in w.glob('f_*'):f.unlink()
 env=dict(os.environ,HOME=str(w),XDG_DATA_HOME=str(w/'data'),XDG_CONFIG_HOME=str(w/'config'));start=time.monotonic()
 try:
  z=subprocess.run([str(probe),str(rom),'f'],cwd=w,env=env,capture_output=True,text=True,timeout=90);code=z.returncode;log=z.stdout+z.stderr
 except subprocess.TimeoutExpired:code=-999;log='timeout'
 samples={}
 for f in w.glob('f_*.raw'):
  b=f.read_bytes();assert len(b)==245760;samples[f.stem[2:]]=h(b);Image.frombytes('RGBX',(256,240),b,'raw','BGRX').convert('RGB').save(f.with_suffix('.png'));f.unlink()
 assert h(rom.read_bytes())==expected
 record=dict(r,probe_sha256=build,rom_relative_path=str(rom.relative_to(a.rom_root.resolve())),frames_requested=1800,region='default NTSC (no explicit override)',input_profile='P1 Start 301-305, A 601-605, Start 901-905, A 1201-1205, Right 1300-1450, A 1500-1510; P2 idle',exit=code,samples=samples,log=log,elapsed=round(time.monotonic()-start,3));(w/'result.tmp').write_text(json.dumps(record,sort_keys=True)+'\n');(w/'result.tmp').replace(result);print(r['stable_id'],code,len(samples),record['elapsed'],flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:list(pool.map(run,q[:a.limit]))
