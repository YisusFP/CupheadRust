"""Empaqueta los sprites de Hilda Berg (scene_level_flying_blimp) y del avion a un atlas SDL.

Las animaciones salen de las tablas generadas por gen_animator.py (comentarios `// Estado (clip)`), asi que
el indice de estado del core es directamente el indice de la animacion dentro de su grupo (BL, BM, ...).

Uso: python3 pack_blimp_atlas.py   (ASSETS=<.../ExportedProject/Assets> REPO=<repo> para otras rutas)

Los sprites recortados se guardan en tools/cache/blimp_sprites, asi que repetir el empaquetado es
rapido. Con TIME_BUDGET=<segundos> corta al pasar ese tiempo y se vuelve a correr hasta terminar.
El indice guid -> nombre de sprite sale de tools/cache/sprite_guid.json (build_sprite_index.py).
"""
import json
import os
import re
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault("SPRITE_EXPORT", "")
import pack_slime_atlas as ps
import unity_extract
from atlas_packer import pack_items_multipage

ASSETS = os.environ.get("ASSETS", r"C:\Users\alons\Downloads\cuphead-unity-recuperado\ExportedProject\Assets")
from pathlib import Path
REPO = os.environ.get("REPO", str(Path(__file__).resolve().parents[0]))
OUT = os.path.join(REPO, "assets")
HEADER = os.path.join(REPO, "shared", "blimp_atlas.h")
TOOLS = os.path.dirname(os.path.abspath(__file__))
SPRITE_CACHE = os.path.join(TOOLS, "cache", "blimp_sprites")
TIME_BUDGET = float(os.environ.get("TIME_BUDGET", "0"))
T0 = time.time()

# Los modulos compartidos traen rutas fijas: se apuntan al export elegido.
ps.CLIP_DIR = os.path.join(ASSETS, "AnimationClip")
unity_extract.SPRITE_DIR = os.path.join(ASSETS, "Sprite")
unity_extract.TEX_DIR = os.path.join(ASSETS, "Texture2D")
ATLAS = 2048
PADDING = 2

# (prefijo C++, archivo generado, numero de capas)
GROUPS = [
    ("BL", "levels/blimp/anim_lady_gen.rs", 4),
    ("BC", "levels/blimp/anim_const_gen.rs", 1),
    ("BM", "levels/blimp/anim_moon_gen.rs", 2),
    ("BE", "levels/blimp/anim_enemy_gen.rs", 1),
    ("BB", "levels/blimp/anim_bullet_gen.rs", 1),
    ("BP", "levels/blimp/anim_pbullet_gen.rs", 1),
    ("BS", "levels/blimp/anim_shoot_gen.rs", 1),
    ("BT", "levels/blimp/anim_tornado_gen.rs", 1),
    ("BGS", "levels/blimp/anim_star_gen.rs", 1),
    ("BAR", "levels/blimp/anim_arrow_gen.rs", 1),
    ("BG", "levels/blimp/anim_gemini_gen.rs", 2),
    ("BGJ", "levels/blimp/anim_gemini_shot_gen.rs", 1),
    ("BUA", "levels/blimp/anim_ufo_a_gen.rs", 2),
    ("BUB", "levels/blimp/anim_ufo_b_gen.rs", 2),
    ("BSA", "levels/blimp/anim_star_a_gen.rs", 1),
    ("BSB", "levels/blimp/anim_star_b_gen.rs", 1),
    ("BSC", "levels/blimp/anim_star_c_gen.rs", 1),
    ("BDX", "levels/blimp/anim_dashexp_gen.rs", 1),
    ("BSX", "levels/blimp/anim_smallfx_gen.rs", 1),
    ("BFX", "levels/blimp/anim_starfx_gen.rs", 1),
    ("BEX", "levels/blimp/anim_enemyfx_gen.rs", 1),
    ("BTR", "levels/blimp/anim_trail_gen.rs", 1),
    ("PL", "plane/anim_plane_gen.rs", 4),
    ("PD", "plane/anim_plane_death_gen.rs", 1),
    ("PW", "plane/anim_pshot_gen.rs", 1),
]

# Clips del DLC (intros de Ms. Chalice) que no se usan: quedan con 0 fotogramas.
SKIP_CLIPS = ("chalice", "no_cookie")

# Capa "Shrunk" del animator del avion: es una capa sincronizada y AssetRipper no conserva sus
# m_Motions, asi que cada estado de PL usa anim_player_plane_shrunk_<lo mismo> si existe.
SHRUNK_FROM = ("PL", "anim_player_plane_", "anim_player_plane_shrunk_")

