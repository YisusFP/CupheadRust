"""GoldenMasterMod Steam -> CupheadLive, Root Pack normal, 60 Hz."""
import argparse
import csv
import struct
from pathlib import Path

PROFILE = 0x53540001
BUTTONS = ('jump_pressed','jump_held','dash_pressed','dash_held','ex_pressed','lock_held','shoot_held')
WEAPONS = ('level_weapon_spreadshot','level_weapon_bouncer')


def read(path):
    meta, lines = {}, []
    with path.open(encoding='utf-8-sig') as f:
        for line in f:
            if line.startswith('#'):
                key, _, value = line[1:].strip().partition('=')
                meta[key] = value
            else:
                lines.append(line)
    return meta, list(csv.DictReader(lines))


def convert(path):
    m, rows = read(path)
    for k, v in dict(source='steam', level='veggies', mode='Normal', charm='charm_smoke_dash',
                     weapon=WEAPONS[0], weapon2=WEAPONS[1], start_hp='3', super_meter='0').items():
        if m.get(k) != v:
            raise ValueError(f'Perfil incompatible: {k} debe ser {v}')
    if not 0 < len(rows) <= 3072:
        raise ValueError('Duración inválida')
    _, events = read(path.with_name(path.stem+'_shots.csv'))
    swaps = set()
    for e in events:
        if e['kind'] == 'W':
            i = int(e['frame'])
            if not 0 <= i < len(rows) or i in swaps or e['value'] != WEAPONS[(len(swaps)+1)%2]:
                raise ValueError(f'Cambio de arma ambiguo en {i}')
            swaps.add(i)
    keys = []
    for i, r in enumerate(rows):
        x, y = int(r['move_x']), int(r['move_y'])
        if (int(r['frame']) != i or not abs(float(r['dt'])-1/60) < 1e-7 or r['paused'] != '0'
                or max(abs(x),abs(y)) > 1 or any(r[b] not in ('0','1') for b in BUTTONS)):
            raise ValueError(f'Entrada incompatible en {i}')
        k = (x+1) | ((y+1)<<2) | ((i in swaps)<<11)
        keys.append(k | sum(int(r[b]) << j for j,b in enumerate(BUTTONS,4)))
    header = (0x31524c43,0,int(m['seed'],0),PROFILE,len(rows),0)
    h = 2166136261
    for v in (*header,*keys):
        h = (h ^ v)*16777619 & 0xffffffff
    return struct.pack(f'<7I{len(keys)}H',*header,h,*keys), rows


def compare(path, data, rows):
    raw = path.read_bytes()
    if raw[:28] != data[:28] or not 0 < len(raw)-28 <= len(rows)*16 or (len(raw)-28)%16:
        raise ValueError('Muestras incompletas o de otra toma')
    samples = list(struct.iter_unpack('<ffif',raw[28:]))
    # Steam stores total remaining health. Live stores only the active vegetable.
    remaining = [475,400]
    previous = 360
    for i,(x,y,hp,active) in enumerate(samples):
        if active > previous:
            if not remaining or active != remaining.pop():
                raise ValueError(f'Transición inesperada en {i}')
        previous = active
        samples[i] = x,y,hp,max(0,active)+sum(remaining)
    print(f'Ticks reproducidos {len(samples)}/{len(rows)}')
    for j,field in enumerate(('x','y','hp','boss_hp')):
        diffs = [(i,float(r[field]),s[j]) for i,(r,s) in enumerate(zip(rows,samples))
                 if abs(float(r[field])-s[j]) > .05]
        print(field, len(diffs), 'diferencias. Primera (frame, Steam, Live)', next(iter(diffs),None))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('csv',type=Path)
    parser.add_argument('host',type=Path)
    parser.add_argument('--compare',type=Path)
    args = parser.parse_args()
    data, rows = convert(args.csv)
    print(f'{len(rows)} ticks, {len(rows)/60:.3f} s, {len(data)} B, checksum {struct.unpack_from("<I",data,24)[0]:08X}')
    print('Semilla de referencia del mod. No reproduce el estado aleatorio de Unity.')
    if args.compare:
        compare(args.compare,data,rows)
    else:
        temp = args.host/'steam_take.tmp'
        temp.write_bytes(data)
        temp.replace(args.host/'steam_take.bin')
