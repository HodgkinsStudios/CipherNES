#!/usr/bin/env python3
"""Check the public CP185 release records, links and source tree."""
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
assert counts == Counter(PASS=10039, BAD_ROM=350, GRAPHICS_FAIL=14, LOAD_FAIL=9, INCONCLUSIVE=371)
assert indexed(load('ROM_PROBLEMS.csv')) == {h:r for h,r in rows.items() if r['status'] != 'PASS'}
def markdown_rows(name):
    pattern = r'^\| (\S+) \| (.*?) \| (.*?) \| `([0-9a-f]{64})` \| (PASS|BAD_ROM|GRAPHICS_FAIL|LOAD_FAIL|INCONCLUSIVE) \|$'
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
historical = {r['test'] for r in regressions}
new_tests = {'ppu_oam_prerender_region_matrix_test', 'ppu_sprite_pattern_mux_test', 'ppu_mask_tint_edge_test', 'ppu_cram_write_pipeline_test', 'ppu_sprite_range_test', 'ppu_background_pattern_source_test', 'ppu_first_visible_background_test'}
assert available <= historical | new_tests
assert new_tests <= available
version=(root/'VERSION').read_text().strip()
assert version=='0.3.7'
assert f'CipherNES Core {version}' in (root/'CipherNES_Core/ciphernes_core.cpp').read_text()
assert f'Version {version}' in (root/'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
assert re.search(r'^## v0\.3\.7 — .* \(pre-release\)$', (docs/'CHANGELOG.md').read_text(),re.M)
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
print(f'CipherNES {version}: {counts["PASS"]:,}/{len(rows):,} startup passes, 394 unresolved, 147/147 recorded AccuracyCoin, 109 recorded headless checks.')
