"""Empaquetador nativo con zoom (5/16 = 0.3125, exacto para zoom 0.811 en PSP 480x272) y agrupacion
por 64 zonas (skyline con metrica de desperdicio estilo pack_circus.py) para Forest Follies y Treetop Trouble.

    python platforms/psp/pack_isle1_rg_native.py [carpeta builds/psp/assets]

Genera:
  - forest_nat_atlas_*.gu    + forest_nat.tab    (decorado 5/16 con cortes sin costuras > 500 texeles)
  - forest_en_nat_atlas_*.gu + forest_en_nat.tab (enemigos 5/16 agrupados por zona, ForestSprite[790])
  - tree_nat_atlas_*.gu      + tree_nat.tab      (decorado 5/16 con cortes sin costuras > 500 texeles)
  - tree_en_nat_atlas_*.gu   + tree_en_nat.tab   (enemigos 5/16 agrupados por zona, ForestSprite[990])
  - platforms/psp/isle1_rg_native_sheets.h       (conteos, bytes de .tab y mascaras uint64_t de 64 zonas)

Alineacion exacta:
  SCALE = 5/16 = 0.3125 -> 16 unidades logicas = 5 texeles exactos.
  Cabecera GU01: w=1638, h=1638, tw=512, th=512 (gu_assets.cpp fija u_scale=v_scale=0.3125f exacto).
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
SOURCE = ROOT / "assets"

SCALE = 5.0 / 16.0          # 0.3125 exacto (~1.027 texeles/pixel a zoom 0.811 en 480x272)
LOGICAL_SHEET = 1638        # 512 / 0.3125 = 1638.4 -> detectado en gu_assets.cpp para 0.3125f exacto
PAGE_SIZE = 512
PAD = 2
MAX_PART_TEX = 500          # multiplo de 5 (100 * 5 = 500 -> 1600 px logicos exactos)
ZONES = 64
ZONE_SIZE = 512.0
ZONE_FIRST = -512.0
WASTE = 6
FOREST_ZOOM = 0.811
TREE_ZOOM = 0.811

# struct ForestSprite { uint8_t page; /*1 pad*/ int16_t x, y, w, h; /*2 pad*/ float ox, oy; }; = 20 B
FOREST_SPRITE_STRUCT = struct.Struct("<Bx4h2x2f")
assert FOREST_SPRITE_STRUCT.size == 20


def align5(v: int) -> int:
    return ((v + 4) // 5) * 5


def swizzle(indexed: Image.Image) -> bytes:
    w, h = indexed.size
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def encode_gu_516(rgba: Image.Image, target: Path) -> None:
    indexed = rgba.quantize(256, method=Image.Quantize.FASTOCTREE)
    palette = bytes(indexed.getpalette("RGBA")).ljust(1024, b"\0")
    assert len(palette) == 1024
    raw = struct.pack("<4s4H4x", b"GU01", LOGICAL_SHEET, LOGICAL_SHEET, PAGE_SIZE, PAGE_SIZE) + palette + swizzle(indexed)
    if target.is_file() and target.read_bytes() == raw:
        target.touch()
        return
    tmp = target.with_suffix(".part")
    tmp.write_bytes(raw)
    tmp.replace(target)


def split_dims_5(W: int, H: int) -> tuple[list[tuple[int, int]], list[tuple[int, int]]]:
    def splits(total: int) -> list[tuple[int, int]]:
        if total <= MAX_PART_TEX:
            return [(0, total)]
        n = math.ceil(total / MAX_PART_TEX)
        step = ((total // n) // 5) * 5
        res = []
        pos = 0
        for i in range(n):
            end = total if i == n - 1 else min(total, pos + step)
            res.append((pos, end - pos))
            pos = end
        return res
    return splits(W), splits(H)


def bits64(mask: int) -> int:
    return mask.bit_count()


def mask_spans(spans: list[tuple[float, float]]) -> int:
    mask = 0
    for a, b in spans:
        z0 = max(0, min(ZONES - 1, math.floor((a - ZONE_FIRST) / ZONE_SIZE)))
        z1 = max(0, min(ZONES - 1, math.floor((b - ZONE_FIRST) / ZONE_SIZE)))
        if z1 >= z0:
            mask |= ((1 << (z1 - z0 + 1)) - 1) << z0
    return mask


def around(*places, reach: float = 1100.0) -> list[tuple[float, float]]:
    out = []
    for p in places:
        if isinstance(p, tuple):
            out.append((p[0] - reach, p[1] + reach))
        else:
            out.append((p - reach, p + reach))
    return out


def tree_prog(x: float, y: float) -> float:
    return x + (y - 1200.0 if y > 1200.0 else 0.0)


class ZoneSheet:
    """Skyline packer alineado a multiplos de 5 texeles con PAD de 2 px por lado."""

    def __init__(self):
        self.sky = np.zeros(PAGE_SIZE, dtype=np.int32)
        self.items: list[tuple[object, Image.Image, int, int, int, int]] = []
        self.zones = 0
        self.used = 0

    def find(self, W: int, H: int) -> tuple[int, int] | None:
        bw = W + 2 * PAD
        bh = H + 2 * PAD
        if bw > PAGE_SIZE - 5 or bh > PAGE_SIZE - 5 or self.used + bw * bh > PAGE_SIZE * PAGE_SIZE:
            return None
        # Candidatos u multiplos de 5 con u - PAD >= 0 (u >= 5) y u + W + PAD <= PAGE_SIZE
        max_u = PAGE_SIZE - W - PAD
        best_v = PAGE_SIZE + 1
        best_u = -1
        for u in range(5, max_u + 1, 5):
            top = int(self.sky[u - PAD:u + W + PAD].max())
            v = align5(top + PAD)
            if v < 5:
                v = 5
            if v + H + PAD <= PAGE_SIZE and v < best_v:
                best_v = v
                best_u = u
        return (best_u, best_v) if best_u >= 0 else None

    def place(self, key: object, crop: Image.Image, W: int, H: int, at: tuple[int, int], mask: int) -> None:
        u, v = at
        self.sky[u - PAD:u + W + PAD] = v + H + PAD
        self.items.append((key, crop, u, v, W, H))
        self.used += (W + 2 * PAD) * (H + 2 * PAD)
        self.zones |= mask

    def render(self) -> Image.Image:
        page = Image.new("RGBA", (PAGE_SIZE, PAGE_SIZE), (0, 0, 0, 0))
        for _, crop, u, v, W, H in self.items:
            arr = np.pad(np.asarray(crop), ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge")
            page.paste(Image.fromarray(arr), (u - PAD, v - PAD))
        return page


def pack_by_zones(items: list[tuple[object, Image.Image, int, int, int, int]]):
    """items: (key, crop, W, H, zone_mask, group_id).
    Agrupa vecinos del nivel y clips juntos usando la misma metrica de desperdicio que pack_circus.py.
    """
    groups: dict[tuple[int, int], list[tuple[object, Image.Image, int, int]]] = {}
    for key, crop, W, H, mask, gid in items:
        groups.setdefault((gid, mask), []).append((key, crop, W, H))

    sheets: list[ZoneSheet] = []
    # Primero lo siempre visible (>60% zonas), luego de izquierda a derecha por primera zona y grupo
    ordered = sorted(
        groups.items(),
        key=lambda g: (-(bits64(g[0][1]) > ZONES * 0.6), g[0][1] & -g[0][1], g[0][0]),
    )
    for (_, mask), entries in ordered:
        for key, crop, W, H in sorted(entries, key=lambda e: (-e[3], -e[2])):
            area = (W + 2 * PAD) * (H + 2 * PAD)
            best = None
            for sh in sheets:
                waste = (bits64(sh.zones & ~mask) * area
                         + bits64(mask & ~sh.zones) * max(sh.used, PAGE_SIZE * PAGE_SIZE // 3))
                if waste > WASTE * PAGE_SIZE * PAGE_SIZE or (best is not None and waste >= best[0]):
                    continue
                at = sh.find(W, H)
                if at is not None:
                    best = (waste, sh, at)
            if best is None:
                sh = ZoneSheet()
                at = sh.find(W, H)
                assert at is not None, (key, W, H)
                sheets.append(sh)
                best = (0, sh, at)
            best[1].place(key, crop, W, H, best[2], mask)

    placed: dict[object, tuple[int, int, int, int, int]] = {}
    pages: list[Image.Image] = []
    sheet_zones: list[int] = []
    for si, sh in enumerate(sheets):
        pages.append(sh.render())
        sheet_zones.append(sh.zones)
        for key, _, u, v, W, H in sh.items:
            placed[key] = (si, u, v, W, H)
    return pages, placed, sheet_zones


def parse_sprites(header_path: Path, sym: str) -> list[tuple[int, int, int, int, int, float, float]]:
    txt = header_path.read_text(encoding="utf-8")
    body = re.search(rf"{sym}\[[^\]]*\]\s*=\s*\{{(.*?)\n\}};", txt, re.S).group(1)
    rows = []
    for line in body.splitlines():
        if "{" not in line:
            continue
        vals = re.findall(r"-?\d+(?:\.\d+)?", line.split("}")[0])
        if len(vals) >= 7:
            rows.append((int(vals[0]), int(vals[1]), int(vals[2]), int(vals[3]), int(vals[4]), float(vals[5]), float(vals[6])))
    return rows


def parse_decor(header_path: Path, sym: str) -> list[tuple[float, ...]]:
    txt = header_path.read_text(encoding="utf-8")
    body = re.search(rf"{sym}\[[^\]]*\]\s*=\s*\{{(.*?)\n\}};", txt, re.S).group(1)
    rows = []
    for line in body.splitlines():
        if "{" not in line:
            continue
        vals = re.findall(r"-?\d+(?:\.\d+)?", line.split("}")[0])
        if vals:
            rows.append(tuple(float(v) for v in vals))
    return rows


def parse_movers(level: str) -> list[tuple[float, float]]:
    txt = (ROOT / f"core/src/levels/{level}/scene_gen.rs").read_text(encoding="utf-8")
    m = re.search(r"pub const MOVERS.*?\[(.*?)\];", txt, re.S)
    return [(float(ox), float(oy)) for ox, oy in re.findall(r"ox:\s*([-\d.]+),\s*oy:\s*([-\d.]+)", m.group(1))]


def parse_tree_cam_path() -> list[tuple[float, float]]:
    txt = (ROOT / "core/src/levels/tree/scene_gen.rs").read_text(encoding="utf-8")
    m = re.search(r"pub const CAMERA_PATH.*?\[(.*?)\];", txt, re.S)
    if not m:
        # Fallback aproximado a lo largo del nivel
        return [(-86.0, 200.0), (10400.0, 1400.0), (10900.0, 6200.0), (20400.0, 5800.0)]
    return [(float(x), float(y)) for x, y in re.findall(r"\(\s*([-\d.]+)\s*,\s*([-\d.]+)\s*\)", m.group(1))]


def compute_forest_decor_zones(sprites, decor) -> list[int]:
    movers = parse_movers("forest")
    spr_masks = [0] * len(sprites)
    all_mask = mask_spans([(-512.0, 29000.0)])
    for d in decor:
        spr = int(d[0])
        dx, spx, sx, sy, rot = d[1], d[3], d[5], d[6], d[7]
        mover = int(d[12])
        if mover >= 0:
            mx = movers[mover][0]
            spr_masks[spr] |= mask_spans(around(mx, reach=1000.0))
            continue
        speed = 1.0 - spx
        if abs(speed) < 0.001:
            spr_masks[spr] = all_mask
            continue
        _, _, _, w, h, ox, _ = sprites[spr]
        width = w * abs(sx)
        pivot = -ox * abs(sx)
        if sx < 0.0:
            pivot = width - pivot
        margin = 640.0 / FOREST_ZOOM + 64.0
        if rot != 0.0:
            margin += max(width, h * abs(sy))
        a = (dx - pivot - margin) / speed
        b = (dx - pivot + width + margin) / speed
        lo, hi = (a, b) if speed > 0.0 else (b, a)
        lo, hi = max(-512.0, lo), min(29000.0, hi)
        if hi >= lo:
            spr_masks[spr] |= mask_spans([(lo, hi)])
    for i in range(len(spr_masks)):
        if spr_masks[i] == 0:
            spr_masks[i] = all_mask
    return spr_masks


def compute_tree_decor_zones(sprites, decor) -> list[int]:
    movers = parse_movers("tree")
    # Muestrear 600 puntos de camara a lo largo del recorrido real de Treetop Trouble
    path = parse_tree_cam_path()
    samples: list[tuple[float, float, int]] = []
    for (x0, y0), (x1, y1) in zip(path, path[1:]):
        dist = math.hypot(x1 - x0, y1 - y0)
        steps = max(2, int(dist / 80.0))
        for k in range(steps):
            t = k / steps
            cx = x0 + (x1 - x0) * t
            cy = y0 + (y1 - y0) * t
            z = max(0, min(ZONES - 1, math.floor((tree_prog(cx, cy) - ZONE_FIRST) / ZONE_SIZE)))
            samples.append((cx, cy, z))
    cx, cy = path[-1]
    samples.append((cx, cy, max(0, min(ZONES - 1, math.floor((tree_prog(cx, cy) - ZONE_FIRST) / ZONE_SIZE)))))

    all_mask = 0
    for _, _, z in samples:
        all_mask |= 1 << z

    spr_masks = [0] * len(sprites)
    half_w = 640.0 / TREE_ZOOM + 160.0
    half_h = 360.0 / TREE_ZOOM + 160.0
    for d in decor:
        spr = int(d[0])
        dx, dy, spx, spy, sx, sy, rot = d[1], d[2], d[3], d[4], d[5], d[6], d[7]
        mover = int(d[12])
        copies = int(d[18]) if len(d) > 18 else 0
        if mover >= 0:
            mx, my = movers[mover]
            p = tree_prog(mx, my)
            spr_masks[spr] |= mask_spans(around(p, reach=1100.0))
            continue
        _, _, _, w, h, ox, oy = sprites[spr]
        aw, ah = w * abs(sx), h * abs(sy)
        pad = (max(aw, ah) if rot != 0.0 else 0.0) + 32.0
        for cx, cy, z in samples:
            top = dy + (spy - 1.0) * cy + oy * sy + (ah if sy < 0.0 else 0.0)
            if top < -(half_h + pad) or top - ah > (half_h + pad):
                continue
            if not copies:
                left = dx + (spx - 1.0) * cx + ox * sx - (aw if sx < 0.0 else 0.0)
                if left > (half_w + pad) or left + aw < -(half_w + pad):
                    continue
            spr_masks[spr] |= 1 << z
    for i in range(len(spr_masks)):
        if spr_masks[i] == 0:
            spr_masks[i] = all_mask
    return spr_masks


def parse_enemy_clip_sprites(header_path: Path, clips_sym: str, tracks_sym: str, keys_sym: str, enum_name: str):
    txt = header_path.read_text(encoding="utf-8")
    enum_body = re.search(rf"enum {enum_name}\s*(?::\s*\w+\s*)?\{{(.*?)\}};", txt, re.S).group(1)
    clip_names = {int(v): k for k, v in re.findall(r"(\w+)\s*=\s*(\d+)", enum_body) if "COUNT" not in k}

    def parse_tuples(sym):
        body = re.search(rf"{sym}\[[^\]]*\]\s*=\s*\{{(.*?)\n\}};", txt, re.S).group(1)
        out = []
        for line in body.splitlines():
            if "{" not in line:
                continue
            vals = re.findall(r"-?\d+(?:\.\d+)?", line.split("}")[0])
            if vals:
                out.append(vals)
        return out

    clips = parse_tuples(clips_sym)
    tracks = parse_tuples(tracks_sym)
    keys = parse_tuples(keys_sym)
    # clip_idx -> set of sprite indices
    clip_sprs: dict[int, set[int]] = {}
    for ci, c in enumerate(clips):
        # ForestEnClip: len, end, loop, ntracks, track0 (5 fields)
        ntracks = int(c[3])
        track0 = int(c[4])
        sset = set()
        for ti in range(track0, track0 + ntracks):
            key0, nkeys = int(tracks[ti][0]), int(tracks[ti][1])
            for ki in range(key0, key0 + nkeys):
                spr = int(keys[ki][1])
                if spr >= 0:
                    sset.add(spr)
        clip_sprs[ci] = sset
    return clip_names, clip_sprs


def compute_forest_enemy_zones(n_sprites: int) -> tuple[list[int], list[int]]:
    clip_names, clip_sprs = parse_enemy_clip_sprites(
        ROOT / "shared/forest_enemy_atlas.h",
        "FOREST_EN_CLIPS", "FOREST_EN_TRACKS", "FOREST_EN_KEYS", "ForestEnClipId",
    )
    movers = [ox for ox, _ in parse_movers("forest")]
    # Zonas reales desde core/src/levels/forest/enemies/data.rs y render_forest_enemies.cpp
    SPANS = {
        "BLOB": around(7269, 9321, 12144, 14043, 17988, 20899, 21701, reach=1400),
        "GRUNT": around((300, 5600), 6222, 8043, 8441, 9795, 9979, (14200, 18500), reach=1200),
        "CHOMPER": around(7390, 10673, (19500, 23600), reach=1100),
        "LOBBER": around(5195, 8122, 11402, 14015, reach=1300),
        "MUSH": around(3944, 6765, 10467, (16300, 17700), 22920, reach=1200),
        "ACORN": around((12200, 19600), reach=1200),
        "PROPELLER": around((12200, 19600), reach=1200),
        "MAKER": around(19413, reach=1300),
        "SPIKER": around(7412, 9186, 10659, 13019, reach=1000),
        "BUTTERFLY": around((8275, 15791), reach=1000),
        "PLATFORM_PROPELLER": around(*movers, reach=1000),
        "COIN": around(3183, 8637, 13025, 16991, 22082, reach=1000),
        "BIG": around(19413, reach=1400),
        "SMALL": [(-512.0, 25000.0)],
    }
    GROUPS = {k: idx + 1 for idx, k in enumerate(SPANS)}
    all_mask = mask_spans([(-512.0, 26000.0)])
    spr_masks = [0] * n_sprites
    spr_gid = [0] * n_sprites
    for ci, cname in clip_names.items():
        # Match longest prefix after FEN_
        body = cname.removeprefix("FEN_")
        matched = None
        for key in sorted(SPANS, key=len, reverse=True):
            if body.startswith(key):
                matched = key
                break
        m = mask_spans(SPANS[matched]) if matched else all_mask
        gid = GROUPS.get(matched, 99)
        for spr in clip_sprs.get(ci, ()):
            spr_masks[spr] |= m
            if spr_gid[spr] == 0:
                spr_gid[spr] = gid
    for i in range(n_sprites):
        if spr_masks[i] == 0:
            spr_masks[i] = all_mask
    return spr_masks, spr_gid


def compute_tree_enemy_zones(n_sprites: int) -> tuple[list[int], list[int]]:
    clip_names, clip_sprs = parse_enemy_clip_sprites(
        ROOT / "shared/tree_enemy_atlas.h",
        "TREE_EN_CLIPS", "TREE_EN_TRACKS", "TREE_EN_KEYS", "TreeEnClipId",
    )
    movers = [tree_prog(ox, oy) for ox, oy in parse_movers("tree")]
    coins = [
        tree_prog(5089.6, 870.7),
        tree_prog(10790.3, 1716.0),
        tree_prog(11302.6, 3893.7),
        tree_prog(11844.6, 5969.7),
        tree_prog(16433.6, 5688.7),
    ]
    # Tramos exactos en coordenada progress = x + max(0, y - 1200)
    # Tramo 1 (suelo): -500..9600 -> Woodpeckers + Ladybugs
    # Tramo 2 (tronco vertical): x=10300..11500, y=1500..6500 -> prog 10600..16800 -> Beetles + Logs
    # Tramo 3 (copa): x=12100..20000, y=5600..6200 -> prog 16500..25000 -> Mosquitos + Dragonfly
    SPANS = {
        "WOODPECKER": around(2113, 4411, 6128, 8880, reach=1500),
        "LADYBUG": around((600, 9600), reach=1100),
        "BEETLE": around((9000, 16800), reach=1200),
        "LOG": around((11000, 16200), reach=1200),
        "MOSQUITO": around((16500, 24000), reach=1200),
        "DRAGONFLY": around(tree_prog(19136.6, 5774.7), reach=2200),
        "DF_SHOT": around(tree_prog(19136.6, 5774.7), reach=2400),
        "BUTTERFLY": around((-500, 13800), reach=1000),
        "PROPELLER": around(*movers, reach=1000),
        "COIN": around(*coins, reach=1000),
        "BIG": around((11000, 16200), tree_prog(19136.6, 5774.7), reach=1600),
        "SMALL": [(-512.0, 26000.0)],
    }
    GROUPS = {k: idx + 1 for idx, k in enumerate(SPANS)}
    all_mask = mask_spans([(-512.0, 26000.0)])
    spr_masks = [0] * n_sprites
    spr_gid = [0] * n_sprites
    for ci, cname in clip_names.items():
        body = cname.removeprefix("TEN_")
        matched = None
        for key in sorted(SPANS, key=len, reverse=True):
            if body.startswith(key):
                matched = key
                break
        if matched is None:
            if "EXPLOSION" in body or "STAR" in body or "LIGHTNING" in body:
                matched = "BIG" if "BIG" in body or "LG" in body else "SMALL"
        m = mask_spans(SPANS[matched]) if matched else all_mask
        gid = GROUPS.get(matched, 99)
        for spr in clip_sprs.get(ci, ()):
            spr_masks[spr] |= m
            if spr_gid[spr] == 0:
                spr_gid[spr] = gid
    for i in range(n_sprites):
        if spr_masks[i] == 0:
            spr_masks[i] = all_mask
    return spr_masks, spr_gid


def build_decor(name: str, sym_prefix: str, out: Path):
    hdr = ROOT / f"shared/{name}_atlas.h"
    sprites = parse_sprites(hdr, f"{sym_prefix}_SPRITES")
    decor = parse_decor(hdr, f"{sym_prefix}_DECOR")
    spr_masks = compute_forest_decor_zones(sprites, decor) if name == "forest" else compute_tree_decor_zones(sprites, decor)

    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            with Image.open(SOURCE / f"{name}_atlas_{p}.png") as im:
                src_cache[p] = im.convert("RGBA")
        return src_cache[p]

    items = []
    per_spr: list[list[tuple[object, int, int, float, float]]] = [[] for _ in range(len(sprites))]
    for i, (pg, sx, sy, sw, sh, ox, oy) in enumerate(sprites):
        W = max(1, round(sw * SCALE))
        H = max(1, round(sh * SCALE))
        full = get_src(pg).crop((sx, sy, sx + sw, sy + sh)).resize((W, H), Image.Resampling.LANCZOS)
        xs, ys = split_dims_5(W, H)
        mask = spr_masks[i]
        for py, ph in ys:
            for px, pw in xs:
                key = (i, px, py, pw, ph)
                crop = full.crop((px, py, px + pw, py + ph))
                items.append((key, crop, pw, ph, mask, 0))
                dx = (px // 5) * 16
                dy = (py // 5) * 16
                lw = (sw - dx) if (px + pw == W) else ((pw // 5) * 16)
                lh = (sh - dy) if (py + ph == H) else ((ph // 5) * 16)
                per_spr[i].append((key, lw, lh, ox + float(dx), oy - float(dy)))

    pages, placed, sheet_zones = pack_by_zones(items)
    for i, im in enumerate(pages):
        encode_gu_516(im, out / f"{name}_nat_atlas_{i}.gu")
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    starts, counts = [], []
    orig_bytes = bytearray()
    part_bytes = bytearray()
    total = 0
    for i, (pg, sx, sy, sw, sh, ox, oy) in enumerate(sprites):
        starts.append(total)
        counts.append(len(per_spr[i]))
        first_key = per_spr[i][0][0]
        fsi, fu, fv, _, _ = placed[first_key]
        assert fu % 5 == 0 and fv % 5 == 0
        orig_bytes += FOREST_SPRITE_STRUCT.pack(fsi, (fu // 5) * 16, (fv // 5) * 16, sw, sh, ox, oy)
        for key, lw, lh, pox, poy in per_spr[i]:
            si, u, v, _, _ = placed[key]
            assert u % 5 == 0 and v % 5 == 0
            part_bytes += FOREST_SPRITE_STRUCT.pack(si, (u // 5) * 16, (v // 5) * 16, lw, lh, pox, poy)
            total += 1

    hdr_bytes = struct.pack(f"<{len(sprites)}H", *starts) + struct.pack(f"<{len(sprites)}H", *counts)
    assert len(hdr_bytes) % 4 == 0
    blob = hdr_bytes + bytes(orig_bytes) + bytes(part_bytes)
    (out / f"{name}_nat.tab").write_bytes(blob)
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    per_z = [sum(1 for m in sheet_zones if (m >> z) & 1) for z in range(ZONES)]
    active_z = [c for c in per_z if c > 0]
    print(f"{name}_nat: {len(pages)} hojas 5/16 ({occ:.1f}%), {len(sprites)}->{total} partes, tab={len(blob)} B, hojas/zona={min(active_z)}..{max(active_z)} (prom {sum(active_z)/len(active_z):.1f})")
    return len(pages), len(blob), len(sprites), total, sheet_zones


def build_enemies(name: str, src_prefix: str, header_name: str, sym: str, out: Path):
    sprites = parse_sprites(ROOT / f"shared/{header_name}", sym)
    spr_masks, spr_gid = compute_forest_enemy_zones(len(sprites)) if name == "forest_en" else compute_tree_enemy_zones(len(sprites))
    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            with Image.open(SOURCE / f"{src_prefix}_atlas_{p}.png") as im:
                src_cache[p] = im.convert("RGBA")
        return src_cache[p]

    items = []
    for i, (pg, sx, sy, sw, sh, ox, oy) in enumerate(sprites):
        W = max(1, round(sw * SCALE))
        H = max(1, round(sh * SCALE))
        assert W <= MAX_PART_TEX and H <= MAX_PART_TEX, (name, i, sw, sh, W, H)
        crop = get_src(pg).crop((sx, sy, sx + sw, sy + sh)).resize((W, H), Image.Resampling.LANCZOS)
        items.append((i, crop, W, H, spr_masks[i], spr_gid[i]))

    pages, placed, sheet_zones = pack_by_zones(items)
    for i, im in enumerate(pages):
        encode_gu_516(im, out / f"{name}_nat_atlas_{i}.gu")
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    blob = bytearray()
    for i, (_, _, _, sw, sh, ox, oy) in enumerate(sprites):
        si, u, v, _, _ = placed[i]
        assert u % 5 == 0 and v % 5 == 0
        blob += FOREST_SPRITE_STRUCT.pack(si, (u // 5) * 16, (v // 5) * 16, sw, sh, ox, oy)
    (out / f"{name}_nat.tab").write_bytes(bytes(blob))
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    per_z = [sum(1 for m in sheet_zones if (m >> z) & 1) for z in range(ZONES)]
    active_z = [c for c in per_z if c > 0]
    print(f"{name}_nat: {len(pages)} hojas 5/16 ({occ:.1f}%), {len(sprites)} sprites, tab={len(blob)} B, hojas/zona={min(active_z)}..{max(active_z)} (prom {sum(active_z)/len(active_z):.1f})")
    return len(pages), len(blob), len(sprites), sheet_zones


def up_to_date(out: Path) -> bool:
    hdr = HERE / "isle1_rg_native_sheets.h"
    if not hdr.is_file():
        return False
    txt = hdr.read_text(encoding="utf-8")
    if "FOREST_EN_SHEET_ZONES" not in txt:
        return False
    outputs = []
    for name in ("forest", "forest_en", "tree", "tree_en"):
        up = name.upper()
        m = re.search(rf"{up}_NAT_PAGES\s*=\s*(\d+)", txt)
        if not m:
            return False
        outputs += [out / f"{name}_nat_atlas_{i}.gu" for i in range(int(m.group(1)))] + [out / f"{name}_nat.tab"]
    if not all(p.is_file() for p in outputs):
        return False
    sources = [Path(__file__),
               ROOT / "shared/forest_atlas.h", ROOT / "shared/forest_enemy_atlas.h",
               ROOT / "shared/tree_atlas.h", ROOT / "shared/tree_enemy_atlas.h"]
    for prefix in ("forest_atlas_", "forest_en_atlas_", "tree_atlas_", "tree_en_atlas_"):
        sources += list(SOURCE.glob(prefix + "*.png"))
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path) -> None:
    if up_to_date(out):
        print("isle1_rg_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    fp, ft, fn, fparts, fzones = build_decor("forest", "FOREST", out)
    fep, fet, fen, fezones = build_enemies("forest_en", "forest_en", "forest_enemy_atlas.h", "FOREST_EN_SPRITES", out)
    tp, tt, tn, tparts, tzones = build_decor("tree", "TREE", out)
    tep, tet, ten, tezones = build_enemies("tree_en", "tree_en", "tree_enemy_atlas.h", "TREE_EN_SPRITES", out)

    def fmt_masks(masks: list[int]) -> str:
        return ", ".join(f"0x{m:016x}ull" for m in masks)

    lines = [
        "#pragma once",
        "#include <cstdint>",
        "// Auto-generado por platforms/psp/pack_isle1_rg_native.py (Forest y Tree a 5/16 exacto + 64 zonas).",
        f"constexpr float RG_NAT_SCALE = 0.3125f;",
        f"constexpr float RG_ZONE_FIRST = {ZONE_FIRST:.1f}f;",
        f"constexpr float RG_ZONE_SIZE = {ZONE_SIZE:.1f}f;",
        f"constexpr int RG_ZONE_COUNT = {ZONES};",
        f"constexpr int FOREST_NAT_PAGES = {fp};",
        f"constexpr int FOREST_NAT_SPRITES = {fn};",
        f"constexpr int FOREST_NAT_PARTS = {fparts};",
        f"constexpr unsigned FOREST_NAT_TAB_BYTES = {ft}u;",
        "static const uint64_t FOREST_SHEET_ZONES[FOREST_NAT_PAGES] = {",
        "    " + fmt_masks(fzones),
        "};",
        f"constexpr int FOREST_EN_NAT_PAGES = {fep};",
        f"constexpr int FOREST_EN_NAT_SPRITES = {fen};",
        f"constexpr unsigned FOREST_EN_NAT_TAB_BYTES = {fet}u;",
        "static const uint64_t FOREST_EN_SHEET_ZONES[FOREST_EN_NAT_PAGES] = {",
        "    " + fmt_masks(fezones),
        "};",
        f"constexpr int TREE_NAT_PAGES = {tp};",
        f"constexpr int TREE_NAT_SPRITES = {tn};",
        f"constexpr int TREE_NAT_PARTS = {tparts};",
        f"constexpr unsigned TREE_NAT_TAB_BYTES = {tt}u;",
        "static const uint64_t TREE_SHEET_ZONES[TREE_NAT_PAGES] = {",
        "    " + fmt_masks(tzones),
        "};",
        f"constexpr int TREE_EN_NAT_PAGES = {tep};",
        f"constexpr int TREE_EN_NAT_SPRITES = {ten};",
        f"constexpr unsigned TREE_EN_NAT_TAB_BYTES = {tet}u;",
        "static const uint64_t TREE_EN_SHEET_ZONES[TREE_EN_NAT_PAGES] = {",
        "    " + fmt_masks(tezones),
        "};",
        "struct ForestSprite;",
        "const ForestSprite &forest_nat_orig(int i);",
        "int forest_nat_count(int i);",
        "const ForestSprite *forest_nat_parts(int i);",
        "const ForestSprite &forest_en_nat_sprite(int i);",
        "const ForestSprite &tree_nat_orig(int i);",
        "int tree_nat_count(int i);",
        "const ForestSprite *tree_nat_parts(int i);",
        "const ForestSprite &tree_en_nat_sprite(int i);",
    ]
    hdr = "\n".join(lines) + "\n"
    hdr_path = HERE / "isle1_rg_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets"
    build(out)
