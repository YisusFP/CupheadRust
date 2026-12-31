"""Convert the PSP texture banks to independent row bands (.bnd). Lossless.

    python platforms/psp/pack_bands.py [assets folder ...]
    python platforms/psp/pack_bands.py --revisar [assets folder ...]

Reads every DLZ1 (.lz4) and IBQ1 (isle_detail_N.bin) bank of the folder and
writes a .bnd file beside it. The originals are not touched: deleting the .bnd
files restores the previous behaviour. The folder can be the one on the Memory
Stick, so the result always matches the textures that are installed there.

A sprite uses about a fifth of the height of its page. With bands the console
only decodes (or reads) those rows. Bands compress a little worse, so pages
that would push a level out of memory keep larger bands.
"""
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import json
import struct
import sys
import lz4.block

ENTRY = struct.Struct("<64s16sII")
PAGE = 512 * 512
VOLATILE = 4 * 1024**2
OLD_SLOTS, DETAIL_SLOTS = 6, 7  # isle_detail.h, before and after the bands
PARTITION = 940 * 1024      # free system memory that isle_detail.h uses before any slot
DETAIL_FILE = 12 * PAGE     # isle_detail.h reads the bank into twelve pages
OPTIONS = (8, 4, 1)
# Mean share of a page that one sprite needs, from the *_atlas.h rectangles.
SHARE = {8: .22, 4: .34, 2: .5, 1: .60}
DETAIL = {}
LEVEL = {"veggies": 0, "devil": 1, "slime": 2, "frogs": 3, "flower": 4, "blimp": 5,
         "forest": 6, "tree": 7, "clown": 12, "baroness": 13, "wally": 15, "grim": 16, "bee": 17, "pirate": 18, "mouse": 19, "robot": 20, "sally": 21,
         "mermaid": 22, "train": 23, "circus": 24, "funhouse": 25, "mountain": 26, "harbour": 27, "dice_rey": 28, "dice_booze": 29, "dice_chips": 30, "dice_cigar": 31, "dice_domino": 32, "dice_rabbit": 36, "dice_horse": 34, "dice_memory": 35, "dice_roulette": 37, "dice_eightball": 33}
# Never in RAM as a whole: sheet_store.h brings each sheet when the fight needs it, always with small bands.
STREAMED = {"veggies", "flower", "frogs", "blimp", "forest", "tree", "clown", "baroness", "grim", "bee", "wally", "pirate", "mouse", "robot", "sally", "mermaid", "train", "circus", "funhouse", "mountain", "harbour", "dice_rey", "dice_booze", "dice_chips", "dice_cigar", "dice_domino", "dice_rabbit", "dice_horse", "dice_memory", "dice_roulette", "dice_eightball"}
# Bancos de Mugman precargados en ranuras de 256 KiB (open_fast_pages): mantener ambos <= 2 ranuras (512 KiB).
FAST_LIMIT = {"mm_foot_v1": 2 * PAGE, "mm_plane_v1": 2 * PAGE}
# Result screens are requested well ahead, while the last explosions play. If a
# level is short of memory these pages are the first to be left on the card.
LAST = ("winscreen_", "end_atlas_", "death_card_extra.")
WEIGHTS = json.loads((Path(__file__).with_name("page_weights.json")).read_text())


def fnv(data):
    h = 2166136261
    for b in data:
        h = (h ^ b) * 16777619 & 0xffffffff
    return h


