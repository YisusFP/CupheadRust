"""Run from practice row 0 with the Live GE test PRX. Example:
python tools/psp_devil_ge.py ../../ConsolaPSP ../../ConsolaPSP/audit-8-l7nn8eb6/5.bin
"""
import argparse
from pathlib import Path
import struct
from psp_practice import check_take, run


def benchmark(root, take, modes, cursor):
    data = take.read_bytes()
    check_take(data)
    if struct.unpack_from('<I', data, 4)[0] != 5:
        raise ValueError('Se requiere una toma del Diablo')
    if not modes or set(modes) - set('01234567'):
        raise ValueError('Perfiles válidos: 0 a 7')
    config = root / 'host' / 'devil_ge.txt'
    session = max((root / 'registros').glob('*.log'), key=lambda p: p.stat().st_mtime)
    for mode in modes:
        if take.read_bytes() != data:
            raise RuntimeError('Cambió la grabación')
        offset = session.stat().st_size
        payload = mode.encode('ascii')
        with config.open('xb') as f:
            f.write(payload)
        try:
            print('DEVGE', mode, flush=True)
            run(root, [take], cursor)
            cursor = 5
        finally:
            if config.exists() and config.read_bytes() == payload:
                config.unlink()
        with session.open('rb') as f:
            f.seek(offset)
            lines = f.read().decode(errors='replace').splitlines()
        expected = f'DEVGE profile={mode} bg={int(mode not in "14")} hd={int(mode != "4")} props={int(mode != "4")}'
        if expected not in lines or not any(s.startswith('CHT,MATCH,5,') for s in lines):
            raise RuntimeError('Revisar perfil, bancos y firma antes de seguir')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('take', type=Path)
    parser.add_argument('--modes', default='014230', help='0 HD, 1 fondo base, 4 sin extras, 2/3 HD 32/16 px, 5/6/7 HD 128/256/512 px')
    parser.add_argument('--cursor', type=int, choices=range(8), default=0)
    args = parser.parse_args()
    benchmark(args.root, args.take, args.modes, args.cursor)
