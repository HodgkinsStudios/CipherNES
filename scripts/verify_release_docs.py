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
assert counts == Counter(PASS=9747, GRAPHICS_FAIL=97, LOAD_FAIL=187, BAD_ROM=84, INCONCLUSIVE=668)
assert len(all_roms) == 10783
primary = {h:r[3] for h,r in all_roms.items() if r[2]=='NO_BAD_OR_OVERDUMP_LABEL'}
flagged = {h:r[3] for h,r in all_roms.items() if r[2]!='NO_BAD_OR_OVERDUMP_LABEL'}
assert Counter(primary.values()) == Counter(PASS=5584, GRAPHICS_FAIL=29, LOAD_FAIL=16, BAD_ROM=1, INCONCLUSIVE=223)
assert rom_rows(read('DUMP_QUALITY.md')) == flagged
expected_problems = {h:r for h,r in all_roms.items() if r[3]!='PASS'}
assert unified_rows(read('PROBLEM_ROMS.md')) == csv_rows('ROM_PROBLEMS.csv') == expected_problems
assert len(expected_problems)==1036
for name, expected in (
 ('TEST_ROM_RESULTS.csv', Counter(PASS=240, FAIL=5, UNVERIFIED=47)),
 ('PAL_TEST_ROM_RESULTS.csv', Counter(PASS=15, FAIL=1)),
 ('FDS_TEST_ROM_RESULTS.csv', Counter(PASS=2)),
):
 with (DOCS/name).open(encoding='utf-8',newline='') as f: rows=list(csv.DictReader(f))
 assert Counter(row['status'] for row in rows)==expected,name
 assert all(re.fullmatch(r'[0-9a-f]{64}',row['sha256']) for row in rows),name
# Check every human-readable diagnostic row against its CSV counterpart, not just totals.
accuracy = read('ACCURACY.md')
parsed = Counter((int(i), p, h, st) for i,p,h,st in re.findall(
    r'^\| (\d+) \| `([^`]+)` \| `([a-f0-9]{64})` \| (?:\*\*)?(PASS|FAIL|UNVERIFIED)(?:\*\*)? \|', accuracy, re.M))
expected = Counter()
for name in ('TEST_ROM_RESULTS.csv', 'PAL_TEST_ROM_RESULTS.csv'):
    with (DOCS/name).open(encoding='utf-8',newline='') as f:
        expected.update((int(r['id']),r['path'],r['sha256'],r['status']) for r in csv.DictReader(f))
assert parsed == expected, 'Primary/PAL accuracy table differs from CSV'
fds_parsed = Counter(re.findall(r'^\| `([^`]+)` \| `([a-f0-9]{64})` \| (?:\*\*)?(PASS|FAIL|UNVERIFIED)(?:\*\*)? \|', accuracy, re.M))
with (DOCS/'FDS_TEST_ROM_RESULTS.csv').open(encoding='utf-8',newline='') as f:
    fds_expected = Counter((r['path'].removeprefix('nes-test-roms-master/'),r['sha256'],r['status']) for r in csv.DictReader(f))
