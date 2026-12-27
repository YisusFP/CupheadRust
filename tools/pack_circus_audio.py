"""Convierte los AudioClip de Funfair Fever a assets/audio/csf_<clave>_NN.wav (22050 Hz, estereo, 16 bit), la musica a
assets/audio/bgm_circus.wav y genera shared/circus_sfx_table.h.

Claves, clips, volumen (AudioSource.m_Volume) y pitch salen del AudioManager de scene_level_platforming_2_1F.unity. Las
filas 0-20 son los bits SFX_* del core (levels/circus/enemies/mod.rs); el resto lo decide shared/circus_fx.cpp. Las dos
ultimas son bucles (PlayLoop). circus_pole_guy_idle, circus_pole_guy_falling y circus_pretzel_jump no van: ningun clip
los llama y no suenan en las trazas de Steam. level_explosion_boss_death es de Level_Audio.prefab. La musica (MUS_FunfairFever) esta en su AssetBundle.

Uso: python3 pack_circus_audio.py [Assets] (por defecto, el export de unity_extract.py). Necesita ffmpeg, y UnityPy para
la musica.
"""
import subprocess
import sys
import tempfile
from pathlib import Path

import unity_extract

ROOT = Path(__file__).resolve().parents[1]
BUNDLE = 'StreamingAssets/AssetBundles/music_mus_funfairfever'
P, Q = 'sfx_level_platform_', 'sfx_level_platforming_'
# (nombre, clip, tomas, volumen, pitch)
ROWS = [
    ('bell', 'sfx_coin_pickup', [3], 0.666, 0.4),
    ('runner_death', 'sfx_frogs_tall_firefly_death', range(1, 5), 0.65, 0.62),
    ('generic_death', 'sfx_pirate_dogfish_death_poof', range(1, 3), 0.6, 1),
    ('balloon_hit', Q + 'ball_runner_death', range(1, 4), 0.302, 1.55),
    ('balloon_death', P + 'balloon_death', range(1, 5), 1, 1),
    ('cannon_shoot', P + 'cannon_shoot', range(1, 5), 1, 1),
    ('cannon_droop', P + 'cannon_droop', [1], 1, 1),
    ('plank_target', P + 'plank_platform_target_hit', range(1, 5), 0.6, 1),
    ('plank_drop', P + 'plank_platform_drop', range(1, 5), 0.6, 1),
    ('plank_raise', P + 'plank_platform_raise', range(1, 5), 0.6, 1),
    ('magician_appear', P + 'magician_appears', range(1, 5), 1, 1),
    ('magician_intro', P + 'magician_attack_intro', range(1, 5), 1, 1),
    ('magician_outro', P + 'magician_attack_outro', range(1, 5), 1, 1),
    ('pole_fall', '', [], 0, 1),
    ('pole_death', P + 'pole_guy_death', range(1, 5), 0.4, 1),
    ('arcade_attack', Q + 'arcade_attack', range(1, 5), 0.95, 1),
    ('arcade_death', Q + 'arcade_death', range(1, 3), 0.75, 1),
    ('hotdog_dance', P + 'hotdog_dance', range(1, 11), 0.6, 1),
    ('hotdog_shoot', P + 'hotdog_projectile_shoot', range(1, 6), 1, 1),
    ('hotdog_death', P + 'hotdog_death', [1], 1, 1),
    ('tramp_bounce', P + 'trampoline_bounce', range(1, 9), 1, 1),
    ('boss_blast', 'sfx_level_knockout_boom', [1], 0.8, 1),
    ('coin', 'sfx_coin_pickup', [1, 3], 0.666, 1),
    ('runner_idle', Q + 'ball_runner_idle', range(1, 7), 0.1, 1),
    ('balloon_boy', 'sfx_platforming_circus_balloon_idle', range(1, 5), 0.7, 1),
    ('balloon_girl', 'sfx_platforming_circus_balloon_idle', range(5, 11), 0.7, 1),
    ('tramp_snore', P + 'trampoline_sleep_boil', range(1, 6), 1, 1),
    ('tramp_sleep_intro', P + 'trampoline_sleep_intro', range(1, 5), 0.8, 1),
    ('tramp_sleep_outro', P + 'trampoline_sleep_outro', range(1, 7), 0.6, 1),
    ('magic_loop', P + 'magician_magic_loop', [1], 0.1, 1),
    ('tramp_loop', P + 'trampoline_idle_loop', [1], 0.4, 1),
]
LOOPS = 2  # las ultimas filas
TAKES = 10


def convert(src, dst):
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(src), '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le',
                    '-map_metadata', '-1', '-fflags', '+bitexact', str(dst)], check=True)


def music(assets, out):
    import UnityPy
    clip = next(o.read() for o in UnityPy.load(str(assets / BUNDLE)).objects if o.type.name == 'AudioClip')
    with tempfile.TemporaryDirectory() as tmp:
        raw = Path(tmp) / 'music.wav'
        raw.write_bytes(next(iter(clip.samples.values())))
        convert(raw, out / 'bgm_circus.wav')


def header():
    n = len(ROWS)
    c = ['#pragma once', '// GENERADO por tools/pack_circus_audio.py (AudioManager de scene_level_platforming_2_1F).',
         '// Fila k = bit k de circus_fx_tick; las que pasan de CIRCUS_SFX_ONCE son bucles.',
         'struct CircusSfxDef { const char *name; int count; float vol, pitch; };', 'enum CircusSfx : int', '{']
    c += [f'    CIRCUS_SFX_{r[0].upper()} = {i},' for i, r in enumerate(ROWS)]
    c += [f'    CIRCUS_SFX_ONCE = {n - LOOPS},', f'    CIRCUS_SFX_ROWS = {n}', '};',
          f'const int CIRCUS_SFX_TAKES = {TAKES};', 'static const CircusSfxDef CIRCUS_SFX[CIRCUS_SFX_ROWS] = {']
    c += [f'    {{"{name}", {len(takes)}, {vol:.3f}f, {pitch:.2f}f}},' for name, _, takes, vol, pitch in ROWS]
    (ROOT / 'shared/circus_sfx_table.h').write_text('\n'.join(c + ['};', '']), encoding='utf8')


def main(assets):
    out = ROOT / 'assets/audio'
    out.mkdir(parents=True, exist_ok=True)
    for name, clip, takes, *_ in ROWS:
        assert len(takes) <= TAKES
        for i, take in enumerate(takes):
            convert(assets / 'AudioClip' / f'{clip}_{take:02d}.ogg', out / f'csf_{name}_{i + 1:02d}.wav')
    music(assets, out)
    header()


if __name__ == '__main__':
    main(Path(sys.argv[1] if len(sys.argv) > 1 else unity_extract.UNITY_ASSETS))
