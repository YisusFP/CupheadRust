#pragma once
#include "audio.h"

struct SoundBank {
    SoundClip sfx_jump;
    SoundClip sfx_dash;
    SoundClip sfx_shoot;
    SoundClip sfx_shoot_loop;
    SoundClip sfx_parry;
    SoundClip sfx_hit[5];
    SoundClip sfx_potato_spit[3];
    SoundClip sfx_carrot_beam[2];
    SoundClip sfx_carrot_bomb[4];
    SoundClip sfx_knockout;
    SoundClip sfx_ex_fire;
    SoundClip sfx_ex_hit;
    SoundClip sfx_parry_full;
    SoundClip sfx_land;
    SoundClip sfx_parry_power;
    SoundClip sfx_damage_crack[4];
    SoundClip sfx_potato_ground;
    SoundClip sfx_potato_worm[2];
    SoundClip sfx_worm_explode[2];
    SoundClip sfx_onion_rise;
    SoundClip sfx_onion_crying;
    SoundClip sfx_onion_teardrop[6];
    SoundClip sfx_onion_die;
    SoundClip sfx_onion_bashful;
    SoundClip sfx_radish_start;
    SoundClip sfx_radish_end;
    SoundClip sfx_radish_voice_death;
    SoundClip sfx_radish_death;
    SoundClip sfx_carrot_rise;
    SoundClip sfx_carrot_mindmeld;
    SoundClip sfx_carrot_die;
    SoundClip sfx_boss_explo;
    SoundClip sfx_win_voice;
    SoundClip sfx_defeat_sting;
    SoundClip sfx_vinyl_scratch[2];
};

SoundBank load_sound_bank(bool veggies, int bravo);
void free_sound_bank(SoundBank &bank);
