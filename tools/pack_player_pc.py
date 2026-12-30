"""El jugador de PC con todos sus dibujos: Cuphead y Mugman, a pie, en avion y en el mapa.

cuphead_atlas y blimp_atlas solo traen a Cuphead (antes Mugman era el mismo repintado de azul) y les faltan poses: el
dash y el golpe en el aire, apuntar sin disparar, el parry completo y su version rosa, agacharse y girar agachado.

  python tools/pack_player_pc.py <ExportedProject/Assets> <clips.json de gen_player_animator.py>

Escribe:
  assets/player_body_{ch,mm}_N.png y shared/player_clips.h   a pie; los clips salen de los .anim del juego
  assets/plane_mm_N.png y shared/plane_mm_atlas.h            los cuadros de Mugman de blimp_atlas y blimp_extra_atlas
  assets/map_mugman_atlas.png y shared/map_mugman_atlas.h    en el orden de MAP_CUP_FRAMES
En PSP solo se usa la parte comun de player_clips.h: que cuadro de cuphead_atlas toca en cada momento.
"""
import json
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import unity_bundle  # noqa: E402
from atlas_packer import pack_items_multipage  # noqa: E402

SIDE = 2048
GHOST = 24
# anim_id -> clips de Unity, uno tras otro. Los ids son ANIM_* de cuphead_atlas.h, ANIM_HOLD_* y los de core/src/player/animator.rs.
CLIPS = {
    0: ["idle"], 1: ["run"], 2: ["jump"], 3: ["duck_idle"], 4: ["dash_air_pre", "dash_air"], 5: ["shoot_forward_fire"],
    6: ["shoot_up_fire"], 7: ["shoot_diagonal_up_fire"], 8: ["parry"], 9: ["hit_air"], 11: ["run_shoot_forward"],
    12: ["run_shoot_diagonal_up"], 13: ["duck_shooting_fire"], 14: ["shoot_down_fire"], 15: ["shoot_diagonal_down_fire"],
    18: ["ex_forward_ground"], 19: ["ex_up_ground"], 20: ["ex_diagonal_up_ground"], 21: ["ex_down_ground"],
    22: ["ex_diagonal_down_ground"], 23: ["ex_forward_air"], 24: ["ex_up_air"], 25: ["ex_diagonal_up_air"],
    26: ["ex_down_air"], 27: ["ex_diagonal_down_air"], 31: ["duck_transition_in"], 32: ["run_turnaround"],
    33: ["run_shoot_turnaround"], 40: ["intro_{hero}"], 41: ["ghost"], 44: ["intro_scared"], 45: ["shoot_forward_hold"],
    46: ["shoot_up_hold"], 47: ["shoot_diagonal_up_hold"], 48: ["shoot_down_hold"], 49: ["shoot_diagonal_down_hold"],
    50: ["duck_shooting_hold"], 51: ["locked_forward"], 52: ["locked_up"], 53: ["locked_diagonal_up"], 54: ["locked_down"],
    55: ["locked_diagonal_down"], 56: ["duck_transition_out"], 57: ["duck_turn"], 58: ["run_shoot_diagonal_turnaround"],
    60: ["parry_pink"],
}
ONCE = {40, 44}  # se quedan en su ultimo cuadro; los demas repiten (Loop Time de Unity)
RATE = {2: 30, 8: 30, 60: 30}
NAMES = {51: "AIM_STRAIGHT", 52: "AIM_UP", 53: "AIM_DIAG_UP", 54: "AIM_DOWN", 55: "AIM_DIAG_DOWN", 56: "DUCK_OUT",
         57: "DUCK_TURN", 58: "TURN_SHOOT_DIAG_UP", 59: "PARRY_AXE", 60: "PARRY_PINK"}
# Donde cuphead_atlas no trae el dibujo: (prefijo, prefijo parecido, primer numero, cuantos)
NEAR = [("cuphead_dash_air_pre_", "cuphead_dash_", 1, 2), ("cuphead_dash_air_", "cuphead_dash_", 3, 4),
        ("cuphead_hit_air_", "cuphead_hit_", 1, 6), ("cuphead_parry_pink_", "cuphead_parry_", 1, 8),
        ("cuphead_duck_turn_", "cuphead_duck_idle_", 1, 1), ("cuphead_run_shoot_diag_up_turnaround_", "cuphead_run_shoot_turnaround_", 1, 2)]
