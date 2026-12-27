"""Atlas de Rugged Ridge para PC: assets/mountain_atlas_*.qoi y shared/mountain_atlas.h.

Uso: python3 pack_mountain_atlas.py [Assets] (por defecto, el export de unity_extract.py)
     META_CACHE=<carpeta> guarda las tablas guid -> archivo, que es lo que mas tarda.

El mismo esquema que pack_circus_atlas.py (sprites, clips de los Animator, decorado y paginas por tramo), del que usa las
clases. Lo propio de este nivel:
- Los sprites viven en un SpriteAtlas que el export no trae resuelto: atlas_sprites.py lo lee del bundle.
- Elevador, mascaras del castillo y nubes: pack_mountain_decor.py.
- `props`: lo que cuelga del decorado y lleva Animator (helices) y las 50 plataformas que rompe el ciclope, en el orden
  de MountainView.giant_gone.
"""
import os
import re
import sys
from pathlib import Path

import pack_circus_atlas as circus
import unity_extract
from atlas_sprites import AtlasArt
from pack_circus_atlas import Actors, num, table
from pack_forest_atlas import PLAYER_LAYER
from uscene import Scene

ROOT = circus.ROOT
SCENE = '_CUPHEAD/Scenes/Levels/Platforming/scene_level_platforming_3_2F.unity'
SCENE_GEN = ROOT / 'core/src/levels/mountain/scene_gen.rs'
BUNDLES = ('platformingmountainlevel', 'platformingexit', 'platformingexplosions', 'mg_loggrass0001', 'trainfireballsmokepuff',
           'level_coin', 'propellor', 'mugshots', 'squidfx', 'player')
# Tramos por x de camara: acantilados, balanzas, subida, elevador, ruinas y el castillo en tres.
ZONES = [('Cliffs', -1e9, 3400), ('Scales', 2000, 6800), ('Ridge', 5400, 10200), ('Lift', 9000, 13000), ('Ruins', 11600, 18000),
         ('Castle', 16600, 24600), ('Halls', 23200, 30000), ('Exit', 28600, 1e9)]
CLIFFS, SCALES, RIDGE, LIFT, RUINS, CASTLE, HALLS, EXIT = (1 << i for i in range(len(ZONES)))
PLACES = (1 << len(ZONES)) - 1
CLIMB, KEEP = CLIFFS | SCALES | RIDGE, CASTLE | HALLS | EXIT
MOUNTAINS, RUIN, HOLD = 'Gameplay/Mountains/', 'Gameplay/Ruins/', 'Gameplay/Castle/'
SPRITES = (r'(pink_)?(lv_?3-[123]|lv2-2_scale|lv1-1_mg_log|mg_|bg_|fg|sky_|giant_|[b-m]_giant|platform_prop|sm_|lg_|generic|'
           r'level_coin|level_world_1_exit|death_card_mugshot|train_fireball|decor_|whiteSquareMask|pirate_squidFX|player_jumpShadow)|.*mask')
# Lo desenfocado (cielo, nubes, niebla, primer plano) va a la mitad y el ciclope y el derrumbe del leon, cerca de un texel por pixel de 720p.
SHRINK = [(r'fg-tree_closest|fg_(dark|mauve|white)|bg_mount_(misty|white|mountains_far)|sky_|mg_castle_mist|lv3-2_rock_lion_wind', 0.5),
          (r'lv3-2_rock_lion_death_0', 0.6), (r'lv3-2_giant_chase', 0.811)]
