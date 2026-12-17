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
assert counts == Counter(PASS=9896, GRAPHICS_FAIL=30, LOAD_FAIL=115, BAD_ROM=215, INCONCLUSIVE=527)
assert len(all_roms) == 10783
primary = {h:r[3] for h,r in all_roms.items() if r[2]=='NO_BAD_OR_OVERDUMP_LABEL'}
flagged = {h:r[3] for h,r in all_roms.items() if r[2]!='NO_BAD_OR_OVERDUMP_LABEL'}
assert Counter(primary.values()) == Counter(PASS=5619, GRAPHICS_FAIL=20, LOAD_FAIL=12, BAD_ROM=6, INCONCLUSIVE=196)
assert rom_rows(read('DUMP_QUALITY.md')) == flagged
expected_problems = {h:r for h,r in all_roms.items() if r[3]!='PASS'}
assert unified_rows(read('PROBLEM_ROMS.md')) == csv_rows('ROM_PROBLEMS.csv') == expected_problems
assert len(expected_problems)==887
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
assert version == '0.3.5'
assert len(list((ROOT/'tests').glob('*_test.cpp')))==103
with (DOCS/'CP148_REGRESSION_RESULTS.csv').open(encoding='utf-8', newline='') as f:
    release_regressions = list(csv.DictReader(f))
assert len(release_regressions) == 103
assert {r['test'] for r in release_regressions} == {p.stem for p in (ROOT/'tests').glob('*_test.cpp')}
assert all(r['result']=='PASS' for r in release_regressions)
assert not (ROOT/'CHECKPOINT_HANDOFF.txt').exists(), 'Private checkpoint handoff must not be committed'
assert not (ROOT/'.github/workflows/release-v1.3.2.yml').exists(), 'Retired auto-publishing workflow must be removed'
readme=(ROOT/'README.md').read_text()
for token in ('9,896','10,783','91.77%','1,158','672','147 / 147'):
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
# Validate the two newest checkpoint ledgers, then rewind their verdicts for
# earlier historical assertions. Preserve the final register separately.
# CP164: exact contiguous and independently catalogued boards plus extended startup.
cp164=load('PROBLEM_SWEEP_CP164.csv')
assert len(cp164)==27 and Counter(r['new_status'] for r in cp164)==Counter(PASS=26,GRAPHICS_FAIL=1)
p164=load('CP164_PROFILE_EVIDENCE.csv');assert len(p164)==15
assert Counter(r['reference_id'] for r in p164 if r['reference_id'].startswith('CATALOG-'))==Counter({'CATALOG-JF11':2,'CATALOG-X1005':2})
assert all(all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS' for r in p164 if not r['reference_id'].startswith('CATALOG-'))
assert all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]=='PASS' for r in p164)
f164=load('CP164_PROFILE_REPLAY_HASHES.csv');assert len(f164)==180 and all(r['original_sha256']==r['reference_sha256'] and r['different_pixels']=='0' for r in f164)
assert Counter(r['stable_id'] for r in f164)==Counter({r['stable_id']:12 for r in p164})
b164=load('CP164_PROFILE_BASELINE_HASHES.csv');assert len(b164)==180 and {r['stable_id'] for r in b164 if int(r['different_pixels'])>0}=={r['stable_id'] for r in p164}
e164=load('CP164_EXTENDED_RUNS.csv');assert len(e164)==14 and len(load('CP164_EXTENDED_FRAME_HASHES.csv'))==218
x164=load('CP164_EXTENDED_PAIRED_HASHES.csv');assert len(x164)==83 and all(r['different_pixels']=='0' for r in x164)
assert len(load('CP164_GRAPHICS_FAIL_REPLAY.csv'))==12
assert len(load('CP164_PROFILE_STATE_RESULTS.csv'))==4
c164=load('CP164_CONTROL_FRAME_HASHES.csv');assert len(c164)==192 and all(r['baseline_sha256']==r['final_sha256'] for r in c164)
reg164=load('CP164_REGRESSION_RESULTS.csv');assert len(reg164)==103 and {r['test'] for r in reg164}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg164)
all_roms=dict(all_roms)
for r in cp164:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='INCONCLUSIVE'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9870,GRAPHICS_FAIL=29,LOAD_FAIL=115,BAD_ROM=215,INCONCLUSIVE=554)

# CP163: exact hash profiles, reviewed interactive starts and structural damage.
cp163=load('PROBLEM_SWEEP_CP163.csv')
assert len(cp163)==74 and Counter(r['new_status'] for r in cp163)==Counter(PASS=56,BAD_ROM=18)
p163=load('CP163_PROFILE_EVIDENCE.csv'); d163=load('CP163_DAMAGE_EVIDENCE.csv')
assert len(p163)==33 and len(d163)==18
assert all(all_roms[r['reference_sha256']][0]==r['ref_id'] and all_roms[r['reference_sha256']][3]=='PASS' for r in p163)
assert all(all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS' for r in d163)
assert {r['sha256'] for r in d163}=={r['sha256'] for r in cp163 if r['new_status']=='BAD_ROM'}
assert all(r['missing_distinct_banks']=='0' for r in p163)
f163=load('CP163_PROFILE_REPLAY_HASHES.csv'); assert len(f163)==396 and all(r['original_sha256']==r['reference_sha256'] and r['different_pixels']=='0' for r in f163)
assert Counter(r['stable_id'] for r in f163)==Counter({r['stable_id']:12 for r in p163})
direct163=load('CP163_DIRECT_REPLAY_HASHES.csv'); assert len(direct163)==276
assert len(set(r['stable_id'] for r in direct163))==23
assert {r['stable_id'] for r in direct163+f163}=={r['stable_id'] for r in cp163 if r['new_status']=='PASS'}
assert len(load('CP163_DAMAGE_REPLAY_HASHES.csv'))==162
assert len(load('CP163_DAMAGE_WINDOWS.csv'))==3199 and len(load('CP163_DAMAGE_ANCHORS.csv'))==3873
assert len(load('CP163_INTERACTIVE_RUNS.csv'))==144 and len(load('CP163_INTERACTIVE_FRAME_HASHES.csv'))==1728
u163=load('CP163_UNIFORM_PROBE_RUNS.csv');assert len(u163)==435 and all(r['return_code']=='0' for r in u163)
assert len(load('CP163_UNIFORM_FRAME_HASHES.csv'))==4785 and sum(int(r['max_unique_colors'])>1 for r in u163)==7
c163=load('CP163_CONTROL_FRAME_HASHES.csv');assert len(c163)==192 and all(r['baseline_sha256']==r['final_sha256'] for r in c163)
reg163=load('CP163_REGRESSION_RESULTS.csv');assert len(reg163)==103 and {r['test'] for r in reg163}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg163)
all_roms=dict(all_roms)
for r in cp163:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='INCONCLUSIVE'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9814,GRAPHICS_FAIL=29,LOAD_FAIL=115,BAD_ROM=197,INCONCLUSIVE=628)

