#!/usr/bin/env python3
"""Compare two cp071_differential probes built with baseline/candidate core objects.
Run on an extracted user-owned diagnostic ROM set. No ROM or raw framebuffer
bytes are saved to the output CSV. Each run gets a private working directory.
"""
import argparse, concurrent.futures, csv, hashlib, pathlib, subprocess, tempfile
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('reference', type=pathlib.Path)
p.add_argument('candidate', type=pathlib.Path)
p.add_argument('rom_root',type=pathlib.Path)
p.add_argument('register',type=pathlib.Path)
p.add_argument('output',type=pathlib.Path)
p.add_argument('--frames',type=int,default=60)
p.add_argument('--region',type=int,choices=(0,1,2),default=0)
p.add_argument('--jobs',type=int,default=2)
a=p.parse_args()
with a.register.open(newline='') as f: rows=list(csv.DictReader(f))
def compare(row):
    path=(a.rom_root/row['path']).resolve()
    record=dict(id=row['id'],path=row['path'],sha256=row['sha256'],region=a.region,frames=a.frames,before_rc='',after_rc='',before_digest='',after_digest='',result='MISSING')
    if not path.is_file():return record
    if hashlib.sha256(path.read_bytes()).hexdigest()!=row['sha256']:
        record['result']='HASH_MISMATCH';return record
    for key,exe in [('before',a.reference),('after',a.candidate)]:
        with tempfile.TemporaryDirectory() as cwd:
            run=subprocess.run([str(exe.resolve()),str(path),str(a.frames),str(a.region)],cwd=cwd,capture_output=True,timeout=180)
        record[key+'_rc']=run.returncode
        record[key+'_digest']=hashlib.sha256(run.stdout).hexdigest()
    record['result']='MATCH' if record['before_rc']==record['after_rc']==0 and record['before_digest']==record['after_digest'] else 'DIFFERENT'
    return record
with concurrent.futures.ThreadPoolExecutor(max_workers=max(1,a.jobs)) as pool: results=list(pool.map(compare,rows))
with a.output.open('w',newline='') as f:
    writer=csv.DictWriter(f,fieldnames=list(results[0]));writer.writeheader();writer.writerows(results)
print(f"{sum(r['result']=='MATCH' for r in results)}/{len(results)} exact matched comparisons")
raise SystemExit(any(r['result']!='MATCH' for r in results))
