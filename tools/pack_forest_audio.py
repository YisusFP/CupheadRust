"""Convierte los AudioClip de los enemigos de Forest Follies a assets/audio/fst_<clave>_NN.wav (22050 Hz, estereo,
16 bit) y genera shared/forest_sfx_table.h.

La fila k de la tabla es el bit k de ForestEnemyView.sfx (FOREST_SFX_* de ffi_core.h); las filas 21 y 22 son los
sonidos de reposo de idle_audio_delayer_cr (BlobRunner y FlowerGrunt) y la 23 la moneda (ForestView.coin_events), que
el render dispara por su cuenta. Clips,
volumen (AudioSource.m_Volume) y pitch salen del AudioManager de scene_level_platforming_1_1F.unity (clave -> fuentes).
"level_platform_propellor_loop" no esta en ese AudioManager: en Steam no suena y aqui tampoco.

Uso: UNITY_ASSETS=<ExportedProject/Assets> OUT=<assets/audio> HDR=<forest_sfx_table.h> python3 pack_forest_audio.py
"""
import os
import subprocess

CLIPS = os.path.join(os.environ["UNITY_ASSETS"], "AudioClip")
OUT, HDR = os.environ["OUT"], os.environ["HDR"]


def ks(stem, n, vol, pitches=None):
    return [("%s_%02d" % (stem, i + 1), (pitches or [1.0] * n)[i]) for i in range(n)], vol


MAKER_IDLE = ks("sfx_platforming_acorn_maker_idle", 8, 0.2)
GRUNT_DEATH = ks("sfx_platforming_flowergrunt_death", 5, 0.7, [1.0, 1.0, 1.15, 0.95, 1.1])
SHELL_POP = ([("sfx_mermaid_turtle_shell_pop", 1.0)], 0.5)
# bit -> (clave, ([(clip, pitch)], volumen)); None = solo Stop
ROWS = {
    0: ("maker_idle", MAKER_IDLE),
    1: ("maker_grunt", ks("sfx_platforming_acorn_maker_grunt", 8, 0.1)),
    2: ("maker_death", ks("sfx_platforming_acorn_maker_death", 3, 0.4)),
    3: ("acorn_fly", ([("sfx_platforming_forest_acorn_fly_loop", 1.0)], 0.7)),
    5: ("acorn_drop", ks("sfx_platforming_forest_acorn_drop", 3, 0.7)),
    7: ("grunt_death", GRUNT_DEATH),
    8: ("grunt_death", GRUNT_DEATH),
    9: ("shell_pop", SHELL_POP),
    10: ("shell_pop", SHELL_POP),
    12: ("firefly_death", ks("sfx_frogs_tall_firefly_death", 4, 0.65)),
    13: ("blob_reform", ks("sfx_platforming_blobrunner_reform", 2, 0.5)),
    14: ("grunt_float", ks("sfx_platforming_flowergrunt_float", 4, 0.8)),
    15: ("grunt_land", ks("sfx_platforming_flowergrunt_float_land", 4, 0.8)),
    16: ("chomper_up", ks("sfx_platforming_forest_chomper_up", 3, 0.4)),
    17: ("chomper_bite", ks("sfx_platforming_forest_chomper_bite", 3, 0.45)),
    18: ("mush_shoot", ks("sfx_platforming_forest_mushroom_shoot", 3, 0.8)),
    19: ("lobber_shoot", ks("sfx_platforming_forest_lobber_shoot", 3, 0.7)),
    20: ("lobber_explode", ks("sfx_platforming_forest_lobber_projectile_explosion", 4, 1.0)),
    21: ("blob_idle", ks("sfx_platforming_blobrunner", 8, 0.6)),
    22: ("grunt_idle", ks("sfx_platforming_flowergrunt", 6, 0.8)),
    # LevelCoin.Collect: AudioManager.Play("level_coin_pickup") (fuentes 01, 03, 03 en la escena)
    23: ("coin_pickup", ([("sfx_coin_pickup_01", 1.0), ("sfx_coin_pickup_03", 1.0), ("sfx_coin_pickup_03", 1.0)], 0.45)),
}
N = 24
MAXV = 8


def main():
    done = set()
    rows = []
    for k in range(N):
        if k not in ROWS:
            rows.append('    {"", 0, 0.0f, {0}},')
            continue
        key, (clips, vol) = ROWS[k]
        for i, (stem, _p) in enumerate(clips, 1):
            dst = os.path.join(OUT, "fst_%s_%02d.wav" % (key, i))
            if dst in done:
                continue
            subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", os.path.join(CLIPS, stem + ".ogg"), "-ar", "22050",
                            "-ac", "2", "-c:a", "pcm_s16le", dst], check=True)
            done.add(dst)
        pitches = ", ".join("%.2ff" % p for _s, p in clips)
        rows.append('    {"%s", %d, %.2ff, {%s}},' % (key, len(clips), vol, pitches))
    open(HDR, "w").write(
        "#pragma once\n// Generado por tools/pack_forest_audio.py. Fila k = bit k de ForestEnemyView.sfx; 21-22 = reposo; 23 = moneda.\n"
        "struct ForestSfxDef { const char *name; int count; float vol; float pitch[%d]; };\n"
        "const int FOREST_SFX_ROWS = %d;\n"
        "const int FOREST_SFX_IDLE_BLOB = 21, FOREST_SFX_IDLE_GRUNT = 22, FOREST_SFX_COIN = 23;\n"
        "static const ForestSfxDef FOREST_SFX[%d] = {\n%s\n};\n" % (MAXV, N, N, "\n".join(rows)))
    print(len(done), "wav")


if __name__ == "__main__":
    main()
