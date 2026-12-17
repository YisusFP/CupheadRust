import os
from PIL import Image
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, build_guid_map, load_sprite

from pathlib import Path
HEADER_OUT = str(Path(__file__).resolve().parents[0] / "shared/ui_atlas.h")
ATLAS_SIZE = 2048
PADDING = 2

# El original reproduce anim_level_intro_play (50 frames) y anim_level_win_outro (27
# frames) de 513x289 px. Usamos un frame clave por texto (recortado a su bbox nativo)
# y la entrada/escala hacia 1280x720 se anima por codigo en render_ui.cpp.
SPECS = [
    ("ui_ready",  "FightText_GetReady_0016", 513.0, 289.0),
    ("ui_wallop", "FightText_GetReady_0036", 513.0, 289.0),
    ("ui_ko",     "FightText_KO_0015",       513.0, 289.0),
]


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = build_guid_map()
    tex_cache = {}
    items = []
    for name, sname, src_w, src_h in SPECS:
        img, *_ = load_sprite(sname, guid_map, tex_cache, use_world_scale=False)
        bbox = img.getbbox()
        if bbox:
            img = img.crop(bbox)
        w, h = img.size
        items.append({"name": name, "img": img, "w": w, "h": h,
                      "ox": -img.width // 2, "oy": -img.height // 2})
        print("%-10s %dx%d" % (name, w, h))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"ui_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Saved {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_ui_atlas.py (tarjetas READY? / WALLOP! / KNOCKOUT)",
        "",
        f"const int UI_ATLAS_PAGES = {len(pages)};",
        "",
        "enum UiSprite {",
    ]
    for idx, item in enumerate(items):
        lines.append(f"    UI_FRAME_{item['name'][3:].upper()} = {idx},")
    lines.append(f"    UI_FRAME_COUNT = {len(items)}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame UI_FRAMES[UI_FRAME_COUNT] = {{")
    for item in items:
        lines.append(
            f"    {{ {item['page']}, {item['ax']:3d}, {item['ay']:3d}, {item['w']:3d}, {item['h']:3d}, {item['ox']:4d}, {item['oy']:4d} }}, // {item['name']}"
        )
    lines.append("};")
    lines.append("")
    with open(HEADER_OUT, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {HEADER_OUT} ({len(items)} frames, {len(pages)} pages)")


if __name__ == "__main__":
    main()
