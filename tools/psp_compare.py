"""Compare CH2 combat windows only at the same CPU clock and sync setting."""
import argparse
from collections import defaultdict
import csv
from pathlib import Path
from psp_live import FIELDS, LEVELS, SCENES


def summary(path):
    groups=defaultdict(list)
    with path.open(encoding='utf8') as stream:
        rows=csv.reader(stream)
        if next(rows,[])!=FIELDS:
            raise ValueError('Solo se admite el formato CH2')
        for row in rows:
            if len(row)!=len(FIELDS):
                continue
            v=list(map(int,row))
            if v[16]==SCENES.index('Combate') and v[4] and v[5]:
                groups[v[2],v[12],v[3]].append(v)
    return groups


def stats(rows):
    seconds=sum(v[5] for v in rows)/1e6
    return (seconds,sum(v[4] for v in rows)/seconds,
            max(v[6] for v in rows)/1000,
            100*sum(v[6]>33333 for v in rows)/len(rows),
            sum(v[10] for v in rows)/seconds)


def compare(a,b):
    print('Nivel       MHz modo  sesion    seg     FPS  pico_ms  %ventanas>33ms  fallos/s')
    for key in sorted(a.keys()&b.keys()):
        level,cpu,sync=key
        name=LEVELS[level] if level<len(LEVELS) else str(level)
        for label,group in [('antes',a),('ahora',b)]:
            sec,fps,peak,slow,misses=stats(group[key])
            print(f'{name:11} {cpu:3} {"SYNC" if sync else "FREE"}  {label:6} {sec:6.1f} {fps:7.2f} {peak:8.2f} {slow:15.1f} {misses:9.2f}')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before',type=Path)
    parser.add_argument('after',type=Path)
    args=parser.parse_args()
    compare(summary(args.before),summary(args.after))
