import os
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, WORLD_SCALE, build_guid_map, load_sprite

from pathlib import Path
OUT_H = str(Path(__file__).resolve().parents[0] / "shared/cuphead_atlas.h")

ATLAS_SIZE = 2048
PADDING = 2

ANIMS = [
    ("IDLE",               "cuphead_idle_",                  1, 5,  1, 12.0, "foot",   True),
    ("RUN",                "cuphead_run_",                   1, 16, 1, 24.0, "foot",   True),
    ("JUMP",               "cuphead_jump_",                  1, 8,  1, 24.0, "foot",   True),
    ("DUCK",               "cuphead_duck_idle_",             1, 5,  1, 12.0, "foot",   True),
    ("DASH",               "cuphead_dash_",                  1, 6,  1, 24.0, "foot",   False),
    ("SHOOT_STRAIGHT",     "cuphead_shoot_straight_",        1, 3,  1, 24.0, "foot",   False),
    ("SHOOT_UP",           "cuphead_shoot_up_",              1, 3,  1, 24.0, "foot",   False),
    ("SHOOT_DIAG_UP",      "cuphead_shoot_diagonal_up_",     1, 3,  1, 24.0, "foot",   False),
    ("PARRY",              "cuphead_parry_",                 1, 8,  2, 20.0, "foot",   False),
    ("HIT",                "cuphead_hit_",                   1, 6,  1, 18.0, "foot",   False),
    ("PEASHOT",            "weapon_peashot_main_",           1, 6,  1, 24.0, "center", True),
    ("RUN_SHOOT",          "cuphead_run_shoot_",             1, 16, 1, 24.0, "foot",   True),
    ("RUN_SHOOT_DIAG_UP",  "cuphead_run_shoot_diagonal_up_", 1, 16, 1, 24.0, "foot",   True),
    ("DUCK_SHOOT",         "cuphead_duck_shoot_",            1, 3,  1, 24.0, "foot",   False),
    ("SHOOT_DOWN",         "cuphead_shoot_down_",            1, 3,  1, 24.0, "foot",   False),
    ("SHOOT_DIAG_DOWN",    "cuphead_shoot_diagonal_down_",   1, 3,  1, 24.0, "foot",   False),
    ("PARRY_FX",           "Cuphead-ParryEffectA_",          1, 2,  1, 24.0, "center", False),
    ("PARRY_FX_B",         "Cuphead-ParryEffectB_",          1, 1,  1, 24.0, "center", False),
    ("EX_FORWARD",         "cuphead_ex_straight_",           1, 15, 1, 24.0, "foot",   False),
    ("EX_UP",              [f"cuphead_ex_up_000{i}" for i in range(1, 16)], 0, 0, 0, 24.0, "foot", False),
    ("EX_DIAG_UP",         "cuphead_ex_diagonal_up_",        1, 15, 1, 24.0, "foot",   False),
    ("EX_DOWN",            "cuphead_ex_down_",               1, 15, 1, 24.0, "foot",   False),
    ("EX_DIAG_DOWN",       "cuphead_ex_diagonal_down_",      1, 15, 1, 24.0, "foot",   False),
    ("EX_FORWARD_AIR",     "cuphead_ex_straight_air_",       1, 6,  1, 12.0, "foot",   False),
    ("EX_UP_AIR",          "cuphead_ex_up_air_",             1, 6,  1, 12.0, "foot",   False),
    ("EX_DIAG_UP_AIR",     "cuphead_ex_diagonal_up_air_",    1, 6,  1, 12.0, "foot",   False),
    ("EX_DOWN_AIR",        "cuphead_ex_down_air_",           1, 6,  1, 12.0, "foot",   False),
    ("EX_DIAG_DOWN_AIR",   "cuphead_ex_diagonal_down_air_",  1, 6,  1, 12.0, "foot",   False),
    ("PEASHOT_EX_INTRO",   "weapon_peashot_EX_intro_",       1, 3,  1, 24.0, "center", False),
    ("PEASHOT_EX_LOOP",    "weapon_peashot_EX_loop_",        1, 7,  2, 12.0, "center", True),
    ("PEASHOT_EX_DIE",     ["weapon_peashot_ex_death_0001", "weapon_peashot_ex_death_0003", "weapon_peashot_ex_death_0005", "weapon_peashot_EX_death_0007", "weapon_peashot_EX_death_0009"], 0, 0, 0, 12.0, "center", False),
    ("DUCK_START",         ["cuphead_duck_0001", "cuphead_duck_0004", "cuphead_duck_0006", "cuphead_duck_0008"], 0, 0, 0, 24.0, "foot", False),
    ("TURN",               "cuphead_run_turnaround_",        1, 2,  1, 24.0, "foot",   False),
    ("TURN_SHOOT",         "cuphead_run_shoot_turnaround_",  1, 2,  1, 24.0, "foot",   False),
    ("SHADOW",             "player_jumpShadow_",             1, 9,  1, 1.0,  "origin", False),
    ("GROUND_DUST",        "cuphead_jump_dust_a_",           1, 13, 2, 12.0, "origin", False),
    ("DASH_DUST",          "player_dashDustA_",              1, 15, 2, 12.8, "origin", False),
    ("RUN_DUST",           "playerDustA_",                   1, 19, 2, 12.6, "center", False),
    ("PEASHOT_MUZZLE",     "weapon_peashot_spark_",          1, 3,  2, 10.0, "center", False),
    ("PEASHOT_DIE",        ["weapon_peashot_death_0001", "weapon_peashot_death_0003", "weapon_peashot_death_0005", "weapon_peashot_death_0006"], 0, 0, 0, 16.0, "center", False),
]


