"""Convierte los AudioClip originales de Ribby & Croaks a assets/audio/frg_<clave>_NN.wav (22050 Hz, estereo, 16 bit).
Claves, tomas y volumenes salen de scene_level_frogs.unity (AudioManager: key -> AudioSource.m_Volume).
Uso: UNITY_ASSETS=<ExportedProject/Assets> OUT=<carpeta assets/audio> python3 pack_frogs_audio.py"""
import os, subprocess

CLIPS = os.path.join(os.environ["UNITY_ASSETS"], "AudioClip")
OUT = os.environ["OUT"]

# (clave sin "level_frogs_", tomas, volumen del AudioSource). Primero los one-shot, luego los bucles.
KEYS = [
    ('short_fireball', ['sfx_frogs_short_fireball_01', 'sfx_frogs_short_fireball_02', 'sfx_frogs_short_fireball_03', 'sfx_frogs_short_fireball_04'], 0.8),
    ('short_clap_shock', ['sfx_frogs_short_clap_shock_01', 'sfx_frogs_short_clap_shock_02', 'sfx_frogs_short_clap_shock_03', 'sfx_frogs_short_clap_shock_04'], 1.0),
    ('short_clap_bounce', ['sfx_frogs_short_clap_bounce_01', 'sfx_frogs_short_clap_bounce_02', 'sfx_frogs_short_clap_bounce_03', 'sfx_frogs_short_clap_bounce_04'], 0.5),
    ('short_intro_start', ['sfx_frogs_short_intro_start_01'], 0.3),
    ('short_rolling_start', ['sfx_frogs_short_rolling_start_01'], 0.4),
    ('short_rolling_crash', ['sfx_frogs_short_rolling_crash_01'], 1.0),
    ('short_rolling_end', ['sfx_frogs_short_rolling_end'], 1.0),
    ('short_death', ['sfx_frogs_short_death_01', 'sfx_frogs_short_death_02', 'sfx_frogs_short_death_03', 'sfx_frogs_short_death_04', 'sfx_frogs_short_death_05'], 1.0),
    ('tall_death', ['sfx_frogs_tall_death_01', 'sfx_frogs_tall_death_02', 'sfx_frogs_tall_death_03', 'sfx_frogs_tall_death_04', 'sfx_frogs_tall_death_05'], 1.0),
    ('tall_intro_full', ['sfx_frogs_tall_intro_full_01'], 1.0),
    ('tall_fan_start', ['sfx_frogs_tall_fan_start_01'], 1.0),
    ('tall_fan_end', ['sfx_frogs_tall_fan_end_01'], 1.0),
    ('tall_spit_shoot', ['sfx_frogs_tall_spit_shoot_01', 'sfx_frogs_tall_spit_shoot_02', 'sfx_frogs_tall_spit_shoot_03', 'sfx_frogs_tall_spit_shoot_04', 'sfx_frogs_tall_spit_shoot_05', 'sfx_frogs_tall_spit_shoot_06'], 1.0),
    ('tall_firefly_death', ['sfx_frogs_tall_firefly_death_01', 'sfx_frogs_tall_firefly_death_02', 'sfx_frogs_tall_firefly_death_03', 'sfx_frogs_tall_firefly_death_04'], 0.4),
    ('tall_morph_end', ['sfx_frogs_tall_morph_end_01'], 1.0),
    ('morphed_open', ['sfx_frogs_morphed_open_01', 'sfx_frogs_morphed_open_02', 'sfx_frogs_morphed_open_03', 'sfx_frogs_morphed_open_04'], 1.0),
    ('morphed_mouth', ['sfx_frogs_morphed_mouth_01', 'sfx_frogs_morphed_mouth_02', 'sfx_frogs_morphed_mouth_03', 'sfx_frogs_morphed_mouth_04'], 1.0),
    ('morphed_arm_down', ['sfx_frogs_morphed_arm_down_01', 'sfx_frogs_morphed_arm_down_02', 'sfx_frogs_morphed_arm_down_03', 'sfx_frogs_morphed_arm_down_04'], 1.0),
    ('morphed_arm_up', ['sfx_frogs_morphed_arm_up_01', 'sfx_frogs_morphed_arm_up_02', 'sfx_frogs_morphed_arm_up_03', 'sfx_frogs_morphed_arm_up_04'], 1.0),
    ('morphed_attack', ['sfx_frogs_morphed_attack_01', 'sfx_frogs_morphed_attack_02', 'sfx_frogs_morphed_attack_03', 'sfx_frogs_morphed_attack_04'], 1.0),
    ('morphed_spin', ['sfx_frogs_morphed_spin_01', 'sfx_frogs_morphed_spin_02', 'sfx_frogs_morphed_spin_03'], 1.0),
    ('ball_platform_ball_launch', ['sfx_frogs_ball_platform_ball_launch_01', 'sfx_frogs_ball_platform_ball_launch_02', 'sfx_frogs_ball_platform_ball_launch_03', 'sfx_frogs_ball_platform_ball_launch_04', 'sfx_frogs_ball_platform_ball_launch_05'], 0.25),
    ('flame_platform_fire_burst', ['sfx_frogs_flame_platform_fire_burst_01', 'sfx_frogs_flame_platform_fire_burst_02', 'sfx_frogs_flame_platform_fire_burst_03', 'sfx_frogs_flame_platform_fire_burst_04'], 1.0),
    ('short_intro_loop', ['sfx_frogs_short_intro_loop_01'], 0.3),
    ('short_ragefist_attack_loop', ['sfx_frogs_short_ragefist_attack_loop_01'], 0.5),
    ('short_rolling_loop', ['sfx_frogs_short_rolling_loop_01'], 1.0),
    ('short_death_loop', ['sfx_frogs_short_death_loop_01'], 1.0),
    ('tall_fan_attack_loop', ['sfx_frogs_tall_fan_attack_loop_01'], 0.4),
    ('morphed_spin_loop', ['sfx_level_frogs_morphed_dial_spin_loop_01'], 0.5),
    ('platform_loop', ['sfx_level_frogs_platform_loop_01'], 0.4),
    ('flame_platform_fire_loop', ['sfx_frogs_flame_platform_fire_loop_05', 'sfx_frogs_flame_platform_fire_loop_06', 'sfx_frogs_flame_platform_fire_loop_07'], 0.3),
    ('morphed_death_loop', ['sfx_frogs_morphed_death_loop_01'], 1.0),
]

for key, clips, _ in KEYS:
    for i, stem in enumerate(clips, 1):
        src = os.path.join(CLIPS, stem + ".ogg")
        dst = os.path.join(OUT, "frg_%s_%02d.wav" % (key, i))
        subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", src, "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le", dst], check=True)
print("ok", sum(len(c) for _, c, _ in KEYS), "archivos")
