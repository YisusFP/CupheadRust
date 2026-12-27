"""Djimmi's desert for the PSP: 288 frames, 24 per second, at the exact size of its screen.

    python platforms/psp/pack_djimmi_dunes.py [assets folder of the console]

The level plays them backwards (`speed = -1` in its Animator), so they are stored in that order.

They are photographs of a model that turns, so nothing repeats between frames and 288 of them do not fit in memory.
The GE reads DXT, half a byte per pixel, with better colour than 256 shades: 60 KB per frame, 1.4 MB per second.
dune_film.h reads them from the card while you fight, a few ahead.

Source: assets/djimmi_dunes.jpgs (tools/pack_djimmi_dunes.py), drawn at (-22, 180) of the 1280x720 scene, which is
row 68 of the console. Writes djimmi_dunes.bin: a 512 byte head ("DUN1", frames, bytes per frame) and the frames. A
frame is ROWS_SOFT rows in DXT5 (the horizon, the only part with transparency) and ROWS_SOLID rows in DXT1.
"""
from pathlib import Path
import io
import struct
import sys
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WIDTH, FIRST, ROWS_SOFT, ROWS_SOLID = 480, 4, 56, 144  # FIRST: rows above are clear in every frame.
LEFT, VISIBLE = 22, 540


def frames():
    data = (ROOT / "assets/djimmi_dunes.jpgs").read_bytes()
    count, width, height, soft = struct.unpack_from("<4I", data, 4)
    starts = struct.unpack_from(f"<{count + 1}I", data, 20)
    box = (LEFT, 0, LEFT + 1280, VISIBLE)
    for a, b in reversed(list(zip(starts, starts[1:]))):
        sheet = Image.open(io.BytesIO(data[a:b])).convert("RGB")
        alpha = Image.new("L", (width, height), 255)
        alpha.paste(sheet.crop((0, height, width, height + soft)).getchannel("G"), (0, 0))
        size = WIDTH, VISIBLE * 272 // 720
        colour, alpha = (np.asarray(i.crop(box).resize(size, Image.Resampling.LANCZOS)) for i in (sheet, alpha))
        yield np.dstack([colour, alpha])[FIRST:FIRST + ROWS_SOFT + ROWS_SOLID]


def blocks(image):
    h, w, c = image.shape
    return image.reshape(h // 4, 4, w // 4, 4, c).transpose(0, 2, 1, 3, 4).reshape(-1, 16, c).astype(np.float32)


def to565(c):
    c = c.clip(0, 255)
    return ((c[:, 0] * 31 / 255).round().astype(np.uint16) << 11 | (c[:, 1] * 63 / 255).round().astype(np.uint16) << 5 |
            (c[:, 2] * 31 / 255).round().astype(np.uint16))


def from565(v):
    v = v.astype(np.int32)
    return np.stack([v >> 11 << 3, (v >> 5 & 63) << 2, (v & 31) << 3], 1).astype(np.float32)  # As the GE expands them.


STEPS = np.array([1, 0, 2 / 3, 1 / 3], np.float32)


def colours(rgb):
    """8 bytes per block: indices first and then the two ends, the order of the GE."""
    mean = rgb.mean(1, keepdims=True)
    d = rgb - mean
    axis = np.ones((len(rgb), 3), np.float32)
    cov = np.einsum("nki,nkj->nij", d, d)
    for _ in range(6):
        axis = np.einsum("nij,nj->ni", cov, axis)
        axis /= np.maximum(np.linalg.norm(axis, axis=1, keepdims=True), 1e-6)
    along = np.einsum("nki,ni->nk", d, axis)
    ends = [mean[:, 0] + axis * along.max(1, keepdims=True), mean[:, 0] + axis * along.min(1, keepdims=True)]
    best = None
    for step in range(3):
        a, b = to565(ends[0]), to565(ends[1])
        a, b = np.maximum(a, b), np.minimum(a, b)
        flat = a == b  # Equal ends would mean transparency: index 0 everywhere is still solid.
        pa, pb = from565(a), from565(b)
        shades = pa[:, None] * STEPS[None, :, None] + pb[:, None] * (1 - STEPS)[None, :, None]
        error = ((rgb[:, :, None] - shades[:, None]) ** 2).sum(3)
        error[flat, :, 1:] = np.inf
        pick = error.argmin(2)
        cost = np.take_along_axis(error, pick[..., None], 2)[..., 0].sum(1)
        if best is None:
            best = [cost, a, b, pick]
        else:
            better = cost < best[0]
            for old, new in zip(best, (cost, a, b, pick)):
                old[better] = new[better]
        # The ends that fit those indices best.
        k = STEPS[pick]
        aa, ab, bb = (k * k).sum(1), (k * (1 - k)).sum(1), ((1 - k) ** 2).sum(1)
        ra, rb = np.einsum("nk,nki->ni", k, rgb), np.einsum("nk,nki->ni", 1 - k, rgb)
        det = aa * bb - ab * ab
        ok = det > 1e-3
        det = np.where(ok, det, 1)[:, None]
        ends = [np.where(ok[:, None], (ra * bb[:, None] - rb * ab[:, None]) / det, ends[0]),
                np.where(ok[:, None], (rb * aa[:, None] - ra * ab[:, None]) / det, ends[1])]
    _, a, b, pick = best
    out = np.zeros((len(rgb), 8), np.uint8)
    for row in range(4):
        for x in range(4):
            out[:, row] |= (pick[:, row * 4 + x] << 2 * x).astype(np.uint8)
    out[:, 4:6], out[:, 6:8] = a.astype("<u2").view(np.uint8).reshape(-1, 2), b.astype("<u2").view(np.uint8).reshape(-1, 2)
    return out


def alphas(a):
    """The alpha half of DXT5, also with its indices first."""
    hi, lo = a.max(1), a.min(1)
    k = np.array([1, 0] + [(7 - i) / 7 for i in range(1, 7)], np.float32)
    shades = hi[:, None] * k + lo[:, None] * (1 - k)
    pick = np.abs(a[:, :, None] - shades[:, None]).argmin(2).astype(np.uint64)
    pick[hi == lo] = 0
    bits = np.zeros(len(a), np.uint64)
    for i in range(16):
        bits |= pick[:, i] << np.uint64(3 * i)
    out = np.zeros((len(a), 8), np.uint8)
    out[:, :6] = bits.astype("<u8").view(np.uint8).reshape(-1, 8)[:, :6]
    out[:, 6], out[:, 7] = hi.round().astype(np.uint8), lo.round().astype(np.uint8)
    return out


def encode(frame):
    soft, solid = blocks(frame[:ROWS_SOFT]), blocks(frame[ROWS_SOFT:])
    return np.hstack([colours(soft[..., :3]), alphas(soft[..., 3])]).tobytes() + colours(solid[..., :3]).tobytes()


def build(out):
    source, target = ROOT / "assets/djimmi_dunes.jpgs", out / "djimmi_dunes.bin"
    newest = max(source.stat().st_mtime, Path(__file__).stat().st_mtime)
    if target.is_file() and target.stat().st_mtime > newest:
        return
    data = [encode(f) for f in frames()]
    size = len(data[0])
    assert size % 512 == 0 and all(len(d) == size for d in data)
    tmp = target.with_suffix(".part")
    tmp.write_bytes(struct.pack("<4sII", b"DUN1", len(data), size).ljust(512, b"\0") + b"".join(data))
    tmp.replace(target)
    print(f"djimmi_dunes: {len(data)} cuadros de {size} bytes")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
