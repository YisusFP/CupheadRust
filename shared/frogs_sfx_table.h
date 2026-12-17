#pragma once
// Generado a partir de tools/pack_frogs_audio.py: claves de AudioManager de Ribby & Croaks.
// Los one-shot siguen el orden de los bits FSFX_* y los bucles el de FLOOP_* (core/src/levels/frogs/sfx.rs).
struct FrogsSfxDef { const char *name; int count; float vol; };
static const FrogsSfxDef FROGS_ONESHOTS[23] = {
    {"short_fireball", 4, 0.8f},
    {"short_clap_shock", 4, 1.0f},
    {"short_clap_bounce", 4, 0.5f},
    {"short_intro_start", 1, 0.3f},
    {"short_rolling_start", 1, 0.4f},
    {"short_rolling_crash", 1, 1.0f},
    {"short_rolling_end", 1, 1.0f},
    {"short_death", 5, 1.0f},
    {"tall_death", 5, 1.0f},
    {"tall_intro_full", 1, 1.0f},
    {"tall_fan_start", 1, 1.0f},
    {"tall_fan_end", 1, 1.0f},
    {"tall_spit_shoot", 6, 1.0f},
    {"tall_firefly_death", 4, 0.4f},
    {"tall_morph_end", 1, 1.0f},
    {"morphed_open", 4, 1.0f},
    {"morphed_mouth", 4, 1.0f},
    {"morphed_arm_down", 4, 1.0f},
    {"morphed_arm_up", 4, 1.0f},
    {"morphed_attack", 4, 1.0f},
    {"morphed_spin", 3, 1.0f},
    {"ball_platform_ball_launch", 5, 0.25f},
    {"flame_platform_fire_burst", 4, 1.0f},
};
static const FrogsSfxDef FROGS_LOOPS[9] = {
    {"short_intro_loop", 1, 0.3f},
    {"short_ragefist_attack_loop", 1, 0.5f},
    {"short_rolling_loop", 1, 1.0f},
    {"short_death_loop", 1, 1.0f},
    {"tall_fan_attack_loop", 1, 0.4f},
    {"morphed_spin_loop", 1, 0.5f},
    {"platform_loop", 1, 0.4f},
    {"flame_platform_fire_loop", 3, 0.3f},
    {"morphed_death_loop", 1, 1.0f},
};
const int FROGS_MAX_TAKES = 6;
