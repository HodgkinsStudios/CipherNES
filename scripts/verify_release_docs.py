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
# The sole historically rejected original now proven to pass with required firmware.
fds_gain = 'b8c35aee9f4f3d947b1a09afd0b3826630c2be302beb5bfffc30167a33f47e22'
assert all_roms[fds_gain][3] == 'PASS'
cp061_transitions = list(csv.DictReader((DOCS/'CP061_VERDICTS.csv').open()))
cp061_new_bad = {r['sha256'] for r in cp061_transitions if r['previous_status']=='GRAPHICS_FAIL' and r['new_status']=='BAD_ROM'}
cp063_transitions=list(csv.DictReader((DOCS/'CP063_VERDICTS.csv').open()))
cp063_new_bad = {r['sha256'] for r in cp063_transitions if r['previous_status']=='GRAPHICS_FAIL' and r['new_status']=='BAD_ROM'}
historical_loads = ({h for h,r in all_roms.items() if r[3] in {'LOAD_FAIL','BAD_ROM'}} - cp061_new_bad - cp063_new_bad) | {fds_gain}
assert Counter(r[3] for r in all_roms.values()) == Counter(PASS=9525, GRAPHICS_FAIL=116, LOAD_FAIL=191, BAD_ROM=81, INCONCLUSIVE=870)
primary = {h: r[3] for h,r in all_roms.items() if r[2]=='NO_BAD_OR_OVERDUMP_LABEL'}
flagged = {h: r[3] for h,r in all_roms.items() if r[2]!='NO_BAD_OR_OVERDUMP_LABEL'}
assert Counter(primary.values()) == Counter(PASS=5512, GRAPHICS_FAIL=42, LOAD_FAIL=16, BAD_ROM=1, INCONCLUSIVE=282)
assert Counter(flagged.values()) == Counter(PASS=4013, GRAPHICS_FAIL=74, LOAD_FAIL=175, BAD_ROM=80, INCONCLUSIVE=588)
assert Counter(r[2] for r in all_roms.values()) == Counter(NO_BAD_OR_OVERDUMP_LABEL=5853, BAD_DUMP_LABEL=2579, OVERDUMP_LABEL=2297, BAD_AND_OVERDUMP_LABEL=54)
assert len(all_roms) == 10783
assert rom_rows(read('DUMP_QUALITY.md')) == flagged
expected_problems = {h: r for h,r in all_roms.items() if r[3] != 'PASS'}
assert unified_rows(read('PROBLEM_ROMS.md')) == csv_rows('ROM_PROBLEMS.csv') == expected_problems
assert len(expected_problems) == 1258
for name, expected in (
    ('TEST_ROM_RESULTS.csv', Counter(PASS=237, FAIL=5, UNVERIFIED=50)),
    ('PAL_TEST_ROM_RESULTS.csv', Counter(PASS=14, FAIL=1, UNVERIFIED=1)),
    ('FDS_TEST_ROM_RESULTS.csv', Counter(PASS=2)),
):
    with (DOCS / name).open(encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    assert Counter(row['status'] for row in rows) == expected, name
    assert all(re.fullmatch(r'[0-9a-f]{64}', row['sha256']) for row in rows), name
assert (ROOT / 'VERSION').read_text().strip() == '1.3'
assert len(list((ROOT / 'tests').glob('*_test.cpp'))) == 65
readme = (ROOT / 'README.md').read_text(encoding='utf-8')
for token in ('9,525', '10,783', '88.33%', '1,258', '1,177', '5,512', '5,853', '94.17%', '147 / 147', '65 ROM-free'):
    assert token in readme, token
# Derive every summary row independently from the exact identity register.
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
assert '\n## v1.3\n' in read('CHANGELOG.md')
assert '\n## v1.2.3.1\n' in read('CHANGELOG.md')
assert '\n## v1.2.3\n' in read('CHANGELOG.md')
assert '\n## v1.2.2.1\n' in read('CHANGELOG.md')
assert 'CipherNES Core 1.3' in (ROOT / 'CipherNES_Core/ciphernes_core.cpp').read_text()
assert 'Version 1.3' in (ROOT / 'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
for name in ('README.md', 'docs/ACCURACY.md', 'docs/COMPATIBILITY.md', 'docs/PROBLEM_ROMS.md', 'docs/VERIFICATION_HISTORY.md', 'docs/BUILDING.md', 'docs/CHANGELOG.md', 'docs/README.md', 'docs/CP040_REPORT.md', 'docs/CP041_REPORT.md', 'docs/CP042_REPORT.md', 'docs/CP043_REPORT.md', 'docs/ARCHITECTURE.md'):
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
# Validate CP001–CP060 evidence against the actual previous verdicts, not later promotions.
cp064_current_roms = all_roms
cp064_transitions=list(csv.DictReader((DOCS/'CP064_VERDICTS.csv').open()))
cp063_current_roms = dict(all_roms)
for r in cp064_transitions:
    assert cp063_current_roms[r['sha256']][0]==r['stable_id'] and cp063_current_roms[r['sha256']][3]==r['new_status']
    cp063_current_roms[r['sha256']]=(*cp063_current_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in cp063_current_roms.values())==Counter(PASS=9521,GRAPHICS_FAIL=120,LOAD_FAIL=192,BAD_ROM=80,INCONCLUSIVE=870)
all_roms=cp063_current_roms
cp062_current_roms = dict(all_roms)
for r in cp063_transitions:
    assert cp062_current_roms[r['sha256']][0]==r['stable_id'] and cp062_current_roms[r['sha256']][3]==r['new_status']
    cp062_current_roms[r['sha256']]=(*cp062_current_roms[r['sha256']][:3],r['previous_status'])
assert Counter(r[3] for r in cp062_current_roms.values())==Counter(PASS=9518,GRAPHICS_FAIL=125,LOAD_FAIL=198,BAD_ROM=72,INCONCLUSIVE=870)
all_roms=cp062_current_roms
cp062_transitions=list(csv.DictReader((DOCS/'CP062_VERDICTS.csv').open()))
assert len(cp062_transitions)==2 and len({r['sha256'] for r in cp062_transitions})==2
current_roms=dict(all_roms)
for r in cp062_transitions:
    assert r['previous_status']=='LOAD_FAIL' and r['new_status']=='BAD_ROM' and current_roms[r['sha256']][0]==r['stable_id'] and current_roms[r['sha256']][3]=='BAD_ROM'
    current_roms[r['sha256']]=(*current_roms[r['sha256']][:3],'LOAD_FAIL')
assert Counter(r[3] for r in current_roms.values())==Counter(PASS=9518, GRAPHICS_FAIL=125, LOAD_FAIL=200, BAD_ROM=70, INCONCLUSIVE=870)
assert len(cp061_transitions)==3 and len({r['sha256'] for r in cp061_transitions})==3
assert all(r['previous_status']=='GRAPHICS_FAIL' and current_roms[r['sha256']][0]==r['stable_id'] and current_roms[r['sha256']][3]==r['new_status'] for r in cp061_transitions)
all_roms = dict(current_roms)
for r in cp061_transitions:
    all_roms[r['sha256']] = (*all_roms[r['sha256']][:3], r['previous_status'])
assert Counter(r[3] for r in all_roms.values())==Counter(PASS=9516, GRAPHICS_FAIL=128, LOAD_FAIL=200, BAD_ROM=69, INCONCLUSIVE=870)
# Current checkpoint evidence must match exact historical identities and verdicts.
with (DOCS / 'CP041_STARTUP_RETESTS.csv').open(newline='',encoding='utf-8') as f:
    retests = list(csv.DictReader(f))
assert len(retests)==25 and sum(r['new_status']=='PASS' for r in retests)==7
assert all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['new_status'] for r in retests)
with (DOCS / 'CP041_LOAD_FAILURE_TRIAGE.csv').open(newline='',encoding='utf-8') as f:
    loads=list(csv.DictReader(f))
assert {r['sha256'] for r in loads if r['cp041_status']=='LOAD_FAIL' and r['cp041_exit']=='3'}==historical_loads
with (DOCS / 'CP041_REGRESSIONS.csv').open(newline='',encoding='utf-8') as f:
    regressions=list(csv.DictReader(f))
assert len(regressions)==60 and all(r['compile_exit']=='0' and r['run_exit']=='0' for r in regressions)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP041_ACCURACYCOIN.log')
print('PASS: release documentation, 10,783 unique commercial identities, all problem/dump entries, mapper and priority tables, status headings and summary totals, 310 diagnostic rows, 60 regression sources, version, local links and source hygiene.')

# CP042 final and baseline comparisons, and unchanged loader verdicts.
import json
with (DOCS / 'CP042_STARTUP_RETESTS.csv').open(newline='',encoding='utf-8') as f:
    latest=list(csv.DictReader(f))
assert len(latest)==22 and sum(r['new_status']=='PASS' for r in latest)==5
assert all(r['previous_status']=='GRAPHICS_FAIL' and all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['new_status'] and r['cp041_sample_matches']=='7' for r in latest)
base={r['sha256']:r for r in map(json.loads,read('CP042_BASE_PROBES.jsonl').splitlines())}
final={r['sha256']:r for r in map(json.loads,read('CP042_FINAL_PROBES.jsonl').splitlines())}
assert len(base)==39 and len(final)==40 and set(base)<=set(final)
assert all(r['exit']==0 and len(r['samples'])==7 for r in final.values())
assert all(r['samples']==final[h]['samples'] for h,r in base.items())
assert all(json.loads(r['sample_hashes'])==final[r['sha256']]['samples'] for r in latest)
with (DOCS / 'CP042_LOAD_PAYLOAD_AUDIT.csv').open(newline='',encoding='utf-8') as f:
    audit=list(csv.DictReader(f))
assert len(audit)==36 and len({r['sha256'] for r in audit})==36
assert all(all_roms[r['sha256']][0]==r['stable_id'] and r['sha256'] in historical_loads for r in audit)
assert sum(bool(r['longer_pass_raw_payload_prefix']) for r in audit)==26
assert sum(bool(r['matching_trainer_and_prefix']) for r in audit)==17
assert not any(r['raw_body_equals_passing_mapped_payload'] or r['mapped_payload_equals_passing_mapped_payload'] or r['longer_pass_mapped_payload_suffix'] for r in audit)
with (DOCS / 'CP042_REGRESSIONS.csv').open(newline='',encoding='utf-8') as f:
    fresh=list(csv.DictReader(f))
assert len(fresh)==60 and all(r['compile_exit']=='0' and r['run_exit']=='0' for r in fresh)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP042_ACCURACYCOIN.log')
print('PASS: CP042 paired startup evidence (5 promotions), 273 unchanged repeated samples, 36 loader comparisons, fresh 60 regressions and AccuracyCoin reference hash.')

# CP043 preserves all verdicts and isolates two exact RGB metadata corrections.
with (DOCS / 'CP043_STARTUP_RETESTS.csv').open(newline='',encoding='utf-8') as f:
    new=list(csv.DictReader(f))
assert len(new)==13 and all(r['previous_status']==r['new_status']=='GRAPHICS_FAIL' and all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]=='GRAPHICS_FAIL' for r in new)
b={r['sha256']:r for r in map(json.loads,read('CP043_BASE_PROBES.jsonl').splitlines())}
pre={r['sha256']:r for r in map(json.loads,read('CP043_PRECHANGE_REPEAT.jsonl').splitlines())}
f={r['sha256']:r for r in map(json.loads,read('CP043_FINAL_PROBES.jsonl').splitlines())}
t={r['original_sha256']:r for r in map(json.loads,read('CP043_VS_METADATA_TRIALS.jsonl').splitlines())}
assert len(b)==len(pre)==len(f)==21 and b.keys()==pre.keys()==f.keys() and len(t)==2
assert all(r['exit']==0 and len(r['samples'])==7 and r['samples']==pre[h]['samples'] for h,r in b.items())
assert all(r['exit']==0 and len(r['samples'])==7 and r['samples']==(t[h]['samples'] if h in t else b[h]['samples']) for h,r in f.items())
assert all(r['unchanged_payload'] and r['trial_exit']==0 and r['final_original_matches']==7 for r in t.values())
with (DOCS/'CP043_LOAD_PAYLOAD_AUDIT.csv').open(newline='',encoding='utf-8') as a:
    extended=list(csv.DictReader(a))
