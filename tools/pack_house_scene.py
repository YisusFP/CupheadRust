"""Casa de la tetera y Power_Up del jugador, sacados del proyecto de Unity.

  python3 tools/pack_house_scene.py <Assets de Unity> [carpeta de sprites ya recortados]

Escribe assets/house_bg.png y house_fg.png (con el margen que barre la camara), las hojas house_kettle_*,
house_power_{ch,mm}_*, mausoleum_beam_0 y mausoleum_burst, y shared/house_scene_atlas.h. Las hojas miden como mucho 1400 px: en
la PSP bajan a 512 y siguen a un punto de textura por pixel.
"""
import json
import re
import struct
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
PAGE = 1400
CLIPS = ["idle", "talking_loop_a", "talking_loop_b", "talking_trans_ab", "talking_trans_ba", "bottle", "bottle_boil",
         "bottle_drink"]  # En el orden de HOUSE_EK_* (core/src/intro/consts.rs)
NAMES = ["IDLE", "TALK_A", "TALK_B", "AB", "BA", "BOTTLE", "BOIL", "DRINK"]
GLOW = "ek_bg_fireplace_glow"
LENGTH = [16, 40, 46, 5, 5, 24, 5, 15]


class Unity:
    """Sprites recortados con su malla: los atlas del juego encajan vecinos dentro del mismo rectangulo."""

    def __init__(self, assets, cache=None):
        self.assets = Path(assets) if assets else None
        self.cache = Path(cache) if cache else None
        self.info = json.loads((self.cache / "info.json").read_text())[1] if cache else {}
        self.clips = json.loads((self.cache / "info.json").read_text())[0] if cache else {}
        self.poses = json.loads((self.cache / "ori.json").read_text()) if cache else {}
        self.names, self.tex = {}, {}
        if not cache:
            guid = lambda p: re.search(r"guid: (\w+)", p.read_text(errors="ignore"))[1]
            self.names = {guid(p): p.name[:-11] for p in (self.assets / "Sprite").glob("*.asset.meta")}
            self.tex = {guid(p): p.with_suffix("") for p in (self.assets / "Texture2D").glob("*.png.meta")}

    def clip(self, name):
        if name in self.clips:
            return self.clips[name]["c"]
        text = (self.assets / f"AnimationClip/{name}.anim").read_text()
        text = text[text.index("m_PPtrCurves"):text.index("m_SampleRate")]
        out = {}
        for c in re.split(r"\n  - curve:", text)[1:]:
            keys = re.findall(r"time: ([\d.eE-]+)\s+value: \{fileID: -?\d+(?:, guid: (\w+))?", c)
            out[re.search(r"\n    path: ?(.*)", c)[1]] = [(round(float(t) * 24), self.names.get(g)) for t, g in keys]
        return out

    def sprite(self, name):
        """(imagen, ox, oy): esquina superior izquierda respecto al pivote, con y hacia abajo."""
        if self.cache:
            i = self.poses[name]
            im, left, top_y, flip_x, flip_y = Image.open(self.cache / f"{name}.png"), i["x0"], i["y1"], *i["f"][1:]
        else:
            t = (self.assets / f"Sprite/{name}.asset").read_text()
            box = lambda k: [float(v) for v in re.search(
                k + r":\s*(?:serializedVersion: \d+\s*)?x: (\S+)\s*y: (\S+)\s*width: (\S+)\s*height: (\S+)", t).groups()]
            tr = box("textureRect")
            sheet = Image.open(self.tex[re.search(r"texture: \{fileID: \d+, guid: (\w+)", t)[1]]).convert("RGBA")
            x, y, w, h = map(round, tr)
            top = sheet.height - y - h
            raw = re.search(r"m_IndexBuffer: (\w+)", t)[1]
            index = struct.unpack(f"<{len(raw) // 4}H", bytes.fromhex(raw))
            data = bytes.fromhex(re.search(r"_typelessdata: (\w+)", t)[1])
            step = len(data) // int(re.search(r"m_VertexCount: (\d+)", t)[1])
            uv = [struct.unpack_from("<2f", data, o + step - 8) for o in range(0, len(data), step)]
            pos = [struct.unpack_from("<2f", data, o) for o in range(0, len(data), step)]
            left, top_y = min(p[0] for p in pos), max(p[1] for p in pos)
            # El atlas guarda algunos volteados: se ve en hacia donde crece uv respecto a la posicion.
            grows = lambda k: uv[max(range(len(pos)), key=lambda j: pos[j][k])][k] > uv[min(range(len(pos)), key=lambda j: pos[j][k])][k]
            flip_x, flip_y = not grows(0), not grows(1)
            pts = [((u * sheet.width - x) * 4, ((1 - v) * sheet.height - top) * 4) for u, v in uv]
            mask = Image.new("L", (w * 4, h * 4))
            for k in range(0, len(index), 3):
                ImageDraw.Draw(mask).polygon([pts[j] for j in index[k:k + 3]], fill=255)
            mask = mask.resize((w, h), Image.Resampling.BOX).point(lambda a: 255 if a > 40 else 0)
            im = sheet.crop((x, top, x + w, top + h))
            im.putalpha(ImageChops.multiply(im.getchannel("A"), mask))
        if flip_x:
            im = im.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        if flip_y:
            im = im.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
        ox, oy = left, -top_y
        a, b, c, d = im.getchannel("A").point(lambda v: 255 if v > 4 else 0).getbbox() or (0, 0, 1, 1)
        return im.crop((a, b, c, d)), round(ox + a), round(oy + b)