# clips sueltos que no tienen controller generado
EXTRA = [
    ("BSZ_SMALL_CLOUD", "anim_level_flying_blimp_small_cloud"),
    ("BSZ_STAR_PINK", "anim_level_flying_blimp_star_pink"),
    ("BSZ_STAR_PINK_FX", "anim_level_flying_blimp_star_pink_fx"),
    ("BSZ_PEASHOT", "anim_player_plane_weapon_peashot_basic_a"),
    ("BSZ_MUZZLE", "anim_player_plane_weapon_peashot_basic_muzzle_a"),
    ("BSZ_PLANE_SHRINK_A", "anim_player_plane_shrink_effect_a"),
]

# Fondo: sprites estaticos de la escena (se dibujan a 12 fps, un fotograma)
BG_SPRITES = [
    "blimp_sky", "blimp_sky_night",
    "blimp_clouds_0001", "blimp_clouds_0002", "blimp_clouds_0003", "blimp_clouds_0004", "blimp_clouds_0005",
    "blimp_clouds_night_0001", "blimp_clouds_night_0002", "blimp_clouds_night_0003", "blimp_clouds_night_0004",
    "blimp_mist_0001", "blimp_mist_0002", "blimp_mist_0003",
    "blimp_mist_night_0001", "blimp_mist_night_0002", "blimp_mist_night_0003",
    "blimp_dark_hills", "blimp_dark_hills_night", "blimp_light_hills", "blimp_light_hills_night",
    "blimp_stars_night_0001", "blimp_stars_night_0002", "blimp_stars_night_0003",
    "blimp_twinkle_night_0001", "blimp_twinkle_night_0002", "blimp_twinkle_night_0003",
]
# Primer plano que pasa por abajo (FlyingBlimpLevelFadeForeground/Groups): bosques, suelo y objetos,
# cada uno con su version de noche.
_FG = (
    [f"blimp_medium_forest_{i:04d}" for i in range(1, 5)]
    + [f"blimp_small_forest_A_{s}" for s in ("0000", "0001", "0002", "0002b", "0003", "0004")]
    + [f"blimp_large_forest_{s}" for s in ("0000", "0001", "0002", "0002b", "0003", "0003b", "0004")]
    + [f"blimp_small_forest_B_{i:04d}" for i in range(1, 5)]
    + ["blimp_main_ground_0001", "blimp_main_ground_0002"]
)
for _n in _FG:
    _m = re.match(r"(blimp_\w+?)_(\d{4}b?)$", _n)
    BG_SPRITES += [_n, f"{_m.group(1)}_night_{_m.group(2)}"]
for _n in ("bunny", "instrument", "mirror", "reciever", "sock", "tower"):
    BG_SPRITES += [f"blimp_foreground_{_n}", f"blimp_foreground_{_n}_night"]
BG_SPRITES[BG_SPRITES.index("blimp_foreground_bunny_night")] = "blimp_foreground_bunny_ears_night"

# Los FX enormes del dash se empaquetan a media resolucion.
SCALE = {"BDX": 0.5, "BSX": 0.5, "BEX": 0.5, "BFX": 0.75}


def parse_groups(repo):
    out, bases = [], {}
    for prefix, rel, layers in GROUPS:
        path = os.path.join(repo, "core", "src", rel)
        t = open(path, encoding="utf-8").read()
        starts = [m.start() for m in re.finditer(r"pub static TABLE\w*: AnimTable", t)]
        for li in range(min(layers, len(starts))):
            s = starts[li]
            e = starts[li + 1] if li + 1 < len(starts) else len(t)
            seg = t[s:e]
            sfx = "" if li == 0 else f"_L{li}"
            idx = 0
            for m in re.finditer(r"^\s+// (.+) \((\S+)\)\s*$", seg, re.M):
                clip = None if m.group(2) == "None" else m.group(2)
                name = re.sub(r"[^A-Z0-9]", "", m.group(1).upper())
                out.append((f"{prefix}{sfx}_{idx}_{name}", clip, prefix))
                idx += 1
            bases[(prefix, sfx)] = len(out) - idx
    return out, bases


def shrunk_group(out, bases):
    pre, src, dst = SHRUNK_FROM
    base = bases[(pre, "")]
    count = bases.get((pre, "_L1"), len(out)) - base
    first = len(out)
    for i in range(count):
        cpp, clip, _ = out[base + i]
        name = cpp.split("_", 2)[2]
        alt = clip.replace(src, dst, 1) if clip and clip.startswith(src) else None
        if alt and not os.path.exists(os.path.join(ps.CLIP_DIR, alt + ".anim")):
            alt = None
        out.append((f"PLS_{i}_{name}", alt, "PLS"))
    bases[("PLS", "")] = first


def load_texture_map():
    """guid de Texture2D -> png, guardado en cache (leer 2k .meta cada vez es lento)."""
    path = os.path.join(TOOLS, "cache", "texture_guid.json")
    if os.path.exists(path):
        m = json.load(open(path))
        if m and os.path.exists(next(iter(m.values()))):
            return m
    m = unity_extract.build_guid_map()
    os.makedirs(os.path.dirname(path), exist_ok=True)
    json.dump(m, open(path, "w"))
    return m


