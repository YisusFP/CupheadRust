"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para los dos Run & Gun de Isla 1:
Forest Follies (forest + forest_en) y Treetop Trouble (tree + tree_en).

    python platforms/psp/pack_isle1_rg_native.py [carpeta builds/psp/assets]

Genera:
  - forest_nat_atlas_*.gu    + forest_nat.tab    (decorado 3/8 con cortes sin costuras > 504 texeles)
  - forest_en_nat_atlas_*.gu + forest_en_nat.tab (enemigos 3/8, tabla plana ForestSprite[790])
  - tree_nat_atlas_*.gu      + tree_nat.tab      (decorado 3/8 con cortes sin costuras > 504 texeles)
  - tree_en_nat_atlas_*.gu   + tree_en_nat.tab   (enemigos 3/8, tabla plana ForestSprite[990])
  - platforms/psp/isle1_rg_native_sheets.h       (conteos, bytes de .tab y mascaras de 32 zonas por hoja)

Formato binario:
  Decor (<name>_nat.tab, alineado a 4 B):
    uint16 start[N] + uint16 count[N] (+ 2 B pad si N impar) + ForestSprite orig[N] + ForestSprite parts[P]
  Enemigos (<name>_en_nat.tab):
    ForestSprite sprites[N] (20 B c/u: <Bx4h2x2f)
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

from pack_isle1_bg_native import SCALE, PAGE_SIZE, PAD, align3, encode_gu, pack_items_38, split_dims

# struct ForestSprite { uint8_t page; /*1 pad*/ int16_t x, y, w, h; /*2 pad*/ float ox, oy; }; = 20 B
FOREST_SPRITE_STRUCT = struct.Struct("<Bx4h2x2f")
assert FOREST_SPRITE_STRUCT.size == 20

ZONES = 32
FOREST_ZOOM = 0.811
TREE_ZOOM = 0.811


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


def compute_decor_zones(sprites, decor, zoom: float, has_copies: bool) -> tuple[float, float, list[int]]:
    """Calcula mascara de 32 zonas horizontales de camara para cada sprite de decorado."""
    cam_min, cam_max = 1e30, -1e30
    ranges = []
    for d in decor:
        spr = int(d[0])
        dx, spx, sx, sy, rot = d[1], d[3], d[5], d[6], d[7]
        mover = int(d[12])
        copies = int(d[18]) if (has_copies and len(d) > 18) else 0
        speed = 1.0 - spx
        if mover >= 0 or abs(speed) < 0.001 or copies > 0:
            ranges.append((spr, None, None))
            continue
        _, _, _, w, h, ox, _ = sprites[spr]
        width = w * abs(sx)
        pivot = -ox * abs(sx)
        if sx < 0.0:
            pivot = width - pivot
        margin = 640.0 / zoom + 64.0
        if rot != 0.0:
            margin += max(width, h * abs(sy))
        a = (dx - pivot - margin) / speed
        b = (dx - pivot + width + margin) / speed
        lo, hi = (a, b) if speed > 0.0 else (b, a)
        ranges.append((spr, lo, hi))
        if abs(spx) < 0.25:
            cam_min = min(cam_min, lo)
            cam_max = max(cam_max, hi)

    # Clamp razonable para cam_min/cam_max segun los limites del nivel
    cam_min = max(-1200.0, cam_min)
    cam_max = min(32000.0, cam_max)
    zone_size = max(1.0, (cam_max - cam_min) / ZONES)
    spr_masks = [0] * len(sprites)
    for spr, lo, hi in ranges:
        if lo is None:
            spr_masks[spr] = 0xFFFFFFFF
        else:
            z0 = max(0, min(ZONES - 1, int((lo - cam_min) / zone_size)))
            z1 = max(0, min(ZONES - 1, int((hi - cam_min) / zone_size)))
            for z in range(z0, z1 + 1):
                spr_masks[spr] |= 1 << z
    for i in range(len(spr_masks)):
        if spr_masks[i] == 0:
            spr_masks[i] = 0xFFFFFFFF
    return cam_min, zone_size, spr_masks


