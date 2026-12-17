import os
import subprocess

UNITY_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
CLIP_DIR = os.path.join(UNITY_ASSETS, "AudioClip")
MUS_DIR = os.path.join(UNITY_ASSETS, "_CUPHEAD", "audio", "music")
from pathlib import Path
OUT_DIR = str(Path(__file__).resolve().parents[0] / "assets/audio")

SOUNDS = [
    ("bgm_veggies.wav",    os.path.join(MUS_DIR,  "bgm_level_veggies.ogg")),
    ("sfx_jump.wav",       os.path.join(CLIP_DIR, "sfx_player_jump_01.ogg")),
    ("sfx_dash.wav",       os.path.join(CLIP_DIR, "sfx_player_dash_01.ogg")),
    ("sfx_shoot.wav",      os.path.join(CLIP_DIR, "sfx_player_default_fire_start_01.ogg")),
    ("sfx_shoot_loop.wav", os.path.join(CLIP_DIR, "sfx_player_default_fire_loop_01.ogg")),
    ("sfx_parry.wav",      os.path.join(CLIP_DIR, "sfx_player_parry_slap_01.ogg")),
    ("sfx_hit.wav",        os.path.join(CLIP_DIR, "sfx_player_hit_01.ogg")),
    ("sfx_potato_spit.wav",os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Spit_01.ogg")),
    ("sfx_carrot_beam.wav",os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_MindMeld_BeamFire_01.ogg")),
    ("sfx_knockout.wav",   os.path.join(CLIP_DIR, "sfx_level_knockout_bell.ogg")),
    ("sfx_ex_fire.wav",    os.path.join(CLIP_DIR, "sfx_player_ex_forward_ground_01.ogg")),
    ("sfx_ex_hit.wav",        os.path.join(CLIP_DIR, "sfx_player_weapon_peashoot_ex_impact_01.ogg")),
    ("sfx_parry_full.wav",    os.path.join(CLIP_DIR, "sfx_player_parry_power_up_full.ogg")),
    ("sfx_land.wav",          os.path.join(CLIP_DIR, "sfx_player_land_ground_01.ogg")),
    ("sfx_parry_power.wav",   os.path.join(CLIP_DIR, "sfx_player_parry_power_up_hit_01.ogg")),
    ("sfx_damage_crack.wav",  os.path.join(CLIP_DIR, "sfx_player_damage_crack_level1.ogg")),
    ("sfx_potato_ground.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_RiseGround.ogg")),
    ("sfx_potato_worm.wav",   os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Spit_Worm_01.ogg")),
    ("sfx_onion_rise.wav",    os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Rise.ogg")),
    ("sfx_onion_crying.wav",  os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Crying.ogg")),
    ("sfx_onion_teardrop.wav",os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_01.ogg")),
    ("sfx_onion_die.wav",     os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Die.ogg")),
    ("sfx_onion_bashful.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Exit_Bashful.ogg")),
    ("sfx_radish_start.wav",  os.path.join(CLIP_DIR, "sfx_level_veggies_Raddish_Start.ogg")),
    ("sfx_radish_end.wav",    os.path.join(CLIP_DIR, "sfx_level_veggies_Raddish_End.ogg")),
    ("sfx_radish_voice_death.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Raddish_Voice_Death.ogg")),
    ("sfx_radish_death.wav",  os.path.join(CLIP_DIR, "sfx_level_veggies_Raddish_Death.ogg")),
    ("sfx_carrot_rise.wav",   os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Rise.ogg")),
    ("sfx_carrot_mindmeld.wav",os.path.join(CLIP_DIR,"sfx_level_veggies_Carrot_MindMeld_Start.ogg")),
    ("sfx_carrot_die.wav",    os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Die.ogg")),
    # Level_Audio.prefab -> level_explosion_boss_death apunta a sfx_level_knockout_boom_01.ogg (4.83s)
    ("sfx_boss_explo.wav",    os.path.join(CLIP_DIR, "sfx_level_knockout_boom_01.ogg")),
    # Variantes que el AudioManager original elige al azar por key (Level_Audio.prefab)
    ("sfx_hit_02.wav",        os.path.join(CLIP_DIR, "sfx_player_hit_02.ogg")),
    ("sfx_hit_03.wav",        os.path.join(CLIP_DIR, "sfx_player_hit_03.ogg")),
    ("sfx_hit_04.wav",        os.path.join(CLIP_DIR, "sfx_player_hit_04.ogg")),
    ("sfx_hit_05.wav",        os.path.join(CLIP_DIR, "sfx_player_hit_05.ogg")),
    ("sfx_damage_crack_2.wav", os.path.join(CLIP_DIR, "sfx_player_damage_crack_level2.ogg")),
    ("sfx_damage_crack_3.wav", os.path.join(CLIP_DIR, "sfx_player_damage_crack_level3.ogg")),
    ("sfx_damage_crack_4.wav", os.path.join(CLIP_DIR, "sfx_player_damage_crack_level4.ogg")),
    ("sfx_potato_spit_02.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Spit_002.ogg")),
    ("sfx_potato_spit_03.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Spit_003.ogg")),
    ("sfx_potato_worm_02.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Spit_Worm_02.ogg")),
    ("sfx_worm_explode_1.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Worm_Explode_01.ogg")),
    ("sfx_worm_explode_2.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Potato_Worm_Explode_02.ogg")),
    ("sfx_onion_teardrop_02.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_02.ogg")),
    ("sfx_onion_teardrop_03.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_03.ogg")),
    ("sfx_onion_teardrop_04.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_04.ogg")),
    ("sfx_onion_teardrop_05.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_05.ogg")),
    ("sfx_onion_teardrop_06.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Onion_Teardrop_06.ogg")),
    ("sfx_carrot_beam_02.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_MindMeld_BeamFire_02.ogg")),
    # level_veggies_carrot_projectile_death (vol 1.0): mini-zanahoria destruida a tiros
    ("sfx_carrot_bomb_1.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Bomb_Explode_01.ogg")),
    ("sfx_carrot_bomb_2.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Bomb_Explode_02.ogg")),
    ("sfx_carrot_bomb_3.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Bomb_Explode_03.ogg")),
    ("sfx_carrot_bomb_4.wav", os.path.join(CLIP_DIR, "sfx_level_veggies_Carrot_Bomb_Explode_04.ogg")),
    # Level.cs: knockoutSFX_cr -> voz "Knockout!" y, 1.4s despues, sting de derrota
    ("sfx_ko_voice.wav",      os.path.join(CLIP_DIR, "sfx_level_announcer_knockout_0004.wav")),
    ("sfx_defeat_sting.wav",  os.path.join(CLIP_DIR, "level_boss_defeat_sting_08.ogg")),
    # Level.startBattle_cr: locutor "Ready?" (al empezar) y "Wallop!" (evento StartLevel)
    ("sfx_announcer_ready.wav", os.path.join(CLIP_DIR, "sfx_level_announcer_0001_a.ogg")),
    ("sfx_announcer_begin.wav", os.path.join(CLIP_DIR, "sfx_level_announcer_0002_a.ogg")),
]


def main():
    os.makedirs(OUT_DIR, exist_ok=True)
    for out_name, src in SOUNDS:
        if not os.path.exists(src):
            raise FileNotFoundError(f"Missing audio source: {src}")
        dst = os.path.join(OUT_DIR, out_name)
        # Convert to uniform 22050 Hz, 16-bit signed stereo PCM WAV (tiny & native SDL_LoadWAV!)
        cmd = [
            "ffmpeg", "-y", "-loglevel", "error",
            "-i", src,
            "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le",
            dst,
        ]
        subprocess.run(cmd, check=True)
        kb = os.path.getsize(dst) / 1024.0
        print(f"Converted {out_name:22s} ({kb:7.1f} KB)")


if __name__ == "__main__":
    main()
