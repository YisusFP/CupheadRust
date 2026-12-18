"""Compare equal-tick screenshots from two CupheadLive runs, without rescaling."""
import argparse
import csv
from pathlib import Path
import re

import numpy as np
from PIL import Image


def images(folder):
    return {int(p.stem):p for p in folder.glob('*.png') if re.fullmatch(r'\d{5}',p.stem)}


def compare(first,second,out,expected=()):
    a,b=images(first),images(second)
    ticks=sorted(set(a)|set(b)|set(expected))
    if not ticks or out.resolve() in (first.resolve(),second.resolve()):
        raise ValueError('Se necesitan tomas y una carpeta de salida distinta')
    tags=[re.search(r'-([0-9A-F]{8})-a\d+$',p.name) for p in (first,second)]
    if all(tags) and tags[0][1]!=tags[1][1]:
        raise ValueError('Las tomas de controles son diferentes')
    out.mkdir(parents=True,exist_ok=True)
    rows=[]
    for tick in ticks:
        row=dict(tick=tick)
        if tick not in a or tick not in b:
            row['status']='missing_'+('A' if tick not in a else '')+('B' if tick not in b else '')
        else:
            with Image.open(a[tick]) as x,Image.open(b[tick]) as y:
                if x.size!=(480,272) or x.size!=y.size:
                    raise ValueError(f'Dimensiones incorrectas en {tick}')
                delta=np.abs(np.asarray(x.convert('RGB'),dtype=np.int16)-np.asarray(y.convert('RGB'),dtype=np.int16))
            mask=delta.max(axis=2)
            changed=int(np.count_nonzero(mask))
            row.update(status='different' if changed else 'equal',pixels=changed,
                       percent=round(100*changed/mask.size,6),mae=round(float(delta.mean()),6),
                       max_channel=int(delta.max()),pixels_gt8=int((mask>8).sum()))
            if changed:
                yy,xx=np.where(mask)
                row.update(left=xx.min(),top=yy.min(),right=xx.max(),bottom=yy.max())
                Image.fromarray(np.minimum(delta*4,255).astype('uint8')).save(out/f'diff-{tick:05}.png')
        rows.append(row)
    with (out/'comparison.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames='tick status pixels percent mae max_channel pixels_gt8 left top right bottom'.split())
        writer.writeheader()
        writer.writerows(rows)
    return rows


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    for name in ('first','second','out'):
        ap.add_argument(name,type=Path)
    ap.add_argument('--ticks',default='')
    args=ap.parse_args()
    rows=compare(args.first,args.second,args.out,[int(n) for n in args.ticks.split(',') if n])
    for row in rows:
        print(row['tick'],row['status'],row.get('pixels','-'),row.get('percent','-'))
    if any(r['status'].startswith('missing') for r in rows):
        raise SystemExit(2)
