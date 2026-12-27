import os
import re
import struct
from PIL import Image, ImageDraw, ImageChops

UNITY_ASSETS = os.environ.get("CUPHEAD_UNITY", r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets")
SPRITE_DIR = os.path.join(UNITY_ASSETS, "Sprite")
TEX_DIR = os.path.join(UNITY_ASSETS, "Texture2D")
from pathlib import Path
ASSETS_OUT = str(Path(__file__).resolve().parents[0] / "assets")

WORLD_SCALE = 1.0  # 1280x720 nativo (1 unidad Unity = 1 px)


def build_guid_map():
    guid_to_png = {}
    for fname in os.listdir(TEX_DIR):
        if not fname.endswith(".png.meta"):
            continue
        meta_path = os.path.join(TEX_DIR, fname)
        with open(meta_path, "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(400)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            guid_to_png[m.group(1)] = os.path.join(TEX_DIR, fname[:-5])
    return guid_to_png


def parse_sprite_asset(path):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()

    tex_m = re.search(r"m_RD:.*?texture:\s*\{[^}]*guid:\s*([0-9a-fA-F]+)", txt, re.S)
    guid = tex_m.group(1)

    idx_m = re.search(r"m_IndexBuffer:\s*([0-9a-fA-F]+)", txt)
    idx_bytes = bytes.fromhex(idx_m.group(1))
    indices = struct.unpack(f"<{len(idx_bytes)//2}H", idx_bytes)

    vc_m = re.search(r"m_VertexCount:\s*(\d+)", txt)
    vcount = int(vc_m.group(1))

    vd_m = re.search(r"_typelessdata:\s*([0-9a-fA-F]+)", txt)
    vbytes = bytes.fromhex(vd_m.group(1))
    stride = len(vbytes) // vcount
    verts = []
    for i in range(vcount):
        base = i * stride
        vx, vy, _vz, u, v = struct.unpack_from("<fffff", vbytes, base)
        verts.append((vx, vy, u, v))

    return {"guid": guid, "indices": indices, "verts": verts}


def extract_sprite_clean(sheet, info, scale_mult=1.0, use_world_scale=True):
    sw, sh = sheet.size
    verts = info["verts"]
    indices = info["indices"]

    vxs = [v[0] for v in verts]
    vys = [v[1] for v in verts]
    us = [v[2] * sw for v in verts]
    vs = [(1.0 - v[3]) * sh for v in verts]

    min_vx, max_vx = min(vxs), max(vxs)
    min_vy, max_vy = min(vys), max(vys)

    u0 = max(0, int(min(us)) - 1)
    u1 = min(sw, int(max(us)) + 2)
    v0 = max(0, int(min(vs)) - 1)
    v1 = min(sh, int(max(vs)) + 2)

    crop = sheet.crop((u0, v0, u1, v1)).copy()
    cw, ch = crop.size

    mask = Image.new("L", (cw, ch), 0)
    draw = ImageDraw.Draw(mask)
    for t in range(0, len(indices), 3):
        tri = [(us[indices[t + k]] - u0, vs[indices[t + k]] - v0) for k in range(3)]
        draw.polygon(tri, fill=255)

    r, g, b, a = crop.split()
    a = ImageChops.multiply(a, mask)
    crop = Image.merge("RGBA", (r, g, b, a))

    best_area = 0.0
    j_ux = j_uy = j_vx = j_vy = 0.0
    for t in range(0, len(indices), 3):
        i0, i1, i2 = indices[t], indices[t + 1], indices[t + 2]
        dx1, dy1 = vxs[i1] - vxs[i0], vys[i1] - vys[i0]
        dx2, dy2 = vxs[i2] - vxs[i0], vys[i2] - vys[i0]
        det = dx1 * dy2 - dx2 * dy1
        if abs(det) > best_area:
            best_area = abs(det)
            du1, dv1 = us[i1] - us[i0], vs[i1] - vs[i0]
            du2, dv2 = us[i2] - us[i0], vs[i2] - vs[i0]
            j_ux = (du1 * dy2 - du2 * dy1) / det
            j_uy = (dx1 * du2 - dx2 * du1) / det
            j_vx = (dv1 * dy2 - dv2 * dy1) / det
            j_vy = (dx1 * dv2 - dx2 * dv1) / det

    if abs(j_vx) > abs(j_ux):
        if j_vx > 0:
            crop = crop.transpose(Image.Transpose.ROTATE_90)
        else:
            crop = crop.transpose(Image.Transpose.ROTATE_270)
        if (j_vx > 0 and j_uy > 0) or (j_vx < 0 and j_uy < 0):
            crop = crop.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
    else:
        if j_ux < 0:
            crop = crop.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        if j_vy > 0:
            crop = crop.transpose(Image.Transpose.FLIP_TOP_BOTTOM)

    bbox = crop.getbbox()
    if bbox:
        bx0, by0, bx1, by1 = bbox
        ow, oh = crop.size
        world_w = max_vx - min_vx
        world_h = max_vy - min_vy
        new_min_vx = min_vx + (bx0 / ow) * world_w
        new_max_vx = min_vx + (bx1 / ow) * world_w
        new_max_vy = max_vy - (by0 / oh) * world_h
        new_min_vy = max_vy - (by1 / oh) * world_h
        crop = crop.crop(bbox)
        min_vx, max_vx, min_vy, max_vy = new_min_vx, new_max_vx, new_min_vy, new_max_vy

    if use_world_scale:
        eff_scale = WORLD_SCALE * scale_mult
        out_w = max(1, round((max_vx - min_vx) * eff_scale))
        out_h = max(1, round((max_vy - min_vy) * eff_scale))
    else:
        out_w = max(1, round(crop.width * scale_mult))
        out_h = max(1, round(crop.height * scale_mult))

    resized = crop.resize((out_w, out_h), Image.Resampling.LANCZOS)
    return resized, min_vx, max_vx, min_vy, max_vy


def load_sprite(name, guid_map, tex_cache, scale_mult=1.0, use_world_scale=True):
    asset_path = os.path.join(SPRITE_DIR, name + ".asset")
    info = parse_sprite_asset(asset_path)
    png_path = guid_map[info["guid"]]
    if png_path not in tex_cache:
        tex_cache[png_path] = Image.open(png_path).convert("RGBA")
    return extract_sprite_clean(tex_cache[png_path], info, scale_mult, use_world_scale)
