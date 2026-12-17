"""Atlas complementario de Hilda Berg: sprites que el atlas principal (pack_blimp_atlas.py, 36 paginas) no trae.

- BEB: canonero B (animator_level_flying_blimp_enemyb: sprites a_blimp_enemy_* y su explosion enemy_explode_2).
- BX_*: peashot encogido del avion (animator_player_plane_weapon_peashot_shrunk: weaponPshotA/B y sus muertes)
  y los retratos de la tarjeta de derrota (death_card_mugshot_blimp / blimp1 / moon).

Se empaqueta aparte para no regenerar las 36 paginas. Reusa las funciones de pack_blimp_atlas.py y la cache de
sprites recortados (tools/cache/blimp_sprites). El mapa guid -> textura de tools/cache/texture_guid.json se
reubica en ASSETS/Texture2D por nombre de archivo, asi que no se vuelve a indexar el disco.

Uso: ASSETS=<.../Assets> REPO=<repo> python3 pack_blimp_extra_atlas.py
Genera assets/blimp_extra_atlas_N.png y shared/blimp_extra_atlas.h.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pack_blimp_atlas as pba
from atlas_packer import pack_items_multipage

GROUPS = [("BEB", "levels/blimp/anim_enemyb_gen.rs", 1)]
EXTRA = [
    ("BX_SHRUNK_A", "anim_player_plane_weapon_peashot_shrunk_a"),
    ("BX_SHRUNK_B", "anim_player_plane_weapon_peashot_shrunk_b"),
    ("BX_SHRUNK_DEATH_A", "anim_player_plane_weapon_peashot_shrunk_death_a"),
    ("BX_SHRUNK_DEATH_B", "anim_player_plane_weapon_peashot_shrunk_death_b"),
    # FlyingBlimpLevel._bossPortraitMain / Magical / Moon (tarjeta de derrota, LevelGameOverGUI)
    ("BX_MUG_MAIN", "@death_card_mugshot_blimp"),
    ("BX_MUG_MAGICAL", "@death_card_mugshot_blimp1"),
    ("BX_MUG_MOON", "@death_card_mugshot_moon"),
]
HEADER = os.path.join(pba.REPO, "shared", "blimp_extra_atlas.h")

# Sprites de hijos que el clip anima ademas de la raiz (m_PPtrCurves con `path`). El atlas principal solo
# toma la primera curva de cada clip. Una animacion por estado de la capa (vacia si el clip no anima ese hijo);
# el render la dibuja con el mismo tiempo que la capa: (prefijo C++, tabla, capa, path del hijo).
CHILD_TRACKS = [
    ("BXC_GEMTOP", "levels/blimp/anim_lady_gen.rs", 0, "GeminiTop"),
    ("BXC_SAGARROW", "levels/blimp/anim_lady_gen.rs", 0, "SagArrow"),
    ("BXC_SAGTOP", "levels/blimp/anim_lady_gen.rs", 2, "SagCloudTop"),
    ("BXC_BOTTOM", "levels/blimp/anim_moon_gen.rs", 0, "BottomLayer"),
    ("BXC_SPARK_A", "levels/blimp/anim_enemy_gen.rs", 0, "spark"),
    ("BXC_SPARK_B", "levels/blimp/anim_enemyb_gen.rs", 0, "spark"),
    # Capa sincronizada "Bomb" de animator_player_plane (el export perdio sus m_Motions): durante la cuenta del
    # Super el avion usa anim_player_plane_bomb_* (sprites ch_shmup_super_*) en vez de anim_player_plane_*.
    ("BXC_BOMB", "plane/anim_plane_gen.rs", 0, "Cuphead", ("anim_player_plane_", "anim_player_plane_bomb_")),
]
# Hijos de Plane_Super_Bomb (animator_super_bomb): (nombre C++, clip, path).
EXTRA_PATHS = [
    ("BX_SUPER_INTRO", "anim_super_bomb_start", "Cuphead"),
    ("BX_SUPER_EXPLODE", "anim_super_bomb_explode", "Explosion"),
    ("BX_SUPER_BOOM", "anim_super_bomb_explode", "Boom"),
    # Plane_Weapon_Peashot_Ex (animator_player_plane_weapon_peashot_ex): capa base Intro -> Loop (hijo Cuphead)
    # y capa Fire Intro -> Loop (hijo Fire).
    ("BX_EX_INTRO", "anim_player_plane_weapon_peashot_ex_intro", "Cuphead"),
    ("BX_EX_LOOP", "anim_player_plane_weapon_peashot_ex_loop", "Cuphead"),
    ("BX_EX_FIRE_INTRO", "anim_player_plane_weapon_peashot_ex_fire_intro", "Fire"),
    ("BX_EX_FIRE_LOOP", "anim_player_plane_weapon_peashot_ex_fire_loop", "Fire"),
    ("BX_EX_SPARK", "anim_player_plane_weapon_peashot_ex_spark", ""),
]


def sample_clip_path(clip_name, guid_map, path):
    """Como pack_slime_atlas.sample_clip pero de la curva de sprite del hijo `path`."""
    import re

    txt = open(os.path.join(pba.ps.CLIP_DIR, clip_name + ".anim"), encoding="utf-8", errors="ignore").read()
    pptr = re.search(r"m_PPtrCurves:\n(.*?)\n  m_SampleRate", txt, re.S).group(1)
    curves = re.split(r"\n  - curve:", "\n" + pptr)
    keys = None
    for c in curves:
        m = re.search(r"\n    path: (.*)", c)
        if m and m.group(1).strip() == path and "attribute: m_Sprite" in c:
            keys = [(float(a), int(b), g) for a, b, g in re.findall(
                r"time:\s*([-\d.eE]+)\n\s*value:\s*\{fileID:\s*(-?\d+)(?:, guid:\s*([0-9a-fA-F]+))?", c)]
    if keys is None:
        return [], 24.0, False
    sample = float(re.search(r"m_SampleRate:\s*([\d.]+)", txt).group(1))
    stop = float(re.search(r"m_StopTime:\s*([\d.]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d+)", txt).group(1) == "1"
    keys.sort(key=lambda k: k[0])
    frames = []
    for k in range(max(1, int(round(stop * sample)))):
        t = k / sample
        cur = None
        for kt, fid, g in keys:
            if kt <= t + 1e-6:
                cur = g if fid != 0 else None
        frames.append(guid_map.get(cur, "<missing>") if cur else None)
    return frames, sample, loop


def child_anims(repo):
    """(nombre C++, clip, path) por estado de cada CHILD_TRACKS y la base de cada prefijo."""
    import re

    out, bases = [], {}
    for spec in CHILD_TRACKS:
        name, rel, layer, path = spec[:4]
        sub = spec[4] if len(spec) > 4 else None
        t = open(os.path.join(repo, "core", "src", rel), encoding="utf-8").read()
        starts = [m.start() for m in re.finditer(r"pub static TABLE\w*: AnimTable", t)]
        seg = t[starts[layer]: starts[layer + 1] if layer + 1 < len(starts) else len(t)]
        bases[name] = len(out)
        for i, m in enumerate(re.finditer(r"^\s+// (.+) \((\S+)\)\s*$", seg, re.M)):
            clip = None if m.group(2) == "None" else m.group(2)
            if clip and sub:
                alt = clip.replace(sub[0], sub[1], 1) if clip.startswith(sub[0]) else None
                clip = alt if alt and os.path.exists(os.path.join(pba.ps.CLIP_DIR, alt + ".anim")) else None
            out.append((f"{name}_{i}", clip, path))
    return out, bases


def texture_map():
    m = json.load(open(os.path.join(pba.TOOLS, "cache", "texture_guid.json")))
    tex = os.path.join(pba.ASSETS, "Texture2D")
    return {g: os.path.join(tex, os.path.basename(p.replace("\\", "/"))) for g, p in m.items()}


def rect_sprite(name, tex_map):
    """Sprite suelto recortado por su m_RD.textureRect (los retratos usan una malla que el extractor comun no
    lee bien: salian de 2x2). ox/oy = esquina sup-izq respecto al pivote, como en pack_blimp_atlas."""
    import re
    from PIL import Image

    txt = open(os.path.join(pba.ASSETS, "Sprite", name + ".asset"), encoding="utf-8", errors="ignore").read()
    num = r"(-?[\d.eE+-]+)"
    w, h, px, py = pba.sprite_rect_pivot(name)
    guid = re.search(r"m_RD:.*?texture: \{fileID: \d+, guid: (\w+)", txt, re.S).group(1)
    tr = re.search(r"textureRect:.*?x: " + num + r".*?y: " + num + r".*?width: " + num + r".*?height: " + num, txt, re.S)
    off = re.search(r"textureRectOffset: \{x: " + num + r", y: " + num, txt)
    x, y, tw, th = (float(v) for v in tr.groups())
    ox_, oy_ = float(off.group(1)), float(off.group(2))
    im = Image.open(tex_map[guid]).convert("RGBA")
    top = im.height - round(y) - round(th)
    img = im.crop((round(x), top, round(x) + round(tw), top + round(th)))
    ox = round(ox_ - px * w)
    oy = round((h - (oy_ + th)) - (1.0 - py) * h)
    return {"name": name, "img": img, "w": img.width, "h": img.height, "ox": ox, "oy": oy}


def main():
    names = json.load(open(os.path.join(pba.TOOLS, "cache", "sprite_guid.json")))
    tex_map = texture_map()
    pba.GROUPS = GROUPS
    anim_list, bases = pba.parse_groups(pba.REPO)
    anim_list += [(n, c, "BX") for n, c in EXTRA]
    anim_list += [(n, (c, p), "BXC") for n, c, p in EXTRA_PATHS]
    kids, kid_bases = child_anims(pba.REPO)
    anim_list += [(n, (c, p), "BXC") for n, c, p in kids]
    cache, uniq, uniq_idx, frames_of, anims = {}, [], {}, [], []
    for cpp, clip, prefix in anim_list:
        if isinstance(clip, tuple):
            # hijo: un hueco (sprite null) se guarda como cuadro vacio
            c, path = clip
            sprites, fps, loop = sample_clip_path(c, names, path) if c else ([], 24.0, False)
            first = len(frames_of)
            if any(sprites):
                for sn in sprites:
                    if sn is None or not pba.has_sprite(sn):
                        frames_of.append(-1)
                        continue
                    it, used = pba.add_fitted(cache, tex_map, sn, 1.0)
                    key = (sn, round(used, 4))
                    if key not in uniq_idx:
                        uniq_idx[key] = len(uniq)
                        uniq.append(it)
                    frames_of.append(uniq_idx[key])
                print(" ", cpp, c, path, len(frames_of) - first, "cuadros", flush=True)
            anims.append((cpp, first, len(frames_of) - first, fps, loop))
            continue
        if clip is None:
            anims.append((cpp, len(frames_of), 0, 24.0, False))
            continue
        try:
            if clip.startswith("@"):
                sprites, fps, loop = [clip[1:]], 12.0, False
            else:
                sprites, fps, loop = pba.ps.sample_clip(clip, names)
        except Exception as ex:
            print("  sin sprites:", cpp, clip, ex)
            anims.append((cpp, len(frames_of), 0, 24.0, False))
            continue
        first = len(frames_of)
        for sn in sprites:
            if not pba.has_sprite(sn):
                print("  sprite inexistente:", sn, "en", cpp)
                continue
            if clip.startswith("@"):
                it, used = rect_sprite(sn, tex_map), 1.0
            else:
                it, used = pba.add_fitted(cache, tex_map, sn, 1.0)
            key = (sn, round(used, 4))
            if key not in uniq_idx:
                uniq_idx[key] = len(uniq)
                uniq.append(it)
            frames_of.append(uniq_idx[key])
        anims.append((cpp, first, len(frames_of) - first, fps, loop))
        print(" ", cpp, clip, len(frames_of) - first, "cuadros", flush=True)
    # Paginas de 2048: los hijos (GeminiTop, BottomLayer...) miden ~350x400 y en 1024 salian 17 paginas.
    pages = pack_items_multipage(uniq, 2048, pba.PADDING)
    for i, page in enumerate(pages):
        p = os.path.join(pba.OUT, f"blimp_extra_atlas_{i}.png")
        page.save(p)
        print("Saved", p, page.size)
    # Cuadro vacio (sprite null en el clip): w = h = 0, el render no dibuja nada.
    blank = {"name": "null", "img": None, "w": 0, "h": 0, "ox": 0, "oy": 0, "page": 0, "ax": 0, "ay": 0}
    items = [dict(uniq[u]) if u >= 0 else dict(blank) for u in frames_of]
    pba.ps.emit_header(
        HEADER, pages, items, anims, "BlimpExtraAnim", "BLIMP_EXTRA_ANIM_COUNT", "BLIMP_EXTRA_ANIMS",
        "BLIMP_EXTRA_FRAMES", "BLIMP_EXTRA_ATLAS_PAGES",
    )
    with open(HEADER, "a", encoding="utf-8") as h:
        h.write("\n// Generado por tools/pack_blimp_extra_atlas.py; base del grupo del canonero B (indice de estado del core)\n")
        h.write(f"const int BLX_BASE_BEB = {bases[('BEB', '')]};\n")
        h.write("// sprites de hijos animados por el mismo clip (CHILD_TRACKS): base + estado de la capa\n")
        n0 = len(anims) - len(kids)  # los EXTRA_PATHS van antes, con nombre propio en el enum
        for name, b in kid_bases.items():
            h.write(f"const int {name.replace('BXC_', 'BLX_BASE_C_')} = {n0 + b};\n")


if __name__ == "__main__":
    main()
