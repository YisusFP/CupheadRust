"""Optional lossless fast path for PSP boss texture misses. Requires python-lz4."""
from pathlib import Path
import struct
import lz4.block

ENTRY = struct.Struct("<64s16sII")
LIMIT = 144 * 1024

# PSP-1000 captures, including both sides of the previous cache reordering.
# Prioritize individual pages rather than the whole group for each attack.
DEVIL_HOT = {
    "devil_p1": {2,7,8,9,17,30,31,32,34,35,36,37,38,39,43,44,46,50},
    "devil_p3": {0,1,2,3,5,11,16,18,21,22,23,26,29,30,31,33,34,35},
    "ui": {0,1}, "explo": {0},
}

def devil_priority(filename):
    stem = Path(filename).stem
    group, _, number = stem.partition("_atlas_")
    page = int(number) if number.isdigit() else -1
    if page in DEVIL_HOT.get(group, ()) or stem == "player_scared_atlas":
        return 0
    # Keep intro, retry, recurring idle poses and descent ahead of sheets
    # that can stream while the attack is being predicted.
    if group == "devil_p1" and (0 <= page <= 9 or page in (19,20,51,52,53)):
        return 1
    if group.startswith("devil_bg") or stem.startswith("hud"):
        return 1
    if group == "cuphead" and page in (1,2,3,4):
        return 1
    if group == "devil_p3" and page in (4,6,7,8,9,10,32):
        return 2
    if group in ("cuphead","ui"):
        return 3
    return 4

# Cada uno trae sus hojas de su pack_<jefe>.py.
BOSSES = "clown", "baroness", "grim", "bee", "wally", "pirate", "mouse", "mermaid", "robot", "sally", "train", "circus", "funhouse", "mountain", "harbour", "dice_rey", "dice_booze", "dice_chips", "dice_cigar", "dice_domino", "dice_rabbit", "dice_horse", "dice_memory", "dice_roulette", "dice_eightball"

def build(out):
    common = ("cuphead_atlas_", "ui_atlas_", "explo_atlas_", "hud_atlas.",
              "weapons_atlas_", "super_fx_atlas_", "hud_hp_extra.", "winscreen_")
    pack(out, "forest", common + ("rg_ui_atlas_", "forest_nat_atlas_", "forest_en_nat_atlas_"))
    pack(out, "tree", common + ("rg_ui_atlas_", "tree_nat_atlas_", "tree_en_nat_atlas_"))
    pack(out, "slime", common + ("slime_bg_nat_atlas_", "slime_nat_atlas_"))
    pack(out, "flower", common + ("flower_bg_nat_atlas_", "flower_nat_atlas_", "flower_puff_nat_atlas_"))
    pack(out, "frogs", common + ("frogs_bg_nat_atlas_", "frogs_slot", "frogs_nat_atlas_", "frogs_morph_nat_atlas_"))
    pack(out, "blimp", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "blimp_bg_nat_atlas_", "blimp_nat_atlas_", "blimp_extra_nat_atlas_"))
    pack(out, "clown", common + ("clown_",))
    pack(out, "baroness", common + ("baroness_",))
    pack(out, "grim", common + ("grim_",))
    pack(out, "bee", common + ("bee_",))
    pack(out, "pirate", common + ("pirate_",))
    pack(out, "mouse", common + ("mouse_",))
    pack(out, "sally", common + ("sally_",))
    pack(out, "circus", common + ("rg_ui_atlas_", "circus_"))
    pack(out, "funhouse", common + ("rg_ui_atlas_", "funhouse_"))
    pack(out, "mountain", common + ("rg_ui_atlas_", "mountain_"))
    pack(out, "harbour", common + ("rg_ui_atlas_", "harbour_"))
    pack(out, "dice_rey", common + ("dice_rey_",))
    pack(out, "dice_booze", common + ("dice_booze_",))
    pack(out, "dice_chips", common + ("dice_chips_",))
    pack(out, "dice_cigar", common + ("dice_cigar_",))
    pack(out, "dice_domino", common + ("dice_domino_",))
    pack(out, "dice_rabbit", common + ("dice_rabbit_",))
    pack(out, "dice_roulette", common + ("dice_roulette_",))
    pack(out, "dice_eightball", common + ("dice_eightball_",))
    pack(out, "dice_horse", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "dice_horse_"))  # Trae el avion.
    pack(out, "dice_memory", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "dice_memory_"))  # Tambien.
    pack(out, "wally", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "wally_"))  # The plane is in its sheets.
    pack(out, "mermaid", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "mermaid_"))  # Tambien trae el avion.
    pack(out, "robot", ("ui_atlas_", "explo_atlas_", "hud_atlas.", "winscreen_", "robot_"))
    pack(out, "train", common + ("train_",))
    pack(out, "devil", common + ("devil_bg_", "devil_bg2_", "devil_p1_", "devil_p3_", "player_scared_atlas."))
    pack(out, "veggies", common + ("veggies_bg_nat_atlas_", "potato_nat_atlas_",
         "dirt_nat_atlas_", "onion_nat_atlas_", "carrot_nat_atlas_", "radish_nat_atlas_", "end_atlas_", "death_card_extra."))