def has_sprite(name):
    return os.path.exists(os.path.join(ASSETS, "Sprite", name + ".asset"))


class OutOfTime(Exception):
    pass


class MissingSprite(Exception):
    pass


def add_fitted(cache, tex_map, name, scale):
    """Extrae el sprite (o lo lee de la cache de disco); si no cabe en una pagina, lo reduce."""
    from PIL import Image

    key = f"{name}@{scale:.4f}"
    png = os.path.join(SPRITE_CACHE, key + ".png")
    meta = png[:-4] + ".json"
    if os.path.exists(png) and os.path.exists(meta):
        m = json.load(open(meta))
        img = Image.open(png).convert("RGBA")
        img.load()
        return {"name": name, "img": img, "w": img.width, "h": img.height, "ox": m["ox"], "oy": m["oy"]}, m["used"]
    if TIME_BUDGET and time.time() - T0 > TIME_BUDGET:
        raise OutOfTime()
    it, used = add_fitted_raw(cache, tex_map, name, scale)
    os.makedirs(SPRITE_CACHE, exist_ok=True)
    it["img"].save(png)
    json.dump({"ox": it["ox"], "oy": it["oy"], "used": used}, open(meta, "w"))
    return it, used


# PNG sueltos por sprite (un archivo por m_Rect, con el nombre del Sprite). En el export de
# AssetRipper muchos Sprite tienen texture fileID 0 (atlas cargados en tiempo de ejecucion), asi
# que el recorte por malla no sirve: se usa el PNG y el pivote del .asset.
SPRITES_PNG = os.environ.get("SPRITES_PNG", r"C:\Users\alons\Downloads\CupheadSprites_Isla1")
_png_index = None


def png_index():
    global _png_index
    if _png_index is None:
        _png_index = {}
        for root, _dirs, files in os.walk(SPRITES_PNG):
            for f in files:
                if f.endswith(".png"):
                    _png_index.setdefault(f[:-4], os.path.join(root, f))
    return _png_index


def sprite_rect_pivot(name):
    with open(os.path.join(ASSETS, "Sprite", name + ".asset"), encoding="utf-8", errors="ignore") as f:
        txt = f.read(1500)
    num = r"(-?[\d.eE+-]+)"
    w = float(re.search(r"m_Rect:.*?width:\s*" + num, txt, re.S).group(1))
    h = float(re.search(r"m_Rect:.*?height:\s*" + num, txt, re.S).group(1))
    piv = re.search(r"m_Pivot:\s*\{x:\s*" + num + r",\s*y:\s*" + num, txt)
    return w, h, float(piv.group(1)), float(piv.group(2))


# Ultimo recurso: el atlas anterior (copiado en tools/cache/blimp_atlas_prev) para sprites que ya
# no estan en ninguna fuente (p. ej. big_cloud_fx, que el export no trae como PNG ni como textura).
PREV_ATLAS = os.path.join(TOOLS, "cache", "blimp_atlas_prev")
_prev = None


def load_prev_sprite(name):
    global _prev
    from PIL import Image

    if _prev is None:
        _prev = {}
        h = os.path.join(PREV_ATLAS, "blimp_atlas.h")
        if os.path.exists(h):
            row = re.compile(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\},\s*//\s*(\S+)")
            for m in row.finditer(open(h, encoding="utf-8").read()):
                _prev.setdefault(m.group(8), tuple(int(m.group(i)) for i in range(1, 8)))
    r = _prev.get(name)
    if not r:
        return None
    page, x, y, w, hh, ox, oy = r
    img = Image.open(os.path.join(PREV_ATLAS, f"blimp_atlas_{page}.png")).convert("RGBA").crop((x, y, x + w, y + hh))
    return {"name": name, "img": img, "w": w, "h": hh, "ox": ox, "oy": oy}


def load_png_sprite(name, scale):
    """PNG del sprite recortado a su contenido; ox/oy = esquina sup-izq respecto al pivote."""
    from PIL import Image

    path = png_index().get(name)
    if not path:
        # Sprites duplicados del export (nombre_0001_0): misma imagen que nombre_0001.
        base = re.sub(r"_\d+$", "", name)
        path = png_index().get(base) if base != name and re.search(r"_\d{4}$", base) else None
    if not path:
        return load_prev_sprite(name)
    w, h, px, py = sprite_rect_pivot(name)
    img = Image.open(path).convert("RGBA")
    sx, sy = img.width / w, img.height / h  # el PNG mide el m_Rect redondeado
    ox, oy = -px * w, -(1.0 - py) * h
    bbox = img.getbbox() or (0, 0, 1, 1)
    img = img.crop(bbox)
    ox += bbox[0] / sx
    oy += bbox[1] / sy
    if abs(scale - 1.0) > 1e-6 or abs(sx - 1.0) > 0.02 or abs(sy - 1.0) > 0.02:
        nw = max(1, round(img.width / sx * scale))
        nh = max(1, round(img.height / sy * scale))
        img = img.resize((nw, nh), Image.Resampling.LANCZOS)
    return {"name": name, "img": img, "w": img.width, "h": img.height, "ox": round(ox * scale), "oy": round(oy * scale)}


