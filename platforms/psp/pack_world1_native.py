"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para el mapa de Isla 1.

    python platforms/psp/pack_world1_native.py [carpeta builds/psp/assets]

Genera:
  - map_w1_nat_base_0..5.gu  (terreno 4096x2304 -> 1536x1024 en cuadricula 3x2 de 512x512, sin costuras)
  - map_w1_nat_top_0..5.gu   (capa superior 4096x2304 -> 1536x1024 en cuadricula 3x2 de 512x512)
  - w1_ent_nat_atlas_*.gu + w1_ent_nat.tab   (393 cuadros de edificios/NPCs/banderas a 3/8 exacto)
  - w1_obs_nat_atlas_*.gu + w1_obs_nat.tab   (70 cuadros de puentes/escaleras/humo a 3/8 exacto)
  - w1_wat_nat_atlas_*.gu + w1_wat_nat.tab   (agua animada en celdas 224x224 a 3/8 exacto: ~5 hojas en vez de 16!)
  - platforms/psp/world1_native_sheets.h
"""
from __future__ import annotations

from pathlib import Path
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
CELL = 224
FRAME_STRUCT = struct.Struct("<Bx6h")  # SpriteFrame: 14 B


def align3(v: int) -> int:
    return ((v + 2) // 3) * 3


def swizzle(indexed: Image.Image) -> bytes:
    w, h = indexed.size
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def encode_gu(rgba: Image.Image, target: Path, logical_w: int, logical_h: int, dither_opaque: bool = False) -> None:
    if dither_opaque:
        rgb = rgba.convert("RGB")
        pal_im = rgb.quantize(256, method=Image.Quantize.FASTOCTREE)
        indexed = rgb.quantize(palette=pal_im, dither=Image.Dither.FLOYDSTEINBERG)
        rgb_pal = indexed.getpalette() or []
        rgba_pal = bytearray(1024)
        for i in range(min(256, len(rgb_pal) // 3)):
            rgba_pal[i * 4:i * 4 + 4] = bytes((rgb_pal[i * 3], rgb_pal[i * 3 + 1], rgb_pal[i * 3 + 2], 255))
        palette = bytes(rgba_pal)
    else:
        indexed = rgba.quantize(256, method=Image.Quantize.FASTOCTREE)
        palette = bytes(indexed.getpalette("RGBA")).ljust(1024, b"\0")
    assert len(palette) == 1024
    raw = struct.pack("<4s4H4x", b"GU01", logical_w, logical_h, PAGE_SIZE, PAGE_SIZE) + palette + swizzle(indexed)
    if target.is_file() and target.read_bytes() == raw:
        target.touch()
        return
    tmp = target.with_suffix(".part")
    tmp.write_bytes(raw)
    tmp.replace(target)


def pack_sprites_38(items: list[tuple[object, Image.Image, int, int]]):
    """Empaca lista de (key, rgba_crop_at_38, W, H) en paginas 512x512 alineadas a 3 texeles."""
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


def build_terrain(out: Path) -> None:
    col_w = (1366, 1365, 1365)
    for kind in ("base", "top"):
        full = Image.new("RGBA", (4096, 2304), (0, 0, 0, 0))
        for r in range(2):
            for c in range(2):
                with Image.open(SOURCE / f"map_w1_{kind}_{r * 2 + c}.png") as im:
                    full.paste(im.convert("RGBA"), (c * 2048, r * 1152))
        # Redimensiona el mapa cosido entero a 1536x1024 (exacto 3x2 de 512x512) para evitar cualquier costura.
        scaled = full.resize((1536, 1024), Image.Resampling.LANCZOS)
        for r in range(2):
            for c in range(3):
                tile = scaled.crop((c * 512, r * 512, (c + 1) * 512, (r + 1) * 512))
                encode_gu(tile, out / f"map_w1_nat_{kind}_{r * 3 + c}.gu", col_w[c], 1152, dither_opaque=(kind == "base"))
    print("map_w1_nat: 6 hojas base + 6 hojas top (1536x1024 -> 3x2 de 512x512)")


def build_frame_atlas(name: str, src_pattern: str, frames: list[tuple[int, int, int, int, int, int, int]], out: Path) -> tuple[int, int]:
    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            with Image.open(SOURCE / src_pattern.format(p)) as im:
                src_cache[p] = im.convert("RGBA")
        return src_cache[p]

    seen: set[tuple[int, int, int, int, int]] = set()
    items = []
    for p, x, y, w, h, _, _ in frames:
        if w <= 0 or h <= 0:
            continue
        k = (p, x, y, w, h)
        if k in seen:
            continue
        seen.add(k)
        W = max(1, round(w * SCALE))
        H = max(1, round(h * SCALE))
        crop = get_src(p).crop((x, y, x + w, y + h)).resize((W, H), Image.Resampling.LANCZOS)
        items.append((k, crop, W, H))

    pages, placed = pack_sprites_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"{name}_atlas_{i}.gu", LOGICAL_SHEET, LOGICAL_SHEET)
    for stale in out.glob(f"{name}_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    tab = bytearray()
    for p, x, y, w, h, ox, oy in frames:
        if w <= 0 or h <= 0:
            tab += FRAME_STRUCT.pack(0, 0, 0, 0, 0, ox, oy)
        else:
            si, u, v, _, _ = placed[(p, x, y, w, h)]
            assert u % 3 == 0 and v % 3 == 0
            tab += FRAME_STRUCT.pack(si, (u // 3) * 8, (v // 3) * 8, w, h, ox, oy)
    (out / f"{name}.tab").write_bytes(bytes(tab))
    used_px = sum(W * H for _, _, _, W, H in placed.values())
    occ = 100.0 * used_px / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"{name}: {len(pages)} hojas 3/8 ({occ:.1f}% ocupado), {len(placed)} cuadros unicos, tab={len(tab)} B")
    return len(pages), len(tab)


def build_water_cells(out: Path) -> tuple[int, int, int]:
    text = (ROOT / "shared/worldmap_atlas.h").read_text(encoding="utf-8")
    wat = [
        (int(p), int(x), int(y), int(w), int(h), int(ox), int(oy))
        for p, x, y, w, h, ox, oy, _ in re.findall(
            r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*([\d.]+)f",
            text.split("W1_WAT_FRAMES[")[1].split("};")[0],
        )
    ]
    used = {int(x) for x in re.findall(r"\d+", text.split("W1_WAT_SEQ[")[1].split("};")[0])}

    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            with Image.open(SOURCE / f"world1_sprites/w1_water_atlas_{p}.png") as im:
                src_cache[p] = im.convert("RGBA")
        return src_cache[p]

    # Corta cada cuadro usado en celdas 224x224 recortadas a su caja alfa (sin desperdiciar centro transparente).
    frame_cells: list[list[tuple[object, int, int, int, int]]] = [[] for _ in range(len(wat))]
    items = []
    for fi in sorted(used):
        p, x, y, w, h, ox, oy = wat[fi]
        full = get_src(p).crop((x, y, x + w, y + h))
        alpha = np.asarray(full)[:, :, 3]
        for cy in range(0, h, CELL):
            for cx in range(0, w, CELL):
                sub = alpha[cy:min(h, cy + CELL), cx:min(w, cx + CELL)]
                if not np.any(sub):
                    continue
                ys, xs = np.nonzero(sub)
                rx0, rx1 = cx + int(xs.min()), cx + int(xs.max()) + 1
                ry0, ry1 = cy + int(ys.min()), cy + int(ys.max()) + 1
                cw, ch = rx1 - rx0, ry1 - ry0
                W = max(1, round(cw * SCALE))
                H = max(1, round(ch * SCALE))
                key = (fi, rx0, ry0, cw, ch)
                crop = full.crop((rx0, ry0, rx1, ry1)).resize((W, H), Image.Resampling.LANCZOS)
                items.append((key, crop, W, H))
                frame_cells[fi].append((key, cw, ch, ox + rx0, oy + ry0))

    pages, placed = pack_sprites_38(items)
    for i, im in enumerate(pages):
        encode_gu(im, out / f"w1_wat_nat_atlas_{i}.gu", LOGICAL_SHEET, LOGICAL_SHEET)
    for stale in out.glob("w1_wat_nat_atlas_*.gu"):
        if int(stale.stem.rsplit("_", 1)[1]) >= len(pages):
            stale.unlink()

    starts = []
    counts = []
    cell_bytes = bytearray()
    total_cells = 0
    for fi in range(len(wat)):
        starts.append(total_cells)
        counts.append(len(frame_cells[fi]))
        for key, cw, ch, cox, coy in frame_cells[fi]:
            si, u, v, _, _ = placed[key]
            assert u % 3 == 0 and v % 3 == 0
            cell_bytes += FRAME_STRUCT.pack(si, (u // 3) * 8, (v // 3) * 8, cw, ch, cox, coy)
            total_cells += 1

    # Formato binario: uint16 start[57] + uint16 count[57] + SpriteFrame cells[total_cells]
    header = struct.pack(f"<{len(wat)}H", *starts) + struct.pack(f"<{len(wat)}H", *counts)
    blob = header + bytes(cell_bytes)
    (out / "w1_wat_nat.tab").write_bytes(blob)
    used_px = sum(W * H for _, _, _, W, H in placed.values())
    occ = 100.0 * used_px / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"w1_wat_nat: {len(pages)} hojas 3/8 ({occ:.1f}% ocupado), {total_cells} celdas, tab={len(blob)} B")
    return len(pages), len(blob), total_cells


def up_to_date(out: Path) -> bool:
    hdr = HERE / "world1_native_sheets.h"
    if not hdr.is_file():
        return False
    txt = hdr.read_text(encoding="utf-8")
    m_e = re.search(r"W1_NAT_ENT_PAGES\s*=\s*(\d+)", txt)
    m_o = re.search(r"W1_NAT_OBS_PAGES\s*=\s*(\d+)", txt)
    m_w = re.search(r"W1_NAT_WAT_PAGES\s*=\s*(\d+)", txt)
    if not (m_e and m_o and m_w):
        return False
    outputs = (
        [out / f"map_w1_nat_base_{i}.gu" for i in range(6)]
        + [out / f"map_w1_nat_top_{i}.gu" for i in range(6)]
        + [out / f"w1_ent_nat_atlas_{i}.gu" for i in range(int(m_e.group(1)))]
        + [out / f"w1_obs_nat_atlas_{i}.gu" for i in range(int(m_o.group(1)))]
        + [out / f"w1_wat_nat_atlas_{i}.gu" for i in range(int(m_w.group(1)))]
        + [out / "w1_ent_nat.tab", out / "w1_obs_nat.tab", out / "w1_wat_nat.tab"]
    )
    if not all(p.is_file() for p in outputs):
        return False
    sources = (
        list(SOURCE.glob("map_w1_*.png"))
        + list(SOURCE.glob("world1_obstacles_atlas_*.png"))
        + list((SOURCE / "world1_sprites").glob("*.png"))
        + [ROOT / "shared/worldmap_atlas.h", ROOT / "shared/world1_obstacles_atlas.h", Path(__file__)]
    )
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path) -> None:
    if up_to_date(out):
        print("map_w1_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    build_terrain(out)

    wmap_txt = (ROOT / "shared/worldmap_atlas.h").read_text(encoding="utf-8")
    ent_frames = [
        tuple(int(x) for x in r)
        for r in re.findall(
            r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}",
            wmap_txt.split("W1_ENT_FRAMES[")[1].split("};")[0],
        )
    ]
    ent_pages, ent_bytes = build_frame_atlas("w1_ent_nat", "world1_sprites/w1_entities_atlas_{}.png", ent_frames, out)

    obs_txt = (ROOT / "shared/world1_obstacles_atlas.h").read_text(encoding="utf-8")
    obs_frames = [
        tuple(int(x) for x in r)
        for r in re.findall(
            r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}",
            obs_txt.split("W1_OBS_FRAMES[")[1].split("};")[0],
        )
    ]
    obs_pages, obs_bytes = build_frame_atlas("w1_obs_nat", "world1_obstacles_atlas_{}.png", obs_frames, out)

    wat_pages, wat_bytes, wat_cells = build_water_cells(out)

    hdr = (
        "#pragma once\n"
        "// Auto-generado por platforms/psp/pack_world1_native.py (mapa Isla 1 nativo PSP 3/8).\n"
        "constexpr int W1_NAT_TILE_COLS = 3;\n"
        "constexpr int W1_NAT_TILE_ROWS = 2;\n"
        "constexpr int W1_NAT_TILE_COUNT = 6;\n"
        f"constexpr int W1_NAT_ENT_PAGES = {ent_pages};\n"
        f"constexpr int W1_NAT_OBS_PAGES = {obs_pages};\n"
        f"constexpr int W1_NAT_WAT_PAGES = {wat_pages};\n"
        f"constexpr unsigned W1_NAT_ENT_TAB_BYTES = {ent_bytes}u;\n"
        f"constexpr unsigned W1_NAT_OBS_TAB_BYTES = {obs_bytes}u;\n"
        f"constexpr unsigned W1_NAT_WAT_TAB_BYTES = {wat_bytes}u;\n"
        "constexpr int W1_NAT_WAT_FRAMES = 57;\n"
        f"constexpr int W1_NAT_WAT_CELLS = {wat_cells};\n"
    )
    hdr_path = HERE / "world1_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets"
    build(out)