# CP162 recovered archival layout and independently proven defects.
cp162=load('PROBLEM_SWEEP_CP162.csv')
assert len(cp162)==7 and Counter(r['new_status'] for r in cp162)==Counter(PASS=1,BAD_ROM=6)
d162=load('CP162_DAMAGE_EVIDENCE.csv')
assert {r['sha256'] for r in d162}=={r['sha256'] for r in cp162 if r['new_status']=='BAD_ROM'}
assert all(all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS' for r in d162)
assert len(load('CP162_CONSENSUS_WINDOWS.csv'))==446
assert len(load('CP162_DAMAGE_REPLAY_HASHES.csv'))==60
p162=load('CP162_PROFILE_EVIDENCE.csv')
assert len(p162)==1 and all_roms[p162[0]['sha256']][3]=='PASS' and p162[0]['duplicate_trailer_bytes']=='3216'
f162=load('CP162_PROFILE_REPLAY_HASHES.csv');assert len(f162)==10 and all(r['final_sha256']==r['trial_sha256'] for r in f162)
c162=load('CP162_CONTROL_FRAME_HASHES.csv');assert len(c162)==192 and all(r['baseline_sha256']==r['final_sha256'] for r in c162)
reg162=load('CP162_REGRESSION_RESULTS.csv');assert len(reg162)==103 and {r['test'] for r in reg162}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg162)
all_roms=dict(all_roms)
for r in cp162:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='GRAPHICS_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9813,GRAPHICS_FAIL=36,LOAD_FAIL=115,BAD_ROM=191,INCONCLUSIVE=628)

# CP161: validate exact profile, consensus damage, long-intro and control evidence,
# then rewind the current verdicts to CP160 for historical validation.
cp161=load('PROBLEM_SWEEP_CP161.csv')
assert len(cp161)==19 and Counter(r['new_status'] for r in cp161)==Counter(PASS=2,BAD_ROM=17)
d161=load('CP161_DAMAGE_EVIDENCE.csv')
assert {r['sha256'] for r in d161}=={r['sha256'] for r in cp161 if r['new_status']=='BAD_ROM'}
for r in d161:
    assert all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]=='BAD_ROM'
    refs=r['reference_ids'].split(';'); hashes=r['reference_sha256'].split(';')
    assert len(refs)==len(hashes) and all(all_roms[h][0]==i and all_roms[h][3]=='PASS' for i,h in zip(refs,hashes))
    if r['kind']=='consensus_missing_chr_windows':
        assert len(refs)>=2 and int(r['missing_distinct_nontrivial_windows'])>8 and r['window_bytes']=='256'
        assert re.fullmatch(r'[0-9a-f]{64}',r['first_missing_sha256'])
    elif r['kind']=='exact_truncation':
        assert int(r['reference_size'])-int(r['original_size'])==512 and r['missing_nonzero_bytes']=='331'
    else: assert r['kind']=='proven_defective_copier_conversion'
p161=load('CP161_PROFILE_EVIDENCE.csv')
assert len(p161)==4 and Counter(r['final_status'] for r in p161)==Counter(PASS=1,BAD_ROM=1,GRAPHICS_FAIL=2)
assert all(all_roms[r['sha256']][3]==r['final_status'] and all_roms[r['reference_sha256']][3]=='PASS' for r in p161)
assert len(load('CP161_PROFILE_REPLAY_HASHES.csv'))==40
lp161=load('CP161_LIPPLE_REPLAY_HASHES.csv')
assert len(lp161)==18 and all(r['frame_sha256']==r['ref1_sha256'] and (not r['ref2_sha256'] or r['ref2_sha256']==r['frame_sha256']) for r in lp161)
assert len(load('CP161_DAMAGE_REPLAY_HASHES.csv'))==132
controls161=load('CP161_CONTROL_FRAME_HASHES.csv')
assert len(controls161)==192 and all(r['baseline_sha256']==r['final_sha256'] for r in controls161)
reg161=load('CP161_REGRESSION_RESULTS.csv')
assert len(reg161)==103 and {r['test'] for r in reg161}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg161)
all_roms=dict(all_roms)
for r in cp161:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='GRAPHICS_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9811,GRAPHICS_FAIL=55,LOAD_FAIL=115,BAD_ROM=174,INCONCLUSIVE=628)

# CP160 is the preceding local graphics-only checkpoint. Reconcile its evidence,
# then rewind current verdicts to the immutable published CP159 register.
cp160=load('PROBLEM_SWEEP_CP160.csv')
assert len(cp160)==22 and Counter(r['new_status'] for r in cp160)==Counter(PASS=6,BAD_ROM=16)
p160=load('CP160_PROFILE_EVIDENCE.csv');d160=load('CP160_DAMAGE_EVIDENCE.csv')
assert {r['sha256'] for r in p160}=={r['sha256'] for r in cp160 if r['new_status']=='PASS'}
assert {r['sha256'] for r in d160}=={r['sha256'] for r in cp160 if r['new_status']=='BAD_ROM'}
runs160=load('CP160_GRAPHICS_REPLAY.csv')
assert len(runs160)==77 and len({r['sha256'] for r in runs160})==77
assert Counter(r['new_status'] for r in runs160)==Counter(PASS=6,BAD_ROM=16,GRAPHICS_FAIL=55)
for r in runs160:
    assert all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['new_status']
    assert r['previous_status']=='GRAPHICS_FAIL' and r['frames']=='600' and r['exit_code']=='0'
