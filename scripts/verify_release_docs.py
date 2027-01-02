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
assert len(rows) == 15903
assert counts == Counter(PASS=14944, BAD_ROM=641, GRAPHICS_FAIL=12, LOAD_FAIL=7, INCONCLUSIVE=130, HARDWARE_INCOMPATIBLE=162, UNVERIFIED=7)
assert indexed(load('ROM_PROBLEMS.csv')) == {h:r for h,r in rows.items() if r['status'] not in ('PASS','UNVERIFIED')}
assert indexed(load('ROM_UNVERIFIED.csv')) == {h:r for h,r in rows.items() if r['status']=='UNVERIFIED'}
aliases = load('ROM_FILENAME_ALIASES.csv')
assert len(aliases) == len({a['filename'] for a in aliases}) == 1520
assert all(a['sha256'] in rows and a['stable_id']==rows[a['sha256']]['stable_id'] and a['existing_identity_status']==rows[a['sha256']]['status'] and a['filename_status']=='UNVERIFIED' for a in aliases)
def markdown_rows(name):
    pattern = r'^\| (\S+) \| (.*?) \| (.*?) \| `([0-9a-f]{64})` \| (PASS|BAD_ROM|GRAPHICS_FAIL|LOAD_FAIL|INCONCLUSIVE|HARDWARE_INCOMPATIBLE|UNVERIFIED) \|$'
    parsed = re.findall(pattern, (docs/name).read_text(), re.M)
    index={h:(sid,status) for sid,_,_,h,status in parsed}
    assert len(index)==len(parsed)
    return index
assert markdown_rows('COMPATIBILITY.md') == {h:(r['stable_id'],r['status']) for h,r in rows.items()}
assert markdown_rows('PROBLEM_ROMS.md') == {h:(r['stable_id'],r['status']) for h,r in rows.items() if r['status'] not in ('PASS','UNVERIFIED')}
verification = json.loads((docs/'CP185_ACCURACY_COUNT.json').read_text())
assert (verification['result_rows'],verification['pass'],verification['fail'],verification['skip']) == (147,147,0,0)
regressions = load('CP185_FULL_REGRESSIONS.csv')
assert len({r['test'] for r in regressions}) == len(regressions) == 109
assert all(r['result'] == 'PASS' and r['exit_code']=='0' for r in regressions)
available = {p.stem for p in (root/'tests').glob('*_test.cpp')}
assert {'ppu_sprite_range_test', 'ppu_ctrl_sprite_size_release_test', 'cpu_jam_bus_test'} <= available
version=(root/'VERSION').read_text().strip()
assert version=='0.4.2'
assert f'CipherNES Core {version}' in (root/'CipherNES_Core/ciphernes_core.cpp').read_text()
assert f'Version {version}' in (root/'CipherNES_Ubuntu/main_ubuntu.cpp').read_text()
assert re.search(r'^## v0\.4\.1 — .* \(source only\)$', (docs/'CHANGELOG.md').read_text(),re.M)
for p in [root/'README.md',*docs.glob('*.md'),root/'tests/accuracy/README.md']:
    for target in re.findall(r'\]\(([^)]+)\)',p.read_text()):
        if target.startswith(('http:', 'https:', '#','mailto:')): continue
        assert (p.parent/target.split('#',1)[0]).exists(), (p,target)
for p in root.rglob('*'):
    if not p.is_file() or set(p.relative_to(root).parts)&{'.git','build','dist','__pycache__'}:continue
    assert p.suffix.lower() not in {'.gb','.gbc','.nes','.unf','.unif','.fds','.qd','.rom','.nsf','.nsfe','.nsf2','.sav','.raw','.zip','.7z','.o','.so','.a','.log','.pyc','.avi','.wav','.pcm','.cnt','.nss','.ci','.fm2','.bk2','.cntas','.cnmovie','.autosave'},p
    with p.open('rb') as f: assert f.read(4)!=b'\x7fELF',p
    if p.suffix in {'.md','.csv','.tsv'}:
        body=p.read_text()
        assert all(t not in body for t in ('https://drive.google.com/', '/mnt/data/', '/workspace/scratch/', '/tmp/cp185')),p
