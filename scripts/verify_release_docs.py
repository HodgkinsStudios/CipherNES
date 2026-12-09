#!/usr/bin/env python3
"""Release-specific documentary consistency and ROM-free source checks."""
from collections import Counter
from pathlib import Path
import csv
import re

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / 'docs'

def read(name):
    return (DOCS / name).read_text(encoding='utf-8')

def rom_rows(text):
    rows = {}
    for line in text.splitlines():
        m = re.search(r'`([0-9a-f]{64})` \| (PASS|GRAPHICS_FAIL|LOAD_FAIL|INCONCLUSIVE|BOOT_FAIL|CRASH|TIMEOUT) \|$', line)
        if m:
            assert m[1] not in rows, f'Duplicate ROM SHA-256: {m[1]}'
            rows[m[1]] = m[2]
    return rows

primary, excluded = map(rom_rows, read('COMPATIBILITY.md').split('## Excluded bad ROMs and overdumps', 1))
assert Counter(primary.values()) == Counter(PASS=5460, GRAPHICS_FAIL=50, LOAD_FAIL=18, INCONCLUSIVE=325)
assert Counter(excluded.values()) == Counter(PASS=3483, GRAPHICS_FAIL=176, LOAD_FAIL=258, INCONCLUSIVE=1013)
assert not primary.keys() & excluded.keys()
assert len(primary) + len(excluded) == 10783
assert rom_rows(read('DUMP_QUALITY.md')) == excluded
expected_problems = {h: s for h, s in (primary | excluded).items() if s != 'PASS'}
assert rom_rows(read('PROBLEM_ROMS.md')) == expected_problems
for name, expected in (
    ('TEST_ROM_RESULTS.csv', Counter(PASS=227, FAIL=9, LOAD_FAIL=1, UNVERIFIED=55)),
    ('PAL_TEST_ROM_RESULTS.csv', Counter(PASS=11, FAIL=1, UNVERIFIED=4)),
    ('FDS_TEST_ROM_RESULTS.csv', Counter(UNVERIFIED=2)),
):
    with (DOCS / name).open(encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    assert Counter(row['status'] for row in rows) == expected, name
    assert all(re.fullmatch(r'[0-9a-f]{64}', row['sha256']) for row in rows), name
assert (ROOT / 'VERSION').read_text().strip() == '1.2.2.1'
assert len(list((ROOT / 'tests').glob('*_test.cpp'))) == 60
readme = (ROOT / 'README.md').read_text(encoding='utf-8')
for token in ('5,460', '5,853', '93.29%', '147 / 147', '60 ROM-free'):
    assert token in readme, token
assert '\n## v1.2.2.1\n' in read('CHANGELOG.md')
for name in ('README.md', 'docs/ACCURACY.md', 'docs/COMPATIBILITY.md', 'docs/PROBLEM_ROMS.md', 'docs/VERIFICATION_HISTORY.md', 'docs/BUILDING.md', 'docs/CHANGELOG.md'):
    path = ROOT / name
    for target in re.findall(r'\]\(([^)]+)\)', path.read_text(encoding='utf-8')):
        if target.startswith(('http:', 'https:', '#', 'mailto:')):
            continue
        target = target.split('#', 1)[0]
        if not re.search(r'\.(?:md|csv|tsv|png|sh|py)$', target, re.I):
            continue
        assert (path.parent / target).exists(), (name, target)
for path in ROOT.rglob('*'):
    if not path.is_file() or any(part in {'.git', 'build', 'dist', '__pycache__'} for part in path.relative_to(ROOT).parts):
        continue
    assert path.suffix.lower() not in {'.nes','.unf','.unif','.fds','.qd','.rom','.nsf','.nsfe','.nsf2','.sav','.raw','.zip','.7z','.o','.so','.a'}, path
    if path.suffix in {'.md', '.csv', '.tsv'}:
        assert 'https://drive.google.com/' not in path.read_text(encoding='utf-8'), path
print('PASS: release documentation, 10,783 unique commercial identities, all problem/dump entries, 310 diagnostic rows, 60 regression sources, version, local links and source hygiene.')
