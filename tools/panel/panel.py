"""Panel local de herramientas. No requiere instalar paquetes para abrir."""
import csv
import datetime
import importlib.util
import os
from pathlib import Path
import queue
import shutil
import struct
import subprocess
import sys
import threading
import time
import tkinter as tk
from tkinter import ttk, filedialog, messagebox
from tkinter.scrolledtext import ScrolledText

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parent
ROOT = TOOLS.parent
BASE = ROOT.parents[1]
HUB = BASE/'Herramientas'
PC = BASE/'ConsolaPSP'
LOG = PC/'registros'
HOST = PC/'host'
TICKS = LOG/'capturas/ticks'
TRACE = ROOT/'core/src/tests/traces/trace_veggies_20261212_225815.csv'
PY = Path(sys.executable).with_name('python.exe')
DEMO = LOG/'20261218-124234-223437-steam.bin'
sys.path.insert(0,str(TOOLS))
import psp_live
import psp_pad
import psp_gamepad
import psp_latency


def stamp():
    return datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f')


def newest():
    return max(LOG.glob('20*.csv'),key=lambda p:p.stat().st_mtime,default=None)


def monitor_open():
    return 'usbhostfs_pc.exe' in subprocess.check_output(
        ['tasklist','/FI','IMAGENAME eq usbhostfs_pc.exe','/NH'],
        creationflags=subprocess.CREATE_NO_WINDOW).decode(errors='replace').lower()


def command(args,emit):
    env = dict(os.environ,PYTHONIOENCODING='utf-8',PYTHONUNBUFFERED='1')
    with subprocess.Popen(list(map(str,args)),cwd=ROOT,env=env,stdout=subprocess.PIPE,
                          stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW) as proc:
        for line in proc.stdout:
            try:
                msg = line.decode()
            except UnicodeError:
                msg = line.decode('cp850',errors='replace')
            emit(msg.rstrip())
    if proc.returncode:
        raise RuntimeError(f'La tarea terminó con código {proc.returncode}. Revisa las líneas anteriores.')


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


