"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para TODOS los fondos de los 5 jefes de Isla 1.

    python platforms/psp/pack_isle1_bg_native.py [carpeta builds/psp/assets]

Corta automaticamente cualquier capa de fondo > 506 px (a 3/8) en mitades exactas alineadas a
multiplos de 8 px logicos (3 texeles exactos) a partir de la imagen redimensionada completa,
eliminando cualquier costura y cualquier pagina 1/4 en los fondos de Isla 1.

Formato binario <name>_nat.tab:
  uint16 start[N] + uint16 count[N] + SpriteFrame parts[total_parts] (14 B c/u).
  Para veggies_bg_nat: struct VeggiesBgPart { uint8 page, pad; int16 x, y, w, h; float ox, oy, dw, dh; } (26 B -> 28 B).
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

SCALE = 3.0 / 8.0
LOGICAL_SHEET = 1365
PAGE_SIZE = 512
PAD = 2
MAX_PART_TEX = 504  # multiplo de 3 (168 * 3 = 504 -> 1344 px logicos exactos)
FRAME_STRUCT = struct.Struct("<Bx6h")       # SpriteFrame: 14 B
VEG_BG_PART = struct.Struct("<Bx4h4f")      # 26 B -> con alineacion 4B en C++: usar <Bxxx4h4f = 28 B
VEG_BG_PART_ALIGNED = struct.Struct("<B3x4h4f")  # uint8 page + 3 pad + 4x int16 + 4x float = 28 B