# (nombre, 'scene' o 'prefab', ruta o prefab, tramos)
ACTORS = [
    ('Miner', 'prefab', 'Miner', CLIMB),
    ('Rope', 'prefab', 'Miner/Rope', CLIMB),
    ('Pickaxe', 'prefab', 'Miner_Pickaxe', CLIMB),
    ('Satyr', 'prefab', 'Satyr', LIFT | RUINS),
    ('MudSmall', 'prefab', 'Mudman_Small', LIFT),
    ('MudLarge', 'prefab', 'Mudman_Large', LIFT),
    ('SplashSmall', 'prefab', 'Mudman_Small_Splash', LIFT),
    ('SplashLarge', 'prefab', 'Mudman_Large_Splash', LIFT),
    ('Dragon', 'prefab', 'BabyDragon', LIFT),
    ('DragonSide', 'prefab', 'BabyDragonSide', LIFT),
    ('Fire', 'prefab', 'BabyDragonProjectile', LIFT),
    ('FireTrail', 'prefab', 'Train_Engine_Fire_Trail', LIFT),
    ('Muzzle', 'prefab', 'Pirate_Gun_Muzzle', LIFT),
    ('Flamer', 'scene', MOUNTAINS + 'Flamer', PLACES),
    ('Fan', 'scene', MOUNTAINS + 'FanHandler/Fan', SCALES | RUINS),
    ('Wall', 'scene', RUIN + 'Mountain Wall', LIFT | RUINS),
    ('Oil', 'prefab', 'Wall_Projectile', LIFT | RUINS),
    ('OilPink', 'prefab', 'Wall_Projectile_Pink', LIFT | RUINS),
    ('Spit', 'prefab', 'Wall_Projectile_Effect', LIFT | RUINS),
    ('Cyclops', 'scene', HOLD + 'CyclopsHandler/Cyclops', KEEP),
    ('Peek', 'scene', HOLD + 'CyclopsPeek', 0),
    ('Scale', 'scene', MOUNTAINS + 'Scale/Scale_Left', CLIMB),
    ('GiantA', 'scene', HOLD + 'Giant_Platform_A (1)', KEEP),
    ('GiantB', 'scene', HOLD + 'Giant_Platform_B (1)', KEEP),
    ('GiantC', 'scene', HOLD + 'Giant_Platform_C (1)', KEEP),
    ('GiantD', 'scene', HOLD + 'Giant_Platform_D (1)', KEEP),
    ('GiantE', 'scene', HOLD + 'Giant_Platform_E (1)', KEEP),
    ('SmallA', 'scene', HOLD + 'Small_Platform_A', KEEP),
    ('SmallB', 'scene', HOLD + 'Small_Platform_B (1)', KEEP),
    ('SmallC', 'scene', HOLD + 'Small_Platform_C (1)', KEEP),
    *((f'Piece{c}', 'prefab', f'Giant_Platform_Piece_{c}', KEEP) for c in 'BCDEFGHIJKLM'),
    ('Break', 'prefab', 'SmallExplosion_Only', KEEP),
    ('BreakFast', 'prefab', 'SmallExplosion_Only_30fps', KEEP),
    ('Propeller', 'scene', RUIN + 'mg_floating_platform_2/Propeller_Small (1)', CLIMB | RUINS),
    ('Coin', 'scene', 'Gameplay/Level_Coin :: 5da68904-6505-4841-9684-71d2931c1bd6', PLACES),
    ('SmallBang', 'prefab', 'SmallExplosion', PLACES),
    ('SmallZap', 'prefab', 'SmallExplosion_Lightning', PLACES),
    ('SmallStars', 'prefab', 'SmallExplosion_Stars', PLACES),
    ('BigBang', 'prefab', 'BigExplosion', CLIMB | LIFT),
    ('BigZap', 'prefab', 'BigExplosion_Lightning', CLIMB | LIFT),
    ('BigStars', 'prefab', 'BigExplosion_Stars', CLIMB | LIFT),
]


def scene_paths():
    """Rutas de MOVERS y de las plataformas que rompe el ciclope, en el orden del core."""
    text = SCENE_GEN.read_text(encoding='utf8')
    movers = re.findall(r'// (.*)\n', text.split('pub const MOVERS')[1].split('];')[0])
    first = int(re.search(r'FIRST_GIANT: usize = (\d+)', text)[1])
    count = int(re.search(r'N_GIANT: usize = (\d+)', text)[1])
    cols = re.findall(r'// (.*)\n', text.split('pub const COLLIDERS')[1].split('\n];')[0])
    return movers, cols[first:first + count]


def satyr_shadow(art, actors):
    """Satyr_Shadow: Animator.Play("Idle", 0, altura / 150); aqui, un clip de 1 s que se busca por `t`."""
    names = sorted((n, g) for g, n in art.names.items() if re.fullmatch(r'player_jumpShadow_\d+', n))
    first = len(actors.keys)
    for i, (_, guid) in enumerate(names):
        actors.keys.append((i / len(names), art.sprite(guid, LIFT | RUINS), 0.0, 0.0))
    actors.bases.append(('SatyrShadow', len(actors.clips)))
    actors.clips.append(('SatyrShadow_Idle', 1.0, 1.0, 0, 1, len(actors.tracks)))
    actors.tracks.append((first, len(names), 0, 1, 1.0, 1.0, ''))


