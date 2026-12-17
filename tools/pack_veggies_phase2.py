import os
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, WORLD_SCALE, build_guid_map, load_sprite

from pathlib import Path
HEADER_OUT = str(Path(__file__).resolve().parents[0] / "shared/onion_atlas.h")
ATLAS_SIZE = 2048
PADDING = 2


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = build_guid_map()
    tex_cache = {}

    cry_break_frames = [f"veggie_onion_cry_{i:04d}" for i in (13, 11, 9, 7, 9, 11, 13, 15, 17)]
    anim_specs = [
        ("ONION_IDLE",       [f"veggie_onion_idle_{i:04d}" for i in range(1, 16, 2)], 12.0, True),
        ("ONION_CRY",        [f"veggie_onion_cry_{i:04d}" for i in range(15, 23)], 16.0, True),
        ("ONION_TEAR",       [f"veggie_onion_tear_drop_a_{i:04d}" for i in range(1, 4)], 14.0, True),
        ("ONION_PINK",       [f"veggie_onion_tear_drop_pink_{i:04d}" for i in range(1, 4)], 14.0, True),
        # anim_level_veggies_onion_in.anim: sprite nulo durante 0..0.9167s y luego 24 sprites
        # hasta 2.7917s (44 keys de 1/24s) -> ~13.1fps
        ("ONION_INTRO",      [f"veggie_onion_intro_{i:04d}" for i in range(1, 25)], 13.1, False),
        ("ONION_DEATH",      [f"veggie_onion_death_{i:04d}" for i in range(1, 17, 2)], 16.0, True),
        ("ONION_LEAVE",      [f"veggie_onion_death_leave_{i:04d}" for i in range(1, 33, 2)], 12.0, False),
        ("ONION_STREAM",     [f"veggie_onion_tears_loop_{i:04d}" for i in range(1, 5)], 18.0, True),
        ("ONION_STREAM_IN",  [f"veggie_onion_tears_intro_{i:04d}" for i in range(1, 6)], 24.0, False),
        ("ONION_STREAM_OUT", [f"veggie_onion_tears_outro_{i:04d}" for i in range(1, 8)], 24.0, False),
        ("ONION_SAD_START",  [f"veggie_onion_cry_{i:04d}" for i in range(1, 15, 2)], 6.0, False),
        ("ONION_BASHFUL",    [f"veggie_onion_bashful_{i:04d}" for i in range(1, 14, 2)] + [f"veggie_onion_bashful_leave_{i:04d}" for i in range(1, 33, 2)], 6.2, False),
        ("ONION_CRY_BREAK",  cry_break_frames, 10.3, False),
        ("ONION_TEAR_DIE",   [f"veggie_onion_tear_drop_death_a_{i:04d}" for i in range(1, 8, 2)], 16.0, False),
        ("ONION_PINK_DIE",   [f"veggie_onion_tear_drop_death_pink_{i:04d}" for i in range(1, 7)], 24.0, False),
    ]

    _, _, _, base_min_vy, _ = load_sprite("veggie_onion_idle_0001", guid_map, tex_cache)
    items = []
    anim_ranges = []
    for aname, sprite_names, fps, loop in anim_specs:
        first_idx = len(items)
        is_proj = aname in ("ONION_TEAR", "ONION_PINK", "ONION_TEAR_DIE", "ONION_PINK_DIE")
        is_stream = aname in ("ONION_STREAM", "ONION_STREAM_IN", "ONION_STREAM_OUT")
        for sname in sprite_names:
            img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache)
            if is_proj:
                ox, oy = -img.width // 2, -img.height // 2
            elif is_stream:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round(max_vy * WORLD_SCALE)
            else:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round((max_vy - base_min_vy) * WORLD_SCALE)
            items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})
        anim_ranges.append((aname, first_idx, len(items) - first_idx, fps, loop))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"onion_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Saved {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_veggies_phase2.py (escala Steam 1280x720)",
        "",
        f"const int ONION_ATLAS_PAGES = {len(pages)};",
        "",
        "enum OnionAnim {",
    ]
    for idx, (aname, _, _, _, _) in enumerate(anim_ranges):
        lines.append(f"    {aname} = {idx},")
    lines.append(f"    ONION_ANIM_COUNT = {len(anim_ranges)}")
    lines.append("};")
    lines.append("")
    lines.append("static const SpriteAnimDef ONION_ANIMS[ONION_ANIM_COUNT] = {")
    for aname, start, count, fps, loop in anim_ranges:
        lines.append(f"    {{ {start:2d}, {count:2d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame ONION_FRAMES[{len(items)}] = {{")
    for item in items:
        lines.append(
            f"    {{ {item['page']}, {item['ax']:3d}, {item['ay']:3d}, {item['w']:3d}, {item['h']:3d}, {item['ox']:4d}, {item['oy']:4d} }}, // {item['name']}"
        )
    lines.append("};")
    lines.append("")

    with open(HEADER_OUT, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {HEADER_OUT} ({len(items)} frames across {len(pages)} pages)")


if __name__ == "__main__":
    main()
