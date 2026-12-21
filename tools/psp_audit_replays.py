"""Compare CH2/CHS sessions. Usage: python tools/psp_audit_replays.py A.log B.log"""
import csv
from pathlib import Path
import sys

NAMES = ('Verduras', 'Goopy', 'Ranas', 'Cagney', 'Hilda', 'Diablo', 'Bosque', 'Arbol')
LEVELS = (0, 2, 3, 4, 5, 1, 6, 7)


def read(path):
    # Associate PLAY with the next actual combat attempt, not the nth MATCH.
    active = attempt = None
    samples, slow, results = {}, {}, {}
    for line in path.read_text(errors='replace').splitlines():
        row = line.strip().split(',')
        if row[0] == 'CHT':
            event = row[1]
            if event == 'PLAY':
                active = tuple(row[2:4])
                attempt = None
            elif event in ('MATCH', 'INTERRUPTED', 'DIVERGED') and active:
                if attempt is None or active != tuple(row[2:4]) or attempt in results:
                    raise ValueError(line)
                results[attempt] = (event, *row[2:6])
                active = None
        elif row[0] == 'CH2' and row[17] in ('10', '23'):
            samples.setdefault(row[18], []).append(row)
            if not active:
                continue
            if attempt is None:
                attempt = row[18]
            if row[18] != attempt or int(row[3]) != LEVELS[int(active[0])]:
                raise ValueError(line)
        elif row[0] == 'CHS':
            slow.setdefault(row[34], []).append(row)
    for a, (event, choice, seed, ticks, signature) in results.items():
        rows = samples[a]
        profile = {(r[13], r[4]) for r in rows}
        if len(profile) != 1:
            continue
        mhz, sync = profile.pop()
        windows = [(int(r[2])-int(r[6]), int(r[2])) for r in rows]
        events = [r for r in slow.get(a, []) if any(
            lo <= int(r[2])+int(r[5])/2 < hi for lo, hi in windows)]
        def total(i):
            return sum(int(r[i]) for r in rows)
        seconds = total(6)/1e6
        yield dict(session=path.stem, attempt=a, name=NAMES[int(choice)], status=event,
                   seed=seed, ticks=ticks, signature=signature, mhz=mhz, sync=sync,
                   seconds=round(seconds, 2), fps=round(total(5)/seconds, 2),
                   peak_ms=round(max(int(r[7]) for r in rows)/1000, 2),
                   over33=sum(int(r[5]) > 33333 for r in events),
                   over50=sum(int(r[5]) > 50000 for r in events),
                   lost=sum(int(r[31]) for r in slow.get(a, [])), errors=total(12))


if __name__ == '__main__':
    writer = None
    for arg in sys.argv[1:]:
        for record in read(Path(arg)):
            if writer is None:
                writer = csv.DictWriter(sys.stdout, fieldnames=record, lineterminator='\n')
                writer.writeheader()
            writer.writerow(record)