def panel():
    win = tk.Tk()
    if "--test" in sys.argv: win.attributes("-alpha",0)
    win.title('CupheadRust   /   Herramientas de desarrollo')
    win.geometry(f'930x{min(715,max(620,win.winfo_screenheight()-100))}')
    win.minsize(820,620)
    win.configure(bg='#16253d')
    style = ttk.Style()
    style.theme_use('clam')
    style.configure('.',font=('Segoe UI',10))
    style.configure('TButton',width=0,padding=(9,6),background='#f5f7fc')
    style.configure('TNotebook.Tab',padding=(7,8))
    style.map('TNotebook.Tab',background=[('selected','#ffdb80')])
    title = tk.Frame(win,bg='#16253d')
    title.pack(fill='x',padx=20,pady=12)
    def label(text,side,color):
        w = tk.Label(title,text=text,bg='#16253d',fg=color,font=('Segoe UI',12,'bold'))
        w.pack(side=side)
        return w
    label('CupheadRust    /    Herramientas','left','white')
    status = label('Buscando registros…','right','#ffdb80')
    tabs = ttk.Notebook(win)
    tabs.pack(fill='x',padx=18)
    def page(name):
        f = ttk.Frame(tabs,padding=12)
        tabs.add(f,text=name)
        return f
    def line(parent):
        f = ttk.Frame(parent)
        f.pack(fill='x',pady=3)
        return f
    def hint(parent,text):
        ttk.Label(parent,text=text,wraplength=760,foreground='#264368').pack(anchor='w',pady=3)
    def btn(parent,name,fn):
        ttk.Button(parent,text=name,command=fn).pack(side='left',padx=3)
    def folder(parent,name,path):
        btn(parent,name,lambda:open_path(path))
    def open_path(path):
        try:
            os.startfile(str(path))
        except OSError:
            messagebox.showerror('Ruta no disponible',str(path))
    def pick(start,ext,title):
        return filedialog.askopenfilename(title=title,initialdir=start,filetypes=[(ext,'*.'+ext)])
    bar = tk.Frame(win,bg='#16253d')
    bar.pack(fill='x',padx=18,pady=6)
    console = ScrolledText(win,bg='#0c182b',fg='#d6ebec',insertbackground='white',
                           font=('Consolas',10),wrap='word',borderwidth=0,padx=10,pady=8)
    console.pack(fill='both',expand=True,padx=18,pady=(0,15))
    events = queue.Queue()
    busy = False
    def printline(s):
        console.insert('end',s+'\n')
        console.see('end')
    def job(title,fn):
        nonlocal busy
        if busy:
            return messagebox.showinfo('En curso','Espera a que termine la tarea actual.')
        busy = True
        printline('\n▶ '+title)
        def run():
            try:
                fn(events.put)
                events.put('✓ Listo')
            except Exception as e:
                events.put('Aviso · '+str(e))
            finally:
                events.put(None)
        threading.Thread(target=run,daemon=True).start()
    def runbtn(parent,title,args):
        btn(parent,title,lambda:job(title,lambda emit:command(args,emit)))
    def update():
        nonlocal busy
        while not events.empty():
            item = events.get()
            if item is None:
                busy = False
            else:
                printline(item)
        try:
            p = newest()
            active = p and time.time()-p.stat().st_mtime<6
            status.config(text=('En curso   ·   ' if busy else '')+('Datos USB recientes' if active else 'Sin datos recientes'))
        except OSError:
            status.config(text='Revisa la ruta de registros')
        win.after(400,update)
    def save():
        file = filedialog.asksaveasfilename(initialdir=LOG,initialfile=stamp()+'.txt',defaultextension='.txt')
        if file:
            Path(file).write_text(console.get('1.0','end'),encoding='utf8')
    folder(bar,'Guía de uso',HERE/'GUIA.txt')
    folder(bar,'Herramientas',HUB)
    folder(bar,'Registros',LOG)
    btn(bar,'Guardar texto',save)
    btn(bar,'Limpiar vista',lambda:console.delete('1.0','end'))
    def send(key,emit,ms=100):
        ack = psp_pad.send(LOG,key,ms)
        if ',OK,' not in ack:
            raise ValueError(ack)
        emit('Orden recibida · '+key+'   '+ack)
        if key in ('play','record','shots','steam'):
            emit('Entra al nivel o reintenta. La orden se aplica al siguiente intento.')
    def pad(parent,name,key):
        btn(parent,name,lambda:job(name,lambda emit:send(key,emit)))
    def start(emit):
        if monitor_open():
            raise RuntimeError('Ya hay un monitor USB abierto. Usa Probar conexión.')
        subprocess.Popen([str(PC/'Consola PSP.cmd')],cwd=PC,creationflags=subprocess.CREATE_NEW_CONSOLE)
        emit('Abre PSPLink en la consola. Deja la ventana del monitor abierta.')
    f = page('PSP Live')
    hint(f,'1. Conecta el cable sin activar Conexión USB. Abre el monitor una vez y después PSPLink en la PSP.')
    row = line(f)
    btn(row,'Abrir monitor',lambda:job('Monitor',start))
    pad(row,'Probar conexión','ping')
    pad(row,'Captura PNG','shot')
    folder(row,'Ver capturas',LOG/'capturas')
    hint(f,'2. Desde el mapa o la tarjeta de derrota, prepara el siguiente intento. Grabar sustituye la toma activa al terminar. El monitor conserva el historial.')
    row = line(f)
    def record(emit):
        backup(HOST/'live_take.bin')
        send('record',emit)
    btn(row,'Grabar intento',lambda:job('Grabación',record))
    pad(row,'Reproducir','play')
    pad(row,'Detener','stop')
    def restore():
        path = pick(LOG/'tomas','bin','Recuperar toma PSP')
        if not path:
            return
        def work(emit):
            data = Path(path).read_bytes()
            emit(check_take(data))
            target = HOST/'live_take.bin'
            backup(target)
            tmp = target.with_suffix('.panel')
            tmp.write_bytes(data)
            tmp.replace(target)
            emit('Toma activa cambiada. Usa Reproducir con el mismo equipo.')
        if messagebox.askyesno('Restaurar','¿Cambiar la toma activa con respaldo? Hazlo fuera del combate.'):
            job('Recuperar toma',work)
    btn(row,'Recuperar toma',restore)
    folder(row,'Historial',LOG/'tomas')
    hint(f,'3. Control remoto del juego. Cada botón envía un toque corto. Las órdenes se confirman abajo.')
    row = line(f)
    for name,key in zip(('↑','↓','←','→','X','O','□','△','Start'),('up','down','left','right','x','circle','square','triangle','start')):
        pad(row,name,key)
    row = line(f)
    keys = ttk.Entry(row,width=19)
    keys.insert(0,'right+x')
    keys.pack(side='left')
    ttk.Label(row,text='  Duración en ms  ').pack(side='left')
    ms = ttk.Spinbox(row,from_=30,to=1000,width=6)
    ms.set(100)
    ms.pack(side='left')
    def pulse():
        k,d = keys.get().lower(),ms.get()
        if not all(x in psp_pad.BUTTONS for x in k.split('+')):
            return printline('Usa botones unidos por +. Opciones · '+', '.join(psp_pad.BUTTONS))
        job('Toque',lambda emit:send(k,emit,int(d)))
    btn(row,'Enviar combinación',pulse)
    pad(row,'Soltar','release')
    gamepad = psp_gamepad.Controller()
    shared = psp_gamepad.channel()
    using = tk.BooleanVar()
    row = line(f)
    def toggle():
        psp_gamepad.enable(shared,using.get())
        if using.get():
            printline('GameSir activo. Suelta todos los botones para empezar. Mantén este panel abierto.')
        else:
            printline('GameSir desactivado.')
    ttk.Checkbutton(row,text='Usar GameSir · XInput 1',variable=using,command=toggle).pack(side='left')
    indicator = ttk.Label(row,text='')
    indicator.pack(side='left',padx=12)
    def preview():
        value = gamepad.read()
        if using.get():
            psp_gamepad.enable(shared,True)
        names = ' '.join(name for bit,name in psp_gamepad.NAMES if value and bit&value)
        indicator.config(text='Sin mando' if value is None else 'Detectado   '+(names or '· en reposo'))
        win.after(40 if value is not None else 500,preview)
    preview()

    f = page('Latencia')
    hint(f,'Activa GameSir en PSP Live. Juega el mismo nivel en FREE a 133 y 333 MHz. La medición es automática. Pulsa Actualizar durante la partida o al terminar.')
    latency_dir = LOG/'latencia'
    def latency_report(choose=False):
        if choose:
            files = filedialog.askopenfilenames(title='Selecciona una o más sesiones de GameSir',initialdir=latency_dir,filetypes=[('Latencia','*.csv')])
            paths = list(map(Path,files))
        else:
            paths = sorted(latency_dir.glob('*.csv'),reverse=True)[:1]
        if not paths:
            return printline('Sin sesiones seleccionadas. Abre el monitor actualizado y PSPLink.')
        def work(emit):
            for path in paths:
                emit(path.name)
            for text in psp_latency.report(paths,psp_live.LEVELS):
                emit(text)
        job('Latencia GameSir',work)
    row = line(f)
    btn(row,'Actualizar última sesión',latency_report)
    btn(row,'Elegir sesiones',lambda:latency_report(True))
    folder(row,'Abrir CSV',latency_dir)
    hint(f,'Ida y vuelta incluye el envío desde el PC, la espera en la PSP y el regreso de la confirmación. PSP mide solo la espera desde el lector USB hasta aplicar la orden. No sumes ambas cifras.')
    hint(f,'Cambio incluye botones nuevos y combinaciones. Soltar es volver a neutral. Mantener mide las renovaciones. P99 es el tiempo que no supera el 99 % de las muestras. Con menos de 100 puede coincidir con el máximo.')
    hint(f,'Las tablas solo incluyen combate. SIN_ACK indica que no hubo confirmación a tiempo. No se mide el tiempo físico del mando ni el de la pantalla.')

    f = page('Steam')
    hint(f,'Verduras · Normal · Spread + Lobber + humo. La prueba de PC se ejecuta sin gráficos. Puedes usar la toma de 48 segundos sin conectar la consola.')
    trace = tk.StringVar(value=str(TRACE))
    row = line(f)
    ttk.Entry(row,textvariable=trace,width=65).pack(side='left')
    def choose():
        path = pick(TRACE.parent,'csv','Selecciona el CSV principal de controles')
        if path:
            trace.set(path)
    btn(row,'Elegir CSV',choose)
    assisted = tk.BooleanVar(value=True)
    ttk.Checkbutton(line(f),text='Asistida para 225815 · eventos EX, anillos y semilla aproximada 1544721',variable=assisted).pack(side='left')
    def steam(mode):
        src = Path(trace.get().strip('"'))
        opts = ['--events','--seed','1544721'] if assisted.get() else []
        if mode=='demo':
            src,opts = TRACE,['--events','--seed','1544721']
        def work(emit):
            out = HOST
            if mode=='pc':
                out = LOG/'pruebas-pc'/stamp()
                out.mkdir(parents=True)
            args = script('steam_to_live.py',src,out,*opts)
            if mode=='psp':
                send('ping',emit)
                backup(HOST/'steam_take.bin')
                backup(HOST/'steam_actual.bin')
                command(args,emit)
                send('steam',emit)
                emit('Entra a las verduras en Normal y suelta los controles. Espera STEAM_EARLY o STEAM_DONE antes de comparar.')
                return
            if mode=='pc':
                command(args,emit)
                command([HERE/'prueba_pc.cmd',out],emit)
                emit(str(out))
            command([*args,'--compare',DEMO if mode=='demo' else out/'steam_actual.bin'],emit)
        job('Steam · '+mode,work)
    row = line(f)
    btn(row,'Demo sin PSP',lambda:steam('demo'))
    btn(row,'Simular en PC',lambda:steam('pc'))
    btn(row,'Preparar en PSP',lambda:steam('psp'))
    btn(row,'Comparar último resultado',lambda:steam('compare'))
    hint(f,'Demo analiza la victoria guardada. En PSP prepara la toma desde el mapa. Compara solo después de terminar el intento actual. Desmarca la asistencia para probar únicamente los controles.')
    row = line(f)
    folder(row,'Grabaciones',TRACE.parent)
    folder(row,'Golden Master',TOOLS/'GoldenMasterMod')
    folder(row,'Archivos de Live',HOST)

    f = page('Rendimiento')
    hint(f,'Los FPS se calculan solo durante el combate. Usa sesiones con los mismos MHz y el mismo límite de FPS. Un cuadro de 60 FPS dura 16.67 ms.')
    def report(path):
        def work(emit):
            for item in session(path):
                emit(item)
        job('Rendimiento',work)
    def analyze(mode):
        first = pick(LOG,'csv','Sesión inicial · CSV principal CH2')
        if not first:
            return
        if mode=='summary':
            return report(Path(first))
        if mode=='audit':
            args = script('psp_audit.py',first)
        else:
            second = pick(LOG,'csv','Sesión posterior · CSV principal CH2')
            if not second:
                return
            args = script('psp_compare.py',first,second)
        job('Análisis de registros',lambda emit:command(args,emit))
    row = line(f)
    btn(row,'Última sesión',lambda:report(newest()))
    btn(row,'Elegir sesión',lambda:analyze('summary'))
    btn(row,'Auditar memoria',lambda:analyze('audit'))
    btn(row,'Comparar sesiones',lambda:analyze('compare'))
    hint(f,'Para revisar una posible fuga, repite el mismo recorrido y compara la memoria libre al volver al mismo mapa. Una sola bajada no demuestra una fuga.')
    row = line(f)
    folder(row,'Cuadros lentos',LOG/'detalle')
    btn(row,'Demo de rendimiento',lambda:report(DEMO.with_name('20261218-124234-223437.csv')))
    def recent():
        p = newest()
        if not p or not p.with_suffix('.log').exists():
            return printline('No hay un registro de eventos disponible.')
        if p:
            path = p.with_suffix('.log')
            with path.open('rb') as file:
                file.seek(max(0,path.stat().st_size-100000))
                rows = [x.decode(errors='replace').strip() for x in file if x.startswith((b'CHT,',b'CHPAD,',b'AUDIT',b'CHTICK,'))]
            printline(p.stem+'\n'+('\n'.join(rows[-15:]) or 'Sin eventos recientes.'))
    btn(row,'Últimos eventos',recent)
    hint(f,'Android · conecta el móvil con depuración USB autorizada o selecciona un archivo guardado.')
    row = line(f)
    android = script('../platforms/android/metricas.py')
    runbtn(row,'Leer móvil por ADB',android)
    def mobile():
        p = pick(ROOT/'builds/android','csv','Métricas de Android')
        if p:
            job('Android',lambda emit:command([*android,'--file',p],emit))
    btn(row,'Leer CSV de Android',mobile)

    f = page('Capturas')
    hint(f,'Para una sola imagen usa Captura PNG en PSP Live. Para comparar dos pasadas de la misma toma PSP escribe los ticks, separados por comas. El primer paso es 1.')
    row = line(f)
    ticks = ttk.Entry(row,width=48)
    ticks.insert(0,'120,240,400,700,905,1150,1450,1605')
    ticks.pack(side='left')
    def plan():
        raw = ticks.get()
        def work(emit):
            emit(check_take((HOST/'live_take.bin').read_bytes()))
            psp_pad.prepare_plan(HOST,[int(t) for t in raw.split(',')])
            send('shots',emit)
        job('Repetición con fotos',work)
    btn(row,'Preparar repetición con fotos',plan)
    hint(f,'Prepara cada intento por separado y suelta los botones. Después elige dos carpetas de capturas. Las fotos por USB pueden causar tirones.')
    def pixels():
        paths = []
        for name in ['A','B']:
            p = filedialog.askdirectory(initialdir=TICKS,title='Carpeta '+name+' con PNG numerados')
            if not p:
                return
            paths.append(Path(p))
        if paths[0]==paths[1]:
            return printline('Selecciona dos carpetas diferentes.')
        out = TICKS/('comparacion-'+stamp())
        def work(emit):
            emit(str(out))
            command(script('psp_pixels.py',*paths,out),emit)
            os.startfile(out)
        job('Píxeles',work)
    row = line(f)
    btn(row,'Comparar dos carpetas',pixels)
    folder(row,'Ver intentos',TICKS)
    folder(row,'Capturas sueltas',LOG/'capturas')
    f = page('Compilar y probar')
    hint(f,'Compilar actualiza archivos locales de construcción. No instala el juego en la consola. Cierra el juego antes de recompilar. Para probar Live reinicia el monitor después de compilar.')
    row = line(f)
    runbtn(row,'Compilar Live',[HERE/'live.cmd'])
    runbtn(row,'Compilar PC',[ROOT/'build_pc.bat'])
    runbtn(row,'Jugar en PC',[ROOT/'jugar_pc.bat'])
    folder(row,'Ver builds',ROOT/'builds')
    def build(name,args):
        if messagebox.askyesno(name,'Se actualizarán los archivos de compilación locales. ¿Continuar?'):
            job(name,lambda emit:command(args,emit))
    row = line(f)
    btn(row,'PSP normal · EBOOT',lambda:build('PSP',[ROOT/'build_psp.bat']))
    btn(row,'Android · APK',lambda:build('Android',['powershell.exe','-NoProfile','-File',ROOT/'platforms/android/build.ps1']))
    folder(row,'Instalador',ROOT/'installer')
    row = line(f)
    runbtn(row,'Pruebas Rust',['cargo','test','--manifest-path','core/Cargo.toml','--release'])
    runbtn(row,'Pruebas Live',script('test_psp_live.py'))
    runbtn(row,'Pruebas Steam',script('test_steam_to_live.py'))
    def check(emit):
        for name in ('git','cargo','wsl','python','rustup'):
            emit(f'{name}   {shutil.which(name) or "No encontrado"}')
        for name in ('PIL','numpy','lz4'):
            emit(name+('   disponible' if importlib.util.find_spec(name) else '   falta instalar'))
        for path in (PC/'Consola PSP.cmd',PC/'pspsh-windows/psplinkusb-windows/usbhostfs_pc.exe',
                     ROOT/'platforms/psp/CupheadLive.prx',TRACE,DEMO,BASE/'AndroidSDK/platform-tools/adb.exe'):
            emit(('OK   ' if path.is_file() else 'Falta   ')+str(path))
        if (HOST/'live_take.bin').is_file():
            emit('Toma activa   '+check_take((HOST/'live_take.bin').read_bytes()))
    btn(row,'Diagnóstico',lambda:job('Entorno',check))
    hint(f,'Si falla una tarea, usa Guardar texto para conservar los mensajes de la consola.')
    f = page('Proyecto')
    hint(f,'Consulta los cambios de cada IA y abre el código o los archivos originales. Los comandos de Git de esta pestaña solo leen información local.')
    row = line(f)
    runbtn(row,'Últimos commits',['git','log','-20','--format=%h  %as  %an  %s'])
    runbtn(row,'Estado Git',['git','status','--short','--branch'])
    folder(row,'Bitácora',ROOT/'BITACORA_IA.md')
    folder(row,'Documentación Live',TOOLS/'psp_live.md')
    row = line(f)
    for name,path in [('Proyecto',ROOT),('Scripts',TOOLS),('PSP',ROOT/'platforms/psp'),('Android',ROOT/'platforms/android'),('Rust',ROOT/'core/src'),('AVCheck',TOOLS/'avcheck')]:
        folder(row,name,path)
    hint(f,'Los extractores, empaquetadores y utilidades especializadas están agrupados en Herramientas. Consulta la guía antes de regenerar recursos.')
    def close():
        if busy:
            messagebox.showinfo('En curso','Espera a que termine la tarea para cerrar el panel.')
        else:
            if using.get():
                psp_gamepad.enable(shared,False)
            win.destroy()
    win.protocol('WM_DELETE_WINDOW',close)
    printline('Para empezar sin consola, abre Steam → Demo sin PSP o Rendimiento → Demo de rendimiento.')
    printline('Con la PSP conectada, abre el monitor y luego PSPLink. Si ya está abierto, usa Probar conexión.')
    update()
    if '--test' in sys.argv:
        win.update()
        for tab in tabs.tabs():
            tabs.select(tab)
            win.update()
            assert win.nametowidget(tab).winfo_reqwidth() <= tabs.winfo_width(),tabs.tab(tab,'text')
        win.destroy()
    else:
        win.mainloop()


if __name__=='__main__':
    panel()
