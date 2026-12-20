"""Build PSP-only 1x detail pages for prominent Devil props & transition head clips:
- P1: HOLE_FRONT, HOLE_BACK, GO_SIGN
- P3: HEAD_BODY (neck), PLAT_A..E, SWOOP_IDLE, HEAD_TRANS_A, HEAD_TRANS_B
Outputs directly to builds/psp/assets/devil_props_v1_*.gu and writes platforms/psp/devil_props_tiles.inc.
"""
from functools import lru_cache
from pathlib import Path
import re
import struct
import numpy as np
from PIL import Image

from pack import HERE, SOURCE, encode_gu

OUT = HERE.parents[1] / "builds" / "psp" / "assets"
TARGETS_P1 = ("P1_HOLE_FRONT", "P1_HOLE_BACK", "P1_GO_SIGN")
TARGETS_P3 = (
    "P3_HEAD_BODY",
    "P3_PLAT_A", "P3_PLAT_B", "P3_PLAT_C", "P3_PLAT_D", "P3_PLAT_E",
    "P3_SWOOP_IDLE",
    "P3_HEAD_TRANS_A", "P3_HEAD_TRANS_B",
)
PAD = 3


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
    """Simple deterministic shelf packer into 512x512 RGBA pages with 3px edge padding."""
    # Sort tallest first so persistent props pack tightly together (fewest pages).
    items = sorted(items, key=lambda it: (it["group"], -it["th"], -it["tw"]))
    pages = []
    placed = []
    x = y = line = 512
    cur_group = -1
    for it in items:
        tw, th = it["tw"], it["th"]
        bw, bh = tw + 2 * PAD, th + 2 * PAD
        if it["group"] != cur_group:
            # Separate always-resident props (group 0) from transition-only head clips (group 1).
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
    seen_frames = {}
    mappings = {1: None, 3: None}

    for phase, wanted in ((1, TARGETS_P1), (3, TARGETS_P3)):
        frames, anims = parse_atlas(phase)
        mappings[phase] = [(0, 0, 0, 0, 0)] * len(frames)
        for start, count, name in anims:
            if name not in wanted:
                continue
            is_trans = name in ("P3_HEAD_TRANS_A", "P3_HEAD_TRANS_B")
            for idx in range(start, start + count):
                p, u, v, w, h, dw, dh, _, _ = frames[idx]
                key = (phase, p, u, v, w, h)
                if key in seen_frames:
                    items[seen_frames[key]]["refs"].append((phase, idx))
                    continue
                if is_trans:
                    # Match head_v2 crispness (~250px max dim, 4 frames per 512 page)
                    scale = min(250.0 / max(1, max(dw * 0.375, dh * 0.375)), 0.375)
                    # Actually target ~200-248px max so 4 frames fit neatly per page
                    max_d = max(dw, dh)
                    tw = max(1, min(248, round(dw * 248.0 / max_d)))
                    th = max(1, min(248, round(dh * 248.0 / max_d)))
                else:
                    tw = max(1, min(506, round(dw * 0.375)))
                    th = max(1, min(506, round(dh * 0.375)))
                src = load_qoi(phase, p)
                assert u + w <= src.width and v + h <= src.height
                # Only pack if sharper than base 512x512 atlas
                bw = w * 512.0 / src.width
                bh = h * 512.0 / src.height
                if max(tw / max(1.0, bw), th / max(1.0, bh)) < 1.08:
                    continue
                crop = src.crop((u, v, u + w, v + h))
                seen_frames[key] = len(items)
                items.append({
                    "group": 1 if is_trans else 0,
                    "name": f"p{phase}_{name}_{idx}",
                    "tw": tw, "th": th,
                    "img": crop,
                    "refs": [(phase, idx)],
                })

    pages, placed = shelf_pack(items)
    for it, page1, x, y, w, h in placed:
        for phase, idx in it["refs"]:
            mappings[phase][idx] = (page1, x, y, w, h)

    # Encode and verify GU01 + alpha fidelity
    for i, im in enumerate(pages):
        path = out / f"devil_props_v1_{i}.gu"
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
                print(f"  WARN alpha err={err:.1f} on {it['name']}, keeping base")
                for phase, idx in it["refs"]:
                    mappings[phase][idx] = (0, 0, 0, 0, 0)

    # Remove stale pages from previous runs
    for stale in out.glob("devil_props_v1_*.gu"):
        m = re.match(r"devil_props_v1_(\d+)\.gu$", stale.name)
        if m and int(m.group(1)) >= len(pages):
            stale.unlink()

    # Compact sparse table: only emit entries for targeted anims!
    lines = [
        "// Generated by pack_devil_props.py",
        f"static constexpr int devilPropsPages = {len(pages)};",
        "static constexpr AttackTile devilProps1[] = {",
    ]
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in mappings[1])
    lines.append("};")
    lines.append("static constexpr AttackTile devilProps3[] = {")
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in mappings[3])
    lines.append("};")
    (HERE / "devil_props_tiles.inc").write_text("\n".join(lines) + "\n", encoding="utf-8")

    g0 = sum(1 for it, p1, *_ in placed if it["group"] == 0)
    g1 = sum(1 for it, p1, *_ in placed if it["group"] == 1)
    p0_max = max((p1 for it, p1, *_ in placed if it["group"] == 0), default=0)
    print(f"devil_props_v1: {len(pages)} pages ({len(pages)*256} KiB) | persistent props={g0} ({p0_max} pages), trans={g1} ({len(pages)-p0_max} pages)")


if __name__ == "__main__":
    build()