def align3(v: int) -> int:
    return ((v + 2) // 3) * 3


def swizzle(indexed: Image.Image) -> bytes:
    w, h = indexed.size
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def encode_gu(rgba: Image.Image, target: Path) -> None:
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


def pack_items_38(items: list[tuple[object, Image.Image, int, int]]):
    pages: list[Image.Image] = []
    sheet_shelves: list[list[list[int]]] = []
    placed: dict[object, tuple[int, int, int, int, int]] = {}

    for key, crop, W, H in sorted(items, key=lambda e: (-e[3], -e[2])):
        assert W <= PAGE_SIZE - 6 and H <= PAGE_SIZE - 6, (key, W, H)
        chosen = None
        for si in range(len(pages)):
            for shelf in sheet_shelves[si]:
                sv, sh, su = shelf
                if H <= sh and su + W + PAD <= PAGE_SIZE:
                    chosen = (si, shelf)
                    break
            if chosen:
                break
        if not chosen:
            for si in range(len(pages)):
                shelves = sheet_shelves[si]
                nv = align3(shelves[-1][0] + shelves[-1][1] + 2 * PAD) if shelves else 3
                if nv + H + PAD <= PAGE_SIZE:
                    shelf = [nv, H, 3]
                    shelves.append(shelf)
                    chosen = (si, shelf)
                    break
        if not chosen:
            pages.append(Image.new("RGBA", (PAGE_SIZE, PAGE_SIZE), (0, 0, 0, 0)))
            shelf = [3, H, 3]
            sheet_shelves.append([shelf])
            chosen = (len(pages) - 1, shelf)

        si, shelf = chosen
        sv, _, su = shelf
        placed[key] = (si, su, sv, W, H)
        shelf[2] = align3(su + W + 2 * PAD)
        arr = np.pad(np.asarray(crop), ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge")
        pages[si].paste(Image.fromarray(arr), (su - PAD, sv - PAD))
    return pages, placed


def split_dims(W: int, H: int) -> tuple[list[tuple[int, int]], list[tuple[int, int]]]:
    """Divide W y H en tiras <= MAX_PART_TEX alineadas a 3 texeles."""
    def splits(total: int) -> list[tuple[int, int]]:
        if total <= MAX_PART_TEX:
            return [(0, total)]
        n = math.ceil(total / MAX_PART_TEX)
        step = ((total // n) // 3) * 3
        res = []
        pos = 0
        for i in range(n):
            end = total if i == n - 1 else min(total, pos + step)
            res.append((pos, end - pos))
            pos = end
        return res
    return splits(W), splits(H)


def build_veggies_bg(out: Path) -> tuple[int, int, int]:
    txt = (ROOT / "shared/veggies_bg_atlas.h").read_text(encoding="utf-8")
    rows = [
        (int(sx), int(sy), int(sw), int(sh), float(dw), float(dh), float(ox), float(oy))
        for sx, sy, sw, sh, dw, dh, ox, oy in re.findall(
            r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*([\d.-]+)f,\s*([\d.-]+)f,\s*([\d.-]+)f,\s*([\d.-]+)f\s*\}",
            txt.split("VEGGIES_BG_SPRITES[")[1].split("};")[0],
        )
    ]
    with Image.open(SOURCE / "veggies_bg_atlas.png") as im:
        src = im.convert("RGBA")

    items = []
    per_spr: list[list[tuple[object, int, int, float, float, float, float]]] = [[] for _ in range(len(rows))]
    for i, (sx, sy, sw, sh, dw, dh, ox, oy) in enumerate(rows):
        W = max(1, round(dw * SCALE))
        H = max(1, round(dh * SCALE))
        full = src.crop((sx, sy, sx + sw, sy + sh)).resize((W, H), Image.Resampling.LANCZOS)
        xs, ys = split_dims(W, H)
        for py, ph in ys:
            for px, pw in xs:
                key = (i, px, py, pw, ph)
                crop = full.crop((px, py, px + pw, py + ph))
                items.append((key, crop, pw, ph))
                # En coordenadas de mundo: proporcion exacta del total W, H
                pdw = dw * (pw / W)
                pdh = dh * (ph / H)
                pox = ox + dw * (px / W)
                poy = oy + dh * (py / H)
                # w, h logicos para src rect (a escala 3/8 -> w = round(pw / 0.375))
                lw = round(pw / SCALE)
                lh = round(ph / SCALE)
                per_spr[i].append((key, lw, lh, pox, poy, pdw, pdh))

    pages, placed = pack_items_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"veggies_bg_nat_atlas_{i}.gu")
    for stale in out.glob("veggies_bg_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    starts, counts = [], []
    pbytes = bytearray()
    total = 0
    for i in range(len(rows)):
        starts.append(total)
        counts.append(len(per_spr[i]))
        for key, lw, lh, pox, poy, pdw, pdh in per_spr[i]:
            si, u, v, _, _ = placed[key]
            assert u % 3 == 0 and v % 3 == 0
            pbytes += VEG_BG_PART_ALIGNED.pack(si, (u // 3) * 8, (v // 3) * 8, lw, lh, pox, poy, pdw, pdh)
            total += 1
    # Header alineado a 4 bytes: uint16 start[32] + uint16 count[32] (128 B, multiplo de 4) + parts
    blob = struct.pack(f"<{len(rows)}H", *starts) + struct.pack(f"<{len(rows)}H", *counts) + bytes(pbytes)
    (out / "veggies_bg_nat.tab").write_bytes(blob)
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"veggies_bg_nat: {len(pages)} hojas 3/8 ({occ:.1f}% ocupado), {total} partes, tab={len(blob)} B")
    return len(pages), len(blob), total


def build_split_atlas(name: str, src_atlas: str, frame_range: tuple[int, int] | None, out: Path) -> tuple[int, int, int, int]:
    txt = (ROOT / f"shared/{src_atlas}_atlas.h").read_text(encoding="utf-8")
    m = re.search(r"_FRAMES\[[^\]]*\]\s*=\s*\{(.*?)\};", txt, re.S)
    all_frames = [
        tuple(int(x) for x in r)
        for r in re.findall(r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", m.group(1))
    ]
    if frame_range is None:
        lo, hi = 0, len(all_frames)
    else:
        lo, hi = frame_range
    frames = all_frames[lo:hi]

    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            for ext in ("png", "qoi"):
                cand = SOURCE / f"{src_atlas}_atlas_{p}.{ext}"
                if cand.is_file():
                    with Image.open(cand) as im:
                        src_cache[p] = im.convert("RGBA")
                    break
            else:
                raise FileNotFoundError(cand)
        return src_cache[p]

    seen_src: dict[tuple[int, int, int, int, int], list[tuple[object, int, int, int, int]]] = {}
    items = []
    for p, x, y, w, h, _, _ in frames:
        if w <= 0 or h <= 0:
            continue
        sk = (p, x, y, w, h)
        if sk in seen_src:
            continue
        W = max(1, round(w * SCALE))
        H = max(1, round(h * SCALE))
        full = get_src(p).crop((x, y, x + w, y + h)).resize((W, H), Image.Resampling.LANCZOS)
        xs, ys = split_dims(W, H)
        parts_meta = []
        for py, ph in ys:
            # Coordenadas logicas exactas respecto al origen del sprite
            ly0 = round(py / SCALE)
            ly1 = h if py + ph == H else round((py + ph) / SCALE)
            for px, pw in xs:
                lx0 = round(px / SCALE)
                lx1 = w if px + pw == W else round((px + pw) / SCALE)
                key = (sk, px, py, pw, ph)
                crop = full.crop((px, py, px + pw, py + ph))
                items.append((key, crop, pw, ph))
                parts_meta.append((key, lx1 - lx0, ly1 - ly0, lx0, ly0))
        seen_src[sk] = parts_meta

    pages, placed = pack_items_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"{name}_nat_atlas_{i}.gu")
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    starts, counts = [], []
    pbytes = bytearray()
    total = 0
    for p, x, y, w, h, ox, oy in frames:
        starts.append(total)
        if w <= 0 or h <= 0:
            counts.append(0)
            continue
        meta = seen_src[(p, x, y, w, h)]
        counts.append(len(meta))
        for key, lw, lh, dx, dy in meta:
            si, u, v, _, _ = placed[key]
            assert u % 3 == 0 and v % 3 == 0
            pbytes += FRAME_STRUCT.pack(si, (u // 3) * 8, (v // 3) * 8, lw, lh, ox + dx, oy + dy)
            total += 1

    # Header: uint16 start[N] + uint16 count[N] (+2B pad si N impar para alinear SpriteFrame a 2B: ya es par!)
    blob = struct.pack(f"<{len(frames)}H", *starts) + struct.pack(f"<{len(frames)}H", *counts) + bytes(pbytes)
    (out / f"{name}_nat.tab").write_bytes(blob)
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"{name}_nat: {len(pages)} hojas 3/8 ({occ:.1f}% ocupado), {len(frames)} cuadros -> {total} partes, tab={len(blob)} B")
    return len(pages), len(blob), len(frames), total


def up_to_date(out: Path) -> bool:
    hdr = HERE / "isle1_bg_native_sheets.h"
    if not hdr.is_file():
        return False
    txt = hdr.read_text(encoding="utf-8")
    specs = [
        ("VEGGIES_BG", "veggies_bg_nat"),
        ("SLIME_BG", "slime_bg_nat"),
        ("FROGS_BG", "frogs_bg_nat"),
        ("FLOWER_BG", "flower_bg_nat"),
        ("BLIMP_BG", "blimp_bg_nat"),
    ]
    outputs = []
    for up, nm in specs:
        m = re.search(rf"{up}_NAT_PAGES\s*=\s*(\d+)", txt)
        if not m:
            return False
        outputs += [out / f"{nm}_atlas_{i}.gu" for i in range(int(m.group(1)))] + [out / f"{nm}.tab"]
    if not all(p.is_file() for p in outputs):
        return False
    sources = (
        [SOURCE / "veggies_bg_atlas.png", Path(__file__)]
        + list(SOURCE.glob("slime_bg_atlas_*.png"))
        + list(SOURCE.glob("frogs_bg_atlas_*.png"))
        + list(SOURCE.glob("flower_atlas_*.qoi"))
        + list(SOURCE.glob("blimp_atlas_*.qoi"))
        + [ROOT / f"shared/{n}_atlas.h" for n in ("veggies_bg", "slime_bg", "frogs_bg", "flower", "blimp")]
    )
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path) -> None:
    if up_to_date(out):
        print("isle1_bg_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    vp, vb, vt = build_veggies_bg(out)
    sp, sb, sn, st = build_split_atlas("slime_bg", "slime_bg", None, out)
    fp, fb, fn, ft = build_split_atlas("frogs_bg", "frogs_bg", None, out)
    flp, flb, fln, flt = build_split_atlas("flower_bg", "flower", (1516, 1525), out)
    bp, bb, bn, bt = build_split_atlas("blimp_bg", "blimp", (1962, 2046), out)

    hdr = (
        "#pragma once\n"
        "// Auto-generado por platforms/psp/pack_isle1_bg_native.py (fondos 3/8 de los 5 jefes de Isla 1).\n"
        f"constexpr int VEGGIES_BG_NAT_PAGES = {vp};\n"
        f"constexpr unsigned VEGGIES_BG_NAT_TAB_BYTES = {vb}u;\n"
        f"constexpr int VEGGIES_BG_NAT_PARTS = {vt};\n"
        f"constexpr int SLIME_BG_NAT_PAGES = {sp};\n"
        f"constexpr int SLIME_BG_NAT_FRAMES = {sn};\n"
        f"constexpr unsigned SLIME_BG_NAT_TAB_BYTES = {sb}u;\n"
        f"constexpr int FROGS_BG_NAT_PAGES = {fp};\n"
        f"constexpr int FROGS_BG_NAT_FRAMES = {fn};\n"
        f"constexpr unsigned FROGS_BG_NAT_TAB_BYTES = {fb}u;\n"
        "constexpr int FLOWER_BG_NAT_BASE = 1516;\n"
        f"constexpr int FLOWER_BG_NAT_PAGES = {flp};\n"
        f"constexpr int FLOWER_BG_NAT_FRAMES = {fln};\n"
        f"constexpr unsigned FLOWER_BG_NAT_TAB_BYTES = {flb}u;\n"
        "constexpr int BLIMP_BG_NAT_BASE = 1962;\n"
        f"constexpr int BLIMP_BG_NAT_PAGES = {bp};\n"
        f"constexpr int BLIMP_BG_NAT_FRAMES = {bn};\n"
        f"constexpr unsigned BLIMP_BG_NAT_TAB_BYTES = {bb}u;\n"
    )
    hdr_path = HERE / "isle1_bg_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets"
    build(out)
