"""Rayos de luz de Goopy en PSP: escribe light_ray_table.h.

El shader LightRay mezcla dos texturas de 2048x512 que se deslizan (light_ray_shadow y light_ray_skyglow). Su color es
fijo y solo cambia el alfa, con manchas suaves: aqui se reducen a una rejilla de 32x12 alfas que el GE interpola con los
colores de los vertices (light_rays.h), sin subir ninguna textura durante la pelea.

Las mascaras son bandas en diagonal con dos tercios vacios: para cada una se anota que celdas de cada fila tienen algo, y
solo esas se pintan. Sin eso los cinco rayos costaban al GE casi una pantalla mas por cuadro.

    python platforms/psp/pack_light_rays.py     (solo hace falta si cambian esas dos texturas)
"""
from pathlib import Path
import re
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
COLS, ROWS = 32, 11
FAINT = 3  # Alfa de la mascara que ya no se nota: como mucho un nivel de 255 en pantalla.


def columns(width):
    """Peso de cada columna de la rejilla en cada columna de la textura; la ultima sigue con la primera."""
    at = np.arange(width) * COLS / width
    left = at.astype(int)
    weight = np.zeros((width, COLS))
    weight[np.arange(width), left] = 1 - (at - left)
    weight[np.arange(width), (left + 1) % COLS] += at - left
    return weight


def rows(knots, height):
    weight = np.zeros((height, len(knots)))
    for i, (a, b) in enumerate(zip(knots, knots[1:])):
        y = np.arange(a, b + 1)
        weight[y] = 0
        weight[y, i], weight[y, i + 1] = 1 - (y - a) / (b - a), (y - a) / (b - a)
    return weight


def best_knots(image):
    """Las ROWS + 1 filas: las que mejor reconstruyen `image` uniendolas con rectas, y el ultimo tramo, que es muy alto y
    casi parejo, partido en dos para saltar mejor lo vacio de la mascara."""
    height = len(image)
    spots = [*range(0, height, 8), height - 1]
    error = np.full((len(spots), len(spots)), np.inf)
    for i, a in enumerate(spots):
        for j, b in enumerate(spots[i + 1:], i + 1):
            t = ((np.arange(a, b + 1) - a) / (b - a))[:, None]
            error[i, j] = ((image[a] * (1 - t) + image[b] * t - image[a:b + 1]) ** 2).sum()
    best, back = np.where(np.arange(len(spots)) == 0, 0, np.inf), []
    for _ in range(ROWS - 1):
        total = best[:, None] + error
        back.append(total.argmin(0))
        best = total.min(0)
    path = [len(spots) - 1]
    for step in reversed(back):
        path.append(int(step[path[-1]]))
    knots = [spots[i] for i in reversed(path)]
    return knots[:-1] + [(knots[-2] + knots[-1]) // 2, knots[-1]]


def masks(knots):
    """Por mascara: columnas de su rejilla y, por fila, la primera celda con algo y la siguiente a la ultima."""
    table = (ROOT / "shared/slime_bg_atlas.h").read_text(encoding="utf8")
    for page, *box in re.findall(r"\{\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),[^}]*\}, // light_ray_mask_[abcd]", table):
        x, y, w, h = map(int, box)
        alpha = np.asarray(Image.open(ROOT / f"assets/slime_bg_atlas_{page}.png").convert("RGBA"))[y:y+h, x:x+w, 3]
        cols = 2 * (int(w / h / 2.3232484 * COLS) + 1)  # LightRay.cs: el rayo abarca (ancho / alto) / 2,3232484 de la textura.
        spans = []
        for a, b in zip(knots, knots[1:]):
            used = np.flatnonzero((alpha[int(a * h):int(np.ceil(b * h)) + 1] > FAINT).any(0))
            spans.append((used[0] * cols // w, used[-1] * cols // w + 1))
        yield cols, spans


def main():
    images = [np.asarray(Image.open(ROOT / f"assets/light_ray_{name}.png").convert("RGBA"), float) for name in ("shadow", "skyglow")]
    colors = [image.reshape(-1, 4)[image[..., 3].argmax()][:3].astype(int) for image in images]
    height, width = images[0].shape[:2]
    across = np.linalg.pinv(columns(width)).T
    small = [image[..., 3] @ across for image in images]
    knots = best_knots(np.hstack(small))
    down = np.linalg.pinv(rows(knots, height))
    shapes = list(masks([k / (height - 1) for k in knots]))
    text = "#pragma once\n#include <cstdint>\n// GENERADO por pack_light_rays.py: alfa de light_ray_shadow y light_ray_skyglow en una rejilla.\n"
    text += f"constexpr int LIGHT_RAY_COLS = {COLS}, LIGHT_RAY_ROWS = {ROWS};\n"
    text += "constexpr float LIGHT_RAY_KNOTS[] = {" + ", ".join(f"{k/(height-1):.4f}f" for k in knots) + "}; // altura de cada fila\n"
    text += f"constexpr int LIGHT_RAY_MOST = {max(cols for cols, _ in shapes)};\n"
    text += "struct LightRayMask { uint8_t cols; uint8_t span[LIGHT_RAY_ROWS][2]; }; // celdas con algo de cada fila: [desde, hasta)\n"
    text += "constexpr LightRayMask LIGHT_RAY_MASKS[] = { // light_ray_mask_a a d\n"
    text += "".join(f"    {{{cols}, {{" + ", ".join(f"{{{a}, {b}}}" for a, b in spans) + "}},\n" for cols, spans in shapes) + "};\n"
    for name, image, color in zip(("SHADOW", "GLOW"), small, colors):
        grid = np.clip(np.rint(down @ image), 0, 255).astype(int)
        text += f"constexpr int LIGHT_RAY_{name}_RGB[] = {{{', '.join(map(str, color))}}};\n"
        text += f"constexpr uint8_t LIGHT_RAY_{name}[{ROWS + 1}][{COLS}] = {{\n"
        text += "".join("    {" + ", ".join(map(str, row)) + "},\n" for row in grid) + "};\n"
    (Path(__file__).with_name("light_ray_table.h")).write_text(text, encoding="utf8", newline="\n")


if __name__ == "__main__":
    main()
