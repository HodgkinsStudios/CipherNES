import sys,os,pathlib,subprocess,time
from Xlib import X,XK,display
from Xlib.ext import xtest
root=pathlib.Path(sys.argv[1]).resolve();root.mkdir(exist_ok=False);log=root/'input_ui.log';env=os.environ.copy();env.update(CIPHERNES_RUNTIME_DIR=str(root),SDL_AUDIODRIVER='dummy');cfg=root/'Arcade/DualSystem/input.cfg'
def run(first):
 with log.open('ab') as f:
  p=subprocess.Popen(sys.argv[2:],stdout=f,stderr=subprocess.STDOUT,env=env)
  try:
   d=display.Display();r=d.screen().root
   def find(w):
    try:
     if 'Vs. DualSystem' in (w.get_wm_name() or ''):return w
     for x in w.query_tree().children:
      y=find(x)
      if y:return y
    except Exception:pass
   for _ in range(100):
    w=find(r)
    if w:break
    time.sleep(.1)
   assert w;w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.3)
   def key(name):
    k=d.keysym_to_keycode(XK.string_to_keysym(name));assert k;xtest.fake_input(d,X.KeyPress,k);d.sync();time.sleep(.06);xtest.fake_input(d,X.KeyRelease,k);d.sync();time.sleep(.08)
   if not first:
    before=cfg.read_bytes();key('Tab');key('F5');time.sleep(.2);assert cfg.read_bytes()==before
   key('Tab');key('Right');key('Right');key('Right');key('Down');key('Down');key('Down');key('Down');key('k');key('y');key('F5');time.sleep(.2)
   assert cfg.exists();lines=cfg.read_text().splitlines();assert lines[1+3*9+1+4].split()[0]=='28';assert lines[1+4+1].split()[0]=='29';before=cfg.read_bytes()
   key('F8');key('y');time.sleep(.3);key('F8');time.sleep(.2)
   import struct
   tape=list(root.rglob('paired.vdt'));assert len(tape)==1;data=tape[0].read_bytes();magic,rate,n,count=struct.unpack_from('<IIII',data);assert magic==0x31544456 and count>0;frames=[data[16+n+i*10:16+n+(i+1)*10] for i in range(count)];assert any(f[6]&0x80 for f in frames), 'P4 A remap did not reach emulation';assert not any((f[0]|f[1]|f[5])&0x80 for f in frames), 'wrong port A'
   key('Tab');key('k');key('b');key('Escape');time.sleep(.2);assert cfg.read_bytes()==before
   if not first:
    key('Tab');key('F2');key('F5');time.sleep(.2);assert cfg.read_text().splitlines()[1+3*9+1+4].split()[0]=='36'
   key('Escape');assert p.wait(timeout=10)==0
  finally:
   if p.poll() is None:p.terminate();p.wait(timeout=5)
run(True);run(False);print('PASS four-port keyboard remap, actual P4-only recorded input, save isolation, discard, reload, reset defaults, two desktop exits')
print(log.read_text())
