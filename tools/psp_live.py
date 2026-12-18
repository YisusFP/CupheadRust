"""Consola USB de desarrollo. Python 3 + PSPLink USB 3.2.1."""
import csv
import datetime
from pathlib import Path
import re
import select
import socket
import subprocess
import sys
import time
from contextlib import ExitStack

LEVELS = ['Verduras','Diablo','Goopy','Ranas','Cagney','Hilda','Bosque','Arbol']
FIELDS = 'seq reloj_us nivel sync cuadros intervalo_us max_us logica_us espera_ge_us io_us fallos_cache errores mhz ram_libre_kib vram_kib volatil_kib'.split()
GAME = 'ms0:/PSP/GAME/CupheadRustGU'
PORT = 17300


def command(*args):
    return b''.join(arg.encode('ascii')+b'\0' for arg in args)+b'\1'


def sample(line):
    parts = line.strip().split(',')
    if len(parts)!=17 or parts[0]!='CH1' or not all(re.fullmatch('[0-9]{1,10}',x) for x in parts[1:]):
        return
    values = list(map(int,parts[1:]))
    seq, _, level, sync, n, dt, worst, logic, ge, io, misses, errors, cpu, ram, vram, vol = values
    if not n or not dt:
        return
    name = LEVELS[level] if level<len(LEVELS) else str(level)
    if level==999:
        name='Menu'
    hz = n*1e6/dt
    msg = (f'{seq:5} {name:9} {"60" if sync else "FREE":4} {hz:6.1f} FPS  '
           f'{dt/n/1000:5.2f} ms  pico {worst/1000:6.2f}  '
           f'log {logic/n/1000:4.2f} GE {ge/n/1000:4.2f} IO {io/n/1000:4.2f}  '
           f'{cpu} MHz  RAM libre {ram}K VRAM {vram}K VOL {vol}K  '
           f'cache {misses} err {errors}')
    return values, msg


def monitor(stack, directory, port=PORT):
    channels = {}
    for i in [2,3,0]:
        sock = stack.enter_context(socket.create_connection(('127.0.0.1',port+i),5))
        channels[sock]=i
    shell=sock
    base=directory/datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f')
    log=stack.enter_context(base.with_suffix('.log').open('x',encoding='utf8',buffering=1))
    writer=csv.writer(stack.enter_context(base.with_suffix('.csv').open('x',newline='',buffering=1)))
    writer.writerow(FIELDS)
    print('Registro',base,flush=True)
    pending=b''
    reply=b''
    sent=False
    time.sleep(.4)
    shell.sendall(command('cd',GAME))
    last=time.monotonic()
    while True:
        ready=select.select(list(channels),[],[],1)[0]
        if time.monotonic()-last>10:
            print('Sin muestras recientes. Comprueba PSPLink y el cable USB.',flush=True)
            last=time.monotonic()
        for sock in ready:
            data=sock.recv(8192)
            if not data:
                raise ConnectionError('Canal USB cerrado')
            log.write(data.decode('utf8','replace'))
            if sock==shell:
                reply=(reply+data)[-16384:]
                if b'\xff\xfc' in reply:
                    raise RuntimeError('Error de PSPLink: '+repr(reply[-350:]))
                if not sent and GAME.lower().encode() in reply.lower() and b'\xff\xfd' in reply:
                    sent=True
                    print('Abriendo CupheadLive...',flush=True)
                    shell.sendall(command('ldstart',GAME+'/CupheadLive.prx'))
                    reply=b''
                plain=re.sub(rb'\xff.*?\xfe',b'',data,flags=re.S)
                if plain.strip():
                    print(re.sub(rb'[^\x20-\x7e\n]',b'',plain).decode(),flush=True)
            elif channels[sock]==3:
                print(repr(data),flush=True)
            else:
                lines=(pending+data).split(b'\n')
                pending=lines.pop()[-2048:]
                for raw in lines:
                    line=raw.decode('ascii','replace')
                    reading=sample(line)
                    if reading:
                        writer.writerow(reading[0])
                        print(reading[1],flush=True)
                        last=time.monotonic()
                    else:
                        print(repr(line),flush=True)


def main(root):
    logs=root/'registros'
    logs.mkdir(exist_ok=True)
    host=root/'host'
    host.mkdir(exist_ok=True)
    exe=root/'pspsh-windows/psplinkusb-windows/usbhostfs_pc.exe'
    print('Abre PSPLink en la PSP con el cable conectado. Ctrl+C para cerrar.',flush=True)
    with ExitStack() as stack:
        proc=stack.enter_context(subprocess.Popen([exe,'-b',str(PORT)],cwd=host,
            stdin=subprocess.PIPE,stdout=subprocess.DEVNULL,stderr=subprocess.PIPE))
        stack.callback(proc.terminate)
        for line in proc.stderr:
            if b'Connected to device' in line:
                return monitor(stack,logs)
            if b'waiting for device' not in line:
                print(repr(line),flush=True)
        raise RuntimeError('No arranco usbhostfs_pc. Cierra otras consolas PSPLink.')


if __name__=='__main__':
    try:
        main(Path(sys.argv[1]).resolve())
    except KeyboardInterrupt:
        pass