assert fds_parsed == fds_expected, 'FDS accuracy table differs from CSV'
version=(ROOT/'VERSION').read_text().strip()
assert version == '1.3.2'
assert len(list((ROOT/'tests').glob('*_test.cpp')))==101
readme=(ROOT/'README.md').read_text()
for token in ('9,747','10,783','90.39%','1,158','952','147 / 147'):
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
later=load('CONVERSION_VERDICT_CHANGES_CP122.csv')
assert len(later)==13 and len({r['sha256'] for r in later})==13
assert all(r['new_status']=='PASS' and r['samples']==r['matching_samples']=='7' and r['exit_code']=='0' and all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0] for r in later)
more=load('PROBLEM_SWEEP_CP123.csv')
assert len(more)==13 and len({r['sha256'] for r in more})==13
assert all(r['baseline_exit']==r['updated_exit']=='0' and r['samples']=='9' and all_roms[r['sha256']][3]==r['new_status'] for r in more)
assert sum(r['new_status']=='PASS' and r['repeat_matching_samples']=='7' for r in more)==4
new=load('PROBLEM_SWEEP_CP124.csv')
assert len(new)==38 and len({r['sha256'] for r in new})==38
latest=load('PROBLEM_SWEEP_CP125.csv')
assert len(latest)==23 and len({r['sha256'] for r in latest})==23
current=load('PROBLEM_SWEEP_CP126.csv')
assert len(current)==66 and len({r['sha256'] for r in current})==66
cp127=load('PROBLEM_SWEEP_CP127.csv')
assert len(cp127)==16 and len({r['sha256'] for r in cp127})==16
cp129=load('PROBLEM_SWEEP_CP129.csv')
assert len(cp129)==8 and len({r['sha256'] for r in cp129})==8
assert all(r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['baseline_exit']==r['updated_exit']=='0' and r['frames']=='1200' and r['samples']==r['matching_reference_samples']=='20' for r in cp129)
assert sum(r['previous_status']=='INCONCLUSIVE' for r in cp129)==5
cp129_prior={r['sha256']:r['previous_status'] for r in cp129 if r['previous_status']!=r['new_status']}
cp129_frames=defaultdict(dict)
for r in load('CP129_REPLAY_EVIDENCE.csv'):
    assert r['original_sha256'] in all_roms and all_roms[r['original_sha256']][0]==r['stable_id']
    assert re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    if r['run_type'] in ('final','cohort baseline'):
        k=(r['run_type'],r['stable_id']); frame=int(r['frame'])
        assert frame not in cp129_frames[k] and r['exit_code']=='0'
        cp129_frames[k][frame]=r['framebuffer_sha256']
for r in cp129:
    updated=cp129_frames['final',r['stable_id']]
    ref=cp129_frames['final' if r['previous_status']!='PASS' else 'cohort baseline',r['reference_stable_id']]
    assert set(updated)==set(range(60,1201,60)) and updated==ref

