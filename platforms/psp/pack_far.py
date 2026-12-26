"""Lighter copies of the distant scenery: Forest Follies, Treetop Trouble, The Devil.

    python platforms/psp/pack_far.py [assets folder ...]

The farther a layer is (parallax factor in *_atlas.h, 1 = glued to the sky,
0 = where the player stands), the fewer texels it gets per screen pixel. The
playable plane, the foreground, enemies and masks keep their sheets. Writes
isle_detail_6.bin and isle_detail_7.bin, the same IBQ1 format as the HD banks,
from the sheets of forest.lz4 and tree.lz4 in that folder. For The Devil it writes
devil_far_v1_N.gu from the devil_bghq_v1 sheets: the ten layers of hell use two
sheets instead of eight, and the throne room two instead of three. Only the
volcanoes on the horizon change there: floor, columns, fire and bosses do not. Without these
files, or with "Fondos lejanos: Completos", everything is drawn as before.
"""
from pathlib import Path
import re
import struct
import sys
import lz4.block
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
LEVELS = {6: ("forest", "FOREST", 10), 7: ("tree", "TREE", 11)}  # Group: tag_isle_sprite.
SHEET = .25  # Texels per source pixel in the normal sheets.
STEPS = ((.75, .42), (.5, .5), (.25, .6))  # (at least this far, texels per screen pixel)


