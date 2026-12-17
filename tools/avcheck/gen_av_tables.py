"""Tablas del verificador A/V (tools/avcheck): nombre de sprite de cada cuadro de los atlas de Hilda Berg,
rect completo del Sprite de Unity respecto al pivote (para calcular los mismos `bounds` que graba
AvCapture.cs: SpriteRenderer.bounds usa el m_Rect entero, no el recorte del atlas) y nombres de Steam de
los sonidos de blimp_sfx_table.h.

Uso: python tools/avcheck/gen_av_tables.py [--unity <Assets de cuphead-unity-pruebas>]
Escribe tools/avcheck/av_tables_gen.h.
"""
import argparse
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
ROOT = os.path.dirname(TOOLS)
PC = os.path.join(ROOT, "shared")
CACHE = os.path.join(TOOLS, "cache", "blimp_sprites")
ROW = re.compile(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(-?\d+),\s*(-?\d+)\s*\},\s*//\s*(\S+)")
ANIM = re.compile(r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(true|false)\s*\},\s*//\s*(\S+)")
SFX = re.compile(r'\{"([^"]*)",\s*(\d+),\s*[\d.]+f\},\s*(?://\s*(\S+))?')
NUM = r"(-?[\d.eE+-]+)"


def default_unity():
    sys.path.insert(0, TOOLS)
    try:
        from unity_extract import UNITY_ASSETS  # noqa: E402

        return UNITY_ASSETS
    except Exception:
        return ""


def png_size(path):
    with open(path, "rb") as f:
        head = f.read(24)
    return struct.unpack(">II", head[16:24])


def cache_scales():
    """nombre -> [(escala usada, w, h, ox, oy)] de tools/cache/blimp_sprites (pack_blimp_atlas.py)."""
    out = {}
    if not os.path.isdir(CACHE):
        return out
    for f in os.listdir(CACHE):
        if not f.endswith(".json") or "@" not in f:
            continue
        name = f[: f.rindex("@")]
        try:
            m = json.load(open(os.path.join(CACHE, f)))
            w, h = png_size(os.path.join(CACHE, f[:-5] + ".png"))
        except Exception:
            continue
        out.setdefault(name, []).append((float(m.get("used", 1.0)), w, h, int(m["ox"]), int(m["oy"])))
    return out


def rect_pivot(unity, name):
    p = os.path.join(unity, "Sprite", name + ".asset")
    if not os.path.exists(p):
        base = re.sub(r"_\d+$", "", name)
        p = os.path.join(unity, "Sprite", base + ".asset")
        if base == name or not os.path.exists(p):
            return None
    txt = open(p, encoding="utf-8", errors="ignore").read(1500)
    try:
        w = float(re.search(r"m_Rect:.*?width:\s*" + NUM, txt, re.S).group(1))
        h = float(re.search(r"m_Rect:.*?height:\s*" + NUM, txt, re.S).group(1))
        piv = re.search(r"m_Pivot:\s*\{x:\s*" + NUM + r",\s*y:\s*" + NUM, txt)
        ppu = re.search(r"m_PixelsToUnits:\s*" + NUM, txt)
        return w, h, float(piv.group(1)), float(piv.group(2)), float(ppu.group(1)) if ppu else 1.0
    except Exception:
        return None


def frames_of(header):
    t = open(os.path.join(PC, header), encoding="utf-8").read()
    i = t.index("_FRAMES[")
    return [m.groups() for m in ROW.finditer(t[i:])], [m.groups() for m in ANIM.finditer(t[: i])]


def emit_atlas(out, prefix, header, unity, scales, stats):
    frames, anims = frames_of(header)
    out.append(f"// {header}: {len(frames)} cuadros")
    out.append(f"static const char *const {prefix}_NAMES[{len(frames)}] = {{")
    for fr in frames:
        out.append(f'    "{fr[7]}",')
    out.append("};")
    out.append(f"static const char *const {prefix}_ANIM_NAMES[{len(anims)}] = {{")
    for a in anims:
        out.append(f'    "{a[4]}",')
    out.append("};")
    # rect completo respecto al pivote, en pixeles del atlas (x a la derecha, y hacia abajo): l, t, w, h.
    out.append(f"static const float {prefix}_FULL[{len(frames)}][4] = {{")
    for page, x, y, w, h, ox, oy, name in frames:
        w, h, ox, oy = int(w), int(h), int(ox), int(oy)
        rp = rect_pivot(unity, name) if unity else None
        if rp is None:
            stats["sin_asset"] += 1
            out.append(f"    {{{ox}, {oy}, {w}, {h}}}, // {name} (sin .asset: recorte del atlas)")
            continue
        rw, rh, px, py, ppu = rp
        sc = 1.0
        cands = scales.get(name) or scales.get(re.sub(r"_\d+$", "", name)) or []
        hit = [c for c in cands if (c[1], c[2], c[3], c[4]) == (w, h, ox, oy)]
        if hit:
            sc = hit[0][0]
        elif cands:
            sc = cands[0][0]
            stats["escala_aprox"] += 1
        else:
            stats["sin_cache"] += 1
        fw, fh = rw / ppu * sc, rh / ppu * sc
        out.append(f"    {{{-px * fw:.3f}f, {-(1.0 - py) * fh:.3f}f, {fw:.3f}f, {fh:.3f}f}}, // {name}")
    out.append("};")
    out.append(f"static const int {prefix}_FRAME_COUNT = {len(frames)};")
    out.append(f"static const int {prefix}_ANIM_TOTAL = {len(anims)};")
    out.append("")


def emit_sfx(out):
    t = open(os.path.join(PC, "blimp_sfx_table.h"), encoding="utf-8").read()
    main = t[t.index("BLIMP_SFX[32]") : t.index("enum {")]
    plane = t[t.index("BLIMP_PLANE_SFX[") : t.index("BLIMP_PLAYER_COUNT =")]
    player = t[t.index("BLIMP_PLAYER_SFX[") :]
    for arr, seg in (("AV_BLIMP_SFX", main), ("AV_BLIMP_PLANE_SFX", plane), ("AV_BLIMP_PLAYER_SFX", player)):
        rows = SFX.findall(seg)
        out.append(f"static const char *const {arr}[{len(rows)}] = {{")
        for _short, _count, steam in rows:
            out.append(f'    "{steam or ""}",')
        out.append("};")
    out.append("")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--unity", default=os.environ.get("CUPHEAD_UNITY_ASSETS") or default_unity())
    ap.add_argument("--out", default=os.path.join(HERE, "av_tables_gen.h"))
    a = ap.parse_args()
    if a.unity and not os.path.isdir(os.path.join(a.unity, "Sprite")):
        sys.exit(f"No encuentro {a.unity}/Sprite (usa --unity)")
    scales = cache_scales()
    stats = {"sin_asset": 0, "sin_cache": 0, "escala_aprox": 0}
    out = ["#pragma once", "// Generado por tools/avcheck/gen_av_tables.py: no editar.", ""]
    emit_atlas(out, "AV_MAIN", "blimp_atlas.h", a.unity, scales, stats)
    emit_atlas(out, "AV_EXTRA", "blimp_extra_atlas.h", a.unity, scales, stats)
    emit_sfx(out)
    open(a.out, "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    print("escrito", a.out, stats)


if __name__ == "__main__":
    main()