cp128=load('PROBLEM_SWEEP_CP128.csv')
assert len(cp128)==2 and len({r['sha256'] for r in cp128})==2
assert all(r['new_status']==cp129_prior.get(r['sha256'],all_roms[r['sha256']][3]) and r['updated_exit']=='0' for r in cp128)
assert sum(r['previous_status']!='PASS' and r['new_status']=='PASS' for r in cp128)==1
cp128_prior={r['sha256']:r['previous_status'] for r in cp128 if r['previous_status']!=r['new_status']}
assert all(r['new_status']==cp128_prior.get(r['sha256'],cp129_prior.get(r['sha256'],all_roms[r['sha256']][3])) and r['updated_exit']=='0' and r['frames']=='3600' for r in cp127)
assert sum(r['new_status']=='PASS' and r['previous_status']!='PASS' and r['matching_reference_samples']=='11' for r in cp127)==2
cp127_prior={r['sha256']:r['previous_status'] for r in cp127 if r['previous_status']!=r['new_status']}
assert all(r['new_status']==cp127_prior.get(r['sha256'],cp128_prior.get(r['sha256'],cp129_prior.get(r['sha256'],all_roms[r['sha256']][3]))) and r['baseline_exit']==r['updated_exit'] for r in current)
assert sum(r['new_status']=='PASS' and r['previous_status']!='PASS' for r in current)==3
current_prior={r['sha256']:r['previous_status'] for r in current if r['previous_status']!=r['new_status']}
assert all(r['new_status']==current_prior.get(r['sha256'],cp127_prior.get(r['sha256'],cp128_prior.get(r['sha256'],cp129_prior.get(r['sha256'],all_roms[r['sha256']][3])))) and r['baseline_exit']==r['updated_exit']=='0' for r in latest)
assert sum(r['new_status']=='PASS' and r['previous_status']!='PASS' for r in latest)==3
latest_prior={r['sha256']:r['previous_status'] for r in latest if r['previous_status']!=r['new_status']}
assert all(r['new_status']==latest_prior.get(r['sha256'],current_prior.get(r['sha256'],cp127_prior.get(r['sha256'],cp128_prior.get(r['sha256'],cp129_prior.get(r['sha256'],all_roms[r['sha256']][3]))))) and r['baseline_exit']==r['updated_exit'] for r in new)
assert sum(r['new_status']=='PASS' and r['matching_experimental_samples']=='7' and r['updated_exit']=='0' for r in new)==14
prior={r['sha256']:r['previous_status'] for r in later+more+new+latest+current+cp127+cp128+cp129 if r['previous_status']!=r['new_status']}
assert all(r['final_status']==prior.get(r['sha256'],cp129_prior.get(r['sha256'],all_roms[r['sha256']][3])) and r['stable_id']==all_roms[r['sha256']][0] for r in sweep)
assert Counter(r['initial_status'] for r in sweep)==Counter(INCONCLUSIVE=774, GRAPHICS_FAIL=112, LOAD_FAIL=188,BAD_ROM=84)
assert len(changes)==80 and len({r['sha256'] for r in changes})==80
assert {r['sha256']:(r['previous_status'],r['new_status']) for r in changes}=={r['sha256']:(r['initial_status'],r['final_status']) for r in sweep if r['initial_status']!=r['final_status']}
assert sum(r['new_status']=='PASS' for r in changes)==77
assert {r['sha256'] for r in pending}=={h for h,r in all_roms.items() if r[3]=='INCONCLUSIVE'} and len(pending)==668
assert '\n## v1.3.1\n' in read('CHANGELOG.md')
assert f'CipherNES Core {version}' in (ROOT/'CipherNES_Core/ciphernes_core.cpp').read_text()
assert f'Version {version}' in (ROOT/'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
workflow = (ROOT/'.github/workflows/release-v1.3.2.yml').read_text()
assert 'workflow_dispatch:' in workflow and 'inputs.confirm_release == true' in workflow
assert 'refs/heads/main' in workflow and 'default: false' in workflow
assert 'gh release create v1.3.2' in workflow and '1.3.1' not in workflow
assert '\n## v1.3.2\n' in read('CHANGELOG.md')
assert '952 active unresolved' in read('README.md')
assert '24 / 28 (current release candidate)' in accuracy
assert '1.3.2-dev' not in readme

# Public documentation link and source hygiene checks.
for path in [ROOT/'README.md',*DOCS.glob('*.md'),ROOT/'tests/accuracy/README.md']:
 for target in re.findall(r'\]\(([^)]+)\)',path.read_text()):
  if target.startswith(('http:', 'https:', '#', 'mailto:')):continue
  target=target.split('#',1)[0]
  assert not target or (path.parent/target).exists(),(path,target)
for path in ROOT.rglob('*'):
 if not path.is_file() or any(part in {'.git','build','dist','__pycache__'} for part in path.relative_to(ROOT).parts):continue
 assert path.suffix.lower() not in {'.nes','.unf','.unif','.fds','.qd','.rom','.nsf','.nsfe','.nsf2','.sav','.raw','.zip','.7z','.o','.so','.a','.log','.pyc','.avi','.wav','.pcm','.cnt','.nss','.ci'},path
 with path.open('rb') as f:
  assert f.read(4) != b'\x7fELF',path
 if path.suffix in {'.md','.csv','.tsv'}:
  assert 'https://drive.google.com/' not in path.read_text() and '/mnt/data/' not in path.read_text(),path
print(f'{version} (CP130 release candidate): 10,783 identities, 1,158 historical resweep entries, 80 historical verdict changes, 45 new passes, 668 inconclusive; documentary and source hygiene checks PASS')
