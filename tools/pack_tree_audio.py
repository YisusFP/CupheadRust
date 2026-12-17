"""Convierte los AudioClip de Treetop Trouble a assets/audio/tst_<clave>_NN.wav (22050 Hz, estereo, 16 bit) y genera
shared/tree_sfx_table.h.

Claves, clips, volumen (AudioSource.m_Volume) y pitch salen del AudioManager de scene_level_platforming_1_2F.unity.
Las filas TREE_SFX_* son las que dispara tree_enemy_fx.cpp (eventos de la vista del core o de su estado visual); las
de bucle (PlayLoop) llevan loop = 1. La musica (MUS_TreetopTrouble) y el ambiente amb_treecave vienen de sus
AssetBundle (music_mus_treetoptrouble, music_sfx_platforming_amb_treecave) y se convierten aparte (UnityPy + ffmpeg):
assets/audio/bgm_tree.wav y assets/audio/tst_amb_treecave_01.wav.

Uso: UNITY_ASSETS=<ExportedProject/Assets> OUT=<assets/audio> HDR=<tree_sfx_table.h> python3 pack_tree_audio.py
"""
import os
import subprocess

CLIPS = os.path.join(os.environ["UNITY_ASSETS"], "AudioClip")
OUT, HDR = os.environ["OUT"], os.environ["HDR"]


def ks(stem, ids, vol, pitch=1.0):
    return [("%s_%02d" % (stem, i), pitch) for i in ids], vol


# (clave del AudioManager, ([(clip, pitch)], volumen), bucle)
ROWS = [
    ("woodpecker_attack", ks("sfx_platforming_woodpecker_attack_start", range(1, 7), 0.5), 0),
    ("beetle_death", ks("sfx_platforming_beetle_death", range(1, 5), 0.75), 0),
    ("ladybug_death", ks("sfx_platforming_ladybug_death", range(1, 5), 1.0), 0),
    ("ladybug_bounce", ks("sfx_platforming_ladybug_bounce", range(1, 7), 1.0), 0),
    ("log_attack", ks("sfx_level_platforming_log_attack", range(1, 5), 0.7), 0),
    ("log_death", ks("sfx_level_platforming_log_death", range(1, 5), 0.8), 0),
    ("mosq_step_on", ks("sfx_platforming_mosquito_step_on", range(1, 7), 0.5), 0),
    ("mosq_death", ks("sfx_level_veggies_Potato_Worm_Explode", range(1, 3), 1.0), 0),
    ("df_warning", ks("sfx_platforming_dragonfly_attack_warning_start", range(1, 5), 0.5), 0),
    ("df_attack", ks("sfx_platforming_dragonfly_attack_start", range(1, 5), 0.7), 0),
    ("df_death", ks("sfx_level_platforming_dragonfly_death", range(1, 5), 1.0), 0),
    ("coin_pickup", ks("sfx_coin_pickup", range(1, 4), 0.666), 0),
    ("ladybug_ground_fast", ks("sfx_platforming_ladybug_fast_ground", (2, 1), 0.45, 1.2), 1),
    ("ladybug_ground_slow", ks("sfx_platforming_ladybug_slow_ground", (1, 2), 0.45), 1),
    ("ladybug_bounce_slow", ks("sfx_platforming_ladybug_slow_bounce", (1, 2), 0.45), 1),
    ("ladybug_bounce_fast", ks("sfx_platforming_ladybug_fast_bounce", (1, 2), 0.45, 1.2), 1),
    ("beetle_idle", ks("sfx_platforming_beetle_idle", range(1, 4), 0.5), 1),
    ("mosq_loop", ks("sfx_platforming_mosquito_idle", (1, 2), 0.18), 1),
    ("mosq_struggle", ks("sfx_platforming_mosquito_struggle", (1,), 0.25), 1),
    ("amb_treecave", ([("amb_treecave", 1.0)], 0.35), 1),
]
MAXV = 8


def main():
    rows = []
    n = 0
    for key, (clips, vol), loop in ROWS:
        for i, (stem, _p) in enumerate(clips, 1):
            if key == "amb_treecave":
                continue  # sale del AssetBundle (ver arriba)
            dst = os.path.join(OUT, "tst_%s_%02d.wav" % (key, i))
            subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", os.path.join(CLIPS, stem + ".ogg"), "-ar", "22050",
                            "-ac", "2", "-c:a", "pcm_s16le", dst], check=True)
            n += 1
        pitches = ", ".join("%.2ff" % p for _s, p in clips)
        rows.append('    {"%s", %d, %.3ff, {%s}}, // loop=%d' % (key, len(clips), vol, pitches, loop))
    enum = "\n".join("    TREE_SFX_%s = %d," % (k.upper(), i) for i, (k, _c, _l) in enumerate(ROWS))
    loops = ", ".join(str(l) for _k, _c, l in ROWS)
    open(HDR, "w").write(
        "#pragma once\n// Generado por tools/pack_tree_audio.py (AudioManager de scene_level_platforming_1_2F).\n"
        "#include \"forest_sfx_table.h\"\n"
        "enum TreeSfx : int\n{\n%s\n    TREE_SFX_ROWS = %d\n};\n"
        "static const ForestSfxDef TREE_SFX[TREE_SFX_ROWS] = {\n%s\n};\n"
        "static const bool TREE_SFX_LOOP[TREE_SFX_ROWS] = {%s};\n" % (enum, len(ROWS), "\n".join(rows), loops))
    print(n, "wav")


if __name__ == "__main__":
    main()
