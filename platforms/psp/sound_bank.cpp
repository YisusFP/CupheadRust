#include "sound_bank.h"
#include <cstdio>

static void load_variant_set(SoundClip *dst, int count, const char *first, const char *pattern, int rest_start) {
    dst[0] = load_wav(first);
    char path[64];
    for (int i = 1; i < count; ++i) {
        std::snprintf(path, sizeof(path), pattern, rest_start + i - 1);
        dst[i] = load_wav(path);
    }
}

template <int N>
static void free_variant_set(SoundClip (&set)[N]) {
    for (int i = 0; i < N; ++i) free_wav(&set[i]);
}

SoundBank load_sound_bank(bool veggies, int bravo) {
    SoundBank bank = {};
    bank.sfx_jump = load_wav("assets/audio/sfx_jump.wav");
    bank.sfx_dash = load_wav("assets/audio/sfx_dash.wav");
    bank.sfx_shoot = load_wav("assets/audio/sfx_shoot.wav");
    bank.sfx_shoot_loop = load_wav("assets/audio/sfx_shoot_loop.wav");
    bank.sfx_parry = load_wav("assets/audio/sfx_parry.wav");
    load_variant_set(bank.sfx_hit, 5, "assets/audio/sfx_hit.wav", "assets/audio/sfx_hit_%02d.wav", 2);
    if (veggies) {
        load_variant_set(bank.sfx_potato_spit, 3, "assets/audio/sfx_potato_spit.wav", "assets/audio/sfx_potato_spit_%02d.wav", 2);
        load_variant_set(bank.sfx_carrot_beam, 2, "assets/audio/sfx_carrot_beam.wav", "assets/audio/sfx_carrot_beam_%02d.wav", 2);
        load_variant_set(bank.sfx_carrot_bomb, 4, "assets/audio/sfx_carrot_bomb_1.wav", "assets/audio/sfx_carrot_bomb_%d.wav", 2);
    }
    bank.sfx_knockout = load_wav("assets/audio/sfx_knockout.wav");
    bank.sfx_ex_fire = load_wav("assets/audio/sfx_ex_fire.wav");
    bank.sfx_ex_hit = load_wav("assets/audio/sfx_ex_hit.wav");
    bank.sfx_parry_full = load_wav("assets/audio/sfx_parry_full.wav");
    bank.sfx_land = load_wav("assets/audio/sfx_land.wav");
    bank.sfx_parry_power = load_wav("assets/audio/sfx_parry_power.wav");
    load_variant_set(bank.sfx_damage_crack, 4, "assets/audio/sfx_damage_crack.wav", "assets/audio/sfx_damage_crack_%d.wav", 2);
    if (veggies) {
        bank.sfx_potato_ground = load_wav("assets/audio/sfx_potato_ground.wav");
        load_variant_set(bank.sfx_potato_worm, 2, "assets/audio/sfx_potato_worm.wav", "assets/audio/sfx_potato_worm_%02d.wav", 2);
        load_variant_set(bank.sfx_worm_explode, 2, "assets/audio/sfx_worm_explode_1.wav", "assets/audio/sfx_worm_explode_%d.wav", 2);
        bank.sfx_onion_rise = load_wav("assets/audio/sfx_onion_rise.wav");
        bank.sfx_onion_crying = load_wav("assets/audio/sfx_onion_crying.wav");
        load_variant_set(bank.sfx_onion_teardrop, 6, "assets/audio/sfx_onion_teardrop.wav", "assets/audio/sfx_onion_teardrop_%02d.wav", 2);
        bank.sfx_onion_die = load_wav("assets/audio/sfx_onion_die.wav");
        bank.sfx_onion_bashful = load_wav("assets/audio/sfx_onion_bashful.wav");
        bank.sfx_radish_start = load_wav("assets/audio/sfx_radish_start.wav");
        bank.sfx_radish_end = load_wav("assets/audio/sfx_radish_end.wav");
        bank.sfx_radish_voice_death = load_wav("assets/audio/sfx_radish_voice_death.wav");
        bank.sfx_radish_death = load_wav("assets/audio/sfx_radish_death.wav");
        bank.sfx_carrot_rise = load_wav("assets/audio/sfx_carrot_rise.wav");
        bank.sfx_carrot_mindmeld = load_wav("assets/audio/sfx_carrot_mindmeld.wav");
        bank.sfx_carrot_die = load_wav("assets/audio/sfx_carrot_die.wav");
        bank.sfx_boss_explo = load_wav("assets/audio/sfx_boss_explo.wav");
    }
    if (bravo >= 0) {
        // Una variante por carga, sin lecturas de Memory Stick al cruzar la meta.
        static const char *const voices[] = {
            "assets/audio/sfx_bravo_01.wav", "assets/audio/sfx_bravo_02.wav",
            "assets/audio/sfx_bravo_03.wav", "assets/audio/sfx_bravo_04.wav"
        };
        bank.sfx_win_voice = load_wav(voices[bravo % 4]);
    } else {
        bank.sfx_win_voice = load_wav("assets/audio/sfx_ko_voice.wav");
        bank.sfx_defeat_sting = load_wav("assets/audio/sfx_defeat_sting.wav");
        load_variant_set(bank.sfx_vinyl_scratch, 2, "assets/audio/sfx_vinyl_scratch_01.wav",
                         "assets/audio/sfx_vinyl_scratch_%02d.wav", 2);
    }
    return bank;
}

void free_sound_bank(SoundBank &bank) {
    free_wav(&bank.sfx_jump);
    free_wav(&bank.sfx_dash);
    free_wav(&bank.sfx_shoot);
    free_wav(&bank.sfx_shoot_loop);
    free_wav(&bank.sfx_parry);
    free_variant_set(bank.sfx_hit);
    free_variant_set(bank.sfx_potato_spit);
    free_variant_set(bank.sfx_carrot_beam);
    free_variant_set(bank.sfx_carrot_bomb);
    free_wav(&bank.sfx_knockout);
    free_wav(&bank.sfx_ex_fire);
    free_wav(&bank.sfx_ex_hit);
    free_wav(&bank.sfx_parry_full);
    free_wav(&bank.sfx_land);
    free_wav(&bank.sfx_parry_power);
    free_variant_set(bank.sfx_damage_crack);
    free_wav(&bank.sfx_potato_ground);
    free_variant_set(bank.sfx_potato_worm);
    free_variant_set(bank.sfx_worm_explode);
    free_wav(&bank.sfx_onion_rise);
    free_wav(&bank.sfx_onion_crying);
    free_variant_set(bank.sfx_onion_teardrop);
    free_wav(&bank.sfx_onion_die);
    free_wav(&bank.sfx_onion_bashful);
    free_wav(&bank.sfx_radish_start);
    free_wav(&bank.sfx_radish_end);
    free_wav(&bank.sfx_radish_voice_death);
    free_wav(&bank.sfx_radish_death);
    free_wav(&bank.sfx_carrot_rise);
    free_wav(&bank.sfx_carrot_mindmeld);
    free_wav(&bank.sfx_carrot_die);
    free_wav(&bank.sfx_boss_explo);
    free_wav(&bank.sfx_win_voice);
    free_wav(&bank.sfx_defeat_sting);
    free_variant_set(bank.sfx_vinyl_scratch);
}
