"""Saca del juego instalado (Cuphead_Data, UnityPy) los fondos de The Devil que faltaban o estaban
reducidos: la cueva de la transicion de fase 1 a 2 y las capas del infierno de las fases 2-4, a su
resolucion original. Escribe assets/devil_bg2_atlas_N.png (luego png2qoi) y shared/devil_bg2_atlas.h.
Escalas = escala de mundo de cada objeto en level37 (Phase1Transition x1.2, Phase2Background x1.25)."""
import os, sys
import UnityPy
from PIL import Image
sys.path.insert(0, os.path.dirname(__file__))
from atlas_packer import pack_items_multipage

REPO = sys.argv[1]
B = os.environ["HOME"] + "/mnt/Cuphead_Data/StreamingAssets/AssetBundles/atlas_devillevelbg"
# (enum, sprite, escala x, escala y, grupo)  grupo 0 = fondo fases 2-4, 1 = transicion
SPRITES = [
    ("P2_FAR_BACK", "devil_ph2+3_bg_devil_ph2+3_bg_far_back", 1.25, 1.25, 0),
    ("P2_FANCY_GHOST", "_-REPLACE--devil_ph2+3_bg_fancy_ghost_merged_loop", 1.25, 1.25, 0),
    ("P2_SMALL_WHISPS", "devil_ph2+3_bg_small_whisps_merged_loop", 1.25, 1.25, 0),
    ("P2_BIG_WHISPS_2", "devil_ph2+3_bg_big_whisps_loop_2", 1.25, 1.25, 0),
    ("P2_SKELETONS", "_-REPLACE--devil_ph2+3_bg_skeletons_merged_loop", 1.25, 1.25, 0),
    ("P2_GHOSTS", "_-REPLACE--devil_ph2+3_bg_ghosts_merged_loop", 1.25, 1.25, 0),
    ("P2_BIG_WHISPS_1", "devil_ph2+3_bg_big_whisps_merged_loop_1", 1.25, 1.25, 0),
    ("P2_SMOKE", "devil_ph2+3_bg_smoke_loop----screen_mode", 1.25, 1.25, 0),
    ("P2_MIST_1", "devil_ph2+3_bg_mist_loop_1", 1.25, 1.25, 0),
    ("P2_MIST_2", "devil_ph2+3_bg_mist_loop_2", 1.25, 1.25, 0),
    ("TR_CAVES", "devil_bg_trans_caves", 1.2, 1.2, 1),
    ("TR_MONEY_1", "devil_bg_trans_money_pile_1", 1.2, 1.2, 1),
    ("TR_MONEY_2", "devil_bg_trans_money_pile_2", 1.2, 1.2, 1),
    ("TR_ROCK_1", "devil_bg_trans_rock_1", 1.2, 1.2, 1),
    ("TR_ROCK_2", "devil_bg_trans_rock_2", 1.2, 1.2, 1),
    ("TR_ROCK_SHELF", "devil_bg_trans_rock_shelf", 1.2, 1.2, 1),
    ("TR_BLACK_FADE", "devil_bg_trans_black_fade", 1.2, 1.2 * 1.24619, 1),
    ("TR_TOP_HIDER", "devil_bg_ph_1_top_hider", 1.0, 1.0, 1),
]
env = UnityPy.load(B)
atlas = [o.read() for o in env.objects if o.type.name == "SpriteAtlas"][0]
rd = {(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1]): v for k, v in atlas.m_RenderDataMap}
by_name = {}
for o in env.objects:
    if o.type.name == "Sprite":
        s = o.read()
        by_name[s.m_Name] = s
