"""Send one bounded gamepad pulse to the current local CupheadLive monitor."""
from pathlib import Path
import re
import secrets
import sys
import time

BUTTONS=dict(select=1,start=8,up=16,right=32,down=64,left=128,l=256,r=512,
             triangle=4096,circle=8192,x=16384,square=32768)


def packet(tag,keys,duration=100):
    mask=0
    actions=('release','ping','record','play','stop','shot')
    if keys in actions:
        duration=actions.index(keys)
    else:
        for key in keys.lower().split('+'):
            if key not in BUTTONS:
                raise ValueError('Botones: '+' '.join(BUTTONS))
            mask|=BUTTONS[key]
        if not 30<=duration<=1000 or mask&80==80 or mask&160==160:
            raise ValueError('Usa 30..1000 ms y direcciones compatibles')
    return f'PAD1{tag:04X}{mask:04X}{duration:04X}\n'.encode('ascii')


def take(directory):
    path=directory/'pad.req'
    try:
        with path.open('rb') as f:
            data=f.read(18)
            age=time.time()-path.stat().st_mtime
        path.unlink()
    except OSError:
        return None
    if 0<=age<1 and re.fullmatch(rb'PAD1[0-9A-F]{12}\n',data):
        return data


def send(directory,keys,ms=100):
    tag=secrets.randbelow(65535)+1
    data=packet(tag,keys,ms)
    (directory/'pad.ack').unlink(missing_ok=True)
    tmp=directory/f'pad-{tag}.tmp'
    tmp.write_bytes(data)
    tmp.replace(directory/'pad.req')
    deadline=time.monotonic()+2
    while time.monotonic()<deadline:
        try:
            line=(directory/'pad.ack').read_text(encoding='ascii').strip()
            if line.startswith(f'CHPAD,{tag:04X},'):
                return line
        except OSError:
            pass
        time.sleep(.025)
    raise TimeoutError('Sin confirmacion de CupheadLive. Comprueba el monitor y PSPLink.')


if __name__=='__main__':
    if len(sys.argv) not in (3,4):
        sys.exit('psp_pad.py DIRECTORIO_CONSOLA ping|release|record|play|stop|shot|right+x [ms]')
    try:
        print(send(Path(sys.argv[1])/'registros',sys.argv[2],int(sys.argv[3]) if len(sys.argv)==4 else 100))
    except (OSError,ValueError) as e:
        sys.exit(str(e))
