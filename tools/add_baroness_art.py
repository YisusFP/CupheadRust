"""Agrega al atlas de la Baronesa los dibujos que le faltaban, sin volver a empaquetar los que ya tiene.

    CUPHEAD_UNITY=<export>/Assets  python tools/add_baroness_art.py

Mismo trato que add_isle1_art.py: los cuadros nuevos salen de los SpriteAtlas del juego, van al final de las tablas y en
una pagina nueva, asi que los indices que ya usa el codigo no se mueven. Es repetible. Si se corre otra vez
pack_baroness_atlas.py, hay que correr este despues.
"""
import re

from PIL import Image

from add_isle1_art import PAGE, ROOT, Art
from atlas_packer import pack_items_multipage

HEADER = ROOT / "shared/baroness_atlas.h"


def names(sprite, frames):
    return [f"{sprite}_{i:04d}" for i in frames]


# (clip, bundle, cuadros, bucle), todos a 24 por segundo y con los cuadros de su .anim
CLIPS = [
    # el waffle vencido: un segundo sacudiendose antes de estallar
    ("WafflePain", "baronesslevel", names("waffle_pain", (1, 1, 2, 3, 4, 5, 6, 7, 7, 8, 9, 10, 11, 12)), True),
    # Baroness_Waffle_Trail, detras de cada trozo
    ("WaffleTrail", "baronesslevel", names("waffle_trail", range(1, 16)), True),
    ("WaffleTrailDie", "baronesslevel", names("waffle_trail", (1, 4, 9)), True),
    # la otra muerte de cada gomita
    ("BeanDieB", "baronesslevel", names("jellybean_death_b", range(1, 5)), False),
    ("PinkBeanDieB", "baronesslevel", names("pink_jellybean_death_b", range(1, 5)), False),
    # Explosion_Small_Light: gomitas y bolas del racimo
    ("Poof", "explosion_small", names("xs_explosion_light", range(1, 15)), False),
]


def main():
    raw = HEADER.read_bytes().decode("utf-8")
    eol, text = "\r\n" if "\r\n" in raw else "\n", raw.replace("\r\n", "\n")
    if re.search(rf"\b{CLIPS[0][0]}\b", text):
        return print("baroness: ya tenia todo")
    art, items, rows, clips = {}, {}, [], []
    first = len(re.findall(r"^    \{ [-\d, ]+\}, // ", text[text.index("frames[]"):], re.M))
    for key, bundle, sprites, loop in CLIPS:
        art.setdefault(bundle, Art(bundle))
        clips.append((key, first + len(rows), len(sprites), loop))
        for sprite in sprites:
            if sprite not in items:
                img, x, y, _ = art[bundle].found[sprite]()
                x0, y0, x1, y1 = img.getbbox()
                img = img.crop((x0, y0, x1, y1))
                # el origen se trunca como en unity_extract, para que caigan igual que los demas cuadros
                items[sprite] = dict(name=sprite, img=img, w=img.width, h=img.height, ox=int(x) + x0, oy=int(y) + y0)
            rows.append(items[sprite])
    fresh = list(items.values())
    for side in (PAGE // 2, PAGE):
        pages = pack_items_multipage(fresh, side)
        if len(pages) == 1:
            break
    count = int(re.search(r"pages = (\d+);", text)[1])
    for i, page in enumerate(pages):
        page.save(ROOT / "assets" / f"baroness_atlas_{count + i}.png")
    text = text.replace(f"pages = {count};", f"pages = {count + len(pages)};", 1)
    text = re.sub(r"(enum Clip \{[^}]*?),? \};", lambda m: m[1] + ", " + ", ".join(c[0] for c in clips) + " };", text, count=1)
    anims = "".join(f"    {{{start}, {n}, 24.00000f, {str(loop).lower()}}}, // {key}\n" for key, start, n, loop in clips)
    frames = "".join(f"    {{ {count + r['page']}, {r['ax']}, {r['ay']}, {r['w']}, {r['h']}, {r['ox']}, {r['oy']} }}, "
                     f"// {r['name']}\n" for r in rows)
    for head, more in (("clips[]", anims), ("frames[]", frames)):
        at = text.index("\n};", text.index(head)) + 1
        text = text[:at] + more + text[at:]
    text = text.replace("// tools/pack_baroness_atlas.py\n", "// tools/pack_baroness_atlas.py y tools/add_baroness_art.py\n", 1)
    HEADER.write_bytes(text.replace("\n", eol).encode("utf-8"))
    print(f"baroness: {len(rows)} cuadros ({len(fresh)} dibujos) en {[p.size for p in pages]}")


if __name__ == "__main__":
    main()
