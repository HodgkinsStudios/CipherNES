from pathlib import Path
import csv,hashlib,subprocess,concurrent.futures,sys
if len(sys.argv)!=7:raise SystemExit('Usage: cp047_extended_chr_audit.py ALIGNED.csv PRIOR_WORK WORK_DIR OUTPUT.csv PLAIN_PROBE TRACE_PROBE')
aligned,prior,work,output,plain,trace=map(lambda x:Path(x).resolve(),sys.argv[1:]);rows=list(csv.DictReader(aligned.open()));cand=[x for x in rows if x['control_frames'] and x['new_status']=='LOAD_FAIL'];sha=lambda b:hashlib.sha256(b).hexdigest()
def run(x):
 old=prior/x['sha256'];o=(old/'original.nes').read_bytes();c=(old/'control.nes').read_bytes();assert sha(o)==x['sha256'] and sha(c)==x['control_sha256'];off=16+o[4]*16384;retained=set(o[i:i+16] for i in range(off,len(o)-15,16));unique=[i-off for i in range(len(o),len(c),16) if len(set(c[i:i+16]))>=4 and c[i:i+16] not in retained];d=work/x['sha256'];d.mkdir(parents=True,exist_ok=False);p=d/'control.nes';p.symlink_to((old/'control.nes').resolve());a=subprocess.run([str(trace),str(p),'1800','4',str(d/'trace.raw'),str(d/'reads.bin')],cwd=d,capture_output=True,text=True,timeout=150);n=0;frame='';match='NOT_RUN'
 if a.returncode==0 and a.stdout.startswith('FRAMES 1800 '):
  raw=(d/'reads.bin').read_bytes()[8*1024*1024:];n=sum(any(raw[i+j] and raw[i+j+8] for j in range(8)) for i in unique);frame=sha((d/'trace.raw').read_bytes())
  if n>=16:
   q=d/'plain';q.mkdir();cp=q/'control.nes';cp.symlink_to(p.resolve());b=subprocess.run([str(plain),str(cp),'1800','4',str(q/'frame.raw')],cwd=q,capture_output=True,text=True,timeout=150);match=b.returncode==0 and sha((q/'frame.raw').read_bytes())==frame
 z=dict(stable_id=x['stable_id'],sha256=x['sha256'],filename=x['filename'],control_sha256=x['control_sha256'],frames=1800,mode=4,trace_exit=a.returncode,trace_unique_tiles_read=n,control_frame_sha256=frame,plain_match=match,new_status='BAD_ROM' if n>=16 and match is True else 'LOAD_FAIL');print(z,flush=True);return z
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as e:r=list(e.map(run,cand))
with output.open('w',newline='') as f:w=csv.DictWriter(f,fieldnames=r[0]);w.writeheader();w.writerows(r)
