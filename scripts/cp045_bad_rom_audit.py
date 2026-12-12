#!/usr/bin/env python3
"""Read-only conservative truncation audit. Run against extracted original ROM archives.
Requires exact SHA-256, matching title/revision after removal of bad-dump tag,
identical first ten header bytes (including mapper, geometry and trainer), a complete
passing control, and an exact full stored-body prefix ending inside a 1 KiB bank.
Trainer-bearing cases and missing tails of 1 KiB or less are excluded;
missing tail must contain non-repeating data and no complete passing payload match.
Never modifies ROMs. Nonqualifying cases retain LOAD_FAIL.
"""
import csv, hashlib, re, sys
from collections import defaultdict, Counter
from pathlib import Path
root=Path(__file__).resolve().parents[1]
rows={r['sha256']:r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())}
old={r['sha256']:r for r in csv.DictReader((root/'docs/CP041_LOAD_FAILURE_TRIAGE.csv').open()) if r['cp041_status']=='LOAD_FAIL'}
def family(r): return re.sub(r'\s*\[b[0-9a-z]+\]', '', r['original_filename'], flags=re.I).casefold()
def geom(b):
    if len(b)<16 or b[:4]!=b'NES\x1a' or b[7]&12==8 or not b[4]: return None
    off=16+512*bool(b[6]&4)
    return off, b[4]*16384, b[5]*8192
paths={}; controls=defaultdict(list); payloads=defaultdict(list)
for p in sorted(Path(sys.argv[1]).rglob('*')):
    if not p.is_file(): continue
    b=p.read_bytes(); h=hashlib.sha256(b).hexdigest()
    if h not in rows: continue
    assert len(b)==int(rows[h]['size_bytes']), h
    paths[h]=p
    g=geom(b)
    if rows[h]['status']=='PASS' and g and sum(g)==len(b):
        controls[(family(rows[h]),b[:10])].append(h)
        payloads[hashlib.sha256(b[g[0]:]).hexdigest()].append(h)
records=[]
for h in sorted(old.keys()&paths.keys(),key=lambda h:rows[h]['stable_id']):
    r=rows[h]; b=paths[h].read_bytes(); g=geom(b); match=[]; candidates=[]; missing_prg=missing_chr=0; missing_tail_hashes=[]; equivalent=set()
    for o in (16,528):
        if len(b)>o: equivalent.update(payloads.get(hashlib.sha256(b[o:]).hexdigest(),[]))
    if g and len(b)<sum(g):
        off,prg,chr_=g
        missing_prg=max(0,off+prg-len(b)); missing_chr=min(chr_,sum(g)-len(b))
        for ch in controls[(family(r),b[:10])]:
            c=paths[ch].read_bytes()
            if len(b)>off and c[16:].startswith(b[16:]):
                candidates.append(ch)
                tail=c[len(b):]
                if off==16 and len(tail)>1024 and len(set(tail))>=16 and len(b)>=off+1024 and (len(b)-off)%1024 != 0 and int(old[h]['short_bytes'] or 0)==sum(g)-len(b) and not equivalent:
                    match.append(ch); missing_tail_hashes.append(hashlib.sha256(tail).hexdigest())
    rec=dict(stable_id=r['stable_id'],sha256=h,filename=r['original_filename'],actual_bytes=len(b),declared_bytes=sum(g) if g else '',missing_prg=missing_prg,missing_chr=missing_chr,header_hex=b[:16].hex(),matching_complete_control_ids=';'.join(rows[c]['stable_id'] for c in candidates),matching_complete_control_sha256=';'.join(candidates),qualifying_control_sha256=';'.join(match),missing_tail_sha256=';'.join(missing_tail_hashes),complete_payload_matches=';'.join(sorted(equivalent)),status='BAD_ROM' if match else 'LOAD_FAIL',evidence='Exact same-title/revision and header geometry, complete passing control, identical available stored body, nontrivial missing tail >1 KiB, no trainer, ends mid 1 KiB bank, no complete-payload match; missing payload cannot be restored by header correction' if match else 'Insufficient evidence for BAD_ROM; retain prior verdict')
    records.append(rec)
with open(sys.argv[2],'w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(records[0]));w.writeheader();w.writerows(records)
print(len(paths),'exact identities',sum(map(len,controls.values())),'complete passing controls',len(records),'rejected originals',Counter(r['status'] for r in records))
for r in records:
    if r['status']=='BAD_ROM': print(r['stable_id'],r['filename'],r['missing_prg'],r['missing_chr'],r['matching_complete_control_ids'])
