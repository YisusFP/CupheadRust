"""Imagenes RGBA con la biblioteca estandar: leer y escribir .png, recortar y acomodar en paginas (tools/charte.py).

Lee .png de 8 bits (color, gris o paleta, con o sin transparencia, sin entrelazar). Los demas los abre Pillow, si esta."""
import re
import struct
import zlib
from pathlib import Path

try:
    from .chlvl import LevelError
except ImportError:
    from chlvl import LevelError

MAGIC = b'\x89PNG\r\n\x1a\n'
SOLID = re.compile(rb'[^\0]')


def size(path):
    """(ancho, alto) sin leer los pixeles."""
    with open(path, 'rb') as f:
        head = f.read(24)
    if head[:8] != MAGIC or len(head) < 24:
        raise LevelError(f'{Path(path).name}: no es un .png')
    return struct.unpack('>II', head[16:24])


class Image:
    """Filas de RGBA. Todo lo que recorta o agranda devuelve una nueva."""

    def __init__(self, w, h, rows=None):
        self.w, self.h = w, h
        self.rows = rows if rows is not None else [bytearray(4 * w) for _ in range(h)]

    def bounds(self):
        """(x, y, ancho, alto) de lo que no es transparente (un pixel si no hay nada)."""
        alphas = [bytes(r[3::4]) for r in self.rows]
        lines = [y for y, a in enumerate(alphas) if any(a)]
        if not lines:
            return 0, 0, 1, 1
        left = min(SOLID.search(alphas[y]).start() for y in lines)
        right = max(len(alphas[y].rstrip(b'\0')) for y in lines)
        return left, lines[0], right - left, lines[-1] - lines[0] + 1

    def crop(self, x, y, w, h):
        """Lo que se sale del original queda transparente."""
        out = Image(w, h)
        x0, x1 = max(x, 0), min(x + w, self.w)
        for row in range(max(y, 0), min(y + h, self.h)):
            out.rows[row - y][4 * (x0 - x):4 * (x1 - x)] = self.rows[row][4 * x0:4 * x1]
        return out

    def paste(self, other, x, y):
        for i, row in enumerate(other.rows):
            self.rows[y + i][4 * x:4 * (x + other.w)] = row

    def wrapped(self):
        """Con un pixel mas por lado: a los costados, el del lado contrario; arriba y abajo, el mismo."""
        rows = [bytearray(r[-4:] + r + r[:4]) for r in self.rows]
        return Image(self.w + 2, self.h + 2, [bytearray(rows[0]), *rows, bytearray(rows[-1])])

    def bled(self):
        """Los pixeles transparentes pegados al dibujo toman su color (siguen transparentes): al girar o estirar, el
        filtro mezcla con ellos y si fueran negros dejarian un borde oscuro."""
        src = [bytes(r) for r in self.rows]
        for y, row in enumerate(src):
            alpha = row[3::4]
            if not any(alpha) and not any(any(src[j][3::4]) for j in (y - 1, y + 1) if 0 <= j < self.h):
                continue
            for x in (i for i, a in enumerate(alpha) if not a):
                total, n = [0, 0, 0], 0
                for j in range(max(y - 1, 0), min(y + 2, self.h)):
                    near = src[j]
                    for i in range(max(x - 1, 0), min(x + 2, self.w)):
                        if near[4 * i + 3]:
                            n += 1
                            for c in range(3):
                                total[c] += near[4 * i + c]
                if n:
                    self.rows[y][4 * x:4 * x + 3] = bytes(c // n for c in total)
        return self

    def png(self):
        def chunk(kind, data):
            return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
        raw = b''.join(b'\0' + bytes(r) for r in self.rows)
        return (MAGIC + chunk(b'IHDR', struct.pack('>IIBBBBB', self.w, self.h, 8, 6, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def _unfilter(kind, row, up, step):
    if kind == 1:
        for i in range(step, len(row)):
            row[i] = (row[i] + row[i - step]) & 255
    elif kind == 2:
        for i, b in enumerate(up):
            row[i] = (row[i] + b) & 255
    elif kind == 3:
        for i in range(len(row)):
            row[i] = (row[i] + ((row[i - step] if i >= step else 0) + up[i]) // 2) & 255
    elif kind == 4:
        for i in range(len(row)):
            a, b, c = (row[i - step], up[i], up[i - step]) if i >= step else (0, up[i], 0)
            pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
            row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255


def _with_pillow(path, why):
    try:
        from PIL import Image as Pil
    except ImportError:
        raise LevelError(f'{Path(path).name}: {why}. Guardalo como PNG de 8 bits sin entrelazar, o instala Pillow '
                         '(pip install pillow)') from None
    img = Pil.open(path).convert('RGBA')
    data, step = img.tobytes(), 4 * img.width
    return Image(img.width, img.height, [bytearray(data[i:i + step]) for i in range(0, len(data), step)])


_cache = {}


def load(path):
    """La imagen de un .png. No se vuelve a leer mientras el archivo no cambie."""
    path = Path(path)
    stamp = path.stat().st_mtime_ns, path.stat().st_size
    if _cache.get(path, (None,))[0] != stamp:
        _cache[path] = stamp, _read(path)
    img = _cache[path][1]
    return Image(img.w, img.h, [bytearray(r) for r in img.rows])


def _read(path):
    data = path.read_bytes()
    if data[:8] != MAGIC:
        raise LevelError(f'{path.name}: no es un .png')
    pos, pixels, palette, clear = 8, b'', b'', b''
    head = None
    while pos + 8 <= len(data):
        n, kind = struct.unpack('>I4s', data[pos:pos + 8])
        body, pos = data[pos + 8:pos + 8 + n], pos + 12 + n
        if kind == b'IHDR':
            head = struct.unpack('>IIBBBBB', body)
        elif kind == b'PLTE':
            palette = body
        elif kind == b'tRNS':
            clear = body
        elif kind == b'IDAT':
            pixels += body
    if not head:
        raise LevelError(f'{path.name}: el .png esta danado')
    w, h, depth, color, _, _, laced = head
    if depth != 8 or laced or (clear and color != 3):
        return _with_pillow(path, 'este tipo de .png no lo lee la biblioteca estandar')
    step = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[color]
    try:
        raw = zlib.decompress(pixels)
    except zlib.error as e:
        raise LevelError(f'{path.name}: el .png esta danado') from e
    if len(raw) < h * (w * step + 1):
        raise LevelError(f'{path.name}: el .png esta incompleto')
    if len(raw) > 300_000 and any(raw[y * (w * step + 1)] > 2 for y in range(h)):
        try:
            return _with_pillow(path, '')  # los filtros 3 y 4 son lentos en Python; el resultado es el mismo
        except LevelError:
            pass
    rows, up = [], bytearray(w * step)
    look = None
    if color == 3:
        alpha = clear + b'\xff' * (len(palette) // 3 - len(clear))
        look = [palette[3 * i:3 * i + 3] + alpha[i:i + 1] for i in range(len(palette) // 3)]
        look += [b'\0\0\0\0'] * (256 - len(look))
    for y in range(h):
        at = y * (w * step + 1)
        row = bytearray(raw[at + 1:at + 1 + w * step])
        _unfilter(raw[at], row, up, step)
        up = row
        if color == 6:
            rows.append(bytearray(row))
            continue
        if color == 3:
            rows.append(bytearray(b''.join(look[i] for i in row)))
            continue
        out = bytearray(b'\xff' * (4 * w))
        for c in range(3):
            out[c::4] = row[c if color == 2 else 0::step]
        if color == 4:
            out[3::4] = row[1::2]
        rows.append(out)
    return Image(w, h, rows)


def shelves(sizes, side):
    """Acomoda rectangulos en paginas de hasta `side` px. Devuelve [(pagina, x, y)] y [(ancho, alto)] de cada pagina.
    Los que miden mas que eso van solos en una pagina de su medida."""
    places, pages, open_page = [None] * len(sizes), [], None
    for i in sorted(range(len(sizes)), key=lambda i: (-sizes[i][1], -sizes[i][0], i)):
        w, h = sizes[i]
        if w > side or h > side:
            places[i] = len(pages), 0, 0
            pages.append([w, h])
            continue
        if open_page is not None:
            page, x, y, tall = open_page
            if x + w > side:
                x, y, tall = 0, y + tall, h
            if y + h > side:
                open_page = None
        if open_page is None:
            page, x, y, tall = len(pages), 0, 0, h
            pages.append([0, 0])
        places[i] = page, x, y
        pages[page] = [max(pages[page][0], x + w), max(pages[page][1], y + h)]
        open_page = page, x + w, y, tall
    return places, [tuple(p) for p in pages]