assert len(extended)==45 and len({r['sha256'] for r in extended})==45
assert all(r['sha256'] in historical_loads for r in extended)
assert all(r in extended for r in audit)
assert sum(bool(r['longer_pass_raw_payload_prefix']) for r in extended)==30
assert sum(bool(r['matching_trainer_and_prefix']) for r in extended)==17
with (DOCS/'CP043_REGRESSIONS.csv').open(newline='',encoding='utf-8') as a:
    newest=list(csv.DictReader(a))
assert len(newest)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in newest)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP043_ACCURACYCOIN.log')
print('PASS: CP043 13 unchanged graphics verdicts, 133 unaffected and 14 trial-matching corrected samples, 45 cumulative loader audit cases, 60 regressions and AccuracyCoin.')

# CP045: all historical loader rejects audited, only qualified exact hashes reclassified.
with (DOCS/'CP045_BAD_ROM_AUDIT.csv').open(newline='',encoding='utf-8') as a:
    integrity=list(csv.DictReader(a))
assert len(integrity)==270 and len({r['sha256'] for r in integrity})==270
assert {r['sha256'] for r in integrity}==historical_loads
assert all(all_roms[r['sha256']][0]==r['stable_id'] and (all_roms[r['sha256']][3]==r['status'] or (r['status']=='LOAD_FAIL' and (all_roms[r['sha256']][3]=='BAD_ROM' or r['sha256']==fds_gain))) for r in integrity)
confirmed=[r for r in integrity if r['status']=='BAD_ROM']
assert len(confirmed)==29
for r in confirmed:
    assert r['qualifying_control_sha256'] and r['missing_tail_sha256'] and not r['complete_payload_matches']
    assert int(r['declared_bytes'])-int(r['actual_bytes'])==int(r['missing_prg'])+int(r['missing_chr'])>1024
    assert not int(r['header_hex'][12:14],16)&4 and (int(r['actual_bytes'])-16)%1024
    assert all(all_roms[h][3]=='PASS' for h in r['qualifying_control_sha256'].split(';'))
    assert len(r['qualifying_control_sha256'].split(';'))==len(r['missing_tail_sha256'].split(';'))
with (DOCS/'CP045_LOADER_REJECTIONS.csv').open(newline='',encoding='utf-8') as a:
    rejects=list(csv.DictReader(a))
assert len(rejects)==29 and {r['sha256'] for r in rejects}=={r['sha256'] for r in confirmed}
assert all(r['exit']=='3' and r['stdout']=='LOAD_FAIL' and 'Truncated cartridge payload' in r['stderr'] for r in rejects)
print('PASS: CP045 full 270-case exact-hash integrity audit; 29 BAD_ROM classifications and fresh loader rejections; 241 retained LOAD_FAIL.')

# CP046: exact 512-byte shortage, complete matching trainer/PRG and non-repeated CHR tail.
with (DOCS/'CP046_TRAINER_TAIL_AUDIT.csv').open(newline='',encoding='utf-8') as a:
    trainer=list(csv.DictReader(a))
