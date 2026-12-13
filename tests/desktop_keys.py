import os,sys,subprocess,time,pathlib,hashlib,struct
from Xlib import X, XK, display
from Xlib.ext import xtest
# Usage: xvfb-run -a python3 tests/desktop_keys.py FRESH_RUNTIME_DIR BINARY --vs-dual FIRST SECOND
root=pathlib.Path(sys.argv[1]).resolve();root.mkdir(exist_ok=False)
log=root/'desktop.log';env=os.environ.copy();env.update(CIPHERNES_RUNTIME_DIR=str(root),SDL_AUDIODRIVER='dummy')
with log.open('wb') as f:
 p=subprocess.Popen(sys.argv[2:],stdout=f,stderr=subprocess.STDOUT,env=env)
 try:
  d=display.Display();r=d.screen().root
  def find(w):
   try:
    title=w.get_wm_name()
    if title and 'Vs. DualSystem' in title:return w
    for x in w.query_tree().children:
     found=find(x)
     if found:return found
   except Exception:pass
  w=None
  for _ in range(100):
   w=find(r)
   if w:break
   time.sleep(.1)
  assert w,'no dual desktop window';w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync()
  def key(name):
   k=d.keysym_to_keycode(XK.string_to_keysym(name));assert k
   xtest.fake_input(d,X.KeyPress,k);d.sync();time.sleep(.08);xtest.fake_input(d,X.KeyRelease,k);d.sync();time.sleep(.1)
  def wait(s,timeout=12):
   end=time.monotonic()+timeout
   while time.monotonic()<end:
    if s in log.read_text(errors='replace'):return
    if p.poll() is not None:raise RuntimeError(log.read_text())
    time.sleep(.1)
   raise RuntimeError('Missing '+s+'\n'+log.read_text())
  time.sleep(.5);key('F8');wait('PAIR MOVIE RECORDING');key('F3');key('F9');time.sleep(.8);key('space');key('BackSpace');wait('PAIR REWOUND / SPACE RESUME');key('BackSpace');key('space');time.sleep(.5);key('F8');wait('PAIR MOVIE SAVED')
  files=list(root.rglob('paired.vdt'));assert len(files)==1,files
  b=files[0].read_bytes();magic,rate,n,count=struct.unpack_from('<IIII',b);assert magic==0x31544456 and count>2 and len(b)==16+n+10*count+64 and hashlib.sha256(b[:-64]).hexdigest().encode()==b[-64:]
  key('F12');wait('PAIR REPLAY STARTED');wait('PAIR REPLAY FINISHED',20)
  corrupt=bytearray(b);corrupt[100]^=1;files[0].write_bytes(corrupt);key('F12');wait('PAIR MOVIE LOAD FAILED - SESSION UNCHANGED');files[0].write_bytes(b)
  key('Escape');assert p.wait(timeout=10)==0
  # Read-only host meter count should reflect actual coin events, not movie replays.
  cfgs=list(root.rglob('*.cfg'));print('movie_frames='+str(count),'sample_rate='+str(rate),'file_bytes='+str(len(b)),'sha256='+hashlib.sha256(b).hexdigest(),'exit=0');print(log.read_text());meters={x.name:x.read_text().splitlines()[1].split() for x in cfgs if x.name in ('primary.cfg','secondary.cfg')};assert len(meters)==2 and all(v[1:]==['1','0'] for v in meters.values());print('CONFIGS',meters)
 finally:
  if p.poll() is None:p.terminate();p.wait(timeout=5)
