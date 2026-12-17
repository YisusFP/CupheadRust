"""Intro_Scared del jugador (anim_player_intro_scared.anim, la usa The Devil al empezar y al llegar a
Fase 2): saca player_ch_scared_0001..0011 de atlas_player (Cuphead_Data) y escribe
assets/player_scared_atlas.png + shared/player_scared_atlas.h.
Escala y ancla igual que cuphead_atlas.h: se mide con cuphead_idle_0001 (alli 104x167, pie abajo)."""
import os, sys
import UnityPy
from PIL import Image
sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage

REPO = sys.argv[1]
B = os.environ["HOME"] + "/mnt/Cuphead_Data/StreamingAssets/AssetBundles/atlas_player"
NAMES = [f"player_ch_scared_{i:04d}" for i in range(1, 12)]
env = UnityPy.load(B)
rd = {}
for o in env.objects:
    if o.type.name == "SpriteAtlas":
        for k, v in o.read().m_RenderDataMap:
            rd[(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1])] = v
spr = {}
for o in env.objects:
    if o.type.name == "Sprite":
        s = o.read()
        if s.m_Name in NAMES or s.m_Name == "cuphead_idle_0001":
            spr[s.m_Name] = s


def bounds(s):
    k = s.m_RenderDataKey
    v = rd[(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1])]
    W, H, ppu = s.m_Rect.width, s.m_Rect.height, s.m_PixelsToUnits
    minx = (v.textureRectOffset.x - s.m_Pivot.x * W) / ppu
    miny = (v.textureRectOffset.y - s.m_Pivot.y * H) / ppu
    maxy = (v.textureRectOffset.y + v.textureRect.height - s.m_Pivot.y * H) / ppu
    return minx, miny, maxy, ppu


_, foot, idle_top, _ = bounds(spr["cuphead_idle_0001"])
SCALE = 167.0 / (idle_top - foot)  # el atlas del jugador esta a esta escala respecto a las unidades del juego
items = []
for n in NAMES:
    s = spr[n]
    minx, _miny, maxy, ppu = bounds(s)
    img = s.image.convert("RGBA")
    f = SCALE / ppu
    img = img.resize((max(1, round(img.width * f)), max(1, round(img.height * f))), Image.LANCZOS)
    items.append({"name": n, "img": img, "w": img.width, "h": img.height,
                  "ox": round(minx * SCALE), "oy": -round((maxy - foot) * SCALE)})
pages = pack_items_multipage(items, 1024, 2)
assert len(pages) == 1
pg = pages[0]
pg = pg.crop((0, 0, max(i["ax"] + i["w"] for i in items) + 2, max(i["ay"] + i["h"] for i in items) + 2))
pg.save(os.path.join(REPO, "assets", "player_scared_atlas.png"))
# Clip a 24 fps (45 cuadros, 1.875 s): 1-8, (5-8) x7, 9-11 y vuelve por cuphead_idle 5,4,3,2,1,1
seq = list(range(0, 8)) + [4, 5, 6, 7] * 7 + [8, 9, 10] + [-5, -4, -3, -2, -1, -1]
assert len(seq) == 45
L = ["#pragma once", '#include "atlas_types.h"', '#include "cuphead_atlas.h"',
     "// Auto-generado por tools/extract_player_scared.py (Intro_Scared, atlas_player de Cuphead_Data)", "",
     "// La pagina va en el hueco extra de Assets::cuphead (solo se carga en The Devil).",
     "const int PLAYER_SCARED_PAGE = CUPHEAD_ATLAS_PAGES;", "const int ANIM_PLAYER_SCARED = ANIM_COUNT; // id fuera de CUPHEAD_ANIMS",
     "const float PLAYER_SCARED_FPS = 24.0f;", "",
     f"static const SpriteFrame PLAYER_SCARED_FRAMES[{len(items)}] = {{"]
for i in items:
    L.append(f"    {{ PLAYER_SCARED_PAGE, {i['ax']:4d}, {i['ay']:4d}, {i['w']:4d}, {i['h']:4d}, {i['ox']:5d}, {i['oy']:5d} }}, // {i['name']}")
L += ["};", "", "// >= 0: PLAYER_SCARED_FRAMES; < 0: cuphead_idle_000N (N = -valor) del atlas normal",
      "static const int8_t PLAYER_SCARED_SEQ[45] = {" + ", ".join(map(str, seq)) + "};", ""]
open(os.path.join(REPO, "shared", "player_scared_atlas.h"), "w").write("\n".join(L))
print("escala", round(SCALE, 4), "pagina", pg.size, [(i["w"], i["h"], i["ox"], i["oy"]) for i in items[:3]])
