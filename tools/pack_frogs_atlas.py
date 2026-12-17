"""Empaqueta los sprites de Ribby & Croaks (scene_level_frogs) leyendo los .anim originales.

Uso (Linux/VM):  ASSETS=<ruta a ExportedProject/Assets> REPO=<ruta del repo> SPRITE_MAP=<json guid->sprite> python3 pack_frogs_atlas.py
Reusa el muestreo de clips de pack_slime_atlas.py (tiempos 1:1 con Unity).
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import unity_extract
import pack_slime_atlas as ps
from atlas_packer import pack_items_multipage

ASSETS = os.environ["ASSETS"]
REPO = os.environ["REPO"]
unity_extract.SPRITE_DIR = os.path.join(ASSETS, "Sprite")
unity_extract.TEX_DIR = os.path.join(ASSETS, "Texture2D")
ps.CLIP_DIR = os.path.join(ASSETS, "AnimationClip")
ps.SPRITE_DIR = unity_extract.SPRITE_DIR

EXPORT_DIR = os.environ.get("SPRITE_EXPORT")  # PNGs ya recortados (Gemini) de FrogsLevel
import re, struct
from PIL import Image


def _meta(name):
    t = open(os.path.join(ASSETS, "Sprite", name + ".asset"), encoding="utf-8", errors="ignore").read()
    r = {k: float(re.search(r"m_Rect:.*?" + k + r":\s*([-\d.e]+)", t, re.S).group(1)) for k in ("x", "y")}
    ut = [float(x) for x in re.search(r"uvTransform:\s*\{x:\s*([-\d.e]+), y:\s*([-\d.e]+), z:\s*([-\d.e]+), w:\s*([-\d.e]+)", t).groups()]
    return r, ut


def add_frames_exported(items, names, dx, dy, tex_cache, guid_map, scale=1.0):
    """El PNG exportado es el recorte m_Rect a resolucion de atlas; uvTransform da la escala
    (pos*sx+ox) y por tanto su posicion en unidades de mundo respecto al pivote."""
    for sname in names:
        r, ut = _meta(sname)
        img = Image.open(os.path.join(EXPORT_DIR, sname + ".png")).convert("RGBA")
        w, h = img.size
        left = (r["x"] - ut[1]) / ut[0]
        bottom = (r["y"] - ut[3]) / ut[2]
        top = bottom + h / ut[2]
        ww, hh = max(1, round(w / ut[0] * scale)), max(1, round(h / ut[2] * scale))
        img = img.resize((ww, hh), Image.Resampling.LANCZOS)
        items.append({"name": sname, "img": img, "w": ww, "h": hh,
                      "ox": round((left + dx) * scale), "oy": -round((top + dy) * scale)})


ps.add_frames = add_frames_exported
ATLAS = 2048
PADDING = 2
FROGS_H = os.path.join(REPO, "shared", "frogs_atlas.h")
BG_H = os.path.join(REPO, "shared", "frogs_bg_atlas.h")
OUT = os.path.join(REPO, "assets")

SHORT = [
    ("FS_INTRO_INIT", "frogs_short_intro_init"), ("FS_INTRO_START", "frogs_short_intro_start"),
    ("FS_INTRO_LOOP", "frogs_short_intro_loop"), ("FS_INTRO_END", "frogs_short_intro_end"),
    ("FS_INTRO_DUST", "frogs_short_intro_dust_a"), ("FS_IDLE", "frogs_short_idle"),
    ("FS_RAGE_START", "frogs_short_ragefist_start"), ("FS_RAGE_ANT_LOOP", "frogs_short_ragefist_anticipate_loop"),
    ("FS_RAGE_ANT_END", "frogs_short_ragefist_anticipate_end"), ("FS_RAGE_ATTACK_LOOP", "frogs_short_ragefist_attack_loop"),
    ("FS_RAGE_ATTACK_END", "frogs_short_ragefist_attack_end"),
    ("FS_CLAP_START", "frogs_short_clap_start"), ("FS_CLAP_DELAY", "frogs_short_clap_delay_loop"),
    ("FS_CLAP_SHOOT", "frogs_short_clap_shoot"), ("FS_CLAP_END", "frogs_short_clap_end"),
    ("FS_ROLL_START", "frogs_short_roll_start"), ("FS_ROLL_DELAY", "frogs_short_roll_delay"),
    ("FS_ROLLING_START", "frogs_short_rolling_start"), ("FS_ROLLING_LOOP", "frogs_short_rolling_loop"),
    ("FS_ROLLING_END", "frogs_short_rolling_end"), ("FS_DEATH", "frogs_short_death"),
]
SHORT_FX = [
    ("FX_FIREBALL", "frogs_short_fireball_a"), ("FX_FIREBALL_LOOP", "frogs_short_fireball_a_loop"),
    ("FX_FIREBALL_DIE", "frogs_short_fireball_a_die"), ("FX_FIREBALL_P", "frogs_short_fireball_a_p"),
    ("FX_FIREBALL_P_LOOP", "frogs_short_fireball_a_p_loop"), ("FX_FIREBALL_P_DIE", "frogs_short_fireball_a_p_die"),
    ("FX_SPARK_A", "frogs_short_fireball_spark_a"), ("FX_SPARK_B", "frogs_short_fireball_spark_b"),
    ("FX_SPARK_C", "frogs_short_fireball_spark_c"), ("FX_CLAP_EFFECT", "frogs_clap_effect_a"),
    ("FX_CLAP_BOUNCE", "frogs_short_clap_bounce_a"), ("FX_CLAP_BULLET", "frogs_short_clap_bullet_final"),
]
TALL = [
    ("FT_INTRO_START", "frogs_tall_intro_start"), ("FT_INTRO_FULL", "frogs_tall_intro_full"),
    ("FT_IDLE", "frogs_tall_idle"), ("FT_FAN_START", "frogs_tall_fan_start"),
    ("FT_FAN_ATTACK", "frogs_tall_fan_attack"), ("FT_FAN_END", "frogs_tall_fan_end"),
    ("FT_SPIT_START_BUILDUP", "frogs_tall_spit_start_buildup"), ("FT_SPIT_START", "frogs_tall_spit_start"),
    ("FT_SPIT_DELAY", "frogs_tall_spit_delay"), ("FT_SPIT_SHOOT", "frogs_tall_spit_shoot"),
    ("FT_SPIT_REPEAT", "frogs_tall_spit_shoot_repeat"), ("FT_SPIT_SHOOT_END", "frogs_tall_spit_shoot_end"),
    ("FT_SPIT_DELAY_END", "frogs_tall_spit_delay_end"), ("FT_MORPH_START", "frogs_tall_morph_start"),
    ("FT_MORPH_WAIT", "frogs_tall_morph_wait_loop"), ("FT_MORPH_END", "frogs_tall_morph_end"),
    ("FT_DEATH", "frogs_tall_death"),
    ("FIREFLY_IDLE", "frogs_tall_firefly_idle"), ("FIREFLY_FWD", "frogs_tall_firefly_move_forward"),
    ("FIREFLY_DOWN", "frogs_tall_firefly_move_down"), ("FIREFLY_DEATH", "frogs_tall_firefly_death"),
]
MORPHED = [
    ("FM_OPEN", "frogs_morphed_open"), ("FM_START_LOOP", "frogs_morphed_start_loop"),
    ("FM_IDLE", "frogs_morphed_idle"), ("FM_ARM_DOWN", "frogs_morphed_arm_down"),
    ("FM_ARM_DOWN_LOOP", "frogs_morphed_arm_down_loop"), ("FM_ARM_UP", "frogs_morphed_arm_up"),
    ("FM_ATTACK_START", "frogs_morphed_attack_start"), ("FM_ATTACK_LOOP", "frogs_morphed_attack_loop"),
    ("FM_ATTACK_END", "frogs_morphed_attack_end"), ("FM_MOUTH_SHOOT", "frogs_morphed_mouth_shoot"),
    ("FM_DEATH_TRANSITION", "frogs_morphed_death_transition"), ("FM_DEATH", "frogs_morphed_death"),
    ("FM_DUST", "frogs_morphed_dust_a"), ("SLOT_COIN", "frogs_coin_a"),
    ("SLOT_BISON_IDLE", "frogs_bison_idle"), ("SLOT_BISON_SMALL", "frogs_bison_small"),
    ("SLOT_BISON_LARGE", "frogs_bison_large"), ("SLOT_BISON_LARGE_LOOP", "frogs_bison_large_loop"),
    ("SLOT_TIGER_IDLE", "frogs_slots_tiger_idle"), ("SLOT_SNAKE_IDLE", "anim_levels_frogs_slots_snake_idle"),
    # secuencias de sprites sueltas (hijos Top/Bullet de los prefabs; "#base:N" = base_0001..base_000N)
    ("SLOT_TIGER_BULLET", "#tallfrog_slotman_platform_tiger_bullet:3"),
    ("SLOT_TIGER_BULLET_FX", "#tallfrog_slotman_platform_tiger_bullet_fx:7"),
    ("SLOT_TIGER_TOP", "#tallfrog_slotman_platform_tiger_top:10"),
    ("SLOT_BISON_TOP", "#tallfrog_slotman_platform_bison_top:10"),
    ("FM_ATTACK_TOP", "#tallfrog_slotman_attack_top:6"),
]
BG_CLIPS = [
    ("BG_CROWD_A", "frogs_crowd_a_idle"), ("BG_CROWD_B", "frogs_crowd_b_idle"),
    ("BG_CROWD_GIRLS", "frogs_crowd_girls_idle"), ("BG_CROWD_WAITER", "frogs_crowd_waiter_idle"),
]
BG_STATIC = [("BG_PLANTS", "jazzbar(A)_plants"), ("BG_TABLES", "jazzbar(B)_tables"),
             ("BG_MID", "jazzbar(C)_mid"), ("BG_STAGE", "jazzbar(D)_stage"), ("BG_BOOTHS", "jazzbar(E)_booths")]


def pack(tables, out_name, header, enum_name, count_name, anims_name, frames_name, pages_name):
    name_map = json.load(open(os.environ["SPRITE_MAP"]))
    guid_map = unity_extract.build_guid_map()
    cache = {}
    items, anims = [], []
    for cpp, clip in tables:
        if clip.startswith("#"):  # secuencia explicita de sprites
            base, n = clip[1:].split(":")
            names = []
            for i in range(1, int(n) + 1):
                for cand in (f"{base}_{i:04d}", f"{base}_000{i}"):
                    if os.path.exists(os.path.join(ASSETS, "Sprite", cand + ".asset")):
                        names.append(cand)
                        break
            first = len(items)
            ps.add_frames(items, names, 0.0, 0.0, cache, guid_map)
            anims.append((cpp, first, len(names), 24.0, True))
            continue
        if clip.startswith("@"):  # sprite estatico
            first = len(items)
            ps.add_frames(items, [clip[1:]], 0.0, 0.0, cache, guid_map)
            anims.append((cpp, first, 1, 12.0, False))
            continue
        frames, fps, loop = ps.sample_clip("anim_level_" + clip if not clip.startswith("anim_") else clip, name_map)
        first = len(items)
        ps.add_frames(items, frames, 0.0, 0.0, cache, guid_map)
        anims.append((cpp, first, len(items) - first, fps, loop))
        print(f"  {cpp:24s} {len(frames):3d} frames @{fps:.0f}fps loop={loop}")
    pages = pack_items_multipage(items, ATLAS, PADDING)
    for i, page in enumerate(pages):
        p = os.path.join(OUT, f"{out_name}_{i}.png")
        page.save(p)
        print("Saved", p, page.size)
    ps.emit_header(header, pages, items, anims, enum_name, count_name, anims_name, frames_name, pages_name)


def main():
    os.makedirs(OUT, exist_ok=True)
    H = lambda n: os.path.join(REPO, "shared", n)
    pack(SHORT + SHORT_FX + TALL, "frogs_atlas", H("frogs_atlas.h"), "FrogsAnim", "FROGS_ANIM_COUNT",
         "FROGS_ANIMS", "FROGS_FRAMES", "FROGS_ATLAS_PAGES")
    pack(MORPHED, "frogs_morph_atlas", H("frogs_morph_atlas.h"), "FrogsMorphAnim", "FROGS_MORPH_ANIM_COUNT",
         "FROGS_MORPH_ANIMS", "FROGS_MORPH_FRAMES", "FROGS_MORPH_ATLAS_PAGES")
    pack(BG_CLIPS + [(c, "@" + s) for c, s in BG_STATIC], "frogs_bg_atlas", BG_H, "FrogsBgAnim", "FROGS_BG_ANIM_COUNT",
         "FROGS_BG_ANIMS", "FROGS_BG_FRAMES", "FROGS_BG_ATLAS_PAGES")


if __name__ == "__main__":
    main()
