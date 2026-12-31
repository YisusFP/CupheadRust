"""One mono sample per event bit. The runtime holds just the selected fight's bank."""
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import re
import struct
import wave
import numpy as np


def append_clip(header, data, i, path, vol):
    with wave.open(str(path)) as f:
        if f.getparams()[:3] != (2, 2, 22050):
            raise ValueError(path)
        pcm = np.frombuffer(f.readframes(f.getnframes()), dtype="<i2").reshape(-1, 2)
    mono = pcm.astype(np.int32).sum(axis=1) >> 1
    peak = max(1, abs(mono).max())
    gain = min(3.5, max(.5, .62*32767/peak))
    struct.pack_into("<IHH", header, i*8, len(mono)*2, int(gain*256), int(vol*256))
    data.extend(mono.astype("<i2").tobytes())


# ---- IMA ADPCM, 4 bits per sample: audio.cpp decodes it while mixing. Same tables on both sides.
STEPS = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107,
         118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
         1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894,
         6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
         32767]
MOVES = [-1, -1, -1, -1, 2, 4, 6, 8]


def ima(samples):
    level = index = 0
    out = bytearray((len(samples) + 1) // 2)
    for i, value in enumerate(samples):
        step = STEPS[index]
        gap = value - level
        code = 8 if gap < 0 else 0
        gap = abs(gap)
        move = step >> 3
        for bit, part in ((4, step), (2, step >> 1), (1, step >> 2)):
            if gap >= part:
                code |= bit
                gap -= part
                move += part
        level = max(-32768, min(32767, level - move if code & 8 else level + move))
        index = max(0, min(88, index + MOVES[code & 7]))
        out[i >> 1] |= code << (4 * (i & 1))
    return bytes(out)


def ima_clip(job):
    """(bytes, gain) of a clip in mono, without the silence at its end."""
    path, loop, *pitch = job
    with wave.open(str(path)) as f:
        if f.getparams()[:3] != (2, 2, 22050):
            raise ValueError(path)
        pcm = np.frombuffer(f.readframes(f.getnframes()), dtype="<i2").reshape(-1, 2)
    mono = pcm.astype(np.int32).sum(axis=1) >> 1
    if pitch and pitch[0] != 1:  # AudioSource.pitch: the console does not change the speed while it mixes
        at = np.arange(0, len(mono) - 1, pitch[0])
        mono = np.interp(at, np.arange(len(mono)), mono).astype(np.int32)
    peak = max(1, abs(mono).max())
    if not loop:
        loud = np.flatnonzero(np.sqrt(np.convolve(mono.astype(np.float64) ** 2, np.ones(441) / 441, "same")) > peak * .006)
        end = min(len(mono), int(loud[-1]) + 441) if len(loud) else len(mono)
        mono = mono[:end].copy()
        fade = min(end, 441)
        mono[-fade:] = (mono[-fade:] * np.linspace(1, 0, fade)).astype(np.int32)
    return ima(mono.tolist()), min(3.5, max(.5, .62*32767/peak))


def isle3_sounds(pc, boss):
    """(names, takes, loops) of a boss of isle3_boss_sfx.h. What {boss}_audio.h never plays has no takes."""
    table = (pc / "isle3_boss_sfx.h").read_text(encoding="utf8").split(f"namespace {boss} {{")[1].split("\nnamespace ")[0]
    names = re.search(r"enum Event \{(.*?)\}", table, re.S)[1].replace(",", " ").split()
    takes = [(int(i), float(v)) for i, v in re.findall(r"\{(\d+), ([\d.]+)f\}", table)]
    spans = [(int(a), int(n)) for a, n in re.findall(r"\{(\d+), (\d+)\}, //", table)]
    code = (pc / f"{boss}_audio.h").read_text(encoding="utf8")
    heard = dict((name, kind == "loop") for kind, name in re.findall(r"s\.(cue|loop)\((\w+),", code))
    groups = [takes[a:a + n] if name in heard else [] for name, (a, n) in zip(names, spans)]
    assert len(spans) == len(names) and set(heard) <= set(names)
    return names, groups, [name for name in heard if heard[name]]


def own_table(source, boss):
    """(file, names, takes) of the sounds of a boss with a table of its own."""
    file = f"platforms/pc/{boss}_sfx_table.h"
    table = (source.parent / file).read_text(encoding="utf8")
    names = re.search(r"enum Sound \{(.*?)\}", table, re.S)[1].replace(",", " ").split()[:-1]
    # Two kinds of table: a volume for each take, or one for the group.
    groups = [[(int(i), float(v)) for i, v in re.findall(r"\{(\d+), ([\d.]+)f\}", row)]
              for row in re.findall(r"\{\d+, \{(.*)\}\}, // \w+", table)]
    groups = groups or [[(int(i), float(v)) for i in row.split(",")]
                        for v, row in re.findall(r"\{([\d.]+)f, \d+, \{([\d, ]+)\}\}, // \w+", table)]
    return file, names, groups


def isle3_table(source, boss):
    """The same for one of the bosses of platforms/pc/isle3_boss_sfx.h."""
    file = "platforms/pc/isle3_boss_sfx.h"
    table = (source.parent / file).read_text(encoding="utf8").split(f"namespace {boss} {{")[1].split("\nnamespace ")[0]
    names = re.search(r"enum Event \{(.*?)\}", table, re.S)[1].replace(",", " ").split()
    takes = [(int(i), float(v)) for i, v in re.findall(r"\{(\d+), ([\d.]+)f\}", table)]
    code = (source.parent / f"platforms/pc/{boss}_audio.h").read_text(encoding="utf8")
    rows = re.findall(r"\{(\d+), (\d+)\}, //", table)
    return file, names, [takes[int(a):int(a) + int(n)] if re.search(rf"\b{name}\b", code) else []
                         for name, (a, n) in zip(names, rows, strict=True)]


def palace_table(source, boss):
    """The same for a level of King Dice's palace that is fought in the plane (`boss`: dice_NAME)."""
    file = "platforms/pc/palace_sfx.h"
    table = re.split(rf"\bnamespace {boss[len('dice_'):]}\s", (source.parent / file).read_text(encoding="utf8"))[1].split("\nnamespace ")[0]
    names = re.findall(r"^\s+(\w+), // ", re.search(r"enum Key\s*\{(.*?)\}", table, re.S)[1], re.M)
    takes = [(int(i), float(v)) for i, v, pitch in re.findall(r"\{(\d+), ([\d.]+)f, ([\d.]+)f, \w+\}", table) if float(pitch) == 1]
    code = (source.parent / f"platforms/pc/{boss}_audio.h").read_text(encoding="utf8")
    rows = re.findall(r"\{(\d+), (\d+)\}, //", table)
    assert sum(int(n) for _, n in rows) == len(takes)
    return file, names, [takes[int(a):int(a) + int(n)] if re.search(rf"\(({name})\b", code) else []
                         for name, (a, n) in zip(names, rows, strict=True)]


def build_plane_boss(source, out, level, boss, loops, table=None, most=3, limit=4):
    """A boss that is fought in the plane, and the plane: about a hundred clips. As plain samples they would be 7 MB of
    the 8.5 that the whole game has."""
    wav = source / "audio"
    if not (wav / f"sfx_{boss}_0.wav").is_file():
        return
    if table is not None:
        origin, names, groups = table(source, boss)
    elif (source.parent / f"platforms/pc/{boss}_sfx_table.h").is_file():
        origin, names, groups = own_table(source, boss)
    else:
        origin = "platforms/pc/isle3_boss_sfx.h"
        names, groups, loops = isle3_sounds(source.parent / "platforms/pc", boss)
    assert len(names) == len(groups)
    voices, jobs = [], []

    def add(files, volume, loop=False):
        # `most` takes, enough not to notice the repeats, while they stay under `limit` seconds.
        seconds = np.cumsum([(wav / f).stat().st_size / 88200 for f in files])
        files = files[:max(1, int((seconds <= limit).sum()))] if files else files
        voices.append((len(jobs), len(files), volume))
        jobs.extend((wav / f, loop) for f in files)

    for name, group in zip(names, groups):
        takes = [t for t in group if t[1] > 0][:most]
        add([f"sfx_{boss}_{i}.wav" for i, _ in takes], (takes[0][1] if takes else 0)*.65*.62, name in loops)
    plane = (source.parent / "shared/blimp_sfx_table.h").read_text(encoding="utf8")
    rows = [re.findall(r'\{"(.*?)", (\d+), ([\d.]+)f\}', group)
            for group in re.findall(r"static const \w+ \w+\[\w+\] = \{(.*?)\};", plane, re.S)]
    for name, count, volume in rows[1] + [rows[0][28], rows[0][30]] + rows[2]:
        add([f"blp_{name}_{i:02}.wav" for i in range(1, min(3, int(count)) + 1)], float(volume)*.62,
            name in ("plane_engine", "plane_fire_loop", "bomb_ticktock"))
    assert len(jobs) <= 128
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, jobs, chunksize=4))
    header = bytearray()
    for data, gain in clips:
        header += struct.pack("<IHH", len(data), int(gain*256), 0)
    header = header.ljust(128*8, b"\0")
    (out/"audio"/f"fight{level}.bin").write_bytes(header + b"".join(c[0] for c in clips))
    text = f"#pragma once\n#include \"plane_voices.h\"\n// platforms/psp/pack_sfx.py: que clips de fight{level}.bin toca cada sonido.\n"
    text += f"namespace {boss}_voices {{\n"
    text += f"constexpr int boss = {len(names)}; // Los de {origin}. Detras, los del avion (PlaneVoice).\n"
    text += "constexpr VoiceTakes list[] = {\n" + "".join(f"    {{{a},{b},{v:.3f}f}},\n" for a, b, v in voices) + "};\n}\n"
    (Path(__file__).with_name(f"{boss}_voices.h")).write_text(text, encoding="utf8", newline="\n")
    print(f"Fight {level}: {len(clips)} clips, {sum(len(c[0]) for c in clips)} bytes")


