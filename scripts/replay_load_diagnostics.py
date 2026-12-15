#!/usr/bin/env python3
"""Replay the audited failing originals against a compiled load_diagnostic_probe.
Usage: python3 scripts/replay_load_diagnostics.py EXTRACTED_ROM_DIR PROBE OUTPUT.csv
Uses a fresh private working directory; does not package or edit ROMs.
"""
import csv, hashlib, subprocess, sys, tempfile
from pathlib import Path
root,probe,out=sys.argv[1:]
register=Path(__file__).resolve().parents[1]/'docs/ROM_STATUS.csv'
with register.open(encoding='utf-8') as f: rows=[r for r in csv.DictReader(f) if r['status']=='LOAD_FAIL']
targets={r['sha256'] for r in rows}; names={r['original_filename'] for r in rows}; files={}
for p in Path(root).rglob('*'):
    if p.is_file() and p.name in names:
        digest=hashlib.sha256(p.read_bytes()).hexdigest()
        if digest in targets: files[digest]=p.resolve()
if set(files)!=targets: raise SystemExit(f'Missing {len(targets-set(files))} exact original(s)')
with tempfile.TemporaryDirectory(prefix='ciphernes-load-diagnostics-') as d:
    result=subprocess.run([str(Path(probe).resolve()),*(str(files[r['sha256']]) for r in rows)],cwd=d,capture_output=True,text=True,check=True)
records=[]
for line in result.stdout.splitlines():
    idx,ok,code,mapper,actual,required=map(int,line.split('\t')); r=rows[idx-1]
    records.append(dict(stable_id=r['stable_id'],sha256=r['sha256'],loaded=ok,diagnostic_code=code,effective_mapper=mapper,effective_actual_bytes=actual,effective_required_bytes=required))
assert len(records)==len(rows) and len({r['stable_id'] for r in records})==len(rows)
with open(out,'w',encoding='utf-8',newline='') as f:
    w=csv.DictWriter(f,records[0]);w.writeheader();w.writerows(records)
print(f'{len(records)} originals replayed, {sum(r["loaded"] for r in records)} accepted by loader (not a startup PASS verdict)')
