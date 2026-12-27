"""Un formulario armado a partir de los tipos de chlvl.py: cada tipo de campo tiene su control."""
import tkinter as tk
from tkinter import ttk

from .. import chlvl
from . import schema
from .poses import variant

def shape_of(kind, value):
    """Que controles pide un valor: si cambia hay que rearmar el formulario, si no basta con refrescarlo."""
    if isinstance(kind, chlvl.Enum):
        name, data = variant(value)
        return name, shape_of(kind.variants[name][1], data)
    if isinstance(kind, chlvl.Struct):
        return tuple(shape_of(k, value.get(n, d)) for n, k, d in kind.fields if d is not chlvl.REQUIRED or n in value)
    return ()


class Form(ttk.Frame):
    """Campos de un `Struct`. `read()` da el dict actual y `write(nombre, valor)` lo cambia (LevelError si no sirve)."""

    def __init__(self, parent, fields, read, write, on_error, table='', choices=None):
        super().__init__(parent)
        self.choices = choices or (lambda name: None)  # [(valor, texto)] de un campo que es el numero de otro elemento
        self.table = table  # de que tabla es, para las etiquetas
        self.read, self.write, self.on_error = read, write, on_error
        self._refresh = []
        self.columnconfigure(1, weight=1)
        for row, (name, kind, default) in enumerate(fields):
            self._row(row, name, kind, default)

    def refresh(self):
        for fn in self._refresh:
            fn()

    def _row(self, row, name, kind, default):
        def get():
            return self.read().get(name, default)

        def put(value):
            try:
                self.write(name, value)
                self.on_error('')
                return True
            except chlvl.LevelError as e:
                self.on_error(str(e))
                return False
        label = schema.label(name, self.table)
        if isinstance(kind, chlvl.Bool):
            self._check(self, label, get, put).grid(row=row, column=0, columnspan=2, sticky='w', pady=2)
            return
        ttk.Label(self, text=label).grid(row=row, column=0, sticky='nw', padx=(0, 10), pady=5)
        if isinstance(kind, chlvl.Bits):
            w = self._sounds(get, put) if kind.names else self._phases(get, put, 3 if name.startswith('invuln') else 4)
        elif isinstance(kind, chlvl.Enum):
            w = self._choice(kind, get, put, lambda value: self.write(name, value))
        elif isinstance(kind, chlvl.Struct):
            w = ttk.Frame(self)
            self._inner(w, kind, get, lambda value: self.write(name, value))
        elif isinstance(kind, chlvl.Int) and self.choices(name) is not None:
            w = self._pick(name, get, put)
        else:
            w = self._entry(kind, get, put)
        w.grid(row=row, column=1, sticky='ew', pady=2)

    def _check(self, parent, label, get, put):
        var = tk.BooleanVar(value=get())
        self._refresh.append(lambda: var.set(get()))
        return ttk.Checkbutton(parent, text=label, variable=var, command=lambda: put(var.get()))

    def _entry(self, kind, get, put):
        var = tk.StringVar(value=schema.show(get()))
        entry = ttk.Entry(self, textvariable=var, width=12)

        def commit(_=None):
            if var.get().strip() == schema.show(get()):
                entry.state(['!invalid'])
                return
            try:
                good = put(schema.parse(kind, var.get()))
            except chlvl.LevelError as e:
                self.on_error(str(e))
                good = False
            entry.state(['!invalid' if good else 'invalid'])

        def step(by):
            value = get()
            if isinstance(value, (int, float)):
                put(schema.tidy(value + (by if isinstance(kind, chlvl.Int) or abs(value) >= 10 else by / 10)))
                self.refresh()
            return 'break'

        def refresh():
            var.set(schema.show(get()))
            entry.state(['!invalid'])
        for event in ('<Return>', '<KP_Enter>', '<FocusOut>'):
            entry.bind(event, commit)
        entry.bind('<Escape>', lambda e: refresh())
        for key, by in (('<Up>', 1), ('<Down>', -1), ('<Shift-Up>', 10), ('<Shift-Down>', -10)):
            entry.bind(key, lambda e, by=by: step(by))
        self._refresh.append(refresh)
        return entry

    def _pick(self, name, get, put):
        """El numero de otro elemento, elegido de una lista con sus nombres."""
        combo = ttk.Combobox(self, state='readonly', width=22)

        def refresh():
            options = self.choices(name)
            combo.values = [v for v, _ in options]
            combo.configure(values=[text for _, text in options])
            now = get()
            combo.set(next((text for v, text in options if v == now), f'{now} (no existe)'))

        def commit(_):
            combo.selection_clear()
            put(combo.values[combo.current()])
        combo.bind('<<ComboboxSelected>>', commit)
        for wheel in ('<MouseWheel>', '<Button-4>', '<Button-5>'):
            combo.bind(wheel, lambda e: 'break')
        refresh()
        self._refresh.append(refresh)
        return combo

    def _phases(self, get, put, count):
        """Una casilla por fase. Las que el editor no muestra (de la 4 en adelante) se conservan."""
        frame = ttk.Frame(self)
        bits = [tk.BooleanVar() for _ in range(count)]

        def refresh():
            value = get()
            for i, b in enumerate(bits):
                b.set(value == 'all' or i in value)

        def commit():
            value = get()
            hidden = [] if value == 'all' else [v for v in value if v >= count]
            chosen = [i for i, b in enumerate(bits) if b.get()]
            put('all' if len(chosen) == 4 else chosen + hidden)
        for i, b in enumerate(bits):
            text = f'{i}→{i + 1}' if count == 3 else str(i)
            ttk.Checkbutton(frame, text=text, variable=b, command=commit).pack(side='left', padx=(0, 6))
        refresh()
        self._refresh.append(refresh)
        return frame

    def _sounds(self, get, put):
        button = ttk.Menubutton(self)
        menu = tk.Menu(button, tearoff=False)
        button.configure(menu=menu)
        chosen = {name: tk.BooleanVar() for name in chlvl.SFX}

        def refresh():
            value = get()
            for name, var in chosen.items():
                var.set(value == 'all' or name in value)
            on = [n for n, v in chosen.items() if v.get()]
            button.configure(text=on[0] + (f' y {len(on) - 1} más' if len(on) > 1 else '') if on else 'ninguno')

        def commit():
            put([n for n, v in chosen.items() if v.get()])
            refresh()
        for i, (name, var) in enumerate(chosen.items()):
            menu.add_checkbutton(label=name, variable=var, command=commit, columnbreak=i % 16 == 0 and i > 0)
        refresh()
        self._refresh.append(refresh)
        return button

    def _choice(self, kind, get, put, send):
        """Una lista de variantes y, debajo, los campos de la elegida."""
        frame = ttk.Frame(self)
        names = list(kind.variants)
        combo = ttk.Combobox(frame, state='readonly', values=[schema.WORDS.get(n, n) for n in names], width=16)
        combo.pack(fill='x')

        def refresh():
            combo.current(names.index(variant(get())[0]))

        def commit(_):
            name = names[combo.current()]
            combo.selection_clear()
            old, data = variant(get())
            if name != old:
                keep = {f[0]: data[f[0]] for f in kind.variants[name][1].fields if f[0] in data}
                put({'type': name, **keep} if kind.variants[name][1].fields else name)
        combo.bind('<<ComboboxSelected>>', commit)
        for wheel in ('<MouseWheel>', '<Button-4>', '<Button-5>'):
            combo.bind(wheel, lambda e: 'break')  # la rueda no debe cambiar un valor al pasar por encima
        inner = kind.variants[variant(get())[0]][1]
        if inner.fields:
            self._inner(frame, inner, lambda: variant(get())[1], lambda new: send({'type': variant(get())[0], **new}))
        refresh()
        self._refresh.append(refresh)
        return frame

    def _inner(self, frame, kind, get, send):
        """Los campos de un objeto dentro de otro: cambiar uno manda el objeto completo."""
        form = Form(frame, kind.fields, get, lambda name, value: send({**get(), name: value}), self.on_error,
                    self.table, self.choices)
        form.pack(fill='x', pady=(3, 0))
        self._refresh.append(form.refresh)