assert len(trainer)==73 and len({r['sha256'] for r in trainer})==73
assert {r['sha256'] for r in trainer}=={r['sha256'] for r in integrity if r['status']=='LOAD_FAIL' and int(r['declared_bytes'] or 0)-int(r['actual_bytes'])==512}
extra=[r for r in trainer if r['new_status']=='BAD_ROM']
assert len(extra)==8
assert all(all_roms[r['sha256']][3]==r['new_status'] and r['loader_exit']=='3' and 'Truncated cartridge payload' in r['loader_diagnostic'] for r in trainer)
for r in extra:
    assert r['trainer_bytes']=='512' and r['missing_prg']=='0' and r['missing_chr']=='512' and not r['complete_payload_matches']
    assert r['trainer_sha256'] and r['missing_tail_sha256'] and r['qualifying_control_sha256']
    assert all(int(x)>=16 for x in r['tail_distinct_values'].split(';')) and all(x=='False' for x in r['tail_repeated_in_control'].split(';'))
    assert all(all_roms[h][3]=='PASS' for h in r['qualifying_control_sha256'].split(';'))
assert {r['sha256'] for r in extra+confirmed}<={h for h,r in all_roms.items() if r[3]=='BAD_ROM'}
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP046_ACCURACYCOIN.log')
with (DOCS/'CP046_REGRESSIONS.csv').open(newline='',encoding='utf-8') as a:
    fresh=list(csv.DictReader(a))
assert len(fresh)==60 and all(r['compile_exit']=='0' and r['run_exit']=='0' for r in fresh)
print('PASS: CP046 73 fresh rejections, eight additional confirmed CHR truncations, 37 cumulative BAD_ROM, fresh AccuracyCoin and 60 regressions.')

# CP047: trace actual distinctive absent CHR tiles in the complete controls.
with (DOCS/'CP047_ALIGNED_CHR_AUDIT.csv').open(newline='',encoding='utf-8') as a:
    aligned=list(csv.DictReader(a))
with (DOCS/'CP047_EXTENDED_CHR_AUDIT.csv').open(newline='',encoding='utf-8') as a:
    longer=list(csv.DictReader(a))
assert len(aligned)==233 and len({r['sha256'] for r in aligned})==233
assert {r['sha256'] for r in aligned}=={r['sha256'] for r in integrity}-{r['sha256'] for r in extra+confirmed}
assert sum(bool(r['control_frames']) for r in aligned)==22
new=[r for r in aligned if r['new_status']=='BAD_ROM']
assert len(new)==13 and len(longer)==9
assert {r['sha256'] for r in longer}=={r['sha256'] for r in aligned if r['control_frames'] and r['new_status']=='LOAD_FAIL'}
late=[r for r in longer if r['new_status']=='BAD_ROM']
assert len(late)==1
for r in new:
    assert r['original_exit']=='3' and 'Truncated cartridge payload' in r['original_diagnostic']
    assert int(r['missing_bytes'])>=1024 and int(r['missing_bytes'])%1024==0 and not r['complete_payload_matches']
    assert r['control_geometry'].endswith(' 1') and r['control_frames']=='600' and int(r['trace_unique_tiles_read'])>=16
    assert r['control_tail_sha256'] and r['control_frame_sha256'] and all_roms[r['control_sha256']][3]=='PASS'
for r in late:
    assert r['plain_match']=='True' and r['trace_exit']=='0' and int(r['trace_unique_tiles_read'])>=16 and r['frames']=='1800'
assert {r['sha256'] for r in extra+confirmed+new+late}<={h for h,r in all_roms.items() if r[3]=='BAD_ROM'}
assert all(all_roms[r['sha256']][3]==('BAD_ROM' if r['sha256'] in {x['sha256'] for x in new+late} else 'LOAD_FAIL') or (r['new_status']=='LOAD_FAIL' and (all_roms[r['sha256']][3]=='BAD_ROM' or r['sha256']==fds_gain)) for r in aligned)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP047_ACCURACYCOIN.log')
with (DOCS/'CP047_REGRESSIONS.csv').open(newline='',encoding='utf-8') as a:
    fresh=list(csv.DictReader(a))
assert len(fresh)==60 and all(r['compile_exit']=='0' and r['run_exit']=='0' for r in fresh)
print('PASS: CP047 22 fresh original rejections, 13 initial and 1 extended runtime-confirmed CHR truncations; 51 cumulative BAD_ROM; exact AccuracyCoin and 60 regressions.')

# Release-wide documentation local link checks (URLs are not fetched).
from urllib.parse import unquote
for path in [ROOT / 'README.md', ROOT / 'THIRD_PARTY_NOTICES.md', ROOT / 'tests/accuracy/README.md', *sorted(DOCS.glob('*.md'))]:
    for target in re.findall(r'\]\(([^)]+)\)', path.read_text(encoding='utf-8')):
        if target.startswith(('http:', 'https:', '#', 'mailto:')):
            continue
        target = unquote(target.split('#', 1)[0])
        if target:
            assert (path.parent / target).exists(), (path, target)
assert 'confirm_release' in (ROOT / '.github/workflows/release-v1.2.3.yml').read_text()
print('PASS: v1.2.3 version alignment, release workflow presence and local documentation links.')

# CP048: exact-prefix PRG and compatible legacy-header variant evidence.
prg=list(csv.DictReader((DOCS/'CP048_PRG_AUDIT.csv').open()))
hdr=list(csv.DictReader((DOCS/'CP048_HEADER_VARIANT_AUDIT.csv').open()))
prior={r['sha256'] for r in extra+confirmed+new+late}
assert len(prg)==len(hdr)==219 and {r['sha256'] for r in prg}=={r['sha256'] for r in hdr}=={r['sha256'] for r in integrity}-prior
newp=[r for r in prg if r['status']=='BAD_ROM']; newh=[r for r in hdr if r['status']=='BAD_ROM']
assert len(newp)==1 and len(newh)==14
for r in newp+newh:
    assert r['original_exit']=='3' and 'Truncated cartridge payload' in r['original_diagnostic'] and r['geometry'].endswith(' 1') and all_roms[r['control_sha256']][3]=='PASS' and r['frame_sha256']
for r in newp:
    assert int(r['distinct_accessed_blocks'])>=4 and int(r['distinct_accessed_bytes'])>=16
for r in newh:
    assert int(r['accessed_blocks'])>=(4 if r['kind']=='PRG' else 16) and int(r['accessed_bytes'])>=16 and not r['complete_prefix_matches']
assert len(prior|{r['sha256'] for r in newp+newh})==66
assert prior|{r['sha256'] for r in newp+newh}<={h for h,r in all_roms.items() if r[3]=='BAD_ROM'}
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP048_ACCURACYCOIN.log')
reg=list(csv.DictReader((DOCS/'CP048_REGRESSIONS.csv').open())); assert len(reg)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg)
print('PASS: CP048 15 new runtime-backed BAD_ROM verdicts, 66 cumulative, exact AccuracyCoin and 60 regressions.')

# CP049: only exact demonstrated new verdicts may differ from CP048.
short=list(csv.DictReader((DOCS/'CP049_SHORTAGE_AUDIT.csv').open()))
assert len(short)==5
qualified=[r for r in short if r['status']=='BAD_ROM']
assert len(qualified)==2
for r in qualified:
    assert r['original_exit']=='3' and 'Truncated cartridge payload' in r['original_diagnostic']
    assert r['geometry'].endswith(' 1') and r['plain_match']=='True' and r['frames']=='900'
    assert int(r['accessed_blocks']) >= (4 if int(r['missing_prg']) else 16) and int(r['accessed_bytes'])>=16
    assert all_roms[r['control_sha256']][3]=='PASS' and all_roms[r['sha256']][3]=='BAD_ROM'
