"""Lo que comparten las vistas: el documento, que esta seleccionado, la fase y el instante, y las ordenes del editor.

Cada vista se apunta con `listen` y recibe que cambio: 'level' (el nivel o el documento), 'select' o 'time'.
"""
import math
import re

from . import air, flight, lanes, scene, schema, wardrobe
from .model import Document
from .painter import ArtFile
from .poses import MAX_T, default_player, in_phase
from .schema import LevelError, get

TIME_SNAP = 0.05


class Session:
    def __init__(self, doc=None):
        self.doc = doc or Document()
        self.sel, self.ph, self.t = ('boss',), 0, 0.0
        self.grid, self.snap = 20, True
        self.reach = False  # dibujar el alcance del salto
        self.sprites, self.file = True, ArtFile(self.doc.path)  # ver los dibujos, y de donde salen
        self.file.refresh(self.level)
        self.playing = False
        self._player, self._listeners = None, []
        self.trace, self.frame = None, 0.0  # simulacion que se esta viendo y su cuadro (con fraccion al reproducir)

    def listen(self, fn):
        self._listeners.append(fn)

    def tell(self, *what):
        if 'level' in what and self.trace and self.trace.level != self.level:
            self.trace = None  # lo que se ve ya no es lo que se simulo
            what = *what, 'time', 'trace'
        if 'level' in what:
            self.file.refresh(self.level)
        for fn in self._listeners:
            fn(what)

    # ---- documento

    @property
    def level(self):
        return self.doc.level

    def replace(self, doc):
        """Cambia de documento: todo vuelve al principio."""
        self.doc, self.sel, self.ph, self.t = doc, ('boss',), 0, 0.0
        self.playing, self._player, self.trace = False, None, None
        self.file = ArtFile(doc.path)
        self.tell('level', 'select', 'time', 'trace')

    def changed(self):
        """El nivel cambio: suelta la seleccion si ya no existe."""
        if not self.doc.exists(self.sel):
            self.sel = ('boss',)
            self.tell('level', 'select')
        else:
            self.tell('level')

    def undo(self):
        return self._stepped(self.doc.undo())

    def redo(self):
        return self._stepped(self.doc.redo())

    def _stepped(self, label):
        if label is not None:
            self.changed()
        return label

    # ---- seleccion, fase y tiempo

    def select(self, ref):
        """Selecciona y, si el elemento no es de esta fase, pasa a la primera en la que existe."""
        if ref == self.sel or not self.doc.exists(ref):
            return
        self.sel = ref
        if len(ref) > 1:
            el = get(self.level, ref[:2])
            home = next((p for p in range(4) if in_phase(el, p)), None)
            if not in_phase(el, self.ph) and home is not None:
                self.set_phase(home)
        self.tell('select')

    def set_phase(self, ph):
        if self.trace:
            self.set_frame(self.trace.span(ph)[0] if self.reached(ph) else self.frame)
        elif ph != self.ph:
            self.ph, self.t = ph, 0.0
            self.tell('time', 'phase')

    def set_time(self, t):
        t = max(t, 0.0) if self.trace else min(max(t, 0.0), MAX_T)
        if self.trace:
            self.set_frame(self.trace.at(self.ph, t))
        elif t != self.t:
            self.t = t
            self.tell('time')

    def length(self):
        if self.trace:
            return max(self.trace.times[slice(*self.trace.span(self.ph))])
        return lanes.phase_length(self.level, self.ph)

    def advance(self, dt):
        """Un cuadro de reproduccion; al final de la fase, o de la simulacion, vuelve a empezar."""
        if self.trace:
            k = self.frame + dt * self.trace.fps
            self.set_frame(k if k < len(self.trace) else 0)
            return
        t = self.t + dt
        self.set_time(t if t < self.length() else 0.0)

    # ---- simulacion

    def watch(self, trace):
        """Muestra una simulacion desde su principio, o vuelve a la edicion con None."""
        self.trace = trace
        if trace:
            self.set_frame(0, 'trace')
        else:
            self.playing = False
            self.tell('time', 'trace')

    def reached(self, ph):
        """La simulacion paso por esa fase (sin simulacion se pueden ver todas)."""
        return not self.trace or self.trace.at(ph, 0) is not None

    def set_frame(self, k, *also):
        """Va a un cuadro de la simulacion; la fase y el tiempo son los que tenia."""
        was, self.frame = self.ph, k
        self.ph, self.t = self.trace.phases[int(k)], self.trace.times[int(k)]
        self.tell('time', *also, *(['phase'] if self.ph != was else []))

    def toggle_play(self):
        self.playing = not self.playing
        self.tell('time')

    # ---- arena

    @property
    def player(self):
        """Centro del jugador de referencia: el que se arrastro o el de inicio del nivel."""
        return self._player or default_player(self.level)

    def shapes(self):
        if self.trace:
            return scene.replay(self.trace, int(self.frame), self.sel)
        out = scene.build(self.level, self.ph, self.t, self.player, self.sel)
        return out + scene.reach_guide(self.level, self.ph, self.t, self.player) if self.reach else out

    def drawn(self):
        """Los sprites del instante que se ve, de atras hacia delante; vacio sin arte.json o si no se quieren ver."""
        art = self.file.art if self.sprites else None
        if not art:
            return []
        if self.trace:
            k = int(self.frame)
            return wardrobe.dress(art, self.trace.level, self.ph, self.t, self.trace.pose(k), self.trace.shots(k))
        pose = self.doc.pose(self.ph, self.t, self.player)
        return wardrobe.dress(art, self.level, self.ph, self.t, pose, wardrobe.sample_shot(self.level, self.sel, pose))

    def grid_step(self):
        return self.grid if self.snap else 0

    def begin_drag(self, shape):
        """Empieza a arrastrar una figura; mientras dure, `drag_to` la mueve y `end_drag` lo anota."""
        if shape.ref != scene.PLAYER:
            ref = shape.moves or shape.ref
            if ref != self.sel:
                self.sel = ref
                self.tell('select')
            self.doc.begin(f'Mover {schema.title(ref).lower()}')

    def drag_to(self, shape, dx, dy):
        dx, dy = scene.snapped(shape, dx, dy, self.grid_step() if shape.part != 'size' else 0)
        if shape.ref == scene.PLAYER:
            self._player = shape.at[0] + dx, shape.at[1] + dy
            self.tell('time')
            return
        self.doc.rewind()
        scene.drag(self.level, shape, dx, dy)
        self.tell('level')

    def drag_time(self, ref, at, grab):
        """Lleva un evento al instante `at` (medido desde `grab`, donde estaba al empezar). Devuelve su ruta."""
        self.doc.rewind()
        t = round(at / TIME_SNAP) * TIME_SNAP if self.snap else at
        self.sel = self.doc.set_time(ref, t if abs(at - grab) > 1e-9 else grab)
        self.tell('level', 'select')
        return self.sel

    def end_drag(self):
        if self.doc.end():
            self.changed()

    def cancel_drag(self, ref=None):
        """Deja todo como antes de arrastrar, con `ref` seleccionado (una clave pudo cambiar de lugar)."""
        self.doc.cancel()
        if ref:
            self.sel = ref
            self.tell('select')
        self.changed()

    def nudge(self, dx, dy):
        """Mueve lo seleccionado unos pixeles con el teclado."""
        mine = [s for s in self.shapes() if s.ref == self.sel and s.at and s.part == 'pos']
        if mine:
            self.begin_drag(mine[0])
            scene.drag(self.level, mine[0], dx, dy)
            self.end_drag()

    # ---- ordenes (LevelError si no se pueden)

    def set(self, name, value, ref=None):
        """Cambia un campo de lo seleccionado (o de `ref`)."""
        ref = self.sel if ref is None else ref
        now = self.doc.set(ref, name, value)
        if now != ref and ref == self.sel:  # una clave cambio de lugar
            self.sel = now
            self.tell('level', 'select')
        else:
            self.tell('level')

    def rename(self, ref, name):
        if self.doc.rename(ref, name):
            self.tell('level')

    def toggle_point(self, x, y, near):
        """Doble clic en la arena con una ruta elegida: agrega un punto ahi o quita el que se toca."""
        if self.sel[:1] != ('routes',):
            return False
        i = self.sel[1]
        boss = self.doc.pose(self.ph, self.t, self.player).boss[:2]
        step = self.grid_step()
        if step and not any(math.dist(p, (x, y)) <= near for p in self.level['routes'][i].get('points', [])):
            x, y = round(x / step) * step, round(y / step) * step
        with self.doc.change('Puntos de la ruta') as level:
            done = air.toggle_point(level['routes'][i], flight.spawn_of(level, i, boss), x, y, near)
        self.tell('level')
        return done

    def add(self, table):
        box = None
        if table == 'keys':
            if self.sel[:1] != ('hitboxes',):
                raise LevelError('Elige primero la caja que quieres animar')
            box = self.sel[1]
        return self._show(self.doc.add(table, self.ph, self.t, box))

    def can_copy(self):
        return len(self.sel) > 1

    def duplicate(self):
        if self.can_copy():
            return self._show(self.doc.duplicate(self.sel))

    def _show(self, ref):
        self.sel = ref
        self.tell('level', 'select')
        return ref

    def delete(self):
        if self.can_copy():
            ref, was = self.sel, self.sel
            self.doc.delete(ref)
            self.sel = ref[:2] if len(was) == 4 else ('boss',)
            self.tell('level', 'select')


def ref_in(message):
    """De que elemento habla un mensaje de chlvl.py ("switches[2].action: ..."), o None."""
    m = re.match(r'(\w+)(?:\[(\d+)\])?(?:\.keys\[(\d+)\])?', message)
    name, i, key = m.groups() if m else (None,) * 3
    if name in schema.TABLES and i is not None:
        return (name, int(i), 'keys', int(key)) if key and name == 'hitboxes' else (name, int(i))
    return (name,) if name in ('arena', 'boss', 'flight') else () if name in ('seed', 'difficulty') else None