def pack(out, name, prefixes):
    files = sorted(p for p in out.glob("*.gu") if p.name.startswith(prefixes))
    if name in BOSSES and not any(p.name.startswith(name + "_") for p in files):
        return  # Sin sus hojas.
    assert 0 < len(files) <= 184
    target = out / (name + ".lz4")
    tmp = target.with_suffix(".tmp")
    offset = 8 + len(files) * ENTRY.size
    records, blocks = [], []
    # Keep the index sorted by path but group victory and transition pages
    # before less urgent artwork when the 4 MiB prefix cannot hold everything.
    def priority(p):
        if name == "devil":
            return devil_priority(p.name)
        if name in BOSSES:  # Toda la pelea cabe en RAM; los resultados se leen con tiempo de la tarjeta.
            return 1 if p.name.startswith("winscreen_") else 0
        if name in ("veggies", "slime", "flower"):
            if p.name.startswith(("winscreen_", "end_atlas_", "death_card_extra.")):
                return 2
            if p.name.startswith(("veggies_bg", "slime_bg", "cuphead_", "weapons_", "super_fx_", "hud_", "explo_", "ui_")):
                return 0
            return 1
        if p.name.startswith(("winscreen_", "devil_bg", "devil_p3_atlas_35.", "devil_p1_atlas_51.")):
            return 0
        if p.name.startswith(("weapons_", "super_fx_", "cuphead_", "blimp_", "devil_p3_")):
            return 1
        return 2
    for p in sorted(files,key=priority):
        raw = p.read_bytes()
        magic, w, h, tw, th = struct.unpack_from("<4s4H", raw)
        assert magic == b"GU01" and len(raw) == 1040 + tw * th
        encoded = lz4.block.compress(raw[1040:], mode="high_compression",
                                     compression=9, store_size=False)
        block = raw[16:1040] + encoded
        if len(block) > LIMIT:
            raise ValueError(p.name)
        records.append(ENTRY.pack(("assets/" + p.name).encode(), raw[:16], offset, len(block)))
        blocks.append(block)
        offset += len(block)
    records.sort()
    tmp.write_bytes(struct.pack("<4sI", b"DLZ1", len(files)) + b"".join(records + blocks))
    with tmp.open("rb") as f:
        for p, rec in zip(files, records):
            _, head, pos, size = ENTRY.unpack(rec)
            f.seek(pos)
            data = f.read(size)
            decoded = lz4.block.decompress(data[1024:], uncompressed_size=512*512)
            if head + data[:1024] + decoded != p.read_bytes():
                raise ValueError(p.name)
    tmp.replace(target)
    print(name, "LZ4:", len(files), "pages,", sum(p.stat().st_size for p in files), "->", offset)

if __name__ == "__main__":
    build(Path(__file__).resolve().parents[2] / "builds/psp/assets")
