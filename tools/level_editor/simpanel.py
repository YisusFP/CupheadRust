"""La ventana de "Simular (motor Rust)": opciones, compilar si hace falta, y el reporte de balance."""
import copy
import queue
import threading
import tkinter as tk
from tkinter import messagebox, ttk

from . import simulate
from .schema import LevelError
from .theme import COLOR, FONT

MARKS = {'ok': '✓', 'warn': '!', 'bad': '✕', '': '·'}


class SimPanel(tk.Toplevel):
    def __init__(self, win, session):
        super().__init__(win, bg=COLOR['card'], padx=16, pady=14)
        self.session, self.jobs, self.busy, self.found = session, queue.Queue(), False, []
        self.title('Simular con el motor Rust')
        self.transient(win)
        self.protocol('WM_DELETE_WINDOW', self.withdraw)  # se guarda con su ultimo reporte
        form = ttk.Frame(self)
        form.pack(fill='x')
        self.difficulty = self._choice(form, 0, 'Dificultad', simulate.DIFFICULTIES, 'regular')
        self.bot = self._choice(form, 1, 'Jugador', simulate.BOTS, 'basico')
        ttk.Label(form, text='Segundos').grid(row=2, column=0, sticky='w', padx=(0, 12), pady=3)
        self.secs = tk.StringVar(value='60')
        ttk.Spinbox(form, from_=5, to=simulate.MAX_SECS, increment=5, width=7,
                    textvariable=self.secs).grid(row=2, column=1, sticky='w', pady=3)
        self.button = ttk.Button(form, text='Simular', style='Accent.TButton', command=self.start)
        self.button.grid(row=2, column=1, sticky='e')
        form.columnconfigure(1, weight=1)
        self.note = ttk.Label(self, style='Hint.TLabel', justify='left', wraplength=430)
        self.note.pack(fill='x', pady=(10, 4))
        self.list = ttk.Treeview(self, show='tree', height=13, selectmode='browse')
        self.list.column('#0', width=430)
        for level, color in (('ok', 'ok'), ('warn', 'warn'), ('bad', 'bad')):
            self.list.tag_configure(level, foreground=COLOR[color], font=(FONT, 9, 'bold' if level == 'bad' else ''))
        self.list.pack(fill='both', expand=True)
        self.list.bind('<<TreeviewSelect>>', self._go)
        self.list.bind('<space>', lambda e: session.toggle_play() or 'break')
        # a la derecha, sobre el inspector: la arena y la linea de tiempo quedan a la vista
        self.geometry(f'+{max(win.winfo_rootx() + win.winfo_width() - 480, 0)}+{win.winfo_rooty() + 70}')
        self.after(100, self._poll)

    def _choice(self, form, row, label, options, first):
        ttk.Label(form, text=label).grid(row=row, column=0, sticky='w', padx=(0, 12), pady=3)
        combo = ttk.Combobox(form, state='readonly', values=list(options.values()), width=32)
        combo.current(list(options).index(first))
        combo.grid(row=row, column=1, sticky='ew', pady=3)
        return lambda: list(options)[combo.current()]

    # ---- trabajo en otro hilo: la ventana no se congela mientras compila

    def start(self):
        """Simula el nivel como esta ahora. Antes ofrece compilar si falta el simulador o quedo viejo."""
        if self.busy:
            return
        try:
            secs = float(self.secs.get().replace(',', '.'))
        except ValueError:
            self.say('Los segundos deben ser un número', 'bad')
            return
        state = simulate.state()
        build = state != 'listo'
        if build:
            why = ('El simulador todavía no está compilado.' if state == 'falta' else
                   'El motor cambió desde la última vez que se compiló el simulador.')
            other = '' if state == 'falta' else '\n\nSi eliges No, se usa el que ya está.'
            build = messagebox.askyesno('Simular', f'{why}\n\n¿Compilarlo ahora? Tarda cerca de un minuto.{other}',
                                        parent=self)
            if not build and state == 'falta':
                self.say('Sin simulador no hay partida. Para compilarlo tú, dentro de core:\n'
                         + ' '.join(simulate.BUILD), 'warn')
                return
        level = copy.deepcopy(self.session.level)
        options = level, self.difficulty(), self.bot(), secs

        def work():
            try:
                if build:
                    simulate.build()
                    self.jobs.put(('note', 'Simulando…'))
                self.jobs.put(('done', simulate.run(*options)))
            except LevelError as e:
                self.jobs.put(('failed', str(e)))
            except Exception as e:  # que un error inesperado no deje el boton apagado para siempre
                self.jobs.put(('failed', f'{type(e).__name__}: {e}'))
        self.busy = True
        self.button.state(['disabled'])
        self.say('Compilando el simulador… (cerca de un minuto)' if build else 'Simulando…')
        threading.Thread(target=work, daemon=True).start()

    def _poll(self):
        self.after(100, self._poll)
        while not self.jobs.empty():
            what, value = self.jobs.get()
            if what == 'note':
                self.say(value)
                continue
            self.busy = False
            self.button.state(['!disabled'])
            if what == 'failed':
                self.say(value, 'bad')
            else:
                self._show(value)

    # ---- reporte

    def say(self, text, level=''):
        self.note.configure(text=text, foreground=COLOR[level or 'muted'])

    def _show(self, trace):
        self.trace, self.found = trace, trace.summary()
        self.list.delete(*self.list.get_children())
        for i, (level, text, frame) in enumerate(self.found):
            go = '   →' if frame is not None else ''
            self.list.insert('', 'end', str(i), text=f'{MARKS[level]}  {text}{go}', tags=(level,))
        if trace.level != self.session.level:
            self.say('El nivel cambió mientras se simulaba: este reporte es del anterior.', 'warn')
            return
        self.say('En la arena se ve la partida real (espacio: reproducir). Una línea con → lleva a ese momento.')
        self.session.watch(trace)

    def _go(self, _):
        picked = self.list.selection()
        frame = self.found[int(picked[0])][2] if picked else None
        if frame is None:
            return
        if self.trace.level != self.session.level:
            self.say('El nivel cambió desde esta simulación: vuelve a simular para verla.', 'warn')
            return
        if self.session.trace is not self.trace:
            self.session.watch(self.trace)
        self.session.set_frame(min(frame, len(self.trace) - 1))
