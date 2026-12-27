"""Lector minimo de bundles de Unity (UnityFS + type tree), sin UnityPy: solo lo que piden los SpriteAtlas.

El export de AssetRipper deja vacio `m_RD.texture` de los sprites que viven en un SpriteAtlas; la pagina y
las uv de cada uno estan en `m_RenderDataMap`, dentro de `StreamingAssets/AssetBundles/atlas_*`.
"""
import ctypes
import ctypes.util
import lzma
import struct


def lz4(data, size):
    lib = ctypes.CDLL(ctypes.util.find_library('lz4') or 'liblz4.so.1')
    out = ctypes.create_string_buffer(size)
    got = lib.LZ4_decompress_safe(data, out, len(data), size)
    assert got == size, (got, size)
    return out.raw


def unpack(data, size, kind):
    if kind == 0:
        return data
    if kind == 1:
        props = data[0]
        flt = [dict(id=lzma.FILTER_LZMA1, dict_size=struct.unpack('<I', data[1:5])[0], lc=props % 9,
                    lp=props // 9 % 5, pb=props // 45)]
        return lzma.LZMADecompressor(lzma.FORMAT_RAW, filters=flt).decompress(data[5:], size)
    return lz4(data, size)


class Reader:
    def __init__(self, data, end='<', pos=0):
        self.d, self.e, self.p = data, end, pos

    def get(self, fmt):
        out = struct.unpack_from(self.e + fmt, self.d, self.p)
        self.p += struct.calcsize(self.e + fmt)
        return out if len(out) > 1 else out[0]

    def cstr(self):
        end = self.d.index(b'\0', self.p)
        out, self.p = self.d[self.p:end].decode(), end + 1
        return out

    def raw(self, n):
        self.p += n
        return self.d[self.p - n:self.p]

    def align(self, n=4):
        self.p = -(-self.p // n) * n


def files(path):
    """{nombre: bytes} de un UnityFS."""
    r = Reader(open(path, 'rb').read(), '>')
    assert r.cstr() == 'UnityFS', path
    version = r.get('I')
    r.cstr(), r.cstr()
    r.get('q')
    packed, size, flags = r.get('III')
    if version >= 7:
        r.align(16)
    info = r.d[-packed:] if flags & 0x80 else r.raw(packed)
    b = Reader(unpack(info, size, flags & 63), '>', 16)
    blocks = [b.get('IIH') for _ in range(b.get('i'))]
    data = b''.join(unpack(r.raw(c), u, f & 63) for u, c, f in blocks)
    out = {}
    for _ in range(b.get('i')):
        off, size, _flags = b.get('qqI')
        out[b.cstr()] = data[off:off + size]
    return out


def type_tree(r):
    """Nodos (nivel, es arreglo, tamano, alinear). Los nombres no hacen falta: se lee por posicion."""
    count, strings = r.get('ii')
    out = []
    for _ in range(count):
        _v, level, array, _type, _name, size, _index, meta = r.get('HBBIIiII')
        out.append((level, array & 1, size, meta & 0x4000))
    r.raw(strings)
    return out


def read_value(r, tree, at):
    """(valor, siguiente nodo): hoja -> bytes, arreglo -> lista, estructura -> lista de campos."""
    level, array, size, align = tree[at]
    kids, k = [], at + 1
    while k < len(tree) and tree[k][0] > level:
        if tree[k][0] == level + 1:
            kids.append(k)
        k += 1
    if array:  # hijos: tamano y dato
        n = r.get('i')
        data = kids[1]
        if data + 1 == k and tree[data][2] == 1:
            value = r.raw(n)
        else:
            value = [read_value(r, tree, data)[0] for _ in range(n)]
    elif kids:
        value = [read_value(r, tree, c)[0] for c in kids]
        value = value[0] if len(value) == 1 else value
    else:
        value = r.raw(size)
    if align:
        r.align()
    return value, k


def objects(data):
    """[(path_id, clase, valor())] y los archivos externos de un SerializedFile version 17."""
    h = Reader(data, '>')
    _meta, _size, version, start = h.get('IIII')
    assert version == 17, version
    r = Reader(data, '>' if h.get('B') else '<', 20)
    r.cstr(), r.get('i')
    trees = r.get('B')
    types = []
    for _ in range(r.get('i')):
        cls, _strip, script = r.get('iBh')
        r.raw(32 if cls == 114 else 16)
        types.append((cls, type_tree(r) if trees else None))
    out = []
    for _ in range(r.get('i')):
        r.align()
        pid, off, size, kind = r.get('qIIi')
        cls, tree = types[kind]
        out.append((pid, cls, lambda o=off, t=tree: read_value(Reader(data, r.e, start + o), t, 0)[0]))
    return out


def swap(hexed):
    """GUID como lo escribe Unity en los .asset (los dos digitos de cada byte al reves)."""
    return ''.join(hexed[i + 1] + hexed[i] for i in range(0, len(hexed), 2))


def sprite_atlas(path):
    """{clave de m_RenderDataKey: dict(page, rect, off, uv, turn, down)} y {pagina: (nombre, ancho, alto)} de un bundle atlas_*."""
    data = next(v for k, v in files(path).items() if not k.endswith('.resS'))
    pages, table = {}, {}
    for pid, cls, value in objects(data):
        if cls == 28:
            v = value()
            pages[pid] = (v[0].decode(), *struct.unpack('<2i', v[3] + v[4]))
        elif cls == 687078895:
            for (guid, _), d in value()[3]:
                key = swap(b''.join(guid).hex())
                rect = struct.unpack('<4f', b''.join(d[2]))
                uv = struct.unpack('<4f', b''.join(d[5]))
                raw = struct.unpack('<I', d[7])[0]
                off = struct.unpack('<2f', b''.join(d[3]))
                table[key] = dict(page=struct.unpack('<q', d[0][1])[0], rect=rect, off=off, uv=uv, turn=raw >> 2 & 15,
                                  down=struct.unpack('<f', d[6])[0])
    return table, pages
