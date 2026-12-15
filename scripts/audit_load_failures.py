#!/usr/bin/env python3
"""Read-only cartridge geometry audit. Extract archives privately first; no ROM bytes are exported.
Usage: python3 scripts/audit_load_failures.py /path/to/extracted_roms output.csv
The raw header describes archival geometry, not the normalized loader's effective mapper.
A prefix match is evidence of truncation, not authority to reconstruct data or change verdicts.
"""
import csv, hashlib, sys
from collections import defaultdict, Counter
from pathlib import Path

def sha(data): return hashlib.sha256(data).hexdigest()
def geometry(data):
    if len(data)<16 or data[:4]!=b'NES\x1a': return None,None,None
    h=data[:16]; trainer=bool(h[6]&4)
    def size(low,high,unit):
        return (1<<(low>>2))*((low&3)*2+1) if high==15 else (low|(high<<8))*unit
    if (h[7]&12)==8: prg=size(h[4],h[9]&15,16384); chr_=size(h[5],h[9]>>4,8192)
    else: prg=h[4]*16384; chr_=h[5]*8192
    return 16+512*trainer+prg+chr_,trainer,prg

def main(root,out):
    register=Path(__file__).resolve().parents[1]/'docs/ROM_STATUS.csv'
    rows=list(csv.DictReader(register.open(encoding='utf-8')))
    byhash={r['sha256']:r for r in rows}; targets=[r for r in rows if r['status']=='LOAD_FAIL']
    found={}; byheader=defaultdict(list); bypayload=defaultdict(list)
    for p in Path(root).rglob('*'):
        if not p.is_file() or p.suffix.lower() not in ('.nes','.unf','.unif','.fds','.qd','.bin','.rom'):continue
        data=p.read_bytes(); digest=sha(data)
        if digest not in byhash or digest in found: continue
        found[digest]=p
        if byhash[digest]['status']=='PASS' and data[:4]==b'NES\x1a' and len(data)>=16:
            required,trainer,_=geometry(data)
            if required is not None and required<=len(data):
                byheader[data[:16]].append((digest,p))
                bypayload[sha(data[16:])].append(digest)
    results=[]
    for r in targets:
        digest=r['sha256']; p=found.get(digest); result={k:r[k] for k in ('stable_id','original_filename','sha256','archive_group','dump_label')}
        if p is None: result.update(finding='NOT_AVAILABLE');results.append(result);continue
        data=p.read_bytes(); expected,trainer,_=geometry(data)
        prefix=[]; payload=[]
        if expected is None: finding='INVALID_RAW_HEADER'
        elif len(data)<expected:
            finding='TRAINER_OR_PAYLOAD_SHORT' if trainer and expected-len(data)==512 else 'DECLARED_PAYLOAD_SHORT'
            for sibling,sp in byheader[data[:16]]:
                if sp.stat().st_size>len(data) and sp.read_bytes().startswith(data):prefix.append(sibling)
        else: finding='RAW_GEOMETRY_COMPLETE'
        if len(data)>=16: payload=bypayload[sha(data[16:])]
        result.update(actual_bytes=len(data),required_bytes=expected if expected is not None else '',shortfall=max(0,expected-len(data)) if expected is not None else '',trainer=int(trainer) if trainer is not None else '',finding=finding,passing_exact_header_prefix_hashes=';'.join(sorted(prefix)),passing_full_stored_payload_hashes=';'.join(sorted(payload)))
        results.append(result)
    fields=['stable_id','original_filename','sha256','archive_group','dump_label','actual_bytes','required_bytes','shortfall','trainer','finding','passing_exact_header_prefix_hashes','passing_full_stored_payload_hashes']
    with open(out,'w',encoding='utf-8',newline='') as f:
        w=csv.DictWriter(f,fields);w.writeheader();w.writerows(results)
    print('Registered identities verified:',len(found));print('Audit findings:',dict(Counter(r['finding'] for r in results)));print('Prefix evidence:',sum(bool(r.get('passing_exact_header_prefix_hashes')) for r in results));print('Payload matches:',sum(bool(r.get('passing_full_stored_payload_hashes')) for r in results))
    for r in results:
        if r['finding'] in ('INVALID_RAW_HEADER','RAW_GEOMETRY_COMPLETE','NOT_AVAILABLE') or r.get('passing_full_stored_payload_hashes'):print(r)
if __name__=='__main__': main(*sys.argv[1:])
