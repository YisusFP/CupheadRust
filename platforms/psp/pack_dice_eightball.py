"""Mangosteen's sheets for the PSP: assets/dice_eightball_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_eightball.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- The `Lit` clips, a fifth of the drawings, are not stored: the console has the silhouette of the flash for free by
  repainting the palette (shared/hit_screen.h).
- `Back` always waits enlarged, between 1.0265 and 1.05 of its size: it is stored at `BACK` and without what the edge of
  the screen hides at any moment of its sway.
- What passes in front is dark and smooth: next to the coloured balls it came out in bands, so it has its own sheet.
- The box of the mouth (`holes`) and the curves of the scenery travel with their clips: the drawing is the same as on PC.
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
from pack_palace import HERE, ROOT, SIDE, TOP, PalaceAtlas
from pack_robot import SOLID

GROUPS = """
ASmashStart ASmashLoop ASmashEnd AIdle AJump AJumpBoil ATurn AFlipBoil AFlipSmash AFlipIdle AFlipJump AFlipJumpBoil Shadow
BSmashStart BSmashLoop BSmashEnd BIdle BJump BJumpBoil BTurn BFlipBoil BFlipSmash BFlipIdle BFlipJump BFlipJumpBoil
CSmashStart CSmashLoop CSmashEnd CIdle CJump CJumpBoil CTurn CFlipBoil CFlipSmash CFlipIdle CFlipJump CFlipJumpBoil
DustBack+DustFront Portrait Shot Charge+ChargeBack Portal Flash
AttackStart Attack AttackEnd
MiddleIdle
RightToMiddle MiddleToRight MiddleToLeft LeftToMiddle
RightIdle
LeftIdle
IntroStart Intro
Death+SplashBack+SplashFront
"""
BG_GROUPS = """
Back
Table Cue
Rack Blue Green Purple Stripe Orange Red Yolk
FrontCue FrontRed FrontStripe
"""
# shared/render_dice_eightball.cpp
AT, FLOOR = (-13, 153), (-13, 153 - 332)
TABLE = 11.235, -292.8391
BACK, SMALLEST = 1.04, 1.0265  # `BACK_SCALE` there, and the least that its sway leaves of it.
CAMERA = 30  # To each side.
DARK = 7


class EightBallAtlas(PalaceAtlas):
    edge = SIDE + CAMERA
    whole = r"Shot"  # It turns: in one piece.

    def __init__(self, name, scenery=False):
        super().__init__(name, scenery)
        kept = sum(not n.startswith("Lit") for n in self.names)
        self.names, self.clips, self.scale = self.names[:kept], self.clips[:kept], self.scale[:kept]
        self.frames = self.frames[:sum(c[1] for c in self.clips)]
        assert not any(n.startswith("Lit") for n in self.names)

    def still(self, name):
        if self.space.endswith("_bg"):
            return TABLE if name == "Table" else None
        return FLOOR if name.startswith("Splash") else AT if re.match("Intro|Right|Middle|Left|Attack|Death", name) else None

    def drawings(self, name):
        if name != "Back":
            yield from super().drawings(name)
            return
        row, = self.rows(name)
        left, top = row[5] * BACK // UNIT * UNIT, row[6] * BACK // UNIT * UNIT
        wide, tall = up((row[5] + row[3]) * BACK - left, UNIT), up((row[6] + row[4]) * BACK - top, UNIT)
        left, top, wide, tall = map(int, (left, top, wide, tall))
        yield ("back", row), partial(self.back, row, left, top, wide, tall), left, top, wide, tall

    def back(self, row, left, top, wide, tall):
        x, y = left / BACK - row[5], top / BACK - row[6]
        rim = 2 * UNIT
        paper = Image.new("RGBA", (row[3] + 2 * rim, row[4] + 2 * rim))
        paper.paste(self.image(row, 1), (rim, rim))
        x, y = x + rim, y + rim
        pixels = np.array(paper.resize((wide, tall), Image.Resampling.LANCZOS, (x, y, x + wide / BACK, y + tall / BACK)))
        least = SMALLEST / BACK
        pixels[:, np.abs(np.arange(wide) + left) * least > self.edge + UNIT] = 0
        pixels[np.abs(np.arange(tall) + top) * least > TOP + UNIT] = 0
        return Image.fromarray(pixels)


def apart(steps, loose, ordered):
    return loose + fill(steps, [], ordered)


def pack(atlas, *more):
    pack_bee.fill = apart if atlas.space.endswith("_bg") else fill
    return pack_bee.pack(atlas, *more)


def tables(_):
    """What render_dice_eightball.cpp asks for besides its clips. pack_palace.build has no room of its own for the scenery."""
    text = (ROOT / "shared/dice_eightball_atlas.h").read_text(encoding="utf8")
    actors, scenery = text.split("\nnamespace dice_eightball_bg")
    hole = re.search(r"struct Hole \{.*?\bholes\[\] = \{.*?\n\};", actors, re.S)[0]
    sway = re.search(r"struct Key \{.*?\btracks\[\]\[?\d*\]? = \{.*?\n\};\n[^\n]*\blengths\[\] = [^\n]*;", scenery, re.S)[0]
    hole, sway = (part.replace("static constexpr", "inline constexpr") for part in (hole, sway))
    return f"{hole}\n}}\nnamespace dice_eightball_bg {{\n{sway}\n}}\nnamespace dice_eightball_art {{\n"


def firm(out):
    """As in pack_dice_horse.py: the almost solid goes back to solid, or occlusion.h does not count on it, and his ink to
    black."""
    text = (HERE / "dice_eightball_sheets.h").read_text(encoding="utf8")
    for space in ("", "_bg"):
        pages = re.search(rf"namespace dice_eightball_{space[1:] or 'art'} \{{\nconstexpr int pages = (\d+)", text)
        for number in range(int(pages[1])):
            path = out / f"dice_eightball{space}_atlas_{number}.gu"
            raw = bytearray(path.read_bytes())
            palette = np.frombuffer(raw, np.uint8, 1024, 16).reshape(256, 4)
            solid = palette[:, 3] >= SOLID
            palette[solid, 3] = 255
            if not space:
                palette[solid & (palette[:, :3].max(1) <= DARK)] = 0, 0, 0, 255
            path.write_bytes(raw)


def build(out):
    if pack_palace.up_to_date("eightball", out):
        return print("dice_eightball: hojas al dia")
    pack_palace.pack = pack
    pack_palace.build("eightball", out, lambda: EightBallAtlas("eightball"), GROUPS,
                      lambda: EightBallAtlas("eightball", True), BG_GROUPS, tables)
    pack_palace.pack, pack_bee.fill = pack_bee.pack, fill
    firm(out)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
