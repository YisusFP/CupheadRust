"""Agrega a los atlas de la isla 1 los dibujos que les faltaban, sin volver a empaquetar los que ya tienen.

    CUPHEAD_UNITY=<export>/Assets  python tools/add_isle1_art.py [slime] [veggies] [flower] [blimp]

Los empaquetadores de cada jefe leen un export antiguo que traia la pagina de cada sprite. El export actual los deja en
su SpriteAtlas, asi que aqui salen de StreamingAssets/AssetBundles/atlas_* (unity_bundle.py). Los cuadros nuevos van al
final de la tabla y en paginas nuevas: los indices que ya usa el codigo no se mueven. Es repetible: lo que ya esta se
queda como esta. Si se corre otra vez el empaquetador de un jefe, hay que correr este despues.
"""
import os
import re
import sys
from functools import lru_cache
from pathlib import Path

import numpy as np
from PIL import Image

import slime_fx
import unity_bundle
from atlas_packer import pack_items_multipage

ROOT = Path(__file__).resolve().parents[1]
UNITY = Path(os.environ.get("CUPHEAD_UNITY", r"C:\Users\alons\Downloads\cuphead-unity-recuperado\ExportedProject\Assets"))
PAGE = 2048
ROW = re.compile(r"^    \{\s*(\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+) \}, // (\S+)", re.M)


def weight(img):
    """Centro de la tinta, para comparar dos recortes del mismo dibujo."""
    alpha = np.asarray(img.getchannel("A"), dtype=float)
    ys, xs = np.mgrid[0:alpha.shape[0], 0:alpha.shape[1]]
    return (xs * alpha).sum() / alpha.sum(), (ys * alpha).sum() / alpha.sum()


class Art:
    """Dibujos de un bundle, a una unidad de mundo por pixel y recortados a su tinta."""

    def __init__(self, bundle):
        self.found = unity_bundle.atlas_drawings(UNITY / "StreamingAssets/AssetBundles" / f"atlas_{bundle}")

    def pair(self, name):
        """Dos sprites del mismo origen en un solo cuadro ("abajo+encima")."""
        low, high = (self.item(n) for n in name.split("+"))
        x, y = min(low["ox"], high["ox"]), min(low["oy"], high["oy"])
        size = (max(i["ox"] + i["w"] for i in (low, high)) - x, max(i["oy"] + i["h"] for i in (low, high)) - y)
        img = Image.new("RGBA", size)
        for i in (low, high):
            img.alpha_composite(i["img"], (i["ox"] - x, i["oy"] - y))
        return {"name": name, "img": img, "w": size[0], "h": size[1], "ox": x, "oy": y}

    @lru_cache(maxsize=None)  # Un cuadro que se repite en el clip es el mismo dibujo y se empaqueta una vez
    def item(self, sprite, dx=0.0, dy=0.0, tag=""):
        img, x, y, ppu = self.found[sprite]()
        x0, y0, x1, y1 = img.getbbox()
        img, x, y = img.crop((x0, y0, x1, y1)), (x + x0) / ppu, (y + y0) / ppu
        if ppu != 1.0:
            img = img.resize((round(img.width / ppu), round(img.height / ppu)), Image.Resampling.LANCZOS)
        return {"name": sprite + tag, "img": img, "w": img.width, "h": img.height, "ox": round(x + dx), "oy": round(y - dy)}


