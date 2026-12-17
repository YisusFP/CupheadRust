import os
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, WORLD_SCALE, build_guid_map, load_sprite

from pathlib import Path
RADISH_H = str(Path(__file__).resolve().parents[0] / "shared/radish_atlas.h")
DIRT_H = str(Path(__file__).resolve().parents[0] / "shared/dirt_atlas.h")
EXPLO_H = str(Path(__file__).resolve().parents[0] / "shared/explo_atlas.h")
ATLAS_SIZE = 2048
PADDING = 2


def pack_and_emit(name_prefix, header_out, pages_const, enum_name, count_const, anims_var, frames_var, specs, guid_map, tex_cache, oy_mode):
    items = []
    anim_ranges = []
    for aname, sprite_names, fps, loop in specs:
        first_idx = len(items)
        for sname in sprite_names:
            img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache)
            if oy_mode == "center":
                ox, oy = -img.width // 2, -img.height // 2
            else:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round(max_vy * WORLD_SCALE)
            items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})
        anim_ranges.append((aname, first_idx, len(items) - first_idx, fps, loop))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"{name_prefix}_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Saved {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_veggies_shared.py",
        "",
        f"const int {pages_const} = {len(pages)};",
        "",
        f"enum {enum_name} {{",
    ]
    for idx, (aname, _, _, _, _) in enumerate(anim_ranges):
        lines.append(f"    {aname} = {idx},")
    lines.append(f"    {count_const} = {len(anim_ranges)}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteAnimDef {anims_var}[{count_const}] = {{")
    for aname, start, count, fps, loop in anim_ranges:
        lines.append(f"    {{ {start:2d}, {count:2d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame {frames_var}[{len(items)}] = {{")
    for item in items:
        lines.append(
            f"    {{ {item['page']}, {item['ax']:3d}, {item['ay']:3d}, {item['w']:3d}, {item['h']:3d}, {item['ox']:4d}, {item['oy']:4d} }}, // {item['name']}"
        )
    lines.append("};")
    lines.append("")
    with open(header_out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {header_out} ({len(items)} frames across {len(pages)} pages)")


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = build_guid_map()
    tex_cache = {}

    radish_specs = [
        ("RADISH_INTRO", [f"radish_intro_{i:04d}" for i in range(1, 31, 3)], 5.2, False),
        ("RADISH_MOVE",  [f"radish_move_{i:04d}" for i in range(1, 5)], 12.0, True),
        ("RADISH_DEATH", [f"radish_death_{i:04d}" for i in range(1, 13)], 12.0, True),
        ("RADISH_POOF",  [f"merdusa_pufferfish_deathpoof_{i:04d}" for i in range(1, 18)], 24.0, False),
        ("RADISH_BIT_A", [f"a_radish_bits_{i:04d}" for i in range(1, 9)], 24.0, True),
        ("RADISH_BIT_B", [f"b_radish_bits_{i:04d}" for i in range(1, 9)], 24.0, True),
        ("RADISH_BIT_C", [f"c_radish_bits_{i:04d}" for i in range(1, 9)], 24.0, True),
        ("RADISH_BIT_D", [f"d_radish_bits_{i:04d}" for i in range(1, 9)], 24.0, True),
    ]
    pack_and_emit(
        "radish", RADISH_H, "RADISH_ATLAS_PAGES", "RadishAnim", "RADISH_ANIM_COUNT",
        "RADISH_ANIMS", "RADISH_FRAMES", radish_specs, guid_map, tex_cache, "origin"
    )

    dirt_specs = [
        ("DIRT_SHAKE", [f"veggie_potato_ground_burst_front_{i:04d}" for i in range(1, 6)], 12.0, True),
        ("DIRT_FRONT", [f"veggie_potato_ground_burst_front_{i:04d}" for i in range(6, 19)], 24.0, False),
        ("DIRT_BACK",  [f"veggie_potato_ground_burst_back_{i:04d}" for i in range(8, 19)], 24.0, False),
    ]
    pack_and_emit(
        "dirt", DIRT_H, "DIRT_ATLAS_PAGES", "DirtAnim", "DIRT_ANIM_COUNT",
        "DIRT_ANIMS", "DIRT_FRAMES", dirt_specs, guid_map, tex_cache, "origin"
    )

    explo_specs = [
        ("BOSS_EXPLO", [f"boss_explosion_{i:04d}" for i in range(1, 12)], 24.0, False),
    ]
    pack_and_emit(
        "explo", EXPLO_H, "EXPLO_ATLAS_PAGES", "ExploAnim", "EXPLO_ANIM_COUNT",
        "EXPLO_ANIMS", "EXPLO_FRAMES", explo_specs, guid_map, tex_cache, "center"
    )


if __name__ == "__main__":
    main()