groups = {0: [], 1: []}
info = {}
for enum, name, sx, sy, g in SPRITES:
    s = by_name[name]
    k = s.m_RenderDataKey
    v = rd[(k[0].data_0_, k[0].data_1_, k[0].data_2_, k[0].data_3_, k[1])]
    img = s.image.convert("RGBA")
    W, H = s.m_Rect.width, s.m_Rect.height
    ppu = s.m_PixelsToUnits  # algunos sprites estan reducidos en el atlas del juego: unidades = px / ppu
    sx, sy = sx / ppu, sy / ppu
    minx = (v.textureRectOffset.x - s.m_Pivot.x * W) * sx
    maxy = (v.textureRectOffset.y + v.textureRect.height - s.m_Pivot.y * H) * sy
    it = {"name": enum, "img": img, "w": img.width, "h": img.height}
    info[enum] = (it, img.width * sx, img.height * sy, minx, -maxy, H * sy)
    groups[g].append(it)
    print(f"{enum:16s} {img.width}x{img.height} -> {img.width*sx:.0f}x{img.height*sy:.0f}")
pages, first, count = [], [], []
for g in (0, 1):
    best = None
    for size in (2048, 2560, 3072, 3584, 4096):
        if any(i["w"] + 4 > size or i["h"] + 4 > size for i in groups[g]):
            continue
        for i in groups[g]:
            i.pop("page", None)
        gp = pack_items_multipage(groups[g], size, 2)
        # recorta cada pagina a lo usado (texturas no potencia de 2: SDL2 las acepta) -> menos VRAM
        for pi in range(len(gp)):
            its = [i for i in groups[g] if i["page"] == pi]
            mw = min(gp[pi].width, max(i["ax"] + i["w"] for i in its) + 2)
            mh = min(gp[pi].height, max(i["ay"] + i["h"] for i in its) + 2)
            gp[pi] = gp[pi].crop((0, 0, mw, mh))
        nb = sum(p.width * p.height for p in gp)
        if best is None or nb < best[0]:
            best = (nb, gp, {i["name"]: (i["page"], i["ax"], i["ay"]) for i in groups[g]})
    nb, gp, place = best
    for i in groups[g]:
        p, ax, ay = place[i["name"]]
        i["page"], i["ax"], i["ay"] = p + len(pages), ax, ay
    first.append(len(pages)); count.append(len(gp))
    pages += gp
    print(f"grupo {g}: {len(gp)} paginas {nb*4/2**20:.0f} MB")
for i, p in enumerate(pages):
    p.save(os.path.join(REPO, "assets", f"devil_bg2_atlas_{i}.png"))
L = ["#pragma once", '#include "devil_bg_atlas.h"',
     "// Auto-generado por tools/extract_devil_bg2.py (sprites originales de Cuphead_Data, resolucion completa)",
     "// Grupo 0: fondo del infierno (fases 2-4). Grupo 1: cueva de la transicion de fase 1 a 2.", "",
     f"const int DEVIL_BG2_ATLAS_PAGES = {len(pages)};",
     f"const int DEVIL_BG2_GROUP_FIRST[2] = {{{first[0]}, {first[1]}}};",
     f"const int DEVIL_BG2_GROUP_COUNT[2] = {{{count[0]}, {count[1]}}};", "", "enum DevilBg2SpriteId {"]
for n, (enum, *_r) in enumerate(SPRITES):
    L.append(f"    DEVIL_BG2_{enum} = {n},")
L += [f"    DEVIL_BG2_SPR_COUNT = {len(SPRITES)}", "};", "",
      "// alto completo del rectangulo del sprite (para los bucles de ScrollingSprite)",
      "static const float DEVIL_BG2_RECT_H[DEVIL_BG2_SPR_COUNT] = {" + ", ".join(f"{info[e][5]:.2f}f" for e, *_ in SPRITES) + "};", "",
      "static const DevilBgSprite DEVIL_BG2_SPRITES[DEVIL_BG2_SPR_COUNT] = {"]
for enum, *_r in SPRITES:
    it, dw, dh, ox, oy, _h = info[enum]
    L.append(f"    {{ {it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:4d}, {it['h']:4d}, {dw:8.2f}f, {dh:8.2f}f, {ox:8.2f}f, {oy:8.2f}f }}, // {enum}")
L += ["};", ""]
open(os.path.join(REPO, "shared", "devil_bg2_atlas.h"), "w").write("\n".join(L))
print("listo")
