"""Atlas del menu de equipamiento del mapa (Map_UI.prefab -> EquipGUI / MapEquipUICard).

Saca los sprites originales de cuphead-unity-pruebas y escribe:
  assets/equip_atlas_N.png
  shared/equip_atlas.h  (EQUIP_FRAMES + EQUIP_RECTS)

Una Image de Unity UI dibuja el rect completo del sprite (m_Rect) estirado a su RectTransform; aqui el sprite se
recorta a su bbox, asi que cada cuadro guarda tambien el tamano del rect original (EQUIP_RECTS) y el offset del recorte
dentro de ese rect (ox, oy desde la esquina superior izquierda).

Uso (Windows, rutas por defecto de unity_extract):   python tools/pack_equip_atlas.py
Otras rutas:  set UNITY_ASSETS=...\\cuphead-unity-pruebas\\Assets  y/o  set REPO=...\\CupheadRustByYisusFP
"""
import os
import re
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
HEADER_OUT = os.path.join(REPO, "shared", "equip_atlas.h")
ATLAS_SIZE = 2048
PADDING = 2


def frames(prefix, n):
    return [f"{prefix}_{i:04d}" for i in range(1, n + 1)]


# (enum C++, [sprites]) en el orden en que se generan los indices
GROUPS = [
    ("FRONT_CH", ["ch_equip_front"]),
    ("FRONT_MM", ["mm_equip_front"]),
    ("FRONT_NOISE", ["generic_equip_front_title_noise"]),
    ("FRONT_MM_1P", ["mm_equip_front_(single_player_cover)"]),
    ("BACK_CH", ["ch_equip_back"]),
    ("BACK_MM", ["mm_equip_back"]),
    ("BACK_NOISE_CH", ["ch_equip_back_title_noise"]),
    ("BACK_NOISE_MM", ["mm_equip_back_title_noise"]),
    ("BACK_6", ["generic_equip_back_6_icons"]),
    ("BACK_SUPER", ["generic_equip_back_super_icons"]),
    ("BACK_9", ["generic_equip_back_9_icons"]),
    ("SELECTOR", frames("equip_menu_selector", 3)),
    ("SHEEN", frames("equip_icon_sheen", 5)),
    ("EMPTY", ["equip_icon_empty"]),
    ("EMPTY_SLOT", frames("equip_icon_empty", 8)),
    ("LIST", frames("equip_icon_list", 4)),
    # MapEquipUICardBackSelectSelectionCursor: marca del objeto equipado
    ("EQUIP_E", frames("equip_E", 4)),
    # WEAPON_* de ffi_core.h (0..5)
    ("W_PEASHOT", frames("equip_icon_weapon_peashot", 3)),
    ("W_SPREAD", frames("equip_icon_weapon_spread", 3)),
    ("W_HOMING", frames("equip_icon_weapon_homing", 3)),
    ("W_BOUNCER", frames("equip_icon_weapon_bouncer", 3)),
    ("W_CHARGE", frames("equip_icon_weapon_charge", 3)),
    ("W_BOOMERANG", frames("equip_icon_weapon_boomerang", 3)),
    # AbstractMapCardIcon.greyIcons: el arma equipada en la otra casilla
    ("W_PEASHOT_GREY", frames("equip_icon_weapon_peashot_grey", 3)),
    ("W_SPREAD_GREY", frames("equip_icon_weapon_spread_grey", 3)),
    ("W_HOMING_GREY", frames("equip_icon_weapon_homing_grey", 3)),
    ("W_BOUNCER_GREY", frames("equip_icon_weapon_bouncer_grey", 3)),
    ("W_CHARGE_GREY", frames("equip_icon_weapon_charge_grey", 3)),
    ("W_BOOMERANG_GREY", frames("equip_icon_weapon_boomerang_grey", 3)),
    # MapEquipUICardBackSelect.SUPERS
    ("S_BEAM", frames("equip_icon_super_beam", 3)),
    ("S_INVINCIBLE", frames("equip_icon_super_invincible", 3)),
    ("S_GHOST", frames("equip_icon_super_ghost", 3)),
    # MapEquipUICardBackSelect.CHARMS (sin los del DLC)
    ("C_HP1", frames("equip_icon_charm_hp1", 3)),
    ("C_COFFEE", frames("equip_icon_charm_coffee", 3)),
    ("C_SMOKE", frames("equip_icon_charm_smoke-dash", 3)),
    ("C_PARRY", frames("equip_icon_charm_parry_slapper", 3)),
    ("C_HP2", frames("equip_icon_charm_hp2", 3)),
    ("C_WHETSTONE", frames("equip_icon_charm_parry_attack", 3)),
]


