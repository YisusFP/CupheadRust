"""Build an experimental DLZ2 bank from DLZ1. Usage: python tools/psp_lz4_tune.py input.lz4 output.lz4"""
import argparse
import csv
import heapq
import struct
from pathlib import Path

import lz4.block
from psp_tree_chunks import BLOCK, ENTRY, pack

LIMIT = 4 * 1024 * 1024 - 8192


def matches(data):
    """Read an internally generated LZ4 block. Positions are relative to this block."""
    i = pos = 0

    def length(n):
        nonlocal i
        if n == 15:
            while True:
                extra = data[i]
                i += 1
                n += extra
                if extra < 255:
                    break
        return n

    while i < len(data):
        token = data[i]
        i += 1
        size = length(token >> 4)
        pos += size
        i += size
        if i == len(data):
            return
        offset = struct.unpack_from("<H", data, i)[0]
        i += 2
        size = length(token & 15) + 4
        yield pos, offset, size
        pos += size


def rewrite(raw, runs, cutoff):
    out = bytearray()

    def extend(n):
        if n >= 15:
            q, r = divmod(n - 15, 255)
            out.extend(b"\xff" * q)
            out.append(r)

    last = 0
    for pos, offset, size in runs:
        if size <= cutoff:
            continue
        # Replacing a match with its exact literals preserves all later offsets.
        gap = pos - last
        out.append(min(15, gap) * 16 + min(15, size - 4))
        extend(gap)
        out.extend(raw[last:pos])
        out.extend(struct.pack("<H", offset))
        extend(size - 4)
        last = pos + size
    gap = len(raw) - last
    out.append(min(15, gap) * 16)
    extend(gap)
    out.extend(raw[last:])
    return bytes(out)


def priorities(path, level):
    # The trace names only the first texture. Cap the bias to avoid starving other pages.
    counts = {}
    with path.open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            if row["level"] != level or row["kind"] != "slow" or int(row["tex_copy_us"]) < 3000:
                continue
            key = row["texture"].encode()
            counts[key] = counts.get(key, 0) + 1
    return {k: 1 + min(3, n / 3) for k, n in counts.items()}


def tune(source, limit=LIMIT, weights=None):
    base = pack(source)
    count = struct.unpack_from("<I", base, 4)[0]
    out = base[:8 + count * ENTRY.size]
    choices, pages, queue = [], [], []
    total = len(base)
    priority = []
    before = 0
    for i in range(count):
        idx = 8 + i * ENTRY.size
        name, header, off, size = ENTRY.unpack_from(base, idx)
        _, _, src, length = ENTRY.unpack_from(source, idx)
        w, h = struct.unpack_from("<HH", header, 8)
        raw = lz4.block.decompress(source[src+1024:src+length], uncompressed_size=w*h)
        n = (len(raw) + BLOCK - 1) // BLOCK
        cursor = off + 1024 + 2*n
        pages.append((idx, name, header, source[src:src+1024], raw, len(choices), n))
        for j, length in enumerate(struct.unpack_from(f"<{n}H", base, off+1024)):
            part = bytes(base[cursor:cursor+length])
            cursor += length
            runs = list(matches(part))
            before += len(runs)
            block = raw[j*BLOCK:(j+1)*BLOCK]
            options = [(len(runs), part)]
            for cutoff in range(4, 9):
                if any(size == cutoff for _, _, size in runs):
                    options.append((sum(size > cutoff for _, _, size in runs),
                                    rewrite(block, runs, cutoff)))
            choices.append(options)
            priority.append((weights or {}).get(name.rstrip(b"\0"), 1))
        if cursor != off + size:
            raise ValueError(name)

    selected = [0] * len(choices)

    def offer(i):
        options = choices[i]
        start = selected[i]
        runs, part = options[start]
        # Greedy marginal bytes per removed match, including multi-step upgrades.
        if start + 1 < len(options):
            heapq.heappush(queue, min(((len(data)-len(part))/((runs-left)*priority[i]), i, j)
                                      for j, (left, data) in enumerate(options)
                                      if j > start))

    for i in range(len(choices)):
        offer(i)
    while queue:
        _, i, j = heapq.heappop(queue)
        delta = len(choices[i][j][1]) - len(choices[i][selected[i]][1])
        if total + delta <= limit:
            total += delta
            selected[i] = j
            offer(i)
    if total > min(limit, 4 * 1024 * 1024):
        raise ValueError("Banco demasiado grande")
    after = 0
    for idx, name, header, palette, raw, first, n in pages:
        parts = [choices[k][selected[k]][1] for k in range(first, first+n)]
        payload = palette + struct.pack(f"<{n}H", *map(len, parts)) + b"".join(parts)
        ENTRY.pack_into(out, idx, name, header, len(out), len(payload))
        out.extend(payload)
        decoded = bytearray()
        for part in parts:
            after += sum(1 for _ in matches(part))
            decoded.extend(lz4.block.decompress(part, uncompressed_size=BLOCK,
                                               dict=bytes(decoded[-65536:])))
        if decoded != raw:
            raise ValueError(name)
    if len(out) != total:
        raise ValueError("Tamaño incorrecto")
    print(f"{count} páginas, bytes {len(base)} -> {total}, coincidencias {before} -> {after}")
    return out


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--trace", type=Path, help="CSV de detalle de CupheadLive")
    parser.add_argument("--level", choices=["6", "7"], help="6 bosque, 7 árbol")
    args = parser.parse_args()
    if bool(args.trace) != bool(args.level):
        parser.error("--trace y --level se usan juntos")
    weights = priorities(args.trace, args.level) if args.trace else None
    result = tune(args.source.read_bytes(), weights=weights)
    with args.output.open("xb") as dest:
        dest.write(result)
