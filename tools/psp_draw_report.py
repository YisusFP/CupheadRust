#!/usr/bin/env python3
"""Resume el reparto del tiempo de dibujo por reloj a partir de detalle/*.csv de PSP Live.

Uso: python tools/psp_draw_report.py <detalle.csv>... [--level 7]
Los valores son microsegundos por cuadro (mediana). "mundo" incluye "primitivas".
"""
import argparse
import csv
import statistics
import sys
from collections import defaultdict

BLOCKS = ('prof_prep_us', 'prof_world_us', 'prof_prim_us', 'prof_hud_us', 'prof_tail_us', 'prof_panel_us')


def report(rows, level=None):
    """rows: dicts con los campos de SLOW_FIELDS. Devuelve {mhz: {columna: mediana por cuadro}}."""
    groups = defaultdict(list)
    for row in rows:
        try:
            if level is not None and int(row['level']) != level:
                continue
            mhz = int(row['mhz'])
            frames = max(1, int(row['frames']))
            if not mhz:
                continue
            groups[mhz].append({k: int(row[k]) / frames for k in ('draw_us', 'rust_us', 'gu_wait_us', 'draw_calls') + BLOCKS})
        except (KeyError, ValueError):
            continue
    return {m: {'n': len(v), **{k: statistics.median(x[k] for x in v) for k in v[0]}} for m, v in groups.items()}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('files', nargs='+')
    ap.add_argument('--level', type=int)
    args = ap.parse_args(argv)
    rows = []
    for name in args.files:
        with open(name, newline='', encoding='utf8') as f:
            rows.extend(csv.DictReader(f))
    result = report(rows, args.level)
    if not result:
        print('Sin filas con MHz: usa un PRX con el CHS ampliado.', file=sys.stderr)
        return 1
    print('mhz     n  dibujo  previo  mundo  prim   HUD  resto panel  rust  gu_wait  llamadas')
    for mhz in sorted(result, reverse=True):
        r = result[mhz]
        print(f"{mhz:>3} {r['n']:>5} {r['draw_us']:>7.0f} {r['prof_prep_us']:>7.0f} {r['prof_world_us']:>6.0f} "
              f"{r['prof_prim_us']:>5.0f} {r['prof_hud_us']:>5.0f} {r['prof_tail_us']:>5.0f} {r['prof_panel_us']:>5.0f} "
              f"{r['rust_us']:>5.0f} {r['gu_wait_us']:>8.0f} {r['draw_calls']:>8.0f}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
