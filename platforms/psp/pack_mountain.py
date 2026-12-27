"""Rugged Ridge's sheets for the PSP: assets/mountain_atlas_*.qoi repacked at the size of the console's screen.

    python platforms/psp/pack_mountain.py [assets folder of the console]

The same as pack_circus.py, whose module does the work: one texel per pixel, scenery without the rows that the camera never
reaches, what is out of focus at half size, and sheets by zones of the camera (576 units here: 35000 units of level).
What is only of this level is how long each thing is around: the lift stands still for 25 seconds with everything of
its zone on screen, and the cyclops goes with the camera all along the castle.

Writes mountain_atlas_N.gu, mountain_sheets.h and mountain.tab.
"""
from pathlib import Path
import math
import re
import sys
import numpy as np
import pack_circus as base

base.LEVEL, base.TITLE = "mountain", "Rugged Ridge"
base.ZONE, base.FIRST, base.ZONES = 576, -576, 61
base.LEFT, base.RIGHT = -86.0, 34500.0
base.SOFT = ("fg-tree_closest", "fg_dark", "fg_mauve", "fg_white", "bg_mount_misty", "bg_mount_white", "bg_mount_mountains_far",
             "sky_", "mg_castle_mist", "lv3-2_rock_lion_wind", "mg_elevator_stone_wall")
base.FIRM = 236  # the clouds in front, three layers deep, are painted at 95 %: nobody sees what is behind
PARALLAX, MOVER, TOP, BOTTOM, LOOP = range(5)

around = base.around
LIFT = [(9600, 11300)]                        # the platform, until its enemies are left behind
CHASE = [(17900, base.RIGHT)]
MINERS = around(411, (1634, 2034), 2679, 4007, 7966)
RUINS = [(9900, 18000)]
FLAMERS = [(1165, 280), (3158, 300), (6461, 310), (19773, 200), (23236, 170), (26089, 220), (27255, 270), (28470, 180), (30720, 300),
           (32266, 340)]
WALLS = around(12651, 16967)
CASTLE = [(18400, base.RIGHT)]
ACTORS = {
    "Miner": MINERS, "Rope": MINERS, "Pickaxe": around(411, (1634, 2034), 2679, 4007, 7966, reach=1550),
    "Satyr": RUINS, "SatyrShadow": RUINS, "MudSmall": LIFT, "MudLarge": LIFT, "SplashSmall": LIFT, "SplashLarge": LIFT,
    "Dragon": LIFT, "DragonTail": LIFT, "DragonSide": LIFT, "Fire": LIFT, "FireTrail": LIFT, "Muzzle": LIFT,
    "Flamer": [(x - r - 860, x + r + 860) for x, r in FLAMERS],
    "Fan": around(5019, 15687, reach=1050), "FanWind": around(4627, 15294, reach=1150),
    "Wall": WALLS, "WallShield": WALLS, "WallFace": WALLS, "Oil": around(12651, 16967, reach=1500), "Spit": WALLS,
    "Cyclops": CHASE, "Peek": [(16900, 19600)], "Scale": around(99, 728, 3717, 4334, 7201, 7678, reach=1000),
    "Break": CASTLE, "BreakFast": CASTLE, "Propeller": around((2440, 2745), (13840, 14000)),
    "Coin": around(3730, 8184, 14350, 26065) + LIFT, "SmallBang": [(9600, 18000)], "BigBang": MINERS + LIFT,
}
ACTORS["FlamerFlamer"], ACTORS["OilPink"] = ACTORS["Flamer"], ACTORS["Oil"]
ACTORS["PeekEyelid"] = ACTORS["PeekPupil"] = ACTORS["Peek"]
for size in ("Small", "Big"):
    ACTORS[size + "Zap"] = ACTORS[size + "Stars"] = ACTORS[size + "Bang"]
SCALE = {"Coin": 1.2, "Fire": 1.25}
# How much of the detail stays, by the beginning of the clip's name. The run of the cyclops alone filled 11 sheets (30 drawings of
# a third of the screen) and his fall, 15; what lasts one second and is smoke or rubble does not need its last texel.
DETAIL = {"Cyclops_Run": .65, "Cyclops_Fall": .45, "Fan_Death": .5, "Big": .6, "Small": .8, "Break": .8, "SplashLarge": .7,
          "Wall_WallIntro": .75, "Wall_WallDeath": .75, "Peek": .8}
WHEN = {"Cyclops_Fall": [(32600, base.RIGHT)]}

base.DECOR = ("struct Decor { uint16_t spr; float x, y, speed, speed_y, sx, sy, rot; uint8_t r, g, b, a; int16_t order; uint8_t layer, mode; "
              "int8_t link, drift; uint8_t clip; float lo, hi; };")
base.DECOR_FORM, base.DECOR_BYTES = "<H2x7f4BhBBbbBx2f", 52
base.decor_row = lambda d, begin: (begin, *d[1:8], *map(int, d[8:18]), *d[18:20])


def places(text):
    """Everything after the tables of the atlas: platforms, holes, lift."""
    part = text[text.index("/// Animados que no son enemigos"):text.rindex("}")]
    return part.replace("static constexpr", "inline constexpr")


base.places = places


def actor_spans(scene):
    """The platforms that the cyclops breaks, each kind where it is; their shards fly around the camera."""
    spans = dict(ACTORS)
    for kind, x in re.findall(r"\{((?:Giant|Small)[A-E])Base, -?\d+, \d+, ([-\d.]+)f", scene.text):
        # the one that moves comes relative to its place
        spans.setdefault(kind, []).extend(around(float(x) if float(x) > 1 else 23792))
    for name in scene.clip_names:
        if name.startswith("Piece"):
            spans[name.split("_")[0]] = CASTLE
    return spans


def uses(scene):
    found = {}
    for spr, x, y, speed, speed_y, sx, sy, rot, r, g, b, a, order, layer, mode, link, drift, clip, lo, hi in scene.decor:
        use = found.setdefault(int(spr), base.Use())
        use.scenery = True
        size, a, b = max(abs(sx), abs(sy)), max(lo, base.LEFT), min(hi, base.RIGHT)
        if a > b:
            continue
        if rot or mode != PARALLAX:  # it goes up with the lift: any of its rows can be seen
            use.add(size, base.zones([(a, b)]))
            use.turned = True
            continue
        low, high = math.inf, -math.inf
        for cx in np.linspace(a, b, 300):
            cy = scene.height(cx)
            middle = cy - (y + cy * speed_y)
            ends = sorted((v / sy for v in (middle - base.HALF_H - base.SHAKE, middle + base.HALF_H + base.SHAKE)))
            low, high = min(low, ends[0]), max(high, ends[1])
        use.add(size, base.zones([(a, b)]), low, high)
    spans = actor_spans(scene)
    for name, (_, _, _, count, first) in zip(scene.clip_names, scene.clips):
        actor = name.split("_")[0]
        detail = next((v for k, v in DETAIL.items() if name.startswith(k) and not re.match("Small[A-E]_", name)), 1)
        for start, n, _, _, sx, sy in scene.tracks[first:first + count]:
            for _, spr, _, _ in scene.keys[start:start + n]:
                if spr >= 0:
                    found.setdefault(spr, base.Use()).add(detail * SCALE.get(actor, 1) * max(abs(sx), abs(sy)),
                                                                base.zones(WHEN.get(name, spans[actor])))
    # The card of a defeat, which can come anywhere.
    found.setdefault(scene.mugshot, base.Use()).add(1, 1 << (base.ZONES - 1))
    return found


def build(out):
    base.build(out, uses)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else base.ROOT / "builds/psp/assets")