def props(scene, decor, movers, giants):
    """(clip, pieza movil, bit de giant_gone, x, y, sx, sy, orden que suma) de lo animado que no es un enemigo."""
    rows = []
    for d in decor.props:
        assert 'Propeller' in d['name'], d['name']
        rows.append(('Propeller', d['link'], -1, d['x'], d['y'], d['sx'], d['sy'], d['order'] - 2))
    by_path = {scene.path(g): g for g, (c, _) in scene.objs.items() if c == 'GameObject'}
    for i, path in enumerate(giants):
        go = by_path[path]
        x, y, sx, sy, _ = scene.go_world(go)
        order = int(next(c[2] for c in scene.comps(go) if c[1] == 'SpriteRenderer')['m_SortingOrder'])
        kind, letter = re.match(r'(Giant|Small)_Platform_([A-E])', path.split('/')[-1]).groups()
        link = movers.index(path) if path in movers else -1
        rows.append((kind + letter, link, i, x if link < 0 else 0.0, y if link < 0 else 0.0, sx, sy, order))
    return rows


def shards(art, scene):
    """MountainLevelGiantPlatform.sprites: que trozos (letra de Giant_Platform_Piece_) suelta cada tipo."""
    prefabs = {g: Path(p).stem for g, p in art.metas('GameObject', '.prefab', 'Giant_Platform_Piece').items()}
    out = {}
    for c, v in scene.objs.values():
        if c == 'MonoBehaviour' and scene.script_name(v) == 'MountainLevelGiantPlatform':
            kind, letter = re.match(r'(Giant|Small)_Platform_([A-E])', scene.go_name(v['m_GameObject']['fileID'])).groups()
            out[kind + letter] = [prefabs[p['guid']][-1] for p in v['sprites']]
    return out


def body(art, actors, decor, rows, broken, mugshot, peek, groups, pages):
    """shared/mountain_atlas.h: las tablas de circus_atlas.h, con el decorado y las piezas de este nivel."""
    circus.header(art, actors, decor, [], mugshot, groups, pages, 'mountain', DECOR_DOC, decor_line)
    path = ROOT / 'shared/mountain_atlas.h'
    text = path.read_text(encoding='utf8').rstrip().removesuffix('}').rstrip()
    c = ['/// Animados que no son enemigos: helices y plataformas (`giant`: su bit en MountainView.giant_gone).',
         'struct Prop { uint16_t clip; int8_t mover, giant; float x, y, sx, sy; int16_t order; };']
    c += table('Prop', 'props', [f'{k}Base, {m}, {g}, {num(x)}, {num(y)}, {num(sx)}, {num(sy)}, {o}}},'
                                 for k, m, g, x, y, sx, sy, o in rows])
    c += ['/// Trozos (SpriteDeathParts) que suelta cada tipo de plataforma.',
          'struct Shards { uint16_t platform; uint8_t count; uint16_t piece[%d]; };' % max(map(len, broken.values()))]
    c += table('Shards', 'shards', [f'{k}Base, {len(v)}, {{' + ', '.join(f'Piece{p}Base' for p in v) + '}},'
                                    for k, v in sorted(broken.items())])
    c += ['/// Cajas por las que se ve el bosque del castillo: izquierda, arriba, derecha, abajo.',
          'static constexpr float holes[][4] = {' + ', '.join(
              f'{{{h["x0"]}.0f, {h["y1"]}.0f, {h["x1"]}.0f, {h["y0"]}.0f}}' for h in sorted(decor.holes, key=lambda h: h['x0'])) + '};',
          '/// Lo mismo para el muro del elevador; `drag`: la caja viaja con Drag_Ruins.',
          'struct Stone { bool drag; float left, top, right, bottom; };',
          'static constexpr Stone stones[] = {' + ', '.join(
              f'{{{str(d).lower()}, ' + ', '.join(num(v) for v in box) + '}' for d, *box in decor.stones) + '};',
          '/// ScrollingSprite: velocidad hacia la izquierda, ancho de la vuelta y copias a cada lado.',
          'struct Drift { float speed, size; int count; };',
          'static constexpr Drift drifts[] = {' + ', '.join(f'{{{num(a)}, {num(b)}, {n}}}' for a, b, n in decor.drifts) + '};',
          '/// ScrollingBackgroundElevator, relativos a su posicion en la escena: velocidad respecto al elevador, de donde',
          '/// vuelve a salir y donde da la vuelta.', 'struct Loop { float rate, start_x, start_y, end_x, end_y; };',
          'static constexpr Loop loops[] = {' + ', '.join('{' + ', '.join(num(v) for v in r) + '}' for r in decor.loop_rows()) + '};',
          f'/// x donde empieza la caja que tapa las nubes de la montana.\nconstexpr float cloud_edge = {num(decor.cloud_edge)};',
          '/// MountainPlatformingLevelCyclopsPeek: posicion con parallax.',
          f'constexpr float peek_x = {num(peek[0])}, peek_y = {num(peek[1])}, peek_speed = {num(peek[2])}, peek_speed_y = {num(peek[3])};']
    path.write_text(text + '\n' + '\n'.join(c) + '\n}\n', encoding='utf8')