frames160=load('CP160_GRAPHICS_FRAME_HASHES.csv')
previous160={(r['sha256'],r['frame']):r['framebuffer_sha256'] for r in load('CP159_GRAPHICS_FRAME_HASHES.csv')}
assert len(frames160)==462 and len({(r['sha256'],r['frame']) for r in frames160})==462
assert all(previous160[r['sha256'],r['frame']]==r['framebuffer_sha256'] for r in frames160)
for r in p160:
    assert all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS'
    order=[int(i) for i in r['bank_order'].split()]
    assert len(order)==int(r['logical_banks']) and all(0<=i<int(r['stored_banks']) for i in order)
    assert int(r['different_reference_bytes'])==(2 if r['stable_id']=='M0001-002364' else 0)
    assert re.fullmatch(r'[0-9a-f]{64}',r['normalized_sha256'])
for r in d160:
    assert all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS'
    assert int(r['missing_bytes'])>0 and int(r['missing_nonzero'])>0 and r['evidence']
replay160=load('CP160_PROFILE_REPLAY_HASHES.csv')
assert len(replay160)==52 and all(r['exact_match']=='1' and r['framebuffer_sha256']==r['reference_framebuffer_sha256'] for r in replay160)
assert set(r['stable_id'] for r in replay160)==set(r['stable_id'] for r in p160)
assert len(load('CP160_DAMAGE_REPLAY_HASHES.csv'))==96
controls160=load('CP160_CONTROL_FRAME_HASHES.csv')
assert len(controls160)==198 and all(r['baseline_sha256']==r['final_sha256'] for r in controls160)
reg160=load('CP160_REGRESSION_RESULTS.csv')
assert len(reg160)==103 and {r['test'] for r in reg160}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg160)
all_roms=dict(all_roms)
for r in cp160:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='GRAPHICS_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9805,GRAPHICS_FAIL=77,LOAD_FAIL=115,BAD_ROM=158,INCONCLUSIVE=628)

# CP159: verify current dispositions and all replay evidence; then rewind
# before older checkpoint-ledger assertions without changing historical data.
cp159=load('PROBLEM_SWEEP_CP159.csv')
assert len(cp159)==8 and Counter(r['new_status'] for r in cp159)==Counter(PASS=5,BAD_ROM=3)
cp159layouts=load('CP159_LAYOUT_EVIDENCE.csv')
cp159damage=load('CP159_DAMAGE_EVIDENCE.csv')
cp159runs=load('CP159_GRAPHICS_REPLAY.csv')
cp159frames=load('CP159_GRAPHICS_FRAME_HASHES.csv')
assert len(cp159runs)==85 and len(cp159frames)==510
assert len({r['sha256'] for r in cp159runs})==85
assert Counter(r['new_status'] for r in cp159runs)==Counter(PASS=5,BAD_ROM=3,GRAPHICS_FAIL=77)
for r in cp159runs:
    assert all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['new_status']
    assert r['previous_status']=='GRAPHICS_FAIL' and r['exit_code']=='0' and r['frames']=='600'
fg159=defaultdict(dict)
for r in cp159frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    f=int(r['frame']);assert f not in fg159[r['sha256']];fg159[r['sha256']][f]=r['framebuffer_sha256']
assert set(fg159)=={r['sha256'] for r in cp159runs}
assert all(set(f)=={60,119,180,300,420,600} for f in fg159.values())
assert {r['sha256'] for r in cp159layouts}=={r['sha256'] for r in cp159 if r['new_status']=='PASS'}
assert {r['sha256'] for r in cp159damage}=={r['sha256'] for r in cp159 if r['new_status']=='BAD_ROM'}
for r in cp159layouts:
    assert r['identical_prg']==r['identical_normalized_file']==r['all_distinct_source_banks_preserved']=='1'
    order=[int(i) for i in r['source_bank_order'].split(';')]
    assert len(order)==int(r['logical_banks']) and all(0<=i<int(r['stored_banks']) for i in order)
    assert all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS'
for r in cp159damage:
    assert all_roms[r['reference_sha256']][3]=='PASS'
    if r['kind']=='prefix':assert int(r['reference_bytes'])-int(r['original_bytes'])==int(r['missing_bytes']) and int(r['missing_nonzero'])>0
    else:assert r['kind']=='stuck_bit_0' and int(r['differing_chr_bytes'])==72021
lf159=load('CP159_LAYOUT_REPLAY_HASHES.csv')
assert len(lf159)==40 and all(r['final_sha256']==r['reference_framebuffer_sha256'] for r in lf159)
for r in cp159layouts:
    fs=[x for x in lf159 if x['sha256']==r['sha256']]
    assert {int(x['frame']) for x in fs}=={60,119,180,300,420,600,900,1200} and any(x['final_sha256']!=x['baseline_sha256'] for x in fs)
assert len(load('CP159_DAMAGE_REPLAY_HASHES.csv'))==18
cf159=load('CP159_CONTROL_FRAME_HASHES.csv')
assert len(cf159)==70 and all(r['baseline_sha256']==r['final_sha256'] for r in cf159)
reg159=load('CP159_REGRESSION_RESULTS.csv')
assert len(reg159)==103 and {r['test'] for r in reg159}=={p.stem for p in (ROOT/'tests').glob('*_test.cpp')} and all(r['result']=='PASS' for r in reg159)
all_roms=dict(all_roms)
for r in cp159:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='GRAPHICS_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9800, GRAPHICS_FAIL=85, LOAD_FAIL=115, BAD_ROM=155, INCONCLUSIVE=628)
cp153=load('INCONCLUSIVE_SWEEP_CP153.csv')
cp153_frames=load('CP153_PASSIVE_FRAME_HASHES.csv')
assert len(cp153)==30 and len({r['sha256'] for r in cp153})==30
assert len(cp153_frames)==510
frame_groups153=defaultdict(dict)
for r in cp153_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in frame_groups153[r['sha256']]
    frame_groups153[r['sha256']][frame]=r