assert prior|{r['sha256'] for r in newp+newh+qualified}=={h for h,r in all_roms.items() if r[3]=='BAD_ROM'}-{"0c58bd256237c604e77a7c7cdde977e85f4c43add7f56a88774f387bcd269d0a"}
fd=list(csv.DictReader((DOCS/'CP049_FDS_EVIDENCE.csv').open()));assert len(fd)==1
r=fd[0];assert r['sha256']==fds_gain and r['previous_status']=='LOAD_FAIL' and r['new_status']=='PASS'
assert r['mapper']=='20' and r['no_bios_exit']=='3' and r['with_bios_exit']=='0'
assert r['bios_sha1']=='57fe1bdee955bb48d357e463ccbf129496930b62' and r['bios_bytes']=='8192'
assert r['title_sha256']==r['repeat_title_sha256'] and len({r['title_sha256'],r['start_sha256'],r['move_sha256'],r['final_sha256']})==4
assert (DOCS/r['input_sequence']).exists()
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP049_ACCURACYCOIN.log')
reg=list(csv.DictReader((DOCS/'CP049_REGRESSIONS.csv').open()));assert len(reg)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg)
print('PASS: CP049 one exact FDS startup gain, two confirmed BAD_ROM, 201 LOAD_FAIL, 68 BAD_ROM, fresh AccuracyCoin and 60 regressions.')

# CP050: one additional exact interior deletion, two separate FDS diagnostics.
audit50=list(csv.DictReader((DOCS/'CP050_INTERNAL_DELETION_AUDIT.csv').open()))
assert len(audit50)==27 and all(r['original_available']=='True' for r in audit50)
assert sum(r['exact_deletion']=='True' for r in audit50)==2
rt=list(csv.DictReader((DOCS/'CP050_INTERNAL_DELETION_RUNTIME.csv').open())); assert len(rt)==1
r=rt[0]; assert all_roms[r['sha256']][3]=='BAD_ROM' and all_roms[r['control_sha256']][3]=='PASS'
assert r['original_exit']=='3' and r['deleted_bytes']=='54' and r['geometry'].endswith(' 1')
assert r['trace_sha256']==r['plain_sha256'] and int(r['shifted_address_different_bytes'])==8302 and int(r['shifted_tile_positions'])==598
fd50=list(csv.DictReader((DOCS/'CP050_FDS_IRQ_EVIDENCE.csv').open())); assert len(fd50)==2
assert {r['sha256'] for r in fd50}=={r['sha256'] for r in csv.DictReader((DOCS/'FDS_TEST_ROM_RESULTS.csv').open())}
assert all(r['displayed_success']==r['displayed_total']=='21' and r['exit']=='0' and r['frame600_sha256']==r['frame2400_sha256']==r['frame3008_sha256'] for r in fd50)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP050_ACCURACYCOIN.log')
reg=list(csv.DictReader((DOCS/'CP050_REGRESSIONS.csv').open())); assert len(reg)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg)
print('PASS: CP050 exact interior deletion, two FDS diagnostic passes, 200 LOAD_FAIL and 69 BAD_ROM, fresh regressions and AccuracyCoin.')

# CP051: original/control startup samples and preserved untested queue.
e51=list(csv.DictReader((DOCS/'CP051_PAIRED_STARTUP.csv').open())); assert len(e51)==20
assert all(r['previous_status']=='INCONCLUSIVE' and r['new_status']=='PASS' and all_roms[r['sha256']][3]=='PASS' and all_roms[r['reference_sha256']][3]=='PASS' for r in e51)
p51=[json.loads(l) for l in read('CP051_PROBE_RESULTS.jsonl').splitlines()]; assert len(p51)==29
assert sum(len(r['samples']['original']) for r in p51)==470
assert all(r['match'] and r['original_exit']==r['reference_exit']==0 and r['samples']['original']==r['samples']['reference'] for r in p51)
assert all(any(p['sha256']==r['sha256'] and p['frames']==int(r['frames']) and p['samples']['original'][r['visual_frame']]==r['visual_frame_sha256'] for p in p51) for r in e51)
q51=list(csv.DictReader((DOCS/'CP051_REMAINING_PAIR_QUEUE.csv').open()));assert len(q51)==78 and all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in q51)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP051_ACCURACYCOIN.log')
reg=list(csv.DictReader((DOCS/'CP051_REGRESSIONS.csv').open()));assert len(reg)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg)
print('PASS: CP051 20 original startup promotions, 470 matching sample pairs, 78 remaining queued pairs, 60 regressions and exact AccuracyCoin.')

# CP052: only visually supported original startup verdicts, paired evidence and queue partition.
e52=list(csv.DictReader((DOCS/'CP052_PAIRED_STARTUP.csv').open())); assert len(e52)==18
p52=[json.loads(l) for l in read('CP052_PROBE_RESULTS_ALL.jsonl').splitlines()]; assert len(p52)==27 and sum(len(r['samples']['original']) for r in p52)==410
assert all(r['match'] and r['original_exit']==r['reference_exit']==0 and r['samples']['original']==r['samples']['reference'] for r in p52)
assert all(all_roms[r['sha256']][3]=='PASS' and all_roms[r['reference_sha256']][3]=='PASS' and any(p['sha256']==r['sha256'] and p['frames']==int(r['frames']) and p['samples']['original'][r['visual_frame']]==r['visual_frame_sha256'] for p in p52) for r in e52)
q52=list(csv.DictReader((DOCS/'CP052_REMAINING_PAIR_QUEUE.csv').open())); assert len(q52)==60 and all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in q52)
assert {r['sha256'] for r in q51}=={r['sha256'] for r in q52}|{r['sha256'] for r in e52}
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP052_ACCURACYCOIN.log')
print('PASS: CP052 18 promotions, 410 matching samples, 60 remaining pairs, exact AccuracyCoin.')

reg52=list(csv.DictReader((DOCS/'CP052_REGRESSIONS.csv').open())); assert len(reg52)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg52)
print('PASS: CP052 fresh 60/60 assertion-enabled regressions.')

# CP053 exact-pair evidence and preserved queue.
e53=list(csv.DictReader((DOCS/'CP053_PAIRED_STARTUP.csv').open())); assert len(e53)==17
p53=[json.loads(l) for l in read('CP053_PROBE_RESULTS_ALL.jsonl').splitlines()]; assert len(p53)==31 and sum(len(r['samples']['original']) for r in p53)==530
assert all(r['match'] and r['original_exit']==r['reference_exit']==0 and r['samples']['original']==r['samples']['reference'] for r in p53)
assert all(all_roms[r['sha256']][3]=='PASS' and all_roms[r['reference_sha256']][3]=='PASS' and any(p['sha256']==r['sha256'] and p['frames']==int(r['frames']) and p['samples']['original'][r['visual_frame']]==r['visual_frame_sha256'] for p in p53) for r in e53)
q53=list(csv.DictReader((DOCS/'CP053_REMAINING_PAIR_QUEUE.csv').open())); assert len(q53)==43 and all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in q53)
assert {r['sha256'] for r in q52}=={r['sha256'] for r in q53}|{r['sha256'] for r in e53}
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP053_ACCURACYCOIN.log')
reg53=list(csv.DictReader((DOCS/'CP053_REGRESSIONS.csv').open())); assert len(reg53)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg53)
print('PASS: CP053 17 promotions, 530 matching samples, 43 remaining pairs, fresh 60 regressions and exact AccuracyCoin.')

