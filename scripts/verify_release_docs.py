#!/usr/bin/env python3
"""Check the current source release documentation and source-only tree."""
import csv
import json
import re
from collections import Counter
from pathlib import Path

root = Path(__file__).resolve().parents[1]
docs = root / 'docs'
def load(name):
    with (docs / name).open(newline='', encoding='utf-8') as f:
        return list(csv.DictReader(f))

def indexed(rows):
    index = {r['sha256']: r for r in rows}
    assert len(index) == len(rows) == len({r['stable_id'] for r in rows})
    assert all(re.fullmatch(r'[a-f0-9]{64}', h) for h in index)
    return index

rows = indexed(load('ROM_STATUS.csv'))
counts = Counter(r['status'] for r in rows.values())
assert len(rows) == 10783
assert counts == Counter(PASS=10099, BAD_ROM=633, GRAPHICS_FAIL=5, INCONCLUSIVE=28, HARDWARE_INCOMPATIBLE=18)
assert indexed(load('ROM_PROBLEMS.csv')) == {h:r for h,r in rows.items() if r['status'] != 'PASS'}
def markdown_rows(name):
    pattern = r'^\| (\S+) \| (.*?) \| (.*?) \| `([0-9a-f]{64})` \| (PASS|BAD_ROM|GRAPHICS_FAIL|LOAD_FAIL|INCONCLUSIVE|HARDWARE_INCOMPATIBLE) \|$'
    parsed = re.findall(pattern, (docs/name).read_text(), re.M)
    index={h:(sid,status) for sid,_,_,h,status in parsed}
    assert len(index)==len(parsed)
    return index
assert markdown_rows('COMPATIBILITY.md') == {h:(r['stable_id'],r['status']) for h,r in rows.items()}
assert markdown_rows('PROBLEM_ROMS.md') == {h:(r['stable_id'],r['status']) for h,r in rows.items() if r['status']!='PASS'}
verification = json.loads((docs/'CP185_ACCURACY_COUNT.json').read_text())
assert (verification['result_rows'],verification['pass'],verification['fail'],verification['skip']) == (147,147,0,0)
regressions = load('CP185_FULL_REGRESSIONS.csv')
assert len({r['test'] for r in regressions}) == len(regressions) == 109
assert all(r['result'] == 'PASS' and r['exit_code']=='0' for r in regressions)
available = {p.stem for p in (root/'tests').glob('*_test.cpp')}
assert {'ppu_sprite_range_test', 'ppu_ctrl_sprite_size_release_test', 'cpu_jam_bus_test'} <= available
version=(root/'VERSION').read_text().strip()
assert version=='0.3.8'
assert f'CipherNES Core {version}' in (root/'CipherNES_Core/ciphernes_core.cpp').read_text()
assert f'Version {version}' in (root/'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
assert re.search(r'^## v0\.3\.8 — .* \(pre-release\)$', (docs/'CHANGELOG.md').read_text(),re.M)
for p in [root/'README.md',*docs.glob('*.md'),root/'tests/accuracy/README.md']:
    for target in re.findall(r'\]\(([^)]+)\)',p.read_text()):
        if target.startswith(('http:', 'https:', '#','mailto:')): continue
        assert (p.parent/target.split('#',1)[0]).exists(), (p,target)
for p in root.rglob('*'):
    if not p.is_file() or set(p.relative_to(root).parts)&{'.git','build','dist','__pycache__'}:continue
    assert p.suffix.lower() not in {'.nes','.unf','.unif','.fds','.qd','.rom','.nsf','.nsfe','.nsf2','.sav','.raw','.zip','.7z','.o','.so','.a','.log','.pyc','.avi','.wav','.pcm','.cnt','.nss','.ci'},p
    with p.open('rb') as f: assert f.read(4)!=b'\x7fELF',p
    if p.suffix in {'.md','.csv','.tsv'}:
        body=p.read_text()
        assert all(t not in body for t in ('https://drive.google.com/', '/mnt/data/', '/workspace/scratch/', '/tmp/cp185')),p
open_rows=load('REMAINING_STARTUP.csv')
assert len(open_rows)==33 and len({r['sha256'] for r in open_rows})==33
assert {r['sha256'] for r in open_rows}=={h for h,r in rows.items() if r['status'] in ('INCONCLUSIVE','GRAPHICS_FAIL')}
assert Counter(r['work_status'] for r in open_rows)==Counter(open=26, **{'normal soft reset required':3, 'deferred accessory firmware':3, 'deferred kiosk':1})
assert {r['stable_id'] for r in open_rows if r['work_status']=='deferred accessory firmware'} == {'M0000-001290','M0000-001291','M0000-001292'}
assert {r['stable_id'] for r in open_rows if r['work_status']=='normal soft reset required'} == {'M0008-000001','M0015-000020','M0015-000021'}
assert next(r for r in open_rows if r['stable_id']=='M0000-000634')['work_status']=='open'
deferred=load('COMMERCIAL_DEVICE_DEFERRALS.csv')
assert len(deferred)==4 and {r['sha256'] for r in deferred}=={r['sha256'] for r in open_rows if r['work_status'].startswith('deferred ')}
assert all(rows[r['sha256']]['status']=='INCONCLUSIVE' for r in deferred)
assert all(r['ledger_status']==rows[r['sha256']]['status'] for r in open_rows)
print(f'CipherNES {version}: {counts["PASS"]:,}/{len(rows):,} startup passes, 33 unresolved (29 active, 4 deferred); 147/147 recorded AccuracyCoin.')