def pack_grouped_38(items: list[tuple[object, Image.Image, int, int, int]]):
    """Empaqueta agrupando por banda espacial (bucket) para minimizar hojas activas por zona."""
    buckets: dict[int, list[tuple[object, Image.Image, int, int]]] = {}
    for key, crop, W, H, bucket in items:
        buckets.setdefault(bucket, []).append((key, crop, W, H))

    all_pages: list[Image.Image] = []
    all_placed: dict[object, tuple[int, int, int, int, int]] = {}
    for b in sorted(buckets):
        pages, placed = pack_items_38(buckets[b])
        base = len(all_pages)
        all_pages.extend(pages)
        for k, (si, u, v, W, H) in placed.items():
            all_placed[k] = (base + si, u, v, W, H)
    return all_pages, all_placed


def build_decor(name: str, sym_prefix: str, zoom: float, has_copies: bool, out: Path):
    hdr = ROOT / f"shared/{name}_atlas.h"
    sprites = parse_sprites(hdr, f"{sym_prefix}_SPRITES")
    decor = parse_decor(hdr, f"{sym_prefix}_DECOR")
    cam_first, zone_size, spr_masks = compute_decor_zones(sprites, decor, zoom, has_copies)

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
        xs, ys = split_dims(W, H)
        mask = spr_masks[i]
        # Bandas de 8 zonas (4 bandas espaciales + 1 banda global para cielos/movers)
        if mask == 0xFFFFFFFF:
            bucket = 0
        else:
            first_z = (mask & -mask).bit_length() - 1
            bucket = 1 + (first_z // 8)
        for py, ph in ys:
            for px, pw in xs:
                key = (i, px, py, pw, ph)
                crop = full.crop((px, py, px + pw, py + ph))
                items.append((key, crop, pw, ph))
                dx = (px // 3) * 8
                dy = (py // 3) * 8
                lw = (sw - dx) if (px + pw == W) else ((pw // 3) * 8)
                lh = (sh - dy) if (py + ph == H) else ((ph // 3) * 8)
                # ForestSprite: ox = izquierda respecto al pivote (+X derecha), oy = arriba respecto al pivote (+Y arriba)
                per_spr[i].append((key, lw, lh, ox + float(dx), oy - float(dy)))

    pages, placed = pack_items_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"{name}_nat_atlas_{i}.gu")
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    sheet_zones = [0] * len(pages)
    starts, counts = [], []
    orig_bytes = bytearray()
    part_bytes = bytearray()
    total = 0
    for i, (pg, sx, sy, sw, sh, ox, oy) in enumerate(sprites):
        starts.append(total)
        counts.append(len(per_spr[i]))
        # orig[i]: conserva dimensiones y pivote exactos (page/x/y apuntan a la primera parte para single-part/masks)
        first_key = per_spr[i][0][0]
        fsi, fu, fv, _, _ = placed[first_key]
        orig_bytes += FOREST_SPRITE_STRUCT.pack(fsi, (fu // 3) * 8, (fv // 3) * 8, sw, sh, ox, oy)
        for key, lw, lh, pox, poy in per_spr[i]:
            si, u, v, _, _ = placed[key]
            assert u % 3 == 0 and v % 3 == 0
            sheet_zones[si] |= spr_masks[i]
            part_bytes += FOREST_SPRITE_STRUCT.pack(si, (u // 3) * 8, (v // 3) * 8, lw, lh, pox, poy)
            total += 1

    # Header: uint16 starts[N] + uint16 counts[N] (+ pad a multiplo de 4 B) + orig[N] + parts[P]
    hdr_bytes = struct.pack(f"<{len(sprites)}H", *starts) + struct.pack(f"<{len(sprites)}H", *counts)
    assert len(hdr_bytes) % 4 == 0
    blob = hdr_bytes + bytes(orig_bytes) + bytes(part_bytes)
    (out / f"{name}_nat.tab").write_bytes(blob)
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    avg_z = sum(bin(m).count("1") for m in sheet_zones) / max(1, len(sheet_zones))
    max_per_zone = max(sum(1 for m in sheet_zones if (m >> z) & 1) for z in range(ZONES))
    print(f"{name}_nat: {len(pages)} hojas 3/8 ({occ:.1f}%), {len(sprites)}->{total} partes, tab={len(blob)} B, max_hojas/zona={max_per_zone}, prom_zonas={avg_z:.1f}")
    return len(pages), len(blob), len(sprites), total, cam_first, zone_size, sheet_zones


def build_enemies(name: str, src_prefix: str, header_name: str, sym: str, out: Path):
    sprites = parse_sprites(ROOT / f"shared/{header_name}", sym)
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
        assert W <= 504 and H <= 504, (name, i, sw, sh, W, H)
        crop = get_src(pg).crop((sx, sy, sx + sw, sy + sh)).resize((W, H), Image.Resampling.LANCZOS)
        items.append((i, crop, W, H))

    pages, placed = pack_items_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"{name}_nat_atlas_{i}.gu")
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    blob = bytearray()
    for i, (_, _, _, sw, sh, ox, oy) in enumerate(sprites):
        si, u, v, _, _ = placed[i]
        assert u % 3 == 0 and v % 3 == 0
        blob += FOREST_SPRITE_STRUCT.pack(si, (u // 3) * 8, (v // 3) * 8, sw, sh, ox, oy)
    (out / f"{name}_nat.tab").write_bytes(bytes(blob))
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"{name}_nat: {len(pages)} hojas 3/8 ({occ:.1f}%), {len(sprites)} sprites, tab={len(blob)} B")
    return len(pages), len(blob), len(sprites)


def up_to_date(out: Path) -> bool:
    hdr = HERE / "isle1_rg_native_sheets.h"
    if not hdr.is_file():
        return False
    txt = hdr.read_text(encoding="utf-8")
    outputs = []
    for name in ("forest", "forest_en", "tree", "tree_en"):
        up = name.upper()
        m = re.search(rf"{up}_NAT_PAGES\s*=\s*(\d+)", txt)
        if not m:
            return False
        outputs += [out / f"{name}_nat_atlas_{i}.gu" for i in range(int(m.group(1)))] + [out / f"{name}_nat.tab"]
    if not all(p.is_file() for p in outputs):
        return False
    sources = [Path(__file__), HERE / "pack_isle1_bg_native.py",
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
    fp, ft, fn, fparts, ffirst, fzsize, fzones = build_decor("forest", "FOREST", FOREST_ZOOM, False, out)
    fep, fet, fen = build_enemies("forest_en", "forest_en", "forest_enemy_atlas.h", "FOREST_EN_SPRITES", out)
    tp, tt, tn, tparts, tfirst, tzsize, tzones = build_decor("tree", "TREE", TREE_ZOOM, True, out)
    tep, tet, ten = build_enemies("tree_en", "tree_en", "tree_enemy_atlas.h", "TREE_EN_SPRITES", out)

    lines = [
        "#pragma once",
        "#include <cstdint>",
        "// Auto-generado por platforms/psp/pack_isle1_rg_native.py (Forest Follies y Treetop Trouble a 3/8 puro).",
        f"constexpr int FOREST_NAT_PAGES = {fp};",
        f"constexpr int FOREST_NAT_SPRITES = {fn};",
        f"constexpr int FOREST_NAT_PARTS = {fparts};",
        f"constexpr unsigned FOREST_NAT_TAB_BYTES = {ft}u;",
        f"constexpr float FOREST_ZONE_FIRST = {ffirst:.2f}f;",
        f"constexpr float FOREST_ZONE_SIZE = {fzsize:.2f}f;",
        f"constexpr int FOREST_ZONE_COUNT = {ZONES};",
        "static const uint32_t FOREST_SHEET_ZONES[FOREST_NAT_PAGES] = {",
        "    " + ", ".join(f"0x{m:08x}u" for m in fzones),
        "};",
        f"constexpr int FOREST_EN_NAT_PAGES = {fep};",
        f"constexpr int FOREST_EN_NAT_SPRITES = {fen};",
        f"constexpr unsigned FOREST_EN_NAT_TAB_BYTES = {fet}u;",
        f"constexpr int TREE_NAT_PAGES = {tp};",
        f"constexpr int TREE_NAT_SPRITES = {tn};",
        f"constexpr int TREE_NAT_PARTS = {tparts};",
        f"constexpr unsigned TREE_NAT_TAB_BYTES = {tt}u;",
        f"constexpr float TREE_ZONE_FIRST = {tfirst:.2f}f;",
        f"constexpr float TREE_ZONE_SIZE = {tzsize:.2f}f;",
        f"constexpr int TREE_ZONE_COUNT = {ZONES};",
        "static const uint32_t TREE_SHEET_ZONES[TREE_NAT_PAGES] = {",
        "    " + ", ".join(f"0x{m:08x}u" for m in tzones),
        "};",
        f"constexpr int TREE_EN_NAT_PAGES = {tep};",
        f"constexpr int TREE_EN_NAT_SPRITES = {ten};",
        f"constexpr unsigned TREE_EN_NAT_TAB_BYTES = {tet}u;",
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