def build_ima(source, out, level, boss, rows, loops):
    """The first take of each sound of a boss, in IMA ADPCM. `rows`: (clip, volume) in the order of its table."""
    assert len(rows) <= 64
    heard = [(i, source / f"audio/sfx_{boss}_{clip}.wav", float(vol), i in loops)
             for i, (clip, vol) in enumerate(rows) if float(vol)]
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, [(path, loop) for _, path, _, loop in heard], chunksize=2))
    header = bytearray(64*8)
    for (i, _, vol, _), (data, gain) in zip(heard, clips):
        struct.pack_into("<IHH", header, i*8, len(data), int(gain*256), int(vol*.65*.62*256))
    # The mixer reads them one after another, in the order of the table.
    (out/"audio"/f"fight{level}.bin").write_bytes(header + b"".join(data for data, _ in clips))
    print(f"Fight {level}: {len(clips)} clips, {sum(len(data) for data, _ in clips)} bytes")


def build_clown(source, out):
    """Beppi the Clown: first audible take of each group in platforms/pc/clown_sfx_table.h, in IMA ADPCM."""
    if not (source / "audio/sfx_clown_0.wav").is_file():
        return
    table = (source.parent / "platforms/pc/clown_sfx_table.h").read_text(encoding="utf8")
    names = re.search(r"enum Sound \{(.*?)\}", table, re.S)[1].replace(",", " ").split()[:-1]
    rows = re.findall(r"\{\d+, \{\{(\d+), ([\d.]+)f", table)
    assert len(rows) == len(names)
    build_ima(source, out, 12, "clown", rows, [names.index(n) for n in ("HorseDeath", "Warning", "Ratchet", "Distant")])


