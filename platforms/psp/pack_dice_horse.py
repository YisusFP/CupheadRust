"""Phear Lap's sheets for the PSP: assets/dice_horse_*.qoi at the size of the console's screen, with the plane.

    python platforms/psp/pack_dice_horse.py [assets folder of the console]

As in pack_palace.py; the plane comes from pack_djimmi.py, as in pack_mermaid.py. What this one adds:

- Every layer of the track scrolls. On the console each one is a single drawing at the size of the scene (`unit` and
  `scale` of `layers` become 1), measured from its corner, which the console puts on a whole pixel. Those that meet their
  own copy go on for a few pixels with what follows, so that the union never shows.
- What runs past in front of the camera is out of focus in the original: half size, on sheets of its own (`half_pages`
  on), with the lights and the vignette, which are gradients, apart from what has colour.
- The clips of the plane are the ones of Cala Maria, already in the EBOOT: only the frames change.
"""
from functools import partial
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image
import pack_baroness
import pack_mermaid
import pack_palace
from pack_bee import HALF, SPLIT, UNIT, pack, up
from pack_palace import HERE, ROOT, TOP, PalaceAtlas
from pack_wally import Tables

GROUPS = """
PuffA PuffB PuffC ShrinkFx GrowFx HitDust HitSpark ParrySpark ExSpark SmallDeathA SmallDeathB Portrait Gift ShoeA ShoeB ShoePinkA ShoePinkB
RunA RunB CaddyA CaddyB CaddyC Cloaked Crouch Leap LeapLoop Spring Hidden
Magnet MagnetZap MagnetPop MagnetTrailA MagnetTrailB MagnetTrailC MagnetTrailD MagnetTrailE MagnetTrailF Bomb BombBlast BombDust
GiftBurst
Idle
Attack
Intro+IntroBody
Death
"""
BG_GROUPS = """
FarSky FarTrees03Loop FarTrees02Loop FarTrees01Loop
FarBushesLoop FarGrassLoop FarFenceFence MidTrackBelowLoop FarTrackLoop NearTrackBelowLoop NearTrackLoop NearGrassLoop NearBushesLoop
FarSmallPorch01 FarSmallPorch02 FarSmallPorch03 FarBigPorch01 FarBigPorch02 FarBigPorch03 FarBleachers01 FarBleachers02 FarBleachers03 FarGhostLoop
"""
BG_HALF = """
NearTrees03Loop NearTrees02Loop NearTrees01Loop NearVeryCloseTrees02 NearVeryCloseTrees01 NearLamp02 NearLamp01 NearBleacher NearBigPorch NearGhostLoop
Vignette NearLampLight02 NearLampLight01
"""
BOSS = (439, 142)  # core/src/levels/dice_palace/horse/mod.rs
NUMBER = r"-?[\d.]+"
SOLID, DARK = 240, 7  # Of 255.


class HorseAtlas(PalaceAtlas):
    whole = r"Shoe|Magnet|Hit|ParrySpark|ExSpark"

    def still(self, name):
        return BOSS if name in ("Hidden", "Intro", "IntroBody", "Idle", "Attack", "Death") else None


class Layer:
    def __init__(self, row):
        self.clip, self.front, self.twice = row[0], row[1] == "true", row[2] == "true"
        self.start, self.x, self.y, self.left, self.top, self.unit, self.scale, self.size, self.speed = map(float, row[3:])


class Track(PalaceAtlas):
    """One drawing per clip: its two halves together, at the size of the scene."""

    def __init__(self, name):
        super().__init__(name, True)
        text = (ROOT / f"shared/dice_{name}_atlas.h").read_text(encoding="utf8")
        table = text.split("Layer layers[] = {")[1].split("};")[0]
        self.layers = [Layer(re.split(r",\s*", re.sub(rf"({NUMBER})f\b", r"\1", row)))
                       for row in re.findall(r"\{([^{}]+)\}", table)]
        self.half = BG_HALF
        self.clips = [(i, 1, "1.0f", "false") for i in range(len(self.names))]
        self.rows_of = {n: self.frames[a:a + b] for n, (a, b) in zip(self.names, self.old_clips(text))}

    def old_clips(self, text):
        text = text.split(f"namespace {self.space}")[1].split(" clips[]")[1].split("};")[0]
        return [(int(a), int(b)) for a, b in re.findall(r"\{(\d+), (\d+), ", text)]

    def drawings(self, name):
        mine = [layer for layer in self.layers if layer.clip == name]
        assert len({(l.unit, l.scale, l.y, l.top, l.size) for l in mine}) == 1, name
        layer, rows = mine[0], self.rows_of[name]
        k = layer.unit * layer.scale
        w, h = round(sum(r[3] for r in rows) * k), round(rows[0][4] * k)
        turn = round(layer.size * layer.scale) if layer.twice and layer.size * layer.scale < w + .75 else 0
        # It meets its copy: past its end comes what follows, up to a whole texel and a bit more.
        wide = max(up(w, UNIT), up(turn, UNIT) + UNIT) if turn else w
        yield (name, w, h), partial(self.strip, layer, rows, w, h, turn, wide), 0, 0, wide, h

    def strip(self, layer, rows, w, h, turn, wide):
        long = Image.new("RGBA", (sum(r[3] for r in rows), rows[0][4]))
        at = 0
        for row in rows:
            long.paste(self.image(row, 1), (at, 0))
            at += row[3]
        pixels = np.array(long if long.size == (w, h) else long.resize((w, h), Image.Resampling.LANCZOS))
        if turn:
            pixels = pixels[:, [x if x < w else x - turn for x in range(wide)]]
        # What is always above or below the screen: a drawing grows down from its top.
        y = layer.y + layer.top * layer.scale - np.arange(h)
        pixels[np.abs(y) > TOP, 3] = 0
        return Image.fromarray(pixels)

    def text(self):
        def f(v):
            return f"{v:.3f}f"
        rows = "".join(f"{{{l.clip},{str(l.front).lower()},{str(l.twice).lower()},{f(l.start)},{f(l.x)},{f(l.y)},{f(l.left * l.scale)},"
                       f"{f(l.top * l.scale)},{f(l.size * l.scale)},{f(l.size)},{f(l.speed)}}},\n" for l in self.layers)
        return ("// Como en shared/dice_horse_atlas.h. `step`: de una copia a la siguiente. `left` y `top`, ya en la escena.\n"
                "struct Layer { uint8_t clip; bool front, twice; float start, x, y, left, top, step, size, speed; };\n"
                "inline constexpr Layer layers[] = {\n" + rows + "};\n")


