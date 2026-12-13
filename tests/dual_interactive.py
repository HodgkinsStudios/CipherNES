from pathlib import Path
from Xlib import X, display, XK
from Xlib.ext import xtest
import subprocess, os, time, json, hashlib, sys
# Run under xvfb-run -a; arguments: binary, Balloon Fight primary ROM,
# secondary ROM, EMPTY isolated runtime directory. Original ROMs not included.
if len(sys.argv)!=5: raise SystemExit('usage: dual_interactive.py CipherNES primary.nes secondary.nes empty_runtime')
exe=Path(sys.argv[1]).resolve();r=[str(Path(x).resolve()) for x in sys.argv[2:4]];d=Path(sys.argv[4]).resolve()
if d.exists() and any(d.iterdir()): raise SystemExit('requires empty isolated runtime')
d.mkdir(parents=True,exist_ok=True)
a='0974145042174e4bcc4aab67cbbb5c8f95ca6c0008b55f185e498dd9568241b7';b='8f79a0d0b3b9ca1837015421a049696bfe3ea156cc861de91066c488cf02f576'
assert [hashlib.sha256(Path(x).read_bytes()).hexdigest() for x in r]==[a,b]

proc=subprocess.Popen([str(exe),'--vs-dual',*r],cwd=d,env={**os.environ,'CIPHERNES_RUNTIME_DIR':str(d),'HOME':str(d),'SDL_AUDIODRIVER':'dummy'},stdout=open(d/'stdout.log','w'),stderr=subprocess.STDOUT)
checks={}; ds=display.Display(); root=ds.screen().root
try:
 def find(w):
  try:
   if 'Vs. DualSystem' in str(w.get_wm_name()):return w
   for c in w.query_tree().children:
    q=find(c)
    if q:return q
  except Exception:pass
 for i in range(100):
  w=find(root)
  if w:break
  time.sleep(.05)
 assert w;checks['window_found']=True
 w.set_input_focus(X.RevertToParent,X.CurrentTime);ds.sync();time.sleep(.5)
 def key(name,hold=.06):
  code=ds.keysym_to_keycode(XK.string_to_keysym(name));assert code
  xtest.fake_input(ds,X.KeyPress,code);ds.sync();time.sleep(hold);xtest.fake_input(ds,X.KeyRelease,code);ds.sync();time.sleep(.15)
 key('F3',.18);key('F9',.18);time.sleep(.3);key('F1');time.sleep(.1)
 g=w.get_geometry(); # actual SDL window origin in root
 # translate from window coordinates to root coordinates
 origin=root.translate_coords(w,0,0);x=origin.x+25;y=origin.y+g.height-150
 # first primary and first secondary DIP toggle
 for dx in [0,g.width//2]:
  xtest.fake_input(ds,X.MotionNotify,x=x+dx,y=y);ds.sync();xtest.fake_input(ds,X.ButtonPress,1);xtest.fake_input(ds,X.ButtonRelease,1);ds.sync();time.sleep(.12)
 key('F1');time.sleep(.5);key('space');key('F5');time.sleep(.25)
 directory=d/'Arcade'/'DualSystem'/(a+'_'+b);state=directory/'paired.vds'
 original=state.read_bytes();checks['state_file']=original[:4]==b'VDS1' and hashlib.sha256(original[:-64]).hexdigest().encode()==original[-64:]
 key('F2');key('F6');time.sleep(.25);checks['load_success']='PAIR STATE LOADED' in (d/'stdout.log').read_text()
 key('F5');restored=state.read_bytes();checks['same_framebuffer_payload']=restored[-64-256*240*4:-64]==original[-64-256*240*4:-64]
 damaged=bytearray(restored);damaged[100]^=1;state.write_bytes(damaged);key('F6');time.sleep(.15)
 checks['bad_state_rejected']='PAIR STATE LOAD FAILED - SESSION UNCHANGED' in (d/'stdout.log').read_text() and state.read_bytes()==damaged
 state.write_bytes(restored);key('Escape');rc=proc.wait(timeout=15);checks['interactive_exit']=rc==0
 directory=d/'Arcade'/'DualSystem'/(a+'_'+b)
 s0=(directory/'primary.cfg').read_text().split();s1=(directory/'secondary.cfg').read_text().split()
 checks['one_coin_per_cabinet']=s0[2]=='1' and s1[2]=='1';checks['dip_clicks_persisted']=s0[1]=='1' and s1[1]=='1';checks['ram_2048']=(directory/'motherboard.ram').stat().st_size==2048
 print(json.dumps(dict(checks=checks,primary=s0,secondary=s1,geometry=[g.width,g.height],origin=[origin.x,origin.y])))
 assert all(checks.values())
finally:
 if proc.poll() is None:proc.terminate();proc.wait(timeout=10)
