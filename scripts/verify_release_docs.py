#!/usr/bin/env python3
"""Release-specific documentary consistency and ROM-free source checks."""
from collections import Counter
from pathlib import Path
import csv
import json
import re

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / 'docs'

def read(name):
    return (DOCS / name).read_text(encoding='utf-8')

def rom_rows(text):
    rows = {}
    for line in text.splitlines():
        m = re.search(r'`([0-9a-f]{64})` \| (PASS|GRAPHICS_FAIL|LOAD_FAIL|BAD_ROM|INCONCLUSIVE|BOOT_FAIL|CRASH|TIMEOUT) \|$', line)
        if m:
            assert m[1] not in rows, f'Duplicate ROM SHA-256: {m[1]}'
            rows[m[1]] = m[2]
    return rows

def unified_rows(text):
    rows = {}
    labels = {'No bad/overdump label': 'NO_BAD_OR_OVERDUMP_LABEL', 'Bad dump only': 'BAD_DUMP_LABEL', 'Overdump only': 'OVERDUMP_LABEL', 'Both labels': 'BAD_AND_OVERDUMP_LABEL'}
    for line in text.splitlines():
        m = re.fullmatch(r'\| (\S+) \| (.*?) \| (No bad/overdump label|Bad dump only|Overdump only|Both labels) \| `([0-9a-f]{64})` \| (PASS|GRAPHICS_FAIL|LOAD_FAIL|BAD_ROM|INCONCLUSIVE|BOOT_FAIL|CRASH|TIMEOUT) \|', line)
        if m:
            stable_id, name, label, sha, status = m.groups()
            assert sha not in rows, sha
            rows[sha] = (stable_id, name, labels[label], status)
    return rows