NEAR += [(f"cuphead_aim_{d}_", "cuphead_idle_", 1, 5) for d in ("straight", "up", "diagonal_up", "down", "diagonal_down")]


class Source:
    def __init__(self, assets):
        self.draw = {}
        for name in ("atlas_player", "atlas_playerplane", "atlas_map_player"):
            self.draw.update(unity_bundle.atlas_drawings(assets / "StreamingAssets/AssetBundles" / name))
        self.cache = {}

    def get(self, name):
        """(imagen, x, y) a un pixel por unidad de Unity, con x, y desde el pivote y hacia abajo. Los del mapa van a 100."""
        if name not in self.cache:
            img, x, y, unit = self.draw[name]()
            if unit != 100 and abs(unit - 1) > 1e-3:
                img = img.resize((round(img.width / unit), round(img.height / unit)), Image.Resampling.LANCZOS)
                x, y = x / unit, y / unit
            self.cache[name] = (img, x, y)
        return self.cache[name]

    def mugman(self, name):
        """El dibujo de Mugman que corresponde a uno de Cuphead (Unity los numera de varias formas)."""
        if name.startswith("shmup_"):
            return "mm_" + re.match(r"shmup_super_boom_\d{4}", name)[0]  # BOOM! en azul
        key = re.sub(r"(^|_)ch_", r"\1mm_", name.replace("cuphead", "mugman"))
        if key in self.draw:
            return key
        stem, n = re.match(r"(.+?_)(\d+)$", key).groups()
        if stem == "mugman_plane_idle_down_":
            return stem + "0001-%03d" % (int(n) - 1)
        stem = {"mugman_plane_ex_": "mugman_plane_ex_up_", "mugman_duck_shoot_": "mugman_duckshoot_"}.get(stem, stem)
        return next(k for k in (stem + str(int(n)).zfill(w) for w in range(1, 7)) if k in self.draw)


def table(header):
    """[(pagina, x, y, w, h, ox, oy, nombre)] de un atlas generado."""
    rows = re.findall(r"^\s+\{([^}]*)\}, // (\S+)$", (ROOT / "shared" / header).read_text(encoding="utf-8"), re.M)
    return [(*(int(v) for v in re.findall(r"-?\d+", a)), n) for a, n in rows if a.count(",") >= 6]


def timeline(clips, name, hero, rate):
    """Un dibujo por cuadro del clip a su Sample Rate."""
    if name == "ghost":
        return [f"cuphead_ghost_{k:04d}" for k in range(1, GHOST + 1)]
    pink = name == "parry_pink"
    c = clips["anim_player_" + ("parry" if pink else name.format(hero=hero.lower()))]
    keys, out = c["curves"][hero], []
    for k in range(round(c["len"] * rate)):
        out.append([n for t, n in keys if t <= k / rate + 1e-3][-1])
    return [n.replace("_parry_", "_parry_pink_") for n in out] if pink else out


