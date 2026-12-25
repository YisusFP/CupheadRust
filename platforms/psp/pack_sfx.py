"""One mono sample per event bit. The runtime holds just the selected fight's bank."""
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


def build_banks(source, out):
    build_weapons(source, out)
    pc = source.parent / "shared"
    wav = source / "audio"
    banks = {i: {} for i in range(1, 6)}
    for level, boss, prefix in [(3, "frogs", "frg"), (4, "flower", "flw"), (5, "blimp", "blp")]:
        table = (pc / f"{boss}_sfx_table.h").read_text(encoding="utf8")
        groups = re.findall(r'static const \w+ \w+\[\w+\] = \{(.*?)\};', table, re.S)
        assert len(groups) >= 2
        for start, group in zip([0, 32, 40], groups):
            for i, (name, count, vol) in enumerate(re.findall(r'\{"(.*?)", (\d+), ([\d.]+)f\}', group)):
                if int(count):
                    banks[level][start+i] = (wav / f"{prefix}_{name}_01.wav", float(vol)*.62)

    for level,kind,prefix in ((6,"forest","fst"),(7,"tree","tst")):
        table=(pc / f"{kind}_sfx_table.h").read_text(encoding="utf8")
        rows=re.findall(r'\{"([^"]*)", (\d+), ([\d.]+)f,',table)
        assert len(rows)==(24 if level==6 else 20),kind
        banks[level]={i:(wav/f"{prefix}_{name}_01.wav",float(vol)*.62)
                      for i,(name,count,vol) in enumerate(rows) if int(count)}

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
    for i, key in enumerate(("intro blink small_jump small_land stretch_punch transform big_death "
                             "tomb_drop tomb_slide tomb_splat tomb_taunt tomb_death").split()):
        banks[2][i] = choose("slime_"+key)
    for i, key in enumerate(["big_jump", "big_land", "big_punch"]):
        banks[2][32+i] = choose("slime_"+key)
    banks[2][12] = choose("boss_explo")
    # Beppi: one clip per event of platforms/pc/clown_audio.h. The last three but one are the loops of the train.
    if (wav / "sfx_clown_0.wav").is_file():
        banks[12] = {i: (wav / f"sfx_clown_{i}.wav", (.28 if 26 <= i <= 28 else .65)*.62) for i in range(30)}
    # The Baroness: the first clip of each group in platforms/pc/baroness_sfx_table.h, at the volume it has there.
    table = source.parent / "platforms/pc/baroness_sfx_table.h"
    if (wav / "sfx_baroness_0.wav").is_file():
        groups = re.findall(r"\{([\d.]+)f, \d+, \{(\d+)", table.read_text(encoding="utf8"))
        banks[13] = {i: (wav / f"sfx_baroness_{clip}.wav", float(vol)*.62) for i, (vol, clip) in enumerate(groups)}
    for level, table in banks.items():
        header = bytearray(64*8)
        data = bytearray()
        for i, (path, vol) in sorted(table.items()):
            append_clip(header, data, i, path, vol)
        if len(data)>5*1024*1024:
            raise ValueError(f"Bank {level} exceeds 5 MiB")
        (out/"audio"/f"fight{level}.bin").write_bytes(header+data)
        print(f"Fight {level}: {len(table)} clips, {len(data)} bytes")
