"""Build PSP-only true 1.0x HD override pages for The Devil's blurriest spots:
- Phase 4: P3_HEAD_DEAD (0.59x -> 0.97x) [CRY_START/CRY handled at 1.0x 24Hz by pack_cry.py]
- Phase transitions: P3_HEAD_TRANS_A, P3_HEAD_TRANS_B (0.63x -> 1.0x), P3_HEAD_LINES (0.80x -> 1.0x)
- Blurry attacks:
    * P3_HAND_LOOP, P3_HAND_REL_START, P3_HAND_REL_LOOP (0.48x -> 1.0x)
    * P3_EXPLO_INTRO, P3_EXPLO_LOOP, P3_EXPLO_OUTRO (0.72x -> 1.0x)
    * P3_SWOOP_SPAWN (0.56x -> 1.0x)
    * P1_DRAGON_ATK (0.65x -> up to 506px wide, 2 stacked per page!)
Outputs directly to builds/psp/assets/devil_hd_v1_*.gu and writes platforms/psp/devil_hd_tiles.inc.
"""
from functools import lru_cache
from pathlib import Path
import re
import struct
import numpy as np
from PIL import Image

from pack import HERE, SOURCE, encode_gu

OUT = HERE.parents[1] / "builds" / "psp" / "assets"
PAD = 3
Z_P1 = 0.375
Z_P3 = 0.375 * 0.811  # exact P2-P4 camera zoom * PSP screen ratio

TARGETS_P1 = ("P1_DRAGON_ATK",)
# Note: P3_HEAD_TRANS_A (base 0.95x) and P3_HEAD_LINES (base 0.99x) are already crisp in RAM devil.lz4.
TARGETS_P3 = (
    "P3_HEAD_DEAD",
    "P3_HEAD_TRANS_B",
    "P3_HAND_LOOP", "P3_HAND_REL_START", "P3_HAND_REL_LOOP",
    "P3_EXPLO_INTRO", "P3_EXPLO_LOOP", "P3_EXPLO_OUTRO",
    "P3_SWOOP_SPAWN",
)


@lru_cache(maxsize=12)
def load_qoi(phase, page):
    with Image.open(SOURCE / f"devil_p{phase}_atlas_{page}.qoi") as im:
        return im.convert("RGBA")


def parse_atlas(phase):
    text = (HERE.parents[1] / f"shared/devil_p{phase}_atlas.h").read_text(encoding="utf-8")
    frames = [
        list(map(int, re.findall(r"-?\d+", r.split("//")[0])))
        for r in text.split("_FRAMES[", 1)[1].split("};", 1)[0].splitlines()
        if "//" in r
    ]
    anims = [
        (int(a), int(b), name)
        for a, b, name in re.findall(r"\{\s*(\d+),\s*(\d+),[^\n]+// DEVIL_(\w+)", text)
    ]
    return frames, anims


