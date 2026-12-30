"""Grano de pelicula en PSP: assets/film_grain/*.png (127 cuadros de 1024x512) -> film_grain.bin.

`ChromaticAberrationFilmGrain` pinta el cuadro como `pantalla * gris + gris * (1 - alfa)`. Mirado de cerca, eso son tres
cosas, y cada una se guarda como mas barata sale, siempre a un texel por pixel:

- **Vineta** (el gris suave que oscurece las esquinas y respira): una rejilla de 9x9 con dos formas y cuanto pesa cada
  una en cada cuadro. Va en los colores de los vertices.
- **Motas, pelos y rayones**, oscuros (el gris que no es suave) y claros (los picos de lo que suma): recortes de hasta
  16x16 en una hoja de 256x256 a 4 bits, con su sitio en cada cuadro.
- **Grano** (el resto de lo que suma): no se parece de un cuadro a otro, asi que basta un trozo real de 256x128 a 4 bits,
  que cada parte de la pantalla lee desde un sitio al azar. Los 127 cuadros enteros serian 8 MB.

La pantalla tiene 5 bits de rojo y azul y 6 de verde, y sumar 3 de 255 no cambiaria nada. Por eso el grano lleva dentro un
tramado de ruido azul, y el GE baja antes la luz a `keep` (film_grain.h): asi, de media, sale lo mismo que en PC, y de paso
la vineta no deja anillos.

    python platforms/psp/pack_film_grain.py [carpeta de salida]
"""
from pathlib import Path
import struct
import sys
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SOURCE = ROOT / "assets/film_grain"
WIDE, TALL, CELLS = 480, 272, 8
TILE = (128, 256)   # Alto y ancho del trozo de grano.
SHEET = (256, 256)
PIECE = 16          # Un pelo largo se corta en recortes de este lado: su caja entera estaria casi vacia.
DARK = (4, 1.5)     # Una mota oscura empieza donde quita mas de esto y sigue mientras quite mas de lo segundo.
LIGHT = (30, 12)    # Una clara, igual con lo que suma. El grano solo casi nunca pasa de 30.
DARK_STEP = 11      # Alfa de cada uno de los 16 tonos oscuros.
LIGHT_STEPS = [0, 9, 15, 21, 28, 36, 45, 55, 67, 81, 97, 116, 138, 165, 200, 245]
SCRATCH = 7         # Un rayon vertical suma mas que esto en la mitad de 49 filas seguidas.
GROWS = 3           # Y con menos pixeles que estos es un pico del grano, que ya va en su trozo.


def shrink(plane):
    return np.asarray(Image.fromarray(plane.astype(np.float32)).resize((WIDE, TALL), Image.BOX))


