"""Anade a frogs_atlas.h clips que animan hijos de las ranas, sin tocar los cuadros ni los ids existentes:
los cuadros nuevos van al final de FROGS_FRAMES y a paginas nuevas, y los ids nuevos al final del enum.

- Death (Simple, OnBossDeath antes de Morph): anim_level_frogs_short_death / tall_death animan el hijo "Death"
  (el sprite de la raiz queda nulo). scene_level_frogs.unity lo pone en (-175, 190) con escala x -1 bajo
  Frog_Short y en (-300, 118) bajo Frog_Tall. Rellena FS_DEATH / FT_DEATH, que venian vacios.
- Viento del abanico: anim_level_frogs_tall_fan_start / fan_attack / fan_end animan el hijo "Wind" (-514, 331)
  de Frog_Tall (capa Effects). Ids nuevos FT_WIND_START / FT_WIND_LOOP / FT_WIND_END con el mismo largo que el
  clip de la rana; donde el hijo no tiene sprite va un cuadro vacio (1x1 transparente).
- Polvo de la maquina: anim_level_frogs_morphed_dust_a anima dos hijos de Dust_Effect, el de delante (orden 2000,
  ya en FM_DUST) y el de atras (orden -1000, detras de la maquina): id nuevo FM_DUST_BACK en frogs_morph_atlas.h.

Correr despues de pack_frogs_atlas.py (que reescribe los .h desde cero).

El desplazamiento del hijo (y su espejo) se hornea en el cuadro para dibujar desde la raiz de la rana.
Uso (VM):  python3 pack_frogs_extra.py   (rutas por defecto de la VM de Cowork; ASSETS/REPO para cambiarlas)
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import json
import unity_extract as ue
import pack_slime_atlas as ps
from atlas_packer import pack_items_multipage
from PIL import Image

ASSETS = os.environ.get("ASSETS", os.path.expanduser("~/mnt/cuphead-unity-pruebas/Assets"))
REPO = os.environ.get("REPO", os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GUIDS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "cache", "sprite_guid.json")
ue.SPRITE_DIR = os.path.join(ASSETS, "Sprite")
ue.TEX_DIR = os.path.join(ASSETS, "Texture2D")
# atlas: (cabecera, paginas, prefijo, cuenta de ids, tabla de anims, tabla de cuadros)
ATLASES = {
    "frogs": ("frogs_atlas.h", "FROGS_ATLAS_PAGES", "frogs_atlas", "FROGS_ANIM_COUNT", "FROGS_ANIMS", "FROGS_FRAMES"),
    "morph": ("frogs_morph_atlas.h", "FROGS_MORPH_ATLAS_PAGES", "frogs_morph_atlas", "FROGS_MORPH_ANIM_COUNT",
              "FROGS_MORPH_ANIMS", "FROGS_MORPH_FRAMES"),
}

# (atlas, id, clip, hijo, x, y, espejo, id nuevo)
CLIPS = [
    ("frogs", "FS_DEATH", "anim_level_frogs_short_death", "Death", -175.0, 190.0, True, False),
    ("frogs", "FT_DEATH", "anim_level_frogs_tall_death", "Death", -300.0, 118.0, False, False),
    ("frogs", "FT_WIND_START", "anim_level_frogs_tall_fan_start", "Wind", -514.0, 331.0, False, True),
    ("frogs", "FT_WIND_LOOP", "anim_level_frogs_tall_fan_attack", "Wind", -514.0, 331.0, False, True),
    ("frogs", "FT_WIND_END", "anim_level_frogs_tall_fan_end", "Wind", -514.0, 331.0, False, True),
    ("morph", "FM_DUST_BACK", "anim_level_frogs_morphed_dust_a", "slot_machine_dust_back_0001", 0.0, 0.0, False, True),
]


def sample(clip, child, names):
    txt = open(os.path.join(ASSETS, "AnimationClip", clip + ".anim"), errors="ignore").read()
    pptr = re.search(r"m_PPtrCurves:\n(.*?)\n  m_SampleRate", txt, re.S).group(1)
    keys = ps.parse_pptr_curves(pptr)[child]
    rate = float(re.search(r"m_SampleRate:\s*([\d.]+)", txt).group(1))
    stop = float(re.search(r"m_StopTime:\s*([\d.]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d+)", txt).group(1) == "1"
    out = []
    for k in range(max(1, int(round(stop * rate)))):
        fid, guid = ps.eval_pptr(keys, k / rate)
        out.append(names[guid] if fid else None)
    return out, rate, loop


def main():
    for atlas in ATLASES:
        pack_atlas(atlas, [c[1:] for c in CLIPS if c[0] == atlas])


def pack_atlas(atlas, clips):
    hname, pages_name, prefix, count_name, anims_name, frames_name = ATLASES[atlas]
    HEADER = os.path.join(REPO, "shared", hname)
    h = open(HEADER, encoding="utf-8").read()
    pages0 = int(re.search(r"const int " + pages_name + r" = (\d+);", h).group(1))
    nframes0 = int(re.search(r"static const SpriteFrame " + frames_name + r"\[(\d+)\]", h).group(1))
    todo = []
    for c in clips:
        if c[6]:
            if re.search(r"\b" + c[0] + r" = \d+,", h):
                continue
        elif not re.search(r"\{\s*\d+,\s*0,\s*[\d.]+f,\s*\w+\s*\}, // " + c[0] + r"\b", h):
            continue
        todo.append(c)
    if not todo:
        print(hname, "ya tiene todos los clips extra")
        return
    names, gm, cache = json.load(open(GUIDS)), ue.build_guid_map(), {}
    items, anims = [], []
    empty = {"name": "__" + prefix + "_empty", "img": Image.new("RGBA", (1, 1)), "w": 1, "h": 1, "ox": 0, "oy": 0}
    for aid, clip, child, cx, cy, mirror, new in todo:
        frames, rate, loop = sample(clip, child, names)
        first = len(items)
        for n in frames:
            if n is None:
                items.append(dict(empty))
                continue
            img, min_vx, max_vx, min_vy, max_vy = ue.load_sprite(n, gm, cache)
            ox = round(cx + min_vx)
            if mirror:  # escala x -1 del hijo: el sprite se refleja alrededor del pivote del hijo
                img = img.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
                ox = round(cx - max_vx)
            items.append({"name": n + ("_m" if mirror else ""), "img": img, "w": img.width, "h": img.height,
                          "ox": ox, "oy": -round(cy + max_vy)})
        anims.append((aid, nframes0 + first, len(frames), rate, loop, new))
        print(f"  {aid}: {len(frames)} cuadros @{rate:.0f} fps loop={loop}")
    pages = pack_items_multipage(items, 2048, 2)
    for i, page in enumerate(pages):
        bbox = page.getbbox() or (0, 0, 1, 1)
        page = page.crop((0, 0, max(4, min(2048, bbox[2] + 2)), max(4, min(2048, bbox[3] + 2))))
        path = os.path.join(REPO, "assets", f"{prefix}_{pages0 + i}.png")
        page.save(path, optimize=True)
        print("  pagina", path, page.size)
    h = h.replace(f"const int {pages_name} = {pages0};", f"const int {pages_name} = {pages0 + len(pages)};")
    count = int(re.search(count_name + r" = (\d+)", h).group(1))
    for aid, start, n, rate, loop, new in anims:
        row = f"{{ {start:3d}, {n:3d}, {rate:.1f}f, {'true ' if loop else 'false'} }}, // {aid}"
        if new:
            h = h.replace(f"    {count_name} = {count}", f"    {aid} = {count},\n    {count_name} = {count + 1}")
            i = h.index("};", h.index("static const SpriteAnimDef " + anims_name))
            h = h[:i] + "    " + row + "\n" + h[i:]
            count += 1
        else:
            h = re.sub(r"\{\s*\d+,\s*0,\s*[\d.]+f,\s*\w+\s*\}, // " + aid + r"\b", row, h)
    h = h.replace(f"static const SpriteFrame {frames_name}[{nframes0}]", f"static const SpriteFrame {frames_name}[{nframes0 + len(items)}]")
    rows = "".join(
        f"    {{ {pages0 + it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:3d}, {it['h']:3d}, {it['ox']:5d}, {it['oy']:5d} }}, // {it['name']}\n"
        for it in items)
    i = h.rindex("};")
    h = h[:i] + "    // pack_frogs_extra.py: " + ", ".join(a[0] for a in anims) + "\n" + rows + h[i:]
    open(HEADER, "w", encoding="utf-8").write(h)
    print("Actualizado", HEADER)


if __name__ == "__main__":
    main()