def firm(out, pages):
    """k-means mixes the solid ink with its own soft edge and leaves it at 250 of 255: it would hide nothing (occlusion.h
    asks for 252) and the black silhouettes would come out grey. The almost solid goes back to solid, and the almost black
    to black."""
    for number in range(pages):
        path = out / f"dice_horse_bg_atlas_{number}.gu"
        raw = bytearray(path.read_bytes())
        palette = np.frombuffer(raw, np.uint8, 1024, 16).reshape(256, 4)
        solid = palette[:, 3] >= SOLID
        palette[solid, 3] = 255
        palette[solid & (palette[:, :3].max(1) <= DARK)] = 0, 0, 0, 255
        path.write_bytes(raw)


def plane_text(segments, clips):
    """The plane. Its clips are declared only if they are not the ones of Cala Maria."""
    text = "namespace dice_horse_plane {\n// Primera hoja de cada grupo; las del super, a 1/4, van al final.\nconstexpr int "
    text += ", ".join(f"{name} = {first}" for name, first in segments) + ";\n"
    if clips in (HERE / "mermaid_sheets.h").read_text(encoding="utf8").replace("\r\n", "\n"):
        return text + "".join(f"using mermaid_plane::{name}_clips;\n" for name in ("main", "extra", "parry"))
    return text + clips


def up_to_date(out):
    header = HERE / "dice_horse_sheets.h"
    if not pack_palace.up_to_date("horse", out) or not header.is_file():
        return False
    sources = [ROOT / "shared" / f"{stem}.h" for stem in ("blimp_atlas", "blimp_extra_atlas", "cuphead_atlas")]
    sources += [HERE / f"pack_{n}.py" for n in ("mermaid", "djimmi")] + [HERE / "mug_tiles.inc", HERE / "mermaid_sheets.h"]
    return (out / "dice_horse.tab").stat().st_mtime > max(p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("dice_horse: hojas al dia")
    out.mkdir(parents=True, exist_ok=True)
    before = pack_baroness.UNIT, pack_baroness.SPLIT
    pack_baroness.SPLIT = SPLIT
    tab = Tables("dice_horse")
    text = pack(HorseAtlas("horse"), [(GROUPS, UNIT)], "dice_horse_art", out, tab)
    own = int(re.search(r"pages = (\d+)", text)[1])
    pack_baroness.UNIT, pack_baroness.SPLIT = UNIT, before[1]
    segments, total, clips = pack_mermaid.plane(out, own, tab, "dice_horse")
    pack_baroness.SPLIT = SPLIT
    text = text.replace(f"pages = {own};", f"pages = {total};\nconstexpr int boss_pages = {own};", 1)
    text = ("#pragma once\n// platforms/psp/pack_dice_horse.py. Include atlas_types.h first.\n#include \"mermaid_sheets.h\"\n"
            + text + tab.declare("dice_horse_art") + "}\n")
    track = Track("horse")
    text += pack(track, [(BG_GROUPS, UNIT), (BG_HALF, HALF)], "dice_horse_bg", out, tab) + tab.declare("dice_horse_bg")
    firm(out, int(re.search(r"namespace dice_horse_bg \{\nconstexpr int pages = (\d+)", text)[1]))
    text += track.text() + "}\n" + plane_text(segments, clips) + tab.declare("dice_horse_plane") + "}\n" + tab.text()
    pack_baroness.UNIT, pack_baroness.SPLIT = before
    (out / "dice_horse.tab").write_bytes(tab.data)
    print(f"dice_horse.tab: {len(tab.data)} bytes", flush=True)
    target = HERE / "dice_horse_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("dice_horse_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
