#!/usr/bin/env python3
"""Read-only audit of legacy hM04/FDS Hack images against a SHA-256 register.

The input directory contains <sha256>.nes files extracted by the owner. No
ROM content is exported, repaired, or copied to the repository. Filename
labels select the investigation cohort only, never a runtime hardware profile.
"""
import argparse
import csv
import hashlib
import pathlib
import re
import sys


def sha(data):
    return hashlib.sha256(data).hexdigest()


def read_verified(root, row):
    path = root / (row['sha256'] + '.nes')
    if not path.is_file():
        return None
    data = path.read_bytes()
    if sha(data) != row['sha256']:
        raise ValueError('SHA-256 mismatch: ' + row['stable_id'])
    return data


def geometry(data):
    if len(data) < 16 or data[:4] != b'NES\x1a':
        return None
    if data[7] & 12 == 8:  # NES 2.0 may encode exponent/multiplier sizes.
        return None
    return 16 + (512 if data[6] & 4 else 0), data[4]*16384, data[5]*8192


def title(name):
    return re.split(r'\s+\[', name)[0].removesuffix('.nes').casefold()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--register', type=pathlib.Path, required=True)
    parser.add_argument('--images', type=pathlib.Path, required=True)
    parser.add_argument('--bios', type=pathlib.Path, help='Optional owner-supplied 8 KiB FDS BIOS; only comparison counts emitted')
    parser.add_argument('--runs', type=pathlib.Path, help='Optional TSV stable_id,sha256,prior_status,exit_code,sample_count,name')
    args = parser.parse_args()
    rows = list(csv.DictReader(args.register.open(encoding='utf-8', newline='')))
    bios = args.bios.read_bytes() if args.bios else None
    if bios is not None and len(bios) != 8192:
        raise ValueError('FDS BIOS must be exactly 8192 bytes')
    runs = {}
    if args.runs:
        with args.runs.open(newline='') as f:
            for key,digest,prior,rc,count,_ in csv.reader(f,delimiter='\t'):
                runs[key]=(digest,prior,rc,count)
    controls = {}
    for row in rows:
        if row['status'] == 'PASS':
            controls.setdefault(title(row['original_filename']), []).append(row)
    fields = ['stable_id','sha256','original_filename','prior_status','available','trainer_flag','declared_bytes','actual_bytes','shortfall','bios_equal_bytes','same_payload_control','control_trainer','exit_code','sample_count','disposition']
    out = csv.DictWriter(sys.stdout,fieldnames=fields,lineterminator='\n');out.writeheader()
    for row in rows:
        name = row['original_filename']
        if '[hM04]' not in name and '(FDS Hack)' not in name:
            continue
        data = read_verified(args.images,row)
        result = dict(stable_id=row['stable_id'],sha256=row['sha256'],original_filename=name,prior_status=row['status'],available=int(data is not None),disposition='unchanged')
        if row['stable_id'] in runs:
            h,prior,rc,count=runs[row['stable_id']]
            if h!=row['sha256'] or prior!=row['status'] or data is None:raise ValueError('Run identity mismatch')
            result.update(exit_code=rc,sample_count=count)
        g = geometry(data) if data is not None else None
        if g is not None:
            off,prg,chr=g;required=off+prg+chr
            result.update(trainer_flag=int(off==528),declared_bytes=required,actual_bytes=len(data),shortfall=max(0,required-len(data)))
            if off==528 and required-len(data)==512:
                result['disposition']='512-byte shortfall; trainer or payload missing; do not auto-repair'
            if bios is not None and prg>=8192 and off+prg<=len(data):
                result['bios_equal_bytes']=sum(x==y for x,y in zip(data[off+prg-8192:off+prg],bios))
            if row['status'] not in ('PASS','BAD_ROM') and len(data)>=off+prg+chr:
                for control in controls.get(title(name),[]):
                    other=read_verified(args.images,control)
                    if other is None:continue
                    cg=geometry(other)
                    if cg is None:continue
                    co,cp,cc=cg
                    if (prg,chr)!=(cp,cc) or len(other)<co+cp+cc:continue
                    if data[off:off+prg+chr]==other[co:co+cp+cc]:
                        result['same_payload_control']=control['stable_id']
                        result['control_trainer']='equal' if off==co==528 and data[16:528]==other[16:528] else 'different or absent' if co==528 else 'none'
                        break
        out.writerow(result)


if __name__=='__main__':main()
