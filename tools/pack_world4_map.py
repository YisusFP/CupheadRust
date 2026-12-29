"""Mapa de Inkwell Hell desde `scene_map_world_4.unity` (lo que escribe: world_map_pack.py).

    python tools/pack_world4_map.py [--assets <export de Unity>/Assets] [--guids cache.json] [--no-audio]
"""
import re

from world_map_pack import Isle, main

ISLE = Isle(
    number=4,
    bounds=(-8.23, 18.3, -6.2, 14.4),
    canvas=(-10.92, 10.92, -7.86, 9.06),  # lo pintado: al alejarse la camara se ve entero, y mas alla es negro
    tiles=(2, 2),
    page=2048,
    bundles=('world_4', 'world_4_spotlightsback', 'world_4_spotlightsfront', 'map_common', 'titlecards_w4'),
    # Level.world4BossLevels, en el orden de Isle4Level (menu_profile.h). Vencer al Diablo solo levanta su bandera.
    gates=[('DICE', 'Gate Dice Palace', 'Flag_DicePalace'), ('DEVIL', None, 'Flag_Devil')],
    bosses=2,
    entries=[('DICE_PALACE', 'Dice Palace'), ('DEVIL', 'Devil'), ('HELL_EXIT', 'Exit')],
    titles=['king_dice', 'devil'],
    skip=re.compile(r'$'),
    # 48 y 39 cuadros de hasta 2048x1455: a resolucion original serian casi 1 GB. Son luces difuminadas; a 1/4 (las del
    # suelo, a 1/2) el error es de 3 en 255 o menos en el 99.9 % de los pixeles y de 10 en el peor. La boca cercana de la
    # cueva tambien esta desenfocada; la lejana no, y va entera.
    soft=((r'world4_spotlights_', 4), (r'world4_floor_lights_', 2), (r'world4_fg_cave_near_', 2)),
    music='music_mus_inkwellhell',
    piano='music_mus_inkwellhell_piano',
)

if __name__ == '__main__':
    main(ISLE, __doc__)
