#!/usr/bin/env python3
"""Read-only candidate discovery; a payload match is NOT a startup verdict.

Usage: python3 tests/accuracy/payload_sibling_audit.py ROM_DIRECTORY
ROM_DIRECTORY contains original files named by SHA-256, with .nes extension.
Only complete ordinary iNES declared payloads and identical trainer bytes are
compared. NES 2.0, UNIF and ambiguous geometries are outside this audit.
"""
import argparse
import collections
import csv
import hashlib
from pathlib import Path
import sys


def digest(data):
    return hashlib.sha256(data).hexdigest()


def payload(data):
    if len(data) < 16 or data[:4] != b'NES\x1a' or data[7] & 12 == 8:
        return None
    trainer = 512 if data[6] & 4 else 0
    prg, chr_ = data[4] * 16384, data[5] * 8192
    end = 16 + trainer + prg + chr_
    if not prg or end > len(data):
        return None
    return (prg, chr_, trainer, digest(data[16:end]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom_dir', type=Path)
    parser.add_argument('--register', type=Path, default=Path(__file__).resolve().parents[2] / 'docs/ROM_STATUS.csv')
    args = parser.parse_args()
    with args.register.open(newline='', encoding='utf-8') as f:
        rows = list(csv.DictReader(f))
    index = collections.defaultdict(list)
    problems = []
    checked = 0
    for row in rows:
        path = args.rom_dir / (row['sha256'] + '.nes')
        if not path.is_file():
            continue
        data = path.read_bytes()
        if digest(data) != row['sha256']:
            raise ValueError(f"Original identity mismatch: {row['stable_id']}")
        checked += 1
        key = payload(data)
        if key is None:
            continue
        record = (row, data[:16].hex())
        if row['status'] == 'PASS':
            index[key].append(record)
        elif row['status'] != 'BAD_ROM':
            problems.append((key, record))
    writer = csv.writer(sys.stdout)
    writer.writerow(['stable_id', 'status', 'original_filename', 'sha256', 'header', 'reference_id', 'reference_name', 'reference_sha256', 'reference_header', 'declared_payload_sha256'])
    for key, (row, header) in problems:
        for ref, ref_header in index.get(key, []):
            writer.writerow([row['stable_id'], row['status'], row['original_filename'], row['sha256'], header, ref['stable_id'], ref['original_filename'], ref['sha256'], ref_header, key[-1]])
    print(f'{checked} original hashes verified; candidates require independent hardware and startup verification', file=sys.stderr)


if __name__ == '__main__':
    main()