for r in cp153:
    assert all_roms[r['sha256']][3]==r['previous_status']==r['new_status']=='INCONCLUSIVE'
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30 and r['frames']=='1803'
    frames=frame_groups153[r['sha256']]
    assert set(frames)=={60,*range(120,1803,120),1803} and int(r['sample_count'])==len(frames)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in frames.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in frames.values())
# CP154 passive evidence must be distinct from all prior completed identities.
cp154=load('INCONCLUSIVE_SWEEP_CP154.csv')
cp154_frames=load('CP154_PASSIVE_FRAME_HASHES.csv')
assert len(cp154)==100 and len({r['sha256'] for r in cp154})==100
assert not ({r['sha256'] for r in cp154}&{r['sha256'] for r in cp153})
assert len(cp154_frames)==1700
frame_groups154=defaultdict(dict)
for r in cp154_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in frame_groups154[r['sha256']]
    frame_groups154[r['sha256']][frame]=r
for r in cp154:
    assert all_roms[r['sha256']][3]==r['previous_status']==r['new_status']=='INCONCLUSIVE'
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30 and r['frames']=='1803'
    frames=frame_groups154[r['sha256']]
    assert set(frames)=={60,*range(120,1803,120),1803} and int(r['sample_count'])==len(frames)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in frames.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in frames.values())
assert len({r['sha256'] for r in cp153+cp154})==130
cp155=load('INCONCLUSIVE_SWEEP_CP155.csv')
cp155_frames=load('CP155_PASSIVE_FRAME_HASHES.csv')
cp155_targets=load('CP155_PASSIVE_TARGETS.csv')
assert len(cp155)==12 and len({r['sha256'] for r in cp155})==12
assert not ({r['sha256'] for r in cp155}&{r['sha256'] for r in cp153+cp154})
assert len(cp155_frames)==204 and len(cp155_targets)==514
assert len({r['sha256'] for r in cp155_targets})==514
assert {r['sha256'] for r in cp155_targets if r['cp155_execution']=='COMPLETED'}=={r['sha256'] for r in cp155}
assert Counter(r['cp155_execution'] for r in cp155_targets)=={'COMPLETED':12,'INTERRUPTED_RETRY':4,'NOT_STARTED':498}
assert not ({r['sha256'] for r in cp155_targets}&{r['sha256'] for r in cp153+cp154})
frame_groups155=defaultdict(dict)
for r in cp155_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in frame_groups155[r['sha256']]
    frame_groups155[r['sha256']][frame]=r
for r in cp155:
    assert all_roms[r['sha256']][3]==r['previous_status']==r['new_status']=='INCONCLUSIVE'
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30 and r['frames']=='1803'
    fs=frame_groups155[r['sha256']]
    assert set(fs)=={60,*range(120,1803,120),1803} and int(r['sample_count'])==len(fs)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in fs.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in fs.values())
assert len({r['sha256'] for r in cp153+cp154+cp155})==142

cp158=load('INCONCLUSIVE_SWEEP_CP158.csv')
cp158_frames=load('CP158_PASSIVE_FRAME_HASHES.csv')
cp158_targets=load('CP158_PASSIVE_TARGETS.csv')
cp158_ref=load('CP158_REFERENCE_COMPARISON.csv')
prior158={r['sha256'] for k in range(153,158) for r in load(f'INCONCLUSIVE_SWEEP_CP{k}.csv')}
assert len(prior158)==409 and len(cp158)==235 and len(cp158_targets)==235
assert len(prior158|{r['sha256'] for r in cp158})==644 and not (prior158&{r['sha256'] for r in cp158})
assert sum(r['new_status']=='PASS' for k in range(153,159) for r in load(f'INCONCLUSIVE_SWEEP_CP{k}.csv'))==16
assert sum(int(r['sample_count']) for k in range(153,159) for r in load(f'INCONCLUSIVE_SWEEP_CP{k}.csv'))==10948
assert len({r['sha256'] for r in cp158_targets})==235
assert {r['sha256'] for r in cp158_targets}==({h for h,v in all_roms.items() if v[3]=='INCONCLUSIVE'}-prior158)|{r['sha256'] for r in cp158 if r['new_status']=='PASS'}
assert len({r['sha256'] for r in cp158})==len(cp158)
assert {r['sha256'] for r in cp158_targets if r['cp158_execution']=='COMPLETED'}=={r['sha256'] for r in cp158}
assert Counter(r['cp158_execution'] for r in cp158_targets)=={'COMPLETED': 235}
assert len(cp158_frames)==sum(int(r['sample_count']) for r in cp158)
fg158=defaultdict(dict)
for r in cp158_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in fg158[r['sha256']];fg158[r['sha256']][frame]=r
for r in cp158:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='INCONCLUSIVE' and r['sha256'] not in prior158
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30
    n=int(r['frames']);fs=fg158[r['sha256']]
    assert set(fs)=={60,*range(120,n,120),n} and int(r['sample_count'])==len(fs)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in fs.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in fs.values())
pass158=[r for r in cp158 if r['new_status']=='PASS']
assert len(pass158)==6
assert len(cp158_ref)==len({(r['stable_id'],r['frame']) for r in cp158_ref})
ref158=defaultdict(dict)
for r in cp158_ref:
    assert all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS'
    assert all_roms[r['sha256']][0]==r['stable_id']
    assert r['framebuffer_sha256']==fg158[r['sha256']][int(r['frame'])]['framebuffer_sha256']
    assert (r['framebuffer_sha256']==r['reference_framebuffer_sha256'])==(int(r['different_pixels'])==0)
    ref158[r['sha256']][int(r['frame'])]=r
assert {r['sha256'] for r in pass158}=={h for h,fs in ref158.items() if all(int(r['different_pixels'])==0 for r in fs.values())}
for h,fs in ref158.items():assert set(fs)==set(fg158[h])
all_roms=dict(all_roms)
for r in pass158:all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])

