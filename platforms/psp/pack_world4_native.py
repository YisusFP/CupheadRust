"""Mapa de Inkwell Hell para PSP: un texel por pixel de 480x272, sin escalar nada al dibujar.

    python platforms/psp/pack_world4_native.py [carpeta builds/psp/assets]

Parte de lo que deja tools/pack_world4_map.py (`shared/world4_map_atlas.h` y `assets/map_w4_*.png`) y genera:
    w4_nat_atlas_{n}.gu            todas las hojas, terreno incluido
    w4_nat.tab                     cuadros y pasos (los lee island_map.cpp; no ocupan EBOOT)
    platforms/psp/world4_native_sheets.h

Las posiciones y medidas de la tabla van en pixeles enteros de la consola desde el pivote redondeado de cada capa
(`pivot_px`; la misma cuenta esta en shared/worldmap2.cpp). Asi, con la camara quieta en un pixel, ningun dibujo cae a
medias. Lo que nunca se ve (tapado por algo fijo de encima, por la boca de la cueva o fuera del alcance de la camara) no se guarda.
Las luces son degradados muy suaves: guardan un texel cada `TEXEL` pixeles.
"""
from __future__ import annotations

from pathlib import Path
import math
import re
import struct
import sys
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))
from pack_clown import palette_of
from pack_isle1_bg_native import swizzle

PAGE = 512
SX, SY = 480 / 1280, 272 / 720  # pixeles de la consola por pixel del mapa
CELL = 96          # lado de una pieza del terreno y de las laminas fijas
PAD = 1            # borde repetido con pixeles de verdad: al alejarse la camara el filtro lee un texel de mas
FRAME = struct.Struct("<Bx6h")  # SpriteFrame
STEP = struct.Struct("<HBx")    # IsleStep
FLOOR = 3          # alfa que ya no se ve
# Animacion de W4_ANIMS: pixeles por texel. Error medio de los reflectores a 4 frente a nativo, sobre 255: 0,8 los de atras
# y 0,2 los de delante. Los puntos de luz del suelo son chicos y van enteros. La boca cercana ya viene desenfocada.
TEXEL = {0: 4, 6: 4, 16: 2, 17: 2}
GLOWS = {0, 6}     # un degradado mezclado con el resto se queda sin colores
# Cada grupo tiene hojas propias, y cada hoja su paleta: las rocas oscuras viran a gris si la comparten con los edificios.
GROUND, GLOW, BUILDINGS, ROCKS, SMALL = range(5)
GROUP = {0: GLOW, 6: GLOW, 1: ROCKS, 8: ROCKS, 15: ROCKS, 16: ROCKS, 17: ROCKS, 3: BUILDINGS, 4: BUILDINGS, 5: BUILDINGS, 7: BUILDINGS}
DOTS = {2}         # se guardan solo los trozos con luz


def numbers(text, name):
    body = re.search(name + r"\[[^\]]*\] = \{(.*?)\n\};", text, re.S)[1]
    body = re.sub(r"//.*", "", body)
    return [[float(v.rstrip("f")) for v in re.findall(r"-?\d+(?:\.\d+)?f?", row)] for row in re.findall(r"\{([^{}]*)\}", body)]