def body(src, clips, old):
    slots, seq, defs = {}, [], []
    for anim in range(max(CLIPS) + 1):
        first, rate = len(seq), RATE.get(anim, 24)
        for name in CLIPS.get(anim, []):
            ch, mm = (timeline(clips, name, h, rate) for h in ("Cuphead", "Mugman"))
            if name == "ghost":
                mm = [src.mugman(n) for n in mm]
            if name.startswith("intro_{"):  # el de Mugman es 3 cuadros mas corto y sigue Idle
                mm += [f"mugman_idle_{k:04d}" for k in range(1, len(ch) - len(mm) + 1)]
            assert len(ch) == len(mm), (name, len(ch), len(mm))
            seq += [slots.setdefault(p, len(slots)) for p in zip(ch, mm)]
        n = len(seq) - first
        defs.append((first, n, n - 1 if anim in ONCE else 2 if anim == 4 else 0, rate))
    # Cuadro de cuphead_atlas para cada dibujo: el mismo o el mas parecido.
    index = {n: i for i, (*_, n) in enumerate(old)}
    as_mm = {src.mugman(n): n for n in index if n.startswith("cuphead_") and "dust" not in n}

    def near(name):
        name = as_mm.get(name, re.sub("mugman_+", "cuphead_", name))
        if name in index:
            return index[name]
        stem, n = re.match(r"(.+?_)(\d+)(?:_mirrored)?$", name).groups()
        n = int(n)
        for a, b, start, count in NEAR:
            if stem == a:
                stem, n = b, start + (n - 1) % count
                break
        if stem == "cuphead_intro_a_" and n > 28:  # la entrada de Mugman sigue hasta el 40
            n = max(20, 56 - n) if n < 36 else 28
        while n > 0 and f"{stem}{n:04d}" not in index:
            n -= 1
        return index.get(f"{stem}{n:04d}", -1)

    lite = [[near(p[h]) for p in slots] for h in (0, 1)]
    idle = src.get("cuphead_idle_0001")
    foot = idle[2] + idle[0].height
    sheets, frames = [], []
    for hero, tag in enumerate(("ch", "mm")):
        items = {}
        for pair in slots:
            name = pair[hero]
            if name in items:
                continue
            items[name] = item(src, name, foot)
        pages = pack_items_multipage(list(items.values()), SIDE, 2)
        for k, page in enumerate(pages):
            used = max(i["ay"] + i["h"] for i in items.values() if i["page"] == k) + 2
            page.crop((0, 0, SIDE, used)).save(ROOT / f"assets/player_body_{tag}_{k}.png", optimize=True)
        sheets.append(len(pages))
        frames.append([items[p[hero]] for p in slots])
    out = ["#pragma once", '#include "atlas_types.h"',
           "// Auto-generado por tools/pack_player_pc.py desde los .anim del jugador. NO editar a mano.", "",
           "// Ids fuera de CUPHEAD_ANIMS y de ANIM_HOLD_*. Mismos valores en core/src/player/animator.rs."]
    out += [f"const int ANIM_{n} = {k};" for k, n in NAMES.items()]
    out += ["", "// `count` dibujos desde PLAYER_SEQ[first]; al acabar vuelve a `back` (count - 1: se queda en el ultimo).",
            "struct PlayerClip", "{", "    uint16_t first;", "    uint8_t count, back, fps;", "};",
            f"static const PlayerClip PLAYER_CLIPS[{len(defs)}] = {{"]
    out += ["    " + " ".join("{%d, %d, %d, %d}," % d for d in defs[i:i + 6]) for i in range(0, len(defs), 6)] + ["};"]
    rows = lambda v: ["    " + ", ".join(map(str, v[i:i + 24])) + "," for i in range(0, len(v), 24)]  # noqa: E731
    out += ["", f"static const uint16_t PLAYER_SEQ[{len(seq)}] = {{", *rows(seq), "};", "",
            "// [Cuphead, Mugman] -> CUPHEAD_FRAMES: el mismo dibujo o el mas parecido que trae cuphead_atlas.",
            f"static const int16_t PLAYER_NEAR[2][{len(slots)}] = {{"]
    for v in lite:
        out += ["    {", *("    " + r for r in rows(v)), "    },"]
    out += ["};", "", "#ifndef __PSP__", f"const int PLAYER_BODY_PAGES[2] = {{{sheets[0]}, {sheets[1]}}};",
            f"const int PLAYER_BODY_MAX_PAGES = {max(sheets)};", "// assets/player_body_{ch,mm}_N.png",
            f"static const SpriteFrame PLAYER_BODY[2][{len(slots)}] = {{"]
    for h in (0, 1):
        out.append("    {")
        out += [f"        {{ {i['page']}, {i['ax']}, {i['ay']}, {i['w']}, {i['h']}, {i['ox']}, {i['oy']} }}, // {i['name']}" for i in frames[h]]
        out.append("    },")
    out += ["};", "#endif", ""]
    (ROOT / "shared/player_clips.h").write_text("\n".join(out), encoding="utf-8", newline="\n")
    print("a pie:", len(slots), "dibujos,", len(seq), "cuadros de clip, paginas", sheets)


def item(src, name, foot=0.0):
    img, x, y = src.get(name)
    return dict(name=name, img=img, w=img.width, h=img.height, ox=round(x), oy=round(y - foot))


