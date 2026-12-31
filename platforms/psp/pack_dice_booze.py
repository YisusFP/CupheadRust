"""Tipsy Troop's sheets for the PSP: assets/dice_booze_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_booze.py [assets folder of the console]

As in pack_palace.py. The whole fight fits in the texture cache, so the groups only keep together what shares colours.
The lamps swing and the guests fade in and out: each of them is one piece, on one sheet.
"""
from pathlib import Path
import sys
import pack_palace
from pack_palace import ROOT, PalaceAtlas

GROUPS = """
Portrait OliveAppear OliveFly OliveSpit OliveDeath Pimento PimentoPink
Spray Wave
DecanterIntro DecanterIdle
DecanterAttack DecanterDeath
MartiniIntro MartiniIdle MartiniAttack MartiniDeath
TumblerIntro TumblerIdle TumblerStart TumblerHold TumblerAttack TumblerDeath
"""
BG_GROUPS = """
Backdrop Front
Ground Table4 Table3 CigarAshtray LeftPlant PottedPlant Ghost Table2 Drinks2 Table1 Drinks1
Spotlight1 Spotlight2 Spotlight3 Spotlight4 DemonPair TiredDemon MobCouple HorseSkeleton FloatingDemon BeastLady DemonLord DemonLordArm FurStoleWoman FancyCouple
"""
# core/src/levels/dice_palace/booze/view.rs and shared/render_dice_booze.cpp.
STILL = {"Decanter": (536, 119), "Martini": (219, 9), "Tumbler": (-127, -195), "Wave": (-127, -195),
         "Backdrop": (-6.8, 66.2), "Ground": (-17, -301), "Front": (-19, -161), "LeftPlant": (-575.7, 151.8), "FancyCouple": (495, 42.5)}


class BoozeAtlas(PalaceAtlas):
    whole = r"Spotlight|DemonPair|TiredDemon|MobCouple|HorseSkeleton|FloatingDemon|BeastLady|DemonLord|FurStoleWoman|FancyCouple"

    def still(self, name):
        return next((at for start, at in STILL.items() if name.startswith(start)), None)


def build(out):
    pack_palace.build("booze", out, lambda: BoozeAtlas("booze"), GROUPS, lambda: BoozeAtlas("booze", True), BG_GROUPS)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
