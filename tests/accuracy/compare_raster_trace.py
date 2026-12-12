#!/usr/bin/env python3
"""Streaming first-divergence comparison of raster_trace CSVs.
Only compares like-for-like event schemas and identical input/replay conditions.
Do not infer a hardware fault from differences between different ROM revisions.
"""
import argparse
import csv
import itertools
import sys
from pathlib import Path

COLUMNS = ['frame','tick','scanline','dot','event','a','b','c','d','e','f']

def read(path, events, ignore_tick):
    with path.open(newline='') as stream:
        reader = csv.DictReader(stream)
        if reader.fieldnames != COLUMNS:
            raise ValueError(f'{path}: unexpected trace schema')
        for row in reader:
            if None in row or any(v is None for v in row.values()):
                raise ValueError(f'{path}: malformed row at line {reader.line_num}')
            if events and row['event'] not in events:
                continue
            yield tuple(row[k] for k in COLUMNS if not (ignore_tick and k=='tick'))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('left',type=Path);p.add_argument('right',type=Path)
    p.add_argument('--events',nargs='+',help='include only these event types')
    p.add_argument('--ignore-tick',action='store_true',help='still compare frame and raster coordinate; use only with known aligned runs')
    a=p.parse_args()
    try:
        missing=object(); count=0
        for l,r in itertools.zip_longest(read(a.left,a.events,a.ignore_tick),read(a.right,a.events,a.ignore_tick),fillvalue=missing):
            if l!=r:
                print(f'FIRST DIVERGENCE at selected event {count+1}')
                print('LEFT ', '<EOF>' if l is missing else l)
                print('RIGHT', '<EOF>' if r is missing else r)
                return 1
            count+=1
        if not count:
            print('NO SELECTED EVENTS');return 2
        print(f'MATCH {count} selected events');return 0
    except (OSError,ValueError,csv.Error) as e:
        print(str(e),file=sys.stderr);return 2
if __name__=='__main__':sys.exit(main())
