"""Los campos de cada elemento, leidos de las tablas de chlvl.py: un campo nuevo del formato aparece solo en el editor.

Un elemento se nombra con su ruta en el .json: `('moves', 2)`, `('hitboxes', 0, 'keys', 1)`, `('boss',)` o `()`, que es
el nivel (semilla y dificultades).
"""
from .. import chlvl
from .poses import clip_time, sample

LevelError = chlvl.LevelError
ROOT = {name: kind for name, kind, _ in chlvl.LEVEL.fields}
TABLES = {name: (kind, most) for name, kind, most in chlvl.TABLES}
LEVEL = chlvl.Struct(*(f for f in chlvl.LEVEL.fields if f[0] in ('seed', 'difficulty')))
TITLES = {'triggers': 'Disparador', 'platforms': 'Plataforma', 'moves': 'Movimiento', 'hitboxes': 'Caja',
          'beams': 'Haz', 'minions': 'Esbirro', 'switches': 'Interruptor', 'cues': 'Aviso', 'groups': 'Grupo',
          'keys': 'Clave', 'routes': 'Ruta', 'waves': 'Oleada', 'rides': 'Recorrido del jefe', 'guns': 'Arma de esbirro',
          'arena': 'Arena', 'boss': 'Jefe', 'flight': 'Avión'}
PLURALS = {'platforms': 'Plataformas', 'moves': 'Movimientos', 'hitboxes': 'Cajas de golpe', 'beams': 'Haces',
           'triggers': 'Disparadores', 'groups': 'Grupos', 'minions': 'Esbirros', 'switches': 'Interruptores',
           'waves': 'Oleadas', 'routes': 'Rutas', 'rides': 'Recorridos del jefe', 'guns': 'Armas de esbirros',
           'cues': 'Avisos'}
HIDDEN = {'first_key', 'n_keys'}  # los calcula chlvl.py
POINTS_TO = {'minion': 'minions', 'trigger': 'triggers', 'route': 'routes', 'plat_idx': 'platforms', 'box_idx': 'hitboxes'}
SHAPE_ONLY = chlvl.Enum(box=0, circle=1)  # una caja con claves toma de ellas sus medidas
LABELS = {
    'at_time': 'Empieza (s)', 'repeat_every': 'Se repite cada (s)', 'phases': 'Fases', 'speed': 'Velocidad (px/s)',
    'angle': 'Ángulo (°)', 'spread': 'Abanico (°)', 'spin': 'Giro por tiro (°)', 'radius': 'Radio', 'motion': 'Vuelo',
    'spawn_dx': 'Salida x', 'spawn_dy': 'Salida y', 'kind': 'Tipo', 'count': 'Cantidad', 'parryable': 'Rosa (parry)',
    'aim': 'Apunta al jugador', 'manual': 'Manual', 'half_w': 'Medio ancho', 'half_h': 'Medio alto',
    'secs': 'Duración (s)', 'sag_depth': 'Se hunde (px)', 'ease': 'Curva', 'shape': 'Forma', 'length': 'Largo',
    'role': 'Efecto', 'looping': 'En bucle', 'gated': 'La abre un interruptor', 'enabled': 'Encendida',
    'interp': 'Hacia la siguiente', 'hw_or_r': 'Medio ancho o radio', 'hh': 'Medio alto', 'hw': 'Medio ancho',
    'r': 'Radio', 't': 'Tiempo (s)', 'width': 'Grosor', 'telegraph_secs': 'Aviso (s)', 'active_secs': 'Daña (s)',
    'anchor': 'Medido desde', 'hp': 'Vida', 'ttl': 'Se va a los (s)', 'death_sfx': 'Sonido al morir',
    'max_alive': 'Vivos a la vez', 'from_boss': 'Sale del jefe', 'contact': 'Daña al tocarlo',
    'shares_boss_hp': 'Comparte vida', 'cooldown': 'Espera (s)', 'action': 'Al hacer parry',
    'plat_idx': 'Plataforma n.º', 'box_idx': 'Caja n.º', 'dir': 'Hacia', 'shake': 'Sacudida (px)',
    'shake_secs': 'Dura (s)', 'sfx': 'Sonidos', 'ox': 'Desde el jefe x', 'oy': 'Desde el jefe y',
    ('hitboxes', 'length'): 'Dura el clip (s)', ('beams', 'ox'): 'Origen x', ('beams', 'oy'): 'Origen y',
    ('platforms', 'secs'): 'Cada trayecto (s)', ('moves', 'x'): 'Destino x', ('moves', 'y'): 'Destino y',
    ('minions', 'secs'): 'Cada trayecto (s)', ('minions', 'motion'): 'Movimiento', 'dx': 'Recorre x',
    'dy': 'Recorre y', 'vx': 'Avanza (px/s)',
    'members': 'Disparadores', 'mode': 'Elige', 'min_x': 'Izquierda', 'max_x': 'Derecha', 'ground_y': 'Suelo',
    'ceiling_y': 'Techo', 'hazard_floor': 'El suelo daña', 'max_hp': 'Vida', 'thresholds': 'Umbrales de vida',
    'transition_secs': 'Pausas (s)', 'n_phases': 'Número de fases', 'invuln_transitions': 'Pausas invulnerables',
    'seed': 'Semilla', 'difficulty': 'Dificultad', 'simple': 'Simple', 'expert': 'Expert', 'hp_scale': 'Vida ×',
    'speed_scale': 'Velocidad ×', 'max_phase': 'Última fase', 'gravity': 'Gravedad', 'restitution': 'Rebote (0 a 1)',
    'bounces': 'Rebotes', 'turn_deg_s': 'Gira (°/s)', 'homing_secs': 'Persigue (s)', 'amplitude': 'Amplitud',
    'points': 'Puntos', 'start': 'Empieza en (°)', 'relative': 'Se mide desde quien la recorre', 'gap': 'Entre uno y otro (s)',
    'minion': 'Esbirro n.º', 'trigger': 'Disparador n.º', 'route': 'Ruta n.º', 'enter_secs': 'Entra en (s)',
    ('routes', 'secs'): 'Una pasada (s)', ('routes', 'mode'): 'Al terminar', ('waves', 'dx'): 'Cada uno corrido x',
    ('waves', 'dy'): 'Cada uno corrido y', ('guns', 'at_time'): 'Primer tiro, desde que sale (s)',
    'on': 'El jugador va en avión', 'bombs': 'Puede usar mini-bombas', 'start_x': 'Empieza en x',
    'start_y': 'Empieza en y', 'freq': 'Frecuencia', 'fly': 'Vuela', 'x0': 'Inicio x', 'y0': 'Inicio y', 'x1': 'Fin x', 'y1': 'Fin y'}

