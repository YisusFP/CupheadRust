"""Pinta sprites girados y estirados en una imagen, con Pillow. Sin Pillow el editor sigue, y dibuja sus contornos."""
from .. import charte
from . import puppets

try:
    from PIL import Image, ImageChops
    try:
        AFFINE, BILINEAR = Image.Transform.AFFINE, Image.Resampling.BILINEAR
    except AttributeError:  # Pillow viejo
        AFFINE, BILINEAR = Image.AFFINE, Image.BILINEAR
except ImportError:
    Image = None
NEED = 'Para ver los dibujos instala Pillow:  python -m pip install pillow'
KEEP = 400  # dibujos ya escalados que se guardan


def photo(img):
    """La imagen como la quiere tkinter."""
    from PIL import ImageTk  # aqui y no arriba: es lo unico de este archivo que necesita una ventana
    return ImageTk.PhotoImage(img)


class Painter:
    """Guarda las imagenes de un `charte.Art`; si el arte cambia se usa otro."""

    def __init__(self, art):
        self.art, self._halves, self._sized = art, {}, {}

    def _half(self, sprite, n):
        """El dibujo reducido `n` veces a la mitad: achicarlo de golpe lo deja con dientes."""
        name = self.art.sprites[sprite]['name']
        if (name, n) not in self._halves:
            if n:
                big = self._half(sprite, n - 1)
                img = big.resize((max(big.width // 2, 1), max(big.height // 2, 1)), BILINEAR)
            else:
                img = Image.open(self.art.files[name]).convert('RGBA')
            self._halves[name, n] = img
        return self._halves[name, n]

    def pixel(self, sprite, u, v):
        """Opacidad (0 a 255) de un pixel del dibujo."""
        return self._half(sprite, 0).getpixel((int(u), int(v)))[3]

    def paint(self, base, drawn, x, y, zoom):
        """Pinta `drawn` sobre `base` (RGB), con el punto (`x`, `y`) del mundo en su centro."""
        view = zoom, 0, 0, -zoom, base.width / 2 - x * zoom, base.height / 2 + y * zoom
        for d in drawn:
            s = self.art.sprites[d.sprite]
            k, (px, py) = s['scale'], s['pivot']
            self._one(base, d, puppets.inside(puppets.inside(view, d.at), (k, 0, 0, -k, -px * k, py * k)))
        return base

    def _one(self, base, d, m):
        """`m`: de pixeles del dibujo a pixeles de `base`."""
        s, (a, b, c, e, x, y) = self.art.sprites[d.sprite], m
        n, small = 0, max(abs(a) + abs(b), abs(c) + abs(e))
        while small < 0.5 and n < 6 and min(s['w'], s['h']) >> n + 1 > 1:
            n, small = n + 1, small * 2
        img = self._half(d.sprite, n)
        kx, ky = s['w'] / img.width, s['h'] / img.height
        a, b, c, e = a * kx, b * kx, c * ky, e * ky
        w, h = img.size
        xs, ys = [x, x + a * w, x + c * h, x + a * w + c * h], [y, y + b * w, y + e * h, y + b * w + e * h]
        left, top = max(int(min(xs)) - 1, 0), max(int(min(ys)) - 1, 0)
        right, low = min(int(max(xs)) + 2, base.width), min(int(max(ys)) + 2, base.height)
        back = puppets.invert((a, b, c, e, x, y))
        if right <= left or low <= top or back is None:
            return
        # quieto y del mismo tamano (un fondo, una pieza en reposo) no se vuelve a calcular
        key = s['name'], n, *(round(v, 3) for v in (a, b, c, e, x - left, y - top)), right - left, low - top
        out = self._sized.get(key)
        if out is None:
            (u, v), (ia, ib, ic, ie) = puppets.apply(back, left + 0.5, top + 0.5), back[:4]
            # Pillow mide desde el centro del pixel: se le quita el medio que el ya suma
            out = img.transform((right - left, low - top), AFFINE,
                                (ia, ic, u - (ia + ic) / 2, ib, ie, v - (ib + ie) / 2), BILINEAR)
            if len(self._sized) > KEEP:
                self._sized.clear()
            self._sized[key] = out
        mask = out.getchannel('A')
        if d.alpha < 0.998:
            mask = mask.point(lambda v: int(v * d.alpha))
        if d.additive:
            light = Image.new('RGB', out.size)
            light.paste(out.convert('RGB'), (0, 0), mask)
            under = base.crop((left, top, right, low))
            base.paste(ImageChops.add(under, light), (left, top))
        else:
            base.paste(out.convert('RGB'), (left, top), mask)


class ArtFile:
    """El arte.json que acompana a un nivel: se vuelve a leer solo cuando cambia el o alguno de sus dibujos."""

    def __init__(self, level_path=None):
        self.path = charte.beside(level_path) if level_path else None
        self.art = self.painter = None
        self.error, self._key = '', None

    def stamp(self):
        if not self.path:
            return None
        files = [self.path, *(self.path.parent / 'sprites').rglob('*.png')]
        out = []
        for f in files:
            try:
                out.append((str(f), f.stat().st_mtime_ns))
            except OSError:
                pass  # justo se esta guardando
        return tuple(out)

    @staticmethod
    def _names(level):
        return [(t, [el.get('_nombre') for el in items if isinstance(el, dict)]) for t, items in level.items()
                if isinstance(items, list)]

    def refresh(self, level):
        """Lee el arte si hace falta. True si algo cambio. Con un error se queda el ultimo que servia."""
        key = self.path and (self.stamp(), self._names(level))
        if key == self._key:
            return False
        self._key = key
        try:
            art = charte.load(self.path, level) if self.path else None
            self.art, self.error = art, ''
            self.painter = Painter(art) if art and Image else None
        except (charte.LevelError, OSError, ValueError, AttributeError, TypeError) as e:
            self.error = f'arte.json: {e}'
        return True