class Art:
    def __init__(self):
        text = (ROOT / "shared/world4_map_atlas.h").read_text(encoding="utf8")
        one = lambda name: float(re.search(rf"\b{name} = (-?[\d.]+)", text)[1])  # noqa: E731
        self.left, self.right, self.top, self.bottom = (one(f"W4_{n}") for n in ("LEFT", "RIGHT", "TOP", "BOTTOM"))
        self.cam = [one(f"W4_CAM_{n}") for n in ("LEFT", "RIGHT", "BOTTOM", "TOP")]
        self.frames = [[int(v) for v in f] for f in numbers(text, "W4_FRAMES")]
        self.steps = [[int(v) for v in s] for s in numbers(text, "W4_STEPS")]
        self.anims = [(int(a[0]), int(a[1]), a[3] if len(a) > 3 else 1) for a in numbers(text, "W4_ANIMS")]
        self.layers = [(int(r[0]), r[1], r[2], int(r[4])) for r in numbers(
            re.sub(r"ISLE_[A-Z]+", "0", text), "W4_LAYERS")]
        self.front = [(int(r[0]), r[1], r[2], r[3]) for r in numbers(text, "W4_FRONT")]
        self.pages = [Image.open(ROOT / f"assets/map_w4_atlas_{i}.png").convert("RGBA") for i in range(int(one("W4_PAGES")))]
        columns, rows = int(one("W4_COLUMNS")), int(one("W4_ROWS"))
        self.width, self.height = round((self.right - self.left) * 100), round((self.top - self.bottom) * 100)
        self.base = Image.new("RGB", (self.width, self.height))
        for i in range(columns * rows):
            c, r = i % columns, i // columns
            with Image.open(ROOT / f"assets/map_w4_base_{i}.png") as tile:
                self.base.paste(tile.convert("RGB"), (self.width * c // columns, self.height * r // rows))

    def pivot_px(self, wx, wy):
        """Pixel de la consola donde cae un punto del mapa, desde su esquina."""
        out = []
        for v in ((wx - self.left) * 100 * SX, (self.top - wy) * 100 * SY):
            assert abs(v % 1 - .5) > .004, f"pivote a medio pixel: en float puede caer al otro lado ({v})"
            out.append(math.floor(v + .5))
        return out

    def parts(self, step):
        first, count = self.steps[step]
        for p, x, y, w, h, ox, oy in self.frames[first:first + count]:
            yield self.pages[p].crop((x, y, x + w, y + h)), ox, oy

    def whole(self, step):
        """El dibujo entero de un paso y su esquina desde el pivote, en las unidades de la hoja de PC."""
        parts = list(self.parts(step))
        if len(parts) == 1:
            return parts[0]
        x0, y0 = min(x for _, x, _ in parts), min(y for *_, y in parts)
        x1, y1 = max(x + im.width for im, x, _ in parts), max(y + im.height for im, _, y in parts)
        out = Image.new("RGBA", (x1 - x0, y1 - y0))
        for im, x, y in parts:
            out.paste(im, (x - x0, y - y0))
        return out, x0, y0


def resample(img, x, y, scale, wx, wy, texel, resize=Image.Resampling.LANCZOS):
    """Lleva `img` (esquina en (x, y) * scale pixeles del mapa desde (wx, wy)) a la rejilla de pixeles enteros.
    Devuelve la imagen y su esquina en pixeles enteros, multiplo de `texel` desde el origen que toque."""
    left, top = (wx + x * scale) * SX, (wy + y * scale) * SY
    right, low = left + img.width * scale * SX, top + img.height * scale * SY
    x0, y0 = math.floor(left / texel) - 1, math.floor(top / texel) - 1
    w, h = math.ceil(right / texel) + 1 - x0, math.ceil(low / texel) + 1 - y0
    # La rejilla de salida, en pixeles de la imagen de entrada; se rellena para que `box` no se salga.
    ux, uy = texel / (scale * SX), texel / (scale * SY)
    bx, by = (x0 * texel - left) / (scale * SX), (y0 * texel - top) / (scale * SY)
    pad = math.ceil(max(ux, uy) * 4) + 4
    big = Image.new("RGBA", (img.width + 2 * pad, img.height + 2 * pad))
    big.paste(img, (pad, pad))
    out = big.resize((w, h), resize, box=(bx + pad, by + pad, bx + pad + w * ux, by + pad + h * uy))
    return np.asarray(out).copy(), x0 * texel, y0 * texel


def walks():
    """Por donde anda el jugador (cada 0,2 unidades, dentro de la `orilla`) y lo mas lejos que esta la camara en cada sitio:
    `zoom` de core/src/worldmap/camera.rs, contando lo que tarda en volver cuando se aleja del casino a paso normal."""
    text = (ROOT / "core/src/worldmap/world4_data.rs").read_text(encoding="utf8")
    shore = np.array([[float(a), float(b)] for a, b in re.findall(
        r"\[(-?[\d.]+), (-?[\d.]+)\]", re.search(r"// orilla(.*?)\] \},", text, re.S)[1])])
    zx, zy, ax, ay, hw, hh, most = map(float, re.search(
        r"ZoomOut \{ x: (\S+), y: (\S+), area: \((\S+), (\S+), (\S+), (\S+)\), max: (\S+) \}", text).groups())
    x, y = (v.ravel() for v in np.meshgrid(np.arange(shore[:, 0].min(), shore[:, 0].max(), .2),
                                           np.arange(shore[:, 1].min(), shore[:, 1].max(), .2)))
    inside, (x1, y1), (x2, y2) = np.zeros(len(x), bool), shore.T, np.roll(shore, -1, 0).T
    for a, b, c, d in zip(x1, y1, x2, y2):
        if b != d:
            inside ^= ((b > y) != (d > y)) & (x < (c - a) * (y - b) / (d - b) + a)
    x, y = x[inside], y[inside]
    near = (np.abs(x - ax) <= hw + .3) & (np.abs(y - ay) <= hh + .3)
    t = 2 * np.where(near, 1 - np.clip(np.sqrt((x - zx) ** 2 + (y - zy) ** 2 + y ** 2) / hh, 0, 1), 0)
    rise = np.where(t < 1, t * t, 1 - (t - 1) * (t - 3)) / 2 * (most - 3.6)
    away = np.hypot(x[:, None] - x[None], y[:, None] - y[None])
    return np.stack([x, y], 1), 3.6 + (rise[None] * np.exp(-away / 2.5)).max(1) + .05  # 2,5 unidades por segundo


def spread(a, n):
    """El maximo de cada punto con los que tiene a `n` o menos, sin dar la vuelta por el borde."""
    big = np.pad(a, n, mode="edge")
    h, w = a.shape
    return np.max([big[y:y + h, x:x + w] for y in range(2 * n + 1) for x in range(2 * n + 1)], 0)


def reach(art):
    """Lo que llega a verse de cada pixel del mapa (0 a 1) con la boca de la cueva delante, para cualquier camara."""
    q = 8  # se mira a 1/8 de la consola; de sobra para decidir por piezas
    w, h = math.ceil(art.width * SX / q), math.ceil(art.height * SY / q)
    unit = q / (100 * SX), q / (100 * SY)
    near = []
    for anim, x, y, rate in art.front:
        img, ox, oy = art.whole(art.anims[anim][0])
        scale = art.anims[anim][2]
        alpha = np.asarray(img)[..., 3].astype(np.float32) / 255
        near.append((alpha, x, y, rate, ox * scale / 100, oy * scale / 100, scale / 100))
    gx = art.left + (np.arange(w) + .5) * unit[0]
    gy = art.top - (np.arange(h) + .5) * unit[1]
    seen = np.zeros((h, w), np.float32)
    left, right, bottom, top = art.cam
    spots, far = walks()
    views = set()
    for (px, py), ortho in zip(spots, far):
        cam = round(min(max(px, left + 6.4), right - 6.4), 2), round(min(max(py, bottom + 3.6), top - 3.6), 2)
        views.update((*cam, o) for o in (*np.arange(3.6, ortho, .3), ortho))
    for cx, cy, ortho in views:
        light = ((abs(gy - cy) <= ortho + .1)[:, None] & (abs(gx - cx) <= ortho * 16 / 9 + .1)[None]).astype(np.float32)
        for alpha, x, y, rate, ox, oy, s in near:
            ix = np.round((gx - (x + cx * rate) - ox) / s).astype(int)
            iy = np.round(((y + cy * rate) - gy - oy) / s).astype(int)
            okx, oky = (ix >= 0) & (ix < alpha.shape[1]), (iy >= 0) & (iy < alpha.shape[0])
            light[np.ix_(oky, okx)] *= 1 - alpha[np.ix_(iy[oky], ix[okx])]
        np.maximum(seen, light, out=seen)
    # Medio cuadro de margen: la camara se mueve entre las posiciones que se miraron.
    return np.repeat(np.repeat(spread(seen, 1), q, 0), q, 1)


class Sheets:
    def __init__(self):
        self.items, self.steps, self.frames = [], [], []
        self.known = {}

    def cut(self, rgba, x, y, texel, group, cell=None, opaque=False):
        """Piezas de un paso: (primera, cuantas). `x`, `y`: esquina en pixeles desde el pivote. Con `cell`, cortadas a ese lado."""
        first, (h, w) = len(self.frames), rgba.shape[:2]
        ink = rgba.any(2) if opaque else rgba[..., 3] > FLOOR
        step = cell or max(w, h)
        big = np.pad(rgba, ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge" if opaque else "constant")
        for top in range(0, h, step):
            for left in range(0, w, step):
                part = ink[top:top + step, left:left + step]
                if not part.any():
                    continue
                rows, cols = np.flatnonzero(part.any(1)), np.flatnonzero(part.any(0))
                l, t, pw, ph = left + cols[0], top + rows[0], cols[-1] - cols[0] + 1, rows[-1] - rows[0] + 1
                img = big[t:t + ph + 2 * PAD, l:l + pw + 2 * PAD]
                key = group, img.shape, img.tobytes()
                if key not in self.known:
                    self.known[key] = dict(img=img, group=group, opaque=opaque, at=(l + pw / 2, t + ph / 2))
                    self.items.append(self.known[key])
                self.frames.append((self.known[key], pw, ph, int(x + l * texel), int(y + t * texel)))
        self.steps.append((first, len(self.frames) - first))

    def pack(self):
        """Hojas de 512 por grupo. Estantes por altura: las piezas de un grupo se parecen."""
        pages = []
        for group in sorted({i["group"] for i in self.items}):
            own = []  # [imagen, estantes [y, alto, x]]
            for it in sorted((i for i in self.items if i["group"] == group), key=lambda i: (-i["img"].shape[0], -i["img"].shape[1])):
                h, w = it["img"].shape[:2]
                spot = None
                for k, (_, shelves) in enumerate(own):
                    fits = [s for s in shelves if h <= s[1] and s[2] + w <= PAGE]
                    if fits:
                        spot = k, min(fits, key=lambda s: s[1])
                        break
                    low = shelves[-1][0] + shelves[-1][1]
                    if low + h <= PAGE:
                        shelves.append([low, h, 0])
                        spot = k, shelves[-1]
                        break
                if not spot:
                    own.append((np.zeros((PAGE, PAGE, 4), np.uint8), [[0, h, 0]]))
                    spot = len(own) - 1, own[-1][1][0]
                k, shelf = spot
                own[k][0][shelf[0]:shelf[0] + h, shelf[2]:shelf[2] + w] = it["img"]
                it["page"], it["u"], it["v"] = len(pages) + k, shelf[2] + PAD, shelf[0] + PAD
                shelf[2] += w
            pages += [(page, group) for page, _ in own]
        return pages


def encode(page, solid, target):
    if solid:  # terreno opaco: tramado para que no se note el salto de paleta entre hojas
        palette = np.asarray(palette_of(page)[0], np.uint8).copy()
        palette[:, 3] = 255
        few = Image.new("P", (1, 1))
        few.putpalette(palette[:, :3].tobytes())
        indexed = np.asarray(Image.fromarray(page[..., :3]).quantize(palette=few, dither=Image.Dither.FLOYDSTEINBERG))
        palette = palette.tobytes()
    else:
        palette, index = palette_of(page)
        palette, indexed = np.asarray(palette, np.uint8).tobytes(), index.astype(np.uint8)
    raw = struct.pack("<4s4H4x", b"GU01", PAGE, PAGE, PAGE, PAGE) + palette + swizzle(indexed)
    tmp = target.with_suffix(".part")
    tmp.write_bytes(raw)
    tmp.replace(target)


def compose(art):
    sheets, open_air = Sheets(), reach(art)
    area = lambda a, x, y: a[max(0, y):, max(0, x):]  # noqa: E731
    size = math.ceil(art.height * SY), math.ceil(art.width * SX)
    seen = open_air[:size[0], :size[1]]

    def fixed(anim, wx, wy):
        """Alfa, en pixeles del mapa, de una lamina que siempre esta."""
        out = np.zeros(size, np.float32)
        img, ox, oy = art.whole(art.anims[anim][0])
        a, x, y = resample(img, ox, oy, 1, (wx - art.left) * 100, (art.top - wy) * 100, 1)
        a = a[max(0, -y):, max(0, -x):]
        x, y = max(0, x), max(0, y)
        a = a[:size[0] - y, :size[1] - x, 3]
        out[y:y + a.shape[0], x:x + a.shape[1]] = a / 255.0
        return out

    # Lo que tapa cada lamina fija a lo que va antes. Los pasos con compuerta o animados no cuentan.
    above, veil = [None] * len(art.layers), seen.copy()
    for i in range(len(art.layers) - 1, -1, -1):
        anim, wx, wy, gate = art.layers[i]
        above[i] = veil
        if art.anims[anim][1] == 1 and gate < 0 and anim not in TEXEL:
            veil = veil * (1 - fixed(anim, wx, wy))
    visible = lambda light: light > 1 / 100  # noqa: E731

    where = {anim: (above[i], wx, wy) for i, (anim, wx, wy, _) in enumerate(art.layers)}
    texels = []
    for anim, (first, count, scale) in enumerate(art.anims):
        texel = TEXEL.get(anim, 1)
        texels.append(texel)
        light, wx, wy = where.get(anim, (None, None, None))
        if light is None:  # banderas y boca de la cueva: desde su propio pivote
            px, py, ux, uy = 0, 0, 0.0, 0.0
        else:
            px, py = art.pivot_px(wx, wy)
            ux, uy = (wx - art.left) * 100, (art.top - wy) * 100
        for step in range(first, first + count):
            img, ox, oy = art.whole(step)
            enlarge = scale * max(SX, SY) / texel > 1
            rgba, x, y = resample(img, ox, oy, scale, ux, uy, texel, Image.Resampling.BICUBIC if enlarge else Image.Resampling.LANCZOS)
            if light is not None:  # fuera lo que nada deja ver
                ys, xs = y + np.arange(rgba.shape[0]) * texel, x + np.arange(rgba.shape[1]) * texel
                hide = np.ones(rgba.shape[:2], bool)
                for d in range(-2, texel + 2):  # con dos pixeles de margen para el filtro
                    yy, xx = np.clip(ys + d, 0, size[0] - 1), np.clip(xs + d, 0, size[1] - 1)
                    hide &= ~visible(light[np.ix_(yy, xx)])
                hide |= ((ys + texel <= 0) | (ys >= size[0]))[:, None] | ((xs + texel <= 0) | (xs >= size[1]))[None]
                rgba[hide] = 0
            group = GROUP.get(anim, SMALL)  # y las banderas con los puntos de luz
            big = art.steps[step][1] > 1 or max(rgba.shape[:2]) > 256 and anim not in GLOWS
            sheets.cut(rgba, x - px, y - py, texel, group, 40 if anim in DOTS else CELL if big else None)
    # El terreno, como un paso mas. Su papel es negro, como el fondo de la camara: esas piezas ni se dibujan.
    base, x, y = resample(art.base.convert("RGBA"), 0, 0, 1, 0, 0, 1)
    base = base[-y:, -x:][:size[0], :size[1]]
    flat = np.where(base[..., 3:] > 0, base[..., :3] * (base[..., 3:] / 255.0), 0)
    base = np.concatenate([flat.astype(np.uint8), np.full((*size, 1), 255, np.uint8)], 2)
    base[~spread(visible(veil), 2)] = 0
    base[(base[..., :3].max(2) < 3)] = (0, 0, 0, 0)
    ground = len(sheets.steps)
    sheets.cut(base, 0, 0, 1, GROUND, CELL, opaque=True)
    return sheets, texels, ground


def outputs(out, count):
    return [HERE / "world4_native_sheets.h", out / "w4_nat.tab"] + [out / f"w4_nat_atlas_{i}.gu" for i in range(count)]


def up_to_date(out):
    header = HERE / "world4_native_sheets.h"
    if not header.is_file():
        return False
    files = outputs(out, int(re.search(r"W4_NAT_PAGES = (\d+)", header.read_text(encoding="utf8"))[1]))
    sources = [Path(__file__), ROOT / "shared/world4_map_atlas.h", *(ROOT / "assets").glob("map_w4_*.png")]
    return all(f.is_file() for f in files) and min(f.stat().st_mtime for f in files) > max(f.stat().st_mtime for f in sources)


def build(out: Path) -> None:
    for old in out.glob("map_w4_*.gu"):  # las que salian de reducir las hojas de PC tal cual: nadie las lee
        old.unlink()
    if up_to_date(out):
        print("w4_nat: hojas al dia")
        return
    art = Art()
    sheets, texels, ground = compose(art)
    pages = sheets.pack()
    out.mkdir(parents=True, exist_ok=True)
    for i, (page, group) in enumerate(pages):
        encode(page, group == GROUND, out / f"w4_nat_atlas_{i}.gu")
    for stale in out.glob("w4_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()
    table = b"".join(FRAME.pack(it["page"], it["u"], it["v"], w, h, x, y) for it, w, h, x, y in sheets.frames)
    table += b"".join(STEP.pack(*s) for s in sheets.steps)
    (out / "w4_nat.tab").write_bytes(table)
    header = f"""#pragma once
// Generado por platforms/psp/pack_world4_native.py. No editar a mano.
// w4_nat.tab: W4_NAT_FRAMES cuadros (SpriteFrame, en pixeles de la consola) y W4_NAT_STEPS pasos (IsleStep), los mismos
// de W4_STEPS y al final el terreno.
constexpr int W4_NAT_PAGES = {len(pages)};
constexpr int W4_NAT_FRAMES = {len(sheets.frames)};
constexpr int W4_NAT_STEPS = {len(sheets.steps)};
constexpr int W4_NAT_GROUND = {ground}; // paso del terreno
constexpr unsigned W4_NAT_TAB_BYTES = {len(table)}u;
// Pixeles de la consola que ocupa cada texel, por animacion de W4_ANIMS.
constexpr unsigned char W4_NAT_TEXEL[{len(texels)}] = {{{", ".join(map(str, texels))}}};
"""
    path = HERE / "world4_native_sheets.h"
    if not path.is_file() or path.read_text(encoding="utf8") != header:
        path.write_text(header, encoding="utf8", newline="\n")
    path.touch()
    used = [np.count_nonzero(p[..., 3]) / PAGE ** 2 for p, _ in pages]
    print(f"w4_nat: {len(pages)} hojas {[g for _, g in pages]}, {len(sheets.frames)} piezas, tabla de {len(table)} bytes, "
          f"ocupado {' '.join(f'{u:.0%}' for u in used)}")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