WORDS = {  # como se lee cada variante; las que falten salen con su nombre del .json
    'aimed': 'dirigido', 'fan': 'abanico', 'spiral': 'espiral', 'rain': 'lluvia', 'linear': 'lineal',
    'gravity': 'con gravedad', 'homing': 'perseguidor', 'wave': 'onda', 'in_out_sine': 'acelera y frena',
    'out_sine': 'frena al llegar', 'box': 'caja', 'circle': 'círculo', 'hurt': 'recibe balas',
    'hazard': 'daña al jugador', 'both': 'recibe y daña', 'step': 'salto seco', 'boss': 'el jefe',
    'arena': 'la arena', 'plat': 'una plataforma',
    'patrol': 'patrulla', 'chase': 'persigue', 'fall': 'cae', 'move_platform': 'mueve una plataforma',
    'open_hurtbox': 'abre una caja', 'start': 'el inicio', 'end': 'el final', 'sequential': 'en orden',
    'line': 'recta entre puntos', 'curve': 'curva suave', 'orbit': 'vuelta (centro y radios)', 'eight': 'ocho (centro y radios)',
    'clamp': 'se va, o se queda ahí', 'loop': 'vuelve a empezar', 'ping_pong': 'regresa',
    'no_repeat': 'al azar sin repetir', 'bag': 'al azar por rondas'}


def get(level, ref):
    """El elemento de esa ruta; IndexError o KeyError si ya no existe."""
    if ref == ('flight',):
        return level.get('flight', {})  # un nivel de tierra no lo trae
    for step in ref:
        level = level[step]
    return level


def table_of(ref):
    """'keys' para una clave, el nombre de la tabla para lo demas, '' para el nivel."""
    return ref[2] if len(ref) == 4 else ref[0] if ref else ''


def struct_of(ref):
    if not ref:
        return LEVEL
    return TABLES[table_of(ref)][0] if table_of(ref) in TABLES else ROOT[ref[0]]


def fields(ref, el=None):
    """[(nombre, tipo, valor por defecto)] que se editan en ese elemento. Con `el`, solo los que ahora cuentan."""
    out = [f for f in struct_of(ref).fields if f[0] not in HIDDEN]
    if el and el.get('keys'):
        out = [(n, SHAPE_ONLY if n == 'shape' else k, d) for n, k, d in out if n not in ('ox', 'oy')]
    return out


def name_of(level, ref):
    """El nombre que le puso quien hizo el nivel ("_nombre", un comentario para el juego), o ''."""
    el = get(level, ref)
    return el.get('_nombre', '') if isinstance(el, dict) else ''


