#!/usr/bin/env python3
"""Replay archived unresolved diagnostic originals from a supplied ROM root, with hash gates.

Use a hash-verified diagnostic cohort JSONL as the fixed input set. Only observation hashes are exported.
Raw frame files and private runtime directories are temporary scratch data.
"""
import argparse, concurrent.futures, hashlib, json, os, pathlib, subprocess, tempfile

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('rom_root',type=pathlib.Path)
    ap.add_argument('probe',type=pathlib.Path)
    ap.add_argument('output',type=pathlib.Path)
    ap.add_argument('--cohort',type=pathlib.Path,required=True,help='JSONL containing id, path, region, registered_sha256 and cohort fields')
    ap.add_argument('--jobs',type=int,default=4)
    args=ap.parse_args(); root=args.rom_root.resolve(); probe=args.probe.resolve()
    records=[json.loads(l) for l in args.cohort.read_text().splitlines() if l]
    tasks=[r for r in records if r['cohort']=='unverified']
    def run(r):
        out={k:r[k] for k in ('id','path','region','registered_sha256','cohort')}; p=root/r['path']
        if not p.is_file():out['error']='missing';return out
        out['actual_sha256']=sha(p);out['bytes']=p.stat().st_size
        if out['actual_sha256']!=out['registered_sha256']:out['error']='hash mismatch';return out
        seq='frames 60 0 0\nsnap 60.raw\nframes 240 0 0\nsnap 300.raw\n'
        if r['region']=='pal':seq+='frames 600 0 0\nsnap 900.raw\n'
        with tempfile.TemporaryDirectory(prefix='diagnostic-replay-') as d:
            try:
                res=subprocess.run([str(probe),str(p),r['region']],input=seq,text=True,cwd=d,capture_output=True,timeout=120,env={**os.environ,'HOME':d,'XDG_DATA_HOME':d})
                out['rc']=res.returncode;out['frames']={x.stem:sha(x) for x in pathlib.Path(d).glob('*.raw')};out['stderr']=res.stderr[-500:]
            except subprocess.TimeoutExpired:out['error']='timeout'
        return out
    with args.output.open('w') as f, concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for r in ex.map(run,tasks):f.write(json.dumps(r,sort_keys=True)+'\n')
if __name__=='__main__': main()