cp157=load('INCONCLUSIVE_SWEEP_CP157.csv')
cp157_frames=load('CP157_PASSIVE_FRAME_HASHES.csv')
cp157_targets=load('CP157_PASSIVE_TARGETS.csv')
cp157_ref=load('CP157_REFERENCE_COMPARISON.csv')
prior157={r['sha256'] for r in cp153+cp154+cp155+load('INCONCLUSIVE_SWEEP_CP156.csv')}
assert len(prior157)==263
assert len(cp157_targets)==381 and len({r['sha256'] for r in cp157_targets})==381
assert {r['sha256'] for r in cp157_targets}==({h for h,v in all_roms.items() if v[3]=='INCONCLUSIVE'}-prior157)|{r['sha256'] for r in cp157 if r['new_status']=='PASS'}
assert len({r['sha256'] for r in cp157})==len(cp157)
assert {r['sha256'] for r in cp157_targets if r['cp157_execution']=='COMPLETED'}=={r['sha256'] for r in cp157}
assert all(r['cp157_execution'] in ('COMPLETED','INTERRUPTED_RETRY','NOT_STARTED') for r in cp157_targets)
assert len(cp157_frames)==sum(int(r['sample_count']) for r in cp157)
fg157=defaultdict(dict)
for r in cp157_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in fg157[r['sha256']]; fg157[r['sha256']][frame]=r
for r in cp157:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='INCONCLUSIVE' and r['sha256'] not in prior157
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30
    n=int(r['frames']);fs=fg157[r['sha256']]
    assert set(fs)=={60,*range(120,n,120),n} and int(r['sample_count'])==len(fs)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in fs.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in fs.values())
pass157=[r for r in cp157 if r['new_status']=='PASS']
assert len(pass157)==9
assert len(cp157_ref)==204 and len({(r['stable_id'],r['frame']) for r in cp157_ref})==204
ref157=defaultdict(dict)
for r in cp157_ref:
    assert all_roms[r['reference_sha256']][0]==r['reference_id'] and all_roms[r['reference_sha256']][3]=='PASS'
    assert all_roms[r['sha256']][0]==r['stable_id']
    assert r['framebuffer_sha256']==fg157[r['sha256']][int(r['frame'])]['framebuffer_sha256']
    assert (r['framebuffer_sha256']==r['reference_framebuffer_sha256'])==(int(r['different_pixels'])==0)
    ref157[r['sha256']][int(r['frame'])]=r
assert {r['sha256'] for r in pass157}=={h for h,fs in ref157.items() if all(int(r['different_pixels'])==0 for r in fs.values())}
for h,fs in ref157.items():assert set(fs)==set(fg157[h])
assert sum(r['different_pixels']=='28' for r in cp157_ref if r['stable_id']=='M0001-002571')==9
assert sum(r['different_pixels']=='1368' for r in cp157_ref if r['stable_id']=='M0004-000215')==2
all_roms=dict(all_roms)
for r in pass157: all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])

cp156=load('INCONCLUSIVE_SWEEP_CP156.csv')
cp156_frames=load('CP156_PASSIVE_FRAME_HASHES.csv')
cp156_targets=load('CP156_PASSIVE_TARGETS.csv')
prior_hashes={r['sha256'] for r in cp153+cp154+cp155}
assert len(cp156)==121 and len({r['sha256'] for r in cp156})==len(cp156)
assert len(cp156_targets)==502 and {r['sha256'] for r in cp156_targets}==({h for h,v in all_roms.items() if v[3]=='INCONCLUSIVE'}-prior_hashes)|{r['sha256'] for r in cp156 if r['new_status']=='PASS'}
assert {r['sha256'] for r in cp156_targets if r['cp156_execution']=='COMPLETED'}=={r['sha256'] for r in cp156}
assert all(r['cp156_execution'] in ('COMPLETED','INTERRUPTED_RETRY','NOT_STARTED') for r in cp156_targets)
assert len(cp156_frames)==sum(int(r['sample_count']) for r in cp156)
frame_groups156=defaultdict(dict)
for r in cp156_frames:
    assert all_roms[r['sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frame=int(r['frame']); assert frame not in frame_groups156[r['sha256']]
    frame_groups156[r['sha256']][frame]=r
for r in cp156:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='INCONCLUSIVE' and r['sha256'] not in prior_hashes
    assert r['exit_code']=='0' and float(r['emulated_seconds'])>=30
    n=int(r['frames']); fs=frame_groups156[r['sha256']]
    assert set(fs)=={60,*range(120,n,120),n} and int(r['sample_count'])==len(fs)
    assert int(r['unique_frame_hashes'])==len({f['framebuffer_sha256'] for f in fs.values()})
    assert int(r['max_unique_colors'])==max(int(f['unique_colors']) for f in fs.values())
cp156_pass=[r for r in cp156 if r['new_status']=='PASS']
assert len(cp156_pass)==1 and cp156_pass[0]['stable_id']=='M0001-001144'
ref156=load('CP156_REFERENCE_COMPARISON.csv')
assert len(ref156)==17 and {int(r['frame']) for r in ref156}==set(frame_groups156[cp156_pass[0]['sha256']])
for r in ref156:
    assert r['sha256']==cp156_pass[0]['sha256'] and all_roms[r['reference_sha256']][0]==r['reference_id']=='M0001-001146' and all_roms[r['reference_sha256']][3]=='PASS'
    assert r['framebuffer_sha256']==r['reference_framebuffer_sha256']==frame_groups156[r['sha256']][int(r['frame'])]['framebuffer_sha256']
all_roms=dict(all_roms)
for r in cp156_pass:all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])


