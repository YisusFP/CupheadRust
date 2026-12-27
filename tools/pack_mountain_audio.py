"""Convierte los AudioClip de Rugged Ridge a assets/audio/mtsf_<clave>_NN.wav (22050 Hz, estereo, 16 bit), la musica a
assets/audio/bgm_mountain.wav y genera shared/mountain_sfx_table.h.

Claves, clips, volumen (AudioSource.m_Volume) y pitch salen del AudioManager de scene_level_platforming_3_2F.unity. Las
filas 0-24 son los bits SFX_* del core (levels/mountain/enemies/mod.rs); el resto lo decide shared/mountain_fx.cpp. Las
dos ultimas son bucles (PlayLoop). Sin clip: lift_loop_on (el bucle es otra fila) y platform_break
(SmallExplosion_Only no lleva sonido). level_platform_propellor_loop suena en las trazas, pero esa clave no esta en el
AudioManager de la escena. MudmanBigSpawnSFX y MudmanSmallSpawnSFX tienen las claves cruzadas en el juego.

Uso: python3 pack_mountain_audio.py [Assets] (por defecto, el export de unity_extract.py). Necesita ffmpeg con libvorbis.
"""
import subprocess
import sys
from pathlib import Path

import fsb_vorbis
import unity_extract
from pack_circus_audio import convert

ROOT = Path(__file__).resolve().parents[1]
BUNDLE = 'StreamingAssets/AssetBundles/music_mus_3_2'
C = 'sfx_platforming_castle_'
# (nombre, clip, tomas, volumen, pitch)
ROWS = [
    ('miner_spawn', C + 'miner_spawn', 4, 0.7, 1),
    ('miner_throw', C + 'miner_throw_pick', 5, 0.7, 1),
    ('miner_catch', C + 'miner_catch_pick', 5, 0.7, 1),
    ('generic_death', 'sfx_pirate_dogfish_death_poof', 2, 0.6, 1),
    ('imp_spawn', C + 'imp_spawn', 5, 0.7, 1),
    ('imp_land', C + 'imp_land', 5, 0.35, 1),
    ('imp_death', 'sfx_frogs_tall_firefly_death', 4, 0.65, 0.85),
    ('mud_spawn', C + 'mudman_large_spawn', 4, 0.5, 1),
    ('mud_death', C + 'mudman_small_death', 4, 1, 1),
    ('mud_big_death', C + 'mudman_large_death', 4, 1, 1),
    ('dragon_spawn', C + 'mini_dragon_spawn', 3, 0.12, 1),
    ('dragon_attack', C + 'mini_dragon_attack', 4, 0.7, 1.35),
    ('dragon_death', C + 'mini_dragon_death', 3, 1, 1),
    ('lion_roar', C + 'rock_lion_roar', 2, 0.7, 1),
    ('lion_death', C + 'rock_lion_death', 2, 0.7, 1),
    ('wall_spawn', C + 'mountain_wall_spawn', 2, 1, 1),
    ('wall_attack', C + 'mountain_wall_attack', 5, 0.7, 1),
    ('wall_death', C + 'mountain_wall_death', 2, 0.5, 1),
    ('oil_bounce', C + 'mountain_wall_oil_bounce', 10, 0.15, 1),
    ('giant_step', C + 'giant_rock_chase_footstep', 8, 0.5, 1),
    ('giant_fall', C + 'giant_rock_chase_death', 0, 0.7, 1),
    ('lift_start', C + 'lift_start', 0, 1, 1),
    ('lift_loop_on', None, None, 0, 1),
    ('lift_end', C + 'lift_end', 0, 1, 1),
    ('platform_break', None, None, 0, 1),
    ('coin', 'sfx_coin_pickup', 3, 0.666, 1),
    ('mud_big_spawn', C + 'mudman_small_spawn', 4, 0.45, 1.25),
    ('scale_up', C + 'scales_tip_up', 2, 0.25, 1),
    ('scale_down', C + 'scales_tip_down', 2, 0.25, 1),
    ('giant_peer', C + 'giant_head_peer', 2, 1, 1),
    ('flamer_loop', C + 'flamer_loop', 0, 0.35, 1),
    ('lift_loop', C + 'lift_loop', 0, 0.1, 1),
]
LOOPS = 2  # las ultimas filas
TAKES = 10


def sources(clip, takes):
    """0 tomas: un clip sin numero."""
    if clip is None:
        return []
    return [f'{clip}_{i:02d}.ogg' for i in range(1, takes + 1)] if takes else [clip + '.ogg']


def header():
    n = len(ROWS)
    c = ['#pragma once', '// GENERADO por tools/pack_mountain_audio.py (AudioManager de scene_level_platforming_3_2F).',
         '// Fila k = bit k de mountain_fx_tick; las que pasan de MOUNTAIN_SFX_ONCE son bucles.',
         'struct MountainSfxDef { const char *name; int count; float vol, pitch; };', 'enum MountainSfx : int', '{']
    c += [f'    MOUNTAIN_SFX_{r[0].upper()} = {i},' for i, r in enumerate(ROWS)]
    c += [f'    MOUNTAIN_SFX_ONCE = {n - LOOPS},', f'    MOUNTAIN_SFX_ROWS = {n}', '};',
          f'const int MOUNTAIN_SFX_TAKES = {TAKES};', 'static const MountainSfxDef MOUNTAIN_SFX[MOUNTAIN_SFX_ROWS] = {']
    c += [f'    {{"{name}", {len(sources(clip, takes))}, {vol:.3f}f, {pitch:.2f}f}},' for name, clip, takes, vol, pitch in ROWS]
    (ROOT / 'shared/mountain_sfx_table.h').write_text('\n'.join(c + ['};', '']), encoding='utf8')


def music(assets, out):
    ogg = fsb_vorbis.clip_to_ogg(assets / BUNDLE)
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'ogg', '-i', '-', '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le', '-map_metadata',
                    '-1', '-fflags', '+bitexact', str(out / 'bgm_mountain.wav')], input=ogg, check=True)


def main(assets):
    assert len(ROWS) <= 32
    out = ROOT / 'assets/audio'
    out.mkdir(parents=True, exist_ok=True)
    for name, clip, takes, *_ in ROWS:
        for i, source in enumerate(sources(clip, takes)):
            convert(assets / 'AudioClip' / source, out / f'mtsf_{name}_{i + 1:02d}.wav')
    music(assets, out)
    header()


if __name__ == '__main__':
    main(Path(sys.argv[1] if len(sys.argv) > 1 else unity_extract.UNITY_ASSETS))