def sprite_rect(name):
    """m_Rect (ancho, alto), m_Pivot y m_PixelsToUnits del .asset del sprite."""
    txt = open(os.path.join(unity_extract.SPRITE_DIR, name + ".asset"), encoding="utf-8", errors="ignore").read()
    m = re.search(r"m_Rect:\s*serializedVersion: \d+\s*x: [-\d.e]+\s*y: [-\d.e]+\s*width: ([\d.e]+)\s*height: ([\d.e]+)", txt)
    rw, rh = float(m.group(1)), float(m.group(2))
    p = re.search(r"m_Pivot: \{x: ([-\d.e]+), y: ([-\d.e]+)\}", txt)
    ppu = float(re.search(r"m_PixelsToUnits: ([\d.e]+)", txt).group(1))
    return rw, rh, float(p.group(1)), float(p.group(2)), ppu


def main():
    os.makedirs(ASSETS_OUT, exist_ok=True)
    guid_map = unity_extract.build_guid_map()
    tex_cache = {}
    items = []
    enums = []
    for enum, names in GROUPS:
        enums.append((enum, len(items), len(names)))
        for name in names:
            img, min_vx, max_vx, min_vy, max_vy = unity_extract.load_sprite(name, guid_map, tex_cache, use_world_scale=False)
            rw, rh, pvx, pvy, ppu = sprite_rect(name)
            # bbox recortado (unidades del sprite, relativo al pivote) -> pixeles desde la esquina sup. izq. del rect
            ox = round(min_vx * ppu + pvx * rw)
            oy = round(rh - (max_vy * ppu + pvy * rh))
            items.append({"name": name, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy,
                          "rw": round(rw), "rh": round(rh)})
            print("%-40s %4dx%-4d rect %4dx%-4d off %d,%d" % (name, img.width, img.height, rw, rh, ox, oy))

    pages = pack_items_multipage(items, ATLAS_SIZE, PADDING)
    for i, page in enumerate(pages):
        path = os.path.join(ASSETS_OUT, f"equip_atlas_{i}.png")
        page.save(path)
        print(f"Saved {path} ({page.width}x{page.height})")

    out = [
        "#pragma once",
        '#include "atlas_types.h"',
        "// Auto-generado por tools/pack_equip_atlas.py (menu de equipamiento: MapEquipUICard de Map_UI.prefab).",
        "// EQUIP_FRAMES: ox, oy = esquina del recorte dentro del rect original del sprite (EQUIP_RECTS).",
        "",
        f"const int EQUIP_ATLAS_PAGES = {len(pages)};",
        "",
        "enum EquipSprite {",
    ]
    for enum, start, n in enums:
        out.append(f"    EQ_{enum} = {start}, // {n} cuadro(s)")
    out.append(f"    EQ_FRAME_COUNT = {len(items)}")
    out.append("};")
    out.append("")
    out.append("static const SpriteFrame EQUIP_FRAMES[EQ_FRAME_COUNT] = {")
    for it in items:
        out.append(f"    {{ {it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:4d}, {it['h']:4d}, {it['ox']:4d}, {it['oy']:4d} }}, // {it['name']}")
    out.append("};")
    out.append("")
    out.append("struct EquipRect { int16_t w, h; };")
    out.append("static const EquipRect EQUIP_RECTS[EQ_FRAME_COUNT] = {")
    for it in items:
        out.append(f"    {{ {it['rw']:4d}, {it['rh']:4d} }}, // {it['name']}")
    out.append("};")
    out.append("")
    with open(HEADER_OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print(f"Generated {HEADER_OUT} ({len(items)} frames, {len(pages)} pages)")


if __name__ == "__main__":
    main()