def build_baroness(source, out):
    """Baroness Von Bon Bon: first take of each group in platforms/pc/baroness_sfx_table.h, in IMA ADPCM."""
    if not (source / "audio/sfx_baroness_0.wav").is_file():
        return
    table = (source.parent / "platforms/pc/baroness_sfx_table.h").read_text(encoding="utf8")
    names = re.search(r"enum Sound \{(.*?)\}", table, re.S)[1].replace(",", " ").split()[:-1]
    groups = re.findall(r"\{([\d.]+)f, \d+, \{(\d+)", table)
    assert len(groups) == len(names)
    build_ima(source, out, 13, "baroness", [(clip, vol) for vol, clip in groups],
              [names.index(n) for n in ("Feet", "Shoot")])


def build_grim(source, out):
    """Grim Matchstick: first audible take of each group in platforms/pc/grim_sfx_table.h, in IMA ADPCM."""
    if not (source / "audio/sfx_grim_0.wav").is_file():
        return
    table = (source.parent / "platforms/pc/grim_sfx_table.h").read_text(encoding="utf8")
    names = re.search(r"enum Sound \{(.*?)\}", table, re.S)[1].replace(",", " ").split()[:-1]
    rows = re.findall(r"\{\d+, \{\{(\d+), ([\d.]+)f", table)
    assert len(rows) == len(names)
    build_ima(source, out, 16, "grim", rows, [names.index(n) for n in ("Wings", "MeteorFlight", "Torch")])


