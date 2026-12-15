#!/usr/bin/env python3
"""ROM-free orchestration regression; stub output is not emulator evidence."""
import csv, hashlib, json, pathlib, shutil, subprocess, sys, tempfile

RUNNER=pathlib.Path(__file__).with_name('run_passive_startup_sweep.py')
with tempfile.TemporaryDirectory() as temp:
    p=pathlib.Path(temp); (p/'tests').mkdir(); (p/'docs').mkdir(); (p/'roms').mkdir()
    runner=p/'tests'/RUNNER.name; shutil.copyfile(RUNNER,runner)
    rows=[]
    for i in range(3):
        data=bytes([i])*64; (p/'roms'/f'{i}.rom').write_bytes(data)
        rows.append(dict(stable_id=f'M0000-{i:06}',sha256=hashlib.sha256(data).hexdigest(),status='INCONCLUSIVE',size_bytes='64',dump_label='NO_BAD_OR_OVERDUMP_LABEL'))
    with (p/'docs/ROM_STATUS.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0]);w.writeheader();w.writerows(rows)
    with (p/'docs/INCONCLUSIVE_SWEEP_CP001.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=['sha256','exit_code','emulated_seconds']);w.writeheader();w.writerow(dict(sha256=rows[0]['sha256'],exit_code=0,emulated_seconds=30))
    probe=p/'probe'; probe.write_text('#!/usr/bin/env python3\nimport sys,pathlib\nfor n in [60,*range(120,1803,120),1803]:pathlib.Path(sys.argv[2]+"_"+str(n)+".raw").write_bytes(bytes(245760))\nprint("0 60.098813897441 1803 100 0")\n');probe.chmod(0o755)
    out=p/'out';args=[sys.executable,str(runner),str(probe),str(out),str(p/'roms')]
    def invoke(*flags):return subprocess.run(args+list(flags),capture_output=True,text=True)
    missing=p/'roms/2.rom';saved=missing.read_bytes();missing.unlink()
    assert invoke('--all').returncode!=0 and not out.exists()
    missing.write_bytes(saved)
    a=invoke('--all','--jobs','2');assert a.returncode==0,a.stderr
    assert len(json.loads((out/'selection.json').read_text()))==2
    result1=out/rows[1]['stable_id']/'result.json';result2=out/rows[2]['stable_id']/'result.json';old1=result1.stat().st_mtime_ns
    assert json.loads(result1.read_text())['exit']==json.loads(result2.read_text())['exit']==0
    assert invoke('--resume').returncode==0 and result1.stat().st_mtime_ns==old1
    (result2.parent/'frame_1803.raw').unlink();a=invoke('--resume');assert a.returncode==0,a.stderr
    assert (result2.parent/'frame_1803.raw').stat().st_size==245760 and result1.stat().st_mtime_ns==old1
    probe.write_text(probe.read_text()+'\n# changed\n');assert invoke('--resume').returncode!=0
print('PASS: exact selection, historical exclusions, missing input rejection, resume, incomplete capture retry, probe mismatch rejection')