cp152=load('PROBLEM_SWEEP_CP152.csv')
cp152layout=load('CP152_LAYOUT_EVIDENCE.csv')
assert len(cp152)==len(cp152layout)==2
assert {r['sha256'] for r in cp152}=={r['original_sha256'] for r in cp152layout}
frames152=defaultdict(dict)
for r in load('CP152_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    frames152[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp152layout:
    assert r['identical_prg']==r['identical_normalized_file']=='1'
    assert frames152['final',r['stable_id']]==frames152['final',r['reference_id']] and frames152['final',r['stable_id']]!=frames152['baseline',r['stable_id']]
    assert all_roms[r['reference_sha256']][3]=='PASS'
for run,i in frames152:
    if run=='baseline' and i not in {r['stable_id'] for r in cp152}:assert frames152[run,i]==frames152['final',i]
all_roms=dict(all_roms)
for r in cp152:
    assert all_roms[r['sha256']][3]==r['new_status']=='PASS' and r['previous_status']=='GRAPHICS_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
cp151=load('PROBLEM_SWEEP_CP151.csv')
cp151e=load('CP151_TRAINER_EVIDENCE.csv')
assert len(cp151)==1 and len(cp151e)==16
proof151=[r for r in cp151e if r['verdict']=='BAD_ROM']
assert len(proof151)==1 and proof151[0]['sha256']==cp151[0]['sha256']
for r in proof151:
    assert r['header_hex']==r['reference_header'] and int(r['required_bytes'])-int(r['actual_bytes'])==512 and int(r['missing_nonzero'])>0 and all_roms[r['reference_sha256']][3]=='PASS'
all_roms=dict(all_roms)
for r in cp151:
    assert all_roms[r['sha256']][3]==r['new_status']=='BAD_ROM' and r['previous_status']=='LOAD_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
cp147=load('PROBLEM_SWEEP_CP147.csv')
assert len(cp147)==7 and Counter(r['new_status'] for r in cp147)==Counter(PASS=1,BAD_ROM=6)
proofs=load('CP147_DAMAGE_EVIDENCE.csv')
assert len(proofs)==6 and {r['sha256'] for r in proofs}=={r['sha256'] for r in cp147 if r['new_status']=='BAD_ROM'}
for r in proofs:
    assert r['same_header']==r['exact_single_deletion']==r['proof']=='1'
    assert int(r['reference_bytes'])==int(r['required_bytes'])
    assert int(r['reference_bytes'])-int(r['actual_bytes'])==int(r['deletion_bytes'])>0
    assert int(r['common_prefix_bytes'])+int(r['common_suffix_bytes'])>=int(r['actual_bytes'])
    assert int(r['missing_nonzero_bytes'])>0 and all_roms[r['reference_sha256']][3]=='PASS'
cp147load=load('CP147_LOAD_REPLAY.csv')
assert len(cp147load)==115 and sum(r['prior_status']=='LOAD_FAIL' for r in cp147load)==39
assert sum((r['baseline_loaded'],r['baseline_code'])!=(r['post_loaded'],r['post_code']) for r in cp147load)==1
assert next(r for r in cp147load if r['stable_id']=='M0004-002100')['post_loaded']=='1'
cp147frames=defaultdict(dict)
for r in load('CP147_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp147frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
assert sum(map(len,cp147frames.values()))==176
assert cp147frames['post','M0004-002100']==cp147frames['explicit','M0004-002100']==cp147frames['post','M0004-002104']
for run,i in cp147frames:
    if run=='baseline': assert cp147frames[run,i]==cp147frames['post',i] and len(cp147frames[run,i])==8
all_roms=dict(all_roms)
for r in cp147:
    assert all_roms[r['sha256']][3]==r['new_status'] and r['previous_status']=='LOAD_FAIL'
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
final_roms = all_roms
cp146 = load('PROBLEM_SWEEP_CP146.csv')
assert len(cp146)==1 and cp146[0]['stable_id']=='M0006-000059'
cp146runs=load('CP146_REPLAY_RESULTS.csv')
cp146frames=defaultdict(dict)
assert len(cp146runs)==29 and all(r['exit']=='0' and r['samples']=='8' and r['frame_limit']=='1200' for r in cp146runs)
for r in load('CP146_REPLAY_EVIDENCE.csv'):
    assert final_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    k=(r['run'],r['stable_id']); f=int(r['frame']); assert f not in cp146frames[k]; cp146frames[k][f]=r['framebuffer_sha256']
assert sum(map(len,cp146frames.values()))==232
for r in cp146runs:
    i=r['stable_id']; assert final_roms[r['original_sha256']][0]==i and final_roms[r['original_sha256']][3]==r['verdict_after_cp146']
    if i!='M0006-000059': assert cp146frames['baseline',i]==cp146frames['post',i] and len(cp146frames['post',i])==8
assert cp146frames['post','M0006-000059']==cp146frames['explicit','M0006-000059'] and len(cp146frames['post','M0006-000059'])==8
assert cp146frames['baseline','M0006-000059']!=cp146frames['post','M0006-000059']
cp145 = load('PROBLEM_SWEEP_CP145.csv')
assert len(cp145)==2
cp145runs=load('CP145_REPLAY_RESULTS.csv')
cp145frames=defaultdict(dict)
assert len(cp145runs)==49 and all(r['exit']=='0' and r['samples']=='8' and r['frame_limit']=='1200' for r in cp145runs)
for r in load('CP145_REPLAY_EVIDENCE.csv'):
    assert final_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    k=(r['run'],r['stable_id']); f=int(r['frame']); assert f not in cp145frames[k]; cp145frames[k][f]=r['framebuffer_sha256']
assert sum(map(len,cp145frames.values()))==392
cp145ids={r['stable_id'] for r in cp145}
assert cp145ids=={'M0017-000040','M0017-000042'}
assert {r['previous_status'] for r in cp145}=={'INCONCLUSIVE','GRAPHICS_FAIL'}
for r in cp145runs:
    i=r['stable_id']; assert final_roms[r['original_sha256']][0]==i and final_roms[r['original_sha256']][3]==r['verdict_after_cp145']
    if i not in cp145ids: assert cp145frames['baseline',i]==cp145frames['post',i] and len(cp145frames['post',i])==8
for i in cp145ids:
    assert cp145frames['post',i]==cp145frames['explicit',i] and len(cp145frames['post',i])==8
    assert cp145frames['baseline',i]!=cp145frames['post',i]
cp144 = load('PROBLEM_SWEEP_CP144.csv')
cp143 = load('PROBLEM_SWEEP_CP143.csv')
assert len(cp144)==1 and len(cp143)==3
cp144frames=defaultdict(dict)
cp144runs=load('CP144_REPLAY_RESULTS.csv')
assert len(cp144runs)==23 and all(r['exit']=='0' and r['samples']=='8' and r['frame_limit']=='1200' for r in cp144runs)
for r in load('CP144_REPLAY_EVIDENCE.csv'):
    assert final_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    k=(r['run'],r['stable_id']); f=int(r['frame']); assert f not in cp144frames[k]; cp144frames[k][f]=r['framebuffer_sha256']
assert sum(map(len,cp144frames.values()))==184
changed=cp144[0]['stable_id']
assert changed=='M0245-000006' and cp144[0]['previous_status']=='GRAPHICS_FAIL'
assert cp144frames['post',changed]==cp144frames['explicit_header_trial',changed]==cp144frames['post','M0245-000017']
assert len(cp144frames['post',changed])==8
assert cp144frames['pre',changed]!=cp144frames['post',changed]
for r in cp144runs:
    i=r['stable_id']
    assert final_roms[r['original_sha256']][0]==i and final_roms[r['original_sha256']][3]==r['verdict_after_cp144']
    if i!=changed: assert cp144frames['pre',i]==cp144frames['post',i] and len(cp144frames['post',i])==8
cp143frames=defaultdict(dict)
cp143runs=load('CP143_REPLAY_RESULTS.csv')
assert len(cp143runs)==35
for r in load('CP143_REPLAY_EVIDENCE.csv'):
    assert final_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    k=(r['run'],r['stable_id']); f=int(r['frame']); assert f not in cp143frames[k]; cp143frames[k][f]=r['framebuffer_sha256']
assert sum(map(len,cp143frames.values()))==304
assert cp143frames['final2','M0099-000036']==cp143frames['final2','M0099-000037']
assert cp143frames['final2','M0099-000041']==cp143frames['final2','M0099-000042']
for r in cp143:
    assert r['previous_status']=='INCONCLUSIVE' and len(cp143frames['final2',r['stable_id']])==10
all_roms=dict(final_roms)
for r in cp146+cp145+cp144+cp143:
    assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0]
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9774, GRAPHICS_FAIL=89, LOAD_FAIL=123, BAD_ROM=148, INCONCLUSIVE=649)
cp142runs=load('CP142_REPLAY_RESULTS.csv')
cp142frames=load('CP142_REPLAY_EVIDENCE.csv')
assert len(cp142runs)==39 and len(cp142frames)==266
assert len({r['stable_id'] for r in cp142runs})==16
for r in cp142runs:
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and all_roms[r['original_sha256']][3]==r['verdict']
    assert int(r['exit'])==0