def add_fitted_raw(cache, tex_map, name, scale):
    limit = ATLAS - PADDING * 2
    for _ in range(8):
        it = load_png_sprite(name, scale)
        if it is None:
            tmp = []
            try:
                ps.add_frames(tmp, [name], 0.0, 0.0, cache, tex_map, scale)
            except Exception as ex:  # Sprite sin textura en el export y sin PNG suelto
                raise MissingSprite(name) from ex
            it = tmp[0]
        if it["w"] <= limit and it["h"] <= limit:
            return it, scale
        # Si se pasa por poco (fondos de 2048 px) se ajusta justo a la pagina; el render lo estira
        # de vuelta a su ancho real. Los FX enormes se siguen reduciendo a 3/4.
        fit = (limit - 1) / max(it["w"], it["h"])
        scale *= fit if fit > 0.9 else 0.75
    return it, scale


def main():
    index = os.path.join(TOOLS, "cache", "sprite_guid.json")
    if not os.path.exists(index):
        sys.exit("Falta tools/cache/sprite_guid.json: corre antes build_sprite_index.py")
    names = json.load(open(index))
    print("guias de sprites:", len(names), flush=True)
    tex_map = load_texture_map()
    tex_cache = {}
    anim_list, bases = parse_groups(REPO)
    shrunk_group(anim_list, bases)
    anim_list += [(n, c, "BSZ") for n, c in EXTRA]
    anim_list += [(f"BBG_{s.upper().replace('BLIMP_', '')}", "@" + s, "BBG") for s in BG_SPRITES]
    cache, uniq, uniq_idx, frames_of, anims = {}, [], {}, [], []
    for cpp, clip, prefix in anim_list:
        if clip and any(k in clip for k in SKIP_CLIPS):
            clip = None  # contenido del DLC: no se empaqueta (el juego va sin DLC)
        if clip is None:
            anims.append((cpp, len(frames_of), 0, 24.0, False))
            continue
        if clip.startswith("@"):
            names_, fps, loop = [clip[1:]], 12.0, False
        else:
            try:
                names_, fps, loop = ps.sample_clip(clip, names)
            except Exception as ex:
                print("  sin sprites:", cpp, clip, ex)
                anims.append((cpp, len(frames_of), 0, 24.0, False))
                continue
        first = len(frames_of)
        scale = SCALE.get(prefix, 1.0)
        for sn in names_:
            if not has_sprite(sn):
                print("  sprite inexistente:", sn, "en", cpp)
                continue
            try:
                it, used = add_fitted(cache, tex_map, sn, SCALE.get(prefix, 1.0))
            except MissingSprite:
                print("  sin imagen (ni PNG suelto ni textura):", sn, "en", cpp)
                continue
            except OutOfTime:
                print("Se acabo TIME_BUDGET; vuelve a correrlo para seguir (los sprites ya recortados estan en cache).")
                sys.exit(2)
            key = (sn, round(used, 4))
            if key not in uniq_idx:
                uniq_idx[key] = len(uniq)
                uniq.append(it)
            frames_of.append(uniq_idx[key])
        anims.append((cpp, first, len(frames_of) - first, fps, loop))
    print("sprites unicos:", len(uniq), "fotogramas:", len(frames_of), flush=True)
    pages = pack_items_multipage(uniq, ATLAS, PADDING)
    os.makedirs(OUT, exist_ok=True)
    for i, page in enumerate(pages):
        p = os.path.join(OUT, f"blimp_atlas_{i}.png")
        page.save(p)
        print("Saved", p, page.size, flush=True)
    items = [dict(uniq[u]) for u in frames_of]
    ps.emit_header(
        HEADER, pages, items, anims, "BlimpAnim", "BLIMP_ANIM_COUNT", "BLIMP_ANIMS", "BLIMP_FRAMES",
        "BLIMP_ATLAS_PAGES",
    )
    with open(HEADER, "a", encoding="utf-8") as h:
        h.write("\n// base de cada grupo/capa (suma el indice de estado del core)\n")
        for (pre, suf), b in bases.items():
            h.write(f"const int BL_BASE_{pre}{suf} = {b};\n")
        h.write(f"const int BL_BASE_BSZ = {bases.get(('BL', ''), 0)};\n")
    print("paginas:", len(pages))


if __name__ == "__main__":
    main()