def is_cuphead(name):
    return name.startswith(("cuphead_", "plane_cuphead_", "plane_ch_", "player_ch_", "ch_shmup_", "shmup_super_boom_"))


def plane(src):
    items, tables = {}, []
    for header in ("blimp_atlas.h", "blimp_extra_atlas.h"):
        rows = []
        for i, row in enumerate(table(header)):
            if is_cuphead(row[7]):
                it = item(src, src.mugman(row[7]))
                rows.append((i, items.setdefault(it["name"], it)))
        tables.append(rows)
    pages = pack_items_multipage(list(items.values()), SIDE, 2)
    for k, page in enumerate(pages):
        used = max(i["ay"] + i["h"] for i in items.values() if i["page"] == k) + 2
        page.crop((0, 0, SIDE, used)).save(ROOT / f"assets/plane_mm_{k}.png", optimize=True)
    out = ["#pragma once", '#include "atlas_types.h"',
           "// Auto-generado por tools/pack_player_pc.py: Mugman en los cuadros del avion de Cuphead. NO editar a mano.", "",
           f"const int PLANE_MM_PAGES = {len(pages)};", "struct PlaneMmFrame", "{",
           "    uint16_t at; // indice en BLIMP_FRAMES o BLIMP_EXTRA_FRAMES", "    SpriteFrame f;", "};"]
    for name, rows in zip(("PLANE_MM_MAIN", "PLANE_MM_EXTRA"), tables):
        out += ["", f"static const PlaneMmFrame {name}[{len(rows)}] = {{"]
        out += [f"    {{{i}, {{ {t['page']}, {t['ax']}, {t['ay']}, {t['w']}, {t['h']}, {t['ox']}, {t['oy']} }}}}, // {t['name']}" for i, t in rows]
        out.append("};")
    (ROOT / "shared/plane_mm_atlas.h").write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    print("avion:", len(items), "dibujos,", [len(t) for t in tables], "cuadros, paginas", len(pages))


def world(src):
    old, items = Image.open(ROOT / "assets/map_cuphead_atlas.png").convert("RGBA"), {}
    order = []
    for row in map_rows():
        if is_cuphead(row[7]):
            it = item(src, src.mugman(row[7]))
        else:  # polvo y lo demas: igual
            _, x, y, w, h, ox, oy, name = row
            it = dict(name=name, img=old.crop((x, y, x + w, y + h)), w=w, h=h, ox=ox, oy=oy)
        order.append(items.setdefault(it["name"], it))
    pages = pack_items_multipage(list(items.values()), 1024, 2)
    assert len(pages) == 1
    used = max(i["ay"] + i["h"] for i in items.values()) + 2
    pages[0].crop((0, 0, 1024, used)).save(ROOT / "assets/map_mugman_atlas.png", optimize=True)
    out = ["#pragma once", '#include "atlas_types.h"',
           "// Auto-generado por tools/pack_player_pc.py: Mugman en el orden de MAP_CUP_FRAMES. NO editar a mano.", "",
           f"static const SpriteFrame MAP_MM_FRAMES[{len(order)}] = {{"]
    out += [f"    {{ 0, {i['ax']}, {i['ay']}, {i['w']}, {i['h']}, {i['ox']}, {i['oy']} }}, // {i['name']}" for i in order]
    (ROOT / "shared/map_mugman_atlas.h").write_text("\n".join(out + ["};", ""]), encoding="utf-8", newline="\n")
    print("mapa:", len(items), "dibujos de", len(order), "cuadros")


def map_rows():
    text = (ROOT / "shared/worldmap_atlas.h").read_text(encoding="utf-8")
    part = text[text.index("MAP_CUP_FRAMES["):]
    part = part[:part.index("};")]
    for a, n in re.findall(r"^\s+\{([^}]*)\}, // (\S+)$", part, re.M):
        yield (*(int(v) for v in re.findall(r"-?\d+", a)), n)


def main():
    clips = json.loads(Path(sys.argv[2]).read_text())["clips"]
    src = Source(Path(sys.argv[1]))
    body(src, clips, table("cuphead_atlas.h"))
    plane(src)
    world(src)


if __name__ == "__main__":
    main()
