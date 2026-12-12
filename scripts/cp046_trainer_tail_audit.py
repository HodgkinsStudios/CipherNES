#!/usr/bin/env python3
"""Inspect exact 512-byte-short legacy images; no ROM edits or padding.
Use extracted mapper archives and the CP045 audit; optionally pass a headless
probe executable (tests/accuracy/probe.cpp) for original loader rejection.
"""
import csv, hashlib, re, sys, subprocess
from pathlib import Path
from collections import defaultdict, Counter
root=Path(__file__).resolve().parents[1]
R={r['sha256']:r for r in csv.DictReader((root/'docs/ROM_STATUS.csv').open())}
old=list(csv.DictReader((root/'docs/CP045_BAD_ROM_AUDIT.csv').open()))
sha=lambda b:hashlib.sha256(b).hexdigest()
family=lambda r:re.sub(r'\s*\[b[0-9a-z]+\]','',r['original_filename'],flags=re.I).casefold()
paths={}; controls=defaultdict(list); payloads=defaultdict(list)
for p in Path(sys.argv[1]).rglob('*'):
    if not p.is_file():continue
    b=p.read_bytes(); h=sha(b)
    if h not in R:continue
    assert len(b)==int(R[h]['size_bytes'])
    paths[h]=p
    if len(b)>=16 and b[:4]==b'NES\x1a' and b[7]&12!=8 and b[4] and len(b)==16+512*bool(b[6]&4)+b[4]*16384+b[5]*8192:
        payloads[sha(b[16+512*bool(b[6]&4):])].append(h)
        if R[h]['status']=='PASS':controls[(family(R[h]),b[:10])].append(h)
records=[]
for r in old:
    if r['status']!='LOAD_FAIL' or int(r['declared_bytes'] or 0)-int(r['actual_bytes'])!=512:continue
    h=r['sha256']; b=paths[h].read_bytes(); off=16+512*bool(b[6]&4); prg=b[4]*16384; chr_=b[5]*8192
    equiv=sorted(set(payloads.get(sha(b[16:]),[])+payloads.get(sha(b[528:]),[])))
    exact=[]; qualified=[]; tails=[]; unique=[]; duplicate=[]; trainer=[]
    for ch in controls[(family(R[h]),b[:10])]:
        c=paths[ch].read_bytes()
        if c[16:len(b)]!=b[16:]:continue
        exact.append(ch); tail=c[len(b):]; distinct=len(set(tail)); repeated=any(tail==c[i:i+512] for i in range(off,len(b),512))
        if off==528 and chr_>=8192 and len(b)>=off+prg and len(tail)==512 and distinct>=16 and not repeated and len(set(b[16:528]))>=16 and not equiv:
            qualified.append(ch); tails.append(sha(tail)); unique.append(str(distinct)); duplicate.append(str(repeated)); trainer.append(sha(b[16:528]))
    exitcode='';diagnostic=''
    if len(sys.argv)>3:
        result=subprocess.run([sys.argv[3],str(paths[h].resolve()),'1','0','/dev/null'],capture_output=True,text=True,timeout=15)
        exitcode=result.returncode; diagnostic=result.stderr.strip(); assert exitcode==3 and 'Truncated cartridge payload' in diagnostic and result.stdout.strip()=='LOAD_FAIL',(h,exitcode,diagnostic)
    records.append(dict(stable_id=r['stable_id'],sha256=h,filename=r['filename'],header_hex=b[:16].hex(),actual_bytes=len(b),declared_bytes=len(b)+512,trainer_bytes=off-16,missing_prg=max(0,off+prg-len(b)),missing_chr=min(chr_,512),exact_control_sha256=';'.join(exact),qualifying_control_sha256=';'.join(qualified),trainer_sha256=';'.join(trainer),missing_tail_sha256=';'.join(tails),tail_distinct_values=';'.join(unique),tail_repeated_in_control=';'.join(duplicate),complete_payload_matches=';'.join(equiv),loader_exit=exitcode,loader_diagnostic=diagnostic,new_status='BAD_ROM' if qualified and exitcode==3 else 'LOAD_FAIL'))
with open(sys.argv[2],'w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(records[0]));w.writeheader();w.writerows(records)
print(len(paths),'exact identities;',sum(map(len,controls.values())),'complete passing controls;',len(records),'512-byte-short originals;',Counter(r['new_status'] for r in records))
for r in records:
    if r['new_status']=='BAD_ROM':print(r['stable_id'],r['filename'],r['tail_distinct_values'])
