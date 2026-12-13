#!/usr/bin/env python3
"""Private BIOS-dependent FDS replay. Never export BIOS or raw frames."""
import csv, hashlib, os, pathlib, subprocess, tempfile, sys
SHA='99c18490ed9002d9c6d999b9d8d15be5c051bdfa7cc7e73318053c9a994b0178'
REF='15841da547405cffe536c8835129377ab1cc53694a3f79ceda3a9ccf2c30c934'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
romroot,bios,probe,out=map(pathlib.Path,sys.argv[1:5]);probe=probe.resolve();romroot=romroot.resolve();bios=bios.resolve()
assert bios.stat().st_size==8192 and sha(bios)==SHA
register=pathlib.Path(__file__).resolve().parents[2]/'docs/FDS_TEST_ROM_RESULTS.csv'
seq='frames 600 0 0\nsnap 600.raw\nframes 1800 0 0\nsnap 2400.raw\nframes 8 16 0\nframes 600 0 0\nsnap 3008.raw\n'
with out.open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['path','rom_sha256','bios_mode','bios_bytes','bios_sha256','exit','frame600_sha256','frame2400_sha256','frame3008_sha256','result'])
 for row in csv.DictReader(register.open()):
  rom=romroot/row['path'];assert sha(rom)==row['sha256']
  for mode in ('valid','missing','short'):
   with tempfile.TemporaryDirectory(prefix='cp080-fds-') as tmp:
    d=pathlib.Path(tmp);(d/'bios').mkdir();b=d/'bios/disksys.rom'
    if mode!='missing':b.write_bytes(bios.read_bytes() if mode=='valid' else bios.read_bytes()[:-1])
    p=subprocess.run([str(probe),str(rom),'ntsc'],input=seq,text=True,capture_output=True,cwd=d,env={**os.environ,'CIPHERNES_RUNTIME_DIR':tmp},timeout=90)
    hashes=[sha(d/f'{n}.raw') if (d/f'{n}.raw').is_file() else '' for n in (600,2400,3008)]
    if mode=='valid':assert p.returncode==0 and hashes==[REF]*3 and 'Loaded FDS BIOS' in p.stderr
    else:assert p.returncode==3 and hashes==['']*3 and 'FDS BIOS not found or invalid' in p.stderr
    w.writerow([row['path'],row['sha256'],mode,b.stat().st_size if b.exists() else 0,sha(b) if b.exists() else '',p.returncode,*hashes,'MATCH_REFERENCE' if mode=='valid' else 'EXPECTED_REJECTION'])