def shelf_pack(items):
    """Group-aware shelf packer into 512x512 RGBA pages with 3px edge padding."""
    items = sorted(items, key=lambda it: (it["group"], -it["th"], -it["tw"]))
    pages = []
    placed = []
    x = y = line = 512
    cur_group = None
    for it in items:
        tw, th = it["tw"], it["th"]
        bw, bh = tw + 2 * PAD, th + 2 * PAD
        if it["group"] != cur_group:
            pages.append(Image.new("RGBA", (512, 512), (0, 0, 0, 0)))
            x = y = line = 0
            cur_group = it["group"]
        if x + bw > 512:
            x = 0
            y += line
            line = 0
        if y + bh > 512:
            pages.append(Image.new("RGBA", (512, 512), (0, 0, 0, 0)))
            x = y = line = 0
        tile = it["img"].resize((tw, th), Image.Resampling.LANCZOS)
        padded = np.pad(np.asarray(tile), ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge")
        pages[-1].paste(Image.fromarray(padded), (x, y))
        placed.append((it, len(pages), x + PAD, y + PAD, tw, th))
        x += bw
        line = max(line, bh)
    return pages, placed


def build(out=OUT):
    out.mkdir(parents=True, exist_ok=True)
    items = []
    seen = {}
    mappings = {1: None, 3: None}

    for phase, wanted, zoom in ((1, TARGETS_P1, Z_P1), (3, TARGETS_P3, Z_P3)):
        frames, anims = parse_atlas(phase)
        mappings[phase] = [(0, 0, 0, 0, 0)] * len(frames)
        for start, count, name in anims:
            if name not in wanted:
                continue
            group = (
                "dead" if name == "P3_HEAD_DEAD"
                else "trans" if name in ("P3_HEAD_TRANS_A", "P3_HEAD_TRANS_B", "P3_HEAD_LINES")
                else "hands" if name.startswith("P3_HAND_")
                else "explo" if name.startswith("P3_EXPLO_")
                else "swoop" if name == "P3_SWOOP_SPAWN"
                else "dragon"
            )
            for idx in range(start, start + count):
                p, u, v, w, h, dw, dh, _, _ = frames[idx]
                key = (phase, p, u, v, w, h)
                if key in seen:
                    items[seen[key]]["refs"].append((phase, idx))
                    continue
                tw = max(1, round(dw * zoom))
                th = max(1, round(dh * zoom))
                # Cap proportionally at 250px (matching head_v2 2x2 packing) to cut ms0:/ I/O ~4x
                # while keeping every remaining clip sharper than its base atlas.
                if tw > 250 or th > 250:
                    s = min(250.0 / tw, 250.0 / th)
                    tw = max(1, round(tw * s))
                    th = max(1, round(th * s))
                src = load_qoi(phase, p)
                assert u + w <= src.width and v + h <= src.height
                crop = src.crop((u, v, u + w, v + h))
                seen[key] = len(items)
                items.append({
                    "group": group,
                    "name": f"p{phase}_{name}_{idx}",
                    "tw": tw, "th": th,
                    "img": crop,
                    "refs": [(phase, idx)],
                })

    pages, placed = shelf_pack(items)
    for it, page1, x, y, w, h in placed:
        for phase, idx in it["refs"]:
            mappings[phase][idx] = (page1, x, y, w, h)

    for i, im in enumerate(pages):
        path = out / f"devil_hd_v1_{i}.gu"
        encode_gu(im, path)
        data = path.read_bytes()
        assert len(data) == 263184 and struct.unpack_from("<4s4H", data) == (b"GU01", 512, 512, 512, 512)
        palette = np.frombuffer(data[16:1040], np.uint8).reshape(256, 4)
        indices = np.frombuffer(data[1040:], np.uint8).reshape(64, 32, 8, 16).transpose(0, 2, 1, 3).reshape(512, 512)
        alpha = palette[indices, 3].astype(float)
        orig_a = np.asarray(im)[:, :, 3].astype(float)
        for it, page1, x, y, w, h in placed:
            if page1 != i + 1:
                continue
            err = float(np.abs(alpha[y:y + h, x:x + w] - orig_a[y:y + h, x:x + w]).mean())
            if err >= 8.0:
                print(f"  WARN alpha err={err:.1f} on {it['name']}, keeping fallback")
                for phase, idx in it["refs"]:
                    mappings[phase][idx] = (0, 0, 0, 0, 0)

    for stale in out.glob("devil_hd_v1_*.gu"):
        m = re.match(r"devil_hd_v1_(\d+)\.gu$", stale.name)
        if m and int(m.group(1)) >= len(pages):
            stale.unlink()

    lines = [
        "// Generated by pack_devil_hd.py",
        f"static constexpr int devilHdPages = {len(pages)};",
        "static constexpr AttackTile devilHd1[] = {",
    ]
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in mappings[1])
    lines.append("};")
    lines.append("static constexpr AttackTile devilHd3[] = {")
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in mappings[3])
    lines.append("};")
    (HERE / "devil_hd_tiles.inc").write_text("\n".join(lines) + "\n", encoding="utf-8")

    by_grp = {}
    for it, p1, *_ in placed:
        by_grp.setdefault(it["group"], set()).add(p1)
    print(f"devil_hd_v1: {len(pages)} pages ({len(pages)*256/1024:.2f} MB) | " + ", ".join(f"{k}={len(v)}p" for k, v in sorted(by_grp.items())))


if __name__ == "__main__":
    build()
