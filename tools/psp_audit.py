"""Resumen sin mezclar juego, pausas y operaciones sin cuadros."""
import csv
from collections import defaultdict
from pathlib import Path
import sys

from psp_live import Audit, FIELDS, LEVELS, SCENES, sample


def report(path):
    groups = defaultdict(list)
    audit = Audit()
    bad = 0
    releases = []
    with path.open(encoding='utf8') as stream:
        reader = csv.reader(stream)
        header = next(reader, [])
        if header != FIELDS:
            raise ValueError('Se necesita CSV CH2 con escenas y heap')
        for line in reader:
            reading = sample('CH2,'+','.join(line))
            if not reading:
                bad += 1
                continue
            v = reading[0]
            for msg in audit.observe(v):
                print(v[0], msg)
            name = LEVELS[v[2]] if v[2]<len(LEVELS) else 'Menu'
            scene = SCENES[v[16]]
            if scene == 'Liberar':
                releases.append((name,v))
            groups[name,scene,v[12] if v[4] else 0,v[3] if v[4] else 0].append(v)
    print('Escena, muestras, promedio ponderado y peor cuadro. Eventos sin cuadros en ms.')
    for (name,scene,cpu,sync),rows in sorted(groups.items()):
        n = sum(r[4] for r in rows)
        dt = sum(r[5] for r in rows)
        if n:
            line = (f'{cpu}MHz {"SYNC" if sync else "FREE"} {1e6*n/dt:.2f} FPS '
                    f'pico {max(r[6] for r in rows)/1000:.2f} ms')
        else:
            line = f'media {dt/len(rows)/1000:.2f} ms max {max(r[5] for r in rows)/1000:.2f} ms'
        print(f'{name:10} {scene:14} {len(rows):4} {line}')
    print('Tras liberar: nivel intento heap_B WAV_B clips RAM_KiB max_sistema_B volatil_KiB slots texturas')
    for name,v in releases:
        print(name,*(v[i] for i in (17,19,23,24,13,22,15,26,25)))
    print('Filas incompletas o invalidas:',bad)


if __name__=='__main__':
    report(Path(sys.argv[1]))
