"""La partida que simulo `sim_chlvl` con el motor real: sus cuadros como poses y su reporte en palabras."""
import json
from bisect import bisect_left

from . import poses
from .poses import Beam, Boss, Hit, Minion, Plat, Pose, Switch
from .schema import LevelError

VERSION = 1  # la de core/examples/sim_chlvl/trace.rs, que explica cada letra


class Trace:
    """`level` es el nivel que se simulo: si el del editor cambia, la traza ya no vale."""

    def __init__(self, data, level):
        try:
            if data['version'] != VERSION:
                raise LevelError(f'La traza es de la versión {data["version"]} y el editor lee la {VERSION}: '
                                 'compila de nuevo el simulador')
            self.level, self.report, self.frames, self.fps = level, data['report'], data['frames'], data['fps']
            self.phases = [f['ph'] for f in self.frames]
            self.times = [f['t'] for f in self.frames]
        except (KeyError, TypeError) as e:
            raise LevelError(f'La traza está incompleta: {e}') from e
        if not self.frames:
            raise LevelError('La traza no tiene ningún cuadro')

    @classmethod
    def read(cls, path, level):
        return cls(json.loads(path.read_text(encoding='utf-8')), level)

    def __len__(self):
        return len(self.frames)

    def span(self, ph):
        """(primer cuadro, el que sigue al ultimo) de una fase; los dos iguales si no se alcanzo."""
        return bisect_left(self.phases, ph), bisect_left(self.phases, ph + 1)

    def at(self, ph, t):
        """El cuadro de la fase `ph` en el segundo `t` de su reloj, o None si no se alcanzo."""
        first, end = self.span(ph)
        if first == end:
            return None
        return min(bisect_left(self.times, t - 1e-3, first, end), end - 1)

    def pose(self, k):
        """Lo mismo que `poses.pose`, pero con lo que paso de verdad en el cuadro `k`."""
        f, level = self.frames[k], self.level
        x, y = f['b'][:2]
        return Pose(Boss(x, y, poses.boss_at(level, f['ph'], f['t']).move),
                    [Plat(int(i), px, py, w) for i, px, py, w in f.get('f', ())],
                    [Hit(int(i), hx, hy, w, h, bool(circle), level['hitboxes'][int(i)].get('role', 'hurt'), not is_open,
                         True) for i, hx, hy, w, h, circle, is_open in f.get('c', ())],
                    [Beam(int(i), bx, by, angle, length, width, True, bool(active), done)
                     for i, bx, by, angle, length, width, active, done in f.get('h', ())],
                    [self._minion(k, row) for row in f.get('m', ())],
                    [Switch(int(i), sx, sy, r, bool(ready)) for i, sx, sy, r, ready in f.get('s', ())])

    def _minion(self, k, row):
        """Con su velocidad, que sale de donde estaba el mismo esbirro un cuadro antes."""
        m = Minion(int(row[0]), *row[1:])
        was = [w for w in self.frames[k - 1].get('m', ()) if w[0] == m.i and len(w) > 6 and w[6] < m.age] if k else ()
        near = min(was, key=lambda w: abs(w[1] - m.x) + abs(w[2] - m.y), default=None)
        return m._replace(vx=(m.x - near[1]) * self.fps, vy=(m.y - near[2]) * self.fps) if near else m

    def shots(self, k):
        """[(disparador, x, y, r, edad, vx, vy)] de los proyectiles de un cuadro (sin edad en una traza vieja)."""
        rows = (p if len(p) > 7 else [*p[:5], 0, 0, 0] for p in self.frames[k].get('p', ()))
        return [(int(i), x, y, r, age, vx, vy) for i, x, y, r, _, vx, vy, age in rows]

    def summary(self):
        """[(gravedad, texto, cuadro al que lleva o None)] con gravedad 'ok', 'warn', 'bad' o ''."""
        r, sec = self.report, lambda k: f'{k / self.fps:.1f} s'
        out = [('', f'{sec(r["frames"])} de pelea en {r["difficulty"].capitalize()}', 0)]
        full = r['peak'] >= r['max_projs']
        level = 'bad' if r['lost'] else 'warn' if full or r['peak'] > 0.8 * r['max_projs'] else 'ok'
        out.append((level, f'Proyectiles: hasta {r["peak"]} de {r["max_projs"]} a la vez', r['peak_frame']))
        if r['lost']:
            out.append(('bad', f'El pool se llenó: {r["lost"]} de {r["lost"] + r["fired"]} tiros no salieron',
                        r['peak_frame']))
        elif full:
            out.append(('warn', 'El pool llegó justo a su tope: un tiro más ya no saldría', r['peak_frame']))
        out.append(('warn' if r['peak_minions'] >= r['max_minions'] else '',
                    f'Esbirros: hasta {r["peak_minions"]} de {r["max_minions"]} a la vez', None))
        pink = r['pink_shots'] + r['pink_minions'] + r['switches']
        out.append(('' if pink else 'warn', f'Parrys posibles: {pink}; el jugador hizo {r["parries"]}', None))
        if pink:
            out.append(('', f'De tiros {r["pink_shots"]}, de esbirros {r["pink_minions"]}, de interruptores '
                        f'{r["switches"]}', None))
        for ph, k in enumerate(r['phases']):
            out.append(('', f'Fase {ph}: empieza a los {sec(k)}', k))
        if len(r['phases']) < r['n_phases']:
            out.append(('warn', f'No llegó a la fase {len(r["phases"])} (el nivel tiene {r["n_phases"]})', None))
        if r['ko'] is None:
            left = f'{r["boss_hp"]:g} de {r["boss_max_hp"]:g}'
            out.append(('warn', f'Sin K.O.: al jefe le quedaron {left}', len(self) - 1))
        else:
            out.append(('ok', f'K.O. a los {sec(r["ko"])}', r['ko']))
        hits, hp = r['hits'], r['player_hp']
        out.append(('', f'Golpes recibidos: {len(hits)}', hits[0] if hits else None))
        if len(hits) >= hp:
            out.append(('warn', f'Con {hp} de vida habría caído a los {sec(hits[hp - 1])}', hits[hp - 1]))
        return out
