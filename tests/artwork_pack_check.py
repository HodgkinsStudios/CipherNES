#!/usr/bin/env python3
"""Synthetic assets only. Validate the actual headless importer and disk store."""
import hashlib, os, pathlib, struct, subprocess, sys, tempfile, zipfile, zlib
binary=pathlib.Path(sys.argv[1]).resolve()
def png(rgb):
    def chunk(t,d): return struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d)&0xffffffff)
    return b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',4,4,8,2,0,0,0))+chunk(b'IDAT',zlib.compress((b'\0'+bytes(rgb)*4)*4))+chunk(b'IEND',b'')
def manifest(images,hash='a'*64):
    return '<CipherArtworkPack version="1.0" system="NES" hashAlgorithm="SHA-256"><Games><Game hash="'+hash+'">'+images+'</Game></Games></CipherArtworkPack>'
def img(kind,path,extra=''): return f'<Image type="{kind}" path="{path}" {extra}/>'
with tempfile.TemporaryDirectory() as root:
    root=pathlib.Path(root);runtime=root/'runtime';runtime.mkdir();env=os.environ.copy();env['CIPHERNES_RUNTIME_DIR']=str(runtime)
    env.pop('DISPLAY',None);env.pop('WAYLAND_DISPLAY',None);env['SDL_VIDEODRIVER']='invalid';env['SDL_AUDIODRIVER']='invalid'
    one=png([25,45,85]);two=png([55,80,120]);three=png([150,80,70]);hash='a'*64
    def pack(name,xml,members):
        p=root/(name+'.zip')
        with zipfile.ZipFile(p,'w',zipfile.ZIP_DEFLATED) as z:
            if xml is not None:z.writestr('Map.xml',xml)
            for n,d in members:z.writestr(n,d)
        return p
    def run(p,*args,ok=True):
        r=subprocess.run([str(binary),*args[:1],str(p),*args[1:]],env=env,capture_output=True,text=True)
        assert (r.returncode==0)==ok,(p.name,r.returncode,r.stdout,r.stderr)
        return r.stdout
    def check(condition,msg):
        assert condition,msg
        print('PASS',msg)
    assets=[('box.png',one),('cart.png',two),('title.png',three),('s1.png',one),('s2.png',two)]
    valid=pack('valid',manifest(img('GameBox','box.png','sha256="'+hashlib.sha256(one).hexdigest()+'"')+img('Cartridge','cart.png')+img('TitleScreen','title.png')+img('Screenshot','s1.png','order="2"')+img('Screenshot','s2.png','order="1"')),assets)
    out=run(valid,'--validate-artwork-pack');media=runtime/'Artwork'/hash
    check('5 would import' in out and not media.exists(),'validate is headless and makes no artwork writes')
    report=root/'report.txt'
    out=run(valid,'--import-artwork-pack','--dry-run','--artwork-report='+str(report))
    check(report.read_text()==out and not media.exists(),'dry-run and explicit report')
    out=run(valid,'--import-artwork-pack')
    check('5 imported' in out and (media/'box.img').read_bytes()==one and (media/'cartridge.img').read_bytes()==two and (media/'title.img').read_bytes()==three,'all singleton types stored by hash')
    order=(media/'screenshots'/'order.txt').read_text().splitlines()
    check(order==[hashlib.sha256(two).hexdigest(),hashlib.sha256(one).hexdigest()],'screenshots follow explicit order')
    check('0 imported, 5 skipped' in run(valid,'--import-artwork-pack'),'idempotent reimport')
    change=pack('replace',manifest(img('GameBox','new.png')),[('new.png',three)])
    check('1 skipped' in run(change,'--import-artwork-pack') and (media/'box.img').read_bytes()==one,'default singleton skip')
    check('1 imported' in run(change,'--import-artwork-pack','--artwork-conflict=replace') and (media/'box.img').read_bytes()==three,'explicit singleton replacement')
    bad_cases=[
      ('missing',None,assets),
      ('traversal',manifest(img('GameBox','../escape.png')),[('../escape.png',one)]),
      ('absolute',manifest(img('GameBox','box.png')),[('/escape.png',one),('box.png',one)]),
      ('missingimage',manifest(img('GameBox','missing.png')),[]),
      ('invalidimage',manifest(img('GameBox','bad.png')),[('bad.png',b'not an image')]),
      ('badhash',manifest(img('GameBox','box.png'),'bad'),assets),
      ('checksum',manifest(img('GameBox','box.png','sha256="'+'b'*64+'"')),assets),
      ('dupsingle',manifest(img('GameBox','box.png')+img('GameBox','cart.png')),assets),
      ('dupname',manifest(img('GameBox','box.png')),[('box.png',one),('BOX.PNG',two)]),
      ('wrongtype',manifest(img('Cover','box.png')),assets),
      ('xxe','<!DOCTYPE x [<!ENTITY x SYSTEM "file:///etc/passwd">]>'+manifest(img('GameBox','box.png')),assets),
      ('malformed','<CipherArtworkPack>',assets),
      ('duporder',manifest(img('Screenshot','s1.png','order="1"')+img('Screenshot','s2.png','order="1"')),assets),
      ('badorder',manifest(img('Screenshot','s1.png','order="0"')),assets),
      ('latefailure',manifest(img('GameBox','box.png')+img('Cartridge','bad.png'),'c'*64),[('box.png',one),('bad.png',b'bad')]),
    ]
    symlink=zipfile.ZipInfo('link.png');symlink.create_system=3;symlink.external_attr=0o120777<<16
    bad_cases.append(('symlink',manifest(img('GameBox','link.png')),[(symlink,b'/etc/passwd')]))
    for name,xml,items in bad_cases:
        p=pack(name,xml,items)
        run(p,'--import-artwork-pack','--artwork-conflict=replace',ok=False)
        check((media/'box.img').read_bytes()==three and not (runtime/'Artwork'/('c'*64)).exists(),f'reject {name} before writes')
    oversize=pack('oversize',manifest(img('GameBox','big.png')),[('big.png',b'\0'*(32*1024*1024+1))])
    run(oversize,'--import-artwork-pack',ok=False);check(True,'reject oversized expanded entry')
    print('ARTWORK PACK CHECKS PASS')
