#!/usr/bin/env python3
"""Verify the current startup register, Markdown witnesses, and aggregate totals."""
from collections import Counter
import csv
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / 'docs'
STATUSES = ('PASS', 'GRAPHICS_FAIL', 'LOAD_FAIL', 'BAD_ROM', 'INCONCLUSIVE', 'HARDWARE_INCOMPATIBLE', 'UNVERIFIED')
LABELS = {
    'NO_BAD_OR_OVERDUMP_LABEL': 'No bad/overdump label',
    'BAD_DUMP_LABEL': 'Bad dump only',
    'OVERDUMP_LABEL': 'Overdump only',
    'BAD_AND_OVERDUMP_LABEL': 'Both labels',
}
def rows(path):
    with path.open(newline='', encoding='utf-8') as f:
        result = list(csv.DictReader(f))
    assert len(result) == len({r['stable_id'] for r in result}) == len({r['sha256'] for r in result})
    assert all(re.fullmatch('[0-9a-f]{64}', r['sha256']) for r in result)
    return {r['stable_id']: r for r in result}
def md_ids(body):
    pattern = r'^\| (\S+) \| (.*?) \| (.*?) \| `([0-9a-f]{64})` \| (PASS|BAD_ROM|GRAPHICS_FAIL|LOAD_FAIL|INCONCLUSIVE|HARDWARE_INCOMPATIBLE|UNVERIFIED) \|$'
    records = re.findall(pattern, body, re.M)
    result = {sid: (name, label, h, status) for sid,name,label,h,status in records}
    assert len(records) == len(result)
    return result
r = rows(DOCS / 'ROM_STATUS.csv')
p = rows(DOCS / 'ROM_PROBLEMS.csv')
assert p == {sid:a for sid,a in r.items() if a['status'] not in ('PASS','UNVERIFIED')}
assert set(a['status'] for a in r.values()) <= set(STATUSES)
assert set(a['dump_label'] for a in r.values()) <= set(LABELS)
co = (DOCS/'COMPATIBILITY.md').read_text()
pr = (DOCS/'PROBLEM_ROMS.md').read_text()
readme = (ROOT/'README.md').read_text()
def identities(values):
    return {sid:(a['original_filename'],LABELS[a['dump_label']],a['sha256'],a['status'])
            for sid,a in values.items()}
assert md_ids(co) == identities(r)
assert md_ids(pr) == identities(p)
counts = Counter(a['status'] for a in r.values())
assert len(r) == 15903
assert rows(DOCS / "ROM_UNVERIFIED.csv") == {sid:a for sid,a in r.items() if a["status"]=="UNVERIFIED"}
bad = counts['BAD_ROM']
unresolved = len(r)-counts['UNVERIFIED']-counts['PASS']-bad-counts['HARDWARE_INCOMPATIBLE']
assert f'{len(p):,} non-PASS originals: {unresolved:,} unresolved, {bad:,} proven defective and {counts["HARDWARE_INCOMPATIBLE"]:,} hardware-incompatible.' in pr
for status in ('GRAPHICS_FAIL','LOAD_FAIL','BAD_ROM','INCONCLUSIVE','HARDWARE_INCOMPATIBLE'):
    assert f'## {status} ({counts[status]:,})' in pr
for body in (readme,co):
    for status in STATUSES:
        assert f'| {status} | {counts[status]:,} | {100*counts[status]/len(r):.2f}% |' in body
for key,label in LABELS.items():
    subset = [a for a in r.values() if a['dump_label']==key]
    c = Counter(a['status'] for a in subset)
    cells = [label,f'{len(subset):,}',*(f'{c[s]:,}' for s in STATUSES),f'{100*c["PASS"]/len(subset):.2f}%']
    assert '| '+' | '.join(cells)+' |' in co
totals = ['**All ROMs**',f'{len(r):,}',*(f'{counts[s]:,}' for s in STATUSES),f'{100*counts["PASS"]/len(r):.2f}%']
assert '| '+' | '.join(totals)+' |' in co
print(f'{len(r)} identities; {counts["PASS"]} PASS; {unresolved} unresolved; {bad} BAD_ROM; registers reconcile.')

hw = rows(DOCS / 'HARDWARE_INCOMPATIBLE.csv')
assert set(hw) == {sid for sid, a in r.items() if a['status'] == 'HARDWARE_INCOMPATIBLE'}
for sid, a in hw.items():
    assert a['sha256'] == r[sid]['sha256'] and a['original_filename'] == r[sid]['original_filename']
    assert len(a['hardware_reason'])>50 and re.fullmatch(r'[a-z0-9][a-z0-9-]+', a['evidence_grade'])
    assert a['workaround_shipped'] in ('no','optional') and a['strict_pass']=='no'
    assert a['evidence_url'].startswith('https://')
assert counts['PASS'] + bad + unresolved + len(hw) + counts['UNVERIFIED'] == len(r)
print(f'{len(hw)} hardware-incompatible, distinct from PASS, BAD and unresolved. Evaluated denominator {len(r)-counts["UNVERIFIED"]}; full inventory {len(r)}.')