DECOR_DOC = [
    '/// Posicion segun `mode`: 0 (x, y) + camara * speed; 1 relativa a MountainView.mover[link]; 2 fondo de arriba del',
    '/// elevador; 3 fondo de abajo; 4 vueltas del elevador (loops[link]). drift: fila de `drifts`. clip: 1 por los',
    '/// agujeros del castillo, 2 por las cajas del muro del elevador, 3 nubes de la montana. Se ve entre lo y hi.',
    'struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer, mode; '
    'int8_t link, drift; uint8_t clip; float lo, hi; };']


def decor_line(d):
    tint = ', '.join(str(max(0, min(255, round(float(d['col'][k]) * 255)))) for k in 'rgba')
    at = ', '.join(num(d[k]) for k in ('x', 'y', 'speed', 'speed_y', 'sx', 'sy', 'rot'))
    lo, hi = max(d['lo'], -1e6), min(d['hi'], 1e6)
    return (f'{d["spr"]}, {at}, {tint}, {d["order"]}, {d["layer"]}, {d["mode"]}, {d["link"]}, {d["drift"]}, {d["clip"]}, '
            f'{num(lo)}, {num(hi)}}}, // {d["name"][-52:]}')


def main(assets):
    circus.ZONES, circus.SPRITES = ZONES, SPRITES
    circus.CLIPS = r'anim_(platforming_level|lv3|platformer_(small|big)|level_coin|level_train_engine_boss_fire)'
    circus.CONTROLLERS = r''
    circus.CACHE = 'mountain'
    from pack_mountain_decor import HOLES, Decor
    art = AtlasArt(Path(assets), BUNDLES, SHRINK)
    scene = Scene(str(art.assets / SCENE))
    scene.guid = circus.script_guids(art.assets)
    movers, giants = scene_paths()
    decor = Decor(art, scene, movers)
    decor.add_all()
    actors = Actors(art, scene)
    at = {scene.path(g): g for g, (c, _) in scene.objs.items() if c == 'GameObject'}
    peek, *_ = decor.motion(at[HOLD + 'CyclopsPeek'], [at[HOLD + 'CyclopsPeek']], *scene.go_world(at[HOLD + 'CyclopsPeek'])[:2]), 0
    where = (peek[1], peek[2], peek[0]['speed'], peek[0]['speed_y'])
    lo, hi = circus.view_range(where[0], 400, where[2])
    for name, source, path, zones in ACTORS:
        actors.add(name, source, path, zones or circus.zones_of(lo, hi))
    satyr_shadow(art, actors)
    print('se asoma con la camara de', round(lo), 'a', round(hi), 'capas enmascaradas', HOLES)
    mugshot = art.sprite(next(g for g, n in art.names.items() if re.fullmatch(r'death_card_mugshot_lvl3_2', n)), PLACES)
    pages, groups = circus.pack(art)
    circus.save(pages, 'mountain')
    body(art, actors, decor, props(scene, decor, movers, giants), shards(art, scene), mugshot, where, groups, len(pages))
    print(len(art.order), 'sprites', len(actors.clips), 'clips', len(decor.rows), 'decorados', len(pages), 'paginas')


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else unity_extract.UNITY_ASSETS)