def build_bee(source, out):
    """Rumor Honeybottoms: the sounds of platforms/pc/bee_audio.h that are heard."""
    if not (source / "audio/sfx_bee_0.wav").is_file():
        return
    table = (source.parent / "platforms/pc/bee_sfx_table.h").read_text(encoding="utf8")
    names = re.search(r"enum Sound \{(.*?)\}", table, re.S)[1].replace(",", " ").split()[:-1]
    rows = re.findall(r"\{\d+, \{\{(\d+), ([\d.]+)f", table)
    assert len(rows) == len(names)
    loops = ("BombWarning", "Antic", "AttackLoop", "GuardFly", "TriangleLoop", "FollowerLoop", "Shake", "SawLoop",
             "PlaneIdle")
    build_ima(source, out, 17, "bee", rows, [names.index(n) for n in loops])


def build_mouse(source, out):
    """Werner Werman: the sounds of platforms/pc/mouse_audio.h."""
    if not (source / "audio/sfx_mouse_0.wav").is_file():
        return
    table = (source.parent / "platforms/pc/isle3_boss_sfx.h").read_text(encoding="utf8")
    table = table.split("namespace mouse {")[1].split("\nnamespace ")[0]
    names = re.search(r"enum Event \{(.*?)\}", table, re.S)[1].replace(",", " ").split()
    takes = re.findall(r"\{(\d+), ([\d.]+)f\}", table)
    groups = [int(first) for first, _ in re.findall(r"\{(\d+), (\d+)\},", table.split("groups[]")[1])]
    assert len(groups) == len(names)
    heard = (source.parent / "platforms/pc/mouse_audio.h").read_text(encoding="utf8")
    rows = [takes[first] if re.search(rf"\b{name}\b", heard) else (0, 0) for name, first in zip(names, groups)]
    build_ima(source, out, 19, "mouse", rows, [names.index("CanDashLoop")])


def build_sally(source, out):
    """Sally Stageplay: the sounds of platforms/pc/sally_audio.h, in the order of its own list."""
    if not (source / "audio/sfx_sally_0.wav").is_file():
        return
    _, names, groups = isle3_table(source, "sally")
    code = (source.parent / "platforms/pc/sally_audio.h").read_text(encoding="utf8")
    heard = re.findall(r"\bX\((\w+)\)", code.split("#define SALLY_SOUNDS(X)")[1].split("enum Sound")[0])
    loops = [heard.index(name) for name in re.findall(r"out\.loop\((\w+),", code)]
    build_ima(source, out, 21, "sally", [groups[names.index(name)][0] for name in heard], loops)


def build_train(source, out):
    """Phantom Express: the sounds of platforms/pc/train_audio.h."""
    if not (source / "audio/sfx_train_0.wav").is_file():
        return
    names, groups, loops = isle3_sounds(source.parent / "platforms/pc", "train")
    build_ima(source, out, 23, "train", [group[0] if group else (0, 0) for group in groups], [names.index(n) for n in loops])


