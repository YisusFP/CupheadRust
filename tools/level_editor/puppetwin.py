"""La ventana de titeres: las piezas de cada uno, sus clips y sus claves, sobre el dibujo de verdad."""
import tkinter as tk
from tkinter import messagebox, simpledialog, ttk

from .. import charte
from . import puppets
from .puppetdoc import PuppetDoc
from .puppetview import PuppetView, choose_sprite
from .schema import LevelError, show, tidy
from .theme import COLOR, CYAN, YELLOW

REST = '(pose de reposo)'
NAMES = {'x': 'x', 'y': 'y', 'rot': 'Giro (°)', 'sx': 'Ancho ×', 'sy': 'Alto ×', 'alpha': 'Opacidad', 'z': 'Orden (z)'}
HELP = ('Mover y Girar cambian la pieza elegida; lo que cuelga de ella la sigue. En la pose de reposo se arma el títere; '
        'con un clip elegido, cada cambio pone una clave en ese instante. Pivote: el punto por donde cuelga y gira.')


class PuppetWindow(tk.Toplevel):
    def __init__(self, win, path, level, on_save):
        super().__init__(win, bg=COLOR['bg'])
        self.doc, self.on_save = PuppetDoc(path, level), on_save
        self.rig, self.part, self.clip, self.t, self.playing = next(iter(self.doc.art.rig_ids), None), None, None, 0.0, False
        if not self.rig:
            self.destroy()
            raise LevelError('Este arte.json todavía no tiene títeres')
        self.title(f'Títeres — {self.doc.path}')
        self.geometry('1180x760')
        self.protocol('WM_DELETE_WINDOW', self.close)
        self.mode = tk.StringVar(value='mover')
        self._top()
        self.note = ttk.Label(self, style='Bar.TLabel', padding=(10, 5))
        self.note.pack(side='bottom', fill='x')
        self._timebar()
        self._side()
        self.view = PuppetView(self, self)
        self.view.pack(side='left', fill='both', expand=True)
        for keys, fn in (('<Control-s>', self.save), ('<Control-z>', self.undo), ('<Control-y>', self.redo),
                         ('<Delete>', self.drop_key), ('<space>', self.play)):
            self.bind(keys, lambda e, fn=fn: None if e.widget.winfo_class() in ('TEntry', 'TCombobox') else fn())
        self.show_rig(self.rig)

    # ---- controles

    def _button(self, parent, text, fn, style='TButton', **pack):
        b = ttk.Button(parent, text=text, command=lambda: self.run(fn), style=style, takefocus=False)
        b.pack(side='left', **{'padx': 2, **pack})
        return b

    def _top(self):
        bar = ttk.Frame(self, style='Bar.TFrame', padding=(8, 6))
        bar.pack(fill='x')
        ttk.Label(bar, text='Títere', style='Bar.TLabel').pack(side='left', padx=(2, 6))
        self.rigs = ttk.Combobox(bar, state='readonly', width=18)
        self.rigs.pack(side='left')
        self.rigs.bind('<<ComboboxSelected>>', lambda e: self.show_rig(self.rigs.get()))
        self._button(bar, '+ Títere', self.new_rig, 'Bar.TButton')
        for text, value in (('Mover', 'mover'), ('Girar', 'girar'), ('Pivote', 'pivote')):
            ttk.Radiobutton(bar, text=text, value=value, variable=self.mode, style='Phase.Toolbutton',
                            takefocus=False).pack(side='left', padx=(10 if value == 'mover' else 2, 0))
        self.bones = tk.BooleanVar(value=True)
        ttk.Checkbutton(bar, text='Uniones', variable=self.bones, style='Bar.TCheckbutton', takefocus=False,
                        command=self.redraw).pack(side='left', padx=10)
        self._button(bar, 'Encuadrar', lambda: (self.view.fit(), self.redraw()), 'Bar.TButton')
        self._button(bar, '↶', self.undo, 'Bar.TButton')
        self._button(bar, '↷', self.redo, 'Bar.TButton')
        ttk.Button(bar, text='Guardar', style='Accent.TButton', command=self.save, takefocus=False).pack(side='right')

    def _timebar(self):
        box = ttk.Frame(self, style='Bar.TFrame', padding=(8, 6))
        box.pack(side='bottom', fill='x')
        row = ttk.Frame(box, style='Bar.TFrame')
        row.pack(fill='x')
        ttk.Label(row, text='Clip', style='Bar.TLabel').pack(side='left', padx=(2, 6))
        self.clips = ttk.Combobox(row, state='readonly', width=20)
        self.clips.pack(side='left')
        self.clips.bind('<<ComboboxSelected>>', lambda e: self.show_clip(self.clips.get()))
        self._button(row, '+ Clip', self.new_clip, 'Bar.TButton')
        self.play_button = self._button(row, '▶ Reproducir', self.play, padx=(10, 2))
        ttk.Label(row, text='Dura (s)', style='Bar.TLabel').pack(side='left', padx=(12, 6))
        self.length = tk.StringVar()
        entry = ttk.Entry(row, textvariable=self.length, width=7)
        entry.pack(side='left')
        for event in ('<Return>', '<FocusOut>'):
            entry.bind(event, lambda e: self.run(self._set_secs))
        self.loop = tk.BooleanVar()
        ttk.Checkbutton(row, text='En bucle', variable=self.loop, style='Bar.TCheckbutton', takefocus=False,
                        command=lambda: self.run(self._set_loop)).pack(side='left', padx=10)
        self._button(row, 'Borrar clave', self.drop_key, 'Bar.TButton')
        self.clock = ttk.Label(row, style='Time.TLabel')
        self.clock.pack(side='right')
        self.track = tk.Canvas(box, height=44, bg=COLOR['field'], highlightthickness=0)
        self.track.pack(fill='x', pady=(6, 0))
        for event in ('<Button-1>', '<B1-Motion>'):
            self.track.bind(event, self._scrub)
        self.track.bind('<Configure>', lambda e: self._ticks())

    def _side(self):
        side = ttk.Frame(self, padding=(10, 8), width=310)
        side.pack(side='right', fill='y')
        row = ttk.Frame(side)
        row.pack(fill='x')
        self._button(row, '+ Pieza', self.new_part)
        self._button(row, 'Quitar', self.delete_part)
        self.tree = ttk.Treeview(side, show='tree', height=6, selectmode='browse')
        self.tree.bind('<<TreeviewSelect>>', lambda e: self.tree.selection() and self.pick(self.tree.selection()[0]))
        form = ttk.Frame(side)
        ttk.Label(side, text=HELP, style='Hint.TLabel', wraplength=290,
                  justify='left').pack(side='bottom', fill='x', pady=(8, 0))
        form.pack(side='bottom', fill='x')
        self.tree.pack(fill='both', expand=True, pady=8)
        form.columnconfigure(1, weight=1)
        self.values = {}
        for i, (prop, text) in enumerate(NAMES.items()):
            ttk.Label(form, text=text).grid(row=i, column=0, sticky='w', padx=(0, 10), pady=2)
            var = tk.StringVar()
            entry = ttk.Entry(form, textvariable=var, width=12)
            entry.grid(row=i, column=1, sticky='ew', pady=2)
            for event in ('<Return>', '<FocusOut>'):
                entry.bind(event, lambda e, prop=prop: self.run(lambda: self._typed(prop)))
            self.values[prop] = var
        self.parent, self.sprite = (self._combo(form, len(NAMES) + i, text, fn) for i, (text, fn) in enumerate(
            (('Cuelga de', self._hang), ('Dibujo', self._dress))))

    def _combo(self, form, row, text, fn):
        ttk.Label(form, text=text).grid(row=row, column=0, sticky='w', padx=(0, 10), pady=2)
        combo = ttk.Combobox(form, state='readonly', width=16)
        combo.grid(row=row, column=1, sticky='ew', pady=2)
        combo.bind('<<ComboboxSelected>>', lambda e: self.run(lambda: fn(combo.get())))
        return combo

    # ---- que se ve

    def pose(self):
        return self.doc.pose(self.rig, self.clip, self.t)

    def index(self):
        return self.doc.art.part_ids[self.doc.art.rig_ids[self.rig]][self.part]

    def can_move(self):
        if not self.doc.editable(self.rig) and self.mode.get() != 'pivote':
            self.say('Este títere es un solo dibujo: solo se le cambia el pivote')
            return False
        return True

    def show_rig(self, name, part=None):
        self.rig, self.t, self.playing = name, 0.0, False
        parts = [n for n, _ in self.doc.parts(name)]
        self.part = part if part in parts else parts[-1 if len(parts) == 1 else 0]
        self.clip = None
        self.told(fit=True)

    def show_clip(self, name):
        self.clip, self.t = None if name == REST else name, 0.0
        self.told()

    def pick(self, part):
        if part and part != self.part:
            self.part = part
            self.told()

    def told(self, fit=False):
        """Algo cambio: vuelve a llenar los controles."""
        doc = self.doc
        self.rigs.configure(values=[n for n in doc.art.rig_ids if not n.startswith('capa:')])
        self.rigs.set(self.rig)
        parts = doc.parts(self.rig)
        names = [n for n, _ in parts]
        self.part = self.part if self.part in names else names[0]
        self.clip = self.clip if self.clip in doc.clips(self.rig) else None
        self.clips.configure(values=[REST, *doc.clips(self.rig)])
        self.clips.set(self.clip or REST)
        self.length.set(show(tidy(doc.secs(self.rig, self.clip), 3)) if self.clip else '')
        spec = doc.rig(self.rig).get('clips', {}).get(self.clip, {}) if self.clip else {}
        self.loop.set(spec.get('loop', True) if self.clip else False)
        self.tree.delete(*self.tree.get_children(''))
        for n, up in parts:
            self.tree.insert(up or '', 'end', n, text=n, open=True)
        self.tree.selection_set(self.part)
        self.tree.see(self.part)
        self.parent.configure(values=['(nadie)', *(n for n in names if n != self.part)])
        self.parent.set(dict(parts)[self.part] or '(nadie)')
        self.sprite.configure(values=['(ninguno)', *doc.art.files])
        self.title(f'{"● " if doc.dirty else ""}Títeres — {doc.path}')
        if fit:
            self.view.fit()
        self.redraw()

    def redraw(self):
        self.view.bones = self.bones.get()
        self.view.redraw()
        v = self.pose()[self.index()]
        for prop, var in self.values.items():
            var.set(show(tidy(v[charte.PROPS.index(prop)], 3)))
        n = int(v[puppets.SPRITE])
        self.sprite.set(self.doc.art.sprites[n]['name'] if n != charte.NO_SPRITE else '(ninguno)')
        self.clock.configure(text=f'{self.t:.2f} s' if self.clip else 'reposo')
        self.play_button.configure(text='⏸ Pausa' if self.playing else '▶ Reproducir')
        self._ticks()

    def _ticks(self):
        c, w = self.track, self.track.winfo_width()
        c.delete('all')
        secs = self.doc.secs(self.rig, self.clip) if self.clip else 0
        if secs <= 0:
            c.create_text(10, 22, anchor='w', fill=COLOR['muted'],
                          text='Un clip sin duración: escribe cuánto dura' if self.clip else
                          'Elige un clip para ver sus claves')
            return
        at = lambda t: 12 + t / secs * (w - 24)  # noqa: E731
        c.create_line(12, 22, w - 12, 22, fill=COLOR['line'])
        for t in self.doc.times(self.rig, self.clip):
            c.create_line(at(t), 16, at(t), 28, fill=COLOR['muted'])
        for t in self.doc.times(self.rig, self.clip, self.part):
            x = at(t)
            c.create_polygon(x, 13, x + 6, 22, x, 31, x - 6, 22, fill=CYAN)
        c.create_line(at(self.t), 2, at(self.t), 42, fill=YELLOW, width=2)

    def _scrub(self, e):
        if not self.clip:
            return
        secs, w = self.doc.secs(self.rig, self.clip), self.track.winfo_width()
        t = min(max((e.x - 12) / max(w - 24, 1), 0), 1) * secs
        near = min(self.doc.times(self.rig, self.clip, self.part), key=lambda k: abs(k - t), default=None)
        if near is not None and abs(near - t) * (w - 24) < 6 * secs:  # se pega a las claves
            t = near
        self.t, self.playing = tidy(t), False
        self.redraw()

    def play(self):
        if not self.clip:
            raise LevelError('Elige un clip para reproducirlo')
        self.playing = not self.playing
        if self.playing:
            self.after(33, self._tick)
        self.redraw()

    def _tick(self):
        if not self.playing or not self.winfo_exists():
            return
        secs = self.doc.secs(self.rig, self.clip)
        self.t = (self.t + 0.033) % secs if secs > 0 else 0
        self.redraw()
        self.after(33, self._tick)

    # ---- ordenes

    def say(self, text, bad=False):
        self.note.configure(text=text, foreground=COLOR['bad' if bad else 'muted'])

    def run(self, action):
        try:
            action()
            self.say('')
            self.told()
        except (LevelError, OSError) as e:
            self.say(str(e), True)

    def put(self, values, dragging=False):
        try:
            self.doc.put(self.rig, self.part, values, self.clip, self.t, 'arrastre' if dragging else None)
            self.redraw()
        except LevelError as e:
            self.say(str(e), True)

    def move_pivot(self, u, v):
        try:
            self.doc.pivot(self.rig, self.part, self.pose(), u, v, 'arrastre')
            self.redraw()
        except LevelError as e:
            self.say(str(e), True)

    def settle(self):
        self.doc.settle()
        self.told()

    def _typed(self, prop):
        text, now = self.values[prop].get().replace(',', '.'), self.pose()[self.index()][charte.PROPS.index(prop)]
        try:
            v = float(text)
        except ValueError:
            raise LevelError(f'"{text}" no es un número') from None
        if abs(v - now) < 6e-4:
            return
        if prop == 'z':  # el orden es de la pieza, no de un instante
            self.doc.change(lambda d: self.doc._part(d, self.rig, self.part).update(z=int(v)))
        else:
            self.doc.put(self.rig, self.part, {prop: v}, self.clip, self.t)

    def _hang(self, name):
        self.doc.hang(self.rig, self.part, None if name == '(nadie)' else name)

    def _dress(self, name):
        def action(data):
            p = self.doc._part(data, self.rig, self.part)
            p.setdefault('name', self.part)
            p.pop('sprite', None)
            if name != '(ninguno)':
                p['sprite'] = name
        self.doc.change(action)

    def _set_loop(self):
        if self.clip:
            self.doc.set_clip(self.rig, self.clip, loop=self.loop.get())

    def _set_secs(self):
        if self.clip and self.length.get().strip():
            try:
                secs = float(self.length.get().replace(',', '.'))
            except ValueError:
                raise LevelError('La duración debe ser un número') from None
            if abs(secs - self.doc.secs(self.rig, self.clip)) > 1e-3:
                self.doc.set_clip(self.rig, self.clip, secs=tidy(secs, 3))

    def new_part(self):
        self.doc.look()
        sprite = choose_sprite(self, self.doc.art, 'Añadir pieza', f'Colgar de «{self.part}»')
        if sprite:
            self.part = self.doc.add_part(self.rig, sprite, self.part)

    def delete_part(self):
        self.doc.delete_part(self.rig, self.part)

    def new_rig(self):
        self.doc.look()
        name = simpledialog.askstring('Títere nuevo', 'Nombre del títere:', parent=self)
        sprite = name and choose_sprite(self, self.doc.art, 'Títere nuevo', 'Su primera pieza')
        if sprite:
            self.rig = self.doc.add_rig(name, sprite)
            self.part, self.clip = None, None

    def new_clip(self):
        name = simpledialog.askstring('Clip nuevo', 'Nombre del clip:', parent=self)
        if name:
            like = self.clip if self.clip and messagebox.askyesno('Clip nuevo', f'¿Empezar con una copia de «{self.clip}»?',
                                                                  parent=self) else None
            self.clip, self.t = self.doc.add_clip(self.rig, name, like=like), 0.0

    def drop_key(self):
        if self.clip:
            self.doc.drop_keys(self.rig, self.clip, self.part, self.t)
            self.told()

    def undo(self):
        self.doc.undo()
        self.rig = self.rig if self.rig in self.doc.art.rig_ids else next(iter(self.doc.art.rig_ids))
        self.told()

    def redo(self):
        self.doc.redo()
        self.told()

    def save(self):
        def action():
            self.doc.save()
            self.on_save()
        self.run(action)

    def close(self):
        if self.doc.dirty:
            answer = messagebox.askyesnocancel('Cambios sin guardar', '¿Guardar los cambios de los títeres?', parent=self)
            if answer is None:
                return
            if answer:
                self.save()
        self.playing = False
        self.destroy()
