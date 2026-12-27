"""Pose de espera entre tiro y tiro (anim_player_*_hold.anim), que cuphead_atlas no trae.

El Animator de Cuphead tiene dos clips por postura: *_fire (3 cuadros, 0.125 s) salta con cada tiro (OnFire) y *_hold
(3 cuadros en bucle) dura hasta el siguiente. Aqui van los seis *_hold de Cuphead y de Mugman.

Escribe assets/player_hold_ch.png, assets/player_hold_mm.png y shared/player_hold_atlas.h.

Uso: python tools/pack_player_hold.py   (UNITY_ASSETS para otra carpeta Assets de Unity)
"""
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import unity_extract as unity
from PIL import Image

if "UNITY_ASSETS" in os.environ:
    unity.UNITY_ASSETS = os.environ["UNITY_ASSETS"]
    unity.SPRITE_DIR = os.path.join(unity.UNITY_ASSETS, "Sprite")
    unity.TEX_DIR = os.path.join(unity.UNITY_ASSETS, "Texture2D")

WIDTH, HEIGHT = 1360, 680  # 512x256 en la PSP: un punto de textura por pixel
ROWS = 144  # De esas 256 filas, las que se usan: la PSP solo guarda esas (platforms/psp/player_hold.h)
# En el orden de ANIM_HOLD_* (y de HOLD en core/src/player/anim.rs)
CLIPS = [("STRAIGHT", "shoot_forward"), ("UP", "shoot_up"), ("DIAG_UP", "shoot_diagonal_up"),
         ("DOWN", "shoot_down"), ("DIAG_DOWN", "shoot_diagonal_down"), ("DUCK", "duck_shooting")]


def clip_names(clip, hero, names):
    text = (Path(unity.UNITY_ASSETS) / f"AnimationClip/anim_player_{clip}_hold.anim").read_text(encoding="utf8")
    seen = []
    for guid in re.findall(r"time: \S+\s+value: \{fileID: 21300000, guid: (\w+)", text):
        name = names[guid]
        if name.startswith(hero) and name not in seen:
            seen.append(name)
    assert len(seen) == 3, (clip, hero, seen)
    return seen


def shelves(items):
    """En estantes, para que la hoja quede ancha y baja."""
    x = y = 2
    row = 0
    for i in sorted(items, key=lambda i: -i["h"]):
        if x + i["w"] + 2 > WIDTH:
            x, y, row = 2, y + row + 3, 0
        i["ax"], i["ay"] = x, y
        x, row = x + i["w"] + 3, max(row, i["h"])
    assert y + row <= ROWS * HEIGHT / 256 - 2, y + row
    page = Image.new("RGBA", (WIDTH, HEIGHT))
    for i in items:
        page.paste(i["img"], (i["ax"], i["ay"]))
    return page


def main():
    names = {}
    for meta in Path(unity.SPRITE_DIR).glob("*_boil_*.asset.meta"):
        names[re.search(r"guid: (\w+)", meta.read_text())[1]] = meta.name[:-len(".asset.meta")]
    guid_map, cache = unity.build_guid_map(), {}
    foot = unity.load_sprite("cuphead_idle_0001", guid_map, cache)[3]
    out = ["#pragma once", '#include "cuphead_atlas.h"',
           "// Auto-generado por tools/pack_player_hold.py: la pose entre tiro y tiro (anim_player_*_hold.anim).", "",
           "// Ids fuera de CUPHEAD_ANIMS (ANIM_COUNT es ANIM_PLAYER_SCARED). Mismos valores en core/src/player/anim.rs."]
    out += [f"const int ANIM_HOLD_{name} = {45 + i};" for i, (name, _) in enumerate(CLIPS)]
    out += ["const int ANIM_HOLD_FIRST = ANIM_HOLD_STRAIGHT, ANIM_HOLD_LAST = ANIM_HOLD_DUCK;",
            f"const int PLAYER_HOLD_W = {WIDTH}, PLAYER_HOLD_H = {HEIGHT}, PLAYER_HOLD_ROWS = {ROWS};", "",
            "// [Cuphead, Mugman][clip * 3 + cuadro]. Bucle a 24 cuadros por segundo.",
            "static const SpriteFrame PLAYER_HOLD_FRAMES[2][18] = {"]
    for hero, tag in (("cuphead", "ch"), ("mugman", "mm")):
        items = []
        for _, clip in CLIPS:
            for name in clip_names(clip, hero, names):
                img, x0, _, _, y1 = unity.load_sprite(name, guid_map, cache)
                items.append({"name": name, "img": img, "w": img.width, "h": img.height,
                              "ox": round(x0), "oy": -round(y1 - foot)})
        shelves(items).save(ROOT / f"assets/player_hold_{tag}.png")
        out.append("    {")
        out += [f"        {{ 0, {i['ax']:4d}, {i['ay']:3d}, {i['w']:3d}, {i['h']:3d}, {i['ox']:4d}, {i['oy']:4d} }}, // {i['name']}"
                for i in items]
        out.append("    },")
    out += ["};", ""]
    (ROOT / "shared/player_hold_atlas.h").write_text("\n".join(out), encoding="utf8", newline="\n")


if __name__ == "__main__":
    main()