def smooth(plane, size=15):
    """Mediana de size x size, a un cuarto: quita las motas y deja la vineta."""
    small = np.pad(plane[1::4, 1::4], size // 4, mode="edge")
    windows = np.lib.stride_tricks.sliding_window_view(small, (size // 4 * 2 + 1,) * 2)
    flat = np.median(windows, axis=(2, 3)).astype(np.float32)
    return np.asarray(Image.fromarray(flat).resize((WIDE, TALL), Image.BILINEAR))


def ramp(cells, length):
    at = (np.arange(length) + .5) * cells / length
    left = at.astype(int)
    weight = np.zeros((length, cells + 1))
    weight[np.arange(length), left] = 1 - (at - left)
    weight[np.arange(length), left + 1] = at - left
    return weight


def vignette(shades):
    """(formas [2, 81], pesos [cuadros, 2]) de lo que se pierde de luz."""
    across, down = np.linalg.pinv(ramp(CELLS, WIDE)), np.linalg.pinv(ramp(CELLS, TALL))
    grids = np.stack([(down @ (1 - s / 255) @ across.T).ravel() for s in shades])
    u, s, v = np.linalg.svd(grids, full_matrices=False)
    return v[:2].astype(np.float32), (u[:, :2] * s[:2]).astype(np.float32)


def blue_noise(rng, rounds=30):
    """0 a 1 repartido parejo, sin manchas, y que se repite sin costura."""
    lift = np.minimum(1, np.hypot(np.fft.fftfreq(TILE[0])[:, None], np.fft.fftfreq(TILE[1])[None]) / .35) ** 2
    noise = rng.random(TILE)
    for _ in range(rounds):
        high = np.fft.ifft2(np.fft.fft2(noise - noise.mean()) * lift).real
        noise = np.empty(high.size)
        noise[np.argsort(high, axis=None)] = (np.arange(high.size) + .5) / high.size
        noise = noise.reshape(TILE)
    return noise


def scratches(plane):
    """Lo que suman los rayones verticales: tan tenues que solo se ven porque siguen decenas de filas."""
    tall = np.lib.stride_tricks.sliding_window_view(np.pad(plane, ((24, 24), (0, 0)), mode="reflect"), 49, axis=0)
    usual = np.partition(tall, 24, axis=-1)[..., 24]
    return np.where(usual > SCRATCH, usual, 0)


def blur(plane, reach):
    """Media de los vecinos hasta `reach` pixeles."""
    side = 2 * reach + 1
    total = np.pad(plane, ((1, 0), (1, 0))).astype(np.float64).cumsum(0).cumsum(1)
    return (total[side:, side:] - total[:-side, side:] - total[side:, :-side] + total[:-side, :-side]) / side ** 2


def grain_tile(added):
    """(indices, paleta) del trozo mas parecido al conjunto, ya con el tramado. Sin pelos ni rayones: saldrian por todos lados."""
    mean, spread = added.mean(), np.median(added.std((1, 2)))

    def odd(spot):
        k, y, x = spot
        t = added[k, y:y + TILE[0], x:x + TILE[1]]
        return 4 * abs(t.mean() - mean) + 4 * abs(t.std() - spread) + .3 * abs(np.percentile(t, 99) - 13) + (t > LIGHT[0]).sum() \
            + 2 * np.maximum(0, [blur(t, 1).max() - 11, blur(t, 3).max() - 7]).sum()

    k, y, x = min(((k, y, x) for k in range(len(added)) for y in range(8, 137, 32) for x in range(8, 217, 32)), key=odd)
    grain = added[k, y:y + TILE[0], x:x + TILE[1]]
    # Un paso de rojo y azul son 8 y uno de verde, 4. El 1,7 compensa lo que KEEP le quita de mas al verde.
    step = blue_noise(np.random.default_rng(7))
    wanted = np.stack([grain + 8 * step, grain + 4 * step + 1.7], -1).reshape(-1, 2)
    colors = np.quantile(wanted[:, 0], (np.arange(15) + .5) / 15)
    colors = np.vstack([np.stack([colors, colors * .7], 1), [50, 48]])

    def nearest(palette):
        return ((wanted[:, None] - palette[None]) ** 2).sum(-1).argmin(1)

    for _ in range(60):
        which = nearest(colors)
        for i in range(16):
            if (which == i).any():
                colors[i] = wanted[which == i].mean(0)
    colors = np.clip(np.rint(colors), 0, 255).astype(int)
    colors = colors[np.argsort(colors[:, 0])]
    return nearest(colors).reshape(TILE), [0xff000000 | b << 16 | g << 8 | b for b, g in colors.tolist()]


def specks(amount, start, follow):
    """Mascara de las manchas de `amount` que pasan de `start` en algun punto, hasta donde siguen pasando de `follow`."""
    open_, found = amount > follow, np.zeros(amount.shape, bool)
    for y, x in zip(*np.nonzero(amount > start)):
        if found[y, x]:
            continue
        found[y, x] = True
        stack, spot = [(y, x)], [(y, x)]
        while stack:
            a, b = stack.pop()
            for c in range(max(0, a - 1), min(TALL, a + 2)):
                for d in range(max(0, b - 1), min(WIDE, b + 2)):
                    if open_[c, d] and not found[c, d]:
                        found[c, d] = True
                        stack.append((c, d))
                        spot.append((c, d))
        if len(spot) < GROWS and amount[tuple(np.transpose(spot))].max() < 2 * start:
            found[tuple(np.transpose(spot))] = False
    return found


def dust(layers):
    """(hoja, [(x, y, u, v, ancho, alto)] por lista). `layers`: por lista, los indices de 0 a 15 de la pantalla entera."""
    cuts, lists = {}, []
    for layer in layers:
        here = []
        for y in range(0, TALL, PIECE):
            for x in range(0, WIDE, PIECE):
                cut = layer[y:y + PIECE, x:x + PIECE]
                rows, cols = np.flatnonzero(cut.any(1)), np.flatnonzero(cut.any(0))
                if len(rows):
                    cut = cut[rows[0]:rows[-1] + 1, cols[0]:cols[-1] + 1]
                    here.append((x + cols[0], y + rows[0], cuts.setdefault((cut.shape, cut.tobytes()), cut)))
        lists.append(here)
    sheet, spots = np.zeros(SHEET, np.uint8), {}
    x = y = shelf = 0
    for key, cut in sorted(cuts.items(), key=lambda c: (-c[1].shape[0], -c[1].shape[1])):
        h, w = cut.shape
        if x + w > SHEET[1]:
            x, y, shelf = 0, y + shelf, 0
        shelf = max(shelf, h)
        if y + h > SHEET[0]:
            raise SystemExit("Las motas no caben: sube DARK o LIGHT")
        sheet[y:y + h, x:x + w], spots[key] = cut, (x, y)
        x += w
    print(f"Grano: {sum(map(len, lists))} recortes de motas ({len(cuts)} distintos), hasta la fila {y + shelf} de {SHEET[0]}")
    return sheet, [[(a, b, *spots[(cut.shape, cut.tobytes())], cut.shape[1], cut.shape[0]) for a, b, cut in f] for f in lists]


def swizzle(index):
    """4 bits por texel en bloques de 32x8, como los lee el GE. El primer texel va en los bits bajos."""
    packed = (index[:, 0::2] | index[:, 1::2] << 4).astype(np.uint8)
    h, w = packed.shape
    return packed.reshape(h // 8, 8, w // 16, 16).transpose(0, 2, 1, 3).tobytes()


def build(out):
    files = sorted(SOURCE.glob("[0-9][0-9][0-9].png"))
    target = Path(out) / "film_grain.bin"
    if not files:
        print("Sin assets/film_grain: PSP va sin grano")
        return
    newest = max(p.stat().st_mtime for p in (*files, Path(__file__)))
    if target.is_file() and target.stat().st_mtime >= newest:
        return
    grays, added = [], []
    for path in files:
        gray, alpha = np.asarray(Image.open(path).convert("LA"), np.float32).transpose(2, 0, 1)
        grays.append(shrink(gray))
        added.append(shrink(gray * (255 - alpha) / 255))
    shades = [smooth(g) for g in grays]
    shapes, weights = vignette(shades)
    tile, colors = grain_tile(np.stack(added))
    usual = float(np.mean(added))
    layers = []
    for shade, gray, extra in zip(shades, grays, added):
        dark = np.clip(1 - gray / shade, 0, 1) * 255 / DARK_STEP * specks(shade - gray, *DARK)
        light = np.interp(np.clip(extra - usual, 0, 255), LIGHT_STEPS, range(16)) * specks(extra, *LIGHT)
        light = np.maximum(light, np.interp(scratches(extra), LIGHT_STEPS, range(16)))
        layers += [np.rint(x).clip(0, 15).astype(np.uint8) for x in (dark, light)]
    sheet, lists = dust(layers)
    data = struct.pack("<4sHH8x", b"FGR3", len(files), sum(map(len, lists)))
    data += struct.pack("<16I", *colors) + struct.pack("<16I", *(min(255, i * DARK_STEP) << 24 for i in range(16)))
    data += struct.pack("<16I", *(0xff000000 | v * 0x010101 for v in LIGHT_STEPS))
    data += shapes.tobytes() + weights.tobytes()
    data += struct.pack(f"<{len(lists) + 1}H", *np.cumsum([0, *map(len, lists)]))
    for x, y, u, v, w, h in (piece for pieces in lists for piece in pieces):
        data += struct.pack("<HHBB", x | w - 1 << 9, y | h - 1 << 9, u, v)
    data = data.ljust((len(data) + 63) & ~63, b"\0") + swizzle(tile) + swizzle(sheet)
    target.write_bytes(data)
    print(f"Grano: {len(files)} cuadros, {len(data)} bytes")


if __name__ == "__main__":
    build(Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "builds/psp/assets")
