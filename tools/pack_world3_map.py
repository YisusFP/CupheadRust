"""Mapa de Inkwell Isle Three desde `scene_map_world_3.unity` (lo que escribe: world_map_pack.py).

    python tools/pack_world3_map.py [--assets <export de Unity>/Assets] [--guids cache.json] [--no-audio]
"""
import re

from world_map_pack import Isle, main

ISLE = Isle(
    number=3,
    bounds=(-20.5, 20.5, -16.3, 16.2),
    tiles=(3, 3),
    bundles=('world_3', 'world_3_common', 'world_2', 'world_2_common', 'world_2_common2', 'map_common', 'world_1',
             'world_1_common', 'titlecards_w3'),
    # Level.world3BossLevels y los dos Run & Gun, en el orden de Isle3Level (menu_profile.h)
    gates=[('BEE', 'Gate Bee', 'Flag_Bee'), ('PIRATE', 'Gate Pirate', 'Flag_Pirate'),
           ('SALLY', 'Gate Sally A', 'Flag_SallyStageplay'), ('MOUSE', 'Gate Mouse', 'Flag_Mouse'),
           ('ROBOT', 'Gate Robot', 'Flag_Robot'), ('MERMAID', 'Gate Mermaid', 'Flag_Mermaid'),
           ('TRAIN', 'Gate Train', 'Flag_Train'), ('HARBOUR', 'Gate 3-1', 'Flag_3-1'),
           ('MOUNTAIN', 'Gate 3-2', 'Flag_3-2'), ('THEATRE', 'Gate Sally B', None)],
    shared_gates={'THEATRE': ('SALLY', 'MOUSE')},
    bosses=7,
    entries=[('BEE', 'Bee'), ('PIRATE', 'Pirate'), ('SALLY', 'SallyStageplay'), ('MOUSE', 'Mouse'), ('ROBOT', 'Robot'),
             ('MERMAID', 'Mermaid'), ('TRAIN', 'Train'), ('HARBOUR', 'Level 3-1'), ('MOUNTAIN', 'Level 3-2'),
             ('SHOP_3', 'Shop'), ('MAUSOLEUM_3', 'Mausoleum'), ('DIE_HOUSE_3', 'DiceHouse1'), ('HELL_GATE', 'HellGate')],
    titles=['bee', 'pirate', 'sally', 'mouse', 'robot', 'mermaid', 'train'],
    skip=re.compile(r'(Boatman|Boat|Blink)$'),  # el barquero es del DLC
    music='music_mus_inkwellislethree',
)

if __name__ == '__main__':
    main(ISLE, __doc__)
