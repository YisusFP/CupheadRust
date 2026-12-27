"""Iconos de LevelHUDWeapon: assets/hud_weapon_N.png, uno por arma.

N = WEAPON_* de ffi_core.h; 6 y 7 son las dos del avion (plane_weapon_peashot y plane_weapon_bomb).
anim_ui_level_weapon_icon_*.anim y anim_ui_plane_weapon_*.anim usan 3 cuadros de 80x80 a 12 fps. En weapons_atlas salian
de 1x1 px: son sprites a 100 pixeles por unidad y ese empaquetador los trata a 1. Van en hojas aparte y pequenas (128x64
en PSP) para no rehacer los bancos de los niveles, que llevan weapons_atlas.

Uso: python tools/pack_hud_weapons.py   (UNITY_ASSETS para otra carpeta Assets de Unity)
"""
import os
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import unity_extract as unity

if "UNITY_ASSETS" in os.environ:
    unity.SPRITE_DIR = os.path.join(os.environ["UNITY_ASSETS"], "Sprite")
    unity.TEX_DIR = os.path.join(os.environ["UNITY_ASSETS"], "Texture2D")
WEAPONS = [f"equip_icon_weapon_{w}" for w in "peashot spread homing bouncer charge boomerang".split()]
WEAPONS += ["shmup_icon_bullet", "shmup_icon_bomb"]


def icon(name, guid_map, cache):
    """Recorte exacto de 80x80 (el sprite no va girado en su hoja) con la mascara de su malla."""
    info = unity.parse_sprite_asset(os.path.join(unity.SPRITE_DIR, name + ".asset"))
    page = guid_map[info["guid"]]
    if page not in cache:
        cache[page] = Image.open(page).convert("RGBA")
    # 100 pixeles por unidad y pivote al centro: de vertice a pixel del icono y de ahi a la hoja
    points = [(x * 100 + 40, 40 - y * 100) for x, y, _, _ in info["verts"]]
    _, _, u, v = info["verts"][0]
    left = round(u * cache[page].width - points[0][0])
    top = round((1 - v) * cache[page].height - points[0][1])
    mask = Image.new("L", (80, 80))
    for t in range(0, len(info["indices"]), 3):
        ImageDraw.Draw(mask).polygon([points[i] for i in info["indices"][t:t + 3]], fill=255)
    out = cache[page].crop((left, top, left + 80, top + 80))
    out.putalpha(ImageChops.multiply(out.getchannel("A"), mask))
    return out


def main():
    guid_map, cache = unity.build_guid_map(), {}
    for n, weapon in enumerate(WEAPONS):
        sheet = Image.new("RGBA", (256, 128))
        for k in range(3):
            sheet.paste(icon(f"{weapon}_{k + 1:04d}", guid_map, cache), (80 * k, 0))
        sheet.save(ROOT / f"assets/hud_weapon_{n}.png")
        print(f"assets/hud_weapon_{n}.png  {weapon}")


if __name__ == "__main__":
    main()
