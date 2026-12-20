"""Lógica del panel sin interfaz: rutas, comandos, lectura de sesiones y validación de tomas."""
import csv
import datetime
import hashlib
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
if not PY.exists():
    PY = Path(sys.executable)
DEMO = LOG/'20261218-124234-223437-steam.bin'
PRX = ROOT/'platforms/psp/CupheadLive.prx'
HOST_PRX = HOST/'CupheadLive.prx'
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


# Índice de fights[] en platforms/psp/main.cpp; es el campo `choice` de las tomas CLR1 y de los eventos CHT.
# No coincide con el orden de psp_live.LEVELS, que numera el campo `nivel` de CH2.
FIGHTS = ('Verduras','Goopy','Ranas','Cagney','Hilda','Diablo','Bosque','Árbol','Mausoleo','Avión','Dados')


def fight_name(index):
    return FIGHTS[index] if 0<=index<len(FIGHTS) else f'Nivel {index}'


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
    return f'{fight_name(head[1])} · {n} ticks · {n/60:.2f} s · {h:08X}'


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


_HASHES = {}


def short_hash(path):
    """SHA-256 abreviado (16 hex) de un archivo. Se recalcula solo si cambian su fecha o tamaño. None si no existe."""
    try:
        st = path.stat()
        key = (st.st_mtime_ns,st.st_size)
        cached = _HASHES.get(path)
        if cached and cached[0]==key:
            return cached[1]
        h = hashlib.sha256()
        with path.open('rb') as f:
            for block in iter(lambda:f.read(1<<20),b''):
                h.update(block)
    except OSError:
        return None
    _HASHES[path] = (key,h.hexdigest()[:16].upper())
    return _HASHES[path][1]


def prx_status(built,host):
    """Compara CupheadLive.prx compilado con el de ConsolaPSP\\host. Devuelve (texto, color)."""
    if not built and not host:
        return 'No hay ninguno · usa Compilar Live','warn'
    if not built:
        return f'Falta el compilado · host {host}','warn'
    if not host:
        return f'{built} · falta copiarlo a host (Compilar Live lo publica)','warn'
    if built!=host:
        return f'Difieren · compilado {built} · host {host}','warn'
    return f'{built} · igual en host','text'


def telemetry(directory=None,now=None):
    """Última medición CH2 del CSV más reciente, o None si no hay. El FPS sale de la última ventana con cuadros."""
    try:
        path = newest() if directory is None else max(Path(directory).glob('20*.csv'),key=lambda p:p.stat().st_mtime,default=None)
        if not path:
            return None
        with path.open('rb') as f:
            f.seek(max(0,path.stat().st_size-6000))
            tail = f.read().decode('utf-8',errors='replace').splitlines()[1:]
        age = (time.time() if now is None else now)-path.stat().st_mtime
    except OSError:
        return None
    return telemetry_from_rows(tail,age)


def telemetry_from_rows(lines,age):
    rows = []
    for line in lines:
        parts = line.strip().split(',')
        if len(parts)!=len(psp_live.FIELDS) or not all(x.isdigit() for x in parts):
            continue
        rows.append(dict(zip(psp_live.FIELDS,map(int,parts))))
    if not rows:
        return None
    last = rows[-1]
    fps = None
    for r in reversed(rows):
        if r['cuadros'] and r['intervalo_us']:
            fps = r['cuadros']*1e6/r['intervalo_us']
            break
    level = last['nivel']
    name = 'Menú' if level==999 else psp_live.LEVELS[level] if 0<=level<len(psp_live.LEVELS) else str(level)
    scene = last['escena']
    same = [r['ram_libre_kib'] for r in rows if r['nivel']==level]
    return {'mhz':last['mhz'],'fps':fps,'level':name,'age':age,
            'scene':psp_live.SCENES[scene] if 0<=scene<len(psp_live.SCENES) else str(scene),
            'ram':min(same)}


def telemetry_text(t):
    if not t:
        return 'Sin telemetría'
    fps = f"{t['fps']:.1f} FPS" if t['fps'] is not None else '— FPS'
    return f"{t['mhz']} MHz · {fps} · {t['level']} · {t['scene']} · {t['ram']}K"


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
    try:
        if PRX.is_file():
            info['prx'] = PRX.stat().st_mtime
    except OSError:
        pass
    info['prx_hash'] = short_hash(PRX)
    info['host_prx_hash'] = short_hash(HOST_PRX)
    info['telemetry'] = telemetry()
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