def build_pirate(source, out):
    """Captain Brineybeard: the first take of each sound that platforms/pc/pirate_audio.h plays, in IMA ADPCM."""
    wav = source / "audio"
    if not (wav / "sfx_pirate_0.wav").is_file():
        return
    pc = source.parent / "platforms/pc"
    table = (pc / "isle3_boss_sfx.h").read_text(encoding="utf8").split("namespace pirate {")[1].split("\nnamespace ")[0]
    names = re.search(r"enum Event \{(.*?)\}", table, re.S)[1].replace(",", " ").split()
    takes = re.findall(r"\{(\d+), ([\d.]+)f\}", table)
    first = [int(a) for a in re.findall(r"\{(\d+), \d+\}, //", table)]
    assert len(first) == len(names) <= 64
    code = (pc / "pirate_audio.h").read_text(encoding="utf8")
    heard = dict((name, kind == "loop") for kind, name in re.findall(r"s\.(cue|loop)\((\w+),", code))
    jobs = [(i, f"sfx_pirate_{takes[first[i]][0]}.wav", float(takes[first[i]][1]), heard[name])
            for i, name in enumerate(names) if name in heard]
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, [(wav / name, loop) for _, name, _, loop in jobs], chunksize=2))
    header = bytearray(64*8)
    for (i, _, vol, _), (data, gain) in zip(jobs, clips):
        struct.pack_into("<IHH", header, i*8, len(data), int(gain*256), int(vol*.65*.62*256))
    (out/"audio"/"fight18.bin").write_bytes(header + b"".join(data for data, _ in clips))
    print(f"Fight 18: {len(clips)} clips, {sum(len(data) for data, _ in clips)} bytes")


def build_run_gun(source, out, level, name, prefix):
    """Funfair Fever and Rugged Ridge: the first take of each sound of shared/NAME_sfx_table.h, in IMA ADPCM."""
    if not list((source / "audio").glob(prefix + "_*_01.wav")):
        return
    table = (source.parent / f"shared/{name}_sfx_table.h").read_text(encoding="utf8")
    rows = [(i, row, float(vol), float(pitch)) for i, (row, count, vol, pitch) in
            enumerate(re.findall(r'\{"(\w+)", (\d+), ([\d.]+)f, ([\d.]+)f\}', table)) if int(count)]
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, [(source / f"audio/{prefix}_{row}_01.wav", row.endswith("_loop"), pitch)
                                         for _, row, _, pitch in rows],
                              chunksize=2))
    header = bytearray(64*8)
    for (i, _, vol, _), (data, gain) in zip(rows, clips):
        struct.pack_into("<IHH", header, i*8, len(data), int(gain*256), int(vol*.62*256))
    (out/"audio"/f"fight{level}.bin").write_bytes(header + b"".join(data for data, _ in clips))
    print(f"Fight {level}: {len(clips)} clips, {sum(len(data) for data, _ in clips)} bytes")


def build_isle1_rg(source, out, level, kind, prefix, loops):
    """Forest Follies and Treetop Trouble: first take of shared/{kind}_sfx_table.h in IMA ADPCM."""
    wav = source / "audio"
    if not list(wav.glob(prefix + "_*_01.wav")):
        return
    table = (source.parent / f"shared/{kind}_sfx_table.h").read_text(encoding="utf8")
    rows = re.findall(r'\{"([^"]*)", (\d+), ([\d.]+)f,', table)
    assert len(rows) == (24 if level == 6 else 20), kind
    heard = [(i, wav / f"{prefix}_{name}_01.wav", float(vol), i in loops)
             for i, (name, count, vol) in enumerate(rows) if int(count)]
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, [(path, loop) for _, path, _, loop in heard], chunksize=2))
    header = bytearray(64*8)
    for (i, _, vol, _), (data, gain) in zip(heard, clips):
        struct.pack_into("<IHH", header, i*8, len(data), int(gain*256), int(vol*.62*256))
    (out/"audio"/f"fight{level}.bin").write_bytes(header + b"".join(data for data, _ in clips))
    print(f"Fight {level}: {len(clips)} clips, {sum(len(data) for data, _ in clips)} bytes")


