"""El panel derecho: la lista de todo lo que hay en el nivel y los campos de lo seleccionado."""
import tkinter as tk
from tkinter import ttk

from . import forms, schema
from .poses import in_phase, variant
from .schema import LevelError, get
from .theme import COLOR

HINTS = {
    'hitboxes': 'Sin claves es fija. Con claves, la posición y el tamaño salen de ellas: arrastrar la caja mueve el '
                'clip entero y arrastrar un punto celeste mueve solo esa clave.',
    'keys': 'La forma va con «Hacia la siguiente» hasta la próxima clave. Para un círculo solo cuenta el radio.',
    'moves': 'Viaja a un punto fijo de la arena. Un movimiento nuevo corta al que esté en curso.',
    'platforms': 'Va y viene entre los dos puntos. «Manual»: espera en el inicio a que un interruptor la mueva.',
    'triggers': '«Manual»: no dispara a su hora, solo cuando lo elige un grupo.',
    'groups': 'Cada vez elige uno de sus disparadores, escritos por número: 0, 2, 2. Repetir uno lo hace salir más.',
    'beams': 'Primero avisa sin dañar y luego daña. Si apunta al jugador, el ángulo se suma a esa dirección.',
    'minions': 'El recuadro punteado es donde aparece. Sin ninguna fase marcada solo sale en oleadas.',
    'routes': 'Doble clic en la arena: agrega un punto, o quita el que tocas. Arrastra la línea para mover la ruta entera. '
              'Una vuelta o un ocho llevan dos puntos: su centro y sus radios.',
    'waves': 'Suelta varios esbirros de la misma ficha, uno tras otro. Sin ruta, se mueven como dice su ficha.',
    'rides': 'El jefe recorre una ruta hasta que empiece otro recorrido o un movimiento.',
    'guns': 'Los esbirros de esa ficha disparan desde donde están. Marca el disparador como «Manual» para que el jefe no '
            'lo use también.',
    'flight': 'En avión no cuentan las plataformas ni el foso, y la arena es el marco del que no se sale.',
    'boss': 'Su cuerpo recibe las balas mientras ninguna caja del nivel las reciba.'}