def encode(args):
    """All the variants of one page, each checked against the source."""
    palette, packed, width, height = args
    raw = lz4.block.decompress(packed, uncompressed_size=width * height)
    out = {}
    for option in OPTIONS:
        count = max(1, min(option, height // 64))
        if count in out:
            continue
        step = len(raw) // count
        blocks = [lz4.block.compress(raw[i:i+step], mode="high_compression", compression=12, store_size=False)
                  for i in range(0, len(raw), step)]
        if count == 1 and len(packed) <= len(blocks[0]):
            blocks = [packed]
        if b"".join(lz4.block.decompress(b, uncompressed_size=step) for b in blocks) != raw:
            raise ValueError("roundtrip")
        blob = palette + struct.pack("<H", count)
        if count > 1:
            blob += struct.pack(f"<{count}H", *map(len, blocks))
        out[count] = blob + b"".join(blocks)
    return out


class Page:
    def __init__(self, name, variants, weight, original):
        self.name, self.variants, self.weight, self.original = name, variants, weight, original
        self.count = max(variants)

    @property
    def blob(self):
        return self.variants[self.count]

    def cheaper(self):
        """(time lost per byte saved, next option) or None."""
        smaller = [c for c in self.variants if len(self.variants[c]) < len(self.blob)]
        return min(((SHARE[c] - SHARE[self.count]) * self.weight /
                    (len(self.blob) - len(self.variants[c])), c) for c in smaller) if smaller else None


def read_bank(path):
    data = path.read_bytes()
    magic, count = struct.unpack_from("<4sI", data)
    if magic != b"DLZ1" or not 0 < count <= 184:
        return None
    rows = [ENTRY.unpack_from(data, 8 + i * ENTRY.size) for i in range(count)]
    return data, rows


def read_detail(path):
    data = path.read_bytes()
    magic, level, tiles, pages = struct.unpack_from("<4sIII", data)
    if magic != b"IBQ1":
        return None
    table = 16 + 20 * tiles
    sizes = struct.unpack_from(f"<{pages}I", data, table)
    return data, level, tiles, table, sizes


def detail_slots(stage, tiles, sizes):
    """Cache pages that isle_detail.h takes from the level (same first fit)."""
    room = VOLATILE - (stage + 63 & ~63)
    ram, moved, extra = 16 + 20 * tiles + 4 * len(sizes), 0, 0
    for size in sizes:
        if size <= room - moved:
            moved += size
        elif size <= PARTITION - extra:
            extra += size
        else:
            ram += size
    return (ram + PAGE - 1) // PAGE


def shrink(pages, fits):
    while not fits():
        options = [(p.cheaper(), p) for p in pages]
        options = [(c, p) for c, p in options if c]
        if not options:
            return False
        (_, count), page = min(options, key=lambda o: o[0][0])
        page.count = count
    return True


def weigher(level):
    seen = WEIGHTS.get(str(level), {})
    mean = sum(seen.values()) / len(seen) if seen else 1
    return lambda name: .3 + seen.get(name, 0) / mean


def convert(folder, pool):
    folder = Path(folder)
    report = []
    for path in sorted(folder.glob("*.lz4")):
        name = path.stem
        if name.startswith("cards_"):
            continue  # Only prepared behind loading screens.
        bank = read_bank(path)
        if not bank:
            print(path.name, "ignorado: no es DLZ1")
            continue
        data, rows = bank
        level = None if name in STREAMED else LEVEL.get(name)
        source = folder / f"isle_detail_{DETAIL[name]}.bin" if name in DETAIL else None
        if source and not source.is_file():
            source = None
        if current(path) and (not source or current(source)):
            print(name, "al dia")
            continue
        weight = weigher(level)
        base = 20 + len(rows) * ENTRY.size
        jobs = []
        for key, head, start, size in rows:
            width, height = struct.unpack_from("<2H", head, 8)
            jobs.append((data[start:start+1024], data[start+1024:start+size], width, height))
        pages = []
        for row, variants in zip(rows, pool.map(encode, jobs, chunksize=2)):
            short = row[0].rstrip(b"\0").decode()[len("assets/"):-len(".gu")]
            pages.append(Page(short, variants, weight(short), row))
        order = sorted(range(len(rows)), key=lambda i: rows[i][2])
        reach = VOLATILE if level is not None else len(data)
        resident = [i for i in order if rows[i][2] + rows[i][3] <= reach]
        if name == "devil":
            # Order measured on the console on December 20 (reorder_devil.py).
            try:
                from reorder_devil import reorder
                _, layout = reorder(data)
                order = list(layout[-len(rows):])
                used, resident = 8 + len(rows) * ENTRY.size, []
                for i in order:
                    if used + rows[i][3] > VOLATILE:
                        break
                    used += rows[i][3]
                    resident.append(i)
            except ValueError as error:
                print("devil: orden original,", error)

        detail = None
        if source:
            detail = read_detail(source)
        dpages, before = [], None
        if detail:
            raw, dlevel, tiles, table, sizes = detail
            at, jobs = table + 4 * len(sizes), []
            for size in sizes:
                jobs.append((raw[at:at+1024], raw[at+1024:at+size], 512, 512))
                at += size
            weight = weigher(level)
            for i, variants in enumerate(pool.map(encode, jobs, chunksize=2)):
                dpages.append(Page(f"#isle{dlevel}_{i}", variants, weight(f"#isle{dlevel}_{i}"), None))
            real = detail_slots(min(len(data), VOLATILE), tiles, sizes)
            # One more slot for the HD bank pays for itself: a miss gets cheaper.
            before = min(DETAIL_SLOTS, min(OLD_SLOTS, real) + 1)

        def stage_bytes():
            return base + sum(len(pages[i].blob) for i in resident)

        def fits():
            if name in FAST_LIMIT and stage_bytes() > FAST_LIMIT[name]:
                return False
            if level is not None and stage_bytes() > VOLATILE:
                return False
            if detail:
                sizes = [len(p.blob) for p in dpages]
                if 16 + 20 * tiles + 4 * len(sizes) + sum(sizes) + 8 > DETAIL_FILE:
                    return False
                return detail_slots(stage_bytes(), tiles, sizes) <= before
            return True

        if level is not None:
            # First the result screens, then smaller bands if that is not enough.
            for i in [i for i in reversed(resident) if pages[i].name.startswith(LAST)]:
                if fits():
                    break
                resident.remove(i)
            # Freed memory goes to the sheets that are missed most.
            for i in sorted(set(range(len(rows))) - set(resident), key=lambda i: -pages[i].weight):
                if fits() and not pages[i].name.startswith(LAST):
                    resident.append(i)
                    if not fits():
                        resident.pop()
            # The Devil never fits whole. These sheets had two to five misses
            # in all the fights recorded on December 19 and 20. They are still
            # streamed ahead of time from the card.
            for short in ("devil_p1_atlas_1", "devil_p1_atlas_5", "devil_p1_atlas_46", "devil_p1_atlas_44"):
                for i in [i for i in resident if name == "devil" and pages[i].name == short]:
                    if not fits():
                        resident.remove(i)
        if not shrink([pages[i] for i in resident] + dpages, fits):
            print(name, "no cabe, se deja como estaba")
            continue
        rest = [i for i in order if i not in set(resident)]
        offset, records, blobs = base, [None] * len(rows), []
        for i in resident + rest:
            key, head, _, _ = rows[i]
            records[i] = ENTRY.pack(key, head, offset, len(pages[i].blob))
            blobs.append(pages[i].blob)
            offset += len(pages[i].blob)
        limit = stage_bytes()
        out = struct.pack("<4sIIII", b"DLZ3", len(rows), len(data),
                          fnv(data[8:8 + len(rows) * ENTRY.size]), limit)
        save(path.with_suffix(".bnd"), out + b"".join(records) + b"".join(blobs))
        text = f"{name}: {len(data)} -> {offset}, en RAM {len(resident)}/{len(rows)} paginas ({limit}), " + shares([pages[i] for i in resident])
        if detail:
            head = b"IBQ3" + raw[4:table] + struct.pack(f"<{len(dpages)}I", *(len(p.blob) for p in dpages))
            tail = struct.pack("<II", len(raw), fnv(raw[table:table + 4 * len(dpages)]))
            save(source.with_suffix(".bnd"), head + b"".join(p.blob for p in dpages) + tail)
            after = detail_slots(limit, tiles, [len(p.blob) for p in dpages])
            text += f" | HD {len(dpages)} paginas, {shares(dpages)}, huecos {real}{' (no cabia: HD apagado)' if real > OLD_SLOTS else ''} -> {after}"
        print(text, flush=True)
        report.append(name)
    return report


def current(source):
    """The .bnd is newer than its source and than this tool."""
    out, here = source.with_suffix(".bnd"), Path(__file__)
    return out.is_file() and out.stat().st_mtime >= max(
        p.stat().st_mtime for p in (source, here, here.with_name("page_weights.json")))


def unpack(blob, size):
    count = struct.unpack_from("<H", blob, 1024)[0]
    if count == 1:
        return blob[:1024], lz4.block.decompress(blob[1026:], uncompressed_size=size)
    at, raw = 1026 + 2 * count, b""
    for part in struct.unpack_from(f"<{count}H", blob, 1026):
        raw += lz4.block.decompress(blob[at:at+part], uncompressed_size=size // count)
        at += part
    assert at == len(blob)
    return blob[:1024], raw


def check(folder):
    """Compare every page of every .bnd with the bank it replaces."""
    total = 0
    for path in sorted(Path(folder).glob("*.bnd")):
        new = path.read_bytes()
        if new[:4] == b"HDB1":
            continue
        if new[:4] == b"DLZ3":
            if not path.with_suffix(".lz4").is_file():
                continue
            data, rows = read_bank(path.with_suffix(".lz4"))
            _, count, length, digest, _ = struct.unpack_from("<4sIIII", new)
            assert (count, length, digest) == (len(rows), len(data), fnv(data[8:8 + count * ENTRY.size])), path.name
            for i, (key, head, start, size) in enumerate(rows):
                k, h, at, n = ENTRY.unpack_from(new, 20 + i * ENTRY.size)
                width, height = struct.unpack_from("<2H", head, 8)
                assert (k, h) == (key, head), key
                old = data[start:start+1024], lz4.block.decompress(data[start+1024:start+size], uncompressed_size=width * height)
                assert unpack(new[at:at+n], width * height) == old, key
        else:
            data, _, tiles, table, sizes = read_detail(path.with_suffix(".bin"))
            count = len(sizes)
            assert new[:4] == b"IBQ3" and new[4:table] == data[4:table], path.name
            assert struct.unpack("<II", new[-8:]) == (len(data), fnv(data[table:table + 4 * count])), path.name
            a = b = table + 4 * count
            for i, (n, size) in enumerate(zip(struct.unpack_from(f"<{count}I", new, table), sizes)):
                old = data[a:a+1024], lz4.block.decompress(data[a+1024:a+size], uncompressed_size=PAGE)
                assert unpack(new[b:b+n], PAGE) == old, (path.name, i)
                a, b = a + size, b + n
        total += count
        print(path.name, count, "paginas identicas", flush=True)
    print("Total", total)


def shares(pages):
    return "franjas " + " ".join(f"{c}:{sum(p.count == c for p in pages)}" for c in (8, 4, 2, 1) if any(p.count == c for p in pages))


def save(path, data):
    tmp = path.with_suffix(".tmp")
    tmp.write_bytes(data)
    tmp.replace(path)


def build(*folders):
    with ProcessPoolExecutor(max_workers=4) as pool:
        for folder in folders:
            if Path(folder).is_dir():
                convert(folder, pool)


if __name__ == "__main__":
    builds = Path(__file__).resolve().parents[2] / "builds"
    review = "--revisar" in sys.argv
    folders = [a for a in sys.argv[1:] if a != "--revisar"] or [builds / "psp/assets", builds / "psp-fast/assets"]
    if review:
        for item in folders:
            check(item)
    else:
        build(*folders)