for r in cp142frames:
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])

cp141=load('PROBLEM_SWEEP_CP141.csv')
assert len(cp141)==4
cp141frames=defaultdict(dict)
for r in load('CP141_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp141frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp141:
    i=r['stable_id']; assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['previous_status']=='INCONCLUSIVE'
    assert r['stable_id']==all_roms[r['sha256']][0]
    assert cp141frames['final',i]==cp141frames['explicit',i] and len(cp141frames['final',i])==14

cp140=load('PROBLEM_SWEEP_CP140.csv')
assert len(cp140)==1
cp140frames=defaultdict(dict)
for r in load('CP140_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp140frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp140:
    assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['previous_status']=='INCONCLUSIVE'
    assert r['stable_id']==all_roms[r['sha256']][0]
assert cp140frames['final','M0017-000022']==cp140frames['mapper12_1','M0017-000022'] and len(cp140frames['final','M0017-000022'])==6

cp139=load('PROBLEM_SWEEP_CP139.csv')
assert len(cp139)==2 and len({r['sha256'] for r in cp139})==2
cp139frames=defaultdict(dict)
for r in load('CP139_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp139frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp139:
    assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['previous_status']=='INCONCLUSIVE'
    assert r['stable_id']==all_roms[r['sha256']][0]
assert cp139frames['final','M0016-000067']==cp139frames['explicit','M0016-000067'] and len(cp139frames['final','M0016-000067'])==6
assert 2400 in cp139frames['final','M0015-000013']

cp138=load('PROBLEM_SWEEP_CP138.csv')
assert len(cp138)==3 and len({r['sha256'] for r in cp138})==3
cp138frames=defaultdict(dict)
for r in load('CP138_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp138frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp138:
    assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['previous_status']=='INCONCLUSIVE'
    assert r['stable_id']==all_roms[r['sha256']][0]
    i=r['stable_id']; assert cp138frames['final',i]==cp138frames['after',i] and len(cp138frames['final',i])==6
    assert cp138frames['final',i]!=cp138frames['frames',i]

cp137=load('PROBLEM_SWEEP_CP137.csv')
assert len(cp137)==2 and len({r['sha256'] for r in cp137})==2
cp137frames=defaultdict(dict)
for r in load('CP137_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id'] and re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp137frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp137:
    assert r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['previous_status']=='INCONCLUSIVE'
    assert r['stable_id']==all_roms[r['sha256']][0]
    a=cp137frames['controls_idle',r['stable_id']]; b=cp137frames['controls_input',r['stable_id']]
    assert set(a)==set(b)==set(range(60,361,60)) and a[60]==b[60] and a[360]!=b[360]

cp136=load('PROBLEM_SWEEP_CP136.csv')
assert len(cp136)==4 and len({r['sha256'] for r in cp136})==4
assert all(r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0] for r in cp136)
cp136frames=defaultdict(dict)
for r in load('CP136_REPLAY_EVIDENCE.csv'):
    assert all_roms[r['original_sha256']][0]==r['stable_id']
    cp136frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for r in cp136:
    assert cp136frames['final',r['stable_id']]==cp136frames['base' if r['reference_run']=='baseline' else r['reference_run'],r['stable_id']]
    assert len(cp136frames['final',r['stable_id']])==6
assert cp136frames['input_a','M0002-000486'][540]!=cp136frames['input_idle','M0002-000486'][540]
cp131=load('PROBLEM_SWEEP_CP131.csv')
assert len(cp131)==1
assert all(r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0] for r in cp131)
current_roms=final_roms
all_roms=dict(all_roms)
cp132=load('PROBLEM_SWEEP_CP132.csv')
assert len(cp132)==2 and len({r['sha256'] for r in cp132})==2
assert all(r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0] and r['samples']==r['matching_experimental_samples']=='10' for r in cp132)
cp134=load('PROBLEM_SWEEP_CP134.csv')
assert len(cp134)==8 and len({r['sha256'] for r in cp134})==8
assert all(r['new_status']==all_roms[r['sha256']][3]=='PASS' and r['stable_id']==all_roms[r['sha256']][0] and r['samples']==r['matching_experimental_samples']=='10' for r in cp134)
cp134_frames=defaultdict(dict)
for r in load('CP134_REPLAY_EVIDENCE.csv'):
    assert r['original_sha256'] in all_roms and all_roms[r['original_sha256']][0]==r['stable_id']
    assert re.fullmatch(r'[0-9a-f]{64}',r['framebuffer_sha256'])
    cp134_frames[r['run'],r['stable_id']][int(r['frame'])]=r['framebuffer_sha256']
for ident in {i for _,i in cp134_frames}:
    final=cp134_frames['final',ident]
    reference=cp134_frames['explicit_mapper100_experiment' if ident in {r['stable_id'] for r in cp134} else 'baseline',ident]
    assert set(final)==set(range(60,601,60)) and final==reference
for r in cp131+cp132+cp134+cp136+cp137+cp138+cp139+cp140+cp141: all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
cp135=load('CP135_DAMAGE_VERDICTS.csv')
assert len(cp135)==64 and len({r['sha256'] for r in cp135})==64
for r in cp135:
    assert all_roms[r['sha256']][3]==r['new_status']=='BAD_ROM' and r['previous_status']=='LOAD_FAIL'
    assert int(r['actual_bytes'])<int(r['required_bytes']) and r['passing_exact_header_prefix_hashes']
    assert all(current_roms[h][3]=='PASS' for h in r['passing_exact_header_prefix_hashes'].split(';'))
    all_roms[r['sha256']]=(*all_roms[r['sha256']][:3],r['previous_status'])
sweep=load('STARTUP_RESWEEP.csv'); cumulative_changes=load('STARTUP_VERDICT_CHANGES.csv'); pending=load('INCONCLUSIVE_ROMS.csv')
changes=[r for r in cumulative_changes if r['verification_record'].startswith('verification record ')]
for name,ledger in [('CP143',cp143),('CP144',cp144),('CP145',cp145),('CP146',cp146),('CP147',cp147),('CP151',cp151),('CP152',cp152)]:
    assert {(r['sha256'],r['previous_status'],r['new_status']) for r in cumulative_changes if r['verification_record']==name}=={(r['sha256'],r['previous_status'],r['new_status']) for r in ledger}
assert len(cumulative_changes)==len(changes)+len(cp143)+len(cp144)+len(cp145)+len(cp146)+len(cp147)+len(cp151)+len(cp152)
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
workflow = (ROOT/'.github/workflows/release-v0.3.5.yml').read_text()
assert 'workflow_dispatch:' in workflow and 'inputs.confirm_release == true' in workflow
assert 'refs/heads/main' in workflow and 'default: false' in workflow
assert 'gh release create v0.3.5' in workflow and '--prerelease --latest=false' in workflow and '  push:' in workflow and 'branches: [main]' in workflow
assert '\n## v0.3.5 — December 17, 2026 (pre-release)\n' in read('CHANGELOG.md')
assert not (ROOT/'.github/workflows/release-v0.3.4.yml').exists()
assert '\n## v0.3.4 — December 15, 2026 (pre-release)\n' in read('CHANGELOG.md')
assert '\n## v0.3.3 — December 14, 2026 (release candidate)\n' in read('CHANGELOG.md')
assert not (ROOT/'.github/workflows/release-v0.3.3.yml').exists()
assert 'The next planned version, v1.3.3, is now v0.3.3' in read('CHANGELOG.md')
assert 'v1.3.2' not in workflow and 'v1.3.1' not in workflow
assert '\n## v1.3.2\n' in read('CHANGELOG.md')
assert '672 active unresolved' in read('README.md')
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
# CP133: every outstanding load failure has an exact identity and a reproducible rejection.
with (DOCS/'CP133_LOAD_AUDIT.csv').open(encoding='utf-8') as f: load_audit=list(csv.DictReader(f))
with (DOCS/'CP133_LOADER_REPLAY.csv').open(encoding='utf-8') as f: load_replay=list(csv.DictReader(f))
load_set={h for h,r in all_roms.items() if r[3]=='LOAD_FAIL'}
assert len(load_audit)==len(load_replay)==len(load_set)==187
assert {r['sha256'] for r in load_audit}=={r['sha256'] for r in load_replay}==load_set
assert Counter(r['finding'] for r in load_audit)==Counter(DECLARED_PAYLOAD_SHORT=140,TRAINER_OR_PAYLOAD_SHORT=44,RAW_GEOMETRY_COMPLETE=2,INVALID_RAW_HEADER=1)
assert Counter(r['diagnostic_code'] for r in load_replay)==Counter({'3':140,'4':44,'6':1,'5':1,'2':1})
assert all(r['loaded']=='0' and all_roms[r['sha256']][0]==r['stable_id'] for r in load_replay)
assert sum(bool(r['passing_exact_header_prefix_hashes']) for r in load_audit)==64
assert all(not r['passing_full_stored_payload_hashes'] for r in load_audit)
print(f'{version} (v0.3.5 release candidate): 10,783 identities, 1,158 historical resweep entries, 80 historical verdict changes, 194 new passes since v1.3.1, 527 inconclusive; documentary and source hygiene checks PASS')