def pack(names, unity, scale=1.0):
    from atlas_packer import pack_items_multipage
    items = []
    for n in names:
        im, ox, oy = unity.sprite(n)
        if scale != 1.0:
            im = im.resize((max(1, round(im.width * scale)), max(1, round(im.height * scale))), Image.Resampling.LANCZOS)
            ox, oy = round(ox * scale), round(oy * scale)
        items.append(dict(name=n, img=im, w=im.width, h=im.height, ox=ox, oy=oy))
    pages = pack_items_multipage(items, PAGE, 4)
    if pages[-1].size != (PAGE, PAGE):  # el empaquetador encoge la cola a potencias de 2
        full = Image.new("RGBA", (PAGE, PAGE))
        full.paste(pages[-1], (0, 0))
        pages[-1] = full
    return pages, {i["name"]: i for i in items}


def fill(keys, length):
    """Un nombre por cuadro de 24 fps."""
    out = [None] * length
    for (a, n), (b, _) in zip(keys, keys[1:] + [(length, None)]):
        for f in range(a, min(b, length)):
            out[f] = n
    return out


def main():
    unity = Unity(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None)
    out = ROOT / "assets"
    out.mkdir(exist_ok=True)

    # Fondo: la camara barre +-40 px; el primer plano se mueve con ella -0.3 (ParallaxLayer Comparative): +-52.
    def canvas(width, layers):
        im = Image.new("RGBA", (width, 720))
        for name, x, y in layers:
            s, ox, oy = unity.sprite(name)
            at = (round(width / 2 + x + ox), round(360 - y + oy))
            layer = Image.new("RGBA", im.size)
            layer.paste(s, at)
            im = Image.alpha_composite(im, layer)
        return im
    canvas(1360, [("ek_bg_main", -72.91, -25.0)]).convert("RGB").save(out / "house_bg.png", optimize=True)
    canvas(1384, [("ek_bg_chair", -379.91, -289.0), ("ek_bg_couch", 414.0, -255.0),
                  ("ek_bg_vignette", -67.0, -19.0)]).save(out / "house_fg.png", optimize=True)

    lines = ["#pragma once", "// Generado por tools/pack_house_scene.py", '#include "atlas_types.h"', "#include <cstdint>", ""]

    def frames(label, order, items, scale=1.0):
        lines.append(f"static const SpriteFrame {label}[{len(order)}] = {{")
        for n in order:
            i = items[n]
            lines.append(f"    {{ {i['page']}, {i['ax']}, {i['ay']}, {i['w']}, {i['h']}, {i['ox']}, {i['oy']} }}, // {n}")
        lines.extend(["};", ""])

    def table(label, rows):
        width = max(map(len, rows))
        lines.append(f"static const int16_t {label}[{len(rows)}][{width}] = {{")
        for r in rows:
            lines.append("    {" + ",".join(map(str, r + [-1] * (width - len(r)))) + "},")
        lines.extend(["};", ""])

    # La tetera, la botella, el vapor y las tres tandas de notas del fonografo.
    tracks = {p: [] for p in ("", "Bottle", "Steam")}
    for name, length in zip(CLIPS, LENGTH):
        curves = unity.clip("anim_level_house_elder_kettle_" + name)
        for p, rows in tracks.items():
            rows.append(fill(curves[p], length) if p in curves else [None] * length)
    notes = [[n for _, n in unity.clip(f"anim_elder_kettle_music_notes_{k}")[""]] for k in (1, 2, 3)]
    order = sorted({n for rows in [*tracks.values(), notes] for r in rows for n in r if n} | {GLOW})
    pages, items = pack(order, unity)
    for i, im in enumerate(pages):
        im.save(out / f"house_kettle_{i}.png", optimize=True)
    lines.append(f"static const int HOUSE_KETTLE_PAGES = {len(pages)};")
    frames("HOUSE_KETTLE_FRAMES", order, items)
    index = {n: k for k, n in enumerate(order)}
    lines.append(f"static const int HOUSE_GLOW_FRAME = {index[GLOW]};")
    ids = lambda rows: [[index.get(n, -1) for n in r] for r in rows]
    lines.append("// Un indice por cuadro (24 por segundo) de cada clip HOUSE_EK_*: " + ", ".join(NAMES))
    lines.append("static const int HOUSE_CLIP_LEN[8] = {" + ", ".join(map(str, LENGTH)) + "};")
    table("HOUSE_CLIP_KETTLE", ids(tracks[""]))
    table("HOUSE_CLIP_BOTTLE", ids(tracks["Bottle"]))
    table("HOUSE_CLIP_STEAM", ids(tracks["Steam"]))
    table("HOUSE_CLIP_NOTES", ids(notes))

    # Power_Up: los dos hermanos comparten tiempos. La version del caliz alterna cuadros con destello (_super).
    runs = {k: [fill(unity.clip("anim_player_powerup" + v)[who], 69) for v in ("", "_super")]
            for k, who in (("ch", "Cuphead"), ("mm", "Mugman"))}
    count = 0
    for who, rows in runs.items():
        order = sorted({n for r in rows for n in r if n})
        pages, items = pack(order, unity)
        count = max(count, len(pages))
        for i, im in enumerate(pages):
            im.save(out / f"house_power_{who}_{i}.png", optimize=True)
        frames(f"POWER_UP_{who.upper()}", order, items)
        index = {n: k for k, n in enumerate(order)}
        table(f"POWER_UP_{who.upper()}_CLIP", [[index.get(n, -1) for n in r] for r in rows])
    lines.append(f"static const int POWER_UP_PAGES = {count};")
    lines.append("static const int POWER_UP_LEN = 69;")
    lines.append("")

    order = [f"legendary_ghost_down_beam_{k:04d}" for k in range(1, 37)]
    pages, items = pack(order, unity, 0.62)
    for i, im in enumerate(pages):
        im.save(out / f"mausoleum_beam_{i}.png", optimize=True)
    lines.append(f"static const int CHALICE_BEAM_PAGES = {len(pages)};")
    lines.append("static const float CHALICE_BEAM_SCALE = 0.62f; // Tamano de la hoja frente al del juego.")
    frames("CHALICE_BEAM", order, items)
    # Chalice_Burst_Effect: OnBurst de anim_player_powerup_super. La capa de atras empieza dos cuadros despues.
    order = [f"legendary_ghost_down_burst_front_{k:04d}" for k in range(1, 15)]
    order += [f"legendary_ghost_down_burst_back_{k:04d}" for k in range(3, 15)]
    pages, items = pack(order, unity)
    assert len(pages) == 1
    pages[0].save(out / "mausoleum_burst.png", optimize=True)
    frames("CHALICE_BURST", order, items)
    (ROOT / "shared/house_scene_atlas.h").write_text("\n".join(lines))
    print({p.name: Image.open(p).size for p in sorted(out.glob("house_*.png")) + sorted(out.glob("mausoleum_*.png"))})


if __name__ == "__main__":
    main()
