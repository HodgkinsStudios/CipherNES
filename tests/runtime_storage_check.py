#!/usr/bin/env python3
"""Check runtime paths using an original synthetic battery-backed NROM fixture."""
import os, pathlib, subprocess, sys, tempfile, zipfile
binary = str(pathlib.Path(sys.argv[1]).resolve())
with tempfile.TemporaryDirectory(prefix='ciphernes-storage-') as temp:
    base=pathlib.Path(temp); home=base/'home'; home.mkdir(); launch=base/'launch'; launch.mkdir()
    env=dict(os.environ, HOME=str(home), XDG_DATA_HOME=str(base/'ignored-xdg'))
    env.pop('CIPHERNES_RUNTIME_DIR',None)
    root=home/'.local/share/HodgkinsStudios/CipherNES'
    def run(*args, e=env):
        r=subprocess.run([binary,*args], cwd=launch, env=e, capture_output=True, text=True, timeout=60)
        assert r.returncode==0, (args,r.returncode,r.stdout,r.stderr)
    run('--help')
    dirs='SaveState Saves Screenshots Videos Cheats TAS bios logs roms config GG Cassettes Recordings/Audio cache/roms'.split()
    assert all((root/d).is_dir() for d in dirs) and not (base/'ignored-xdg').exists()
    print('PASS default directory tree (including all new folders), fixed ~/.local/share')
    sentinel=root/'Saves'/'existing.SAV'; sentinel.write_bytes(b'existing-save'); cfg=root/'CipherNES.cfg'; cfg.write_bytes(b'existing-config')
    run('--help'); assert sentinel.read_bytes()==b'existing-save' and cfg.read_bytes()==b'existing-config'
    print('PASS existing save and configuration preserved')
    image=bytearray(16+16384+8192); image[:4]=b'NES\x1a'; image[4]=image[5]=1; image[6]=2
    image[16:24]=bytes.fromhex('a95a8d00604c0580'); image[16+0x3ffa:16+0x4000]=b'\x00\x80'*3
    (launch/'battery.nes').write_bytes(image)
    run('--validate','battery.nes','5'); save=root/'Saves'/'battery.SAV'; assert save.is_file() and save.read_bytes()[0]==0x5a
    print('PASS battery save under default root, relative ROM input works')
    with zipfile.ZipFile(launch/'game.zip','w',zipfile.ZIP_DEFLATED) as z: z.writestr('nested/battery.nes',image)
    run('--validate','game.zip','5'); assert not list((root/'cache/roms').iterdir())
    print('PASS ZIP load and runtime cache cleanup')
    run('--capture-image','battery.nes','explicit.png','5'); assert (launch/'explicit.png').read_bytes().startswith(b'\x89PNG') and not (root/'explicit.png').exists()
    print('PASS explicit relative CLI output stays relative to launch directory')
    override=dict(env,CIPHERNES_RUNTIME_DIR='isolated'); run('--validate','game.zip','5',e=override)
    assert (launch/'isolated/Saves/battery.SAV').exists() and not list((launch/'isolated/cache/roms').iterdir()) and not (launch/'isolated/isolated').exists()
    print('PASS relative runtime override, ZIP cache and save placement')
    assert {p.name for p in launch.iterdir()}=={'battery.nes','game.zip','explicit.png','isolated'}
    print('PASS no unexpected generated files in launch directory')
