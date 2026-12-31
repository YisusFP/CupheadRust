"""Empaqueta los 12 clips de Mini-Bombs e iman EX desde wally_atlas para Hilda Berg (PC y PSP).

    python platforms/psp/pack_plane_bombs.py [carpeta builds/psp/assets]

Genera:
  - assets/plane_bomb_atlas_0.png          (1 hoja completa para PC)
  - shared/plane_bomb_atlas.h              (tablas PC/PSP compartidas)
  - <out>/plane_bomb_nat_atlas_0.gu        (1 hoja 512x512 GU01 nativa 3/8 para PSP)
  - <out>/plane_bomb_nat.tab               (SpriteFrame[count], 14 B/cuadro para PSP)
  - platforms/psp/plane_bomb_native_sheets.h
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
SHARED = ROOT / "shared"

CLIPS = (
    "Bomb",
    "Blast",
    "BlastDust",
    "Magnet",
    "MagnetZap",
    "MagnetPop",
    "MagnetTrailA",
    "MagnetTrailB",
    "MagnetTrailC",
    "MagnetTrailD",
    "MagnetTrailE",
    "MagnetTrailF",
)

SCALE_NUM = 3
SCALE_DEN = 8
SCALE = SCALE_NUM / SCALE_DEN
LOGICAL_SHEET = 1365
PSP_SIDE = 512
PSP_PAD = 2
PC_PAD = 2
FRAME_STRUCT = struct.Struct("<Bx6h")


def align3(v: int) -> int:
    return ((v + 2) // 3) * 3


def swizzle(indexed: np.ndarray) -> bytes:
    h, w = indexed.shape
    return np.asarray(indexed).reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def parse_wally() -> tuple[list[tuple[int, int, int, int, int, int, int]], dict[str, tuple[int, int, float, bool]]]:
    text = (SHARED / "wally_atlas.h").read_text(encoding="utf-8")
    m_f = re.search(r"static constexpr SpriteFrame frames\[\] = \{(.*?)\};", text, re.S)
    assert m_f, "No se encontro frames[] en shared/wally_atlas.h"
    frames = [
        tuple(int(x) for x in r)
        for r in re.findall(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\}", m_f.group(1))
    ]
    clips: dict[str, tuple[int, int, float, bool]] = {}
    for st, cnt, fps, loop, name in re.findall(
        r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(true|false)\s*\},\s*//\s*(\S+)", text
    ):
        if name in CLIPS:
            clips[name] = (int(st), int(cnt), float(fps), loop == "true")
    missing = [c for c in CLIPS if c not in clips]
    assert not missing, f"Faltan clips en wally_atlas.h: {missing}"
    return frames, clips


def bleed(arr: np.ndarray, pad: int) -> np.ndarray:
    h, w = arr.shape[:2]
    out = np.zeros((h + pad * 2, w + pad * 2, 4), np.uint8)
    out[pad : pad + h, pad : pad + w] = arr
    if h == 0 or w == 0:
        return out
    for p in range(1, pad + 1):
        out[pad - p, pad : pad + w] = arr[0]
        out[pad + h - 1 + p, pad : pad + w] = arr[h - 1]
    for p in range(1, pad + 1):
        out[:, pad - p] = out[:, pad]
        out[:, pad + w - 1 + p] = out[:, pad + w - 1]
    return out


def pack_shelf(items: list[tuple[tuple[int, ...], int, int]], width: int, height: int, pad: int, align: int = 1):
    # Shelf packing ordered by descending height.
    ordered = sorted(items, key=lambda it: (-it[2], -it[1]))
    x = pad
    y = pad
    row_h = 0
    placed: dict[tuple[int, ...], tuple[int, int, int, int]] = {}
    for key, w, h in ordered:
        step_x = align * ((w + pad * 2 + align - 1) // align) if align > 1 else (w + pad * 2)
        if x + w + pad > width:
            x = pad
            y += row_h + pad * 2
            if align > 1:
                y = align * ((y + align - 1) // align)
            row_h = 0
        if y + h + pad > height:
            return None
        placed[key] = (x, y, w, h)
        x += step_x
        if h > row_h:
            row_h = h
    return placed


def build_pc(frames, clips, src_cache: dict[int, np.ndarray]) -> None:
    uniq: list[tuple[tuple[int, ...], int, int, np.ndarray]] = []
    seen = set()
    for name in CLIPS:
        st, cnt, _, _ = clips[name]
        for k in range(cnt):
            f = frames[st + k]
            key = f[:5]
            if key in seen or f[3] == 0 or f[4] == 0:
                continue
            seen.add(key)
            pg = src_cache[f[0]]
            crop = pg[f[2] : f[2] + f[4], f[1] : f[1] + f[3]].copy()
            uniq.append((key, f[3], f[4], crop))

    placed = None
    pc_w = pc_h = 0
    for cand_w, cand_h in ((1536, 1024), (2048, 1024), (2048, 1536), (2048, 2048)):
        p = pack_shelf([(u[0], u[1], u[2]) for u in uniq], cand_w, cand_h, PC_PAD, 1)
        if p is not None:
            placed = p
            pc_w, pc_h = cand_w, cand_h
            break
    assert placed is not None, "No cupieron los sprites de bombas en PC"

    canvas = np.zeros((pc_h, pc_w, 4), np.uint8)
    for key, w, h, crop in uniq:
        x, y, _, _ = placed[key]
        b = bleed(crop, PC_PAD)
        canvas[y - PC_PAD : y + h + PC_PAD, x - PC_PAD : x + w + PC_PAD] = b
    Image.fromarray(canvas).save(SOURCE / "plane_bomb_atlas_0.png")

    anim_lines = []
    frame_lines = []
    cursor = 0
    for name in CLIPS:
        st, cnt, fps, loop = clips[name]
        anim_lines.append(f"    {{{cursor}, {cnt}, {fps:.5f}f, {'true' if loop else 'false'}}}, // {name}")
        for k in range(cnt):
            f = frames[st + k]
            if f[3] == 0 or f[4] == 0:
                frame_lines.append(f"    {{0, 0, 0, 0, 0, 0, 0}},")
            else:
                x, y, w, h = placed[f[:5]]
                frame_lines.append(f"    {{0, {x}, {y}, {w}, {h}, {f[5]}, {f[6]}}},")
        cursor += cnt

    enum_items = ", ".join(f"PB_{n.upper()}" for n in CLIPS)
    header = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// GENERADO por platforms/psp/pack_plane_bombs.py desde wally_atlas. No editar a mano.",
        f"constexpr int PLANE_BOMB_ATLAS_PAGES = 1;",
        f"constexpr int PLANE_BOMB_ANIM_COUNT = {len(CLIPS)};",
        f"constexpr int PLANE_BOMB_FRAME_COUNT = {cursor};",
        f"enum PlaneBombClip {{ {enum_items} }};",
        "static constexpr SpriteAnimDef PLANE_BOMB_ANIMS[PLANE_BOMB_ANIM_COUNT] = {",
        *anim_lines,
        "};",
        "static constexpr SpriteFrame PLANE_BOMB_FRAMES[PLANE_BOMB_FRAME_COUNT] = {",
        *frame_lines,
        "};",
        "",
    ]
    (SHARED / "plane_bomb_atlas.h").write_text("\n".join(header), encoding="utf-8")
    print(f"plane_bomb PC: {pc_w}x{pc_h}, {len(uniq)} cuadros unicos, {cursor} entradas")


def build_psp(frames, clips, src_cache: dict[int, np.ndarray], out: Path) -> None:
    from pack_isle1_native import actor_palette

    uniq_psp = []
    seen = set()
    for name in CLIPS:
        st, cnt, _, _ = clips[name]
        for k in range(cnt):
            f = frames[st + k]
            key = f[:5]
            if key in seen or f[3] == 0 or f[4] == 0:
                continue
            seen.add(key)
            pg = src_cache[f[0]]
            crop = pg[f[2] : f[2] + f[4], f[1] : f[1] + f[3]]
            tw = max(1, round(f[3] * SCALE))
            th = max(1, round(f[4] * SCALE))
            small = np.asarray(Image.fromarray(crop).resize((tw, th), Image.Resampling.LANCZOS))
            uniq_psp.append((key, tw, th, small))

    placed = pack_shelf([(u[0], u[1], u[2]) for u in uniq_psp], PSP_SIDE, PSP_SIDE, PSP_PAD, 1)
    scale_used = SCALE
    logical_used = LOGICAL_SHEET
    if placed is None:
        # Fallback if a tighter shelf needs a tiny scale nudge (should fit comfortably at 3/8!).
        uniq_psp = []
        seen.clear()
        scale_used = 1.0 / 3.0
        logical_used = round(PSP_SIDE / scale_used)
        for name in CLIPS:
            st, cnt, _, _ = clips[name]
            for k in range(cnt):
                f = frames[st + k]
                key = f[:5]
                if key in seen or f[3] == 0 or f[4] == 0:
                    continue
                seen.add(key)
                pg = src_cache[f[0]]
                crop = pg[f[2] : f[2] + f[4], f[1] : f[1] + f[3]]
                tw = max(1, round(f[3] * scale_used))
                th = max(1, round(f[4] * scale_used))
                small = np.asarray(Image.fromarray(crop).resize((tw, th), Image.Resampling.LANCZOS))
                uniq_psp.append((key, tw, th, small))
        placed = pack_shelf([(u[0], u[1], u[2]) for u in uniq_psp], PSP_SIDE, PSP_SIDE, PSP_PAD, 1)
    assert placed is not None, "No cupieron los sprites de bombas en 1 hoja PSP 512x512"

    canvas = np.zeros((PSP_SIDE, PSP_SIDE, 4), np.uint8)
    for key, tw, th, small in uniq_psp:
        x, y, _, _ = placed[key]
        b = bleed(small, PSP_PAD)
        canvas[y - PSP_PAD : y + th + PSP_PAD, x - PSP_PAD : x + tw + PSP_PAD] = b

    palette, indexed = actor_palette(canvas)
    raw_gu = (
        struct.pack("<4s4H4x", b"GU01", logical_used, logical_used, PSP_SIDE, PSP_SIDE)
        + palette.tobytes()
        + swizzle(indexed)
    )
    out.mkdir(parents=True, exist_ok=True)
    gu_path = out / "plane_bomb_nat_atlas_0.gu"
    gu_path.write_bytes(raw_gu)

    tab_buf = bytearray()
    count = 0
    for name in CLIPS:
        st, cnt, _, _ = clips[name]
        for k in range(cnt):
            f = frames[st + k]
            if f[3] == 0 or f[4] == 0:
                tab_buf.extend(FRAME_STRUCT.pack(0, 0, 0, 0, 0, 0, 0))
            else:
                x, y, tw, th = placed[f[:5]]
                lx = round(x / scale_used)
                ly = round(y / scale_used)
                tab_buf.extend(FRAME_STRUCT.pack(0, lx, ly, f[3], f[4], f[5], f[6]))
            count += 1
    tab_path = out / "plane_bomb_nat.tab"
    tab_path.write_bytes(tab_buf)

    hdr = [
        "#pragma once",
        "// Auto-generado por platforms/psp/pack_plane_bombs.py (Hilda Mini-Bombs + iman EX).",
        "constexpr int PLANE_BOMB_NAT_PAGES = 1;",
        f"constexpr int PLANE_BOMB_NAT_FRAMES = {count};",
        f"constexpr unsigned PLANE_BOMB_NAT_TAB_BYTES = {len(tab_buf)}u;",
        f"constexpr float PLANE_BOMB_NAT_SCALE = {scale_used:.8f}f;",
        "",
    ]
    (HERE / "plane_bomb_native_sheets.h").write_text("\n".join(hdr), encoding="utf-8")
    occ = sum(u[1] * u[2] for u in uniq_psp) / (PSP_SIDE * PSP_SIDE) * 100
    print(f"plane_bomb PSP: 1 hoja {PSP_SIDE}x{PSP_SIDE} (escala {scale_used:.4f}, {occ:.1f}% ocupado), tab={len(tab_buf)} B")


def up_to_date(out: Path) -> bool:
    outputs = [
        SOURCE / "plane_bomb_atlas_0.png",
        SHARED / "plane_bomb_atlas.h",
        out / "plane_bomb_nat_atlas_0.gu",
        out / "plane_bomb_nat.tab",
        HERE / "plane_bomb_native_sheets.h",
    ]
    if not all(p.is_file() for p in outputs):
        return False
    sources = [SHARED / "wally_atlas.h", Path(__file__)]
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path | None = None) -> None:
    if out is None:
        out = ROOT / "builds" / "psp" / "assets"
    if up_to_date(out):
        print("plane_bomb_nat: hojas al dia")
        return
    if not (SOURCE / "wally_atlas_0.png").is_file():
        print("Falta assets/wally_atlas_0.png: omitiendo plane_bomb")
        return
    frames, clips = parse_wally()
    needed_pages = {frames[clips[n][0] + k][0] for n in CLIPS for k in range(clips[n][1]) if frames[clips[n][0] + k][3] > 0}
    src_cache = {p: np.asarray(Image.open(SOURCE / f"wally_atlas_{p}.png").convert("RGBA")) for p in sorted(needed_pages)}
    build_pc(frames, clips, src_cache)
    build_psp(frames, clips, src_cache, out)


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else None)
