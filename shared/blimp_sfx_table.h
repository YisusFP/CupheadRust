#pragma once
// Generado por tools/pack_blimp_audio.py (AudioManagerComponent de la escena y Plane_Audio.prefab)
struct BlimpSfxDef { const char *name; int count; float vol; };
static const BlimpSfxDef BLIMP_SFX[32] = {
    {"intro", 1, 1.000f}, // level_flying_blimp_intro
    {"pedal", 1, 0.100f}, // level_flying_blimp_pedal_loop
    {"inhale", 1, 1.000f}, // level_flying_blimp_inhale
    {"exhale", 1, 1.000f}, // level_flying_blimp_exhale
    {"const_loop", 1, 1.000f}, // level_flying_blimp_lady_constellation_loop
    {"const_transform", 1, 1.000f}, // level_flying_blimp_lady_constellation_transform
    {"const_end", 1, 1.000f}, // level_flying_blimp_lady_constellation_transform_end
    {"tornado", 1, 1.000f}, // level_flying_blimp_tornado
    {"fire_ha", 3, 1.000f}, // level_flying_blimp_fire
    {"cannon_fire", 4, 1.000f}, // level_flying_blimp_cannon_ship_fire
    {"cannon_death", 4, 1.000f}, // level_flying_blimp_cannon_ship_death
    {"taurus_atk", 4, 1.000f}, // level_flying_blimp_taurus_attack
    {"taurus_idle", 5, 0.650f}, // level_flying_blimp_taurus_idle
    {"sag_anticipation", 1, 1.000f}, // level_flying_blimp_sagittarius_anticipation
    {"sag_attack", 2, 1.000f}, // level_flying_blimp_sagittarius_attack
    {"gemini_attack", 2, 1.000f}, // level_flying_blimp_gemini_attack
    {"sphere_reappear", 4, 1.000f}, // level_flying_blimp_gemini_sphere_reappear
    {"sphere_leave", 4, 1.000f}, // level_flying_blimp_gemini_sphere_leave
    {"wheel_start", 1, 1.000f}, // level_flying_blimp_wheel_start
    {"wheel_loop", 1, 1.000f}, // level_flying_blimp_gemini_sphere_attack
    {"wheel_end", 1, 1.000f}, // level_flying_blimp_wheel_end
    {"moon_transform", 1, 1.000f}, // level_flying_blimp_transform_moon
    {"moon_anticipation", 1, 1.000f}, // level_flying_blimp_moon_anticipation
    {"moon_extend", 2, 1.000f}, // level_flying_blimp_moon_face_extend
    {"moon_gears_idle", 3, 1.000f}, // level_flying_blimp_moon_gears_idle
    {"", 0, 0.0f},
    {"ufo_laser", 4, 1.000f}, // level_flying_blimp_moon_ufo_fire_laser
    {"plane_hit", 1, 1.000f}, // player_plane_hit
    {"plane_shrink", 2, 0.700f}, // player_plane_shrink
    {"plane_parry", 4, 1.000f}, // player_plane_parry
    {"plane_expand", 2, 0.700f}, // player_plane_expand
    {"", 0, 0.0f},
};
enum { BLIMP_PLANE_ENGINE, BLIMP_PLANE_FIRE_LOOP, BLIMP_PLANE_FIRE_END, BLIMP_PLANE_SUPER_START, BLIMP_PLANE_TICKTOCK, BLIMP_PLANE_BOMB_EXPLOSION, BLIMP_PLANE_COUNT };
static const BlimpSfxDef BLIMP_PLANE_SFX[BLIMP_PLANE_COUNT] = {
    {"plane_engine", 1, 0.040f}, // player_plane_engine
    {"plane_fire_loop", 1, 0.170f}, // player_plane_weapon_fire_loop_cuphead
    {"plane_fire_end", 2, 0.120f}, // player_plane_weapon_fire_loop_end_cuphead
    {"super_beam_start", 4, 1.000f}, // player_super_beam_start
    {"bomb_ticktock", 1, 0.450f}, // player_plane_bomb_ticktock_loop
    {"bomb_explosion", 1, 1.000f}, // player_plane_bomb_explosion
};
enum { BLIMP_PLAYER_COUNT = 17 }; // filas = bits de BlimpView.psfx (core/src/plane/sfx.rs)
static const BlimpSfxDef BLIMP_PLAYER_SFX[BLIMP_PLAYER_COUNT] = {
    {"shoot_hit", 16, 0.180f}, // player_shoot_hit_cuphead
    {"peashot_miss", 1, 0.600f}, // player_weapon_peashot_miss
    {"ex_chomp", 8, 0.800f}, // player_plane_weapon_ex_chomp
    {"special_fire", 1, 1.000f}, // player_plane_weapon_special_fire
    {"up_ex", 4, 1.000f}, // player_plane_up_ex
    {"up_ex_end", 4, 1.000f}, // player_plane_up_ex_end
    {"plane_hit", 1, 1.000f}, // player_plane_hit
    {"crack1", 1, 0.650f}, // player_damage_crack_level1
    {"crack2", 1, 0.700f}, // player_damage_crack_level2
    {"crack3", 1, 0.800f}, // player_damage_crack_level3
    {"crack4", 1, 0.800f}, // player_damage_crack_level4
    {"plane_parry", 4, 1.000f}, // player_plane_parry
    {"parry", 2, 1.000f}, // player_parry
    {"parry_power", 2, 1.000f}, // player_parry_power_up
    {"parry_power_full", 1, 1.000f}, // player_parry_power_up_full
    {"power_increment", 1, 1.000f}, // player_parry_power_increment_cuphead
    {"boss_death", 1, 0.800f}, // level_explosion_boss_death
};