def verdicts(log):
    """{intento: MATCH/DIVERGED/INTERRUPTED} leyendo el .log hermano: cada CHT cierra el intento CH2 en curso."""
    result = {}
    attempt = None
    try:
        with log.open('rb') as f:
            for raw in f:
                if raw.startswith(b'CH2,'):
                    parts = raw.split(b',')
                    slot = psp_live.FIELDS.index('intento')+1
                    if len(parts)==len(psp_live.FIELDS)+1 and parts[slot].isdigit():
                        attempt = int(parts[slot])
                elif raw.startswith(b'CHT,') and attempt is not None:
                    word = raw.split(b',')[1].decode(errors='replace').strip()
                    if word in ('MATCH','DIVERGED','INTERRUPTED'):
                        result[attempt] = word
    except OSError:
        pass
    return result


TABLE = (('attempt','Intento'),('level','Nivel'),('mhz','MHz'),('sync','Sync'),('seconds','Duración (s)'),
         ('fps','FPS'),('peak','Pico (ms)'),('over50','>50 ms'),('fails','Fallos'),('ram','RAM mín (KiB)'),
         ('verdict','Veredicto'))


def session_table(path):
    """Filas de combate agrupadas por intento, nivel, MHz y sync. Fallos = fallos de caché; >50 ms = ventanas con pico mayor."""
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
    verdict = verdicts(path.with_suffix('.log'))
    out = []
    for (attempt,level,mhz,sync),rows in groups.items():
        sec = sum(r[5] for r in rows)/1e6
        out.append({'attempt':attempt,
                    'level':psp_live.LEVELS[level] if 0<=level<len(psp_live.LEVELS) else str(level),
                    'mhz':mhz,'sync':'SYNC' if sync else 'FREE','seconds':round(sec,1),
                    'fps':round(sum(r[4] for r in rows)/sec,1),'peak':round(max(r[6] for r in rows)/1000,2),
                    'over50':sum(r[6]>50000 for r in rows),'fails':sum(r[10] for r in rows),
                    'ram':min(r[13] for r in rows),'verdict':verdict.get(attempt,'')})
    return out


def sort_key(value):
    """Orden de columnas de la tabla: números por valor y textos sin distinguir mayúsculas; vacíos al final."""
    if value in ('',None):
        return (2,0,'')
    try:
        return (0,float(value),'')
    except (TypeError,ValueError):
        return (1,0,str(value).lower())


def find_perf_diablo():
    """perf-diablo.csv más reciente de ConsolaPSP (raíz, registros, host y carpetas de respaldo) o de la raíz del repo."""
    found = []
    for folder in (PC,LOG,HOST,ROOT,*([p for p in PC.iterdir() if p.is_dir()] if PC.is_dir() else [])):
        p = folder/'perf-diablo.csv'
        if p.is_file():
            found.append(p)
    return max(found,key=lambda p:p.stat().st_mtime,default=None)


def perf_diablo(path):
    """Resumen de aciertos y fallos por contador: la columna 2 son dibujos con detalle y la 3 los alternativos."""
    if not path:
        raise ValueError('No hay perf-diablo.csv. La PSP lo escribe al salir con HOME tras pelear contra El Diablo.')
    with path.open(encoding='utf-8-sig',newline='') as f:
        rows = [r for r in csv.reader(f) if len(r)==3 and r[1].isdigit() and r[2].isdigit()]
    yield f'{path}   ·   {datetime.datetime.fromtimestamp(path.stat().st_mtime):%d/%m/%Y %H:%M}'
    if not rows:
        yield 'El archivo no tiene contadores.'
        return
    total_hits = total_miss = 0
    for name,hit,miss in sorted(rows,key=lambda r:-int(r[2])):
        hit,miss = int(hit),int(miss)
        total_hits += hit
        total_miss += miss
        pct = 100*hit/(hit+miss) if hit+miss else 0
        yield f'{name:<22} detalle {hit:>6}   alternativo {miss:>6}   {pct:5.1f}% detalle'
    yield f'TOTAL {total_hits} con detalle · {total_miss} alternativos · {100*total_hits/max(1,total_hits+total_miss):.1f}%'
