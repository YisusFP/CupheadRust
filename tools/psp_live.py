"""Consola USB de desarrollo. Python 3 + PSPLink USB 3.2.1."""
import csv
import psp_pad
import psp_gamepad
import psp_latency
import psp_rec
import hashlib
import datetime
from pathlib import Path
import re
import select
import socket
import subprocess
import sys
import time
from contextlib import ExitStack

LEVELS = ['Verduras','Diablo','Goopy','Ranas','Cagney','Hilda','Bosque','Arbol','Mausoleo','Avion','Dados']
FIELDS = 'seq reloj_us nivel sync cuadros intervalo_us max_us logica_us espera_ge_us io_us fallos_cache errores mhz ram_libre_kib vram_kib volatil_kib'.split()
FIELDS += 'escena intento fase heap_usado_b heap_libre_arena_b huecos sistema_max_b wav_b wav_n texturas slots'.split()
SCENES = ('Titulo Libro Casa Tutorial Mapa Tienda Selector Opciones Pausa Intro '
          'Combate Muerte Tarjeta Victoria Fundido Resultados Carga Reintento Liberar Regreso '
          'CambioEscena Reanudar CargaFinal Fase Arranque Guardar').split()
GAME = 'ms0:/PSP/GAME/CupheadRustGU'
PORT = 17300
MODULE = 'host0:/CupheadLive.prx'


def publish(host, source):
    """Expose only the compiled PRX, never the repository or user directory."""
    payload = source.read_bytes()
    if len(payload)<52 or payload[:4]!=b'\x7fELF':
        raise ValueError(f'PRX invalido: {source}')
    temp=host/'CupheadLive.prx.new'
    target=host/'CupheadLive.prx'
    temp.write_bytes(payload)
    if temp.read_bytes()!=payload:
        raise IOError('Error al verificar la copia local')
    temp.replace(target)
    print('Compilacion PC SHA256',hashlib.sha256(payload).hexdigest()[:16],flush=True)


def command(*args):
    return b''.join(arg.encode('ascii')+b'\0' for arg in args)+b'\1'


SLOW_FIELDS = (
    'kind seq start_us frames elapsed_us max_us level phase sub underground mode ticks x y hp free_kb '
    'rust_us music_us music_read_us tex_read_us tex_copy_us gu_wait_us draw_us swap_us tex_bytes '
    'async_latency_us hits misses prefetched draw_calls errors overwritten texture longest_read_us '
    'attempt slot_waits slot_deferred music_worker_us music_underruns '
    'mhz prof_prep_us prof_world_us prof_hud_us prof_tail_us prof_prim_us prof_panel_us'
).split()
# Older builds stop at music_underruns; their rows are padded with zeros.
SLOW_LEGACY = SLOW_FIELDS.index('mhz')


WEAPON_FIELDS = ('intento mhz sync arma ticks disparando activos_suma activos_max spread_suma '
                 'spread_max armas_us pico_armas_us logica_us x y reloj_us muestras_spread escenario_us enemigos_us').split()


WEAPON_NAMES = ('Peashooter','Spread','Chaser','Lobber','Charge','Roundabout')


def weapon_status(row):
    run,mhz,sync,weapon,ticks,held,active,peak,red,red_peak,cost,worst,logic,x,y,_,*detail = row
    extra = ''
    if detail and detail[0]:
        n,ground,enemy = detail
        extra = f' · Spread {n} pruebas · suelo {ground/n:.1f} us · enemigos {enemy/n:.1f} us por bala'
    name = WEAPON_NAMES[weapon] if 0 <= weapon < len(WEAPON_NAMES) else str(weapon)
    return (f'Arbol #{run} · {mhz} MHz · {name} · gatillo {held}/{ticks} · '
            f'balas {active/ticks:.1f} (Spread {red/ticks:.1f}) · '
            f'armas {cost/ticks/1000:.2f} ms/tick · pico {worst/1000:.2f} ms · '
            f'logica {logic/ticks/1000:.2f} ms/tick · x={x} y={y}{extra}')


def weapon_sample(line):
    values = line.strip().split(',')
    if values[0] != 'CHW' or len(values) not in (17, len(WEAPON_FIELDS)+1):
        return None
    try:
        row = list(map(int,values[1:]))
    except ValueError:
        return None
    if not 0 < row[4] <= 30 or not 0 <= row[5] <= row[4] or row[8] > row[6]:
        return None
    if len(row)==19 and (min(row[16:]) < 0 or (row[16]==0 and any(row[17:]))):
        return None
    return row