def build_weapons(source, out):
    """WSP1: one row per game_weapon_sfx bit, 16 variants per row."""
    pc = source.parent / "shared"
    definition = (pc / "weapon_sfx.cpp").read_text(encoding="utf8")
    ffi = (pc / "ffi_core.h").read_text(encoding="utf8")
    bits = dict(re.findall(r"const uint32_t (WSFX_\w+)\s*=\s*1u << (\d+)", ffi))
    groups = {}
    for pattern, n, volume, key in re.findall(
            r'\{"assets/audio/([^"]+)", (\d+), ([\d.]+)f, (WSFX_\w+),', definition):
        groups[int(bits[key])] = ([pattern % i for i in range(1, int(n)+1)], float(volume))
    groups[int(bits["WSFX_LOOP_SPREAD"])] = (["wsfx_spread_loop.wav"], .20)
    groups[int(bits["WSFX_LOOP_HOMING"])] = (["wsfx_homing_loop.wav"], .75)
    if set(groups) != set(range(14)) | {16,17}:
        raise ValueError("Weapon SFX table does not match the PSP mixer")
    header, data = bytearray(18*16*8), bytearray()
    for bit, (files, vol) in sorted(groups.items()):
        if not 1 <= len(files) <= 16:
            raise ValueError(files)
        for i, name in enumerate(files):
            append_clip(header, data, bit*16+i, source/"audio"/name, vol)
    (out/"audio"/"weapons.bin").write_bytes(b"WSP1"+header+data)
    print(f"Weapon SFX: {sum(len(files) for files,_ in groups.values())} clips, {len(data)} bytes")


def build_supers(source, out):
    """SUA1: sounds of Super Arts II and III, in the order of super_audio.cpp, in IMA ADPCM."""
    rows = [("super_invincibility", .62), ("super_ghost", .5), *((f"super_ghost_voice_{i:02d}", .5) for i in range(1, 5)),
            ("super_beam_hit", .56)]
    with ProcessPoolExecutor(4) as pool:
        clips = list(pool.map(ima_clip, [(source / f"audio/sfx_{name}.wav", False) for name, _ in rows]))
    header = b"".join(struct.pack("<IHH", len(data), int(gain*256), int(vol*256)) for (_, vol), (data, gain) in zip(rows, clips))
    (out/"audio"/"supers.bin").write_bytes(b"SUA1" + header + b"".join(data for data, _ in clips))
    print(f"Super Arts II and III: {[len(data) for data, _ in clips]} bytes")


# Extra takes of a sound of the Isle 1 bosses. Without a limit Goopy would need 0.55 MB more, and each 256 KB of sound in
# the heap is a page less for the drawings.
TAKES_ROOM = 272 * 1024
# Goopy: the bits of SLIME_SFX_* (small jump, land and punch; the big ones are at 32), and at 13 and 14 the two sounds that
# go with the intro and the splat. Volumes and takes of play_slime_sfx (platforms/pc/audio_sfx_levels.cpp).
SLIME_SOUNDS = {
    0: ("intro", 0, .70), 1: ("blink", 3, .55), 2: ("small_jump", 4, .55), 3: ("small_land", 5, .52),
    4: ("stretch_punch", 2, .60), 5: ("transform", 0, .66), 6: ("big_death", 0, .76), 7: ("tomb_drop", 0, .80),
    8: ("tomb_slide", 5, .55), 9: ("tomb_splat", 5, .75), 10: ("tomb_taunt", (1, 2, 4, 5), .55), 11: ("tomb_death", 0, .82),
    13: ("tiphat", 3, .62), 14: ("tomb_splat_start", 0, .80),
    32: ("big_jump", 5, .62), 33: ("big_land", 6, .62), 34: ("big_punch", 4, .70),
}


def extra_takes(takes, loops):
    """[(sound, path)]: the second take of every sound, then the third ones... while they fit in TAKES_ROOM."""
    spare = []
    for i, paths in takes.items():
        if i not in loops:
            spare += [(turn, path.stat().st_size, i, path) for turn, path in enumerate(paths[1:], 1)]
    chosen, used = [], 0
    for turn, size, i, path in sorted(spare):
        if used + size // 8 <= TAKES_ROOM and len(chosen) < 64:
            used += size // 8
            chosen.append((i, turn, path))
    return [(i, path) for i, _, path in sorted(chosen)]