class Atlas:
    """shared/<name>_atlas.h y sus paginas de assets/."""

    def __init__(self, name):
        self.name, self.path = name, ROOT / f"shared/{name}_atlas.h"
        raw = self.path.read_bytes().decode("utf-8")
        self.eol = "\r\n" if "\r\n" in raw else "\n"
        self.text = raw.replace("\r\n", "\n")
        self.rows = [m.group(8) for m in ROW.finditer(self.text)]
        self.pages = int(re.search(r"_ATLAS_PAGES = (\d+);", self.text)[1])
        self.items, self.clips = [], []
        self.at = self.heads = 0  # Los primeros `heads` cuadros nuevos van en la fila `at`, no al final

    def has_clip(self, enum):
        return re.search(rf"^    {enum} = \d+,", self.text, re.M) is not None

    def frame(self, item):
        """Indice del cuadro: el que ya esta con ese nombre o uno nuevo."""
        for i, name in enumerate(self.rows):
            if name == item["name"]:
                return i
        self.rows.append(item["name"])
        self.items.append(item)
        return len(self.rows) - 1

    def align(self, art):
        """Pone el origen de cada cuadro en su pivote. Los de Verduras venian apoyados en su borde de abajo, o centrados."""
        sheets, moved = {}, []

        def fix(m):
            box, name = [int(v) for v in m.groups()[:7]], m[8]
            if name in art.found:
                if box[0] not in sheets:
                    sheets[box[0]] = Image.open(ROOT / f"assets/{self.name}_atlas_{box[0]}.png").convert("RGBA")
                here = sheets[box[0]].crop((box[1], box[2], box[1] + box[3], box[2] + box[4]))
                item = art.item(name)
                (x0, y0), (x1, y1) = weight(here), weight(item["img"])
                moved.append((round(x1 + item["ox"] - x0 - box[5]), round(y1 + item["oy"] - y0 - box[6])))
            elif "+" not in name:  # Los que llevan dos sprites en uno (cuerpo y ojos de la Zanahoria) siguen al anterior
                return m[0]
            dx, dy = moved[-1]
            tail = f"{box[5] + dx:4d}, {box[6] + dy:4d} }}, // {name}"
            return m[0][:m.start(6) - m.start()].rstrip() + " " + tail if dx or dy else m[0]

        self.text = ROW.sub(fix, self.text)

    def clip(self, enum, items, fps, loop, group=0):
        """Un clip nuevo: sus cuadros van seguidos al final. `group` es su fase (_ANIM_GROUP)."""
        if self.has_clip(enum):
            return
        first = len(self.rows)
        for item in items:
            self.rows.append(item["name"])
            self.items.append(item)
        self.clips.append((enum, first, len(items), fps, loop, group))

    def pieces(self, clips, fps):
        """Clips de Goopy en piezas (slime_fx.py): la primera de cada cuadro detras de las SLIME_FX_COUNT que ya hay y las
        demas al final, con su SLIME_FX_MORE."""
        if self.has_clip(clips[0][0]):
            return
        first, count = (int(re.search(rf"SLIME_FX_{k} = (\d+)", self.text)[1]) for k in ("FIRST", "COUNT"))
        table = re.search(r"SLIME_FX_MORE\[[^\]]*\] = \{\n(.*?)\};", self.text, re.S)
        cuts = [slime_fx.cut_frame(i["name"], i["img"], i["ox"], i["oy"]) for _, items in clips for i in items]
        more = [int(v) + len(cuts) for v in re.findall(r"\d+", table[1])]
        assert len(more) == count + 1 and more[-1] == len(self.rows) + len(cuts)
        self.at, self.items = first + count, [c[0] for c in cuts]
        for c in cuts:
            self.items += c[1:]
            more.append(more[-1] + len(c) - 1)
        self.heads, start = len(cuts), self.at
        for enum, items in clips:
            self.clips.append((enum, start, len(items), fps, False, 0))
            start += len(items)
        lines = "".join("    " + ", ".join(map(str, more[i:i + 16])) + ",\n" for i in range(0, len(more), 16))
        t = self.text[:table.start(1)] + lines + self.text[table.end(1):]
        self.text = re.sub(r"(SLIME_FX_COUNT = )\d+", lambda m: f"{m[1]}{count + len(cuts)}", t, count=1)

    def write(self):
        if not self.items:
            self.path.write_bytes(self.text.replace("\n", self.eol).encode("utf-8"))
            print(f"{self.name}: ya tenia todo")
            return
        fresh = list({id(it): it for it in self.items}.values())
        for side in (PAGE // 4, PAGE // 2, PAGE):  # La hoja mas chica en la que quepan todos
            if all(max(it["w"], it["h"]) < side - 8 for it in fresh):
                pages = pack_items_multipage(fresh, side)
                if len(pages) == 1:
                    break
        for it in fresh:
            rim = it.pop("rim", 0)
            it.update(ax=it["ax"] + rim, ay=it["ay"] + rim, w=it["w"] - 2 * rim, h=it["h"] - 2 * rim)
        qoi = next((ROOT / "assets").glob(f"{self.name}_atlas_0.qoi"), None)  # Los atlas por fases van en QOI
        for i, page in enumerate(pages):
            page.save(ROOT / "assets" / f"{self.name}_atlas_{self.pages + i}.{'qoi' if qoi else 'png'}")
        t = self.text
        count = int(re.search(r"_COUNT = (\d+)\n\};", t)[1])
        enums = "".join(f"    {c[0]} = {count + i},\n" for i, c in enumerate(self.clips))
        t = re.sub(r"    (\w+_COUNT) = \d+\n\};", lambda m: f"{enums}    {m[1]} = {count + len(self.clips)}\n}};", t, count=1)
        anims = "".join(f"    {{ {first:3d}, {n:3d}, {fps:.1f}f, {'true ' if loop else 'false'} }}, // {enum}\n"
                        for enum, first, n, fps, loop, _ in self.clips)
        at = t.index("\n};", t.index("SpriteAnimDef ")) + 1
        t = t[:at] + anims + t[at:]
        if self.clips and "_ANIM_GROUP[" in t:
            groups = "".join(f", {c[5]}" for c in self.clips)
            t = re.sub(r"(_ANIM_GROUP\[\w+\] = \{[\d,\s]*?\d)(,?\s*\};)", lambda m: m[1] + groups + m[2], t, count=1)
        rows = [f"    {{ {self.pages + it['page']}, {it['ax']:4d}, {it['ay']:4d}, {it['w']:3d}, {it['h']:3d}, "
                       f"{it['ox']:5d}, {it['oy']:5d} }}, // {it['name']}\n" for it in self.items]
        frames = re.search(r"SpriteFrame \w+_FRAMES\[(\d+)\] = \{\n", t)
        end = t.index("};", frames.end())
        old = t[frames.end():end].splitlines(keepends=True)
        old[self.at:self.at] = rows[:self.heads]
        rows = "".join(old + rows[self.heads:])
        t = t[:frames.start(1)] + str(int(frames[1]) + len(self.items)) + t[frames.end(1):frames.end()] + rows + t[end:]
        t = re.sub(r"(_ATLAS_PAGES = )\d+;", lambda m: f"{m[1]}{self.pages + len(pages)};", t, count=1)
        # Atlas que se cargan por fases: las paginas nuevas son un grupo mas (en PC se carga de entrada)
        for key, value in (("FIRST", self.pages), ("COUNT", len(pages))):
            t = re.sub(rf"(_GROUP_{key}\[)(\d+)(\] = \{{[\d, ]+)", lambda m: f"{m[1]}{int(m[2]) + 1}{m[3]}, {value}", t, count=1)
        t = re.sub(r"(_GROUP_COUNT_N = )(\d+)", lambda m: f"{m[1]}{int(m[2]) + 1}", t, count=1)
        self.path.write_bytes(t.replace("\n", self.eol).encode("utf-8"))
        print(f"{self.name}: {len(self.items)} cuadros y {len(pages)} paginas nuevas {[p.size for p in pages]}")


def slime():
    """Polvo de cada aterrizaje: Slime_Small_Dust y Slime_Big_Dust (hijo Sprite en 5, -37), clips A y B."""
    art, atlas = Art("slimelevel"), Atlas("slime")
    dust = (("SLIME_DUST_A", "smDustA", 6, 0, 0), ("SLIME_DUST_B", "smDustB", 9, 0, 0),
            ("BIG_DUST_A", "lg_slime_dust_a", 16, 5, -37), ("BIG_DUST_B", "lg_slime_dust_b", 10, 5, -37))
    atlas.pieces([(enum, [art.item(f"{sprite}_{i:04d}", dx, dy) for i in range(1, count + 1)])
                  for enum, sprite, count, dx, dy in dust], 24.0)
    atlas.write()


def flower():
    """Petalos que suelta la mini flor al morir (SpawnPetals): A y B, de la roja y de la azul."""
    art, atlas = Art("flowerlevel"), Atlas("flower")
    a, b = (4, 5, 6, 7), (1, 1, 1, *range(2, 10), 9, 9, *range(10, 17))
    for enum, sprite, frames, fps in (
            ("FL_X_MINI_PETAL_A", "mini_flower_petalA", (*sum(((i, i) for i in a), ()), *a, 8, 9, 9, 9, 10, 11, 12, 13), 24.0),
            ("FL_X_MINI_PETAL_B", "mini_flower_petalB", b, 24.0),
            ("FL_X_MINI_PETAL_BLUE_A", "blue_mini_flower_petalA", (*a, *a, 8, 9), 12.0),
            ("FL_X_MINI_PETAL_BLUE_B", "blue_mini_flower_petalB", b, 12.0)):
        atlas.clip(enum, [art.item(f"{sprite}_{i:04d}") for i in frames], fps, True, 1)
    atlas.write()


def blimp():
    """Pedazos de los aviones al explotar (FlyingBlimpLevelEnemyDeathPart) y destello de la flecha de Sagitario."""
    art, atlas = Art("flyingblimplevel"), Atlas("blimp")
    for plane, letters in (("a", "ABCDE"), ("b", "ABCDEF")):  # a = el avion verde (EnemyB); b = el morado (EnemyA)
        for k in letters:
            atlas.clip(f"BL_X_PIECE_{plane.upper()}_{k}", [art.item(f"{plane}_blimp_enemy_piece_{k}_{i:04d}") for i in range(1, 9)],
                       24.0, True, 0)
    atlas.clip("BL_X_ARROW_FX", [art.item(f"sagg_arrow_fx_{i:04d}") for i in range(1, 6)], 24.0, False, 4)
    atlas.write()


# Curvas de sprites de los clips de Verduras (m_PPtrCurves, a 24 cuadros por segundo): `t=n` pone el dibujo n en el
# cuadro t, `t=n>m` y `t=n<m` siguen de uno en uno y `t=-` apaga el sprite. Una lista por atlas: tabla, cuadros, bucle, curva.
VEGGIES = {
    "potato": (
        ("POTATO_KF_DEATH", "potato_death", 85, False,
         "veggie_potato_death 0=1 2=2>6 8=7 10=6<1 17=2>6 23=7 25=6<1 32=2>6 38=7 40=6<2 veggie_potato_leave 45=0>34 80=-"),
        ("POTATO_KF_SPIT_FX", "potato_spit_effect_a", 14, False, "veggie_potato_shoot_fx 0=1>14"),
        ("POTATO_KF_SHOT_DIE", "potato_projectile_a_death", 7, False, "veggie_potato_shot_death 0=1>7"),
    ),
    "onion": (
        ("ONION_KF_IN_IDLE", "onion_in_idle", 38, True, "veggie_onion_idle 0=6 1=5 2=1>4 6=1>4 10=1>15 25=12>15 29=12>15 33=11<7"),
        ("ONION_KF_SAD_START", "onion_sad_start", 31, False,
         "veggie_onion_cry 0=5 1=6 2=1 4=2 6=3 8=4 9=1 11=2 13=3 15=4 16=1 18=2 20=3 22=4 23=11>18"),
        ("ONION_KF_CRY_BREAK", "onion_sad_cry_break", 22, False, "veggie_onion_cry 0=13<7 11=8>18"),
        ("ONION_KF_DIE", "onion_die", 62, False,
         "veggie_onion_death 0=1>6 6=5<1 11=2>6 16=5<1 21=2>6 26=5<2 veggie_onion_death_leave 30=1>32"),
        ("ONION_KF_BASHFUL", "onion_bashful_exit", 90, False,
         "veggie_onion_idle 0=6 1=5 2=1>8 veggie_onion_bashful 10=1 11=2 13=3 20=4>9 27=10>13 32=12<10 35=10 36=9 38=10>13 43=12<10 "
         "46=10 47=9 49=10>13 54=12<10 57=10 veggie_onion_bashful_leave 58=1>32"),
        ("ONION_KF_TEAR_DIE", "onion_tear_projectile_death_a", 7, False, "veggie_onion_tear_drop_death_a 0=1>7"),
        ("ONION_KF_ARMS_IDLE", "onion_in_idle (Arms)", 38, True,
         "arms_veggie_onion_idle 0=6 1=5 2=1>4 6=1>4 10=1>15 25=12>15 29=12>15 33=11<7"),
        ("ONION_KF_DIRT_IN", "onion_in (Dirt)", 67, False, "veggie_onion_intro_dirt 0=- 36=1>13 49=-"),
    ),
    "carrot": (
        ("CARROT_KF_IDLE", "carrot_idle", 22, True, "veggie_carrot_idle 0=1>22"),
        ("CARROT_KF_IN", "carrot_in", 47, False, "veggie_carrot_intro 0=- 22=1>25"),
        ("CARROT_KF_SPARK", "carrot_hypno_effect_a", 18, False, "# 0=1>18"),  # esos sprites se llaman solo por su numero
        ("CARROT_KF_ATTACK_IDLE", "carrot_attack_idle (Sprite + Eyes)", 12, True, "+ 0=1 2=2 4=3 6=4 8=5 10=6"),
        ("CARROT_KF_BOMB_DEATH_A", "carrot_projectile_dead_a", 14, False, "veggie_carrot_bomb_death_a 0=1>14"),
    ),
    "radish": (
        ("RADISH_KF_INTRO", "radish_intro", 46, False, "radish_intro 0=1>22 22=19>22 26=19>22 30=19>22 34=19>22 38=23>30"),
        ("RADISH_KF_MOVE", "radish_move", 4, True, "radish_move 0=1>4"),
        ("RADISH_KF_DEATH", "radish_death", 63, False,
         "radish_death 0=1>12 12=1>12 24=1>12 36=1>12 radish_death_puff 48=1>14 62=-"),
        ("RADISH_KF_DEATH_LEAVES", "radish_death (Leaves)", 63, False, "radish_death_leaves 0=- 48=1>13 61=-"),
    ),
    "dirt": (
        ("DIRT_KF_SHOOT", "potato_shoot (Dirt_Front)", 22, False,
         "veggie_potato_ground_burst_front 0=18 veggie_potato_ground_burst_front_special 6=1"),
    ),
}


# anim_level_veggies_carrot_attack_idle: el cuerpo va 1, 2, 3, 4, 3, 2 y los ojos (hijo Eyes) 1 a 6, a 12 cuadros por segundo.
CARROT_STARE = [f"veggie_carrot_shoot_body_{b:04d}+veggie_carrot_shoot_eyes_{e:04d}" for e, b in enumerate((1, 2, 3, 4, 3, 2), 1)]


def curve(text, frames):
    """Nombre del sprite de cada cuadro (None = apagado)."""
    keys, name = {}, None
    for word in text.split():
        m = re.fullmatch(r"(\d+)=(?:(-)|(\d+)(?:([<>])(\d+))?)", word)
        if not m:
            name = word
            continue
        at = int(m[1])
        if m[2]:
            keys[at] = None
            continue
        first, last = int(m[3]), int(m[5] or m[3])
        for k in range(abs(last - first) + 1):
            n = first + (k if last > first else -k)
            keys[at + k] = CARROT_STARE[n - 1] if name == "+" else str(n) if name == "#" else f"{name}_{n:04d}"
    out = []
    for t in range(frames):
        out.append(keys[t] if t in keys else out[-1])
    return out


def veggies():
    """Los cuadros pares y otros que se saltaron los atlas de la Papa, la Cebolla y la Zanahoria, y sus tablas de veggies_kf.h."""
    art = Art("veggieslevel")
    path = ROOT / "shared/veggies_kf.h"
    raw = path.read_bytes().decode("utf-8")
    text = raw.replace("\r\n", "\n")
    for name, tables in VEGGIES.items():
        atlas = Atlas(name)
        atlas.align(art)
        for table, clip, frames, loop, keys in tables:
            index = [-1 if s is None else atlas.frame((art.pair if "+" in s else art.item)(s)) for s in curve(keys, frames)]
            body = (f"// anim_level_veggies_{clip}: {frames} frames @24fps, loop={int(loop)}\n"
                    f"static const int16_t {table}_F[{frames}] = {{{', '.join(map(str, index))}}};\n"
                    f"static const VeggiesKf {table} = {{{table}_F, {frames}, {'true' if loop else 'false'}}};\n")
            old = re.compile(rf"// [^\n]*\nstatic const int16_t {table}_F\[.*?\n[^\n]*\n")
            if old.search(text):
                text = old.sub(lambda _: body, text, count=1)
            else:
                text = text.replace("inline int veggies_kf_frame(", body + "\ninline int veggies_kf_frame(")
        atlas.write()
    path.write_bytes(text.replace("\n", "\r\n" if "\r\n" in raw else "\n").encode("utf-8"))


BOSSES = {"slime": slime, "veggies": veggies, "flower": flower, "blimp": blimp}

if __name__ == "__main__":
    for boss in sys.argv[1:] or BOSSES:
        BOSSES[boss]()
