#!/usr/bin/env python3
"""Read-only exact-hash payload comparisons for CP041 rejected images.
No data is repaired, padded, written to ROMs or classified as PASS.
Usage: python scripts/cp042_loader_payload_audit.py ROM_ROOT OUTPUT.csv
"""
import csv, hashlib, sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
rows = {r['sha256']: r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())}
old = {r['sha256']: r for r in csv.DictReader((root/'docs/CP041_LOAD_FAILURE_TRIAGE.csv').open()) if r['cp041_status']=='LOAD_FAIL'}
roms = {}
for p in sorted(Path(sys.argv[1]).rglob('*')):
    if not p.is_file() or p.suffix.lower() != '.nes':
        continue
    data = p.read_bytes()
    h = hashlib.sha256(data).hexdigest()
    if h in rows:
        roms[h] = data

def offset(data):
    return 16 + 512 * bool(data[6] & 4) if data[:4] == b'NES\x1a' and len(data) >= 16 else None

# Reproduce the CP041 control pool even after CP042 promotions.
retests = root/'docs/CP042_STARTUP_RETESTS.csv'
promoted = {r['sha256'] for r in csv.DictReader(retests.open()) if r['previous_status']!='PASS' and r['new_status']=='PASS'} if retests.exists() else set()
passing = [(rows[h]['stable_id'], b) for h,b in roms.items() if rows[h]['status']=='PASS' and h not in promoted and offset(b) is not None]
records=[]
for h in sorted(old.keys() & roms.keys(), key=lambda h:rows[h]['stable_id']):
    b=roms[h]; r=rows[h]; historic=old[h]; o=offset(b)
    prefix=[]; suffix=[]; no_trainer=[]; exact_payload=[]; trainer=[]; missing_sizes=set()
    if o is not None:
        for sid,c in passing:
            co=offset(c)
            if len(c)>len(b) and c[16:].startswith(b[16:]):
                prefix.append(sid);missing_sizes.add(len(c)-len(b))
                if o==co==528 and b[16:528]==c[16:528]:trainer.append(sid)
            if len(c)>len(b) and c[co:].endswith(b[o:]):suffix.append(sid)
            if b[16:]==c[co:]:no_trainer.append(sid)
            if b[o:]==c[co:]:exact_payload.append(sid)
    records.append(dict(stable_id=r['stable_id'],sha256=h,filename=r['original_filename'],actual_bytes=len(b),declared_bytes=historic['declared_bytes'],short_bytes=historic['short_bytes'],header_hex=b[:16].hex(),trainer_declared=int(o==528),longer_pass_raw_payload_prefix=';'.join(sorted(prefix)),matching_trainer_and_prefix=';'.join(sorted(trainer)),longer_pass_mapped_payload_suffix=';'.join(sorted(suffix)),raw_body_equals_passing_mapped_payload=';'.join(sorted(no_trainer)),mapped_payload_equals_passing_mapped_payload=';'.join(sorted(exact_payload)),matching_prefix_extra_lengths=';'.join(map(str,sorted(missing_sizes))),status='LOAD_FAIL',observation='Structural comparison only; CP041 rejection carried forward'))
with open(sys.argv[2],'w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(records[0]));w.writeheader();w.writerows(records)
print(f'{len(roms)} exact identities, {len(passing)} passing NES controls, {len(records)} rejected originals; {sum(bool(r["longer_pass_raw_payload_prefix"]) for r in records)} longer-payload prefix matches; {sum(bool(r["matching_trainer_and_prefix"]) for r in records)} matching trainer/prefix; {sum(bool(r["raw_body_equals_passing_mapped_payload"]) for r in records)} exact raw-to-mapped matches; {sum(bool(r["mapped_payload_equals_passing_mapped_payload"]) for r in records)} exact mapped matches')