def main():
    guid_map = build_guid_map()
    tex_cache = {}

    _, _, _, foot_min_vy, _ = load_sprite("cuphead_idle_0001", guid_map, tex_cache)

    items = []
    anim_ranges = []
    for anim_name, prefix, start_i, end_i, step_i, fps, align_mode, loop in ANIMS:
        first_idx = len(items)
        names = prefix if isinstance(prefix, list) else [f"{prefix}{i:04d}" for i in range(start_i, end_i + 1, step_i)]
        for sname in names:
            img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache)
            if align_mode == "center":
                ox = -img.width // 2
                oy = -img.height // 2
            elif align_mode == "origin":
                ox = round(min_vx * WORLD_SCALE)
                oy = -round(max_vy * WORLD_SCALE)
            else:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round((max_vy - foot_min_vy) * WORLD_SCALE)
            items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})
        anim_ranges.append((anim_name, first_idx, len(items) - first_idx, fps, loop))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    os.makedirs(ASSETS_OUT, exist_ok=True)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"cuphead_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Packed {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_cuphead_atlas.py (escala Steam 1280x720)",
        "",
        f"const int CUPHEAD_ATLAS_PAGES = {len(pages)};",
        "",
        "enum CupheadAnim {",
    ]
    for idx, (aname, _, _, _, _) in enumerate(anim_ranges):
        lines.append(f"    ANIM_{aname} = {idx},")
    lines.append(f"    ANIM_COUNT = {len(anim_ranges)}")
    lines.append("};")
    lines.append("")
    lines.append("static const SpriteAnimDef CUPHEAD_ANIMS[ANIM_COUNT] = {")
    for aname, start, count, fps, loop in anim_ranges:
        lines.append(f"    {{ {start:3d}, {count:2d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame CUPHEAD_FRAMES[{len(items)}] = {{")
    for item in items:
        lines.append(
            f"    {{ {item['page']}, {item['ax']:3d}, {item['ay']:3d}, {item['w']:2d}, {item['h']:2d}, {item['ox']:3d}, {item['oy']:3d} }}, // {item['name']}"
        )
    lines.append("};")
    lines.append("")

    with open(OUT_H, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {OUT_H}")


if __name__ == "__main__":
    main()
