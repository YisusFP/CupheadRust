"""Fondo de Cala Maria (`pack_mermaid_atlas.py`): mar, barcos e islas que pasan, y la cueva de coral.

Las tablas del header (`layers`, `coral`) se leen de la escena para no copiar posiciones a mano.
"""
from unity_extract import UNITY_ASSETS

SCENE = UNITY_ASSETS + '/_CUPHEAD/Scenes/Levels/scene_level_flying_mermaid.unity'
# Variantes de cada `ScrollingSpriteSpawner`, en el orden de sus prefabs.
SPAWNED = {
    'FarIslands': [f'mermaid_bg_far_islands_{n:04d}' for n in range(1, 7)],
    'Islands': [f'mermaid_bg_islands_{n:04d}' for n in range(1, 5)],
    'MidIslands': [f'mermaid_bg_mid_islands_{n:04d}' for n in range(1, 4)] +
                  [f'mermaid_bg_mid_ships_{n:04d}' for n in range(1, 5)],
    'Debris': [f'mermaid_bg_float_debris_{n:04d}' for n in range(1, 5)],
    'CloseShips': [f'mermaid_bg_close_ships_{n:04d}' for n in range(1, 3)],
    'ForeShips': [f'mermaid_bg_fore_ships_{n:04d}' for n in range(1, 3)],
    'ForeRocks': [f'mermaid_bg_fore_rocks_{n:04d}' for n in range(1, 5)],
}
CAVE = {
    'CaveWall': [f'mermaid_ph3_cave_wall_dark_{n}' for n in (1, 2, 3)],
    'CoralFg': [f'mermaid_ph3_coral_cluster_fg_{n}' for n in range(1, 5)],
    'CoralDarkFg': [f'mermaid_ph3_dark_coral_fg_{n:04d}' for n in range(1, 5)],
}


def coral_pieces():
    """Los sprites de `ScrollingCoral`: nombre, sitio, escala, espejos, giro, capa y orden."""
    from mermaid_scene import pieces
    return [p for p in pieces(SCENE) if p['path'].startswith('ScrollingCoral/')]


def background(a):
    a.blanks = True
    a.group('Sea')
    a.add('Sky', ['mermaid_bg_sky_0001'])
    for n in range(1, 6):
        a.add(f'Cloud{n}', [f'mermaid_bg_clouds_{n:04d}'])
    for key, clip, path in [('BackA', 'back_water_a', ''), ('BackB', 'back_water_b', ''),
                            ('BackC', 'back_water_c', ''), ('BackD', 'back_water_d', ''),
                            ('FrontA', 'front_water', ''), ('FrontB', 'back_water_zero', '')]:
        a.clip(key, 'anim_level_flying_mermaid_' + clip, path)
    for key, names in SPAWNED.items():
        a.add(key, names, 1, False)

    a.group('Cave')
    for key, names in CAVE.items():
        a.add(key, names, 1, False)
    pieces = coral_pieces()
    kinds = sorted({p['sprite'] for p in pieces})
    a.add('Coral', kinds, 1, False)
    # escala negativa: espejo en ese eje; `angle`, en grados y a favor del reloj, como en SDL
    rows = ['struct Piece { uint8_t frame; int16_t x, y; float sx, sy, angle; int8_t layer; uint8_t order; };',
            'static constexpr Piece coral[] = {']
    for p in sorted(pieces, key=lambda p: (p['layer'], p['order'], p['x'])):
        sx = -p['sx'] if p['flip'] else p['sx']
        sy = -p['sy'] if p['flip_y'] else p['sy']
        rows.append('    {{ {}, {}, {}, {:.4f}f, {:.4f}f, {:.2f}f, {}, {} }},'.format(
            kinds.index(p['sprite']), round(p['x']), round(p['y']), sx, sy, 0.0 - p['angle'], p['layer'], p['order']))
    rows.append('};')
    a.extra.append('\n'.join(rows))
    print('coral', len(pieces), 'piezas,', len(kinds), 'sprites')
    a.emit_scaled(True)
