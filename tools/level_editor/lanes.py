"""Los carriles de la linea de tiempo: que eventos tiene una fase y en que renglon va cada uno."""
from collections import namedtuple

from .flight import span, wave_period
from .poses import in_phase, num, period

# at/repeat/secs en segundos. dim: no sale a esa hora (un disparador `manual` espera a su grupo).
Event = namedtuple('Event', 'ref at secs repeat label dim')
LANES = (('triggers', 'Disparadores'), ('groups', 'Grupos'), ('moves', 'Movimientos'), ('beams', 'Haces'),
         ('rides', 'Recorridos'), ('minions', 'Esbirros'), ('waves', 'Oleadas'), ('cues', 'Avisos'),
         ('keys', 'Claves de cajas'))
LENGTH = {'moves': ('secs',), 'beams': ('telegraph_secs', 'active_secs'), 'cues': ('shake_secs',),
          'rides': ('enter_secs',)}


def events(level, ph):
    """{carril: [Event]} de lo que existe en la fase `ph`."""
    out = {}
    for lane, _ in LANES[:-1]:
        lasts = span if lane == 'waves' else lambda e: sum(max(num(e, f), 0) for f in LENGTH.get(lane, ()))  # noqa: B023
        again = wave_period if lane == 'waves' else period
        out[lane] = [Event((lane, i), max(num(e, 'at_time'), 0), lasts(e), again(e),
                           str(i), e.get('manual', False))
                     for i, e in enumerate(level.get(lane, [])) if in_phase(e, ph)]
    out['keys'] = [Event(('hitboxes', i, 'keys', k), num(key, 't'), 0, 0, f'{i}.{k}', not key.get('enabled', False))
                   for i, b in enumerate(level.get('hitboxes', [])) if in_phase(b, ph)
                   for k, key in enumerate(b.get('keys', []))]
    return out


def rows(lane, min_secs):
    """Reparte los eventos en renglones para que no se tapen: [(renglon, Event)]. Cada uno ocupa al menos `min_secs`."""
    ends, out = [], []
    for e in sorted(lane, key=lambda e: e.at):
        row = next((r for r, end in enumerate(ends) if end <= e.at), len(ends))
        ends[row:row + 1] = [e.at + max(e.secs, min_secs)]
        out.append((row, e))
    return out


def phase_length(level, ph):
    """Segundos que conviene mostrar y reproducir: hasta que todo haya salido y, si se repite, vuelto a salir."""
    ends = [e.at + e.secs + e.repeat for lane in events(level, ph).values() for e in lane]
    ends += [2 * num(p, 'secs') for p in level.get('platforms', []) if in_phase(p, ph)]
    return min(max(10.0, max(ends, default=0) + 1), 60.0)
