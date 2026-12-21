"""Panel local de herramientas. No requiere instalar paquetes para abrir."""
import datetime
import importlib.util
import os
from pathlib import Path
import queue
import shutil
import subprocess
import sys
import threading
import time
import tkinter as tk
from tkinter import ttk, filedialog, messagebox

import panel_ui as ui
from panel_core import (HERE,TOOLS,ROOT,BASE,HUB,PC,LOG,HOST,TICKS,TRACE,DEMO,CANCEL,
                        stamp,newest,monitor_open,command,cancel,script,session,check_take,backup,
                        ago,environment,load_state,save_state,session_table,TABLE,sort_key,prx_status,
                        telemetry_text,find_perf_diablo,perf_diablo,
                        psp_live,psp_pad,psp_gamepad,psp_latency)


def panel():
    test = '--test' in sys.argv
    try:
        import ctypes
        ctypes.windll.shcore.SetProcessDpiAwareness(1)
    except (AttributeError,OSError,ImportError):
        pass
    win = tk.Tk()
    if test:
        win.attributes('-alpha',0)
    win.title('CupheadRust   /   Herramientas de desarrollo')
    saved = {} if test else load_state()
    try:
        width,height = (int(v) for v in saved.get('size',(1020,880)))
    except (TypeError,ValueError):
        width,height = 1020,880
    width = min(max(width,900),win.winfo_screenwidth()-30)
    height = min(max(height,680),win.winfo_screenheight()-90)
    win.geometry(f'{width}x{height}')
    win.minsize(880,660)
    ui.setup_style(win)
    COLOR = ui.COLOR

    # Encabezado con indicadores
    head = ttk.Frame(win,style='Bar.TFrame')
    head.pack(fill='x',padx=18,pady=(14,10))
    ttk.Label(head,text='CupheadRust',style='Title.TLabel').pack(side='left')
    ttk.Label(head,text='   /   Herramientas de desarrollo',style='Sub.TLabel').pack(side='left',pady=(4,0))
    chip_data = ui.Chip(head,'Buscando registros…')
    chip_data.pack(side='right')
    chip_monitor = ui.Chip(head,'Monitor sin comprobar')
    chip_monitor.pack(side='right',padx=8)
    chip_pad = ui.Chip(head,'Sin mando')
    chip_pad.pack(side='right')
    tele = ttk.Frame(win,style='Bar.TFrame')
    tele.pack(fill='x',padx=18,pady=(0,8))
    chip_tel = ui.Chip(tele,'Sin telemetría')
    chip_tel.pack(side='left')
    ui.Tip(chip_tel.label,'Última medición del monitor: MHz reales, FPS de la última ventana, nivel, escena y RAM libre mínima reciente. Se pone gris si pasan más de 5 s sin datos.')
    ui.Tip(chip_monitor.label,'Indica si la ventana usbhostfs_pc.exe está abierta. Se actualiza cada 3 s.')
    ui.Tip(chip_data.label,'Verde cuando un CSV de registros cambió en los últimos 6 s, o sea, la PSP está enviando datos.')
    ui.Tip(chip_pad.label,'Mando XInput 1 (GameSir). Se activa en PSP Live.')

    # Pestañas arriba y consola abajo, con divisor arrastrable
    pane = tk.PanedWindow(win,orient='vertical',bg=COLOR['bg'],sashwidth=9,sashrelief='flat',bd=0,
                          sashpad=0,opaqueresize=True)
    pane.pack(fill='both',expand=True,padx=18,pady=(0,14))
    tabs = ttk.Notebook(pane)
    lower = tk.Frame(pane,bg=COLOR['bg'])
    pane.add(tabs,minsize=220,stretch='never')
    pane.add(lower,minsize=150,stretch='always')
    strip = ttk.Frame(lower,style='Strip.TFrame',padding=(8,5))
    strip.pack(fill='x')
    log = ui.LogView(lower)
    log.pack(fill='both',expand=True)

    events = queue.Queue()
    snapshot = {}
    wake = threading.Event()
    alive = [True]
    state = {'busy':False,'title':''}

    def printline(s,tag=None):
        log.add(s,tag)

    pages = []

    def page(name,index=None):
        sp = ui.ScrollPage(tabs)
        if index is None:
            tabs.add(sp,text=name)
        else:
            tabs.insert(index,sp,text=name)
        pages.append(sp)
        return sp.body

    def btn(parent,name,fn,tip=None,kind=None):
        return ui.button(parent,name,fn,tip,kind)

    def open_path(path):
        try:
            os.startfile(str(path))
        except (OSError,AttributeError):
            messagebox.showerror('Ruta no disponible',str(path))

    def folder(parent,name,path,tip=None):
        return btn(parent,name,lambda:open_path(path),tip or 'Abre en el Explorador: '+str(path))

    def pick(start,ext,title):
        return filedialog.askopenfilename(title=title,initialdir=start,filetypes=[(ext,'*.'+ext)])

    def job(title,fn):
        if state['busy']:
            return messagebox.showinfo('En curso','Espera a que termine «'+state['title']+'» o pulsa Cancelar (Esc).')
        state.update(busy=True,title=title)
        CANCEL.clear()
        began = time.monotonic()
        printline('▶ '+time.strftime('%H:%M:%S')+'   '+title,'head')
        task.config(text=title)
        progress.pack(side='right',padx=10,before=task)
        progress.start(14)
        cancel_btn.state(['!disabled'])

        def run():
            try:
                fn(lambda msg:events.put((None,msg)))
                events.put(('ok',f'✓ Listo · {time.monotonic()-began:.1f} s'))
            except Exception as e:
                events.put(('warn' if CANCEL.is_set() else 'bad','Aviso · '+str(e)))
            finally:
                events.put(('end',''))
        threading.Thread(target=run,daemon=True).start()

    def stop_task():
        if state['busy']:
            printline('Cancelando «'+state['title']+'»…','warn')
            cancel()

    def runbtn(parent,title,args,tip=None,kind=None):
        return btn(parent,title,lambda:job(title,lambda emit:command(args,emit)),tip,kind)

    # Barra de la consola
    def save():
        file = filedialog.asksaveasfilename(initialdir=LOG,initialfile=stamp()+'.txt',defaultextension='.txt')
        if file:
            Path(file).write_text(log.contents(),encoding='utf8')

    def copy():
        win.clipboard_clear()
        win.clipboard_append(log.selection_or_all().rstrip())
        printline('Texto copiado.','dim')

    def tool(name,fn,tip):
        b = ttk.Button(strip,text=name,command=fn,style='Tool.TButton')
        b.pack(side='left',padx=(0,2))
        ui.Tip(b,tip)
        return b
    cancel_btn = ttk.Button(strip,text='Cancelar',style='Danger.TButton',command=stop_task,padding=(10,3))
    cancel_btn.pack(side='right')
    cancel_btn.state(['disabled'])
    ui.Tip(cancel_btn,'Detiene la tarea en curso y los procesos que lanzó (Esc).')
    progress = ttk.Progressbar(strip,mode='indeterminate',length=90)
    task = ttk.Label(strip,text='',style='Task.TLabel')
    task.pack(side='right',padx=(0,10))

    ttk.Label(strip,text='CONSOLA',style='Task.TLabel',font=(ui.FONT,9,'bold')).pack(side='left',padx=(6,12))
    tool('Guía de uso',lambda:open_path(HERE/'GUIA.txt'),'Abre GUIA.txt, la guía paso a paso.')
    tool('Herramientas',lambda:open_path(HUB),'Carpeta con los accesos directos a todas las utilidades.')
    tool('Registros',lambda:open_path(LOG),'Carpeta ConsolaPSP\\registros con los CSV y logs de cada sesión.')
    tool('Guardar texto',save,'Guarda todo lo que ves en la consola (Ctrl+S).')
    tool('Copiar',copy,'Copia la selección, o todo si no hay nada seleccionado.')
    tool('Limpiar',log.clear,'Borra solo esta vista. No afecta a los registros (Ctrl+L).')
    ttk.Checkbutton(strip,text='Seguir',variable=log.follow,style='Bar.TCheckbutton').pack(side='left',padx=(12,0))

    def send(key,emit,ms=100):
        ack = psp_pad.send(LOG,key,ms)
        if ',OK,' not in ack:
            raise ValueError(ack)
        emit('Orden recibida · '+key+'   '+ack)
        if key in ('play','record','shots','steam'):
            emit('Entra al nivel o reintenta. La orden se aplica al siguiente intento.')

    def pad(parent,name,key,tip=None,kind=None):
        return btn(parent,name,lambda:job(name,lambda emit:send(key,emit)),tip,kind)

    def start(emit):
        if monitor_open():
            raise RuntimeError('Ya hay un monitor USB abierto. Usa Probar conexión.')
        subprocess.Popen([str(PC/'Consola PSP.cmd')],cwd=PC,creationflags=subprocess.CREATE_NEW_CONSOLE)
        emit('Abre PSPLink en la consola. Deja la ventana del monitor abierta.')
        wake.set()

    # ── PSP Live ──────────────────────────────────────────────────────────
    f = page('PSP Live')
    ui.heading(f,'1 · Conexión')
    ui.hint(f,'Conecta el cable sin activar Conexión USB. Abre el monitor una vez y después PSPLink en la PSP.')
    row = ui.row(f)
    btn(row,'Abrir monitor',lambda:job('Monitor',start),'Abre la ventana del monitor USB (Consola PSP.cmd). Hazlo una sola vez.','Accent')
    pad(row,'Probar conexión','ping','Envía un ping al juego. No pulsa ningún botón. «OK» confirma la comunicación.')
    pad(row,'Captura PNG','shot','Guarda una captura de la pantalla de la PSP en registros\\capturas.')
    folder(row,'Ver capturas',LOG/'capturas')
    def open_visor():
        exe = BASE/'CapturaUSB/VisorGU/pspcap.exe'
        if not exe.is_file():
            return messagebox.showerror('Visor no encontrado',str(exe))
        subprocess.Popen([str(exe)],cwd=exe.parent)
        printline('Visor YouTube abierto (60 FPS + audio). Captura la ventana en OBS mientras juegas CupheadRustDev o CupheadRustGU.','ok')
    ui.heading(f,'Video de pantalla (debug en Live / 60 FPS YouTube)')
    row = ui.row(f)
    pad(row,'Grabar clip (1/2)','rec','Graba video continuo en CupheadLive (1 de cada 2 cuadros) y lo convierte a MP4 en registros\\videos.','Accent')
    pad(row,'Grabar debug (1/1)','rec_debug','Graba cada cuadro sin saltar ninguno + CSV de tiempos (ideal para cazar parpadeos o artifacts).')
    pad(row,'Ligero (1/4)','rec_light','Graba 1 de cada 4 cuadros con menor impacto en gameplay.')
    pad(row,'Detener clip','rec_stop','Cierra la grabación y lanza la conversión automática a MP4 (960×544 crisp).','Danger')
    folder(row,'Ver videos',LOG/'videos')
    btn(row,'Visor YouTube (60 FPS)',open_visor,'Abre pspcap.exe (60 FPS + audio para OBS) — úsalo con CupheadRustDev o CupheadRustGU sin bajar FPS.')
    ui.heading(f,'2 · Grabar y reproducir')
    ui.hint(f,'Desde el mapa o la tarjeta de derrota, prepara el siguiente intento. Grabar sustituye la toma activa al terminar. El monitor conserva el historial.')
    row = ui.row(f)

    def record(emit):
        backup(HOST/'live_take.bin')
        send('record',emit)
    btn(row,'Grabar intento',lambda:job('Grabación',record),'Graba el siguiente intento. Guarda antes un respaldo de la toma activa.','Accent')
    pad(row,'Reproducir','play','Reproduce la toma activa en el siguiente intento, con el mismo equipo.')
    pad(row,'Detener','stop','Detiene la grabación o reproducción.','Danger')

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
    btn(row,'Recuperar toma',restore,'Elige una toma guardada y la deja como activa. Valida el archivo y hace respaldo.')
    folder(row,'Historial',LOG/'tomas')
    ui.heading(f,'3 · Control remoto')
    ui.hint(f,'Cada botón envía un toque corto con la duración indicada. Las órdenes se confirman en la consola. Para cambiar el reloj (66 o 333 MHz): Ajustes PSP → fila «CPU / batería» → ←/→. No se automatiza porque el orden del menú cambia entre builds.')
    ctl = ttk.Frame(f)
    ctl.pack(fill='x',pady=(2,0))

    def duration():
        try:
            return min(1000,max(30,int(ms.get())))
        except ValueError:
            return 100

    def press(key):
        job('Toque · '+key,lambda emit:send(key,emit,duration()))
    ui.build_pad(ctl,press).pack(side='left')
    side = ttk.Frame(ctl)
    side.pack(side='left',padx=(34,0),anchor='n')
    ttk.Label(side,text='Combinación',style='Hint.TLabel').grid(row=0,column=0,sticky='w')
    keys = ttk.Entry(side,width=19)
    keys.insert(0,'right+x')
    keys.grid(row=1,column=0,sticky='w',padx=(0,12))
    ttk.Label(side,text='Duración en ms',style='Hint.TLabel').grid(row=0,column=1,sticky='w')
    ms = ttk.Spinbox(side,from_=30,to=1000,width=6)
    ms.set(100)
    ms.grid(row=1,column=1,sticky='w')

    def pulse():
        k = keys.get().lower().replace(' ','')
        if not all(x in psp_pad.BUTTONS for x in k.split('+')):
            return printline('Usa botones unidos por +. Opciones · '+', '.join(psp_pad.BUTTONS),'warn')
        job('Toque · '+k,lambda emit:send(k,emit,duration()))
    acts = ttk.Frame(side)
    acts.grid(row=2,column=0,columnspan=2,sticky='w',pady=(8,0))
    btn(acts,'Enviar combinación',pulse,'Pulsa varios botones a la vez, por ejemplo right+x. Direcciones opuestas no se permiten.')
    pad(acts,'Soltar','release','Suelta todos los botones si alguno se quedó pulsado.')
    gamepad = psp_gamepad.Controller()
    shared = psp_gamepad.channel()
    using = tk.BooleanVar()
    ttk.Separator(side).grid(row=3,column=0,columnspan=2,sticky='ew',pady=12)

    def toggle():
        psp_gamepad.enable(shared,using.get())
        printline('GameSir activo. Suelta todos los botones para empezar. Mantén este panel abierto.' if using.get()
                  else 'GameSir desactivado.')
    ttk.Checkbutton(side,text='Usar GameSir · XInput 1',variable=using,command=toggle).grid(row=4,column=0,columnspan=2,sticky='w')
    indicator = ttk.Label(side,text='',style='Hint.TLabel')
    indicator.grid(row=5,column=0,columnspan=2,sticky='w',pady=(4,0))

    def preview():
        value = gamepad.read()
        if using.get():
            psp_gamepad.enable(shared,True)
        names = ' '.join(name for bit,name in psp_gamepad.NAMES if value and bit&value)
        indicator.config(text='Sin mando' if value is None else 'Detectado   '+(names or '· en reposo'))
        chip_pad.set('' if value is None else 'ok','Sin mando' if value is None else 'GameSir activo' if using.get() else 'Mando detectado')
        win.after(40 if value is not None else 500,preview)
    preview()

    # ── Latencia ──────────────────────────────────────────────────────────
    f = page('Latencia')
    ui.heading(f,'Medir')
    ui.hint(f,'Activa GameSir en PSP Live. Juega el mismo nivel en FREE a 133 y 333 MHz. La medición es automática. Pulsa Actualizar durante la partida o al terminar.')
    latency_dir = LOG/'latencia'

    def latency_report(choose=False):
        if choose:
            files = filedialog.askopenfilenames(title='Selecciona una o más sesiones de GameSir',initialdir=latency_dir,filetypes=[('Latencia','*.csv')])
            paths = list(map(Path,files))
        else:
            paths = sorted(latency_dir.glob('*.csv'),reverse=True)[:1]
        if not paths:
            return printline('Sin sesiones seleccionadas. Abre el monitor actualizado y PSPLink.','warn')

        def work(emit):
            for path in paths:
                emit(path.name)
            for text in psp_latency.report(paths,psp_live.LEVELS):
                emit(text)
        job('Latencia GameSir',work)
    row = ui.row(f)
    btn(row,'Actualizar última sesión',latency_report,'Lee el CSV de latencia más reciente.','Accent')
    btn(row,'Elegir sesiones',lambda:latency_report(True),'Elige uno o varios CSV para compararlos.')
    folder(row,'Abrir CSV',latency_dir)
    ui.heading(f,'Cómo leerlo')
    ui.hint(f,'Ida y vuelta incluye el envío desde el PC, la espera en la PSP y el regreso de la confirmación. PSP mide solo la espera desde el lector USB hasta aplicar la orden. No sumes ambas cifras.')
    ui.hint(f,'Cambio incluye botones nuevos y combinaciones. Soltar es volver a neutral. Mantener mide las renovaciones. P99 es el tiempo que no supera el 99 % de las muestras. Con menos de 100 puede coincidir con el máximo.')
    ui.hint(f,'Las tablas solo incluyen combate. SIN_ACK indica que no hubo confirmación a tiempo. No se mide el tiempo físico del mando ni el de la pantalla.')

    # ── Steam ─────────────────────────────────────────────────────────────
    f = page('Steam')
    ui.heading(f,'Prueba contra Steam')
    ui.hint(f,'Verduras · Normal · Spread + Lobber + humo. La prueba de PC se ejecuta sin gráficos. Puedes usar la toma de 48 segundos sin conectar la consola.')
    trace = tk.StringVar(value=str(TRACE))
    row = ui.row(f)
    ttk.Entry(row,textvariable=trace,width=62).pack(side='left',padx=(0,8))

    def choose():
        path = pick(TRACE.parent,'csv','Selecciona el CSV principal de controles')
        if path:
            trace.set(path)
    btn(row,'Elegir CSV',choose,'Elige otro CSV principal de controles grabado de Steam.')
    assisted = tk.BooleanVar(value=True)
    ttk.Checkbutton(ui.row(f),text='Asistida para 225815 · eventos EX, anillos y semilla aproximada 1544721',variable=assisted).pack(side='left')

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
    row = ui.row(f)
    btn(row,'Demo sin PSP',lambda:steam('demo'),'Analiza la victoria ya guardada. No necesita consola.','Accent')
    btn(row,'Simular en PC',lambda:steam('pc'),'Compila el core actual y juega la toma sin gráficos. Cada ejecución se guarda en registros\\pruebas-pc.')
    btn(row,'Preparar en PSP',lambda:steam('psp'),'Deja la toma lista en la PSP. Hazlo desde el mapa.')
    btn(row,'Comparar último resultado',lambda:steam('compare'),'Compara lo que jugó la PSP con la toma de Steam. Solo después de terminar el intento.')
    ui.hint(f,'Demo analiza la victoria guardada. En PSP prepara la toma desde el mapa. Compara solo después de terminar el intento actual. Desmarca la asistencia para probar únicamente los controles.')
    ui.heading(f,'Carpetas')
    row = ui.row(f)
    folder(row,'Grabaciones',TRACE.parent)
    folder(row,'Golden Master',TOOLS/'GoldenMasterMod')
    folder(row,'Archivos de Live',HOST)

    # ── Rendimiento ───────────────────────────────────────────────────────
    f = page('Rendimiento')
    ui.hint(f,'Los FPS se calculan solo durante el combate. Usa sesiones con los mismos MHz y el mismo límite de FPS. Un cuadro de 60 FPS dura 16.67 ms.')

    def report(path):
        def work(emit):
            for item in session(path):
                emit(item)
        load_table(path)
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
    table_note = ttk.Label(f,text='Elige una sesión para ver sus intentos aquí.',style='Hint.TLabel')
    table = ui.SortTable(f,TABLE,sort_key)

    def load_table(path):
        def work():
            try:
                events.put(('table',(path,session_table(path))))
            except (OSError,ValueError) as e:
                events.put(('table',(path,str(e))))
        threading.Thread(target=work,daemon=True).start()
    ui.heading(f,'Sesiones de la PSP')
    row = ui.row(f)
    btn(row,'Última sesión',lambda:report(newest()),'Resume FPS, peor cuadro y memoria de la sesión más reciente.','Accent')
    btn(row,'Elegir sesión',lambda:analyze('summary'),'Resume otra sesión (CSV principal CH2).')
    btn(row,'Auditar memoria',lambda:analyze('audit'),'Busca fugas o bajadas de memoria libre dentro de una sesión.')
    btn(row,'Comparar sesiones',lambda:analyze('compare'),'Compara dos sesiones con los mismos MHz y límite de FPS.')
    ui.hint(f,'Para revisar una posible fuga, repite el mismo recorrido y compara la memoria libre al volver al mismo mapa. Una sola bajada no demuestra una fuga.')
    ui.heading(f,'Intentos de la sesión')
    table_note.pack(anchor='w',fill='x')
    table.pack(fill='x',pady=(2,6))
    ui.hint(f,'Pulsa un encabezado para ordenar; otra pulsación invierte el orden. Fallos = fallos de caché; >50 ms = ventanas de 0,5 s con un cuadro de más de 50 ms. El veredicto sale del .log hermano.')
    row = ui.row(f)
    folder(row,'Cuadros lentos',LOG/'detalle')
    btn(row,'Demo de rendimiento',lambda:report(DEMO.with_name('20261218-124234-223437.csv')),'Muestra el análisis con una sesión de ejemplo. No necesita consola.')

    def recent():
        p = newest()
        if not p or not p.with_suffix('.log').exists():
            return printline('No hay un registro de eventos disponible.','warn')
        path = p.with_suffix('.log')
        with path.open('rb') as file:
            file.seek(max(0,path.stat().st_size-100000))
            rows = [x.decode(errors='replace').strip() for x in file if x.startswith((b'CHT,',b'CHPAD,',b'AUDIT',b'CHTICK,'))]
        printline(p.stem+'\n'+('\n'.join(rows[-15:]) or 'Sin eventos recientes.'))
    btn(row,'Últimos eventos',recent,'Muestra los últimos 15 eventos CHT, CHPAD y AUDIT del registro.')

    def diablo(open_it):
        path = find_perf_diablo()
        if open_it:
            return open_path(path) if path else messagebox.showinfo('perf-diablo.csv','No hay perf-diablo.csv en ConsolaPSP. Cópialo de la memoria de la PSP tras salir con HOME.')

        def work(emit):
            for item in perf_diablo(path):
                emit(item)
        job('perf-diablo.csv',work)
    btn(row,'Resumen perf-diablo',lambda:diablo(False),'Resume aciertos y fallos de los contadores de El Diablo (devil_hd, devil_props, devil_bghq, cry_24hz…).')
    btn(row,'Abrir perf-diablo.csv',lambda:diablo(True),'Abre el perf-diablo.csv más reciente que haya en ConsolaPSP.')
    ui.heading(f,'Android')
    ui.hint(f,'Conecta el móvil con depuración USB autorizada o selecciona un archivo guardado.')
    row = ui.row(f)
    android = script('../platforms/android/metricas.py')
    runbtn(row,'Leer móvil por ADB',android,'Lee las métricas del móvil conectado por ADB.')

    def mobile():
        p = pick(ROOT/'builds/android','csv','Métricas de Android')
        if p:
            job('Android',lambda emit:command([*android,'--file',p],emit))
    btn(row,'Leer CSV de Android',mobile,'Lee un CSV de métricas ya guardado.')

    # ── Capturas ──────────────────────────────────────────────────────────
    f = page('Capturas')
    ui.hint(f,'Para una sola imagen usa Captura PNG en PSP Live. Para comparar dos pasadas de la misma toma PSP escribe los ticks, separados por comas. El primer paso es 1.')
    ui.heading(f,'Repetición con fotos')
    row = ui.row(f)
    ticks = ttk.Entry(row,width=48)
    ticks.insert(0,'120,240,400,700,905,1150,1450,1605')
    ticks.pack(side='left',padx=(0,8))

    def plan():
        raw = ticks.get()

        def work(emit):
            emit(check_take((HOST/'live_take.bin').read_bytes()))
            psp_pad.prepare_plan(HOST,[int(t) for t in raw.split(',')])
            send('shots',emit)
        job('Repetición con fotos',work)
    btn(row,'Preparar repetición con fotos',plan,'Valida la toma activa y prepara capturas en esos ticks durante el siguiente intento.','Accent')
    ui.hint(f,'Prepara cada intento por separado y suelta los botones. Después elige dos carpetas de capturas. Las fotos por USB pueden causar tirones.')
    ui.heading(f,'Comparar')

    def pixels():
        paths = []
        for name in ['A','B']:
            p = filedialog.askdirectory(initialdir=TICKS,title='Carpeta '+name+' con PNG numerados')
            if not p:
                return
            paths.append(Path(p))
        if paths[0]==paths[1]:
            return printline('Selecciona dos carpetas diferentes.','warn')
        out = TICKS/('comparacion-'+stamp())

        def work(emit):
            emit(str(out))
            command(script('psp_pixels.py',*paths,out),emit)
            os.startfile(out)
        job('Píxeles',work)
    row = ui.row(f)
    btn(row,'Comparar dos carpetas',pixels,'Compara píxel a píxel dos carpetas de capturas numeradas y abre el resultado.')
    folder(row,'Ver intentos',TICKS)
    folder(row,'Capturas sueltas',LOG/'capturas')
    folder(row,'Videos grabados',LOG/'videos')
    btn(row,'Visor YouTube (60 FPS)',open_visor,'Abre pspcap.exe (60 FPS + audio para OBS) — úsalo con CupheadRustDev o CupheadRustGU sin bajar FPS.')

    # ── Compilar y probar ─────────────────────────────────────────────────
    f = page('Compilar y probar')
    ui.hint(f,'Compilar actualiza archivos locales de construcción. No instala el juego en la consola. Cierra el juego antes de recompilar. Para probar Live reinicia el monitor después de compilar.')
    ui.heading(f,'Compilar')
    row = ui.row(f)
    runbtn(row,'Compilar Live',[HERE/'live.cmd'],'Compila core Rust y CupheadLive.prx. Tarda unos minutos. No instala nada en la consola.','Accent')
    runbtn(row,'Compilar PC',[ROOT/'build_pc.bat'],'Compila la versión de PC.')
    runbtn(row,'Jugar en PC',[ROOT/'jugar_pc.bat'],'Abre el juego en el PC.')
    folder(row,'Ver builds',ROOT/'builds')

    def build(name,args):
        if messagebox.askyesno(name,'Se actualizarán los archivos de compilación locales. ¿Continuar?'):
            job(name,lambda emit:command(args,emit))
    row = ui.row(f)
    btn(row,'PSP normal · EBOOT',lambda:build('PSP',[ROOT/'build_psp.bat']),'Genera el EBOOT de la PSP. Pide confirmación.')
    btn(row,'PSP Casual + Dev',lambda:build('PSP both',[ROOT/'build_psp.bat','both']),'build_psp.bat both: compila las ediciones casual y dev de una vez. Tarda más. Pide confirmación.')
    btn(row,'Android · APK',lambda:build('Android',['powershell.exe','-NoProfile','-File',ROOT/'platforms/android/build.ps1']),'Genera el APK de Android. Pide confirmación.')
    folder(row,'Instalador',ROOT/'installer')
    ui.heading(f,'Pruebas')
    row = ui.row(f)
    runbtn(row,'Pruebas Rust',['cargo','test','--manifest-path','core/Cargo.toml','--release'],'cargo test --release en core. Incluye las trazas Golden Master.')
    runbtn(row,'Pruebas Live',script('test_psp_live.py'),'Pruebas de los scripts del monitor Live.')
    runbtn(row,'Pruebas Steam',script('test_steam_to_live.py'),'Pruebas del conversor de trazas de Steam.')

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
    ui.heading(f,'Entorno')
    row = ui.row(f)
    btn(row,'Diagnóstico',lambda:job('Entorno',check),'Revisa que estén instalados git, cargo, wsl, python y los archivos que necesita el panel.')
    ui.hint(f,'Si falla una tarea, usa Guardar texto para conservar los mensajes de la consola.')

    # ── Proyecto ──────────────────────────────────────────────────────────
    f = page('Proyecto')
    ui.hint(f,'Consulta los cambios de cada IA y abre el código o los archivos originales. Los comandos de Git de esta pestaña solo leen información local.')
    ui.heading(f,'Historial')
    row = ui.row(f)
    runbtn(row,'Últimos commits',['git','log','-20','--format=%h  %as  %an  %s'],'Los 20 commits más recientes con autor.','Accent')
    runbtn(row,'Estado Git',['git','status','--short','--branch'],'Archivos modificados y rama actual.')
    folder(row,'Bitácora',ROOT/'BITACORA_IA.md')
    folder(row,'Documentación Live',TOOLS/'psp_live.md')
    ui.heading(f,'Carpetas')
    row = ui.row(f)
    for name,path in [('Proyecto',ROOT),('Scripts',TOOLS),('PSP',ROOT/'platforms/psp'),('Android',ROOT/'platforms/android'),('Rust',ROOT/'core/src'),('AVCheck',TOOLS/'avcheck')]:
        folder(row,name,path)
    ui.hint(f,'Los extractores, empaquetadores y utilidades especializadas están agrupados en Herramientas. Consulta la guía antes de regenerar recursos.')

    # ── Inicio (se coloca primero) ────────────────────────────────────────
    f = page('Inicio',0)
    ui.heading(f,'Estado del entorno')
    grid = ttk.Frame(f)
    grid.pack(fill='x',pady=(2,0))
    values = {}
    for i,(key,name) in enumerate((('monitor','Monitor USB'),('data','Datos de la PSP'),('prx','Última compilación Live'),('hash','CupheadLive.prx · SHA-256'),('take','Toma activa'))):
        ttk.Label(grid,text=name,style='Hint.TLabel').grid(row=i,column=0,sticky='w',padx=(0,22),pady=2)
        values[key] = tk.Label(grid,text='…',bg=COLOR['card'],fg=COLOR['muted'],font=(ui.FONT,10),anchor='w')
        values[key].grid(row=i,column=1,sticky='w')

    def flow(title,text):
        line = ttk.Frame(f)
        line.pack(fill='x',pady=(10,2))
        ttk.Label(line,text=title,font=(ui.FONT,10,'bold')).pack(side='left')
        ttk.Label(line,text='   '+text,style='Hint.TLabel').pack(side='left')
        return ui.row(f)
    ui.heading(f,'Empezar')
    row = flow('Sin consola','Prueba la lógica con una partida ya guardada. No necesita cable ni PSP.')
    btn(row,'Demo sin PSP',lambda:steam('demo'),'Analiza la victoria guardada de las verduras.','Accent')
    btn(row,'Demo de rendimiento',lambda:report(DEMO.with_name('20261218-124234-223437.csv')),'Muestra el análisis con una sesión de ejemplo.')
    btn(row,'Diagnóstico',lambda:job('Entorno',check),'Revisa herramientas y archivos que necesita el panel.')
    row = flow('Probar un cambio en la PSP','En orden: compila, abre el monitor, abre PSPLink en la consola y comprueba la conexión.')
    runbtn(row,'1 · Compilar Live',[HERE/'live.cmd'],'Compila core y CupheadLive.prx.','Accent')
    btn(row,'2 · Abrir monitor',lambda:job('Monitor',start),'Abre el monitor USB si no hay uno abierto.')
    pad(row,'3 · Probar conexión','ping','Comprueba que el juego responde.')
    row = flow('Después de jugar','Revisa cómo fue la sesión y qué eventos quedaron registrados.')
    btn(row,'Última sesión',lambda:report(newest()),'Resumen de FPS, picos y memoria.','Accent')
    btn(row,'Últimos eventos',recent,'Últimos eventos del registro.')
    folder(row,'Registros',LOG)

    # ── Estado, atajos y cierre ───────────────────────────────────────────
    last = {}

    def show(key,text,color):
        if last.get(key)!=(text,color):
            last[key] = (text,color)
            values[key].config(text=text,fg=COLOR.get(color,COLOR['text']))

    def refresh():
        info = snapshot.get('info')
        if not info:
            return
        mon,age = info['monitor'],info['age']
        fresh = age is not None and age<6
        chip_monitor.set('ok' if mon else '','Monitor USB abierto' if mon else 'Monitor cerrado' if mon is False else 'Monitor sin comprobar')
        chip_data.set('ok' if fresh else '','Datos de la PSP recientes' if fresh else 'Sin datos recientes')
        t = info.get('telemetry')
        if t and t['age']<=5:
            chip_tel.set('ok',telemetry_text(t))
        else:
            chip_tel.set('','Inactivo · '+telemetry_text(t) if t else 'Sin telemetría')
        text,color = prx_status(info.get('prx_hash'),info.get('host_prx_hash'))
        show('hash',text,color)
        show('monitor','Abierto' if mon else 'Cerrado · pulsa Abrir monitor' if mon is False else 'No se pudo comprobar','ok' if mon else 'muted')
        show('data',f"{ago(age)} · {info['session']}" if age is not None else 'Todavía no hay sesiones','ok' if fresh else 'text' if age is not None else 'muted')
        if info['prx']:
            when = datetime.datetime.fromtimestamp(info['prx']).strftime('%d/%m/%Y %H:%M')
            show('prx',f"{when} · {ago(time.time()-info['prx'])}",'text')
        else:
            show('prx','Todavía no existe · usa Compilar Live','warn')
        if info['take_error']:
            show('take',info['take_error'],'bad')
        else:
            show('take',info['take'] or 'Sin toma grabada','text' if info['take'] else 'muted')

    def update():
        while True:
            try:
                tag,text = events.get_nowait()
            except queue.Empty:
                break
            if tag=='table':
                path,result = text
                if isinstance(result,str):
                    table.load([])
                    table_note.config(text=result)
                else:
                    table.load(result)
                    table_note.config(text=f'{path.name} · {len(result)} intentos de combate' if result else path.name+' · sin ventanas de combate')
            elif tag=='end':
                state['busy'] = False
                progress.stop()
                progress.pack_forget()
                task.config(text='')
                cancel_btn.state(['disabled'])
                wake.set()
            else:
                printline(text,tag)
        refresh()
        win.after(400,update)

    def watch():
        while alive[0]:
            snapshot['info'] = environment()
            wake.wait(3)
            wake.clear()

    def select_tab(i):
        if i<len(tabs.tabs()):
            tabs.select(i)
    for i in range(1,9):
        win.bind(f'<Control-Key-{i}>',lambda e,n=i-1:select_tab(n))
    win.bind('<Control-l>',lambda e:log.clear())
    win.bind('<Control-s>',lambda e:save())
    win.bind('<F5>',lambda e:wake.set())
    win.bind('<Escape>',lambda e:stop_task())

    def close():
        if state['busy']:
            if not messagebox.askyesno('Tarea en curso','Hay una tarea en curso. ¿Cancelarla y cerrar el panel?'):
                return
            cancel()
        if using.get():
            psp_gamepad.enable(shared,False)
        alive[0] = False
        try:
            save_state({'size':[win.winfo_width(),win.winfo_height()],'tab':tabs.index('current'),
                        'sash':pane.sash_coord(0)[1]})
        except tk.TclError:
            pass
        win.destroy()
    win.protocol('WM_DELETE_WINDOW',close)
    printline('Para empezar sin consola, abre Inicio → Demo sin PSP o Demo de rendimiento.','dim')
    printline('Con la PSP conectada, abre el monitor y luego PSPLink. Si ya está abierto, usa Probar conexión.','dim')
    printline('Atajos: Ctrl+1…8 pestañas · F5 actualizar estado · Ctrl+L limpiar · Ctrl+S guardar texto · Esc cancelar tarea.','dim')
    win.update_idletasks()
    try:
        tabs.select(min(int(saved.get('tab',0)),len(tabs.tabs())-1))
        sash = int(saved.get('sash',0))
    except (TypeError,ValueError):
        sash = 0
    need = max(p.body.winfo_reqheight() for p in pages)+52
    limit = height-280
    pane.sash_place(0,0,max(300,min(sash or need,limit)) if sash else max(300,min(need,limit)))
    if test:
        win.update()
        for tab in tabs.tabs():
            tabs.select(tab)
            win.update()
            assert win.nametowidget(tab).body.winfo_reqwidth() <= tabs.winfo_width(),tabs.tab(tab,'text')
        win.destroy()
        return
    threading.Thread(target=watch,daemon=True).start()
    update()
    win.mainloop()


if __name__=='__main__':
    panel()