# CP054 exact-pair evidence and preserved queue.
e54=list(csv.DictReader((DOCS/'CP054_PAIRED_STARTUP.csv').open())); assert len(e54)==36
p54=[json.loads(l) for l in read('CP054_PROBE_RESULTS_ALL.jsonl').splitlines()]; assert len(p54)==47 and sum(len(r['samples']['original']) for r in p54)==650
assert all(r['match'] and r['original_exit']==r['reference_exit']==0 and r['samples']['original']==r['samples']['reference'] for r in p54)
assert all(all_roms[r['sha256']][3]=='PASS' and all_roms[r['reference_sha256']][3]=='PASS' and any(p['sha256']==r['sha256'] and p['frames']==int(r['frames']) and p['samples']['original'][r['visual_frame']]==r['visual_frame_sha256'] for p in p54) for r in e54)
q54=list(csv.DictReader((DOCS/'CP054_REMAINING_PAIR_QUEUE.csv').open())); assert len(q54)==7 and all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in q54)
assert {r['sha256'] for r in q53}=={r['sha256'] for r in q54}|{r['sha256'] for r in e54}
assert len(list(csv.DictReader((DOCS/'CP054_NEW_MAPPER_PAIR_QUEUE.csv').open())))==44
print('PASS: CP054 36 promotions, 650 matching samples, 7 remaining pairs, CP053 accuracy and regression results inherited.')

# CP055 multi-mapper exact-pair and direct startup evidence.
e55=list(csv.DictReader((DOCS/'CP055_PAIRED_STARTUP.csv').open())); s55=list(csv.DictReader((DOCS/'CP055_DIRECT_STARTUP.csv').open())); assert len(e55)==35 and len(s55)==32
pr55=[json.loads(l) for l in read('CP055_PAIRED_RUNS.jsonl').splitlines()]; sr55=[json.loads(l) for l in read('CP055_DIRECT_RUNS.jsonl').splitlines()]; assert len(pr55)==56 and len(sr55)==65
assert len({r['sha256'] for r in e55+s55})==67
assert all(all_roms[r['sha256']][3]=='PASS' for r in e55+s55)
assert all(any(x['sha256']==r['sha256'] and x['frames']==int(r['frames']) and x['match'] and x['original_exit']==x['reference_exit']==0 and x['samples']['original']==x['samples']['reference'] and x['samples']['original'][r['visual_frame']]==r['visual_frame_sha256'] for x in pr55) and all_roms[r['reference_sha256']][3]=='PASS' for r in e55)
assert all(any(x['sha256']==r['sha256'] and x['exit']==0 and len(x['samples'])==10 and x['samples'][r['visual_frame']]==r['visual_frame_sha256'] for x in sr55) for r in s55)
assert all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in csv.DictReader((DOCS/'CP055_REMAINING_MAPPER_PAIR_QUEUE.csv').open()))
assert all(all_roms[r['sha256']][3] in {'INCONCLUSIVE','PASS'} for r in csv.DictReader((DOCS/'CP055_REMAINING_DIRECT_QUEUE.csv').open()))
print('PASS: CP055 35 paired + 32 direct startup promotions; 103 since CP053; unchanged production baseline.')

# CP056: direct fresh sweep evidence, successful execution does not imply PASS.
sw056=[json.loads(l) for l in read('CP056_SWEEP_RUNS.jsonl').splitlines()]; se056=list(csv.DictReader((DOCS/'CP056_SWEEP_STARTUP.csv').open())); sq056=list(csv.DictReader((DOCS/'CP056_SWEEP_QUEUE.csv').open())); assert len(sw056)==661 and len(se056)==12 and len(sq056)==1083
assert len({x['sha256'] for x in sw056})==len(sw056); assert len({x['sha256'] for x in sq056})==1083
assert all(all_roms[x['sha256']][0]==x['stable_id'] for x in sq056); assert all(all_roms[x['sha256']][3]=='PASS' and any(y['sha256']==x['sha256'] and y['exit']==0 and y['samples'][x['visual_frame']]==x['visual_frame_sha256'] for y in sw056) for x in se056)
assert {x['sha256'] for x in sq056 if x['sweep_state']!='NOT_YET_RUN'}=={x['sha256'] for x in sw056}
print('PASS: CP056 exact-hash sweep coverage and evidence; no unreviewed execution promoted.')

# CP057: direct fresh sweep evidence, successful execution does not imply PASS.
sw057=[json.loads(l) for l in read('CP057_SWEEP_RUNS.jsonl').splitlines()]; se057=list(csv.DictReader((DOCS/'CP057_SWEEP_STARTUP.csv').open())); sq057=list(csv.DictReader((DOCS/'CP057_SWEEP_QUEUE.csv').open())); assert len(sw057)==1083 and len(se057)==182 and len(sq057)==1083
assert len({x['sha256'] for x in sw057})==len(sw057); assert len({x['sha256'] for x in sq057})==1083
assert all(all_roms[x['sha256']][0]==x['stable_id'] for x in sq057); assert all(all_roms[x['sha256']][3]=='PASS' and any(y['sha256']==x['sha256'] and y['exit']==0 and y['samples'][x['visual_frame']]==x['visual_frame_sha256'] for y in sw057) for x in se057)
assert {x['sha256'] for x in sq057 if x['sweep_state']!='NOT_YET_RUN'}=={x['sha256'] for x in sw057}
print('PASS: CP057 exact-hash sweep coverage and evidence; no unreviewed execution promoted.')

# CP058 release packaging: preserve executable modes in Git and source ZIPs.
for name in ('build_ubuntu.sh', 'run_ciphernes.sh', 'scripts/package_linux_release.sh', 'tests/build_all_regressions.sh'):
    assert (ROOT / name).stat().st_mode & 0o111, f'Release script is not executable: {name}'
print('PASS: CP058 required release scripts have executable permissions.')

# CP059 fresh extended evidence.
q59=list(csv.DictReader((DOCS/"CP059_INVESTIGATION_QUEUE.csv").open())); s59=list(csv.DictReader((DOCS/"CP059_STARTUP.csv").open())); r59={r["stable_id"]:r for r in map(json.loads,read("CP059_EXTENDED_RUNS.jsonl").splitlines())}
assert len(q59)==889 and len(s59)==4 and len(r59)==42
assert all(all_roms[r["sha256"]][0]==r["stable_id"] and (all_roms[r["sha256"]][3]==r["status"] or r["status"]=="INCONCLUSIVE" and all_roms[r["sha256"]][3]=="PASS") for r in q59)
assert all(r["exit"]==0 and len(r["samples"])==30 for r in r59.values())
assert all(all_roms[r["sha256"]][3]=="PASS" and r59[r["stable_id"]]["samples"][r["visual_frame"]]==r["visual_frame_sha256"] for r in s59)
print("PASS: CP059 exact identity, extended evidence and promotion ledger.")

# CP060 extended and passing control evidence.
q60=list(csv.DictReader((DOCS/'CP060_INVESTIGATION_QUEUE.csv').open())); s60=list(csv.DictReader((DOCS/'CP060_STARTUP.csv').open())); r60={r['stable_id']:r for r in map(json.loads,read('CP060_EXTENDED_RUNS.jsonl').splitlines())}; c60={r['stable_id']:r for r in map(json.loads,read('CP060_CONTROL_RUNS.jsonl').splitlines())}; p60=list(map(json.loads,read('CP060_PAIR_RESULTS.jsonl').splitlines()))
assert len(q60)==885 and len(s60)==15 and len(r60)==36 and len(c60)==7 and len(p60)==8
assert {r['sha256'] for r in q60}=={r['sha256'] for r in q59 if r['status']=='INCONCLUSIVE'}
assert all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['status'] for r in q60)
assert {r['sha256'] for r in s60}=={r['sha256'] for r in q60 if r['status']=='PASS'}
assert all(r['exit']==0 and len(r['samples'])==30 and all_roms[r['sha256']][0]==r['stable_id'] for r in list(r60.values())+list(c60.values()))
assert all(all_roms[r['sha256']][3]=='PASS' for r in c60.values())
assert all(r60[r['stable_id']]['samples'][r['visual_frame']]==r['visual_frame_sha256'] for r in s60)
for pair in p60:
    a=r60[pair['target']['stable_id']]; b=c60[pair['reference']['stable_id']]
    assert pair['matching_frames']==sorted([k for k,v in a['samples'].items() if b['samples'].get(k)==v],key=int)