def slow_sample(line):
    row=line.rstrip().split(',')
    if len(row) not in (SLOW_LEGACY,len(SLOW_FIELDS)) or row[0]!='CHS':
        return None
    row[0]='slow'
    row+=['0']*(len(SLOW_FIELDS)-len(row))
    try:
        v={k:int(x) for k,x in zip(SLOW_FIELDS,row) if k not in ('kind','texture')}
    except ValueError:
        return None
    level=v['level']
    name=LEVELS[level] if 0<=level<len(LEVELS) else str(level)
    texture=row[SLOW_FIELDS.index('texture')] or '-'
    msg=(f"  TIRON {name} intento {v['attempt']}  {v['max_us']/1000:.2f} ms  "
         f"CPU logica {v['rust_us']/1000:.2f}  GE {v['gu_wait_us']/1000:.2f}  "
         f"lectura {v['tex_read_us']/1000:.2f}  texturas {v['tex_copy_us']/1000:.2f} ms  "
         f"fallos {v['misses']}  pos ({v['x']},{v['y']})  {texture}")
    if v['mhz']:
        msg+=(f"\n    {v['mhz']} MHz dibujo {v['draw_us']/1000:.2f} ms: previo {v['prof_prep_us']/1000:.2f} "
              f"mundo {v['prof_world_us']/1000:.2f} (primitivas {v['prof_prim_us']/1000:.2f}) "
              f"HUD {v['prof_hud_us']/1000:.2f} resto {v['prof_tail_us']/1000:.2f} panel {v['prof_panel_us']/1000:.2f}")
    return row, msg if v['max_us']>=25000 or v['errors'] or v['music_underruns'] else None


def sample(line):
    parts = line.strip().split(',')
    if (parts[0],len(parts)) not in (('CH1',17),('CH2',len(FIELDS)+1)):
        return
    if not all(re.fullmatch('[0-9]{1,10}',x) for x in parts[1:]):
        return
    values = list(map(int,parts[1:]))
    seq, _, level, sync, n, dt, worst, logic, ge, io, misses, errors, cpu, ram, vram, vol = values[:16]
    extra = ''
    if len(values)>16:
        scene, attempt, phase, heap, free, holes, largest, wav, clips, textures, slots = values[16:]
        if scene>=len(SCENES):
            return
        extra = (f' {SCENES[scene]} #{attempt} fase {phase} heap {heap/1024:.1f}K '
                 f'WAV {clips} slots {slots} tex {textures}')
        if not n and scene in (16,17,18,19,20,21,22,24,25):
            return values, f'{seq:5} {dt/1000:.2f} ms'+extra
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
           f'cache {misses} err {errors}')+extra
    return values, msg


class Audit:
    def __init__(self):
        self.releases = {}
        self.seq = 0

    def observe(self, values):
        warnings = []
        if self.seq and values[0]!=self.seq+1:
            warnings.append('Secuencia interrumpida')
        self.seq=values[0]
        if len(values)!=len(FIELDS) or values[16]!=18:
            return warnings
        if values[15] or values[26]:
            warnings.append('Revisar memoria volatil o slots tras liberar')
        history=self.releases.setdefault(values[2], [])
        history.append((values[19],values[23],values[24],values[13]))
        del history[:-4]
        if len(history)==4:
            for name,series in zip(('heap','bytes WAV','clips','RAM libre'),zip(*history)):
                sign=-1 if name=='RAM libre' else 1
                if all(sign*(b-a)>0 for a,b in zip(series,series[1:])):
                    warnings.append(f'Revisar {name} tras 4 salidas: {series}')
        return warnings


def save_shot(base,tag,clock,elapsed,tick_info=None):
    from PIL import Image
    folder=base.parent/'capturas'
    folder.mkdir(parents=True,exist_ok=True)
    raw=base.parent.parent/'host'/f'shot_{tag}.raw'
    data=raw.read_bytes()
    if len(data)!=480*272*2:
        raise ValueError('Captura incompleta')
    # PSP 5650 stores red in the least significant five bits.
    image=Image.frombytes('RGB',(480,272),data,'raw','RGB;16')
    path=folder/f'{base.name}-{clock}-{tag}.png'
    if tick_info:
        attempt,tick,checksum=tick_info
        run=folder/'ticks'/f'{base.name}-{checksum}-a{attempt}'
        run.mkdir(parents=True,exist_ok=True)
        path=run/f'{int(tick):05}.png'
    image.save(path)
    with (folder/(base.name+'.csv')).open('a',newline='') as f:
        w=csv.writer(f)
        if not f.tell():
            w.writerow(['start_us','capture_us','png'])
        w.writerow([clock,elapsed,path.relative_to(folder).as_posix()])
    raw.unlink()
    return path


def archive_take(base):
    host=base.parent.parent/'host'
    part=host/'live_take.part'
    payload=part.read_bytes()
    if not 30<=len(payload)<=21628 or payload[:4]!=b'CLR1':
        raise ValueError('Formato de toma incorrecto')
    folder=base.parent/'tomas'
    folder.mkdir(exist_ok=True)
    path=folder/(base.name+'-'+str(time.time_ns())+'.bin')
    path.write_bytes(payload)
    part.replace(host/'live_take.bin')
    return path


