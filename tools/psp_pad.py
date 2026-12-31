"""Send one bounded gamepad pulse to the current local CupheadLive monitor."""
from pathlib import Path
import re
import secrets
import struct
import sys
import time

BUTTONS=dict(select=1,start=8,up=16,right=32,down=64,left=128,l=256,r=512,
             triangle=4096,circle=8192,x=16384,square=32768)


MHZ_PROFILES={
    '333':0,'auto':1,'266':2,'222':3,'166':4,'133':5,
    '100':6,'80':7,'66':8,'60':9,'50':10,'40':11,'30':12,'25':13,'20':14,
}


def packet(tag,keys,duration=100):
    mask=0
    actions=('release','ping','record','play','stop','shot','shots','steam',
             'rec','rec_debug','rec_light','rec_stop','play_bench','query')
    if keys in actions:
        duration=actions.index(keys)
    elif keys.startswith('mhz:'):
        val=keys.split(':',1)[1].lower()
        if val not in MHZ_PROFILES:
            raise ValueError('MHz validos: '+' '.join(MHZ_PROFILES))
        duration=0x1000|MHZ_PROFILES[val]
    elif keys.startswith('sync:'):
        val=int(keys.split(':',1)[1])
        if val not in (0,1):
            raise ValueError('Usa sync:0 o sync:1')
        duration=0x2000|val
    elif keys.startswith('launch:'):
        val=keys.split(':',1)[1].lower()
        choice=31 if val=='exit' else int(val)
        if not 0<=choice<32:
            raise ValueError('Choice fuera de rango (0..31 o exit)')
        duration=0x3000|choice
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


def prepare_plan(host,ticks):
    payload=(host/'live_take.bin').read_bytes()
    if len(payload)<28 or payload[:4]!=b'CLR1':
        raise ValueError('Toma incorrecta')
    _,_,_,_,count,_,checksum=struct.unpack_from('<7I',payload)
    if len(payload)!=28+2*count or not 1<=len(ticks)<=32 or ticks!=sorted(set(ticks)) or not 1<=ticks[0]<=ticks[-1]<=count:
        raise ValueError('Usa 1 a 32 ticks distintos en orden ascendente dentro de la toma')
    tmp=host/'tickplan.tmp'
    tmp.write_bytes(struct.pack('<34I',checksum,len(ticks),*ticks,*([0]*(32-len(ticks)))))
    tmp.replace(host/'tickplan.bin')


def send(directory,keys,ms=100):
    tag=secrets.randbelow(32767)+1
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
        sys.exit('psp_pad.py DIRECTORIO_CONSOLA ping|release|record|play|stop|steam|shot|rec|rec_debug|rec_light|rec_stop|right+x [ms]')
    try:
        root=Path(sys.argv[1])
        if sys.argv[2]=='shots':
            if len(sys.argv)!=4:
                raise ValueError('Ejemplo: shots 60,120,300')
            prepare_plan(root/'host',[int(x) for x in sys.argv[3].split(',')])
            print(send(root/'registros','shots'))
        else:
            print(send(root/'registros',sys.argv[2],int(sys.argv[3]) if len(sys.argv)==4 else 100))
    except (OSError,ValueError) as e:
        sys.exit(str(e))