assert sum(len(p['matching_frames'])==30 for p in p60)==6
assert all(not r['reference_id'] or c60[r['reference_id']]['sha256']==r['reference_sha256'] and r60[r['stable_id']]['samples']==c60[r['reference_id']]['samples'] for r in s60)
print('PASS: CP060 36 exact target runs, 7 controls, 15 promotions, 6 full sampled matches.')

# CP061: validate repaired original/control evidence, integrity proof, and untouched known-failure cohort.
all_roms = current_roms
q61=list(csv.DictReader((DOCS/'CP061_KNOWN_FAIL_LEDGER.csv').open())); l61=[json.loads(x) for x in read('CP061_LOAD_RETESTS.jsonl').splitlines()]; b61={r['stable_id']:r for r in map(json.loads,read('CP061_BASELINE_GRAPHICS.jsonl').splitlines())}; f61={r['stable_id']:r for r in map(json.loads,read('CP061_FINAL_GRAPHICS.jsonl').splitlines())}
assert len(q61)==328 and Counter(r['status'] for r in q61)==Counter(GRAPHICS_FAIL=128,LOAD_FAIL=200)
assert len({r['sha256'] for r in q61})==328 and all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['current_status'] for r in q61)
assert {r['sha256'] for r in q61 if r['status']!=r['current_status']}=={r['sha256'] for r in cp061_transitions}
assert len(l61)==24 and all(r['baseline_exit']==r['final_exit']==3 and 'Truncated cartridge payload' in r['final_log'] and all_roms[r['sha256']][3]=='LOAD_FAIL' for r in l61)
assert len(b61)==6 and len(f61)==6 and all(r['exit']==0 and len(r['samples'])==30 and all_roms[r['sha256']][0]==r['stable_id'] for r in list(b61.values())+list(f61.values()))
assert Counter(r['new_status'] for r in cp061_transitions)==Counter(PASS=2,BAD_ROM=1)
for r in cp061_transitions:
    if r['new_status']=='PASS':
        a=f61[r['stable_id']]; c=f61[r['reference_id']]; assert a['samples']==c['samples'] and a['samples']!=b61[r['stable_id']]['samples'] and a['samples'][r['visual_frame']]==r['visual_frame_sha256'] and all_roms[c['sha256']][3]=='PASS'
assert f61['M0000-000897']['samples']==f61['M0000-000896']['samples']
g61=list(csv.DictReader((DOCS/'CP061_NROM_GEOMETRY.csv').open())); assert len(g61)==2 and all(r['all_payload_present']=='True' and r['prg_bank_sha256']==r['second_prg_bank_sha256']==r['control_prg_sha256'] and r['chr_sha256']==r['control_chr_sha256'] and r['final_control_matches']=='30' for r in g61)
bad61=list(csv.DictReader((DOCS/'CP061_BAD_ROM_EVIDENCE.csv').open())); assert len(bad61)==1
r=bad61[0];assert all_roms[r['sha256']][3]=='BAD_ROM' and r['original_prg_sha256']==r['canonical_prg_sha256'] and r['original_chr_sha256']==r['canonical_prg_first_half_sha256'] and r['canonical_chr_full_sequence_absent']=='True' and r['expanded_exact_prefix']=='True' and r['paired_plane_absent_tiles_read']=='74' and r['trace_differing_chr_bytes_read']=='1317' and r['trace_frame_sha256']==r['plain_frame_sha256']
reg61=list(csv.DictReader((DOCS/'CP061_REGRESSIONS.csv').open()));assert len(reg61)==60 and all(r['compile_exit']==r['run_exit']=='0' for r in reg61)
assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read('CP061_ACCURACYCOIN.log')
assert len(list(csv.DictReader((DOCS/'CP061_STATE_RESULTS.csv').open())))==4 and all(r['exit']=='0' for r in csv.DictReader((DOCS/'CP061_STATE_RESULTS.csv').open()))
print('PASS: CP061 2 exact NROM repairs, 1 confirmed CHR replacement, 24 reproducible loader failures, 60 fresh regressions, exact AccuracyCoin and state replay; all 328 original known-failure identities retained.')

# CP062 evidence: preserve CP061 historical tests and verify current MMC1 ledger.
all_roms=cp062_current_roms
q62=list(csv.DictReader((DOCS/'CP062_MMC1_LEDGER.csv').open())); b62=[json.loads(x) for x in read('CP062_MMC1_BASELINE.jsonl').splitlines()]; e62=[json.loads(x) for x in read('CP062_MMC1_EXTENDED.jsonl').splitlines()]
assert len(q62)==90 and Counter(r['status'] for r in q62)==Counter(GRAPHICS_FAIL=37,LOAD_FAIL=53)
assert all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['current_status'] for r in q62)
assert Counter((r['status'],r['exit']) for r in b62)==Counter({('LOAD_FAIL',3):53,('GRAPHICS_FAIL',0):37,('PASS',0):2})
assert len(e62)==6 and all(r['exit']==0 and len(r['samples'])==30 for r in e62)
assert all(int(r['accessed_distinct_missing_blocks'])>0 and int(r['deleted_bytes'])>0 and r['trace_sha256']==r['plain_sha256'] for r in cp062_transitions)
assert len(list(csv.DictReader((DOCS/'CP062_MMC1_REMAINING.csv').open())))==88
print('PASS: CP062 all 90 MMC1 confirmed-failure originals retested, 2 missing-data classifications, six extended executions, unchanged production build and inherited accuracy evidence.')

# CP063 evidence
all_roms=cp063_current_roms
assert len(cp063_transitions)==11
assert Counter((r['previous_status'],r['new_status']) for r in cp063_transitions)==Counter({('GRAPHICS_FAIL','PASS'):3,('LOAD_FAIL','BAD_ROM'):6,('GRAPHICS_FAIL','BAD_ROM'):2})
assert all(all_roms[r['sha256']][0]==r['stable_id'] and all_roms[r['sha256']][3]==r['new_status'] for r in cp063_transitions)
for r in cp063_transitions:
    if r['new_status']=='PASS': assert len(json.loads(r['framebuffer_matches']))==6
    else: assert int(r['used_distinct_missing_tiles'])>0 and r['trace_sha256']==r['plain_sha256']
assert len(list(csv.DictReader((DOCS/'CP063_MMC1_REMAINING.csv').open())))==77
print('PASS: CP063 3 paired startup passes, 8 proven damaged originals, 77 remaining MMC1 confirmed failures.')

