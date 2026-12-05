import csv,hashlib,pathlib,subprocess,concurrent.futures,json,argparse
p=argparse.ArgumentParser();p.add_argument("baseline");p.add_argument("rom_root");p.add_argument("probe");p.add_argument("output");args=p.parse_args()
rows=list(csv.DictReader(open(args.baseline)))
root=pathlib.Path(args.rom_root).resolve(); base=pathlib.Path(args.output).resolve();base.mkdir(exist_ok=False)
# Protocol successes and affected visual tests, plus alternate revision cases.
visual={'sprite_hit_tests_2005.10.05','sprite_overflow_tests','vbl_nmi_timing','mmc3_irq_tests','blargg_ppu_tests_2005.09.15b'}
jobs=[]
for r in rows:
 p=root/r['path'];
 if not p.is_file():continue
 if r['status']=='PASS' and 'SIGNATURE 1 STATUS 0 STABLE 30' in r['stdout']:jobs.append((r,2,max(360,int(r['frames_executed'])+180)))
 elif r['status']=='PASS' and r['group'] in visual:jobs.append((r,0,360))
 if r['status']=='FAIL' and r['alternate_result'].startswith('PASS'):jobs.extend([(r,0 if 'SIGNATURE 0' in r['stdout'] else 2,360),(r,5,360)])
print('jobs',len(jobs),flush=True)
def run(job):
 r,mode,limit=job; p=root/r['path']; assert hashlib.sha256(p.read_bytes()).hexdigest()==r['sha256']; cwd=base/(r['id']+'-'+str(mode));cwd.mkdir(exist_ok=True);proc=subprocess.run([str(pathlib.Path(args.probe).resolve()),str(p),str(limit),str(mode),str(cwd/'out.raw')],cwd=cwd,capture_output=True,text=True,timeout=120); d=dict(id=r['id'],path=r['path'],sha256=r['sha256'],mode=mode,limit=limit,rc=proc.returncode,stdout=proc.stdout,stderr=proc.stderr,frame_sha=hashlib.sha256((cwd/'out.raw').read_bytes()).hexdigest() if (cwd/'out.raw').exists() else None); (cwd/'result.json').write_text(json.dumps(d,indent=2));return d
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as ex:
 with open(base/'results.jsonl','w') as f:
  for d in ex.map(run,jobs):f.write(json.dumps(d)+'\n');f.flush()
print('DONE',flush=True)
