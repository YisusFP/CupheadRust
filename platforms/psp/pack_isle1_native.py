"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para niveles de Isla 1.

    python platforms/psp/pack_isle1_native.py [slime] [carpeta builds/psp/assets]

Toma los atlas originales de PC (2048x2048) y reempaqueta cada cuadro unico a escala
nativa de pantalla PSP (3/8 = 0.375x) en hojas 512x512 GU01 con 2 px de relleno de borde
(edge bleed) y coordenadas alineadas a multiplos de 3 texeles (exactas en coordenadas
logicas 8*k sin deriva sub-texel).

Escribe:
  - <out>/<name>_nat_atlas_N.gu
  - <out>/<name>_nat.tab          (tabla SpriteFrame[count], 14 bytes por cuadro)
  - platforms/psp/<name>_native_sheets.h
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

SCALE_NUM = 3
SCALE_DEN = 8
SCALE = SCALE_NUM / SCALE_DEN  # 0.375 exacta
LOGICAL_SHEET = 1365           # round(512 / 0.375)
PAD = 2                        # 2 px de edge bleed por lado
PAGE_SIZE = 512
FRAME_STRUCT = struct.Struct("<Bx6h")  # SpriteFrame: uint8 page + pad + 6x int16 = 14 B


def align3(v: int) -> int:
    return ((v + 2) // 3) * 3


def swizzle(indexed: Image.Image) -> bytes:
    w, h = indexed.size
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def encode_gu_38(rgba: Image.Image, target: Path) -> None:
    indexed = rgba.quantize(256, method=Image.Quantize.FASTOCTREE)
    palette = bytes(indexed.getpalette("RGBA")).ljust(1024, b"\0")
    assert len(palette) == 1024
    raw = struct.pack("<4s4H4x", b"GU01", LOGICAL_SHEET, LOGICAL_SHEET, PAGE_SIZE, PAGE_SIZE) + palette + swizzle(indexed)
    if target.is_file() and target.read_bytes() == raw:
        return
    tmp = target.with_suffix(".part")
    tmp.write_bytes(raw)
    tmp.replace(target)


def parse_atlas(name: str) -> tuple[list[tuple[int, int, int, int, int, int, int]], list[tuple[int, int]]]:
    text = (ROOT / "shared" / f"{name}_atlas.h").read_text(encoding="utf-8")
    m_frames = re.search(r"_FRAMES\[[^\]]*\]\s*=\s*\{(.*?)\};", text, re.S)
    assert m_frames, f"No _FRAMES in shared/{name}_atlas.h"
    frames = [
        tuple(int(x) for x in r)
        for r in re.findall(r"\{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", m_frames.group(1))
    ]
    m_anims = re.search(r"_ANIMS\[[^\]]*\]\s*=\s*\{(.*?)\};", text, re.S)
    anims: list[tuple[int, int]] = []
    if m_anims:
        anims = [(int(a), int(b)) for a, b in re.findall(r"\{\s*(\d+),\s*(\d+),", m_anims.group(1))]
    return frames, anims


def up_to_date(name: str, out: Path) -> bool:
    hdr = HERE / f"{name}_native_sheets.h"
    tab = out / f"{name}_nat.tab"
    if not hdr.is_file() or not tab.is_file():
        return False
    m = re.search(r"PAGES\s*=\s*(\d+)", hdr.read_text(encoding="utf-8"))
    if not m:
        return False
    pages = int(m.group(1))
    outputs = [out / f"{name}_nat_atlas_{i}.gu" for i in range(pages)] + [tab]
    if not all(p.is_file() for p in outputs):
        return False
    sources = list(SOURCE.glob(f"{name}_atlas_*.png")) + list(SOURCE.glob(f"{name}_atlas_*.qoi"))
    sources += [ROOT / "shared" / f"{name}_atlas.h", Path(__file__)]
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build_group(name: str, out: Path) -> int:
    if up_to_date(name, out):
        print(f"{name}_nat: hojas al dia")
        return 0
    out.mkdir(parents=True, exist_ok=True)
    frames, anims = parse_atlas(name)

    # Ordena claves unicas agrupadas por animacion para mejorar localidad en la cache PSP.
    ordered_keys: list[tuple[int, int, int, int, int]] = []
    seen: set[tuple[int, int, int, int, int]] = set()
    def visit(idx: int) -> None:
        p, x, y, w, h, _, _ = frames[idx]
        if w <= 0 or h <= 0:
            return
        k = (p, x, y, w, h)
        if k not in seen:
            seen.add(k)
            ordered_keys.append(k)

    for start, count in anims:
        for i in range(start, min(start + count, len(frames))):
            visit(i)
    for i in range(len(frames)):
        visit(i)

    # Verifica que todos los cuadros quepan a 3/8 (<= 506 px tras 2 px bleed por lado y alineado a 3).
    items: list[tuple[tuple[int, int, int, int, int], int, int]] = []
    for k in ordered_keys:
        _, _, _, w, h = k
        W = max(1, round(w * SCALE))
        H = max(1, round(h * SCALE))
        assert W <= PAGE_SIZE - 6 and H <= PAGE_SIZE - 6, f"{name} cuadro {k} excede 512 a 3/8 ({W}x{H})"
        items.append((k, W, H))

    # Empaque por estantes (shelf packing) por bloques de altura respetando orden de animacion
    # dentro de cada hoja: agrupa tiras de 48 items por altura descendente para alta densidad (~80%)
    # manteniendo buena localidad de fases.
    pages: list[Image.Image] = []
    # Cada hoja guarda estantes: [v, row_h, next_u]
    sheet_shelves: list[list[list[int]]] = []
    placed: dict[tuple[int, int, int, int, int], tuple[int, int, int, int, int]] = {}

    CHUNK = 48
    for base_i in range(0, len(items), CHUNK):
        chunk = sorted(items[base_i:base_i + CHUNK], key=lambda e: (-e[2], -e[1]))
        for k, W, H in chunk:
            need_w = W + 2 * PAD
            need_h = H + 2 * PAD
            chosen = None
            # Busca primero en las ultimas 4 hojas para mantener localidad de animacion.
            start_s = max(0, len(pages) - 4)
            for si in range(start_s, len(pages)):
                for shelf in sheet_shelves[si]:
                    sv, sh, su = shelf
                    if need_h <= sh and su + W + PAD <= PAGE_SIZE:
                        chosen = (si, shelf)
                        break
                if chosen:
                    break
            if not chosen:
                # Intenta abrir un nuevo estante en alguna de las ultimas 4 hojas.
                for si in range(start_s, len(pages)):
                    shelves = sheet_shelves[si]
                    nv = align3(shelves[-1][0] + shelves[-1][1] + PAD) if shelves else 3
                    if nv + H + PAD <= PAGE_SIZE:
                        shelf = [nv, align3(H + PAD), 3]
                        shelves.append(shelf)
                        chosen = (si, shelf)
                        break
            if not chosen:
                pages.append(Image.new("RGBA", (PAGE_SIZE, PAGE_SIZE), (0, 0, 0, 0)))
                shelf = [3, align3(H + PAD), 3]
                sheet_shelves.append([shelf])
                chosen = (len(pages) - 1, shelf)

            si, shelf = chosen
            sv, _, su = shelf
            placed[k] = (si, su, sv, W, H)
            shelf[2] = align3(su + W + 2 * PAD)

    # Carga las paginas fuente y pega cada sprite redimensionado a 3/8 con 2 px de edge bleed.
    src_cache: dict[int, Image.Image] = {}
    def get_src(p: int) -> Image.Image:
        if p not in src_cache:
            for ext in ("png", "qoi"):
                cand = SOURCE / f"{name}_atlas_{p}.{ext}"
                if cand.is_file():
                    with Image.open(cand) as im:
                        src_cache[p] = im.convert("RGBA")
                    break
            else:
                raise FileNotFoundError(f"{name}_atlas_{p}.png/.qoi")
        return src_cache[p]

    for k, (si, u, v, W, H) in placed.items():
        p, x, y, w, h = k
        src = get_src(p)
        crop = src.crop((x, y, x + w, y + h)).resize((W, H), Image.Resampling.LANCZOS)
        padded = Image.fromarray(np.pad(np.asarray(crop), ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge"))
        pages[si].paste(padded, (u - PAD, v - PAD))

    for i, im in enumerate(pages):
        encode_gu_38(im, out / f"{name}_nat_atlas_{i}.gu")
    # Limpia hojas sobrantes si antes habia mas
    for stale in out.glob(f"{name}_nat_atlas_*.gu"):
        idx = int(stale.stem.rsplit("_", 1)[1])
        if idx >= len(pages):
            stale.unlink()

    # Genera tabla binaria SpriteFrame[len(frames)]
    tab_bytes = bytearray()
    for p, x, y, w, h, ox, oy in frames:
        if w <= 0 or h <= 0:
            tab_bytes += FRAME_STRUCT.pack(0, 0, 0, 0, 0, ox, oy)
        else:
            si, u, v, _, _ = placed[(p, x, y, w, h)]
            assert u % 3 == 0 and v % 3 == 0
            lx = (u // 3) * 8
            ly = (v // 3) * 8
            tab_bytes += FRAME_STRUCT.pack(si, lx, ly, w, h, ox, oy)
    (out / f"{name}_nat.tab").write_bytes(bytes(tab_bytes))

    up = name.upper()
    hdr = (
        "#pragma once\n"
        f"// Auto-generado por platforms/psp/pack_isle1_native.py ({name}, escala nativa PSP 3/8).\n"
        f"constexpr int {up}_NAT_PAGES = {len(pages)};\n"
        f"constexpr int {up}_NAT_FRAMES = {len(frames)};\n"
        f"constexpr unsigned {up}_NAT_TAB_BYTES = {len(tab_bytes)}u;\n"
    )
    hdr_path = HERE / f"{name}_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")

    used_px = sum(W * H for _, _, _, W, H in placed.values())
    occ = 100.0 * used_px / (len(pages) * PAGE_SIZE * PAGE_SIZE)
    print(f"{name}_nat: {len(pages)} hojas 3/8 ({occ:.1f}% ocupado), {len(placed)} cuadros unicos, tab={len(tab_bytes)} B")
    return len(pages)


DEFAULT_GROUPS = ["slime", "potato", "onion", "carrot", "radish", "dirt"]


def build(out: Path, names: list[str] | None = None) -> None:
    for name in (names or DEFAULT_GROUPS):
        build_group(name, out)


if __name__ == "__main__":
    args = sys.argv[1:]
    out = ROOT / "builds/psp/assets"
    names = [a for a in args if not any(c in a for c in ("/", "\\", ":"))]
    paths = [a for a in args if any(c in a for c in ("/", "\\", ":"))]
    if paths:
        out = Path(paths[0])
    build(out, names or DEFAULT_GROUPS)