# CP064 evidence
assert len(cp064_transitions)==5
assert Counter((r['previous_status'],r['new_status']) for r in cp064_transitions)==Counter({('GRAPHICS_FAIL','PASS'):4,('LOAD_FAIL','BAD_ROM'):1})
assert all(cp064_current_roms[r['sha256']][0]==r['stable_id'] and cp064_current_roms[r['sha256']][3]==r['new_status'] for r in cp064_transitions)
m64=json.loads(read('CP064_PAIRED_MATCHES.json')); t64=json.loads(read('CP064_DELETION_TRACES.json')); p64=[json.loads(x) for x in read('CP064_PAIRED_RUNS.jsonl').splitlines()]; assert len(t64)==12 and len(p64)==27 and all(r['exit']==0 and len(r['samples'])==9 for r in p64)
for r in cp064_transitions:
    if r['new_status']=='PASS': assert m64[r['stable_id']]['matches']==['f1200','f1320','f1560','f1800']
    else:
        t=next(x for x in t64 if x['id']==r['stable_id']);assert t['orig_exit']==3 and t['used_chr_tiles']==596 and t['used_prg_blocks']==179 and t['trace_sha256']==t['plain_sha256']
assert len(list(csv.DictReader((DOCS/'CP064_MMC1_REMAINING.csv').open())))==72
print('PASS: CP064 four matching interactive startup passes, one confirmed missing-data original, 72 remaining MMC1 confirmed failures.')

# CP065: exact diagnostic identity, no status promotion for altered variants.
with (DOCS/'TEST_ROM_RESULTS.csv').open(newline='') as f:
    row184=next(r for r in csv.DictReader(f) if r['id']=='184')
assert row184['sha256']=='604f62f39f4212e4719cd12d1ea9e5a3be802e879070a0806e3b0d55a6ff0d4f' and row184['status']=='PASS' and row184['cp065_prior_status']=='LOAD_FAIL'
assert '228 PASS, 9 FAIL, 0 LOAD_FAIL, 55 UNVERIFIED' in read('CP065_REPORT.md')
assert 'PASS: original music demo plays audio and advances song on START twice' in read('CP065_LINUSMUS_INTERACTION.txt')
with (DOCS/'CP065_REGRESSIONS.csv').open(newline='') as f: cp065_reg=list(csv.DictReader(f))
assert len(cp065_reg)==60 and all(r['exit']=='0' for r in cp065_reg)
print('PASS: CP065 one original scoped audio/track-change diagnostic promotion, 60 regression results.')

# CP066: two original scoped passes, historical default-profile results retained.
with (DOCS/'TEST_ROM_RESULTS.csv').open(newline='') as f: cp066_rows={int(x['id']):x for x in csv.DictReader(f)}
for i,h in [(295,'ef6f28af4f9f893f696be477540373d912cc1b873146ba90273d099988d8e0cc'),(307,'13c395e4f783d712cf96cf8cd5bfcafabb52453d18dbbd81ddb63a27b4b43f91')]:
    x=cp066_rows[i]; assert x['sha256']==h and x['status']=='PASS' and x['cp066_default_result']=='FAIL' and x['cp066_supported_profile_result']=='PASS composite'
for i in [126,133,139,183,233,290,293]: assert cp066_rows[i]['cp066_prior_status']=='FAIL' and cp066_rows[i]['cp066_default_result']=='FAIL'
for i in [183,233,290,293]: assert cp066_rows[i]['status']=='FAIL'
with (DOCS/'CP066_REGRESSIONS.csv').open(newline='') as f: cp066_reg=list(csv.DictReader(f))
assert len(cp066_reg)==61 and all(x['exit']=='0' for x in cp066_reg)
assert '237 PASS, 5 FAIL, 0 LOAD_FAIL and 50 UNVERIFIED' in readme
print('PASS: CP066 original scoped composite passes and 61 regression results.')

# CP067: preserve original legacy failures while recording independent controls.
assert all(cp066_rows[i]['status']=='FAIL' and cp066_rows[i]['cp067_verification'].startswith('FRESH_REPRODUCED') for i in (290,293))
with (DOCS/'CP067_REGRESSIONS.csv').open(newline='') as f: cp067_reg=list(csv.DictReader(f))
assert len(cp067_reg)==62 and all(x['exit']=='0' for x in cp067_reg)
with (DOCS/'CP067_SPRITE_CONTROLS.csv').open(newline='') as f: cp067_sprite=list(csv.DictReader(f))
assert len(cp067_sprite)==16 and all(x['visual_result']=='PASSED' and x['sha256']==cp066_rows[int(x['id'])]['sha256'] for x in cp067_sprite)
assert (DOCS/'CP067_NESTRESS_PHASES.txt').read_text().count('collision_ok=0 collision_fail=1 overflow_ok=0 overflow_fail=1')==20
assert (DOCS/'CP067_PRIVATE_CONTROLS.txt').read_text().count('collision_ok=1 collision_fail=0 overflow_ok=1 overflow_fail=0')==2
print('PASS: CP067 legacy originals, private controls, 16 sprite ROMs, 62 regressions.')

# CP068: three original scoped PASS results, historical default failures preserved.
cp068_ids={126,133,139}
for i in cp068_ids:
    r=cp066_rows[i];assert r['status']=='PASS' and r['cp068_prior_status']=='FAIL' and r['cp068_default_result']=='FAIL' and r['cp068_intended_result']=='PASS'
with (DOCS/'CP068_MMC3_PROFILE_RETESTS.csv').open(newline='') as f: profile_rows=list(csv.DictReader(f))
assert len(profile_rows)==25 and all(r['exit']=='0' and r['sha256']==cp066_rows[int(r['id'])]['sha256'] for r in profile_rows)
for i in cp068_ids:
    outcomes={r['profile']:r['authored_result'] for r in profile_rows if int(r['id'])==i};assert outcomes=={'default':'FAIL','alternate':'PASS'}
assert {int(r['id']) for r in profile_rows if r['authored_result']=='PASS'}=={0,*range(122,140)}
with (DOCS/'CP068_REGRESSIONS.csv').open(newline='') as f: cp068_reg=list(csv.DictReader(f))
assert len(cp068_reg)==63 and all(r['exit']=='0' for r in cp068_reg)
print('PASS: CP068 18 intended-profile original MMC3 diagnostics, 3 scoped promotions, 63 regressions.')

# CP070: original hash sweep and scoped promotions.
with (DOCS/'CP070_SWEEP.csv').open(newline='') as f: cp070=list(csv.DictReader(f))
assert len(cp070)==165 and len({r['id'] for r in cp070})==55
assert all(r['exit']=='0' and r['sha256']==cp066_rows[int(r['id'])]['sha256'] for r in cp070)
assert {int(r['id']) for r in cp070 if r['status']=='PASS'}=={39,234,236,305}
assert all(cp066_rows[i]['cp070_prior_status']=='UNVERIFIED' and cp066_rows[i]['status']=='PASS' for i in (39,234,236,305))
with (DOCS/'CP070_WINDOW_RESULTS.csv').open(newline='') as f: window=list(csv.DictReader(f))
assert len(window)==9 and all(r['table_writes']=='32' and r['all_table_match']=='1' and r['all_hblank']=='1' for r in window)
with (DOCS/'CP070_REGRESSIONS.csv').open(newline='') as f: regs=list(csv.DictReader(f))
assert len(regs)==63 and all(r['exit']=='0' for r in regs)
print('PASS: CP070 55 original identities, 165 captures, four scoped promotions, 63 regressions.')

# CP071 exact output and performance evidence, verdicts unchanged.
for name,total in [('CP071_DIFFERENTIAL.csv',292),('CP071_EXTENDED.csv',22)]:
    with (DOCS/name).open(newline='') as f: result=list(csv.DictReader(f))
    assert len(result)==total and all(r['result']=='MATCH' and r['before_digest']==r['after_digest'] and r['before_rc']==r['after_rc']=='0' for r in result)
