import pathlib, subprocess, csv, hashlib, concurrent.futures, os, json, argparse
parser=argparse.ArgumentParser(description='Replay scoped diagnostics after non-LTO build; outputs private raw frames, do not distribute them.'); parser.add_argument('rom_root',type=pathlib.Path); parser.add_argument('output',type=pathlib.Path); args=parser.parse_args(); root=pathlib.Path(__file__).resolve().parents[2]; ev=args.output.resolve(); ev.mkdir(parents=True,exist_ok=True); rom=args.rom_root.resolve(); obj=list((root/'build/ubuntu/obj/core').glob('*.o')); base=['g++','-O2','-std=c++17','-DCIPHERNES_LAB_NTSC_CLOCK','-UNDEBUG','-I',str(root/'CipherNES_Core')]; by={int(r['id']):r for r in csv.DictReader((root/'docs/TEST_ROM_RESULTS.csv').open())}; sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest(); builds=ev/'tools';builds.mkdir(exist_ok=True); runs=ev/'runs';runs.mkdir(exist_ok=True); regs=ev/'regressions';regs.mkdir(exist_ok=True)
def compile(src,out,include_core=False):
 p=subprocess.run(base+[str(src)]+[str(o) for o in obj if not(include_core and o.name=='ciphernes_core.o')]+['-o',str(out)],capture_output=True);assert p.returncode==0,p.stderr.decode()
for name,src,inc in [('probe','probe.cpp',True),('tv','composite_tv_probe.cpp',False),('nsf','nsf_probe.cpp',False),('stars','stars_irq_probe.cpp',True),('stress','stress_trace.cpp',True),('trace28','trace28.cpp',True)]:compile(root/'tests/accuracy'/src,builds/name,inc)
def run(cmd,dest):
 dest.mkdir(parents=True,exist_ok=True);p=subprocess.run([str(c) for c in cmd],cwd=dest,capture_output=True,timeout=600);(dest/'result.txt').write_bytes(p.stdout+p.stderr);assert p.returncode==0,(cmd,p.returncode,p.stderr);return p.stdout.decode(errors='replace')
def regression(src):
 dest=regs/src.stem;dest.mkdir(exist_ok=True);out=dest/'run';compile(src,out);p=subprocess.run([str(out)],cwd=dest,capture_output=True,timeout=120);(dest/'result.txt').write_bytes(p.stdout+p.stderr);return dict(test=src.stem,exit=p.returncode,output=(p.stdout+p.stderr).decode(errors='replace').strip())
def diagnostic(id,profile,tool,args):
 r=by[id];path=rom/r['path'];assert sha(path)==r['sha256'];dest=runs/(str(id)+'_'+profile);dest.mkdir(exist_ok=True);log=run([builds/tool,path]+[str(x).replace('@',str(dest)) for x in args],dest);return dict(id=id,path=r['path'],sha256=r['sha256'],profile=profile,log=log,framebuffer_sha256=sha(dest/'frame.raw') if (dest/'frame.raw').exists() else '')
# Verify traces run with exact original hashes, no edited ROM images.
tasks=[(0,'accuracycoin','probe',[6000,1,'@/frame.raw']),(126,'default','probe',[360,0,'@/frame.raw']),(126,'alternate','probe',[360,5,'@/frame.raw']),(127,'default_control','probe',[360,0,'@/frame.raw']),(127,'alternate_control','probe',[360,5,'@/frame.raw']),(133,'default','probe',[360,2,'@/frame.raw']),(133,'alternate','probe',[360,5,'@/frame.raw']),(139,'default','probe',[360,2,'@/frame.raw']),(139,'alternate','probe',[360,5,'@/frame.raw']),(183,'original','nsf',[120]),(233,'original','probe',[600,0,'@/frame.raw']),(290,'normal','stars',['normal']),(290,'diagnostic_inhibit','stars',['inhibit']),(293,'original','stress',[]),(295,'composite_and_rgb','tv',['@']),(307,'composite_and_rgb','tv',['@'])]
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
 fs={pool.submit(diagnostic,*t):t for t in tasks}; rr=[]
 for f in concurrent.futures.as_completed(fs):
  rr.append(f.result());print('DONE diagnostic',fs[f][:2],flush=True)
 with (ev/'diagnostic_results.json').open('w') as f:json.dump(rr,f,indent=2)
 fs={pool.submit(regression,src):src for src in sorted((root/'tests').glob('*_test.cpp'))}; rr=[]
 for f in concurrent.futures.as_completed(fs):
  rr.append(f.result());print('DONE regression',fs[f].stem,rr[-1]['exit'],flush=True)
 with (ev/'regressions.csv').open('w',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=list(rr[0]));writer.writeheader();writer.writerows(sorted(rr,key=lambda r:r['test']))
 assert len(rr)==len(list((root/'tests').glob('*_test.cpp'))) and all(r['exit']==0 for r in rr)
