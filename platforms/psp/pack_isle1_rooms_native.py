"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para las salas de Isla 1:
tutorial, dice_gate y shmup_tut. Las de los mausoleos las hace pack_mausoleum.py, y las de la tienda, pack_shop.py.

    python platforms/psp/pack_isle1_rooms_native.py [carpeta builds/psp/assets]

Usa el mismo motor de corte sin costuras (pack_isle1_bg_native.build_split_atlas):
  - <name>_nat_atlas_*.gu (GU01 1365x1365 -> 512x512, escala exacta 3/8)
  - <name>_nat.tab        (uint16 start[N] + uint16 count[N] + SpriteFrame parts[])
  - platforms/psp/isle1_rooms_native_sheets.h
"""
from __future__ import annotations

from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = ROOT / "assets"

from pack_isle1_bg_native import build_split_atlas

ROOMS = ("tutorial", "dice_gate", "shmup_tut")


def up_to_date(out: Path) -> bool:
    hdr = HERE / "isle1_rooms_native_sheets.h"
    if not hdr.is_file():
        return False
    txt = hdr.read_text(encoding="utf-8")
    outputs = []
    for name in ROOMS:
        up = name.upper()
        m = re.search(rf"{up}_NAT_PAGES\s*=\s*(\d+)", txt)
        if not m:
            return False
        outputs += [out / f"{name}_nat_atlas_{i}.gu" for i in range(int(m.group(1)))] + [out / f"{name}_nat.tab"]
    if not all(p.is_file() for p in outputs):
        return False
    sources = [Path(__file__), HERE / "pack_isle1_bg_native.py"]
    for name in ROOMS:
        sources += list(SOURCE.glob(f"{name}_atlas_*.png")) + [ROOT / f"shared/{name}_atlas.h"]
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path) -> None:
    if up_to_date(out):
        print("isle1_rooms_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    lines = [
        "#pragma once",
        '#include "shop_native_sheets.h"',
        "// Auto-generado por platforms/psp/pack_isle1_rooms_native.py (salas de Isla 1 a 3/8 puro).",
    ]
    for name in ROOMS:
        # El tutorial de avion trae al final dibujos que solo usa PC.
        native = re.search(r"_NATIVE_FRAMES = (\d+)", (ROOT / f"shared/{name}_atlas.h").read_text(encoding="utf-8"))
        pages, tab_bytes, n_frames, total_parts = build_split_atlas(name, name, native and (0, int(native[1])), out)
        up = name.upper()
        lines.append(f"constexpr int {up}_NAT_PAGES = {pages};")
        lines.append(f"constexpr int {up}_NAT_FRAMES = {n_frames};")
        lines.append(f"constexpr unsigned {up}_NAT_TAB_BYTES = {tab_bytes}u;")
        lines.append(f"constexpr int {up}_NAT_PARTS = {total_parts};")
    lines += [
        "struct SpriteFrame;",
        "enum Room { ROOM_TUTORIAL, ROOM_SHOP, ROOM_MAUSOLEUM, ROOM_DICE_GATE, ROOM_SHMUP_TUT }; // en el orden de RoomTabState (gu_assets.cpp)",
        "void room_tab_close_all();",
        "void room_tab_preload(int room);",
        "int room_tab_count(int room, int fidx);",
        "const SpriteFrame *room_tab_parts(int room, int fidx);",
    ]
    hdr = "\n".join(lines) + "\n"
    hdr_path = HERE / "isle1_rooms_native_sheets.h"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets"
    build(out)
