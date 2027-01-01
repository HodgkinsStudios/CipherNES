#!/usr/bin/env python3
"""Independent-process acceptance. Uses only generated test images and disposable files."""
import os,sys,tempfile,subprocess,pathlib,struct,zlib,hashlib,time
exe=pathlib.Path(sys.argv[1]).resolve();fixtures=pathlib.Path(sys.argv[2]).resolve()
with tempfile.TemporaryDirectory() as tmp:
 os.chdir(tmp);p=pathlib.Path
 def run(*cmd,expect=True):
  r=subprocess.run([str(exe),*map(str,cmd)],capture_output=True,text=True)
  if (r.returncode==0)!=expect: raise RuntimeError((cmd,r.stdout,r.stderr))
  return r.stdout+r.stderr
 rom=fixtures/'movie.nes';movie=fixtures/'movie.fm2'
 run('--tas-convert',rom,movie,'new.cntas')
 run('--tas-replay',rom,movie,'--trace=ref.tsv')
 run('--tas-verify',rom,'new.cntas','ref.tsv')
 print('PASS independent save/reopen/verification, every synthetic row')
 data=p('new.cntas').read_bytes()
 # Replacing a valid destination stores the previous valid version.
 run('--tas-convert',rom,fixtures/'pal.fm2','new.cntas')
 assert p('new.cntas.bak').read_bytes()==data
 run('--tas-verify',rom,'new.cntas.bak','ref.tsv')
 for name,blob in [('required',data+struct.pack('<III',30,0,0)),('wrong-length',data[:-8]),('oversize-chunk',data[:16]+b'\xff'*4+data[20:])]:
  p(name+'.cntas').write_bytes(blob);run('--tas-inspect',name+'.cntas',expect=False)
 p('optional.cntas').write_bytes(data+struct.pack('<III',0x8000ff00,4,zlib.crc32(b'note'))+b'note')
 run('--tas-verify',rom,'optional.cntas','ref.tsv')
 print('PASS truncation, bounded sizes, unknown required / optional extension rules')
 lines=p('ref.tsv').read_text().splitlines();fields=lines[2].split();fields[7]='intentional-mismatch';lines[2]=' '.join(fields);p('different.tsv').write_text('\n'.join(lines)+'\n')
 msg=run('--tas-verify',rom,'new.cntas.bak','different.tsv',expect=False)
 assert 'boundary 3 in state' in msg
 print('PASS first difference correctly reported at boundary 3, state component')
 # Polling fixture replaced with a tiny authored SRAM writer. Kill actual
 # playback after a non-empty raw trace confirms that private CPU writes ran.
 battery=bytearray(rom.read_bytes());battery[6]|=2
 battery[16:24]=bytes.fromhex('A9478D00604C0580')
 br=p('Movie.nes');br.write_bytes(battery);saves=p('Saves');saves.mkdir(exist_ok=True)
 sentinel=bytes([0xa5])*8192;normal=saves/'Movie.SAV';normal.write_bytes(sentinel)
 cn=4000;bi=p('battery.ci');bn=b'Movie'
 bi.write_bytes(b'PIXELCI1'+struct.pack('<IIQII',1,32+len(bn),cn,len(bn),2)+bn+bytes(cn*2))
 child=subprocess.Popen([str(exe),'--tas-replay',br,bi,'--ram-trace=started.ram'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 deadline=time.monotonic()+15
 while (not p('started.ram').exists() or p('started.ram').stat().st_size<8192) and child.poll() is None and time.monotonic()<deadline:time.sleep(.001)
 assert child.poll() is None and p('started.ram').stat().st_size>=8192
 child.kill();child.wait();assert normal.read_bytes()==sentinel
 print('PASS normal battery bytes unchanged after killing an active private SRAM-writing movie')
 # Generate enough pure input data to stop an actual writer during publication.
 count=850000;name=b'fixture';p('long.ci').write_bytes(b'PIXELCI1'+struct.pack('<IIQII',1,32+len(name),count,len(name),2)+name+bytes(count*2))
 target=p('safe.cntas');target.write_bytes(data);p('TAS').mkdir()
 q=subprocess.Popen([str(exe),'--tas-convert',str(rom),'long.ci',str(target)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 deadline=time.monotonic()+30
 while not list(p('.').glob('.safe.cntas.tmp*')) and q.poll() is None and time.monotonic()<deadline:pass
 if q.poll() is None:q.kill()
 q.wait()
 surviving=target.read_bytes();assert surviving==data or '850000' in run('--tas-inspect',target)
 run('--tas-inspect',target)
 print('PASS interrupted publish leaves an entire previous or new project, never partial')

