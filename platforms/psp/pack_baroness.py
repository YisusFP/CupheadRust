"""The Baroness' sheets for the PSP: assets/baroness_*.png repacked at the size of the console's screen.

    python platforms/psp/pack_baroness.py [assets folder of the console]

Same idea as pack_clown.py (one texel per pixel, grouped by moment of the fight), with two additions, because the
castle is most of the screen and is drawn as up to eight sprites on top of each other:

- What another layer of the same frame always covers is left out: the roof behind the walls, the floor of the mouth...
- A sprite may be cut into several rectangles, so the empty middle of a large frame takes no memory and no fill.

Writes baroness_atlas_N.gu, baroness_bg_atlas_N.gu and baroness_sheets.h. Clips and frames are the ones in
shared/baroness_atlas.h and shared/baroness_bg_atlas.h; `parts` says where the pieces of each frame are.
"""
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image, ImageFilter
from pack_clown import SIDE, INK, Atlas, encode, up

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
UNIT, TEXEL = 8, 3      # 8 scene pixels are 3 texels: 480x272 out of 1280x720
SPLIT = 4000            # Texels a cut has to save. Each piece is one more rectangle to draw.
SOLID, MARGIN = 250, 4  # A layer hides what is this far inside its opaque ink
RIM = 4

GROUPS = [
    "Platform FlapL FlapR FlapFastL FlapFastR Sweat Pop0 PopFx0 Pop1 PopFx1 Pop2 PopFx2",
    "Bean BeanDie PinkBean PinkBeanDie",
    "BeanDieB PinkBeanDieB Poof",
    "GumBody0 GumLid0 GumBody1 GumLid1 GumBody2 GumLid2 GumBody3 GumLid3 GumBody4 GumLid4 GumLid5 GumLid6 GumLid7 "
    "GumLid8 GumLid9 GumLid10 GumLegs GumShadow GumDust GumSpark Ball0 Ball1 Ball2 Ball3 Ball4 Ball5 BallTrail "
    "BallDie0 BallDie1 BallDie2 BallDie5",
    "GumBroken GumBrokenTurn GumHead",
    "WaffleFlap WaffleTurn WaffleTuck WaffleTuckLoop",
    "WaffleMouth WafflePart0 WafflePart1 WafflePart2 WafflePart3 WafflePart4 WafflePart5 WafflePart6 "
    "WafflePart7 WaffleTrail WaffleTrailDie WaffleSplit WaffleReturn WaffleReform",
    "WafflePain WaffleDeadMouth",
    "CornTurnA CornBetween CornTurnB CornTurnEnd TinyAppear Tiny TinyDeath",
    "CornDeathStart CornDeath",
    "CakeStart CakeUp CakeCurl CakeFall CakeFlat CakeHold SplashA SplashB SplashC",
    "CakeDeath",
    "Jaw JawTurn MiniBlue MiniBlueTurn MiniBlueDie MiniBlueDie2 MiniRed MiniRedTurn MiniRedDie MiniRedDie2",
    "JawDeath JawGhost",
    "Head Mint MintShine MintShadow",
]
# Clips of the atlas that the game never shows (checked against Steam): they take no memory.
UNUSED = {"WaffleBurst", "WaffleDead"}
BG_GROUPS = [
    "Sky Far Near Fence Floor HillsA HillsB Cloud1 Cloud2 Cloud3 Cloud4 Cloud5 Candy1 Candy2 Candy3 Candy4 Low Mid "
    "Lantern FarLantern Ground FloorFix FloorEnd Border FenceEnd WallFix Wing1 Wing2",
    "C0_MAIN C0_BLACK C0_WALL C0_TOP C0_BLINK WallStill BlackStill",
    "C1_MAIN C1_BLACK C2_MAIN C2_BLACK C2_TOP C2_BOTTOM C3_MAIN C3_BLACK Eyes EyesTop",
    "Lady1 Lady2",
    "Lady3 Lady4 Lady5 Lady6",
    "Lady7 Lady8 Lady9",
    "Lady10 Lady11 Lady12 Lady13 Lady14 Cane",
    "C4_MAIN C4_LADY C5_MAIN C5_LADY C5_WALL C6_MAIN C6_LADY C6_LADY_TOP C6_WALL C7_MAIN C7_LADY C7_WALL "
    "C8_MAIN C8_LADY C8_WALL C9_MAIN C9_LADY C9_WALL",
    "C10_MAIN C10_LADY C10_LADY_TOP C10_WALL C10_ARM_L C10_ARM_R C11_MAIN C11_LADY C11_LADY_TOP C11_ARM_L C11_ARM_R",
    "C12_MAIN C12_BLACK C12_WALL C12_TOP C12_BOTTOM C12_TEETH C12_LADY C12_LADY_TOP TeethOpen TeethClose",
    "ArmChaseL ArmChaseR",
    "C13_LADY C13_LADY_TOP",
    "C14_MAIN C14_WALL Defeat ArmDeathL ArmDeathR",
    "C15_MAIN C15_WALL Lady15",
    "Portrait",
]

