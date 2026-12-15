#!/usr/bin/env python3
"""30-emulated-second passive sweep. Runtime evidence is NOT a PASS verdict.

Supply a verified probe, output directory and extracted ROM directories. Use
--all to require every untested inconclusive original, or --count N for a
batch. --resume reuses the original selection and only skips validated results
from the identical probe. No compatibility verdict is changed automatically.
"""
import argparse
import concurrent.futures
import csv
import hashlib
import json
import math
import pathlib
import re
import subprocess
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
FRAME_BYTES=256*240*4


def digest(p):
    with p.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()


def atomic_json(p, value):
    tmp=p.with_suffix(p.suffix+'.tmp')
    tmp.write_text(json.dumps(value,indent=2),encoding='utf-8')
    tmp.replace(p)


def completed(d, r, probe_sha):
    """Validate a completed result and exact required frame files; never a PASS."""
    try:
        v=json.loads((d/'result.json').read_text(encoding='utf-8'))
        if v['exit']!=0 or v['id']!=r['stable_id'] or v['rom_sha256']!=r['sha256'] or v['probe_sha256']!=probe_sha or v['verified_after'] is not True:
            return False
        region,fps,n,samples,nonzero=v['stdout'].split()
        fps=float(fps);n=int(n)
        if not math.isfinite(fps) or fps<=0 or n!=math.ceil(30*fps) or n/fps<30 or int(samples)<int(nonzero) or int(nonzero)<0:
            return False
        expected={60,*range(120,n,120),n}
        files={int(m.group(1)):p for p in d.glob('frame_*.raw') if (m:=re.fullmatch(r'frame_(\d+)\.raw',p.name))}
        return set(files)==expected and all(p.stat().st_size==FRAME_BYTES for p in files.values())
    except (OSError,ValueError,KeyError,TypeError):
        return False


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('probe',type=pathlib.Path)
    ap.add_argument('output',type=pathlib.Path)
    ap.add_argument('rom_dirs',nargs='+',type=pathlib.Path)
    mode=ap.add_mutually_exclusive_group()
    mode.add_argument('--count',type=int,default=30)
    mode.add_argument('--all',action='store_true')
    mode.add_argument('--resume',action='store_true')
    ap.add_argument('--jobs',type=int,default=4)
    ap.add_argument('--timeout',type=int,default=300)
    a=ap.parse_args()
    if min(a.count,a.jobs,a.timeout)<1:ap.error('count/jobs/timeout must be positive')
    docs=ROOT/'docs';probe=a.probe.resolve();probe_sha=digest(probe);output=a.output.resolve()
    with (docs/'ROM_STATUS.csv').open(newline='',encoding='utf-8') as f:
        by={r['sha256']:r for r in csv.DictReader(f) if r['status']=='INCONCLUSIVE'}
    tested=set()
    for p in docs.glob('INCONCLUSIVE_SWEEP_CP*.csv'):
        with p.open(newline='',encoding='utf-8') as f:
            tested.update(r['sha256'] for r in csv.DictReader(f) if r['exit_code']=='0' and float(r['emulated_seconds'])>=30)
    if a.resume:
        config=json.loads((output/'config.json').read_text(encoding='utf-8'))
        if config['probe_sha256']!=probe_sha or config['policy']!='passive_30_seconds_no_input' or config.get('schema')!=2:
            ap.error('resume requires the identical schema-2 passive probe and config')
        original=json.loads((output/'selection.json').read_text(encoding='utf-8'))
        if len(original)!=config['count'] or len({r['sha256'] for r in original})!=len(original):ap.error('invalid saved selection')
        for r in original:
            if r['sha256'] not in by or by[r['sha256']]['stable_id']!=r['stable_id']:ap.error('saved selection disagrees with current register')
        eligible={r['sha256']:by[r['sha256']] for r in original if not completed(output/r['stable_id'],r,probe_sha)}
    else:
        eligible={h:r for h,r in by.items() if h not in tested}
    sizes={int(r['size_bytes']) for r in eligible.values()}
    found={}
    for directory in a.rom_dirs:
        if not directory.is_dir():ap.error(f'not a directory: {directory}')
        for p in directory.rglob('*'):
            if not p.is_file() or p.stat().st_size not in sizes:continue
            h=digest(p)
            if h in eligible:found[h]=(eligible[h],p.resolve())
    if a.resume or a.all:
        missing=set(eligible)-set(found)
        if missing:ap.error(f'{len(missing)} selected original hashes missing; supply all required ROM directories')
        selected=sorted(found.values(),key=lambda v:v[0]['stable_id'])
    else:
        selected=sorted(found.values(),key=lambda v:(v[0]['dump_label']!='NO_BAD_OR_OVERDUMP_LABEL',v[0]['stable_id']))[:a.count]
        if len(selected)!=a.count:ap.error(f'only {len(selected)} eligible original hashes found; supply more ROM directories or lower --count')
    if not a.resume:
        output.mkdir(parents=True,exist_ok=False)
        atomic_json(output/'selection.json',[{**r,'path':str(p)} for r,p in selected])
        atomic_json(output/'config.json',{'schema':2,'probe_sha256':probe_sha,'count':len(selected),'policy':'passive_30_seconds_no_input'})
    print(f'{len(selected)} pending original hashes, jobs={a.jobs}',flush=True)
    def run(v):
        r,p=v;d=output/r['stable_id'];d.mkdir(exist_ok=True);t=time.monotonic()
        if digest(p)!=r['sha256']:raise ValueError('ROM changed after selection: '+r['stable_id'])
        # Partial captures cannot be mistaken for fresh samples after an interrupted run.
        for f in d.glob('frame_*.raw'):f.unlink()
        (d/'result.json').unlink(missing_ok=True)
        try:
            cp=subprocess.run([str(probe),str(p),str(d/'frame')],cwd=d,capture_output=True,timeout=a.timeout)
            result={'id':r['stable_id'],'exit':cp.returncode,'stdout':cp.stdout.decode(errors='replace'),'stderr':cp.stderr.decode(errors='replace')}
        except subprocess.TimeoutExpired:
            result={'id':r['stable_id'],'exit':124,'stdout':'','stderr':'TIMEOUT'}
        result.update(seconds=round(time.monotonic()-t,3),rom_sha256=r['sha256'],probe_sha256=probe_sha,verified_after=digest(p)==r['sha256'])
        atomic_json(d/'result.json',result)
        if result['exit']==0 and not completed(d,r,probe_sha):
            result['exit']=125;result['stderr']+='\nINVALID COMPLETION EVIDENCE';atomic_json(d/'result.json',result)
        print(result,flush=True)
    start=time.monotonic()
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as e:list(e.map(run,selected))
    elapsed=time.monotonic()-start
    with (output/'session_wall_seconds.txt').open('a',encoding='utf-8') as f:f.write(f'{elapsed:.6f}\n')
    print(f'This execution session: {elapsed:.3f} seconds',flush=True)
if __name__=='__main__':main()
