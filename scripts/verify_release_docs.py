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
assert counts == Counter(PASS=9782, GRAPHICS_FAIL=87, LOAD_FAIL=116, BAD_ROM=154, INCONCLUSIVE=644)
assert len(all_roms) == 10783
primary = {h:r[3] for h,r in all_roms.items() if r[2]=='NO_BAD_OR_OVERDUMP_LABEL'}
flagged = {h:r[3] for h,r in all_roms.items() if r[2]!='NO_BAD_OR_OVERDUMP_LABEL'}
assert Counter(primary.values()) == Counter(PASS=5610, GRAPHICS_FAIL=21, LOAD_FAIL=12, BAD_ROM=5, INCONCLUSIVE=205)
assert rom_rows(read('DUMP_QUALITY.md')) == flagged
expected_problems = {h:r for h,r in all_roms.items() if r[3]!='PASS'}
assert unified_rows(read('PROBLEM_ROMS.md')) == csv_rows('ROM_PROBLEMS.csv') == expected_problems
assert len(expected_problems)==1001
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
assert version == '0.3.3'
assert len(list((ROOT/'tests').glob('*_test.cpp')))==103
with (DOCS/'CP148_REGRESSION_RESULTS.csv').open(encoding='utf-8', newline='') as f:
    release_regressions = list(csv.DictReader(f))
assert len(release_regressions) == 103
assert {r['test'] for r in release_regressions} == {p.stem for p in (ROOT/'tests').glob('*_test.cpp')}
assert all(r['result']=='PASS' for r in release_regressions)
assert not (ROOT/'CHECKPOINT_HANDOFF.txt').exists(), 'Private checkpoint handoff must not be committed'
assert not (ROOT/'.github/workflows/release-v1.3.2.yml').exists(), 'Retired auto-publishing workflow must be removed'
readme=(ROOT/'README.md').read_text()
for token in ('9,782','10,783','90.72%','1,158','847','147 / 147'):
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
for name,ledger in [('CP143',cp143),('CP144',cp144),('CP145',cp145),('CP146',cp146),('CP147',cp147)]:
    assert {(r['sha256'],r['previous_status'],r['new_status']) for r in cumulative_changes if r['verification_record']==name}=={(r['sha256'],r['previous_status'],r['new_status']) for r in ledger}
assert len(cumulative_changes)==len(changes)+len(cp143)+len(cp144)+len(cp145)+len(cp146)+len(cp147)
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
workflow = (ROOT/'.github/workflows/release-v0.3.3.yml').read_text()
assert 'workflow_dispatch:' in workflow and 'inputs.confirm_release == true' in workflow
assert 'refs/heads/main' in workflow and 'default: false' in workflow
assert 'gh release create v0.3.3' in workflow and '--prerelease --latest=false' in workflow and '  push:' in workflow and 'branches: [main]' in workflow
assert '\n## v0.3.3 — December 14, 2026 (release candidate)\n' in read('CHANGELOG.md')
assert 'The next planned version, v1.3.3, is now v0.3.3' in read('CHANGELOG.md')
assert 'v1.3.2' not in workflow and 'v1.3.1' not in workflow
assert '\n## v1.3.2\n' in read('CHANGELOG.md')
assert '847 active unresolved' in read('README.md')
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
print(f'{version} (CP149 release preparation): 10,783 identities, 1,158 historical resweep entries, 80 historical verdict changes, 80 new passes since v1.3.1, 644 inconclusive; documentary and source hygiene checks PASS')