def csv_rows(name):
    with (DOCS / name).open(encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    assert len({r['sha256'] for r in rows}) == len(rows)
    assert len({r['stable_id'] for r in rows}) == len(rows)
    assert all(re.fullmatch(r'[0-9a-f]{64}', r['sha256']) and r['archive_group'] == r['stable_id'].rsplit('-',1)[0] for r in rows)
    return {r['sha256']: (r['stable_id'], r['original_filename'], r['dump_label'], r['status']) for r in rows}

all_roms = unified_rows(read('COMPATIBILITY.md'))
assert all_roms == csv_rows('ROM_STATUS.csv')
counts = Counter(r[3] for r in all_roms.values())
assert counts == Counter(PASS=9702, GRAPHICS_FAIL=113, LOAD_FAIL=187, BAD_ROM=84, INCONCLUSIVE=697)
assert len(all_roms) == 10783
primary = {h:r[3] for h,r in all_roms.items() if r[2]=='NO_BAD_OR_OVERDUMP_LABEL'}
flagged = {h:r[3] for h,r in all_roms.items() if r[2]!='NO_BAD_OR_OVERDUMP_LABEL'}
assert Counter(primary.values()) == Counter(PASS=5558, GRAPHICS_FAIL=39, LOAD_FAIL=16, BAD_ROM=1, INCONCLUSIVE=239)
assert rom_rows(read('DUMP_QUALITY.md')) == flagged
expected_problems = {h:r for h,r in all_roms.items() if r[3]!='PASS'}
assert unified_rows(read('PROBLEM_ROMS.md')) == csv_rows('ROM_PROBLEMS.csv') == expected_problems
assert len(expected_problems)==1081
for name, expected in (
 ('TEST_ROM_RESULTS.csv', Counter(PASS=240, FAIL=5, UNVERIFIED=47)),
 ('PAL_TEST_ROM_RESULTS.csv', Counter(PASS=15, FAIL=1)),
 ('FDS_TEST_ROM_RESULTS.csv', Counter(PASS=2)),
):
 with (DOCS/name).open(encoding='utf-8',newline='') as f: rows=list(csv.DictReader(f))
 assert Counter(row['status'] for row in rows)==expected,name
 assert all(re.fullmatch(r'[0-9a-f]{64}',row['sha256']) for row in rows),name
assert (ROOT/'VERSION').read_text().strip()=='1.3.1'
assert len(list((ROOT/'tests').glob('*_test.cpp')))==92
readme=(ROOT/'README.md').read_text()
for token in ('9,702','10,783','89.97%','1,158','997','147 / 147'):
 assert token in readme, token
from collections import defaultdict
status_keys = ('PASS', 'GRAPHICS_FAIL', 'LOAD_FAIL', 'BAD_ROM', 'INCONCLUSIVE')
by_group, by_label = defaultdict(Counter), defaultdict(Counter)
for stable_id, name, label, status in all_roms.values():
    by_group[stable_id.rsplit('-',1)[0]][status] += 1
    by_label[label][status] += 1
counts = Counter(r[3] for r in all_roms.values())
def cells(line):
    return [x.strip() for x in line.strip('|').split('|')]
def number(x): return int(x.replace(',', ''))
def share(a,b): return f'{100*a/b:.2f}%'
def section(text, start, end): return text.split(start,1)[1].split(end,1)[0]
compat = read('COMPATIBILITY.md')
problems = read('PROBLEM_ROMS.md')
mapper_lines = section(compat,'## Mapper coverage (all ROMs)','## Special-format originals')
actual = {}
for line in mapper_lines.splitlines():
    if re.match(r'^\| (?:M\d+|S[A-Z_]+) \|',line):
        g,*values = cells(line)
        assert g not in actual
        actual[g] = values
assert set(actual) == set(by_group)
for g,c in by_group.items():
    *numbers, pct = actual[g]
    total=sum(c.values())
    assert list(map(number,numbers)) == [total,*[c[k] for k in status_keys],total-sum(c[k] for k in status_keys)],g
    assert pct == share(c['PASS'],total),g
priority = section(problems,'## Priority by mapper archive (all ROMs)','## GRAPHICS_FAIL')
actual = {}
for line in priority.splitlines():
    if re.match(r'^\| (?:M\d+|S[A-Z_]+) \|',line):
        g,*values=cells(line)
        assert g not in actual
        actual[g] = list(map(number,values))
assert actual == {g:[sum(c.values())-c['PASS'],c['LOAD_FAIL'],c['BAD_ROM'],c['GRAPHICS_FAIL'],c['INCONCLUSIVE']] for g,c in by_group.items() if sum(c.values())>c['PASS']}
assert list(actual)==sorted(actual,key=lambda g:(-actual[g][0],g))
for k in status_keys[1:]:
    assert f'## {k} ({counts[k]:,})' in problems
    body=problems.split(f'## {k} ({counts[k]:,})',1)[1].split('\n## ',1)[0]
    assert len(unified_rows(body))==counts[k]
for text in (readme,compat):
    for k in status_keys:
        assert f'| {k} | {counts[k]:,} | {share(counts[k],len(all_roms))} |' in text
    for title,label in zip(('No bad/overdump label','Bad dump only','Overdump only','Both labels'),('NO_BAD_OR_OVERDUMP_LABEL','BAD_DUMP_LABEL','OVERDUMP_LABEL','BAD_AND_OVERDUMP_LABEL')):
        c=by_label[label]; total=sum(c.values())
        assert '| '+' | '.join([title,f'{total:,}',*[f'{c[k]:,}' for k in status_keys],share(c['PASS'],total)])+' |' in text
    assert f'| **All ROMs** | {len(all_roms):,} | '+ ' | '.join(f'{counts[k]:,}' for k in status_keys)+' | '+share(counts['PASS'],len(all_roms))+' |' in text
assert f'All {len(expected_problems)-counts["BAD_ROM"]:,} unresolved ROMs are in scope ({counts["GRAPHICS_FAIL"]} graphics failures, {counts["LOAD_FAIL"]} load failures and {counts["INCONCLUSIVE"]:,} inconclusive)' in compat

# Reconcile the entire resweep with current verdicts and changed identities.
def load(name):
 with (DOCS/name).open(encoding='utf-8',newline='') as f:return list(csv.DictReader(f))
sweep=load('STARTUP_RESWEEP.csv'); changes=load('STARTUP_VERDICT_CHANGES.csv'); pending=load('INCONCLUSIVE_ROMS.csv')
assert len(sweep)==1158 and len({r['sha256'] for r in sweep})==1158
assert all(r['final_status']==all_roms[r['sha256']][3] and r['stable_id']==all_roms[r['sha256']][0] for r in sweep)
assert Counter(r['initial_status'] for r in sweep)==Counter(INCONCLUSIVE=774, GRAPHICS_FAIL=112, LOAD_FAIL=188,BAD_ROM=84)
assert len(changes)==80 and len({r['sha256'] for r in changes})==80
assert {r['sha256']:(r['previous_status'],r['new_status']) for r in changes}=={r['sha256']:(r['initial_status'],r['final_status']) for r in sweep if r['initial_status']!=r['final_status']}
assert sum(r['new_status']=='PASS' for r in changes)==77
assert {r['sha256'] for r in pending}=={h for h,r in all_roms.items() if r[3]=='INCONCLUSIVE'} and len(pending)==697
assert '\n## v1.3.1\n' in read('CHANGELOG.md')
assert 'CipherNES Core 1.3.1' in (ROOT/'CipherNES_Core/ciphernes_core.cpp').read_text()
assert 'Version 1.3.1' in (ROOT/'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
assert (ROOT/'.github/workflows/release-v1.3.1.yml').is_file()
# Public documentation link and source hygiene checks.
for path in [ROOT/'README.md',*DOCS.glob('*.md'),ROOT/'tests/accuracy/README.md']:
 for target in re.findall(r'\]\(([^)]+)\)',path.read_text()):
  if target.startswith(('http:', 'https:', '#', 'mailto:')):continue
  target=target.split('#',1)[0]
  assert not target or (path.parent/target).exists(),(path,target)
for path in ROOT.rglob('*'):
 if not path.is_file() or any(part in {'.git','build','dist','__pycache__'} for part in path.relative_to(ROOT).parts):continue
 assert path.suffix.lower() not in {'.nes','.unf','.unif','.fds','.qd','.rom','.nsf','.nsfe','.nsf2','.sav','.raw','.zip','.7z','.o','.so','.a'},path
 if path.suffix in {'.md','.csv','.tsv'}:
  assert 'https://drive.google.com/' not in path.read_text() and '/mnt/data/' not in path.read_text(),path
print('Release 1.3.1: 10,783 identities, 1,158 resweep entries, 80 verdict changes, 697 inconclusive; documentary and source hygiene checks PASS')
