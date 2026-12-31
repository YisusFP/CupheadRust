"""Lo que le falta a shop_atlas para que la tienda sea la de scene_shop.unity: el contador de monedas y el polvo al caer un articulo.

    python tools/pack_shop_extra.py [raiz del proyecto exportado de Unity, la que contiene Assets]

- Contador (ShopScenePlayer.coinSprites): ch_world_map_gold_number_0000..0060 y world_map_gold_icon_mugman, de la hoja
  Map_HUD_Coin_Numbers. Los shop_coin_* de atlas_shop_coin no los usa ninguna escena (y en shop_atlas estan vacios, de 1x1).
- Polvo (Poof_Dust.prefab): cuphead_jump_dust_a_0001..0007, el del salto; de cuphead_atlas, que guarda uno de cada dos.

Escribe assets/shop_extra_atlas.png y shared/shop_extra_atlas.h. Sin argumento usa CUPHEAD_UNITY_ROOT o `git config cuphead.unityRoot`.
"""
from pathlib import Path
import os
import re
import subprocess
import sys
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
SHEET = "sactx-1024x1024-BC7-Map_HUD_Coin_Numbers-bcc06763.png"
NUMBERS = 61
SIDE = 512


def unity_root():
    if len(sys.argv) > 1:
        return Path(sys.argv[1])
    found = os.environ.get("CUPHEAD_UNITY_ROOT")
    if not found:
        found = subprocess.run(["git", "config", "--get", "cuphead.unityRoot"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    if not found:
        sys.exit("Falta la raiz del proyecto de Unity: argumento, CUPHEAD_UNITY_ROOT o git config cuphead.unityRoot")
    return Path(found)


def trimmed(image, left, top):
    x0, y0, x1, y1 = image.getchannel("A").point(lambda a: 255 if a > 3 else 0).getbbox()
    return image.crop((x0, y0, x1, y1)), round(left + x0), round(top + y0)


def drawings():
    """(nombre, imagen, x, y): la esquina desde el pivote, hacia abajo, en unidades."""
    assets = unity_root() / "Assets"
    sheet = Image.open(assets / "Texture2D" / SHEET).convert("RGBA")
    for name in [f"ch_world_map_gold_number_{i:04}" for i in range(NUMBERS)] + ["world_map_gold_icon_mugman"]:
        text = (assets / "Sprite" / f"{name}.asset").read_text(encoding="utf8")
        x, y, w, h = (int(float(v)) for v in re.search(r"m_Rect:\s+serializedVersion: 2\s+x: (\S+)\s+y: (\S+)\s+width: (\S+)\s+height: (\S+)", text).groups())
        yield (name, *trimmed(sheet.crop((x, sheet.height - y - h, x + w, sheet.height - y)), -w / 2, -h / 2))
    text = (ROOT / "shared/cuphead_atlas.h").read_text(encoding="utf8")
    for i in (1, 3, 5, 7):
        name = f"cuphead_jump_dust_a_{i:04}"
        page, x, y, w, h, left, top = map(int, re.search(r"\{ *(\d+), *(\d+), *(\d+), *(\d+), *(\d+), *(-?\d+), *(-?\d+) *\}, // " + name, text).groups())
        with Image.open(ROOT / f"assets/cuphead_atlas_{page}.png") as image:
            yield name, image.convert("RGBA").crop((x, y, x + w, y + h)), left, top


def main():
    items = list(drawings())
    page, spots, x, y, row = Image.new("RGBA", (SIDE, SIDE)), {}, 2, 2, 0
    for name, image, _, _ in sorted(items, key=lambda i: -i[1].height):
        if x + image.width + 2 > SIDE:
            x, y, row = 2, y + row + 2, 0
        assert y + image.height + 2 <= SIDE
        page.paste(image, (x, y))
        spots[name] = x, y
        x, row = x + image.width + 2, max(row, image.height)
    page.save(ROOT / "assets/shop_extra_atlas.png")
    rows = "\n".join(f"    {{0, {spots[n][0]:4}, {spots[n][1]:4}, {i.width:4}, {i.height:4}, {l:5}, {t:5}}}, // {n}" for n, i, l, t in items)
    (ROOT / "shared/shop_extra_atlas.h").write_text(f"""#pragma once
#include "atlas_types.h"
// GENERADO por tools/pack_shop_extra.py. No editar a mano. Contador de monedas y polvo de la tienda; en la PSP van dentro de
// shop_nat (platforms/psp/pack_shop.py), detras de los de SHOP_SPR_FRAMES.
enum ShopExtraId {{
    SHOP_EXTRA_NUMBER = 0, // {NUMBERS} cuadros: de x0 a x{NUMBERS - 1}
    SHOP_EXTRA_COIN = {NUMBERS},
    SHOP_EXTRA_DUST = {NUMBERS + 1}, // 4 cuadros, a 12 por segundo
    SHOP_EXTRA_COUNT = {len(items)}
}};
#ifndef __PSP__
CH_RODATA SpriteFrame SHOP_EXTRA_FRAMES[SHOP_EXTRA_COUNT] = {{
{rows}
}};
#endif
""", encoding="utf8", newline="\n")
    print(f"shop_extra_atlas: {len(items)} dibujos")


if __name__ == "__main__":
    main()
