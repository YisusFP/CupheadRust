"""Hopus Pocus' sheets for the PSP: assets/dice_rabbit_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_rabbit.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- The spotlights are soft and faint: half size, on a sheet of their own (`half_pages` on).
- Each line of the scenery has its own sheet (`apart`): together, 256 colours were not enough for the curtain, the fog,
  the banners and the cards.
- The curtain is a bit wider than a sheet. What is left over goes below, in two pieces (`curtain`).
"""
from pathlib import Path
import sys
import pack_bee
import pack_palace
from pack_baroness import TEXEL
from pack_clown import SIDE as SHEET
from pack_grim import fill, whole_pieces
from pack_palace import ROOT, SIDE, TOP, PalaceAtlas

GROUPS = """
Portrait HatBack HatFront Platform Spade SpadeFly Clover CloverFly Diamond DiamondFly Heart HeartFly
OrbBlue OrbGold Dust
Intro IntroContinue+HandContinue
IdleStart+HandIdle Idle
AttackStart
Attack
AttackEnd
Death
"""
BG_GROUPS = """
Back
Fog Mist Roses Rose
Banners
Cards Ground Skull Flowers
"""
# core/src/levels/dice_palace/rabbit/view.rs and shared/render_dice_rabbit.cpp.
WIDE = (SHEET - 2 - TEXEL) // TEXEL  # Cells of 8 units that fit across a sheet.
BOSS = 604, 130
STILL = {"Back": (.56, 58.75), "Fog": (163.56, -100.25), "Rose": (191.56, -261), "Cards": (-65.44, -105.25),
         "Roses": (2.56, -91.25), "Ground": (15, -246), "Banners": (29.96, 200), "Yellow": (108.56, 93.75),
         "Blue": (-73.44, -16), "Skull": (15.21, -246), "Flowers": (501.21, -317.82), "Mist": (-430.79, -224.82)}


class RabbitAtlas(PalaceAtlas):
    edge = SIDE + 40  # The camera goes from -40 to 30.
    whole = r"Orb|Spade|Clover|Diamond|Heart|Platform|Portrait"

    def still(self, name):
        return BOSS if name.startswith(("Intro", "Idle", "Attack", "Death", "Hand", "Hat")) else None


class Scenery(PalaceAtlas):
    edge, top = SIDE + 56, TOP + 8  # The nearest layers move 1.35 times what the camera does; `Mist` goes round, 5 pixels away.
    half = "Yellow Blue"

    def still(self, name):
        return STILL[name]


def apart(steps, loose, ordered):
    return loose + fill(steps, [], ordered)


def curtain(ink):
    tall, wide = ink.shape
    if wide <= WIDE or not ink.mean() > .9:
        return whole_pieces(ink)
    half = (tall + 1) // 2
    return [(0, 0, WIDE, tall), (WIDE, 0, wide, half), (WIDE, half, wide, tall)]


def pack(atlas, *more):
    scenery = isinstance(atlas, Scenery)
    pack_bee.fill, pack_bee.whole_pieces = (apart, curtain) if scenery else (fill, whole_pieces)
    return pack_bee.pack(atlas, *more)


def build(out):
    if pack_palace.up_to_date("rabbit", out):
        return print("dice_rabbit: hojas al dia")
    pack_palace.pack = pack
    pack_palace.build("rabbit", out, lambda: RabbitAtlas("rabbit"), GROUPS, lambda: Scenery("rabbit", True), BG_GROUPS)
    pack_palace.pack, pack_bee.fill, pack_bee.whole_pieces = pack_bee.pack, fill, whole_pieces


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
