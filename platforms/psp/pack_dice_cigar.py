"""Mr. Wheezy's sheets for the PSP: assets/dice_cigar_*.qoi at the size of the console's screen.

    python platforms/psp/pack_dice_cigar.py [assets folder of the console]

As in pack_palace.py. What this one adds:

- The wall of smokers scrolls and is drawn a bit larger than its size (`smokers_scale`): the whole loop is enlarged once
  and cut in two, each half with the start of the next one at its side (`wall`). On the console its scale is 1.
- The smoke at the top is the one of Chips Bettigan, drawn with Screen: half size, on sheets of its own (`half_pages` on)
  and with its black clear. Its two halves go in one piece (`SmokeTopL`; `SmokeTopR` is empty).
- The three fires share a clock and none of them moves: what the nearer ones and the ashtrays hide of each frame is not
  stored (`FRONTS`).
"""
from functools import lru_cache
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
import pack_bee
import pack_palace
from pack_bee import UNIT
from pack_dice_chips import BLACK, tidy
from pack_grim import cut_loop, up
from pack_palace import ROOT, SIDE, PalaceAtlas
from pack_robot import MARGIN, SOLID

GROUPS = """
Portrait Spit Trail Ghost WispA WispB WispC RestTop RestBottom LeftoverTop LeftoverBottom HiddenTop HiddenBottom Hidden
SmokeA SmokeABack SmokeB SmokeBBack
Idle
Intro+IntroArm+IntroFlame Wake+WakeArm+WakeFlame
Attack
Vanish+VanishTop+VanishBottom
Appear+AppearTop+AppearBottom
Death DeathLoop
"""
BG_GROUPS = """
LeftTray LeftTrayFront RightTray RightTrayFront
SmokersL SmokersR SmokeBottom SmokeLeft SmokeRight SmokeFront
FireFar
FireMid
FireNear
"""
# core/src/levels/dice_palace/cigar/smoker.rs and shared/render_dice_cigar.cpp. The boss changes sides: only his height counts.
BOSS, ARM = (0, 116), (-1, 286)
STILL = {"FireFar": (-2.649, -79.741), "FireMid": (22.701, -143.741), "FireNear": (-10.649, -181.741),
         "SmokeBottom": (-17, -109.741), "LeftTray": (-444, -216), "LeftTrayFront": (-450, -252),
         "RightTray": (418, -216), "RightTrayFront": (421, -216)}
LOOSE = re.compile(r"Spit|Trail|Ghost|Wisp|Smoke|Portrait")


FRONTS = {"FireFar": ("FireMid", "LeftTray", "RightTray", "FireNear"), "FireMid": ("LeftTray", "RightTray", "FireNear")}


class CigarAtlas(PalaceAtlas):
    edge = SIDE + 30  # The camera goes from -30 to 0.
    whole = r"Trail|Spit|Portrait"

    def still(self, name):
        if self.space.endswith("_bg"):
            return STILL.get(name)
        return None if LOOSE.match(name) else ARM if re.search("Arm|Flame", name) else BOSS


