"""Build PSP-only sharp background detail pages for The Devil:
- devil_bg (Throne room + Firewalls):
    Eliminates Firewall 0.53x <-> 0.84x popping and boosts throne BG from 0.67-0.76x -> 0.90-1.00x
    while keeping only 3 active pages during P1 throne gameplay (2 more stream on hole_open).
- devil_bg2 (Hell BG P2-P4 + Cave transition):
    Boosts P2_MIST_1 (0.27x -> ~0.32-0.5x), FAR_BACK/WHISPS/SKELETONS/GHOSTS (0.42-0.45x -> ~0.65-0.85x),
    keeping P2-P4 page count compact (8 pages instead of 18) so the PSP cache never thrashes.
Outputs directly to builds/psp/assets/devil_bghq_v1_*.gu and writes platforms/psp/devil_bg_tiles.inc.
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


@lru_cache(maxsize=12)
def load_qoi(prefix, page):
    with Image.open(SOURCE / f"{prefix}_atlas_{page}.qoi") as im:
        return im.convert("RGBA")


def parse_bg_header(header_name, prefix):
    text = (HERE.parents[1] / f"shared/{header_name}").read_text(encoding="utf-8")
    enum_rows = re.findall(r"\s+(DEVIL_BG2?_\w+) = (\d+),", text)
    data_rows = re.findall(
        r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*([-\d.]+)f,\s*([-\d.]+)f,\s*([-\d.]+)f,\s*([-\d.]+)f\s*\}, // (\S+)",
        text,
    )
    assert len(enum_rows) == len(data_rows), (len(enum_rows), len(data_rows))
    out = {}
    for (name, idx), r in zip(enum_rows, data_rows):
        p, sx, sy, sw, sh = map(int, r[:5])
        dw, dh = float(r[5]), float(r[6])
        out[name] = {
            "id": int(idx), "prefix": prefix,
            "p": p, "sx": sx, "sy": sy, "sw": sw, "sh": sh,
            "dw": dw, "dh": dh, "src": r[9],
        }
    return out, len(enum_rows)


def place_page(pages, info, tw, th, x, y):
    bw, bh = tw + 2 * PAD, th + 2 * PAD
    assert x >= 0 and y >= 0 and x + bw <= 512 and y + bh <= 512, (info["src"], tw, th, x, y)
    im = load_qoi(info["prefix"], info["p"]).crop(
        (info["sx"], info["sy"], info["sx"] + info["sw"], info["sy"] + info["sh"])
    )
    tile = im.resize((tw, th), Image.Resampling.LANCZOS)
    padded = np.pad(np.asarray(tile), ((PAD, PAD), (PAD, PAD), (0, 0)), mode="edge")
    pages[-1].paste(Image.fromarray(padded), (x, y))
    return (len(pages), x + PAD, y + PAD, tw, th)


def new_page(pages):
    pages.append(Image.new("RGBA", (512, 512), (0, 0, 0, 0)))


def build(out=OUT):
    out.mkdir(parents=True, exist_ok=True)
    bg1, n1 = parse_bg_header("devil_bg_atlas.h", "devil_bg")
    bg2, n2 = parse_bg_header("devil_bg2_atlas.h", "devil_bg2")
    t1 = [(0, 0, 0, 0, 0)] * n1
    t2 = [(0, 0, 0, 0, 0)] * n2
    pages = []

    # --- Throne Room BG: 3 active pages during P1 (exact same slot count as base!) ---
    # Page 0: VOLCANOS (506x268, 0.94x) + PILLARS_TOP (506x138, 0.94x) + HOLE_MASK (68x23, 1.0x)
    new_page(pages)
    t1[bg1["DEVIL_BG_VOLCANOS"]["id"]] = place_page(pages, bg1["DEVIL_BG_VOLCANOS"], 506, 268, 0, 0)
    t1[bg1["DEVIL_BG_PILLARS_TOP"]["id"]] = place_page(pages, bg1["DEVIL_BG_PILLARS_TOP"], 506, 138, 0, 274)
    t1[bg1["DEVIL_BG_HOLE_MASK"]["id"]] = place_page(pages, bg1["DEVIL_BG_HOLE_MASK"], 68, 23, 0, 418)

    # Page 1: PILLARS (506x298, 0.94x) + 8x LAVA_1 (92x48 each, ~0.96x)
    new_page(pages)
    t1[bg1["DEVIL_BG_PILLARS"]["id"]] = place_page(pages, bg1["DEVIL_BG_PILLARS"], 506, 298, 0, 0)
    lx = ly = 0
    ly = 304
    for k in range(1, 16, 2):
        name = f"DEVIL_BG_LAVA_1_{k:02d}"
        t1[bg1[name]["id"]] = place_page(pages, bg1[name], 92, 48, lx, ly)
        lx += 98
        if lx + 98 > 512:
            lx = 0
            ly += 54

    # Page 2: FOREGROUND (506x287, 0.89x) + CHAIR (166x216, 0.90x) + 8x LAVA_2 (52x30 each, ~0.98x)
    new_page(pages)
    t1[bg1["DEVIL_BG_FOREGROUND"]["id"]] = place_page(pages, bg1["DEVIL_BG_FOREGROUND"], 506, 287, 0, 0)
    t1[bg1["DEVIL_BG_CHAIR"]["id"]] = place_page(pages, bg1["DEVIL_BG_CHAIR"], 166, 213, 0, 293)
    lx, ly = 174, 293
    for k in range(1, 16, 2):
        name = f"DEVIL_BG_LAVA_2_{k:02d}"
        t1[bg1[name]["id"]] = place_page(pages, bg1[name], 52, 30, lx, ly)
        lx += 58
        if lx + 58 > 512:
            lx = 174
            ly += 36

    # Pages 3-4: ALL 8 FIREWALL frames at UNIFORM 0.80x (140x244 each, 3x2 = 6 on p3, 2 on p4 -> ZERO popping!)
    # Actually 164x248? Height max is 244 so 2 rows: 2*(244+6) = 500 <= 512!
    # 3 cols: 3*(150+6) = 468 <= 512! Wait: 0003 width ratio is 188x302 -> 150x244 is ~0.80x uniform.
    # Better: put 4 per page (2x2) at 166x248? No, preserve exact aspect ratio of each frame!
    # At scale = 0.80 * 0.375 = 0.30 world->texel: max w = 500*0.30 = 150, max h = 812*0.30 = 244!
    fw_names = [f"DEVIL_BG_FIREWALL_A_{k:02d}" for k in range(1, 16, 2)]
    new_page(pages)
    fx = fy = row_h = 0
    for name in fw_names:
        info = bg1[name]
        tw = max(1, round(info["dw"] * 0.30))
        th = max(1, round(info["dh"] * 0.30))
        if fx + tw + 2 * PAD > 512:
            fx = 0
            fy += row_h
            row_h = 0
        if fy + th + 2 * PAD > 512:
            new_page(pages)
            fx = fy = row_h = 0
        t1[info["id"]] = place_page(pages, info, tw, th, fx, fy)
        fx += tw + 2 * PAD
        row_h = max(row_h, th + 2 * PAD)

    # --- Hell BG (devil_bg2, Phases 2-4): 6 tight pages (up from 4!) for ~1.5-1.8x sharper visuals ---
    # Page 5: P2_FAR_BACK (506x266, 0.74x vs 0.45x) + P2_MIST_1 (506x103) + P2_MIST_2 (506x103)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_FAR_BACK"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_FAR_BACK"], 506, 266, 0, 0)
    t2[bg2["DEVIL_BG2_P2_MIST_1"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_MIST_1"], 506, 103, 0, 272)
    t2[bg2["DEVIL_BG2_P2_MIST_2"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_MIST_2"], 506, 103, 0, 381)

    # Page 6: P2_BIG_WHISPS_1 (506x407, 0.51x vs 0.42x -> wait, give 100% height? It's 506 wide!)
    # Even better: P2_BIG_WHISPS_1 alone on page 6 (506x407), wait no — pack P2_SMOKE? 407+99=506!
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_BIG_WHISPS_1"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_BIG_WHISPS_1"], 506, 407, 0, 0)
    # Page 7: P2_BIG_WHISPS_2 (506x432)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_BIG_WHISPS_2"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_BIG_WHISPS_2"], 506, 432, 0, 0)
    # Page 8: P2_FANCY_GHOST (506x470, 0.79x vs 0.53x!)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_FANCY_GHOST"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_FANCY_GHOST"], 506, 470, 0, 0)
    # Page 9: P2_SMALL_WHISPS (506x412, 0.77x vs 0.43x!)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_SMALL_WHISPS"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_SMALL_WHISPS"], 506, 412, 0, 0)
    # Page 10: P2_SKELETONS (506x354, 0.77x vs 0.43x!)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_SKELETONS"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_SKELETONS"], 506, 354, 0, 0)
    # Page 11: P2_GHOSTS (404x506, 0.77x vs 0.43x!)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_GHOSTS"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_GHOSTS"], 404, 506, 0, 0)
    # Page 12: P2_SMOKE (506x294, 0.79x vs 0.53x!)
    new_page(pages)
    t2[bg2["DEVIL_BG2_P2_SMOKE"]["id"]] = place_page(pages, bg2["DEVIL_BG2_P2_SMOKE"], 506, 294, 0, 0)

    # Cave transition (only shown for ~2s during P1->P2 scroll):
    # Page 13: TR_CAVES (285x506, 0.42x) + TR_MONEY_1 (170x234) + TR_MONEY_2 (158x254)
    new_page(pages)
    t2[bg2["DEVIL_BG2_TR_CAVES"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_CAVES"], 285, 506, 0, 0)
    t2[bg2["DEVIL_BG2_TR_MONEY_1"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_MONEY_1"], 170, 234, 292, 0)
    t2[bg2["DEVIL_BG2_TR_MONEY_2"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_MONEY_2"], 158, 252, 292, 240)
    # Page 14: TR_ROCK_SHELF (506x195, 0.79x) + TR_ROCK_1 (208x176, 1.0x) + TR_ROCK_2 (234x180, 1.0x) + TR_TOP_HIDER (506x37)
    new_page(pages)
    t2[bg2["DEVIL_BG2_TR_ROCK_SHELF"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_ROCK_SHELF"], 506, 195, 0, 0)
    t2[bg2["DEVIL_BG2_TR_ROCK_1"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_ROCK_1"], 208, 176, 0, 202)
    t2[bg2["DEVIL_BG2_TR_ROCK_2"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_ROCK_2"], 234, 180, 214, 202)
    t2[bg2["DEVIL_BG2_TR_TOP_HIDER"]["id"]] = place_page(pages, bg2["DEVIL_BG2_TR_TOP_HIDER"], 506, 37, 0, 388)
    # Leave TR_BLACK_FADE on base (smooth dark gradient, already looks identical)

    for i, im in enumerate(pages):
        path = out / f"devil_bghq_v1_{i}.gu"
        encode_gu(im, path)
        data = path.read_bytes()
        assert len(data) == 263184 and struct.unpack_from("<4s4H", data) == (b"GU01", 512, 512, 512, 512)

    for stale in out.glob("devil_bghq_v1_*.gu"):
        m = re.match(r"devil_bghq_v1_(\d+)\.gu$", stale.name)
        if m and int(m.group(1)) >= len(pages):
            stale.unlink()

    lines = [
        "// Generated by pack_devil_bg_hq.py",
        f"static constexpr int devilBgHqPages = {len(pages)};",
        "static constexpr AttackTile devilBg1Hq[] = {",
    ]
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in t1)
    lines.append("};")
    lines.append("static constexpr AttackTile devilBg2Hq[] = {")
    lines.extend("    {" + ",".join(map(str, r)) + "}," for r in t2)
    lines.append("};")
    (HERE / "devil_bg_tiles.inc").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"devil_bghq_v1: {len(pages)} pages ({len(pages)*256} KiB) | bg1={sum(bool(r[0]) for r in t1)}/{n1}, bg2={sum(bool(r[0]) for r in t2)}/{n2}")


if __name__ == "__main__":
    build()
