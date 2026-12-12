#!/usr/bin/env python3
"""Read-only exact original/payload comparison; no runtime or verdict inference."""
import argparse,collections,csv,hashlib,pathlib,json
p=argparse.ArgumentParser();p.add_argument('--register',type=pathlib.Path,required=True);p.add_argument('--rom-root',type=pathlib.Path,action='append',required=True);p.add_argument('--out',type=pathlib.Path,required=True);a=p.parse_args()
h=lambda b:hashlib.sha256(b).hexdigest()
with a.register.open(newline='') as f: rows={r['sha256']:r for r in csv.DictReader(f)}
parts=collections.defaultdict(list); stats=collections.Counter(); seen=set()
for root in a.rom_root:
 for path in root.rglob('*.nes'):
  b=path.read_bytes(); sha=h(b);r=rows.get(sha)
  if not r or path.name!=r['original_filename']:stats['unregistered_or_name_mismatch']+=1;continue
  if sha in seen:stats['duplicate_archive_image']+=1;continue
  seen.add(sha); stats['registered']+=1
  if b[:4]!=b'NES\x1a' or len(b)<16:stats['non_ines']+=1;continue
  # Only simple linear iNES sizes: don't guess NES 2.0 exponent sizes.
  if b[7]&12==8:stats['nes2_skipped']+=1;continue
  prg=b[4]*16384;chr_=b[5]*8192;trainer=512 if b[6]&4 else 0;n=16+trainer+prg+chr_
  if prg==0 or n>len(b):stats['incomplete_declared_image']+=1;continue
  key=(r['mapper'],r['submapper'],trainer,prg,chr_,h(b[16:n]));parts[key].append(dict(stable_id=r['stable_id'],original_filename=r['original_filename'],sha256=sha,status=r['status'],header=b[:16].hex(),declared_bytes=n,declared_sha256=h(b[:n]),trailing_bytes=len(b)-n,archive_group=r['archive_group'],rom_relative_path=str(path.relative_to(root))))
q=[]
for key,group in parts.items():
 refs=[r for r in group if r['status']=='PASS']
 if not refs:continue
 for x in group:
  if x['status']!='GRAPHICS_FAIL':continue
  ref=sorted(refs,key=lambda r:(r['header']!=x['header'],r['trailing_bytes'],r['stable_id']))[0]
  q.append(dict(target=x,reference=ref,declared_payload_sha256=key[-1],trainer_bytes=key[2],prg_bytes=key[3],chr_bytes=key[4],identical_declared_header=x['header']==ref['header'],qualification='Candidate only; runtime and native visual review required. Header differences can alter behavior.'))
a.out.write_text(''.join(json.dumps(x,sort_keys=True)+'\n' for x in sorted(q,key=lambda x:(not x['identical_declared_header'],x['target']['stable_id']))));print('stats',dict(stats),'candidates',len(q),'exact_header',sum(x['identical_declared_header'] for x in q))
for x in q:print(x['target']['stable_id'],x['target']['original_filename'],'=>',x['reference']['original_filename'],'same header',x['identical_declared_header'])
