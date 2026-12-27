"""El documento: un nivel (el dict del .json), sus archivos, y deshacer y rehacer. Todo cambio pasa por aqui."""
import copy
import json
import os
from contextlib import contextmanager
from pathlib import Path

from .. import chlvl
from . import flight, poses, schema
from .schema import LevelError, get, tidy

MAX_UNDO = 200


def to_text(level):
    """El .json con el formato de chlvl.py, o uno simple si un comentario con corchetes confundiera a aquel."""
    try:
        text = chlvl.to_json(level)
        if json.loads(text) == level:
            return text
    except ValueError:
        pass
    return json.dumps(level, indent=2, ensure_ascii=False) + '\n'


def write(path, data):
    """Escribe a un lado y reemplaza al final: un corte a la mitad no deja el nivel a medias."""
    tmp = Path(f'{path}.tmp')
    tmp.write_bytes(data)
    os.replace(tmp, path)


class Document:
    def __init__(self, level=None, path=None):
        level = chlvl.TEMPLATE if level is None else level
        chlvl.pack(level)  # LevelError si no es un nivel
        self.level, self.path = copy.deepcopy(level), path
        self._saved = copy.deepcopy(level)
        self._undo, self._redo = [], []  # (nombre del cambio, nivel antes de el)
        self._open = None

    # ---- archivos

    @classmethod
    def open(cls, path):
        """Abre un .json o importa un .chlvl. LevelError, ValueError u OSError si no se puede."""
        path = Path(path)
        try:
            level, _ = chlvl.load(path)
        except json.JSONDecodeError as e:
            raise LevelError(f'{path.name} no es un .json válido: línea {e.lineno}, columna {e.colno}') from e
        return cls(level, path if path.suffix.lower() == '.json' else None)

    def save(self, path=None):
        path = Path(path or self.path)
        write(path, to_text(self.level).encode('utf-8'))
        self.path, self._saved = path, copy.deepcopy(self.level)

    def export(self, path):
        """Escribe el .chlvl y devuelve cuantos bytes ocupa. LevelError si el nivel no es valido."""
        data = chlvl.pack(self.level)
        write(Path(path), data)
        return len(data)

    def check(self):
        """(errores, avisos, bytes del .chlvl) segun chlvl.py."""
        try:
            data = chlvl.pack(self.level)
        except LevelError as e:
            return [str(e)], [], 0
        return [], list(chlvl.lint(chlvl.unpack(data))), len(data)

    @property
    def dirty(self):
        return self.level != self._saved

    # ---- deshacer

    def begin(self, label):
        """Empieza un cambio (todo un arrastre es uno solo). Se cierra con `end` o se descarta con `cancel`."""
        if self._open:
            self.end()
        self._open = label, copy.deepcopy(self.level)

    def rewind(self):
        """Vuelve al inicio del cambio sin cerrarlo: un arrastre se aplica cada vez desde donde empezo."""
        self.level = copy.deepcopy(self._open[1])

    def end(self):
        """Cierra el cambio y lo anota si de verdad cambio algo. Devuelve si lo hizo."""
        if not self._open:
            return False
        step, self._open = self._open, None
        if step[1] == self.level:
            return False
        self._undo = (self._undo + [step])[-MAX_UNDO:]
        self._redo = []
        return True

    def cancel(self):
        if self._open:
            self.level, self._open = self._open[1], None

    @contextmanager
    def change(self, label):
        """`with doc.change('...'):` un cambio completo; si algo falla el nivel queda como estaba."""
        self.begin(label)
        try:
            yield self.level
            chlvl.pack(self.level)
        except BaseException:
            self.cancel()
            raise
        self.end()

    def _step(self, back, forth):
        if self._open:  # a medio arrastre, deshacer es soltarlo
            label = self._open[0]
            self.cancel()
            return label
        if not back:
            return None
        label, level = back.pop()
        forth.append((label, self.level))
        self.level = level
        return label

    def undo(self):
        """Deshace y devuelve el nombre del cambio, o None si no hay."""
        return self._step(self._undo, self._redo)

    def redo(self):
        return self._step(self._redo, self._undo)

    can_undo = property(lambda self: bool(self._undo))
    can_redo = property(lambda self: bool(self._redo))

    # ---- lectura

    def exists(self, ref):
        try:
            get(self.level, ref)
            return True
        except (KeyError, IndexError):
            return False

    def pose(self, ph, t, player=None):
        return poses.pose(self.level, ph, t, player)

    # ---- edicion

    def set(self, ref, name, value):
        """Cambia un campo. LevelError, sin tocar nada, si el valor no cabe en el formato."""
        kind, default = next(f[1:] for f in schema.fields(ref) if f[0] == name)
        name_shown = schema.label(name, schema.table_of(ref))
        kind.pack(value, name_shown)
        with self.change(f'{name_shown} de {schema.title(ref).lower()}'):
            el = self.level.setdefault('flight', {}) if ref == ('flight',) else get(self.level, ref)
            if value == default and name not in el:
                return ref
            el[name] = value
            return self._sort_keys(ref)

    def rename(self, ref, name):
        """Pone o quita el nombre de un elemento. True si cambio."""
        if name == schema.name_of(self.level, ref):
            return False
        if name and name.isdigit() or name == 'all':
            raise LevelError('Un nombre no puede ser solo un número ni "all"')
        table, i = ref
        if name and any(el.get('_nombre') == name for el in self.level[table]):
            raise LevelError(f'Ya hay {schema.TITLES[table].lower()} con el nombre «{name}»')
        with self.change(f'Nombre de {schema.title(ref).lower()}') as level:
            el = level[table][i]
            el.pop('_nombre', None)
            level[table][i] = {'_nombre': name, **el} if name else el
        return True

    def set_time(self, ref, t):
        """Mueve un evento o una clave en la linea de tiempo. Devuelve su ruta: una clave puede cambiar de lugar."""
        get(self.level, ref)['t' if len(ref) == 4 else 'at_time'] = tidy(max(t, 0))
        return self._sort_keys(ref)

    def _sort_keys(self, ref):
        """El juego necesita las claves en orden de tiempo."""
        if len(ref) != 4:
            return ref
        keys = get(self.level, ref[:3])
        key = keys[ref[3]]
        keys.sort(key=lambda k: k.get('t', 0))
        return *ref[:3], next(i for i, k in enumerate(keys) if k is key)

    def _room(self, table, more=1):
        lists = [self.level.get(table, [])]
        if table == 'keys':
            lists = [b.get('keys', []) for b in self.level.get('hitboxes', [])]
        most = schema.TABLES[table][1]
        if sum(map(len, lists)) + more > most:
            raise LevelError(f'Ya no caben: el máximo es {most} en todo el nivel')

    def add(self, table, ph=0, t=0.0, box=None):
        """Agrega un elemento, o una clave a la caja `box`. Devuelve su ruta."""
        if table == 'keys':
            return self._insert(('hitboxes', box, 'keys'), schema.new_key(self.level['hitboxes'][box], t), 'Añadir')
        return self._insert((table,), schema.new(self.level, table, ph, t), 'Añadir')

    def duplicate(self, ref):
        """Copia al final de su tabla (los numeros de los demas no cambian); una clave queda 0.1 s despues."""
        el = copy.deepcopy(get(self.level, ref))
        table = schema.table_of(ref)
        if table == 'keys':
            el['t'] = tidy(el.get('t', 0) + 0.1)
        elif table == 'hitboxes':
            self._room('keys', len(el.get('keys', [])))
        el.pop('_nombre', None)
        for p in el.get('points', [])[:1 if flight.closed(el) else None] if table == 'routes' else ():
            p[1] = tidy(p[1] - 40)
        for name in {'platforms': ('x0', 'x1'), 'switches': 'x', 'minions': 'x', 'hitboxes': ('ox',)}.get(table, ()):
            el[name] = tidy(el.get(name, 0) + 40)  # corrida, para que no tape a la original
        for key in el.get('keys', []) if table == 'hitboxes' else ():
            key['ox'] = tidy(key.get('ox', 0) + 40)
        return self._insert(ref[:-1], el, 'Duplicar')

    def _insert(self, where, el, verb):
        table = where[-1]
        self._room(table)
        with self.change(f'{verb} {schema.TITLES[table].lower()}'):
            items = get(self.level, where[:-1]).setdefault(table, [])
            items.append(el)
            return self._sort_keys((*where, len(items) - 1))

    def delete(self, ref):
        """Borra un elemento y corrige los numeros con los que otros se refieren a los que le siguen."""
        with self.change(f'Borrar {schema.title(ref).lower()}') as level:
            table, i, items = schema.table_of(ref), ref[-1], get(level, ref[:-1])
            if table == 'keys' and len(items) == 1:
                self._freeze(get(level, ref[:2]))
            self._forget(level, table, i)
            del items[i]
            if not items:
                del get(level, ref[:-2])[table]

    @staticmethod
    def _freeze(box):
        """Se va su ultima clave: la caja queda fija en esa pose."""
        k, (kind, _) = poses.sample(box, 0), poses.variant(box['shape'])
        box.update(ox=k['ox'], oy=k['oy'])
        dims = {'r': k['hw_or_r']} if kind == 'circle' else {'hw': k['hw_or_r'], 'hh': k['hh']}
        box['shape'] = {'type': kind, **dims}

    @staticmethod
    def _forget(level, table, gone):
        def shift(d, name):
            n = d.get(name, 0)
            if n >= gone:
                d[name] = 255 if n == gone else n - 1  # 255: no existe, y `check` lo avisa
        for g in level.get('groups', []) if table == 'triggers' else ():
            g['members'] = [m - (m > gone) for m in g.get('members', []) if m != gone]
        for user, name, of, plain in (('waves', 'route', 'routes', chlvl.NO_ROUTE), ('rides', 'route', 'routes', 0),
                                      ('waves', 'minion', 'minions', 0), ('guns', 'minion', 'minions', 0),
                                      ('guns', 'trigger', 'triggers', 0)):
            for el in level.get(user, []) if table == of else ():
                el.setdefault(name, plain)
                if el[name] != chlvl.NO_ROUTE:
                    shift(el, name)
        for s in level.get('switches', []):
            act, anchor = s['action'], s.get('anchor')
            if table == 'hitboxes' and act['type'] == 'open_hurtbox':
                shift(act, 'box_idx')
            if table == 'platforms' and act['type'] == 'move_platform':
                shift(act, 'plat_idx')
            if table == 'platforms' and isinstance(anchor, dict) and anchor['type'] == 'plat':
                if anchor.get('plat_idx', 0) == gone:  # se queda donde estaba, ahora en la arena
                    p = level['platforms'][gone]
                    x, y = s.get('x', 0) + p.get('x0', 0), s.get('y', 0) + p.get('y0', 0)
                    s.update(anchor='arena', x=tidy(x), y=tidy(y))
                else:
                    shift(anchor, 'plat_idx')