def monitor(stack, directory, port=PORT):
    channels = {}
    for i in [2,3,0]:
        sock = stack.enter_context(socket.create_connection(('127.0.0.1',port+i),5))
        channels[sock]=i
    shell=sock
    pad_socket=next(s for s,i in channels.items() if i==2)
    pad_ready=False
    base=directory/datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f')
    log=stack.enter_context(base.with_suffix('.log').open('x',encoding='utf8',buffering=1))
    writer=csv.writer(stack.enter_context(base.with_suffix('.csv').open('x',newline='',buffering=1)))
    weapon_writer=None
    slow_writer=None
    audit = Audit()
    width = 0
    print('Registro',base,flush=True)
    pending=b''
    reply=b''
    sent=False
    time.sleep(.4)
    print('Esperando directorio del juego en PSPLink...',flush=True)
    shell.sendall(command('cd',GAME))
    retries=0
    retry_at=time.monotonic()+3
    last=time.monotonic()
    latency_dir=directory/'latencia'
    latency_dir.mkdir(exist_ok=True)
    stream=stack.enter_context((latency_dir/(base.name+'.csv')).open('x',newline='',buffering=1))
    latency=psp_latency.Recorder(stream)
    stack.callback(latency.close)
    controller=psp_gamepad.Controller()
    bridge=psp_gamepad.Bridge()
    shared=psp_gamepad.channel()
    if hasattr(shared,'close'):
        stack.callback(shared.close)
    next_check=0
    manual_until=0
    while True:
        active=pad_ready and psp_gamepad.enabled(shared)
        ready=select.select(list(channels),[],[],.005 if active else .05 if pad_ready else 1)[0]
        if pad_ready:
            now=time.monotonic()
            latency.expire(time.perf_counter_ns())
            if now>=next_check and not (bridge.pending and now-bridge.sent<.1):
                next_check=now+.025
                request=psp_pad.take(directory)
                if request:
                    pad_socket.sendall(request)
                    manual_until=now+.04
                    if int(request[8:12],16) or request[12:16]==b'0000':
                        manual_until=now+int(request[12:16],16)/1000+.02
                        bridge=psp_gamepad.Bridge()
            if now>=manual_until:
                packet=bridge.poll(controller.read() if active else None,now)
                if packet:
                    latency.send(pad_socket,packet)
        if not sent and not ready and retries<3 and time.monotonic()>=retry_at:
            retries+=1
            retry_at=time.monotonic()+3
            print(f'PSPLink sin confirmar directorio. Reintento {retries}/3.',flush=True)
            shell.sendall(command('cd',GAME))
        if time.monotonic()-last>10:
            print('Sin muestras recientes. Comprueba PSPLink y el cable USB.',flush=True)
            last=time.monotonic()
        for sock in ready:
            data=sock.recv(8192)
            received_ns=time.perf_counter_ns()
            if not data:
                print('Canal USB cerrado.',flush=True)
                return
            log.write(data.decode('utf8','replace'))
            if sock==shell:
                # PSPLink prompts have no newline. Preserve them even if loading hangs.
                log.flush()
                reply=(reply+data)[-16384:]
                if b'\xff\xfc' in reply or b'Failed to Load/Start' in reply:
                    raise RuntimeError('Error de PSPLink: '+repr(reply[-350:]))
                if not sent and GAME.lower().encode() in reply.lower() and b'\xff\xfd' in reply:
                    sent=True
                    print('Abriendo CupheadLive desde el PC...',flush=True)
                    shell.sendall(command('ldstart',MODULE))
                    log.write('\n[PC] ldstart enviado\n')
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
                    if sent and line.strip()=='CH_EXIT':
                        print('Juego cerrado. Solicitando salida al menu de PSP...',flush=True)
                        shell.sendall(command('exit'))
                        time.sleep(2)
                        return
                    if line.startswith('CHW,'):
                        weapon_row=weapon_sample(line)
                        if weapon_row:
                            if weapon_writer is None:
                                folder=directory/'armas'
                                folder.mkdir(exist_ok=True)
                                path=folder/base.with_suffix('.csv').name
                                weapon_writer=csv.writer(stack.enter_context(path.open('x',newline='',buffering=1)))
                                weapon_writer.writerow(WEAPON_FIELDS)
                                print('Armas',path,flush=True)
                            weapon_writer.writerow(weapon_row + [None]*(len(WEAPON_FIELDS)-len(weapon_row)))
                            print(weapon_status(weapon_row),flush=True)
                            last=time.monotonic()
                        continue
                    detail=slow_sample(line) if line.startswith('CHS,') else None
                    if detail:
                        if slow_writer is None:
                            folder=directory/'detalle'
                            folder.mkdir(exist_ok=True)
                            path=folder/base.with_suffix('.csv').name
                            slow_writer=csv.writer(stack.enter_context(path.open('x',newline='',buffering=1)))
                            slow_writer.writerow(SLOW_FIELDS)
                            print('Cuadros lentos',path,flush=True)
                        slow_writer.writerow(detail[0])
                        if detail[1]:
                            print(detail[1],flush=True)
                        last=time.monotonic()
                        continue
                    rec=re.fullmatch(r'CHREC,([0-9A-F]{4}),(START|STOP|ERROR),(\d+),(\d+)(?:,(\d+))?',line.strip())
                    if rec:
                        tag,ev,a,b,elapsed=rec.groups()
                        if ev=='START':
                            print(f'Grabación iniciada {tag} (cada {a} cuadro/s)',flush=True)
                        else:
                            frames,total=int(a),int(b)
                            print(f'Grabación {ev} {tag}: {frames} cuadros, {total/1024/1024:.2f} MB',flush=True)
                            raw=base.parent.parent/'host'/f'rec_{tag}.crec'
                            if frames>0 and raw.is_file():
                                out_dir=base.parent/'videos'
                                out_mp4=out_dir/f'{base.name}-{tag}{"_parcial" if ev!="STOP" else ""}.mp4'
                                def encode(src=raw,dst=out_mp4):
                                    try:
                                        res=psp_rec.convert(src,dst)
                                        if res['mp4']:
                                            tag_mode='debug 1:1' if res['every']==1 else f'clip 1/{res["every"]}'
                                            print(f"Video listo ({tag_mode}): {res['mp4']} ({res['frames']} cuadros -> {res['written']} frames MP4)",flush=True)
                                        else:
                                            print(f"Sin ffmpeg: se conservó {src} y {res['csv']}",flush=True)
                                    except (OSError,ValueError,RuntimeError) as exc:
                                        print('Error al convertir video:',exc,flush=True)
                                threading.Thread(target=encode,daemon=True).start()
                        continue
                    shot=re.fullmatch(r'CHSHOT,([0-9A-F]{4}),OK,(\d+),(\d+)',line.strip())
                    tickshot=re.fullmatch(r'CHTICK,([0-9A-F]{4}),OK,(\d+),(\d+),(\d+),(\d+),([0-9A-F]{8})',line.strip())
                    if shot or tickshot:
                        tag,clock,elapsed,*info=(tickshot or shot).groups()
                        try:
                            path=save_shot(base,tag,clock,elapsed,info)
                            print(f'Captura {path} ({int(elapsed)/1000:.1f} ms)',flush=True)
                        except (OSError,ValueError,ImportError) as exc:
                            print('Error de captura:',exc,flush=True)
                        continue
                    if line.startswith('CHT,'):
                        print(line.strip(),flush=True)
                        if line.startswith('CHT,SAVED,'):
                            try:
                                print('Toma guardada',archive_take(base),flush=True)
                            except (OSError,ValueError) as e:
                                print('No se pudo publicar la toma:',e,flush=True)
                        continue
                    if line.strip()=='CHPAD,READY':
                        psp_pad.take(directory)  # discard commands predating this session
                        pad_ready=True
                        pad_socket.sendall(psp_pad.packet(0,'ping'))
                        continue
                    if re.fullmatch(r'CHPAD,[0-9A-F]{4},(?:OK|EXPIRED),[0-9A-F]{4},\d+,[0-9A-F]+(?:,\d+){0,6}',line.strip()):
                        fields=line.strip().split(',')
                        if int(fields[1],16)>=0x8000:
                            if len(fields) in (6,12) and latency.ack(fields,received_ns):
                                bridge.pending=False
                            continue
                        print(line.strip(),flush=True)
                        try:
                            (directory/'pad.ack').write_text(line.strip(),encoding='ascii')
                        except OSError as e:
                            print('Error al guardar confirmacion',e)
                        continue
                    reading=sample(line)
                    if reading:
                        if not width:
                            width=len(reading[0])
                            writer.writerow(FIELDS[:width])
                        if len(reading[0])!=width:
                            raise RuntimeError('Cambio de protocolo durante la sesion')
                        writer.writerow(reading[0])
                        print(reading[1],flush=True)
                        for warning in audit.observe(reading[0]):
                            print(warning,flush=True)
                            log.write('AUDIT '+warning+'\n')
                        last=time.monotonic()
                    else:
                        print(repr(line),flush=True)


def main(root):
    logs=root/'registros'
    logs.mkdir(exist_ok=True)
    host=root/'host'
    host.mkdir(exist_ok=True)
    publish(host, Path(__file__).resolve().parents[1]/'platforms/psp/CupheadLive.prx')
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