def choices(level, table, name):
    """[(numero, texto)] de lo que puede ir en un campo que es el numero de otro elemento; None si el campo no lo es."""
    of = POINTS_TO.get(name)
    if not of:
        return None
    out = [(i, f'{i}' + (f' · {el["_nombre"]}' if '_nombre' in el else '')) for i, el in enumerate(level.get(of, []))]
    return [(chlvl.NO_ROUTE, 'ninguna (se mueve por su ficha)')] + out if (table, name) == ('waves', 'route') else out


def label(name, table=''):
    return LABELS.get((table, name)) or LABELS.get(name, name)


def title(ref):
    if not ref:
        return 'Nivel'
    if len(ref) == 4:
        return f'Clave {ref[3]} de la caja {ref[1]}'
    return TITLES[ref[0]] + (f' {ref[1]}' if len(ref) > 1 else '')


def tidy(v, places=2):
    """Redondea lo que sale del mouse; un numero entero queda sin decimales, como se escribe a mano."""
    v = round(v, places)
    return int(v) if v == int(v) else v


def show(value):
    """Un numero, o una lista de numeros, como texto."""
    if isinstance(value, list):
        return ('; ' if value and isinstance(value[0], list) else ', ').join(map(show, value))
    return f'{value:g}' if isinstance(value, float) and abs(value) < 1e6 and round(value, 4) == value else str(value)


def parse(kind, text):
    """Texto -> valor, comprobado con las reglas de chlvl.py. LevelError si no sirve."""
    def number(s, whole):
        s = s.strip().replace(',', '.')
        try:
            return int(s) if whole or s.lstrip('+-').isdigit() else float(s)
        except ValueError:
            raise chlvl.LevelError(f'"{s}" no es un número' + (' entero' if whole else '')) from None
    if isinstance(kind, chlvl.Seq) and isinstance(kind.kind, chlvl.Seq):  # puntos: "100, 50; 0, 20"
        value = [parse(kind.kind, p) for p in text.split(';') if p.strip()]
    elif isinstance(kind, chlvl.Seq):
        parts = [p for p in text.replace(';', ',').split(',') if p.strip()]
        value = [number(p, isinstance(kind.kind, chlvl.Int)) for p in parts]
    else:
        value = number(text, isinstance(kind, chlvl.Int))
    kind.pack(value, 'valor')
    return value


def new(level, table, ph, t):
    """Un elemento nuevo que se ve y hace algo: en el centro de la arena, en esta fase y en este instante."""
    a, boss = level['arena'], level['boss']
    x, y = tidy((a['min_x'] + a['max_x']) / 2, 0), tidy((a['ground_y'] + a['ceiling_y']) / 2, 0)
    when = {'phases': [ph], 'at_time': tidy(t)}
    return {
        'triggers': {**when, 'kind': 'aimed', 'repeat_every': 2, 'speed': 400, 'radius': 16},
        'groups': {**when, 'repeat_every': 2.5, 'members': []},
        'platforms': {'x0': x, 'y0': y, 'x1': x + 200, 'y1': y, 'half_w': 70, 'secs': 2, 'ease': 'in_out_sine'},
        'moves': {**when, 'x': tidy(boss['x'] - 150), 'y': boss['y'], 'secs': 1, 'ease': 'in_out_sine'},
        'hitboxes': {'shape': {'type': 'box', 'hw': 60, 'hh': 60}, 'phases': [ph]},
        'beams': {**when, 'angle': 180, 'length': 900, 'width': 40, 'telegraph_secs': 1, 'active_secs': 0.6},
        'minions': {**when, 'x': x, 'y': y, 'half_w': 28, 'half_h': 28, 'hp': 12,
                    'motion': {'type': 'patrol', 'dx': 200, 'secs': 2}},
        'switches': {'x': x, 'y': y, 'radius': 22, 'cooldown': 3, 'phases': [ph],
                     'action': {'type': 'move_platform', 'dir': 'end'}},
        'routes': {'points': [[a['max_x'] + 80, y], [x, y + 120], [a['min_x'] - 80, y - 60]], 'secs': 4},
        'waves': {**when, 'count': 5, 'gap': 0.4, 'repeat_every': 8, 'route': max(len(level.get('routes', [])) - 1, 0)},
        'rides': {**when, 'enter_secs': 1, 'route': max(len(level.get('routes', [])) - 1, 0)},
        'guns': {'at_time': 0.8, 'repeat_every': 1.6},
        'cues': {**when, 'shake': 8, 'shake_secs': 0.4}}[table]


def new_key(box, t):
    """Una clave en `t` con la pose que la caja ya tiene ahi, para seguir animando desde ella."""
    at = clip_time(box, t) if box.get('looping') and box.get('keys') else t
    k = sample(box, at)
    pose = {n: tidy(k[n]) for n in ('ox', 'oy', 'hw_or_r', 'hh')}
    return {'t': tidy(at), **pose, 'enabled': True, 'interp': 'linear'}
