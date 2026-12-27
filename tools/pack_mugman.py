"""Mugman donde el juego usaba a Cuphead repintado: Super Art I, Whetstone y las cartas del medidor.

  python3 tools/pack_mugman.py <Assets de Unity>

Escribe assets/super_fx_mm.png, assets/hud_mm_cards.png, hud50_mm.rgba y shared/mugman_atlas.h. Los demas cuadros de Mugman de la
PSP salen de platforms/psp/pack_mug.py.
"""
import json
import re
import sys
from pathlib import Path

from PIL import Image

import pack_house_scene as scene

ROOT = Path(__file__).resolve().parents[1]
PAGE = 1360  # 512 en la PSP: un punto de textura por pixel.


class Source:
    def __init__(self, assets, cache=None):
        self.unity = scene.Unity(assets, cache)
        self.assets = Path(assets) if assets else None

    def load(self, name):
        """(imagen, x, y, pixeles por unidad). Unity repite numeros: el cuerpo es el de menos de 600 de ancho."""
        if self.unity.cache:
            return *self.unity.sprite(name), json.loads((self.unity.cache / "ori.json").read_text())[name]["ppu"]
        for suffix in ("", "_0", "_1", "_2"):
            path = self.assets / f"Sprite/{name}{suffix}.asset"
            if path.exists():
                text = path.read_text()
                if float(re.search(r"m_Rect:.*?width: (\S+)", text, re.S)[1]) < 600:
                    return *self.unity.sprite(name + suffix), float(re.search(r"m_PixelsToUnits: (\S+)", text)[1])
        raise FileNotFoundError(name)


def main():
    src = Source(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None)
    from atlas_packer import pack_items_multipage
    order = [f"mugman_super_beam_{k:04d}" for k in range(1, 24)]
    order += [f"mm_charm_parry_attack_{k:04d}" for k in range(1, 9)]
    order += [f"mm_charm_parry_attack_spark_{k:04d}" for k in range(1, 6)]
    items = []
    for n in order:
        im, x, y, ppu = src.load(n)
        im = im.resize((round(im.width / ppu), round(im.height / ppu)), Image.Resampling.LANCZOS)
        items.append(dict(name=n, img=im, w=im.width, h=im.height, ox=x, oy=y))
    pages = pack_items_multipage(items, PAGE, 4)
    assert len(pages) == 1, len(pages)
    full = Image.new("RGBA", (PAGE, PAGE))
    full.paste(pages[0], (0, 0))
    full.save(ROOT / "assets/super_fx_mm.png", optimize=True)
    at = {i["name"]: i for i in items}
    # En la PSP va dentro de mm_foot_v1.lz4: despues, platforms/psp/pack_fast_pages.py y pack_bands.py.
    mug = ROOT / "builds/psp-mug/assets/mug"
    if mug.is_dir():
        sys.path.insert(0, str(ROOT / "platforms/psp"))
        from pack import encode_gu
        encode_gu(full, mug / "super_fx_mm.gu")

    # Los dorsos son iguales; cambian las tres caras (picas en vez de rombos). Hoja aparte: hud_atlas va dentro de
    # los ocho bancos de nivel de la PSP. Mismos rectangulos y mismo hueco que HUD_CARD_4..6.
    ref = Image.open(ROOT / "assets/hud_atlas.png").convert("RGBA")
    text = (ROOT / "shared/hud_atlas.h").read_text()
    faces = [tuple(map(int, m)) for m in re.findall(r"\{0, (\d+), (\d+), (\d+), (\d+), 0, 0\}, // HUD_CARD_[456]", text)]
    image = [src.load(f"hud_mm_card_flip_{k:04d}")[0] for k in (4, 5, 6)]

    def seat(card, cell):
        a, b, c, d = cell.getchannel("A").point(lambda v: 255 if v > 90 else 0).getbbox()
        out = Image.new("RGBA", cell.size)
        out.paste(card, (a + (c - a - card.width) // 2, b + (d - b - card.height) // 2))
        return out
    cards, rects, u = Image.new("RGBA", (64, 32)), [], 0
    for im, (x, y, w, h) in zip(image, faces):
        cards.paste(seat(im, ref.crop((x, y, x + w, y + h))), (u, 0))
        rects.append((u, 0, w, h))
        u += w + 2
    cards.save(ROOT / "assets/hud_mm_cards.png", optimize=True)
    # HUD al 50 % de la PSP (hud_trial.h, pack_hud_trial.py): la misma hoja con las caras cambiadas.
    big = ROOT / "builds/psp-advanced/assets/hud50.rgba"
    if big.is_file():
        sheet = Image.frombytes("RGBA", (256, 128), big.read_bytes())
        for im, spot in zip(image, ((235, 96), (157, 97), (179, 97))):
            box = (*spot, spot[0] + 20, spot[1] + 30)
            sheet.paste(seat(im, sheet.crop(box)), spot)
        big.with_name("hud50_mm.rgba").write_bytes(sheet.tobytes())

    out = ["#pragma once", "// Generado por tools/pack_mugman.py", '#include "atlas_types.h"', "",
           "// En el orden de SFX_FX_SB_BODY_0001..0023, SFX_FX_WHET_0001..0008 y SFX_FX_WHET_SPARK_0001..0005.",
           "static const int MM_BODY = 0, MM_WHET = 23, MM_WHET_SPARK = 31;",
           f"static const SpriteFrame SUPER_FX_MM[{len(order)}] = {{"]
    out += [f"    {{ 0, {at[n]['ax']}, {at[n]['ay']}, {at[n]['w']}, {at[n]['h']}, {at[n]['ox']}, {at[n]['oy']} }}, // {n}" for n in order]
    out += ["};", "", "// hud_mm_cards.png, en el orden de HUD_CARD_4..6.", "static const SpriteFrame HUD_MM_FACES[3] = {"]
    out += [f"    {{ 0, {a}, {b}, {c}, {d}, 0, 0 }}," for a, b, c, d in rects] + ["};", ""]
    (ROOT / "shared/mugman_atlas.h").write_text("\n".join(out))
    print(len(order), "cuadros y", len(rects), "cartas")


if __name__ == "__main__":
    main()
