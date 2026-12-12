#!/usr/bin/env python3
"""Read-only triage from CP057 and current register; no verdict inference."""
import csv, json, collections, pathlib, argparse, re
p=argparse.ArgumentParser();p.add_argument('--docs',type=pathlib.Path,default=pathlib.Path(__file__).resolve().parents[1]/'docs');p.add_argument('--output',type=pathlib.Path,required=True);a=p.parse_args()
with (a.docs/'ROM_STATUS.csv').open(newline='') as f: rows=list(csv.DictReader(f))
with (a.docs/'CP057_SWEEP_RUNS.jsonl').open() as f: runs={r['stable_id']:r for r in map(json.loads,f)}
with (a.docs/'CP057_SWEEP_STARTUP.csv').open(newline='') as f: verified=list(csv.DictReader(f))
assert len(rows)==len({r['stable_id'] for r in rows})==10783
assert len(runs)==1083
seq=lambda r:tuple(v for k,v in sorted(r['samples'].items(),key=lambda kv:int(kv[0])))
known=collections.defaultdict(list)
for r in verified: known[seq(runs[r['stable_id']])].append(r['stable_id'])
allseq=collections.Counter(seq(r) for r in runs.values())
q=[]
for r in rows:
 if r['status']!='INCONCLUSIVE':continue
 s=runs[r['stable_id']]; assert r['sha256']==s['sha256'] and s['exit']==0 and s['frames']==600 and len(s['samples'])==10
 v=seq(s); n=len(set(v)); matches=known[v]; region='PAL_HINT' if re.search(r'\((?:E|Europe|A|Australia)\)',r['original_filename'],re.I) else 'NO_EXPLICIT_PAL_HINT'
 unusual=bool(re.search(r'\b(?:demo|test|music|pd|prototype|utility)\b',r['original_filename'],re.I))
 priority=1 if matches else 2 if n>1 else 3 if unusual else 4
 q.append(dict(**r,priority=priority,distinct_samples=n,identical_sequence_count=allseq[v],verified_same_sequence_ids=';'.join(matches),region_hint=region,unusual_software_hint=unusual,first_sample_sha256=v[0],last_sample_sha256=v[-1],next_action='review matched milestone' if matches else 'extended native-frame interaction' if n>1 else 'investigate expected behavior' if unusual else 'static-output diagnosis'))
q.sort(key=lambda r:(r['priority'],-r['distinct_samples'],r['archive_group'],r['stable_id']))
assert len(q)==sum(r["status"]=="INCONCLUSIVE" for r in rows)
with a.output.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=list(q[0]));w.writeheader();w.writerows(q)
print('queue',len(q),'priorities',dict(collections.Counter(r['priority'] for r in q)))
