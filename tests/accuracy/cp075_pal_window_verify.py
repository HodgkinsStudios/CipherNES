#!/usr/bin/env python3
"""Verify original PAL window-family raster writes against the window5 source.

Run with the read-only raster_trace built by build_raster_trace.sh and the public
input_sequence_probe linked against uninstrumented non-LTO objects. ROM files
must match the register SHA-256; private raw frames and traces are not packaged.
This is a scoped functional check, not a calibrated analog or edge-pixel oracle.
"""
import argparse,csv,hashlib,pathlib,subprocess,tempfile

# win_timing.asm ColorTable; high-bit set entries suppress a write.
TABLE = bytes.fromhex('2c 3c 2c 3c f9 f0 f9 fe 2c 2c 3c 31 21 21 31 21 31 21 11 21 f8 f0 f8 fe 21 11 21 22 12 22 12 12 22 13 23 13 f7 f0 f7 fe 14 04 14 04 f7 f0 f7 fe')
CASES = {'235':('window2_pal.nes',80,True), '237':('window_old_pal.nes',128,False), '306':('colorwin_pal.nes',128,True)}

def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()

def run(rom_dir, register, tracer, probe, output, private):
    original={r['id']:r for r in csv.DictReader(register.open(newline=''))}
    results=[]
    for id,(name,y,initial) in CASES.items():
        row=original[id]; rom=rom_dir/name
        assert sha(rom)==row['sha256'],f'Wrong original: {name}'
        header=rom.read_bytes()[:16]; assert header[:4]==b'NES\x1a' and not (header[7]&12)==8
        mapper=(header[6]>>4)|(header[7]&240)
        assert mapper==0, (name,mapper)
        folder=private/id;folder.mkdir(parents=True,exist_ok=True)
        neutral=folder/'neutral.txt';neutral.write_text('')
        expected=[(y+i,v) for i,v in enumerate(TABLE) if v<128]
        assert len(expected)==32
        if initial:expected.insert(0,(y-1,4))
        expected.append((y+48,15))
        runs=[(60,63),(117,120)]
        for run_id,(first,last) in enumerate(runs,1):
            trace=folder/f'trace{run_id}.csv'
            subprocess.run([str(tracer),str(rom),'120',str(first),str(last),str(neutral),str(trace),'pal'],cwd=folder,check=True)
            frames={f:[] for f in range(first,last+1)}; hashes={}
            with trace.open(newline='') as src:
                for x in csv.DictReader(src):
                    f=int(x['frame']);event=x['event']
                    if event=='PPU_WRITE' and int(x['a'])==0x3f00:
                        frames[f].append((int(x['scanline']),int(x['dot']),int(x['b'])))
                    if event=='FRAMEBUFFER':hashes[f]=x['c']
            for f,writes in frames.items():
                actual=[(s,v) for s,d,v in writes]
                assert actual==expected,(name,f,actual,expected)
                # Table writes are after the 256 visible pixels and within the scanline.
                assert all(257<=d<=340 for s,d,v in writes),(name,f,writes)
                assert f in hashes
                for i,(s,d,v) in enumerate(writes):
                    results.append(dict(id=id,rom=name,sha256=row['sha256'],mapper=mapper,submapper='not encoded (iNES)',profile='explicit PAL phase 0 / RGB',run=run_id,frame=f,write=i,scanline=s,dot=d,value=f'{v:02x}',role='initial' if initial and i==0 else 'restore' if i==len(writes)-1 else 'table',frame_fnv64=hashes[f]))
        for trial in (1,2):
            a=folder/f'frame60_{trial}.raw';b=folder/f'frame120_{trial}.raw'
            subprocess.run([str(probe),str(rom),'pal'],input=f'frames 60 0 0\nsnap {a}\nframes 60 0 0\nsnap {b}\n',text=True,cwd=folder,check=True)
        for f in (60,120):
            a=folder/f'frame{f}_1.raw';b=folder/f'frame{f}_2.raw'
            assert a.stat().st_size==256*240*4 and sha(a)==sha(b),(name,f)
            print(name,f,sha(a))
    with output.open('w',newline='') as dst:
        w=csv.DictWriter(dst,fieldnames=list(results[0]));w.writeheader();w.writerows(results)
    print(f'PASS {len(CASES)} originals, {len(CASES)*8} traced frames, {len(results)} exact scheduled palette writes; paired uninstrumented framebuffer hashes match')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('rom_dir',type=pathlib.Path);p.add_argument('register',type=pathlib.Path);p.add_argument('tracer',type=pathlib.Path);p.add_argument('probe',type=pathlib.Path);p.add_argument('output',type=pathlib.Path);p.add_argument('private',type=pathlib.Path);a=p.parse_args()
    run(*(getattr(a,k).resolve() for k in ('rom_dir','register','tracer','probe','output','private')))
