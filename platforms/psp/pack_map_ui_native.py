"""Empaquetador nativo 3/8 (1 texel = 1 pixel en PSP 480x272) para assets/map_ui/*.png.

    python platforms/psp/pack_map_ui_native.py [carpeta builds/psp/assets]

Compacta los 41 archivos sueltos de tarjetas, monedas, globos, iconos y burbujas de dialogo en UNA SOLA hoja
512x512 (`map_ui_common_nat.gu`), y los 17 titulos de jefes en 1 hoja por isla (`map_titles_w{1,2,3}_nat.gu`).
Genera `platforms/psp/map_ui_native_sheets.h` para que `load_sprite()` en PSP devuelva subtexturas con
`source` + `crop` exacto a 3/8 sin abrir 45+ archivos ni tocar los dibujantes de `shared/`.
"""
from __future__ import annotations

from pathlib import Path
import struct
import sys
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = ROOT / "assets" / "map_ui"

from pack_isle1_bg_native import SCALE, PAGE_SIZE, PAD, align3, encode_gu, pack_items_38

COMMON_NAMES = [
    "card_bg", "card_bg_general", "card_bg_platforming",
    "card_in", "card_tilde", "card_legal",
    "card_selector_0", "card_selector_1", "card_selector_2",
    "card_empty_slot_0", "card_empty_slot_1", "card_empty_slot_2", "card_empty_slot_3", "card_empty_slot_4",
    *[f"card_coin_{i:02d}" for i in range(1, 17)],
    "bubble_001", "bubble_002", "bubble_003", "bubble_004", "bubble_stem",
    "glyph_box", "glyph_tail", "glyph_circle",
    "speech_bubble_box", "speech_bubble_tail", "speech_bubble_arrow",
]

TITLE_GROUPS = [
    ("map_titles_w1_nat", ["title_botanic", "title_ruse", "title_frogs", "title_blimp", "title_flower"]),
    ("map_titles_w2_nat", ["title_w2_baroness", "title_w2_genie", "title_w2_clown", "title_w2_dragon", "title_w2_bird"]),
    ("map_titles_w3_nat", ["title_w3_bee", "title_w3_pirate", "title_w3_sally", "title_w3_mouse", "title_w3_robot", "title_w3_mermaid", "title_w3_train"]),
]

ALL_PACKED_STEMS = set(COMMON_NAMES) | {n for _, grp in TITLE_GROUPS for n in grp} | {"card_fader"}


def pack_single_sheet(sheet_name: str, stems: list[str], out: Path) -> list[tuple[str, int, int, int, int]]:
    items = []
    orig_sizes: dict[str, tuple[int, int]] = {}
    for stem in stems:
        p = SOURCE / f"{stem}.png"
        with Image.open(p) as im:
            rgba = im.convert("RGBA")
        ow, oh = rgba.size
        orig_sizes[stem] = (ow, oh)
        W = max(1, round(ow * SCALE))
        H = max(1, round(oh * SCALE))
        crop = rgba.resize((W, H), Image.Resampling.LANCZOS)
        items.append((stem, crop, W, H))

    pages, placed = pack_items_38(items)
    assert len(pages) == 1, f"{sheet_name}: se esperaban 1 hoja, salieron {len(pages)}"
    encode_gu(pages[0], out / f"{sheet_name}.gu")
    occ = 100.0 * sum(W * H for _, _, _, W, H in placed.values()) / (PAGE_SIZE * PAGE_SIZE)
    print(f"{sheet_name}.gu: 1 hoja 3/8 ({occ:.1f}% ocupado), {len(stems)} sprites")
    rows = []
    for stem in stems:
        si, u, v, _, _ = placed[stem]
        assert si == 0 and u % 3 == 0 and v % 3 == 0
        ow, oh = orig_sizes[stem]
        rows.append((stem, (u // 3) * 8, (v // 3) * 8, ow, oh))
    return rows


def up_to_date(out: Path) -> bool:
    hdr = HERE / "map_ui_native_sheets.h"
    outputs = [hdr, out / "map_ui_common_nat.gu"] + [out / f"{name}.gu" for name, _ in TITLE_GROUPS]
    if not all(p.is_file() for p in outputs):
        return False
    sources = [Path(__file__)] + [SOURCE / f"{s}.png" for s in COMMON_NAMES] + [
        SOURCE / f"{s}.png" for _, grp in TITLE_GROUPS for s in grp
    ]
    return min(p.stat().st_mtime for p in outputs) > max(p.stat().st_mtime for p in sources)


def build(out: Path) -> None:
    if up_to_date(out):
        print("map_ui_nat: hojas al dia")
        return
    out.mkdir(parents=True, exist_ok=True)
    sheets = ["assets/map_ui_common_nat.gu"] + [f"assets/{name}.gu" for name, _ in TITLE_GROUPS]
    aliases: list[tuple[str, int, int, int, int, int]] = []
    for stem, x, y, ow, oh in pack_single_sheet("map_ui_common_nat", COMMON_NAMES, out):
        aliases.append((f"assets/map_ui/{stem}.gu", 0, x, y, ow, oh))
    for sidx, (sheet_name, stems) in enumerate(TITLE_GROUPS, start=1):
        for stem, x, y, ow, oh in pack_single_sheet(sheet_name, stems, out):
            aliases.append((f"assets/map_ui/{stem}.gu", sidx, x, y, ow, oh))

    lines = [
        "#pragma once",
        "#include <cstdint>",
        "// Auto-generado por platforms/psp/pack_map_ui_native.py (map_ui en 4 hojas 3/8).",
        f"constexpr int MAP_UI_NAT_SHEET_COUNT = {len(sheets)};",
        "static const char *const MAP_UI_NAT_SHEETS[MAP_UI_NAT_SHEET_COUNT] = {",
        *[f'    "{s}",' for s in sheets],
        "};",
        "struct MapUiNatAlias { const char *path; uint8_t sheet; int16_t x, y, w, h; };",
        f"constexpr int MAP_UI_NAT_ALIAS_COUNT = {len(aliases)};",
        "static const MapUiNatAlias MAP_UI_NAT_ALIASES[MAP_UI_NAT_ALIAS_COUNT] = {",
        *[f'    {{"{p}", {si}, {x}, {y}, {w}, {h}}},' for p, si, x, y, w, h in aliases],
        "};",
    ]
    hdr_path = HERE / "map_ui_native_sheets.h"
    hdr = "\n".join(lines) + "\n"
    if not hdr_path.is_file() or hdr_path.read_text(encoding="utf-8") != hdr:
        hdr_path.write_text(hdr, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets"
    build(out)
