"""Pirouletta's sheets for the PSP: assets/dice_roulette_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_roulette.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- The chips wait at 0.83 of their size, with their sheen a bit lower: those clips are stored already like that (`SMALL`)
  and the console draws them at 1. The ones that grow while they turn are stored whole.
- Of the people at the back, what the table and the top of the screen always hide is not stored, wherever their sway
  takes them (`BACK`).
- Each colour of the scenery has its own sheet: grey, green and red.
- The curves of the hands travel with their clips (`curves`): the drawing is the same as on PC.
"""
from functools import partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_bee
import pack_palace
from pack_bee import UNIT, up
from pack_grim import fill
from pack_palace import HERE, ROOT, SIDE, PalaceAtlas
from pack_robot import SOLID

GROUPS = """
Portrait Fall SplashA SplashB SplashC IdleA IdleB SheenA SheenB TurnA TurnB TurnPink OpenA OpenB Sparkles AttackTop
Wait Intro
Travel
AttackStart
AttackLoop Launch
AttackEnd
Death
"""
BG_GROUPS = """
Back Hand1 Hand2 Hand3 Hand4 Hand5
Ground Chips
Curtains StripA StripB
"""
# shared/render_dice_roulette.cpp and core/src/levels/dice_palace/roulette/. She goes from side to side: only her height counts.
WHEEL, LAUNCH = (0, -3), (0, 278)
STILL = {"Ground": (12.759, -245.2896), "Curtains": (3.7585, 91.7105), "Chips": (-82.23, -332.583),
         "StripA": (-520.23, -327.583), "StripB": (485.77, -265.583)}
BACK = -384, 262  # Rows of `Back`, from its anchor. With its sway, above y = 376 and below -215, where the table is solid.
CHIP = .83  # `CHIP_SCALE`
SMALL = {"IdleA": 0, "IdleB": 0, "SheenA": 2.9, "SheenB": 2.9, "Sparkles": 5}  # What each one goes down, before its scale.


class RouletteAtlas(PalaceAtlas):
    edge = SIDE + 50  # The camera goes from -50 to 50, and the nearest layers go with it in part.
    whole = r"Turn|Sheen|Sparkles|Portrait|Hand"  # They fade, grow or turn: in one piece.

    def still(self, name):
        if self.space.endswith("_bg"):
            return STILL.get(name)
        return LAUNCH if name == "Launch" else WHEEL if re.match("Wait|Intro|Travel|Attack|Death", name) else None

    def extra(self, name, n):
        return name if name == "Back" else None

    def hide(self, picture, row, extra):
        if not extra:
            return None
        rows = np.arange(picture.height) + row[6]
        return np.repeat(((rows < BACK[0]) | (rows >= BACK[1]))[:, None], picture.width, 1)

    def drawings(self, name):
        if name not in SMALL:
            yield from super().drawings(name)
            return
        for row in self.rows(name):
            left, top = (row[5] * CHIP) // UNIT * UNIT, ((row[6] + SMALL[name]) * CHIP) // UNIT * UNIT
            wide = up((row[5] + row[3]) * CHIP - left, UNIT)
            tall = up((row[6] + row[4] + SMALL[name]) * CHIP - top, UNIT)
            left, top, wide, tall = map(int, (left, top, wide, tall))
            yield ("small", row, SMALL[name]), partial(self.small, row, SMALL[name], left, top, wide, tall), left, top, wide, tall

    def small(self, row, down, left, top, wide, tall):
        rim = 2 * UNIT
        paper = Image.new("RGBA", (row[3] + 2 * rim, row[4] + 2 * rim))
        paper.paste(self.image(row, 1), (rim, rim))
        x, y = left / CHIP - row[5] + rim, top / CHIP - down - row[6] + rim
        out = paper.resize((wide, tall), Image.Resampling.LANCZOS, (x, y, x + wide / CHIP, y + tall / CHIP))
        out.info["whole"] = True
        return out


def apart(steps, loose, ordered):
    return loose + fill(steps, [], ordered)


def pack(atlas, *more):
    pack_bee.fill = apart if atlas.space.endswith("_bg") else fill
    return pack_bee.pack(atlas, *more)


def curves(_):
    """What render_dice_roulette.cpp asks of the scenery besides its clips. pack_palace.build has no room of its own for it."""
    text = (ROOT / "shared/dice_roulette_atlas.h").read_text(encoding="utf8")
    actors, scenery = text.split("\nnamespace dice_roulette_bg")
    half = [re.search(r"static constexpr float half\[\]\[2\] = \{.*?\n\};", part, re.S)[0] for part in (actors, scenery)]
    sway = re.search(r"struct Key \{.*?\bsways\[\] = \{.*?\n\};", scenery, re.S)[0]
    here, there = (part.replace("static constexpr", "inline constexpr") for part in (half[0], half[1] + "\n" + sway))
    return f"{here}\n}}\nnamespace dice_roulette_bg {{\n{there}\n}}\nnamespace dice_roulette_art {{\n"


def firm(out):
    """As in pack_dice_horse.py: the almost solid goes back to solid, or occlusion.h does not count on it."""
    text = (HERE / "dice_roulette_sheets.h").read_text(encoding="utf8")
    for space in ("", "_bg"):
        pages = re.search(rf"namespace dice_roulette_{space[1:] or 'art'} \{{\nconstexpr int pages = (\d+)", text)
        for number in range(int(pages[1])):
            path = out / f"dice_roulette{space}_atlas_{number}.gu"
            raw = bytearray(path.read_bytes())
            palette = np.frombuffer(raw, np.uint8, 1024, 16).reshape(256, 4)
            palette[palette[:, 3] >= SOLID, 3] = 255
            path.write_bytes(raw)


def build(out):
    if pack_palace.up_to_date("roulette", out):
        return print("dice_roulette: hojas al dia")
    pack_palace.pack = pack
    pack_palace.build("roulette", out, lambda: RouletteAtlas("roulette"), GROUPS,
                      lambda: RouletteAtlas("roulette", True), BG_GROUPS, curves)
    pack_palace.pack, pack_bee.fill = pack_bee.pack, fill
    firm(out)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
