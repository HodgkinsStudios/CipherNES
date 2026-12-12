import csv,hashlib,pathlib,subprocess,json,concurrent.futures,sys,time,os
from PIL import Image
root=pathlib.Path(sys.argv[2]).resolve();q=list(csv.DictReader(open(sys.argv[3])));h=lambda p:hashlib.sha256(p.read_bytes()).hexdigest();frames=int(sys.argv[1]);out=root/'runs';out.mkdir(exist_ok=True)
def run(r):
 p=root/'roms'/(r['sha256']+'.nes'); w=out/r['stable_id'];w.mkdir(exist_ok=True); assert h(p)==r['sha256']; start=time.monotonic();env=dict(os.environ,HOME=str(w),XDG_DATA_HOME=str(w/'data'),XDG_CONFIG_HOME=str(w/'config'))
 try:
  z=subprocess.run([str(root/'probe'),str(p),str(frames),'f','--start-pulses'],cwd=w,env=env,capture_output=True,text=True,timeout=50); code=z.returncode;log=z.stdout[-300:]+z.stderr[-300:]
 except subprocess.TimeoutExpired:code=-999;log='timeout'
 samples={}
 for f in sorted(w.glob('f_*.raw')):
  samples[f.stem[2:]]=h(f);im=Image.frombytes('RGBX',(256,240),f.read_bytes(),'raw','BGRX').convert('RGB');im.save(f.with_suffix('.png'));f.unlink()
 result=dict(**r,frames=frames,exit=code,samples=samples,log=log,elapsed=round(time.monotonic()-start,3)); (w/'result.tmp').write_text(json.dumps(result,sort_keys=True)+'\n');(w/'result.tmp').replace(w/'result.json');print(r['stable_id'],code,len(samples),result['elapsed'],flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
 todo=[r for r in q if (root/'roms'/(r['sha256']+'.nes')).exists() and not (out/r['stable_id']/'result.json').exists()]; print('pending',len(todo),flush=True);list(pool.map(run,todo))