with (DOCS/'CP071_REGRESSIONS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==64 and all(r['exit']=='0' for r in result)
with (DOCS/'CP071_STATE_CROSS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==6 and all(r['writer_exit']==r['reader_exit']=='0' for r in result)
print('PASS: CP071 exact differential evidence and 64 regressions.')

# CP072 exact-output differential evidence, no verdict promotions.
for name,total in [('CP072_DIAGNOSTICS.csv',292),('CP072_PAL.csv',16),('CP072_COMMERCIAL.csv',56),('CP072_LTO_DIAGNOSTICS.csv',292),('CP072_LTO_PAL.csv',16)]:
    with (DOCS/name).open(newline='') as f: result=list(csv.DictReader(f))
    assert len(result)==total and all(r['result']=='MATCH' and r['before_digest']==r['after_digest'] and r['before_rc']==r['after_rc']=='0' for r in result), name
with (DOCS/'CP072_REGRESSIONS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==65 and all(r['exit']=='0' for r in result)
with (DOCS/'CP072_STATE_CROSS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==8 and all(r['writer_exit']==r['reader_exit']=='0' for r in result)
print('PASS: CP072 exact differential evidence, 65 regressions and eight cross-version state restores.')

# CP073 CPU decode equivalence and unchanged ROM verdicts.
for name,total in [('CP073_DIAGNOSTICS.csv',292),('CP073_PAL.csv',16),('CP073_COMMERCIAL.csv',56)]:
    with (DOCS/name).open(newline='') as f: result=list(csv.DictReader(f))
    assert len(result)==total and all(r['result']=='MATCH' and r['before_digest']==r['after_digest'] and r['before_rc']==r['after_rc']=='0' for r in result), name
with (DOCS/'CP073_REGRESSIONS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==65 and all(r['exit']=='0' for r in result)
with (DOCS/'CP073_STATE_CROSS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==8 and all(r['writer_exit']==r['reader_exit']=='0' for r in result)
assert (DOCS/'CP073_CPU_REFERENCE.log').read_bytes()==(DOCS/'CP073_CPU_CANDIDATE.log').read_bytes()
print('PASS: CP073 exact differential, CPU cycle digest, 65 regressions and eight restores.')
for name,total in [('CP073_LTO_DIAGNOSTICS.csv',292),('CP073_LTO_PAL.csv',16)]:
    with (DOCS/name).open(newline='') as f: result=list(csv.DictReader(f))
    assert len(result)==total and all(r['result']=='MATCH' and r['before_digest']==r['after_digest'] and r['before_rc']==r['after_rc']=='0' for r in result), name
print('PASS: CP073 LTO exact differential evidence, 308 originals.')

# CP074 release candidate: version-only core changes and fresh local release evidence.
for name,total in [('CP074_LTO_DIAGNOSTICS.csv',292),('CP074_LTO_PAL.csv',16)]:
    with (DOCS/name).open(newline='') as f: result=list(csv.DictReader(f))
    assert len(result)==total and all(r['result']=='MATCH' and r['before_digest']==r['after_digest'] for r in result)
with (DOCS/'CP074_REGRESSIONS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==65 and all(r['exit']=='0' for r in result)
with (DOCS/'CP074_STATE_CROSS.csv').open(newline='') as f: result=list(csv.DictReader(f))
assert len(result)==8 and all(r['writer_exit']==r['reader_exit']=='0' and r['result'].startswith('PASS') for r in result)
for name in ('CP074_ACCURACYCOIN.log','CP074_LTO_ACCURACYCOIN.log'):
    assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read(name)
assert 'TAS BRANCH TEST PASS' in read('CP074_TAS.log')
print('PASS: CP074 308 LTO comparisons, 65 fresh regressions, exact AccuracyCoin on both builds, eight state restores and TAS branch test.')

# CP075 scoped raster evidence; each original, frame, and 32 table entries must be present.
with (DOCS/"CP075_PAL_WINDOW_WRITES.csv").open(newline="") as f: rows=list(csv.DictReader(f))
assert len(rows)==808
assert Counter(r["id"] for r in rows)==Counter({"235":272,"237":264,"306":272})
assert all(257<=int(r["dot"])<=340 for r in rows)
assert Counter(r["role"] for r in rows)==Counter(table=768,initial=16,restore=24)
assert "14 PASS, 1 FAIL, 1 UNVERIFIED" in readme
print("PASS: CP075 PAL raster evidence and updated register counts.")

with (DOCS/"CP075_REGRESSIONS.csv").open(newline="") as f: rows=list(csv.DictReader(f))
assert len(rows)==65 and all(r["exit"]=="0" for r in rows)
assert len({r["test"] for r in rows})==65
print("PASS: CP075 65 fresh assertion-enabled regression exit codes.")

# CP076 genuine original failure, no candidate code accepted.
assert cp066_rows[140]['status']=='FAIL' and cp066_rows[140]['cp076_prior_status']=='UNVERIFIED'
assert cp066_rows[140]['sha256']=='540eaebed9d44067c57de352719fbc3582bbea3946ec3d4d1cfd2a6c0a31c819'
for name, expected in [('CP076_MMC5_BASELINE.csv',0),('CP076_MMC5_REJECTED_CANDIDATE.csv',8)]:
    rows=list(csv.DictReader((DOCS/name).open())); assert len(rows)==410 and sum(r['ruler']=='152' for r in rows)==expected
    assert all(r['ruler']=='160' for r in rows[4:] if r['ruler']!='152')
rows=list(csv.DictReader((DOCS/'CP076_MMC5_TRIGGER_FETCHES.csv').open())); assert Counter(r['frame'] for r in rows)==Counter({'168':8,'169':8,'170':8})
assert all(r['address']=='27ff' and r['dots']=='338;340;2;4' for r in rows)
rows=list(csv.DictReader((DOCS/'CP076_REMAINING_IDENTITIES.csv').open())); assert len(rows)==51 and all(r['match']=='True' and r['actual_sha256']==r['expected_sha256'] for r in rows)
rows=list(csv.DictReader((DOCS/'CP076_REGRESSIONS.csv').open())); assert len(rows)==65 and all(r['exit']=='0' for r in rows)
print('PASS: CP076 MMC5 trigger evidence, original failure, rejected candidate, 51 remaining identities, 65 regression reruns.')

# CP077 frontend redesign preserves the diagnostic register and core source identity.
rows=list(csv.DictReader((DOCS/'CP077_REGRESSIONS.csv').open()))
assert len(rows)==65 and all(r['exit_code']=='0' for r in rows)
assert read('CP077_UI_TESTS.log').count('DESKTOP UI 18/18 PASS')==2
for name in ('CP077_ACCURACYCOIN.log','CP077_LTO_ACCURACYCOIN.log'):
    assert '5f36ab672dcae517091e420b215dd3ebac51df8edf411a218a3bd593e6735ef1' in read(name)
import hashlib
ident=read('CP077_CORE_IDENTITY.txt').splitlines()[1:]
assert len(ident)==188
# CP078 changes only the version string and Linux host path helpers. Retain
# the historical CP077 evidence unchanged and pin the two reviewed exceptions.
cp078_host_changes = {
    'CipherNES_Core/platform_compat.h': 'a90e28ae87e39517f7e829d7496c3e215c312bdc4b4c84ba79953ef9c3bc110d',
    'CipherNES_Core/ciphernes_core.cpp': 'a9bbad2ba728605286027143f3f4aa3b240eae6f78b6638900a723ebff9f2529',
}
for row in ident:
    digest,path=row.split('  ',1)
    assert hashlib.sha256((ROOT/path).read_bytes()).hexdigest()==cp078_host_changes.get(path,digest)
print('PASS: CP077 evidence; 186 unchanged core files and two reviewed CP078 version/host-path exceptions.')