# render_baroness_castle.h. Where each layer goes and which ones are painted over it, in the same frame.
AT = {"WALL": (188, 1), "BLACK": (187, 9), "TEETH": (183, 8)}
STILL = {"MAIN": ["TOP"], "BLACK": ["MAIN", "TOP"], "WALL": ["MAIN", "TOP"], "BOTTOM": ["MAIN", "TOP"]}
MOVED = {"TOP": ["MAIN"], "BLACK": ["MAIN"], "LADY": ["MAIN", "LADY_TOP"], "BOTTOM": ["MAIN", "TOP"],
         "WALL": ["MAIN", "TOP"]}
COVERED = {**dict.fromkeys(range(4), STILL), **dict.fromkeys(range(4, 14), MOVED)}
# Copies of what goes on top. The rim that MARGIN would leave of them is the same line drawn twice.
COPIES = "TOP", "BOTTOM", "LADY"


def hidden_ink(atlas):
    """{rectangle: mask of what is never seen}. A sprite used anywhere else has to be hidden there too."""
    uses = {}
    for clip, name in enumerate(atlas.names):
        start, count = atlas.clips[clip][:2]
        for n in range(count):
            uses.setdefault(atlas.frames[start + n][:5], []).append((name, n))
    solid = {}

    def ink(rect):
        if rect not in solid:
            page, x, y, w, h = rect
            alpha = atlas.page(page).crop((x, y, x + w, y + h)).getchannel("A").point(lambda a: 255 * (a >= SOLID))
            solid[rect] = np.asarray(alpha.filter(ImageFilter.MinFilter(2 * MARGIN + 1))) > 0
            # Nothing is known past the border of the sprite.
            for edge in (np.s_[:MARGIN], np.s_[-MARGIN:], np.s_[:, :MARGIN], np.s_[:, -MARGIN:]):
                solid[rect][edge] = False
        return solid[rect]

    found = {}
    for rect, places in uses.items():
        if not rect[3]:
            continue
        mask = np.ones((rect[4], rect[3]), bool)
        for name, n in places:
            part = re.fullmatch(r"C(\d+)_(\w+)", name)
            over = COVERED.get(int(part[1]), {}).get(part[2], []) if part else []
            here = np.zeros_like(mask)
            for other in over:
                other = f"C{part[1]}_{other}"
                if other not in atlas.names:
                    continue
                start, count = atlas.clips[atlas.names.index(other)][:2]
                cover = atlas.frames[start + min(n, count - 1)]
                if not cover[3]:
                    continue
                mine = atlas.frames[atlas.clips[atlas.names.index(name)][0] + n]
                ax, ay = AT.get(part[2], (186, 11))
                bx, by = AT.get(other.split("_", 1)[1], (186, 11))
                dx, dy = (ax + mine[5]) - (bx + cover[5]), (by - cover[6]) - (ay - mine[6])  # oy grows down
                x0, y0 = max(0, -dx), max(0, -dy)
                x1, y1 = min(rect[3], cover[3] - dx), min(rect[4], cover[4] - dy)
                if x1 > x0 and y1 > y0:
                    here[y0:y1, x0:x1] |= ink(cover[:5])[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
            mask &= here
            if not mask.any():
                break
        if mask.any():
            if all(name.split("_", 1)[-1] in COPIES for name, _ in places):
                page, x, y, w, h = rect
                alpha = np.asarray(atlas.page(page).crop((x, y, x + w, y + h)).getchannel("A"))
                rest = np.pad((alpha >= INK) & ~mask, RIM)  # Opening: whatever is thinner than the rim goes
                rest = Image.fromarray(rest.astype(np.uint8) * 255)
                rest = rest.filter(ImageFilter.MinFilter(2 * RIM + 1)).filter(ImageFilter.MaxFilter(4 * RIM + 1))
                mask |= np.asarray(rest)[RIM:-RIM, RIM:-RIM] == 0
            found[rect] = mask
    return found


def pieces(mask):
    """Rectangles (in cells of UNIT) that hold all the ink. Cuts while it saves SPLIT texels."""
    def box(x0, y0, x1, y1):
        part = mask[y0:y1, x0:x1]
        rows, cols = np.flatnonzero(part.any(1)), np.flatnonzero(part.any(0))
        return (x0 + cols[0], y0 + rows[0], x0 + cols[-1] + 1, y0 + rows[-1] + 1) if len(rows) else None

    def cost(b):
        return ((b[2] - b[0]) * TEXEL + 2) * ((b[3] - b[1]) * TEXEL + 2) if b else 0

    def cut(b):
        best = cost(b) - SPLIT, None
        for x in range(b[0] + 1, b[2]):
            two = box(b[0], b[1], x, b[3]), box(x, b[1], b[2], b[3])
            best = min(best, (cost(two[0]) + cost(two[1]), two), key=lambda e: e[0])
        for y in range(b[1] + 1, b[3]):
            two = box(b[0], b[1], b[2], y), box(b[0], y, b[2], b[3])
            best = min(best, (cost(two[0]) + cost(two[1]), two), key=lambda e: e[0])
        return [b] if best[1] is None else [p for half in best[1] if half for p in cut(half)]

    whole = box(0, 0, mask.shape[1], mask.shape[0])
    if not whole:
        return []
    out = cut(whole)
    limit = (SIDE - 2 - TEXEL) // TEXEL  # Cells that fit in a sheet
    assert all(b[2] - b[0] <= limit and b[3] - b[1] <= limit for b in out)
    return out


class Piece:
    def __init__(self, image, cell, box):
        x0, y0, x1, y1 = cell
        self.dx, self.dy = x0 * UNIT, y0 * UNIT
        self.w, self.h = min(x1 * UNIT, box[0]) - self.dx, min(y1 * UNIT, box[1]) - self.dy
        # With its real neighbours around it: pieces that touch are filtered as one.
        self.image = image[y0 * TEXEL:y1 * TEXEL + 2, x0 * TEXEL:x1 * TEXEL + 2]
        self.th, self.tw = self.image.shape[:2]


def cut_sprite(atlas, rect, mask, bleed):
    page, x, y, w, h = rect
    pixels = np.array(atlas.page(page).crop((x, y, x + w, y + h)))
    if mask is not None:
        pixels[mask] = 0
    wide, tall = up(w, UNIT), up(h, UNIT)
    # Scenery reaches its border: go on with the same colour instead of fading out.
    pixels = np.pad(pixels, ((0, tall - h), (0, wide - w), (0, 0)), mode="edge" if bleed else "constant")
    # Pillow premultiplies here: transparent paper does not stain the edges.
    small = np.asarray(Image.fromarray(pixels).resize((wide // UNIT * TEXEL, tall // UNIT * TEXEL), Image.Resampling.LANCZOS))
    ink = (pixels[..., 3] >= INK).reshape(tall // UNIT, UNIT, wide // UNIT, UNIT).any((1, 3))
    small = np.pad(small, ((1, 1), (1, 1), (0, 0)), mode="edge" if bleed else "constant")
    return [Piece(small, cell, (w, h)) for cell in pieces(ink)]


class Sheet:
    """Skyline packer. Pieces start on multiples of TEXEL and carry one spare texel around them."""

    def __init__(self):
        self.sky, self.items = np.zeros(SIDE, int), []

    def place(self, piece):
        w, h = piece.tw, piece.th
        best = None
        for x in range(TEXEL - 1, SIDE - w + 1, TEXEL):
            top = up(int(self.sky[x:x + w].max()) + 1, TEXEL) - 1
            if top + h <= SIDE and (best is None or top < best[0]):
                best = top, x
        if best is None:
            return False
        y, x = best
        self.sky[x:x + w] = y + h
        self.items.append((piece, x, y))
        return True

    def pixels(self):
        sheet = np.zeros((SIDE, SIDE, 4), np.uint8)
        for piece, x, y in self.items:
            sheet[y:y + piece.th, x:x + piece.tw] = piece.image
        return sheet


def pack(atlas, groups, space, out, tab=None):
    listed = [names.split() for names in groups]
    rest = set(atlas.names) - {n for names in listed for n in names} - UNUSED
    listed.append([n for n in atlas.names if n in rest])
    bg = space == "baroness_bg"
    hidden = hidden_ink(atlas) if bg else {}
    scenery = set(groups[0].split()) if bg else set()
    where, sheets, loose, used = {}, [], [], {}
    for names in listed:
        cuts = []
        for name in names:
            start, count = atlas.clips[atlas.names.index(name)][:2]
            for row in atlas.frames[start:start + count]:
                rect = row[:5]
                if rect not in where:
                    where[rect] = cut_sprite(atlas, rect, hidden.get(rect), name in scenery) if rect[3] else []
                    cuts += where[rect]
        mine = []
        for piece in sorted(cuts, key=lambda p: -p.th):
            sheet = next((s for s in (mine or loose) if s.place(piece)), None)
            if sheet is None:
                sheet = Sheet()
                sheets.append(sheet)
                assert sheet.place(piece)
            if sheet not in mine:
                mine.append(sheet)
        for name in names:
            used[name] = len(mine)
        loose = mine[-1:]  # Small groups finish the sheet that the previous one left half empty.
    for row in atlas.frames:
        where.setdefault(row[:5], [])
    for old in out.glob(f"{atlas.stem}_*.gu"):
        if int(old.stem.rsplit("_", 1)[1]) >= len(sheets):
            old.unlink()
    spot = {}
    units = SIDE * UNIT // TEXEL  # 512 texels are 1365.33 units: baroness_stage.h sets the exact scale.
    for number, sheet in enumerate(sheets):
        encode(sheet.pixels(), (units, units), out / f"{atlas.stem}_{number}.gu")
        for piece, x, y in sheet.items:
            spot[id(piece)] = number, (x + 1) * UNIT // TEXEL, (y + 1) * UNIT // TEXEL
    parts, first, begins = [], [], {}
    for row in atlas.frames:
        rect = row[:5]
        if rect not in begins:
            begins[rect] = len(parts)
            found = where[rect]
            for i, p in enumerate(found):
                number, u, v = spot[id(p)]
                parts.append(f"{{{number},{int(i + 1 < len(found))},{u},{v},{p.w},{p.h},{p.dx},{p.dy}}}")
            if not found:
                parts.append("{0,0,0,0,0,0,0,0}")
        first.append(begins[rect])
    page_of = {rect: spot[id(cut[0])][0] if cut else 0 for rect, cut in where.items()}
    frames = [f"{{{page_of[r[:5]]},0,0,{r[3]},{r[4]},{r[5]},{r[6]}}}" for r in atlas.frames]

    def table(kind, name, rows, each):
        if tab:
            tab.add(space, kind, name, [tuple(map(int, re.findall(r"-?\d+", str(row)))) for row in rows])
            return ""
        return f"inline constexpr {kind} {name}[] = {{\n" + "".join(
            ",".join(map(str, rows[i:i + each])) + ",\n" for i in range(0, len(rows), each)) + "};\n"

    body = f"namespace {space} {{\nconstexpr int pages = {len(sheets)};\n"
    body += "enum Clip { " + ", ".join(atlas.names) + " };\ninline constexpr SpriteAnimDef clips[] = {\n"
    body += "".join(f"{{{a},{b},{fps},{loop}}}, // {n}\n" for (a, b, fps, loop), n in zip(atlas.clips, atlas.names)) + "};\n"
    body += table("SpriteFrame", "frames", frames, 5)
    body += table("SpritePart", "parts", parts, 4) + table("uint16_t", "first", first, 24)
    if tab:
        body += tab.declare(space)
    full = sum(p.tw * p.th for s in sheets for p, _, _ in s.items) / (SIDE * SIDE * len(sheets))
    print(f"{atlas.stem}: {len(sheets)} hojas, {full:.0%} ocupado, {len(parts)} piezas para {len(where)} dibujos", flush=True)
    return body + re.sub(r"static constexpr", "inline constexpr", atlas.rest).lstrip()


def up_to_date(out):
    """Every sheet that the header counts is there and newer than what it is made from."""
    header = HERE / "baroness_sheets.h"
    if not header.is_file():
        return False
    counts = re.findall(r"constexpr int pages = (\d+);", header.read_text(encoding="utf8"))
    stems = "baroness_atlas", "baroness_bg_atlas"
    sheets = [out / f"{stem}_{i}.gu" for stem, n in zip(stems, counts) for i in range(int(n))] + [out / "baroness.tab"]
    sources = [p for stem in stems for p in (ROOT / "assets").glob(f"{stem}_*.png")]
    sources += [ROOT / "shared" / f"{stem}.h" for stem in stems] + [Path(__file__), HERE / "pack_clown.py"]
    return all(p.is_file() for p in sheets) and min(p.stat().st_mtime for p in sheets) > max(
        p.stat().st_mtime for p in sources)


def build(out):
    if up_to_date(out):
        return print("baroness: hojas al dia")
    from pack_wally import Tables
    out.mkdir(parents=True, exist_ok=True)
    tab = Tables("baroness")
    text = "#pragma once\n// platforms/psp/pack_baroness.py. Include atlas_types.h first.\n"
    text += pack(Atlas("baroness_atlas"), GROUPS, "baroness_art", out, tab)
    text += pack(Atlas("baroness_bg_atlas"), BG_GROUPS, "baroness_bg", out, tab) + tab.text()
    (out / "baroness.tab").write_bytes(tab.data)
    print(f"baroness.tab: {len(tab.data)} bytes", flush=True)
    target = HERE / "baroness_sheets.h"
    if not target.is_file() or target.read_text(encoding="utf8") != text:
        target.write_text(text, encoding="utf8", newline="\n")
    for sheet in out.glob("baroness_*.gu"):  # encode() leaves the equal ones alone; they are fresh too
        sheet.touch()


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