def build_palace(source, out, level, name):
    """A level of King Dice's palace: what platforms/pc/dice_NAME_audio.h plays, with the volumes and takes of palace_sfx.h."""
    if not (source / f"audio/sfx_dice_{name}_0.wav").is_file():
        return
    pc = source.parent / "platforms/pc"
    table = re.split(rf"\bnamespace {name}\s", (pc / "palace_sfx.h").read_text(encoding="utf8"))[1].split("\nnamespace ")[0]
    keys = re.findall(r"^\s+(\w+), // ", re.search(r"enum Key\s*\{(.*?)\}", table, re.S)[1], re.M)
    rows = [(int(clip), float(vol), float(pitch)) for clip, vol, pitch in
            re.findall(r"\{(\d+), ([\d.]+)f, ([\d.]+)f, \w+\}", table)]
    spans = [(int(a), int(n)) for a, n in re.findall(r"\{(\d+), (\d+)\}", table)]
    assert len(spans) == len(keys) and sum(n for _, n in spans) == len(rows)
    code = (pc / f"dice_{name}_audio.h").read_text(encoding="utf8")
    # `suena` is what some of them call s.cue(key, ...) through.
    heard = dict((key, kind == "s.loop") for kind, key in re.findall(r"(s\.cue|s\.loop|suena)\((\w+),", code) if key != "key")
    assert set(heard) <= set(keys)
    jobs, takes = [], {}
    for i, (key, (first, count)) in enumerate(zip(keys, spans)):
        if key not in heard:
            continue
        mine = {clip: (vol, pitch) for clip, vol, pitch in rows[first:first + count]}
        files = [source / f"audio/sfx_dice_{name}_{clip}.wav" for clip in mine]
        vol, pitch = next(iter(mine.values()))
        if not any(v for v, _ in mine.values()):
            continue  # Silent in the scene (chips_death): not worth its memory nor a voice.
        jobs.append((i, files[0], heard[key], pitch, vol))
        takes[i] = files
    extra = extra_takes(takes, {i for i, _, loop, _, _ in jobs if loop})
    pitches = {i: pitch for i, _, _, pitch, _ in jobs}
    with ProcessPoolExecutor(max_workers=4) as pool:
        clips = list(pool.map(ima_clip, [(path, loop, pitch) for _, path, loop, pitch, _ in jobs], chunksize=2))
        more = list(pool.map(ima_clip, [(path, False, pitches[i]) for i, path in extra], chunksize=2))
    header, tail = bytearray(64 * 8), bytearray(64 * 8)
    for (i, _, _, _, vol), (data, gain) in zip(jobs, clips):
        struct.pack_into("<IHH", header, i * 8, len(data), int(gain * 256), int(vol * .65 * .62 * 256))
    for k, ((i, _), (data, gain)) in enumerate(zip(extra, more)):
        struct.pack_into("<IHH", tail, k * 8, len(data), int(gain * 256), i)
    payload = b"".join(data for data, _ in clips) + bytes(tail) + b"".join(data for data, _ in more)
    (out / "audio" / f"fight{level}.bin").write_bytes(header + payload)
    print(f"Fight {level}: {len(clips)}+{len(more)} clips, {len(payload)} bytes (IMA)")


