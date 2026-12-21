"""Replay archived CLR1 takes from the first row of PSP practice mode."""
import argparse
from pathlib import Path
import struct
import time
from panel.panel_core import check_take
from psp_pad import send


def run(root, files, cursor):
    logs = root/'registros'
    host = root/'host'/'live_take.bin'
    session = max(logs.glob('*.log'), key=lambda p: p.stat().st_mtime)
    saved = host.read_bytes() if host.exists() else None
    current = saved
    takes = []
    for path in files:
        data = path.read_bytes()
        check_take(data)
        _, choice, seed, _, ticks, _, _ = struct.unpack_from('<7I', data)
        if choice >= 8:
            raise ValueError(path)
        takes.append((choice, seed, ticks, data))

    def lines():
        text = session.read_text(errors='replace')
        if 'CH_EXIT' in text or time.time()-session.stat().st_mtime > 12:
            raise RuntimeError('Sesion detenida')
        return text.splitlines()

    def scene():
        return int(next(l for l in reversed(lines()) if l.startswith('CH2,')).split(',')[17])

    def pulse(key):
        ack = send(logs, key)
        if ',OK,' not in ack:
            raise RuntimeError(ack)
        time.sleep(.25)

    def store(data):
        tmp = host.with_suffix('.practice.tmp')
        tmp.write_bytes(data)
        tmp.replace(host)

    try:
        for choice, seed, ticks, data in takes:
            if scene() != 6:
                raise RuntimeError('Se esperaba el selector')
            if (host.read_bytes() if host.exists() else None) != current:
                raise RuntimeError('Otra toma activa')
            store(data)
            current = data
            for _ in range((choice-cursor)%8):
                pulse('down')
            cursor = choice
            pulse('x')
            start = len(lines())
            pulse('play')
            if not any(l.startswith('CHT,ARM_PLAY,') for l in lines()[start:]):
                raise RuntimeError('No se confirmo PLAY')
            pulse('x')
            print('Inicio', choice, seed, ticks, flush=True)
            deadline = time.monotonic()+ticks/60+40
            playing = False
            while time.monotonic()<deadline:
                time.sleep(.5)
                result = None
                for line in lines()[start:]:
                    if not line.startswith('CHT,'):
                        continue
                    _, event, idx, rng, count, checksum = line.split(',')
                    if event == 'ARM_PLAY':
                        continue
                    if int(idx)!=choice or int(rng)!=seed:
                        raise RuntimeError(line)
                    if event == 'PLAY':
                        playing = True
                    elif playing and event in ('MATCH','DIVERGED','INTERRUPTED'):
                        result = line
                    else:
                        raise RuntimeError(line)
                if result:
                    print(result, flush=True)
                    break
                if not playing and time.monotonic()>deadline-ticks/60-23:
                    raise RuntimeError('Sin inicio confirmado')
            else:
                raise TimeoutError('Sin final confirmado')
            # Wait out the blocking death card / score screen load.
            time.sleep(1.2)
            for _ in range(36):
                state = scene()
                if state == 6:
                    break
                if state in (10,12,15):
                    time.sleep(.45)
                    if scene() == state:
                        pulse('select')
                        break
                time.sleep(.4)
            for _ in range(24):
                time.sleep(.5)
                if scene()==6:
                    break
            else:
                raise RuntimeError('Revisa la pantalla antes de continuar')
    finally:
        if host.exists() and current != saved and host.read_bytes()==current:
            if saved is None:
                host.unlink()
            else:
                store(saved)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('files', nargs='+', type=Path)
    parser.add_argument('--cursor', type=int, choices=range(8), default=0)
    args = parser.parse_args()
    run(args.root, args.files, args.cursor)
