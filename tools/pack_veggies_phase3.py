import os
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, WORLD_SCALE, build_guid_map, load_sprite

from pathlib import Path
HEADER_OUT = str(Path(__file__).resolve().parents[0] / "shared/carrot_atlas.h")
ATLAS_SIZE = 2048
PADDING = 2


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = build_guid_map()
    tex_cache = {}

    anim_specs = [
        ("CARROT_IDLE",         [f"veggie_carrot_idle_{i:04d}" for i in range(1, 23, 3)], 12.0, True),
        ("CARROT_SHOOT",        [(f"veggie_carrot_shoot_body_{(i % 4) + 1:04d}", f"veggie_carrot_shoot_eyes_{i + 1:04d}") for i in range(6)], 14.0, True),
        ("CARROT_BOMB",         [f"veggie_carrot_bomb_large_{i:04d}" for i in range(1, 7)], 14.0, True),
        ("CARROT_RING",         [f"carrot_hypno_ring_{i:04d}" for i in range(1, 13)], 24.0, True),
        ("CARROT_INTRO",        [f"veggie_carrot_intro_{i:04d}" for i in range(1, 26, 2)], 12.48, False),
        ("CARROT_DEATH",        [f"veggie_carrot_death_{i:04d}" for i in range(1, 14)], 14.0, True),
        ("CARROT_BOMB_DEATH",   [f"veggie_carrot_bomb_death_a_{i:04d}" for i in range(1, 15, 2)], 18.0, False),
        ("CARROT_ATTACK_START", [f"veggie_carrot_shoot_transition_{i:04d}" for i in range(1, 10, 2)], 12.0, False),
        ("CARROT_ATTACK_END",   [f"veggie_carrot_shoot_transition_{i:04d}" for i in range(9, 0, -1)], 24.0, False),
        ("CARROT_SPARK",        [str(i) for i in range(1, 19, 2)], 12.0, False),
        ("CARROT_BG",           [f"veggie_carrot_bomb_small_{i:04d}" for i in range(1, 7)], 24.0, True),
        ("CARROT_DIRT_SHAKE",   [f"veggie_carrot_ground_burst_front_{i:04d}" for i in range(1, 6)], 12.0, True),
        ("CARROT_DIRT_FRONT",   [f"veggie_carrot_ground_burst_front_{i:04d}" for i in range(6, 19)], 24.0, False),
        ("CARROT_DIRT_BACK",    [f"veggie_carrot_ground_burst_back_{i:04d}" for i in range(9, 19)], 24.0, False),
    ]

    _, _, _, base_min_vy, _ = load_sprite("veggie_carrot_idle_0001", guid_map, tex_cache)
    items = []
    anim_ranges = []
    for aname, sprite_names, fps, loop in anim_specs:
        first_idx = len(items)
        is_proj = aname in ("CARROT_BOMB", "CARROT_RING", "CARROT_BOMB_DEATH", "CARROT_SPARK", "CARROT_BG")
        for entry in sprite_names:
            if isinstance(entry, tuple):
                body_name, eyes_name = entry
                img, min_vx, max_vx, min_vy, max_vy = load_sprite(body_name, guid_map, tex_cache)
                eyes, evx0, _, _, evy1 = load_sprite(eyes_name, guid_map, tex_cache)
                ox = round(min_vx * WORLD_SCALE)
                oy = -round((max_vy - base_min_vy) * WORLD_SCALE)
                eox = round(evx0 * WORLD_SCALE)
                eoy = -round((evy1 - base_min_vy) * WORLD_SCALE)
                img = img.copy()
                img.alpha_composite(eyes, (eox - ox, eoy - oy))
                sname = f"{body_name}+{eyes_name}"
            else:
                sname = entry
                img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache)
                if is_proj:
                    ox, oy = -img.width // 2, -img.height // 2
                else:
                    ox = round(min_vx * WORLD_SCALE)
                    oy = -round((max_vy - base_min_vy) * WORLD_SCALE)
            items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})
        anim_ranges.append((aname, first_idx, len(items) - first_idx, fps, loop))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"carrot_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Saved {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_veggies_phase3.py (escala Steam 1280x720)",
        "",
        f"const int CARROT_ATLAS_PAGES = {len(pages)};",
        "",
        "enum CarrotAnim {",
    ]
    for idx, (aname, _, _, _, _) in enumerate(anim_ranges):
        lines.append(f"    {aname} = {idx},")
    lines.append(f"    CARROT_ANIM_COUNT = {len(anim_ranges)}")
    lines.append("};")
    lines.append("")
    lines.append("static const SpriteAnimDef CARROT_ANIMS[CARROT_ANIM_COUNT] = {")
    for aname, start, count, fps, loop in anim_ranges:
        lines.append(f"    {{ {start:2d}, {count:2d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame CARROT_FRAMES[{len(items)}] = {{")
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
