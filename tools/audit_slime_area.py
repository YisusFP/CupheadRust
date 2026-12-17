"""Auditoria rapida de area (px) de los sprites unicos por grupo, sin decodificar PNG."""
import os
import re
import struct

SPRITE_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\Sprite"
CLIP_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-probas"
CLIP_DIR = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets\AnimationClip"


def build_map():
    out = {}
    for fname in os.listdir(SPRITE_DIR):
        if not fname.endswith(".asset.meta") or "slime" not in fname:
            continue
        with open(os.path.join(SPRITE_DIR, fname), "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(300)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            out[m.group(1)] = fname[: -len(".asset.meta")]
    return out


def sprite_area(name):
    path = os.path.join(SPRITE_DIR, name + ".asset")
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    vc = int(re.search(r"m_VertexCount:\s*(\d+)", txt).group(1))
    vd = bytes.fromhex(re.search(r"_typelessdata:\s*([0-9a-fA-F]+)", txt).group(1))
    stride = len(vd) // vc
    xs, ys = [], []
    for i in range(vc):
        vx, vy, _z, _u, _v = struct.unpack_from("<fffff", vd, i * stride)
        xs.append(vx)
        ys.append(vy)
    return (max(xs) - min(xs)) * (max(ys) - min(ys))


def clip_names(clip, gmap):
    path = os.path.join(CLIP_DIR, clip + ".anim")
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    pptr = re.search(r"m_PPtrCurves:\n(.*?)\n  m_SampleRate", txt, re.S).group(1)
    first = re.search(r"- curve:\n(.*?)(?=\n    attribute:|\n  - curve:|\Z)", pptr, re.S).group(1)
    names = []
    for m in re.finditer(r"value:\s*\{fileID:\s*(-?\d+), guid:\s*([0-9a-fA-F]+)", first):
        if int(m.group(1)) != 0:
            n = gmap.get(m.group(2))
            if n:
                names.append(n)
    return names


GROUPS = {
    "small": ["anim_level_slime_small_slime_jump_squish_start", "anim_level_slime_small_slime_jump_squish_loop",
              "anim_level_slime_small_slime_jump_squish_end", "anim_level_slime_small_slime_jump_up",
              "anim_level_slime_small_slime_jump_up_turn", "anim_level_slime_small_slime_jump_down",
              "anim_level_slime_small_slime_jump_down_turn", "anim_level_slime_small_slime_jump_apex",
              "anim_level_slime_small_slime_punch_start", "anim_level_slime_small_slime_punch_start_turn",
              "anim_level_slime_small_slime_punch_pre_hold", "anim_level_slime_small_slime_punch_hold",
              "anim_level_slime_small_slime_punch_end", "anim_level_slime_small_slime_intro",
              "anim_level_slime_small_slime_intro_loop", "anim_level_slime_small_slime_transform"],
    "big": ["anim_level_slime_big_slime_jump_squish_start", "anim_level_slime_big_slime_jump_squish_loop",
            "anim_level_slime_big_slime_jump_squish_end", "anim_level_slime_big_slime_jump_up",
            "anim_level_slime_big_slime_jump_up_turn", "anim_level_slime_big_slime_jump_down",
            "anim_level_slime_big_slime_jump_down_turn", "anim_level_slime_big_slime_jump_apex",
            "anim_level_slime_big_slime_punch_start", "anim_level_slime_big_slime_punch_start_turn",
            "anim_level_slime_big_slime_punch_pre_hold", "anim_level_slime_big_slime_punch_hold",
            "anim_level_slime_big_slime_punch_end", "anim_level_slime_big_slime_punch_blink_start",
            "anim_level_slime_big_slime_punch_blink_start_turn", "anim_level_slime_big_slime_punch",
            "anim_level_slime_big_slime_death_ground", "anim_level_slime_big_slime_death_falling",
            "anim_level_slime_big_slime_death_loop", "anim_level_slime_big_slime_death_early_knockout"],
    "fx": ["anim_level_slime_big_slime_explode", "anim_level_slime_big_slime_dust_a", "anim_level_slime_big_slime_dust_b"],
    "tomb": ["anim_level_slime_tombstone_land", "anim_level_slime_tombstone_move_left_start",
             "anim_level_slime_tombstone_move_left", "anim_level_slime_tombstone_move_right_start",
             "anim_level_slime_tombstone_move_right", "anim_level_slime_tombstone_turn_left_to_right",
             "anim_level_slime_tombstone_turn_right_to_left", "anim_level_slime_tombstone_smash_start",
             "anim_level_slime_tombstone_smash_pre_hold", "anim_level_slime_tombstone_smash",
             "anim_level_slime_tombstone_death", "anim_level_slime_tombstone_dust_start",
             "anim_level_slime_tombstone_dust_loop", "anim_level_slime_tombstone_dust_end",
             "anim_level_slime_tombstone_dust_start_end", "anim_level_slime_tombstone_dirt",
             "anim_level_slime_tombstone_slam_dust_front", "anim_level_slime_tombstone_slam_dust_back"],
    "qmark": ["anim_level_slime_question_mark_a_start", "anim_level_slime_question_mark_b_loop",
              "anim_level_slime_question_mark_c_end"],
}


def main():
    gmap = build_map()
    for group, clips in GROUPS.items():
        names = set()
        for c in clips:
            names.update(clip_names(c, gmap))
        total = 0
        biggest = (0, "")
        for n in names:
            try:
                a = sprite_area(n)
            except FileNotFoundError:
                continue
            total += a
            if a > biggest[0]:
                biggest = (a, n)
        print(f"{group:6s} unique={len(names):3d} area={total/1e6:6.2f}M px  biggest={biggest[1]} {biggest[0]/1e3:.0f}k")


if __name__ == "__main__":
    main()
