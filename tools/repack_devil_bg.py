"""Quita del atlas del trono (devil_bg_atlas) las capas viejas del infierno (DEVIL_BG_P3_*), que ahora
viven a resolucion original en devil_bg2_atlas (tools/extract_devil_bg2.py), y reempaqueta lo demas en
paginas recortadas. Los pixeles salen de las paginas actuales: no se pierde nada."""
import os, re, sys
from PIL import Image
sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage

REPO = sys.argv[1]
H = os.path.join(REPO, "shared", "devil_bg_atlas.h")
src = open(H).read()
enum = re.findall(r"    (DEVIL_BG_\w+) = (\d+),", src)
rows = re.findall(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*([-\d.]+)f,\s*([-\d.]+)f,\s*([-\d.]+)f,\s*([-\d.]+)f\s*\}, // (\S+)", src)
assert len(enum) == len(rows), (len(enum), len(rows))
pages = [Image.open(os.path.join(REPO, "assets", f"devil_bg_atlas_{i}.png")).convert("RGBA")
         for i in range(int(re.search(r"DEVIL_BG_ATLAS_PAGES = (\d+)", src).group(1)))]
items = []
for (name, _), r in zip(enum, rows):
    if name.startswith("DEVIL_BG_P3_"):
        continue
    p, sx, sy, sw, sh = map(int, r[:5])
    items.append({"name": name, "img": pages[p].crop((sx, sy, sx + sw, sy + sh)), "w": sw, "h": sh,
                  "rest": r[5:9], "src": r[9]})
best = None
for size in (1024, 1536, 2048, 2560):
    if any(i["w"] + 4 > size or i["h"] + 4 > size for i in items):
        continue
    for i in items:
        i.pop("page", None)
    gp = pack_items_multipage(items, size, 2)
    for pi in range(len(gp)):
        its = [i for i in items if i["page"] == pi]
        gp[pi] = gp[pi].crop((0, 0, min(gp[pi].width, max(i["ax"] + i["w"] for i in its) + 2),
                              min(gp[pi].height, max(i["ay"] + i["h"] for i in its) + 2)))
    nb = sum(p.width * p.height for p in gp)
    if best is None or nb < best[0]:
        best = (nb, gp, {i["name"]: (i["page"], i["ax"], i["ay"]) for i in items})
nb, gp, place = best
for i in range(len(pages)):
    os.replace(os.path.join(REPO, "assets", f"devil_bg_atlas_{i}.png"),
               os.path.join(REPO, "assets", f"_old_devil_bg_atlas_{i}.png"))
for i, p in enumerate(gp):
    p.save(os.path.join(REPO, "assets", f"devil_bg_atlas_{i}.png"))
L = ["#pragma once", "#include <cstdint>",
     "// Auto-generado por pack_devil_all.py; sin capas del infierno (tools/repack_devil_bg.py, ver devil_bg2_atlas.h)", "",
     f"const int DEVIL_BG_ATLAS_PAGES = {len(gp)};", "",
     "struct DevilBgSprite {", "    uint8_t page;", "    int16_t sx, sy, sw, sh;", "    float dw, dh;", "    float ox, oy;", "};", "",
     "enum DevilBgSpriteId {"]
for n, i in enumerate(items):
    L.append(f"    {i['name']} = {n},")
L += [f"    DEVIL_BG_SPR_COUNT = {len(items)}", "};", "", "static const DevilBgSprite DEVIL_BG_SPRITES[DEVIL_BG_SPR_COUNT] = {"]
for i in items:
    p, ax, ay = place[i["name"]]
    dw, dh, ox, oy = i["rest"]
    L.append(f"    {{ {p}, {ax:4d}, {ay:4d}, {i['w']:4d}, {i['h']:4d}, {float(dw):8.2f}f, {float(dh):8.2f}f, {float(ox):9.2f}f, {float(oy):9.2f}f }}, // {i['src']}")
L += ["};", ""]
open(H, "w").write("\n".join(L))
print(f"{len(pages)} paginas -> {len(gp)}: {[p.size for p in gp]}  {nb*4/2**20:.1f} MB")