def build_banks(source, out):
    build_weapons(source, out)
    build_palace(source, out, 28, "rey")
    build_palace(source, out, 29, "booze")
    build_palace(source, out, 30, "chips")
    build_palace(source, out, 31, "cigar")
    build_palace(source, out, 32, "domino")
    build_palace(source, out, 33, "eightball")
    build_palace(source, out, 36, "rabbit")
    build_palace(source, out, 37, "roulette")
    build_supers(source, out)
    build_plane_boss(source, out, 14, "djimmi", ("Magic", "QuietMagic", "PillarHum", "PillarCrack"))
    build_plane_boss(source, out, 15, "wally", ("Death", "Feathers", "Orbit"))
    build_plane_boss(source, out, 22, "mermaid", ("SummonLoop", "MerdusaZapLoop"))
    build_plane_boss(source, out, 20, "robot", ("OrbSparkLoop", "MagnetArmsLoop", "DiamondAttackLoop", "Headspin"), isle3_table)
    build_plane_boss(source, out, 34, "dice_horse", ("FlyingHorseDeathLoop",), palace_table, 10, 12)
    build_plane_boss(source, out, 35, "dice_memory", ("MemoryMonkeyCraneMovement", "MemoryMonkeyShake", "MemoryMonkeyDeath"),
                     palace_table, 10, 12)
    build_clown(source, out)
    build_baroness(source, out)
    build_grim(source, out)
    build_bee(source, out)
    build_pirate(source, out)
    build_mouse(source, out)
    build_sally(source, out)
    build_train(source, out)
    build_isle1_rg(source, out, 6, "forest", "fst", ())
    build_isle1_rg(source, out, 7, "tree", "tst", tuple(range(12, 20)))
    build_run_gun(source, out, 24, "circus", "csf")
    build_run_gun(source, out, 26, "mountain", "mtsf")
    pc = source.parent / "shared"
    wav = source / "audio"
    banks = {i: {} for i in range(1, 6)}
    takes = {i: {} for i in range(1, 6)}
    for level, boss, prefix in [(3, "frogs", "frg"), (4, "flower", "flw"), (5, "blimp", "blp")]:
        table = (pc / f"{boss}_sfx_table.h").read_text(encoding="utf8")
        groups = re.findall(r'static const \w+ \w+\[\w+\] = \{(.*?)\};', table, re.S)
        assert len(groups) >= 2
        for start, group in zip([0, 32, 40], groups):
            for i, (name, count, vol) in enumerate(re.findall(r'\{"(.*?)", (\d+), ([\d.]+)f\}', group)):
                if int(count):
                    banks[level][start+i] = (wav / f"{prefix}_{name}_01.wav", float(vol)*.62)
                    takes[level][start+i] = [wav / f"{prefix}_{name}_{k:02}.wav" for k in range(1, int(count)+1)]

    def choose(name):
        for suffix in ("", "_1", "_01"):
            path = wav / f"sfx_{name}{suffix}.wav"
            if path.exists():
                return path, .56
        raise ValueError(name)

    header = (pc / "ffi_core.h").read_text(encoding="utf8")
    for key, bit in re.findall(r'const uint32_t (DEVIL(?:_P3)?_SFX_\w+)\s*=\s*1u << (\d+)', header):
        name = key.lower().replace("_sfx_", "_")
        if name == "devil_player_scared":
            name = "player_intro_scared"
        banks[1][int(bit) + (32 if key.startswith("DEVIL_P3") else 0)] = choose(name)
    for i, (name, count, vol) in SLIME_SOUNDS.items():
        numbers = count if isinstance(count, tuple) else range(1, count+1)
        files = [wav / f"sfx_slime_{name}_{k:02}.wav" for k in numbers] or [wav / f"sfx_slime_{name}.wav"]
        banks[2][i] = (files[0], vol)
        takes[2][i] = files
    banks[2][12] = (choose("boss_explo")[0], .85)
    # Todos los fight*.bin del juego usan IMA ADPCM (4 bits/muestra).
    # Los bucles no recortan silencio final ni aplican fade-out.
    bank_loops = {
        1: (),                           # Devil: solo disparos sueltos
        2: (),                           # Slime (Goopy): solo disparos sueltos
        3: set(range(32, 41)),           # Frogs: FROGS_LOOPS en bits 32..40
        4: {32, 33},                     # Flower: laser_hold y gat_loop en bits 32..33
        5: {1, 4, 19, 32, 33, 36},       # Blimp: pedal, const, wheel, engine, fire_loop, ticktock
    }
    for level, table in banks.items():
        items = sorted(table.items())
        loops = bank_loops[level]
        extra = extra_takes(takes[level], loops)
        with ProcessPoolExecutor(max_workers=4) as pool:
            clips = list(pool.map(ima_clip, [(path, i in loops) for i, (path, _) in items], chunksize=2))
            more = list(pool.map(ima_clip, [(path, False) for _, path in extra], chunksize=2))
        header = bytearray(64*8)
        for (i, (_, vol)), (data, gain) in zip(items, clips):
            struct.pack_into("<IHH", header, i*8, len(data), int(gain*256), int(vol*256))
        payload = b"".join(data for data, _ in clips)
        if more:  # A second table behind the first bank: its third number is the sound that each take belongs to.
            tail = bytearray(64*8)
            for k, ((i, _), (data, gain)) in enumerate(zip(extra, more)):
                struct.pack_into("<IHH", tail, k*8, len(data), int(gain*256), i)
            payload += tail + b"".join(data for data, _ in more)
        if len(payload) > 5*1024*1024:
            raise ValueError(f"Bank {level} exceeds 5 MiB")
        (out/"audio"/f"fight{level}.bin").write_bytes(header + payload)
        print(f"Fight {level}: {len(items)}+{len(more)} clips, {len(payload)} bytes (IMA)")