open_rows=load('REMAINING_STARTUP.csv')
assert len(open_rows)==149 and len({r['sha256'] for r in open_rows})==149
assert {r['sha256'] for r in open_rows}=={h for h,r in rows.items() if r['status'] in ('INCONCLUSIVE','GRAPHICS_FAIL','LOAD_FAIL')}
assert Counter(r['work_status'] for r in open_rows)==Counter(open=142, **{'normal soft reset required':3, 'deferred accessory firmware':3, 'deferred kiosk':1})
assert {r['stable_id'] for r in open_rows if r['work_status']=='deferred accessory firmware'} == {'M0000-001290','M0000-001291','M0000-001292'}
assert {r['stable_id'] for r in open_rows if r['work_status']=='normal soft reset required'} == {'M0008-000001','M0015-000020','M0015-000021'}
assert next(r for r in open_rows if r['stable_id']=='M0000-000634')['work_status']=='open'
deferred=load('COMMERCIAL_DEVICE_DEFERRALS.csv')
assert len(deferred)==4 and {r['sha256'] for r in deferred}=={r['sha256'] for r in open_rows if r['work_status'].startswith('deferred ')}
assert all(rows[r['sha256']]['status']=='INCONCLUSIVE' for r in deferred)
assert all(r['ledger_status']==rows[r['sha256']]['status'] for r in open_rows)
# Verify exact current follow-up scope, strict/optional separation and frontend register.
follow=load('COMPATIBILITY_FOLLOWUP_RESULTS.csv')
assert len(follow)==549 and len({r['sha256'] for r in follow})==549
assert Counter(r['resolution'] for r in follow)==Counter(PASS=397,BAD_ROM=8,HARDWARE_INCOMPATIBLE=144)
assert all(x['sha256'] in rows and x['stable_id']==rows[x['sha256']]['stable_id'] and x['resolution']==rows[x['sha256']]['status'] for x in follow)
pending=load('REMAINING_REMEDIATION_EVIDENCE.csv')
assert len(pending)==116 and not ({x['sha256'] for x in pending}&{x['sha256'] for x in follow})
assert all(x['sha256'] in rows and rows[x['sha256']]['status'] in ('INCONCLUSIVE','GRAPHICS_FAIL','LOAD_FAIL') for x in pending)
hardware=indexed(load('HARDWARE_INCOMPATIBLE.csv'))
assert set(hardware)=={h for h,r in rows.items() if r['status']=='HARDWARE_INCOMPATIBLE'}
profiles=load('COMPATIBILITY_PROFILES.csv')
assert len(profiles)==147 and len({r['sha256'] for r in profiles})==147
assert {r['sha256'] for r in profiles}=={h for h,r in hardware.items() if r['workaround_shipped']=='optional'}
assert all(r['strict_status']=='HARDWARE_INCOMPATIBLE' and r['size_bytes']==rows[r['sha256']]['size_bytes'] and r['stable_id']==rows[r['sha256']]['stable_id'] for r in profiles)
source=(root/'CipherNES_Core/compatibility_profiles.h').read_text().split('inline constexpr Entry entries[] = {')[1].split('\n};')[0]
source_profiles=set(re.findall(r'(\d+),\s*"([a-f0-9]{64})"\}',source))
assert source_profiles=={(r['size_bytes'],r['sha256']) for r in profiles}
vt=load('VT02_QUALIFIED_STARTUPS.csv');enhanced=load('VT03_ENHANCED_QUALIFICATION.csv')
assert len(vt)==20 and len(enhanced)==2 and all(r['sha256'] in hardware and hardware[r['sha256']]['workaround_shipped']=='optional' for r in vt+enhanced)
status_codes={'PASS':'P','BAD_ROM':'B','GRAPHICS_FAIL':'G','LOAD_FAIL':'L','INCONCLUSIVE':'I','HARDWARE_INCOMPATIBLE':'H'}
index=(root/'CipherNES_Ubuntu/ui/CompatibilityIndex.inc').read_text()
assert re.findall(r'"([a-f0-9]{64}[PBGLIH])"',index)==[h+status_codes[r['status']] for h,r in sorted(rows.items()) if r['status']!='UNVERIFIED']
current=load('V041_NATIVE_REGRESSIONS.csv')
assert len(current)==176 and len({r['test'] for r in current})==176 and all(r['result']=='PASS' and r['exit_code']=='0' for r in current)
result=json.loads((docs/'V041_ACCURACY_RESULTS.json').read_text())
assert result['strict']['pass']==result['enabled_unlisted']['pass']==147 and result['strict']['framebuffer_sha256']==result['enabled_unlisted']['framebuffer_sha256']=='ffb73a57058947ba7d054603c90aa92aefdd0774dc74d563b33bfc6962b07c1f'
assert result['portable_lto']['strict']==result['strict'] and result['portable_lto']['enabled_unlisted']==result['enabled_unlisted']
cp=load('CP002_NATIVE_REGRESSIONS.csv')
assert len(cp)==177 and len({r['test'] for r in cp})==177 and all(r['result']=='PASS' and r['exit_code']=='0' for r in cp)
latest=json.loads((docs/'CP002_ACCURACY_RESULTS.json').read_text())
assert latest['strict']==latest['enabled_unlisted']==147 and latest['native']==177 and latest['canonical_framebuffer_sha256']==result['strict']['framebuffer_sha256']
cp=load('CP003_NATIVE_REGRESSIONS.csv')
assert len(cp)==178 and len({r['test'] for r in cp})==178 and all(r['result']=='PASS' and r['exit_code']=='0' for r in cp)
latest=json.loads((docs/'CP003_ACCURACY_RESULTS.json').read_text())
assert latest['strict']==latest['enabled_unlisted']==147 and latest['native']==178 and latest['canonical_framebuffer_sha256']==result['strict']['framebuffer_sha256']
cp=load('CP006_NATIVE_REGRESSIONS.csv')
assert len(cp)==179 and len({r['test'] for r in cp})==179 and all(r['result']=='PASS' and r['exit_code']=='0' for r in cp)
latest=json.loads((docs/'CP006_ACCURACY_RESULTS.json').read_text())
assert latest['strict']==latest['enabled_unlisted']==latest['production_strict']==latest['production_enabled_unlisted']==147 and latest['native']==179 and latest['canonical_framebuffer_sha256']==result['strict']['framebuffer_sha256']
cp=load('CP007_NATIVE_REGRESSIONS.csv')
assert len(cp)==181 and len({r['test'] for r in cp})==181 and all(r['result']=='PASS' and r['exit_code']=='0' for r in cp)
latest=json.loads((docs/'CP007_ACCURACY_RESULTS.json').read_text())
assert latest['strict']==latest['enabled_unlisted']==latest['production_strict']==latest['production_enabled_unlisted']==147 and latest['native']==181 and latest['canonical_framebuffer_sha256']==result['strict']['framebuffer_sha256']
print(f'CipherNES {version} CP007 register: {counts["PASS"]:,}/{len(rows)-counts["UNVERIFIED"]:,} evaluated startup passes; {counts["UNVERIFIED"]} unverified; 149 unresolved; 162 strict HWI; 147 exact opt-in profiles; 147/147 AccuracyCoin and 181/181 native checks.')
