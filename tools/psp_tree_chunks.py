"""Build optional tree/forest DLZ2 banks for CupheadLive. Requires python-lz4."""
from pathlib import Path
import struct
import sys
import lz4.block

ENTRY = struct.Struct("<64s16sII")
BLOCK = 16384


def pack(raw):
    tag, count = struct.unpack_from("<4sI", raw)
    if tag != b"DLZ1" or not 0 < count <= 136:
        raise ValueError("Banco original incorrecto")
    out = bytearray(raw[:8 + count * ENTRY.size])
    out[:4] = b"DLZ2"
    for i in range(count):
        pos = 8 + i * ENTRY.size
        name, header, off, size = ENTRY.unpack_from(raw, pos)
        magic, _, _, w, h, _ = struct.unpack("<4s4HI", header)
        if magic != b"GU01" or not 0 < w*h <= 512*512 or off+size > len(raw):
            raise ValueError(name)
        page = lz4.block.decompress(raw[off+1024:off+size], uncompressed_size=w*h)
        if len(page) != w*h:
            raise ValueError(name)
        chunks = []
        for j in range(0, len(page), BLOCK):
            history = page[max(0, j-65536):j]
            data = page[j:j+BLOCK]
            compressed = lz4.block.compress(data, mode="high_compression", compression=12,
                                           store_size=False, dict=history)
            if lz4.block.decompress(compressed, uncompressed_size=len(data), dict=history) != data:
                raise ValueError(name)
            chunks.append(compressed)
        lengths = struct.pack("<%dH" % len(chunks), *(len(c) for c in chunks))
        payload = raw[off:off+1024] + lengths + b"".join(chunks)
        ENTRY.pack_into(out, pos, name, header, len(out), len(payload))
        out.extend(payload)
    if len(out) > 4*1024*1024:
        raise ValueError("No cabe en la memoria volátil")
    return out


if __name__ == "__main__":
    root = Path(__file__).resolve().parents[1]
    stage = sys.argv[2] if len(sys.argv)>2 else "tree"
    if stage not in ("tree", "forest"):
        raise SystemExit("Usa tree o forest")
    bank = pack((root/"builds/psp/assets"/(stage+".lz4")).read_bytes())
    dest = Path(sys.argv[1])/(stage+"_chunks.lz4")
    tmp = dest.with_suffix(".tmp")
    tmp.write_bytes(bank)
    tmp.replace(dest)
    print(dest, len(bank))