class Scenery(CigarAtlas):
    half = "SmokeTopL SmokeTopR"

    def neutral(self, name):
        return 0 if name == "SmokeTopL" else None

    def drawings(self, name):
        if name.startswith("Smokers"):
            yield self.wall()[name[-1]]
        elif name == "SmokeTopR":
            yield from [None] * len(self.rows(name))
        elif name == "SmokeTopL":
            for left, right in zip(self.rows("SmokeTopL"), self.rows("SmokeTopR")):
                top = min(left[6], right[6])
                x = left[5] // pack_bee.HALF * pack_bee.HALF
                y = top // pack_bee.HALF * pack_bee.HALF
                w, h = right[5] + right[3] - x, max(row[6] + row[4] for row in (left, right)) - y
                yield (left, right), lambda pair=(left, right), at=(x, y, w, h): self.smoke(pair, at), x, y, w, h
        else:
            yield from super().drawings(name)

    def extra(self, name, n):
        """What is drawn over this frame, always in the same place: ((drawing, x, y), ...)."""
        rows = ((self.rows(front), STILL[front]) for front in FRONTS.get(name, ()))
        return tuple((frames[n % len(frames)], *at) for frames, at in rows)

    def hide(self, picture, row, extra):
        if not extra:
            return None
        out = np.zeros((picture.height, picture.width), bool)
        x, y = STILL["FireFar" if row in self.rows("FireFar") else "FireMid"]
        for front, fx, fy in extra:
            solid = self.solid(front)
            dx, dy = round(row[5] + x - front[5] - fx), round(row[6] - y - front[6] + fy)
            x0, y0 = max(0, -dx), max(0, -dy)
            x1, y1 = min(row[3], front[3] - dx), min(row[4], front[4] - dy)
            if x1 > x0 and y1 > y0:
                out[y0:y1, x0:x1] |= solid[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
        return out

    @lru_cache(None)
    def solid(self, row):
        """Where a drawing lets nobody see behind, even if the console moves it a pixel."""
        alpha = self.image(row, 1).getchannel("A").point(lambda a: 255 * (a >= SOLID))
        alpha = Image.fromarray(np.pad(np.asarray(alpha), MARGIN))
        return np.asarray(alpha.filter(ImageFilter.MinFilter(2 * MARGIN + 1)))[MARGIN:-MARGIN, MARGIN:-MARGIN] > 0

    def smoke(self, pair, at):
        out = Image.new("RGBA", at[2:], (0, 0, 0, 255))
        for row in pair:
            out.paste(self.image(row, 1), (row[5] - at[0], row[6] - at[1]))
        pixels = np.array(out)
        pixels[pixels[..., 3] < 255] = 0
        pixels[pixels[..., :3].max(-1) <= BLACK] = 0
        pixels[..., 3] = 255
        return Image.fromarray(pixels)

    @lru_cache(None)
    def wall(self):
        """{half: drawing} of the loop, already at the size of the scene."""
        halves = [self.rows(name)[0] for name in ("SmokersL", "SmokersR")]
        text = (ROOT / "shared/dice_cigar_atlas.h").read_text(encoding="utf8")
        width = round(float(re.search(r"smokers_width = ([\d.]+)f", text)[1]))
        scale = float(re.search(r"smokers_scale = ([\d.]+)f", text)[1])
        across = sum(row[3] for row in halves)
        tall = max(row[6] + row[4] for row in halves) - min(row[6] for row in halves)
        strip = Image.new("RGBA", (3 * across, tall))
        for copy in range(3):
            for row in halves:
                strip.paste(self.image(row, 1), (copy * across + row[5] - halves[0][5], row[6] - min(r[6] for r in halves)))
        strip = strip.resize((3 * width, round(tall * scale)), Image.Resampling.LANCZOS)
        ox, oy = round(halves[0][5] * scale), round(min(row[6] for row in halves) * scale)
        middle, found = up(width // 2), {}
        for half, left, wide in (("L", 0, middle), ("R", middle, width - middle)):
            box = width + left - UNIT, 0, width + left + up(wide) + UNIT, strip.height
            picture = Image.new("RGBA", (1, 1))
            picture.info["pieces"] = cut_loop(np.asarray(strip.crop(box)), wide)
            found[half] = ("wall", half), lambda picture=picture: picture, ox + left, oy, wide, strip.height
        return found


def roots(atlas):
    text = (ROOT / "shared/dice_cigar_atlas.h").read_text(encoding="utf8")
    return re.search(r"static constexpr (float ghost_root.*;)", text)[1].join(("inline constexpr ", "\n"))


def build(out):
    if pack_palace.up_to_date("cigar", out):
        return print("dice_cigar: hojas al dia")
    cut = pack_bee.cut
    pack_bee.cut = lambda image, *more: image.info["pieces"] if "pieces" in image.info else cut(image, *more)
    pack_palace.build("cigar", out, lambda: CigarAtlas("cigar"), GROUPS, lambda: Scenery("cigar", True), BG_GROUPS, roots)
    pack_bee.cut = cut
    tidy(out, "dice_cigar")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
