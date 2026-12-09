#!/usr/bin/env python3
"""Verify CP021 identity/geometry evidence against a local extracted ROM archive.

Optional preservation database files are acquired separately by the maintainer;
this script never changes ROMs or connects to a network.
"""
import argparse
import csv
import hashlib
from pathlib import Path
import xml.etree.ElementTree as ET
import zlib


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def crc32(data):
    return f'{zlib.crc32(data):08x}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom_dir', type=Path, help='Extracted mapper 4 archive (recursive)')
    parser.add_argument('--opennes', type=Path, help='Optional OpenNES.dat, version 3.23b, 2021-12-27')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    with (root/'docs/CP021_MMC3_INTEGRITY.csv').open(encoding='utf-8', newline='') as f:
        rows = list(csv.DictReader(f))
    assert len(rows) == 46 and len({r['sha256'] for r in rows}) == 46
    targets = {r['sha256']:r for r in rows}
    # Include exact control hashes needed for proof of truncation and stuck bit.
    controls = {'60d530d17d5f1db760069bfd82398574bd74d719a48e9998a905394b15c84136'}
    with (root/'docs/CP021_MMC3_SIBLING_COMPARISONS.csv').open(encoding='utf-8', newline='') as f:
        pairs = list(csv.DictReader(f))
    for p in pairs:
        if p['problem_id'] in {'M0004-001245','M0004-001666'} and p['control_id'] in {'M0004-001242','M0004-001669'}:
            controls.add(p['control_sha256'])
    wanted = set(targets)|controls
    files = {}
    for path in args.rom_dir.rglob('*'):
        if not path.is_file() or path.suffix.lower() != '.nes':
            continue
        data = path.read_bytes()
        h = sha256(data)
        if h in wanted:
            files[h] = data
    assert wanted <= files.keys(), f'Missing identities: {sorted(wanted-files.keys())}'
    database = {}
    if args.opennes:
        tree = ET.parse(args.opennes)
        for game in tree.getroot().findall('game'):
            for rom in game.findall('rom'):
                database.setdefault(rom.get('sha1','').lower(), []).append((game.get('name'), rom.get('size'), rom.get('crc','').lower()))
    for r in rows:
        data = files[r['sha256']]
        assert data[:4] == b'NES\x1a' and data[7]&12 != 8
        trainer = 512 if data[6]&4 else 0
        prg_size, chr_size = data[4]*16384, data[5]*8192
        payload = data[16+trainer:]
        prg, chr_rom = payload[:prg_size], payload[prg_size:prg_size+chr_size]
        actual = {'header': data[:16].hex(), 'actual_bytes': len(data), 'prg_declared':prg_size,
                  'chr_declared':chr_size,'trainer_bytes':trainer,'payload_bytes':len(payload),
                  'delta':len(payload)-prg_size-chr_size,'full_sha1':sha1(data),
                  'payload_sha1':sha1(payload),'headerless_sha1':sha1(data[16:]),
                  'prg_sha1':sha1(prg),'chr_sha1':sha1(chr_rom),'prg_crc32':crc32(prg),
                  'chr_crc32':crc32(chr_rom),'payload_crc32':crc32(payload),
                  'opennes_headerless_bytes':len(data)-16,'opennes_headerless_crc32':crc32(data[16:]),
                  'opennes_sha1':sha1(data[16:])}
        for field,value in actual.items():
            assert str(value)==r[field],(r['id'],field,value,r[field])
        if args.opennes:
            assert (r['opennes_headerless_name'],r['opennes_headerless_bytes'],r['opennes_headerless_crc32']) in database.get(r['opennes_sha1'],[]),r['id']
    for r in pairs:
        if r['problem_id'] in {'M0004-001245','M0004-001666'} and r['control_id'] in {'M0004-001242','M0004-001669'}:
            a,b=files[r['problem_sha256']],files[r['control_sha256']]
            payload=lambda d:d[16+(512 if d[6]&4 else 0):]
            assert payload(b).startswith(payload(a)) and len(payload(a))<len(payload(b)),r['problem_id']
    bad=files[next(r['sha256'] for r in rows if r['id']=='M0004-000352')]
    good=files['60d530d17d5f1db760069bfd82398574bd74d719a48e9998a905394b15c84136']
    def parts(d):
        offset=16+(512 if d[6]&4 else 0); size=d[4]*16384
        return d[offset:offset+size],d[offset+size:offset+size+d[5]*8192]
    bp,bc=parts(bad); gp,gc=parts(good)
    assert bp==gp and len(bc)==len(gc)==131072 and bc==bytes(v|1 for v in gc)
    assert sum(x!=y for x,y in zip(bc,gc))==72021
    print('PASS: 46 exact original identities, iNES geometry, hash fields, OpenNES recorded size/CRC/SHA1, two truncated prefixes, and Crystalis stuck bit.')
    print('OpenNES XML independently re-read locally.' if args.opennes else 'OpenNES recorded match fields verified locally; supply --opennes to re-read the external DAT itself.')


if __name__=='__main__':
    main()
