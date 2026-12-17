"""Atlas de los proyectiles de Spread, Chaser, Lobber, Charge y Roundabout (basico y EX) + efecto de carga del Charge.

Clips de los Animator de cuphead-unity-pruebas (24 fps):
  Level_Weapon_Spread_Basic   -> anim_spread_basic_small_a / large_a        (spread_small_idle / spread_large_idle 1-4)
  Level_Weapon_Spread_Ex_Child-> anim_weapon_level_spread_ex_idle            (spread_ex_idle 1-4)
  Level_Weapon_Charge_Basic   -> anim_charge_basic / anim_charge_full_loop   (weapon_charge_loop 1-8 / large_loop 1-12)
  Player_Weapon_Charge_Ex_Burst -> animator_weapon_charge_ex (no loop)       (weapons_charge_EX 1-16)
  Player_Weapon_Charge_Charging_Effect -> Charging / ChargeFull              (weapon_charge_level1 / level2 1-6)
  Level_Weapon_Homing_Basic   -> anim_homing_basic_loop (speed 0)            (weapon_homing 1-8)
  Level_Weapon_Homing_Ex      -> anim_homing_ex_loop                         (weapon_homing_ex 1-8)
  Level_Weapon_Bouncer_Basic  -> anim_bouncer_basic_a..d                     (weapon_lobber_loop 0-10)
  Level_Weapon_Bouncer_Ex     -> anim_bouncer_ex_loop                        (weapon_lobber_EX_loop 1-8)
  Level_Weapon_Boomerang_Basic-> anim_boomerang_basic_a_shoot                (roundabout_loopA 1-10)
  Level_Weapon_Boomerang_Ex   -> anim_boomerang_ex_idle / die                (weapon_roundabout_EX_loop 1-12 / death 1-8)

Escribe assets/weapons_atlas_N.png y shared/weapons_atlas.h (pivote en el transform: ox = min_vx, oy = -max_vy).
Uso: python tools/pack_weapons_atlas.py   (UNITY_ASSETS / REPO para otras rutas, como pack_equip_atlas.py)
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import unity_extract
from atlas_packer import pack_items_multipage

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.environ.get("REPO", os.path.dirname(HERE))
if "UNITY_ASSETS" in os.environ:
    unity_extract.UNITY_ASSETS = os.environ["UNITY_ASSETS"]
    unity_extract.SPRITE_DIR = os.path.join(unity_extract.UNITY_ASSETS, "Sprite")
    unity_extract.TEX_DIR = os.path.join(unity_extract.UNITY_ASSETS, "Texture2D")
ASSETS_OUT = os.path.join(REPO, "assets")
HEADER_OUT = os.path.join(REPO, "shared", "weapons_atlas.h")


def seq(prefix, first, last):
    return [f"{prefix}_{i:04d}" for i in range(first, last + 1)]


# (enum, sprites, fps, loop)
ANIMS = [
    ("SPREAD_SMALL", seq("spread_small_idle", 1, 4), 24.0, True),
    ("SPREAD_LARGE", seq("spread_large_idle", 1, 4), 24.0, True),
    ("SPREAD_EX", seq("spread_ex_idle", 1, 4), 24.0, True),
    ("CHARGE_SMALL", seq("weapon_charge_loop", 1, 8), 24.0, True),
    ("CHARGE_FULL", seq("weapon_charge_large_loop", 1, 12), 24.0, True),
    ("CHARGE_EX", seq("weapons_charge_EX", 1, 16), 24.0, False),
    ("CHARGE_FX", seq("weapon_charge_level1", 1, 6), 24.0, True),
    ("CHARGE_FX_FULL", seq("weapon_charge_level2", 1, 6), 24.0, True),
    ("HOMING", seq("weapon_homing", 1, 8), 24.0, True),
    ("HOMING_EX", seq("weapon_homing_ex", 1, 8), 24.0, True),
    ("BOUNCER", seq("weapon_lobber_loop", 0, 10), 24.0, True),
    ("BOUNCER_EX", seq("weapon_lobber_EX_loop", 1, 8), 24.0, True),
    ("BOOMERANG", seq("roundabout_loopA", 1, 10), 24.0, True),
    ("BOOMERANG_EX", seq("weapon_roundabout_EX_loop", 1, 12), 24.0, True),
    ("BOOMERANG_EX_DIE", seq("weapon_roundabout_EX_death", 1, 8), 24.0, False),
    # Player_Weapon_Charge_Charging_Effect: segunda capa (chispas)
    ("CHARGE_ZAPS", seq("weapon_charge_level1_zaps", 1, 5), 24.0, True),
    ("CHARGE_ZAPS_FULL", seq("weapon_charge_level2_zaps", 1, 5), 24.0, True),
    # Player_Weapon_*_Muzzle (fps = cuadros / largo del clip)
    ("MUZZLE_SPREAD", seq("weapon_spread_spark", 1, 4), 20.0, False),
    ("MUZZLE_HOMING", seq("weapon_homing_spark", 1, 4), 10.7, False),
    ("MUZZLE_BOUNCER", seq("weapon_lobber_spark", 1, 4), 8.9, False),
    ("MUZZLE_CHARGE", seq("weapon_charge_spark", 1, 4), 20.0, False),
    ("MUZZLE_BOOMERANG", seq("weapon_roundabout_spark", 1, 4), 20.0, False),
    # estados de muerte / impacto de los Animator de cada proyectil
    ("SPREAD_HIT", seq("spread_small_hit", 1, 6), 24.0, False),
    ("SPREAD_HIT_LARGE", seq("spread_large_hit", 1, 6), 24.0, False),
    ("SPREAD_DIST", seq("spread_small_death", 1, 4), 8.7, False),
    ("SPREAD_DIST_LARGE", seq("spread_large_death", 1, 4), 8.7, False),
    ("SPREAD_EX_DIE", seq("spread_ex_death", 1, 7), 24.0, False),
    ("CHARGE_DIE", seq("weapon_charge_death", 1, 6), 20.5, False),
    ("CHARGE_DIE_FULL", seq("weapon_charge_large_death", 1, 13), 22.3, False),
    ("HOMING_DIE", seq("weapon_homing_death", 1, 4), 12.0, False),
    ("HOMING_EX_DIE", seq("weapon_homing_ex_death", 1, 4), 10.7, False),
    ("BOUNCER_DIE", seq("weapon_lobber_death", 1, 6), 14.4, False),
    ("BOUNCER_EX_EXPLODE", seq("weapon_lobber_EX_death", 1, 14), 17.7, False),
    ("BOOMERANG_DIE", seq("roundabout_death", 1, 6), 20.5, False),
    # Level_HUD_Weapon (animator_ui_level_weapon_icon, 3 cuadros a 12 fps en 80x80): mismos dibujos que
    # equip_icon_weapon_* (no se encontro el nombre exacto de los sprites del HUD)
    ("HUD_PEASHOT", seq("equip_icon_weapon_peashot", 1, 3), 12.0, True),
    ("HUD_SPREAD", seq("equip_icon_weapon_spread", 1, 3), 12.0, True),
    ("HUD_HOMING", seq("equip_icon_weapon_homing", 1, 3), 12.0, True),
    ("HUD_BOUNCER", seq("equip_icon_weapon_bouncer", 1, 3), 12.0, True),
    ("HUD_CHARGE", seq("equip_icon_weapon_charge", 1, 3), 12.0, True),
    ("HUD_BOOMERANG", seq("equip_icon_weapon_boomerang", 1, 3), 12.0, True),
]


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = unity_extract.build_guid_map()
    tex_cache = {}
    items, anims = [], []
    for enum, names, fps, loop in ANIMS:
        anims.append((enum, len(items), len(names), fps, loop))
        for name in names:
            img, min_vx, _max_vx, _min_vy, max_vy = unity_extract.load_sprite(name, guid_map, tex_cache)
            items.append({"name": name, "img": img, "w": img.width, "h": img.height,
                          "ox": round(min_vx * unity_extract.WORLD_SCALE), "oy": -round(max_vy * unity_extract.WORLD_SCALE)})
            print("%-34s %3dx%-3d off %d,%d" % (name, img.width, img.height, items[-1]["ox"], items[-1]["oy"]))

    pages = pack_items_multipage(items, 2048, 2)
    for i, page in enumerate(pages):
        path = os.path.join(ASSETS_OUT, f"weapons_atlas_{i}.png")
        page.save(path)
        print(f"Saved {path} ({page.width}x{page.height})")

    out = ["#pragma once", '#include "atlas_types.h"',
           "// Auto-generado por tools/pack_weapons_atlas.py (proyectiles de las 5 armas + carga del Charge).", "",
           f"const int WEAPONS_ATLAS_PAGES = {len(pages)};", "", "enum WeaponAnim {"]
    for i, (enum, *_rest) in enumerate(anims):
        out.append(f"    WA_{enum} = {i},")
    out += [f"    WA_COUNT = {len(anims)}", "};", "",
            f"static const SpriteFrame WEAPONS_FRAMES[{len(items)}] = {{"]
    for it in items:
        out.append(f"    {{ {it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:3d}, {it['h']:3d}, {it['ox']:4d}, {it['oy']:4d} }}, // {it['name']}")
    out += ["};", "", "static const SpriteAnimDef WEAPONS_ANIMS[WA_COUNT] = {"]
    for enum, start, n, fps, loop in anims:
        out.append(f"    {{ {start}, {n}, {fps:.1f}f, {'true' if loop else 'false'} }}, // {enum}")
    out += ["};", ""]
    with open(HEADER_OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print(f"Generated {HEADER_OUT} ({len(items)} frames, {len(pages)} pages)")


if __name__ == "__main__":
    main()