def linear(raw, width, height):
    blocks = np.frombuffer(raw, np.uint8).reshape(height // 8, width // 16, 8, 16)
    return blocks.transpose(0, 2, 1, 3).reshape(height, width)


def table(text, pattern):
    body = re.search(pattern + r"\[[^\]]*\]\s*=\s*\{(.*?)\n\};", text, re.S).group(1)
    return [[float(v) for v in re.findall(r"-?\d+(?:\.\d+)?", row.split("}")[0])] for row in body.split("\n") if "{" in row]


def pages(path, name):
    data = path.read_bytes()
    out = {}
    for i in range(struct.unpack_from("<I", data, 4)[0]):
        key, head, start, size = struct.unpack_from("<64s16sII", data, 8 + 88 * i)
        match = re.fullmatch(rf"assets/{name}_atlas_(\d+)\.gu", key.rstrip(b"\0").decode())
        if match:
            w, h, tw, th = struct.unpack_from("<4H", head, 4)
            pal = np.frombuffer(data[start:start+1024], np.uint8).reshape(256, 4)
            raw = lz4.block.decompress(data[start+1024:start+size], uncompressed_size=tw * th)
            out[int(match[1])] = (pal[linear(raw, tw, th)], tw / w, th / h)
    return out


def shrink(image, box, size):
    """Resize with premultiplied alpha, so clear paper does not bleed in."""
    x, y, w, h = box
    part = image[y:y+h, x:x+w].astype(np.float32)
    part[..., :3] *= part[..., 3:] / 255
    planes = [np.asarray(Image.fromarray(part[..., c]).resize(size, Image.Resampling.BOX)) for c in range(4)]
    out = np.stack(planes, -1)
    out[..., :3] *= 255 / np.maximum(out[..., 3:], 1)
    return np.clip(out + .5, 0, 255).astype(np.uint8)


def encode(image):
    q = Image.fromarray(image).quantize(256, method=Image.Quantize.FASTOCTREE)
    pal = bytes(q.getpalette("RGBA")).ljust(1024, b"\0")
    data = np.asarray(q).reshape(64, 8, 32, 16).transpose(0, 2, 1, 3).tobytes()
    return pal + lz4.block.compress(data, mode="high_compression", compression=12, store_size=False)


# The Devil. Two sheets of the throne room: (sprite, width, height, x, y). Only the
# volcanoes on the horizon (and a little, the lava on them) lose detail.
THRONE = [[("BG_PILLARS", 506, 298, 0, 0), ("BG_PILLARS_TOP", 506, 138, 0, 304)],
          [("BG_FOREGROUND", 506, 287, 0, 0), ("BG_CHAIR", 166, 213, 0, 293), ("BG_VOLCANOS", 240, 127, 174, 367),
           ("BG_HOLE_MASK", 68, 23, 420, 461)]]
for k in range(8):
    THRONE[k // 6].append((f"BG_LAVA_1_{2 * k + 1:02d}", 79, 41, *((85 * k, 448) if k < 6 else (420, 367 + 47 * (k - 6)))))
    THRONE[1].append((f"BG_LAVA_2_{2 * k + 1:02d}", 52, 30, 174 + 58 * (k % 5), 293 + 36 * (k // 5)))
# Two sheets of hell, two columns each.
HELL = [[(("FANCY_GHOST", 232), ("SMALL_WHISPS", 204), ("MIST_1", 51)), (("GHOSTS", 253), ("SKELETONS", 175), ("MIST_2", 51))],
        [(("BIG_WHISPS_1", 201), ("SMOKE", 145), ("FAR_BACK", 131)), (("BIG_WHISPS_2", 213),)]]


def devil(folder):
    from pack import encode_gu
    tables = {}
    for name in ("Bg1Hq", "Bg2Hq"):
        body = re.search(rf"devil{name}\[\] = \{{(.*?)\n\}};", (HERE / "devil_bg_tiles.inc").read_text(), re.S).group(1)
        tables[name] = [tuple(map(int, re.findall(r"\d+", row))) for row in body.split("\n") if "{" in row]
    ids = {}
    for header in ("devil_bg_atlas.h", "devil_bg2_atlas.h"):
        text = (HERE.parents[1] / "shared" / header).read_text(encoding="utf8")
        ids.update((k, int(v)) for k, v in re.findall(r"DEVIL_(BG2?_\w+) = (\d+),", text))

    def sheet(page):
        data = (folder / f"devil_bghq_v1_{page - 1}.gu").read_bytes()
        return np.frombuffer(data[16:1040], np.uint8).reshape(256, 4)[linear(data[1040:], 512, 512)]

    layout = list(THRONE)
    for columns in HELL:
        rows = []
        for i, column in enumerate(columns):
            y = 0
            for name, height in column:
                rows.append(("BG2_P2_" + name, 200 if name == "GHOSTS" else 250, height, 256 * i, y))
                y += height + 6
        layout.append(rows)
    far = {"Bg1Hq": [(0,) * 5] * len(tables["Bg1Hq"]), "Bg2Hq": [(0,) * 5] * len(tables["Bg2Hq"])}
    for number, rows in enumerate(layout):
        out = np.zeros((512, 512, 4), np.uint8)
        for name, w, h, x, y in rows:
            table = "Bg2Hq" if name.startswith("BG2") else "Bg1Hq"
            page, *box = tables[table][ids[name]]
            tile = np.pad(shrink(sheet(page), box, (w, h)), ((3, 3), (3, 3), (0, 0)), mode="edge")
            assert y + h + 6 <= 512 and x + w + 6 <= 512, name
            out[y:y+h+6, x:x+w+6] = tile
            far[table][ids[name]] = (number + 1, x + 3, y + 3, w, h)
        encode_gu(Image.fromarray(out), folder / f"devil_far_v1_{number}.gu")
    lines = ["// Generated by pack_far.py", f"static constexpr int devilFarPages = {len(layout)};"]
    for table, name in (("Bg1Hq", "devilBg1Far"), ("Bg2Hq", "devilBg2Far")):
        lines += [f"static constexpr AttackTile {name}[] = {{", *("    {" + ",".join(map(str, r)) + "}," for r in far[table]), "};"]
    (HERE / "devil_far_tiles.inc").write_text("\n".join(lines) + "\n")
    print("devil", len(layout), "hojas")


def zoom(name):
    text = (HERE.parents[1] / f"shared/render_{name}.cpp").read_text(encoding="utf8")
    return float(re.search(name.upper() + r"_ZOOM = ([\d.]+)f", text)[1])


def build(folder):
    folder = Path(folder)
    for level, (name, prefix, group) in LEVELS.items():
        if not (folder / f"{name}.lz4").is_file():
            continue
        text = (HERE.parents[1] / f"shared/{name}_atlas.h").read_text(encoding="utf8")
        sprites, decor = table(text, prefix + "_SPRITES"), table(text, prefix + "_DECOR")
        far, scale, masked = {}, {}, set()
        for d in decor:
            s = int(d[0])
            far[s] = min(far.get(s, 9), d[3])
            scale[s] = max(scale.get(s, 0), abs(d[5]), abs(d[6]))
            if len(d) > 15 and d[15]:
                masked.add(s)
        source, panel, items = pages(folder / f"{name}.lz4", name), zoom(name) * 480 / 1280, []
        for s, depth in far.items():
            step = next((t for limit, t in STEPS if depth >= limit), None)
            if step is None or s in masked:
                continue
            p, x, y, w, h = map(int, sprites[s][:5])
            texels = step * panel * scale[s]
            if texels > SHEET * .85:
                continue  # Already about that light.
            image, us, vs = source[p]
            x0, y0 = round(x * us), round(y * vs)
            x1, y1 = min(image.shape[1], round((x + w) * us)), min(image.shape[0], round((y + h) * vs))
            size = max(1, min(508, round(w * texels))), max(1, min(508, round(h * texels)))
            items.append(((group * 256 + p, x, y, w, h), shrink(image, (x0, y0, x1 - x0, y1 - y0), size), depth, texels / panel / scale[s]))
        sheets, shelves, rows = [], [], []
        for key, tile, depth, density in sorted(items, key=lambda i: -i[1].shape[0]):
            h, w = tile.shape[:2]
            for shelf in shelves:
                if h + 4 <= shelf[3] and shelf[1] + w + 4 <= 512:
                    break
            else:
                last = shelves[-1] if shelves else None
                if not last or last[2] + last[3] + h + 4 > 512:
                    sheets.append(np.zeros((512, 512, 4), np.uint8))
                    shelf = [len(sheets) - 1, 0, 0, h + 4]
                else:
                    shelf = [last[0], 0, last[2] + last[3], h + 4]
                shelves.append(shelf)
            sheet, u, v, _ = shelf
            sheets[sheet][v:v+h+4, u:u+w+4] = np.pad(tile, ((2, 2), (2, 2), (0, 0)), mode="edge")
            shelf[1] += w + 4
            rows.append((*key, sheet, u + 2, v + 2, w, h))
            print(f"  {name} hoja {key[0] & 255} {key[3]}x{key[4]} distancia {depth:.2f}: {w}x{h}, {density:.2f} texeles por pixel")
        blobs = [encode(s) for s in sheets]
        raw = struct.pack("<4sIII", b"IBQ1", level, len(rows), len(blobs))
        raw += b"".join(struct.pack("<10H", *r) for r in sorted(rows))
        raw += b"".join(struct.pack("<I", len(b)) for b in blobs) + b"".join(blobs)
        (folder / f"isle_detail_{level}.bin").write_bytes(raw)
        print(name, len(rows), "sprites,", len(blobs), "hojas,", len(raw), "bytes", flush=True)
    if (folder / "devil_bghq_v1_0.gu").is_file():
        devil(folder)


if __name__ == "__main__":
    for item in sys.argv[1:] or [HERE.parents[1] / "builds/psp/assets"]:
        build(item)
