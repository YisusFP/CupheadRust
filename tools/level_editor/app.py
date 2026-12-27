"""La ventana del editor: barra de archivo, arena, linea de tiempo e inspector."""
import sys
import tkinter as tk
from pathlib import Path
from tkinter import filedialog, messagebox, ttk

from . import package, play, theme
from .canvas import ArenaView
from .inspector import Inspector
from .model import Document
from .painter import NEED, Image
from .puppetwin import PuppetWindow
from .session import Session, ref_in
from .simpanel import SimPanel
from .simulate import DIFFICULTIES
from .timeline import Timeline

JSON, CHLVL = ('Nivel para editar', '*.json'), ('Nivel del juego', '*.chlvl')
HELP = ('Arrastra para mover  ·  rueda: zoom  ·  botón derecho: desplazar  ·  Alt+clic: lo de abajo  ·  '
        'espacio: reproducir')
TYPING = {'Entry', 'TEntry', 'TCombobox', 'TSpinbox'}


class App:
    def __init__(self, win, doc=None):
        self.win, self.session, self.sim, self.game, self.puppets = win, Session(doc), None, None, None
        theme.setup(win)
        win.title('Editor de niveles')
        win.geometry(f'{min(1480, win.winfo_screenwidth() - 40)}x{min(900, win.winfo_screenheight() - 90)}')
        win.minsize(1050, 640)
        self._toolbar()
        self._status()
        main = ttk.Frame(win)
        main.pack(fill='both', expand=True)
        self.inspector = Inspector(main, self.session, self.say)
        self.inspector.pack(side='right', fill='y')
        left = ttk.Frame(main)
        left.pack(side='left', fill='both', expand=True)
        self._view_bar(left)
        split = ttk.PanedWindow(left, orient='vertical')
        split.pack(fill='both', expand=True)
        self.arena = ArenaView(split, self.session, lambda text: self.where.configure(text=text))
        self.timeline = Timeline(split, self.session)
        split.add(self.arena, weight=4)
        split.add(self.timeline, weight=1)
        self._keys()
        self.session.listen(self._told)
        win.protocol('WM_DELETE_WINDOW', self.close)
        self._told(('level',))
        self.say('')
        win.after(700, self._watch_art)

    # ---- barras

    def _toolbar(self):
        bar = ttk.Frame(self.win, style='Bar.TFrame', padding=(8, 6))
        bar.pack(fill='x')

        def button(text, command, gap=0, style='Bar.TButton'):
            b = ttk.Button(bar, text=text, command=command, style=style, takefocus=False)
            b.pack(side='left', padx=(gap, 2))
            return b
        fresh = ttk.Menubutton(bar, text='Nuevo', takefocus=False)
        menu = tk.Menu(fresh, tearoff=False)
        menu.add_command(label='Nivel de tierra', command=self.new)
        menu.add_command(label='Nivel de avión con sprites… (plantilla)', command=lambda: self.new_from('avion'))
        fresh.configure(menu=menu)
        fresh.pack(side='left', padx=(0, 2))
        button('Abrir…', self.open)
        button('Guardar', self.save)
        button('Guardar como…', self.save_as)
        button('Exportar .chlvl…', self.export, 10, 'Accent.TButton')
        button('Títeres…', self.open_puppets, 8)
        button('Validar', self.validate, 4)
        button('Simular (motor Rust)', self.simulate, 4)
        self.undo_button = button('↶ Deshacer', self.undo, 14)
        self.redo_button = button('↷ Rehacer', self.redo)

    def _view_bar(self, parent):
        """Lo que cambia como se ve la arena, no el nivel, y el boton para jugarlo."""
        bar = ttk.Frame(parent, style='Bar.TFrame', padding=(8, 0, 8, 5))
        bar.pack(fill='x')
        ttk.Button(bar, text='Encuadrar', command=lambda: self.arena.fit(), style='Bar.TButton',
                   takefocus=False).pack(side='left')
        self.snap, self.reach = tk.BooleanVar(value=self.session.snap), tk.BooleanVar(value=self.session.reach)

        def check(text, var):
            ttk.Checkbutton(bar, text=text, variable=var, command=self._view, style='Bar.TCheckbutton',
                            takefocus=False).pack(side='left', padx=(12, 6))
        self.sprites = tk.BooleanVar(value=self.session.sprites)
        check('Sprites', self.sprites)
        check('Cuadrícula', self.snap)
        self.grid_size = tk.StringVar(value=str(self.session.grid))
        ttk.Spinbox(bar, values=(5, 10, 20, 25, 50, 100), width=4, textvariable=self.grid_size, state='readonly',
                    command=self._view, takefocus=False).pack(side='left')
        check('Alcance de salto', self.reach)
        ttk.Button(bar, text='▶ Jugar', command=self.play, style='Accent.TButton',
                   takefocus=False).pack(side='right')
        self.difficulty = ttk.Combobox(bar, state='readonly', values=list(DIFFICULTIES.values()), width=8,
                                       takefocus=False)
        self.difficulty.current(list(DIFFICULTIES).index('regular'))
        self.difficulty.bind('<<ComboboxSelected>>', lambda e: self.arena.focus_set())
        self.difficulty.pack(side='right', padx=(0, 6))

    def _status(self):
        bar = ttk.Frame(self.win, style='Bar.TFrame', padding=(10, 4))
        bar.pack(side='bottom', fill='x')
        self.where = ttk.Label(bar, style='Bar.TLabel', width=20)
        self.where.pack(side='left')
        self.health = ttk.Label(bar, style='Bar.TLabel', cursor='hand2')
        self.health.pack(side='right')
        self.note = ttk.Label(bar, style='Bar.TLabel')
        self.note.pack(side='left', padx=10)
        self.health.bind('<Button-1>', lambda e: self.validate())

    def _keys(self):
        actions = {'n': self.new, 'o': self.open, 's': self.save, 'e': self.export, 'z': self.undo, 'y': self.redo,
                   'd': lambda: self.inspector.run(self.session.duplicate)}
        shifted = {'s': self.save_as, 'z': self.redo}

        def control(e):  # la letra sin mayusculas: Bloq Mayus no debe convertir deshacer en rehacer
            action = (shifted if e.state & 1 else actions).get(e.keysym.lower())
            if action and not e.state & 0x20000:  # AltGr llega como Ctrl+Alt
                action()
        self.win.bind('<Control-Key>', control)
        self.win.bind('<F5>', lambda e: self.play())
        self.win.bind('<Delete>', self._unless_typing(lambda: self.inspector.run(self.session.delete)))
        self.win.bind('<space>', self._unless_typing(self.session.toggle_play))
        self.win.bind('<Home>', self._unless_typing(lambda: self.session.set_time(0)))

    def _unless_typing(self, action):
        def run(e):
            if e.widget.winfo_class() not in TYPING | {'TButton', 'TCheckbutton', 'TMenubutton', 'TRadiobutton'}:
                action()
        return run

    def say(self, text, bad=False):
        self.note.configure(text=text or HELP, foreground=theme.COLOR['bad' if bad else 'muted'])

    def _view(self):
        s = self.session
        s.snap, s.grid, s.reach = self.snap.get(), int(self.grid_size.get()), self.reach.get()
        s.sprites = self.sprites.get()
        self.arena.redraw()
        if s.sprites and not s.file.path:
            self.say('Este nivel no tiene dibujos: van en un arte.json junto al nivel (docs/NIVELES_CUSTOM.md)')
        elif s.reach and s.level.get('flight', {}).get('on'):
            self.say('El alcance de salto es de los niveles de tierra')
        elif s.reach:
            self.say('El alcance no se dibuja al ver una simulación' if s.trace else
                     'Arrastra al jugador (recuadro punteado) para ver a dónde llega desde ahí')

    def _told(self, what):
        if 'level' not in what:
            return
        doc = self.session.doc
        name = doc.path.name if doc.path else 'sin guardar'
        self.win.title(f'{"● " if doc.dirty else ""}{name} — Editor de niveles')
        self.undo_button.state(['!disabled' if doc.can_undo else 'disabled'])
        self.redo_button.state(['!disabled' if doc.can_redo else 'disabled'])
        errors, warnings, size = package.check(doc)
        if errors:
            text, color = 'No se puede exportar', 'bad'
        elif warnings:
            text, color = f'{len(warnings)} aviso{"s" * (len(warnings) > 1)}  ·  {size} bytes', 'warn'
        else:
            text, color = f'Nivel correcto  ·  {size} bytes', 'ok'
        self.health.configure(text=text, foreground=theme.COLOR[color])

    # ---- archivo

    def _settled(self):
        """Lo que se este escribiendo cuenta antes de guardar o de cambiar de nivel."""
        self.arena.focus_set()
        self.win.update()

    def _keep(self):
        """Pregunta por los cambios sin guardar. False = no seguir."""
        self._settled()
        if not self.session.doc.dirty:
            return True
        answer = messagebox.askyesnocancel('Cambios sin guardar', '¿Guardar los cambios de este nivel?',
                                           parent=self.win)
        return answer is False or bool(answer and self.save())

    def _try(self, what, action):
        """Una operacion de archivo: si falla, dice por que y devuelve None."""
        try:
            return action()
        except (OSError, ValueError) as e:
            messagebox.showerror(what, str(e), parent=self.win)

    def new(self):
        if self._keep():
            self._show(Document())

    def new_from(self, template):
        """Un nivel nuevo con sus dibujos, copiado de una plantilla a la carpeta que se elija."""
        if not self._keep():
            return
        folder = filedialog.askdirectory(parent=self.win, title='Carpeta (vacía) para el nivel nuevo', mustexist=False)
        path = folder and self._try('No se pudo crear', lambda: package.start(template, folder))
        doc = path and self._try('No se pudo abrir', lambda: Document.open(path))
        if doc:
            self._show(doc)
            self.say(f'Nivel nuevo en {folder}: cambia lo que quieras; los dibujos están en sprites/')

    def open_puppets(self):
        """La ventana donde se arman y se animan los titeres del arte.json."""
        s = self.session
        if not s.file.path:
            messagebox.showinfo('Títeres', 'Este nivel no tiene dibujos todavía.\n\nVan en un arte.json junto al nivel '
                                'guardado. Lo más fácil es empezar con Nuevo → Nivel de avión con sprites.', parent=self.win)
        elif self.puppets and self.puppets.winfo_exists():
            self.puppets.lift()
        else:
            self.puppets = self._try('No se pudo abrir arte.json', lambda: PuppetWindow(
                self.win, s.file.path, s.level, lambda: s.tell('level')))

    def _watch_art(self):
        """Los dibujos y el arte.json se pueden cambiar con otro programa: se vuelven a leer solos."""
        file = self.session.file
        if file.refresh(self.session.level):
            self.say(file.error or 'Dibujos actualizados', bool(file.error))
            self.arena.redraw()
        self.win.after(700, self._watch_art)

    def _show(self, doc):
        self.session.replace(doc)
        self.arena.fit()
        file = self.session.file
        self.say(file.error or (NEED if file.path and not Image else ''), bool(file.error))

    def open(self, path=None):
        if not self._keep():
            return
        path = path or filedialog.askopenfilename(parent=self.win, filetypes=[('Niveles', '*.json *.chlvl')])
        doc = path and self._try('No se pudo abrir', lambda: Document.open(path))
        if doc:
            self._show(doc)
            if doc.path is None:
                self.say('Importado de un .chlvl: al guardar se crea su .json')

    def save(self):
        self._settled()
        return self._save(self.session.doc.path) if self.session.doc.path else self.save_as()

    def save_as(self):
        self._settled()
        path = filedialog.asksaveasfilename(parent=self.win, defaultextension='.json', filetypes=[JSON])
        return bool(path) and self._save(path)

    def _save(self, path):
        done = self._try('No se pudo guardar', lambda: self.session.doc.save(path) or True)
        if done:
            self._told(('level',))
            self.say(f'Guardado en {path}')
        return bool(done)

    def export(self):
        self._settled()
        doc = self.session.doc
        path = filedialog.asksaveasfilename(parent=self.win, defaultextension='.chlvl', filetypes=[CHLVL],
                                            initialfile=doc.path.stem if doc.path else 'nivel')
        made = path and self._try('No se pudo exportar', lambda: package.export(doc, path))
        if made:
            self.say('Exportado: ' + '  y  '.join(f'{p} ({n} bytes)' for p, n in made))

    # ---- editar

    def undo(self):
        label = self.session.undo()
        self.say(f'Deshecho: {label}' if label else 'No hay nada que deshacer')

    def redo(self):
        label = self.session.redo()
        self.say(f'Rehecho: {label}' if label else 'No hay nada que rehacer')

    def validate(self):
        """Lo que dice chlvl.py del nivel; elegir un aviso selecciona su elemento."""
        self._settled()
        errors, warnings, size = package.check(self.session.doc)
        if not errors and not warnings:
            messagebox.showinfo('Validar', f'El nivel es correcto y ocupa {size} bytes.', parent=self.win)
            return
        top = tk.Toplevel(self.win, bg=theme.COLOR['card'], padx=14, pady=12)
        top.title('Validar')
        top.transient(self.win)
        found = [('Error', m) for m in errors] + [('Aviso', m) for m in warnings]
        ttk.Label(top, text='No se puede exportar' if errors else 'Se puede exportar, pero revisa esto',
                  style='Head.TLabel').pack(anchor='w')
        ttk.Label(top, text='Elige una línea para ir a ese elemento.', style='Hint.TLabel').pack(anchor='w')
        tree = ttk.Treeview(top, show='tree', height=min(max(len(found), 4), 16))
        tree.column('#0', width=640)
        for i, (kind, message) in enumerate(found):
            tree.insert('', 'end', str(i), text=f'{kind}: {message}')
        tree.pack(fill='both', expand=True, pady=(6, 0))

        def go(_):
            ref = ref_in(found[int(tree.selection()[0])][1])
            if ref is not None:
                self.session.select(ref)
        tree.bind('<<TreeviewSelect>>', go)
        ttk.Button(top, text='Cerrar', command=top.destroy).pack(anchor='e', pady=(10, 0))

    def simulate(self):
        """Juega el nivel con el motor real, y muestra el reporte y la partida."""
        self._settled()
        if not self.sim:
            self.sim = SimPanel(self.win, self.session)
        self.sim.deiconify()
        self.sim.lift()
        self.sim.start()

    def play(self):
        """Abre el juego de PC con el nivel como esta ahora, guardado o no."""
        self._settled()
        doc = self.session.doc
        if package.check(doc)[0]:
            self.validate()
            return
        if self.game and self.game.running():
            if not messagebox.askyesno('Jugar', 'Ya hay una partida abierta. ¿Cerrarla y abrir el nivel como está '
                                       'ahora?', parent=self.win):
                return
            self.game.stop()
        how = list(DIFFICULTIES)[self.difficulty.current()]
        name = doc.path.stem if doc.path else 'sin guardar'
        old = play.state() == 'viejo'
        self.game = self._try('No se pudo jugar', lambda: play.Game(
            self.session.level, how, name, art=package.art_bytes(doc.path, doc.level)))
        if self.game:
            self.say(f'Jugando en {DIFFICULTIES[how]}: el editor sigue disponible' + (
                f'  ·  el juego es anterior a los últimos cambios del código; si algo falla, corre {play.BUILD}'
                if old else ''))
            self.win.after(500, self._watch, self.game)

    def _watch(self, game, said=None):
        """Pregunta por la partida sin esperarla, hasta que termina o falla."""
        if game is not self.game:
            return
        going, problem = game.running(), game.problem()
        if problem and problem != said:
            self.say(problem, True)
        elif not going and self.note.cget('text').startswith('Jugando'):
            self.say('')
        if going:
            self.win.after(500, self._watch, game, problem)

    def close(self):
        if self._keep():
            self.win.destroy()


def main(argv=None):
    args = sys.argv[1:] if argv is None else argv
    if len(args) > 1 or args[:1] in (['-h'], ['--help']):
        print('Uso: python -m tools.level_editor [nivel.json|nivel.chlvl]')
        return 2 if len(args) > 1 else 0
    try:
        doc = Document.open(Path(args[0])) if args else None
    except (OSError, ValueError) as e:
        print('error:', e, file=sys.stderr)
        return 1
    try:
        import ctypes
        ctypes.windll.shcore.SetProcessDpiAwareness(1)  # Windows: que no se vea borroso
    except (AttributeError, OSError, ImportError):
        pass
    win = tk.Tk()
    App(win, doc)
    win.mainloop()
    return 0
