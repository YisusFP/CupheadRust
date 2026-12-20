"""Lógica del panel sin interfaz: rutas, comandos, lectura de sesiones y validación de tomas."""
import csv
import datetime
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import threading
import time

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parent
ROOT = TOOLS.parent
BASE = ROOT.parents[1]
HUB = BASE/'Herramientas'
PC = BASE/'ConsolaPSP'
LOG = PC/'registros'
HOST = PC/'host'
TICKS = LOG/'capturas/ticks'
STATE = PC/'panel_estado.json'
TRACE = ROOT/'core/src/tests/traces/trace_veggies_20261212_225815.csv'
PY = Path(sys.executable).with_name('python.exe')
DEMO = LOG/'20261218-124234-223437-steam.bin'
NO_WINDOW = getattr(subprocess,'CREATE_NO_WINDOW',0)
sys.path.insert(0,str(TOOLS))
import psp_live
import psp_pad
import psp_gamepad
import psp_latency

# Una sola tarea a la vez. cancel() mata el proceso en curso y las órdenes siguientes de la tarea.
CANCEL = threading.Event()
RUNNING = {'proc':None}


def stamp():
    return datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f')


def newest():
    return max(LOG.glob('20*.csv'),key=lambda p:p.stat().st_mtime,default=None)


def monitor_open():
    """True/False si usbhostfs_pc.exe corre; None si no se puede saber (otro sistema, sin permiso)."""
    try:
        out = subprocess.check_output(['tasklist','/FI','IMAGENAME eq usbhostfs_pc.exe','/NH'],
                                      creationflags=NO_WINDOW,timeout=5)
    except (OSError,subprocess.SubprocessError):
        return None
    return 'usbhostfs_pc.exe' in out.decode(errors='replace').lower()


def command(args,emit):
    if CANCEL.is_set():
        raise RuntimeError('Tarea cancelada.')
    env = dict(os.environ,PYTHONIOENCODING='utf-8',PYTHONUNBUFFERED='1')
    with subprocess.Popen(list(map(str,args)),cwd=ROOT,env=env,stdout=subprocess.PIPE,
                          stderr=subprocess.STDOUT,creationflags=NO_WINDOW) as proc:
        RUNNING['proc'] = proc
        try:
            for line in proc.stdout:
                try:
                    msg = line.decode()
                except UnicodeError:
                    msg = line.decode('cp850',errors='replace')
                emit(msg.rstrip())
        finally:
            RUNNING['proc'] = None
    if CANCEL.is_set():
        raise RuntimeError('Tarea cancelada.')
    if proc.returncode:
        raise RuntimeError(f'La tarea terminó con código {proc.returncode}. Revisa las líneas anteriores.')


def cancel():
    """Pide parar la tarea actual. En Windows taskkill /T cierra también cargo, make y compañía."""
    CANCEL.set()
    proc = RUNNING['proc']
    if proc and proc.poll() is None:
        try:
            subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],creationflags=NO_WINDOW,
                           capture_output=True,timeout=10)
        except (OSError,subprocess.SubprocessError):
            proc.kill()


def script(name,*args):
    return [PY,TOOLS/name,*args]


def session(path):
    if not path:
        raise ValueError('Todavía no hay sesiones. Abre el monitor y PSPLink.')
    groups = {}
    with path.open(encoding='utf-8-sig') as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != psp_live.FIELDS:
            raise ValueError('Elige el CSV principal CH2 de registros, fuera de detalle.')
        for row in reader:
            try:
                v = [int(row[k]) for k in reader.fieldnames]
            except (ValueError,TypeError):
                continue
            if v[16]==10 and v[4] and v[5]:
                groups.setdefault((v[17],v[2],v[12],v[3]),[]).append(v)
    yield path.name+'   ·   Solo combate'
    for (attempt,level,mhz,sync),rows in groups.items():
        sec = sum(r[5] for r in rows)/1e6
        fps = sum(r[4] for r in rows)/sec
        name = psp_live.LEVELS[level] if 0<=level<len(psp_live.LEVELS) else str(level)
        yield (f'#{attempt} {name}  {mhz} MHz  {"SYNC" if sync else "FREE"}  {sec:.1f} s\n'
               f'{fps:.1f} FPS  |  peor cuadro {max(r[6] for r in rows)/1000:.2f} ms  |  '
               f'RAM libre mínima {min(r[13] for r in rows)} KiB  |  VRAM reportada {rows[-1][14]} KiB')
    if not groups:
        yield 'Esta sesión no contiene ventanas de combate.'
    details = path.parent/'detalle'/path.name
    if details.exists():
        with details.open(encoding='utf8') as f:
            slow = [r for r in csv.DictReader(f) if r.get('kind')=='slow' and (r.get('max_us') or '').isdigit()]
        if slow:
            yield 'Peores cuadros registrados en detalle (toda la sesión)'
            for r in sorted(slow,key=lambda v:int(v['max_us']),reverse=True)[:5]:
                yield f"#{r.get('attempt')}  fase {r.get('phase')}  {int(r['max_us'])/1000:.2f} ms  {r.get('texture') or 'sin textura identificada'}"


def check_take(data):
    if len(data)<28:
        raise ValueError('Toma incompleta')
    head = struct.unpack_from('<7I',data)
    n = head[4]
    if head[0]!=0x31524c43 or not 1<=n<=10800 or len(data)!=28+n*2:
        raise ValueError('Formato o tamaño de toma incorrecto')
    keys = struct.unpack_from(f'<{n}H',data,28)
    h = 2166136261
    for x in (*head[:6],*keys):
        h = (h^x)*16777619 & 0xffffffff
    if h!=head[6] or any(k>=4096 or k&3==3 or k&12==12 for k in keys):
        raise ValueError('Toma dañada o controles incompatibles')
    return f'{n} ticks · {n/60:.2f} segundos · {h:08X}'


def backup(path):
    if path.is_file():
        folder = LOG/'respaldos-panel'
        folder.mkdir(exist_ok=True)
        shutil.copy2(path,folder/(stamp()+'-'+path.name))


def ago(seconds):
    s = int(seconds)
    if s<90:
        return f'hace {s} s'
    if s<5400:
        return f'hace {s//60} min'
    return f'hace {s//3600} h' if s<172800 else f'hace {s//86400} d'


def environment():
    """Foto del entorno para los indicadores. Se llama desde un hilo, nunca desde la interfaz."""
    info = {'monitor':monitor_open(),'session':None,'age':None,'take':None,'take_error':None,'prx':None}
    try:
        p = newest()
        if p:
            info['session'] = p.name
            info['age'] = time.time()-p.stat().st_mtime
    except OSError:
        pass
    take = HOST/'live_take.bin'
    try:
        if take.is_file():
            info['take'] = check_take(take.read_bytes())
    except (OSError,ValueError) as e:
        info['take_error'] = str(e)
    prx = ROOT/'platforms/psp/CupheadLive.prx'
    try:
        if prx.is_file():
            info['prx'] = prx.stat().st_mtime
    except OSError:
        pass
    return info


def load_state():
    try:
        data = json.loads(STATE.read_text(encoding='utf8'))
    except (OSError,ValueError):
        return {}
    return data if isinstance(data,dict) else {}


def save_state(data):
    try:
        STATE.write_text(json.dumps(data),encoding='utf8')
    except OSError:
        pass
