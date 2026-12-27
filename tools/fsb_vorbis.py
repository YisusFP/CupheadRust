"""Pasa a Ogg el Vorbis de un AudioClip (FSB5 de FMOD) sin FMOD ni UnityPy.

FSB5 quita las cabeceras de Vorbis y deja el CRC-32 de la tercera (los codebooks). Esos codebooks solo dependen de la
calidad, la frecuencia y los canales, asi que se vuelven a sacar codificando silencio con libvorbis (ffmpeg) hasta dar
con la calidad que tiene ese CRC.
"""
import struct
import subprocess
import zlib

import unity_bundle

RATES = {1: 8000, 2: 11000, 3: 11025, 4: 16000, 5: 22050, 6: 24000, 7: 32000, 8: 44100, 9: 48000}
CRC = []
for _i in range(256):
    _v = _i << 24
    for _ in range(8):
        _v = (_v << 1 ^ (0x04c11db7 if _v & 0x80000000 else 0)) & 0xffffffff
    CRC.append(_v)


def packets_of(ogg, count):
    """Los primeros `count` paquetes de un Ogg."""
    out, cur, i = [], b'', 0
    while i < len(ogg) and len(out) < count:
        n = ogg[i + 26]
        at = i + 27 + n
        for size in ogg[i + 27:i + 27 + n]:
            cur += ogg[at:at + size]
            at += size
            if size < 255:
                out.append(cur)
                cur = b''
        i = at
    return out


def headers(crc, rate, channels):
    layout = {1: 'mono', 2: 'stereo'}[channels]
    for quality in range(100, -11, -1):
        ogg = subprocess.run(['ffmpeg', '-v', 'error', '-f', 'lavfi', '-i', f'anullsrc=r={rate}:cl={layout}', '-t', '0.05', '-c:a',
                              'libvorbis', '-q:a', str(quality / 10), '-f', 'ogg', '-'], capture_output=True, check=True).stdout
        found = packets_of(ogg, 3)
        if zlib.crc32(found[2]) == crc:
            return found
    raise SystemExit(f'codebooks desconocidos: crc {crc:08x}')


def page(packet, serial, number, granule, kind):
    lacing = b'\xff' * (len(packet) // 255) + bytes([len(packet) % 255])
    assert len(lacing) <= 255
    raw = b'OggS' + struct.pack('<BBqIIIB', 0, kind, granule, serial, number, 0, len(lacing)) + lacing + packet
    crc = 0
    for b in raw:
        crc = (crc << 8 & 0xffffffff) ^ CRC[crc >> 24 ^ b]
    return raw[:22] + struct.pack('<I', crc) + raw[26:]


def clip_to_ogg(bundle):
    """El unico AudioClip de un bundle music_*."""
    fsb = next(v for k, v in unity_bundle.files(bundle).items() if k.endswith('.resource'))
    assert fsb[:4] == b'FSB5'
    _version, count, heads, names, _size, mode = struct.unpack_from('<6I', fsb, 4)
    assert count == 1 and mode == 15, 'solo un clip Vorbis'
    raw = struct.unpack_from('<Q', fsb, 60)[0]
    rate, channels, at, more, crc = RATES[raw >> 1 & 15], (raw >> 5 & 3) + 1, 68, raw & 1, None
    while more:
        head = struct.unpack_from('<I', fsb, at)[0]
        more, size, kind = head & 1, head >> 1 & 0xffffff, head >> 25
        if kind == 11:
            crc = struct.unpack_from('<I', fsb, at + 4)[0]
        at += 4 + size
    first = headers(crc, rate, channels)
    sizes = [1 << (first[0][28] & 15), 1 << (first[0][28] >> 4)]
    out = [page(p, 1, i, 0, 2 if i == 0 else 0) for i, p in enumerate(first)]
    at, granule, before = 60 + heads + names, 0, 0
    while at + 2 <= len(fsb):
        size = struct.unpack_from('<H', fsb, at)[0]
        if size == 0:
            break
        packet = fsb[at + 2:at + 2 + size]
        at += 2 + size
        block = sizes[packet[0] >> 1 & 1]  # dos modos: ventana corta y larga
        granule += (before + block) // 4 if before else 0
        before = block
        out.append(page(packet, 1, len(out), granule, 0))
    return b''.join(out)
