#!/usr/bin/env python3
"""Read-only near-complete image comparison. Run from CP049 register (or supply its CSV).
Usage: script ROM_DIR OUTPUT.csv PARENT_REGISTER. The ROM directory must contain exact originals and controls; missing inputs are reported, never guessed.
A contiguous deletion match is a candidate, not an automatic BAD_ROM verdict.
"""
import csv,hashlib,re,sys
from collections import defaultdict
from pathlib import Path
root=Path(__file__).resolve().parents[1]
romdir,out,register=map(Path,sys.argv[1:]); sha=lambda b:hashlib.sha256(b).hexdigest()
R={r['sha256']:r for r in csv.DictReader(register.open())}
family=lambda r:re.sub(r'\s*\[b[0-9a-z]+\]','',r['original_filename'],flags=re.I).casefold()
D={};controls=defaultdict(list)
for p in romdir.rglob('*'):
 if not p.is_file():continue
 b=p.read_bytes();h=sha(b)
 if h in R:
  assert len(b)==int(R[h]['size_bytes']);D[h]=b
  if R[h]['status']=='PASS':controls[family(R[h])].append(h)
t=list(csv.DictReader((root/'docs/CP041_LOAD_FAILURE_TRIAGE.csv').open()));records=[]
for r in t:
 h=r['sha256']
 if R[h]['status']!='LOAD_FAIL' or not r['short_bytes'] or not 0<int(r['short_bytes'])<=64:continue
 row=dict(stable_id=R[h]['stable_id'],sha256=h,filename=R[h]['original_filename'],declared_shortage=r['short_bytes'],original_available=h in D,control_count=len(controls[family(R[h])]),control_sha256='',control_filename='',body_bytes='',difference='',prefix_bytes='',suffix_bytes='',exact_deletion='',removed_sha256='',removed_distinct_values='',removed_occurrences_in_original='',status='LOAD_FAIL',reason='no matching complete passing control')
 if h in D:
  b=D[h];o=b[16:];row['body_bytes']=len(o);best=None
  for ch in controls[family(R[h])]:
   c=D[ch];q=c[16:];delta=len(q)-len(o)
   if not 0<delta<=64:continue
   i=next((i for i,(x,y) in enumerate(zip(o,q)) if x!=y),len(o));j=next((i for i,(x,y) in enumerate(zip(o[::-1],q[::-1])) if x!=y),len(o));exact=i+j>=len(o);key=(exact,i+j,ch)
   if best is None or key>best[0]:best=(key,ch,i,j,delta,exact,q)
  if best:
   _,ch,i,j,delta,exact,q=best
   row.update(control_sha256=ch,control_filename=R[ch]['original_filename'],difference=delta,prefix_bytes=i,suffix_bytes=j,exact_deletion=exact,reason='partial match only; insufficient evidence')
   if exact:
    removed=q[i:i+delta];assert o==q[:i]+q[i+delta:];row.update(removed_sha256=sha(removed),removed_distinct_values=len(set(removed)),removed_occurrences_in_original=o.count(removed),reason='exact contiguous deletion candidate; separate runtime evidence required')
 else:row['reason']='original archive unavailable'
 records.append(row)
with out.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=records[0]);w.writeheader();w.writerows(records)
print('originals',len(records),'available',sum(r['original_available'] for r in records),'indexed',len(D),'exact deletions',sum(r['exact_deletion']==True for r in records))
