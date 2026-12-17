import os
from PIL import Image
from atlas_packer import pack_items_multipage
from unity_extract import ASSETS_OUT, WORLD_SCALE, build_guid_map, load_sprite

from pathlib import Path
HEADER_OUT = str(Path(__file__).resolve().parents[0] / "shared/potato_atlas.h")

ATLAS_SIZE = 2048
PADDING = 2
SCENE_H = 720
SCENE_W = 1402  # 1402 px (±700) para paneo ±40 + paralaje -0.30 + camera shake


def compose_layer(names_and_pos, guid_map, tex_cache, out_path, fill_bg=None, crop_top=False):
    canvas = Image.new("RGBA", (SCENE_W, SCENE_H), fill_bg or (0, 0, 0, 0))
    for name, wx, wy in names_and_pos:
        img, min_vx, max_vx, min_vy, max_vy = load_sprite(name, guid_map, tex_cache)
        sx = round(((wx + min_vx) + 700.0) * WORLD_SCALE)
        sy = round((360.0 - (wy + max_vy)) * WORLD_SCALE)
        canvas.alpha_composite(img, (sx, sy))
    if crop_top:
        bbox = canvas.getbbox()
        if bbox:
            canvas = canvas.crop((0, bbox[1], SCENE_W, SCENE_H))
    canvas.save(out_path)
    print(f"Saved {out_path} ({canvas.width}x{canvas.height})")


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = build_guid_map()
    tex_cache = {}

    sky_layers = [
        ("veggie_bg_0012", 0.0, 0.0),
        ("veggie_bg_clouds_0001", 0.0, 0.0),
        ("veggie_bg_clouds_0002", 0.0, 0.0),
        ("veggie_bg_clouds_0003", 0.0, 0.0),
        ("veggie_bg_clouds_0004", 0.0, 0.0),
        ("veggie_bg_clouds_0005", 0.0, 0.0),
        ("veggie_bg_clouds_0006", 0.0, 0.0),
        ("veggie_bg_clouds_0007", 0.0, 0.0),
    ]
    far_layers = [
        ("veggie_bg_0011", 0.0, 0.0),
        ("veggie_bg_0010", 0.0, 0.0),
        ("veggie_bg_0009", 0.0, 0.0),
        ("veggie_bg_0008", 0.0, 0.0),
    ]
    back_layers = [
        ("veggie_bg_0007", 0.0, 0.0),
        ("veggie_bg_0006", 0.0, 0.0),
        ("veggie_bg_0005", 0.0, 0.0),
        ("veggie_bg_0004", 0.0, 0.0),
    ]
    compose_layer(sky_layers, guid_map, tex_cache, os.path.join(ASSETS_OUT, "veggies_sky.png"), fill_bg=(168, 212, 224, 255))
    compose_layer(far_layers, guid_map, tex_cache, os.path.join(ASSETS_OUT, "veggies_far.png"), crop_top=True)
    compose_layer(back_layers, guid_map, tex_cache, os.path.join(ASSETS_OUT, "veggies_bg.png"), crop_top=True)
    compose_layer([("veggie_bg_0003", 0.0, 0.0)], guid_map, tex_cache, os.path.join(ASSETS_OUT, "veggies_mid.png"), crop_top=True)
    compose_layer([("veggie_bg_0002", 19.0, -13.0), ("veggie_bg_0001", 19.0, -16.0)], guid_map, tex_cache, os.path.join(ASSETS_OUT, "veggies_fg.png"), crop_top=True)

    anim_specs = [
        ("POTATO_IDLE",     [f"veggie_potato_idle_{i:04d}" for i in range(1, 6)], 12.0, True),
        ("POTATO_SHOOT",    [f"veggie_potato_shoot_{i:03d}" if i < 10 else f"veggie_potato_shoot_{i:04d}" for i in range(1, 23, 2)], 16.0, False),
        ("POTATO_SHOT",     [f"veggie_potato_shot_{i:04d}" for i in range(1, 9)], 18.0, True),
        ("POTATO_PINK",     [f"veggie_potato_shot_pink_{i:04d}" for i in range(1, 5)], 14.0, True),
        ("POTATO_INTRO",    [f"veggie_potato_intro_{i:04d}" for i in range(1, 12)], 24.0, False),
        ("POTATO_DEATH",    [f"veggie_potato_death_{i:04d}" for i in range(1, 8)], 16.0, True),
        ("POTATO_LEAVE",    [f"veggie_potato_leave_{i:04d}" for i in range(0, 35, 2)], 12.34, False),
        ("POTATO_SPIT_FX",  [f"veggie_potato_shoot_fx_{i:04d}" for i in range(1, 14, 2)], 12.0, False),
        ("POTATO_SHOT_DIE", [f"veggie_potato_shot_death_{i:04d}" for i in range(1, 8, 2)], 16.0, False),
        ("POTATO_PINK_DIE", [f"veggie_potato_shot_pink_death_{i:04d}" for i in range(1, 6)], 24.0, False),
    ]

    _, _, _, pot_min_vy, _ = load_sprite("veggie_potato_idle_0001", guid_map, tex_cache)
    items = []
    anim_ranges = []
    for aname, sprite_names, fps, loop in anim_specs:
        first_idx = len(items)
        is_proj = aname in ("POTATO_SHOT", "POTATO_PINK", "POTATO_SHOT_DIE", "POTATO_PINK_DIE")
        is_origin = aname == "POTATO_SPIT_FX"
        for sname in sprite_names:
            img, min_vx, max_vx, min_vy, max_vy = load_sprite(sname, guid_map, tex_cache)
            if is_proj:
                ox, oy = -img.width // 2, -img.height // 2
            elif is_origin:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round(max_vy * WORLD_SCALE)
            else:
                ox = round(min_vx * WORLD_SCALE)
                oy = -round((max_vy - pot_min_vy) * WORLD_SCALE)
            items.append({"name": sname, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy})
        anim_ranges.append((aname, first_idx, len(items) - first_idx, fps, loop))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for p_idx, page_img in enumerate(pages):
        p_path = os.path.join(ASSETS_OUT, f"potato_atlas_{p_idx}.png")
        page_img.save(p_path)
        print(f"Saved {p_path} ({page_img.width}x{page_img.height})")

    lines = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_veggies_phase1.py (escala Steam 1280x720)",
        "",
        f"const int POTATO_ATLAS_PAGES = {len(pages)};",
        "",
        "enum PotatoAnim {",
    ]
    for idx, (aname, _, _, _, _) in enumerate(anim_ranges):
        lines.append(f"    {aname} = {idx},")
    lines.append(f"    POTATO_ANIM_COUNT = {len(anim_ranges)}")
    lines.append("};")
    lines.append("")
    lines.append("static const SpriteAnimDef POTATO_ANIMS[POTATO_ANIM_COUNT] = {")
    for aname, start, count, fps, loop in anim_ranges:
        lines.append(f"    {{ {start:2d}, {count:2d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {aname}")
    lines.append("};")
    lines.append("")
    lines.append(f"static const SpriteFrame POTATO_FRAMES[{len(items)}] = {{")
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
