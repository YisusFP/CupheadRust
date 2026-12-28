"""Mapa de Inkwell Isle Two desde `scene_map_world_2.unity` (lo que escribe: world_map_pack.py).

    python tools/pack_world2_map.py [--assets <export de Unity>/Assets] [--guids cache.json] [--no-audio]
"""
import re

from world_map_pack import Isle, main

ISLE = Isle(
    number=2,
    bounds=(-15.6, 12.7, -14.7, 12.5),
    tiles=(2, 2),  # en PSP, un texel por pixel
    bundles=('world_2', 'world_2_common', 'world_2_common2', 'map_common', 'world_1', 'world_1_common', 'world_3',
             'world_3_common', 'titlecards_w2'),
    gates=[('BARONESS', 'Gate Baroness', 'Flag_Baroness'), ('DJIMMI', 'Gate Genie', 'Flag_Genie'),
           ('CLOWN', 'Gate Clown', 'Flag_Clown'), ('GRIM', 'Gate Dragon', 'Flag_Dragon'),
           ('WALLY', 'Bridge Bird', 'Flag_Birdhouse'), ('CIRCUS', 'Gate Level 2-1', 'Flag_2-1'),
           ('FUNHOUSE', 'Gate Level 2-2', 'Flag_2-2')],
    entries=[('BARONESS', 'Baroness'), ('DJIMMI', 'Genie'), ('CLOWN', 'Clown'), ('GRIM', 'Dragon'), ('WALLY', 'Birdhouse'),
             ('CIRCUS', 'Platforming 2-1'), ('FUNHOUSE', 'Platforming 2-2'), ('SHOP_2', 'Shop'), ('MAUSOLEUM_2', 'Mausoleum'),
             ('DIE_HOUSE_1', 'DiceHouse1'), ('DIE_HOUSE_2', 'DiceHouse2')],
    titles=['baroness', 'genie', 'clown', 'dragon', 'bird'],
    # El barquero es del DLC, a Peanutgirl y al cuarto barbero los enciende el dialogo, y Quadratus es invisible (alfa 0)
    # hasta que se le habla.
    skip=re.compile(r'(Boatman|Boat|Blink|Peanutgirl|EntitySprite|d)$'),
    music='music_mus_inkwellisletwo_mixa',
    always_open=('Bridge Arcade',),
    no_walls=('Peanutgirl', 'd'),
    first_flag='Flag_Flower',
)

if __name__ == '__main__':
    main(ISLE, __doc__)
