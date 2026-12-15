#!/usr/bin/env python3
"""ROM-free integration test for interrupted batch resume and isolation."""
import hashlib, json, subprocess, sys, tempfile
from pathlib import Path

runner = Path(__file__).with_name('run_startup_probe.py')
with tempfile.TemporaryDirectory() as d:
    p = Path(d)
    probe = p/'probe.py'
    probe.write_text('#!/usr/bin/env python3\nimport pathlib,sys\npathlib.Path(sys.argv[3]+"_60.raw").write_bytes(b"frame")\n')
    probe.chmod(0o755)
    rows = []
    for i in ('A','B'):
        rom = p/(i+'.nes'); rom.write_bytes(i.encode())
        rows.append(dict(id=i,name=rom.name,path=rom.name,sha256=hashlib.sha256(rom.read_bytes()).hexdigest()))
    manifest = p/'manifest.json'; manifest.write_text(json.dumps(rows))
    out = p/'output'
    args = [sys.executable,str(runner),str(probe),str(manifest),str(out),'--frames','60','--jobs','2']
    subprocess.run(args,check=True)
    a = out/'completed/A.json'; original = a.read_bytes(); stamp = a.stat().st_mtime_ns
    (out/'completed/B.json').unlink() # Simulate an interrupted worker.
    (out/'B/stale-save').write_text('must not be reused')
    (out/'results.jsonl').write_text('interrupted')
    subprocess.run(args+['--resume'],check=True)
    assert a.read_bytes()==original and a.stat().st_mtime_ns==stamp
    results = {r['id']:r for r in map(json.loads,(out/'results.jsonl').read_text().splitlines())}
    assert set(results)=={'A','B'} and results['A']['work_dir']=='A' and results['B']['work_dir']=='B-retry-1'
    assert all(r['exit']==0 and '60' in r['frames'] for r in results.values())
    assert not (out/'B-retry-1/stale-save').exists()
    assert subprocess.run(args+['--resume','--frames','61'],capture_output=True).returncode!=0
    assert subprocess.run(args,capture_output=True).returncode!=0
print('PASS: resume, preserved committed result, isolated retry, ledger reconstruction, config mismatch rejection')