class Inspector(ttk.Frame):
    def __init__(self, parent, session, on_message):
        super().__init__(parent, padding=(12, 10))
        self.session, self.message = session, on_message
        self._built, self._listed, self.form = None, None, None
        top = ttk.Frame(self)
        top.pack(fill='x')
        self.add_menu(top).pack(side='left')
        self.copy = ttk.Button(top, text='Duplicar', command=lambda: self.run(session.duplicate))
        self.copy.pack(side='left', padx=6)
        self.remove = ttk.Button(top, text='Borrar', command=lambda: self.run(session.delete))
        self.remove.pack(side='left')
        box = ttk.Frame(self)
        box.pack(fill='x', pady=(10, 8))
        self.tree = ttk.Treeview(box, show='tree', height=11, selectmode='browse')
        bar = ttk.Scrollbar(box, command=self.tree.yview)
        self.tree.configure(yscrollcommand=bar.set)
        self.tree.column('#0', width=300)
        self.tree.tag_configure('away', foreground='#6b7f9e')
        self.tree.pack(side='left', fill='both', expand=True)
        bar.pack(side='right', fill='y')
        self.tree.bind('<<TreeviewSelect>>', self._chosen)
        self.title = ttk.Label(self, style='Head.TLabel')
        self.title.pack(fill='x')
        self.hint = ttk.Label(self, style='Hint.TLabel', wraplength=330, justify='left')
        self.hint.pack(fill='x', pady=(2, 4))
        self.error = ttk.Label(self, style='Bad.TLabel', wraplength=330, justify='left')
        self.error.pack(fill='x')
        self._scroller()
        session.listen(self._told)
        self._told(('level', 'select'))

    def add_menu(self, parent):
        button = ttk.Menubutton(parent, text='+ Añadir')
        menu = tk.Menu(button, tearoff=False)
        button.configure(menu=menu)
        for table, name in schema.TITLES.items():
            if table in schema.TABLES:
                menu.add_command(label=name if table != 'keys' else 'Clave a la caja elegida (en este instante)',
                                 command=lambda table=table: self.run(lambda: self.session.add(table)))
        return button

    def run(self, action):
        """Una orden que puede no poderse: el motivo va a la barra de estado."""
        try:
            action()
            self.message('')
        except LevelError as e:
            self.message(str(e), bad=True)

    # ---- zona con desplazamiento para los campos

    def _scroller(self):
        self.view = tk.Canvas(self, bg=COLOR['card'], highlightthickness=0, width=330)
        bar = ttk.Scrollbar(self, command=self.view.yview)
        self.view.configure(yscrollcommand=bar.set)
        bar.pack(side='right', fill='y')
        self.view.pack(side='left', fill='both', expand=True)
        self.inside = ttk.Frame(self.view)
        item = self.view.create_window(0, 0, window=self.inside, anchor='nw')
        self.inside.bind('<Configure>', lambda e: self.view.configure(scrollregion=self.view.bbox('all')))
        self.view.bind('<Configure>', lambda e: self.view.itemconfigure(item, width=e.width - 8))

    def _roll(self, turn):
        if self.inside.winfo_height() > self.view.winfo_height():
            self.view.yview_scroll(-2 if turn > 0 else 2, 'units')

    def _roll_all(self, widget):
        """La rueda desplaza el panel desde cualquiera de sus controles."""
        if widget.winfo_class() != 'TCombobox':
            widget.bind('<MouseWheel>', lambda e: self._roll(e.delta))
            widget.bind('<Button-4>', lambda e: self._roll(1))
            widget.bind('<Button-5>', lambda e: self._roll(-1))
        for child in widget.winfo_children():
            self._roll_all(child)

    # ---- lista

    def _rows(self):
        """[(ruta, texto, existe en esta fase)] en el orden de la lista."""
        level, ph = self.session.level, self.session.ph
        rows = [((), 'Nivel (semilla y dificultades)', True), (('arena',), 'Arena', True), (('boss',), 'Jefe', True),
                (('flight',), 'Avión' if level.get('flight', {}).get('on') else 'Avión (nivel de tierra)', True)]
        for table in schema.PLURALS:
            for i, el in enumerate(level.get(table, [])):
                rows.append(((table, i), self._describe((table, i), el), in_phase(el, ph)))
                rows += [((table, i, 'keys', k), f'Clave {k}  ·  {key.get("t", 0):g} s', in_phase(el, ph))
                         for k, key in enumerate(el.get('keys', []))]
        return rows

    @staticmethod
    def _describe(ref, el):
        if ref[0] in ('routes', 'waves', 'guns', 'rides'):
            what = {'routes': lambda: f'{len(el.get("points", []))} puntos',
                    'waves': lambda: f'{el.get("count", 1)} del esbirro {el.get("minion", 0)}',
                    'rides': lambda: f'ruta {el.get("route", 0)}',
                    'guns': lambda: f'esbirro {el.get("minion", 0)} lanza el disparador {el.get("trigger", 0)}'}[ref[0]]()
            kind = ''
        else:
            what = el.get('_nombre', '')
            kind = el.get('kind') or el.get('role') or (variant(el['motion'])[0] if 'motion' in el else '')
        phases = el.get('phases', 'all')
        what = el.get('_nombre') or what
        where = 'todas las fases' if phases == 'all' else 'fase ' + (', '.join(map(str, phases)) or 'ninguna')
        where = '' if ref[0] in ('routes', 'guns') else where
        return '  ·  '.join(filter(None, (schema.title(ref), what, schema.WORDS.get(kind, kind), where)))

    def _list(self):
        rows = self._rows()
        if rows == self._listed:
            return
        self._listed = rows
        opened = {i for i in self.tree.get_children('') if self.tree.item(i, 'open')}
        self.tree.delete(*self.tree.get_children(''))
        self.refs = {}
        for ref, text, here in rows:
            name = '/'.join(map(str, ref)) or 'nivel'
            self.refs[name] = ref
            parent = '/'.join(map(str, ref[:2])) if len(ref) == 4 else ''
            self.tree.insert(parent, 'end', name, text=text, tags=() if here else ('away',), open=name in opened)

    def _chosen(self, _):
        picked = self.tree.selection()
        if picked and self.refs[picked[0]] != self.session.sel:
            self.session.select(self.refs[picked[0]])

    # ---- campos

    def _told(self, what):
        s = self.session
        if what == ('time',):
            return
        self._list()
        name = '/'.join(map(str, s.sel)) or 'nivel'
        if self.tree.selection() != (name,):
            self.tree.selection_set(name)
            self.tree.see(name)
        for b in (self.copy, self.remove):
            b.state(['!disabled' if s.can_copy() else 'disabled'])
        el = get(s.level, s.sel)
        built = s.sel, forms.shape_of(schema.struct_of(s.sel), el), bool(el.get('keys'))
        if built == self._built:
            self.form.refresh()
            return
        self._built, ref = built, s.sel
        for w in self.inside.winfo_children():
            w.destroy()
        self.title.configure(text=schema.title(ref))
        self.hint.configure(text=HINTS.get(schema.table_of(ref), ''))
        self.error.configure(text='')
        self.form = forms.Form(self.inside, schema.fields(ref, el), lambda: get(s.level, ref),
                               lambda n, value: s.set(n, value, ref), lambda text: self.error.configure(text=text),
                               schema.table_of(ref), lambda n: schema.choices(s.level, schema.table_of(ref), n))
        self._name_row(ref)
        self.form.pack(fill='x')
        self._roll_all(self.inside)
        self._roll_all(self.view)
        self.view.yview_moveto(0)

    def _name_row(self, ref):
        """El nombre es solo para quien edita (y para arte.json): el juego no lo ve."""
        if len(ref) != 2:
            return
        s, row = self.session, ttk.Frame(self.inside)
        ttk.Label(row, text='Nombre').pack(side='left', padx=(0, 10))
        var = tk.StringVar(value=schema.name_of(s.level, ref))
        entry = ttk.Entry(row, textvariable=var)
        entry.pack(side='left', fill='x', expand=True)
        for event in ('<Return>', '<FocusOut>'):
            entry.bind(event, lambda e: s.doc.exists(ref) and self.run(lambda: s.rename(ref, var.get().strip())))
        row.pack(fill='x', pady=(2, 6))
