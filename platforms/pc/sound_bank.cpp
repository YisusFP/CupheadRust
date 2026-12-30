#include "frogs_sfx_table.h"
#include "flower_sfx_table.h"
#include "forest_sfx_table.h"
#include "tree_sfx_table.h"
#include "circus_sfx_table.h"
#include "mountain_sfx_table.h"
#include "blimp_sfx_table.h"
#include <cstdio>
#include "assets.h"
#include "ffi_core.h"
#include "isle3_boss_sfx.h"
#include "palace_audio.h"
static_assert(BLIMP_PLANE_COUNT <= 6, "SoundBank::sfx_blimp_plane: amplia el arreglo de assets.h");
static_assert(BLIMP_PLAYER_COUNT <= 17, "SoundBank::sfx_blimp_player: amplia el arreglo de assets.h");

// El AudioManager original mapea cada key a varias tomas y elige una al azar
// (Level_Audio.prefab). Cargamos la primera con el nombre historico y el resto
// como variantes _02.._0N.
static void load_variant_set(SoundClip *dst, int count, const char *first, const char *pattern, int rest_start)
{
    dst[0] = load_wav(first);
    char path[64];
    for (int i = 1; i < count; i++)
    {
        std::snprintf(path, sizeof(path), pattern, rest_start + i - 1);
        dst[i] = load_wav(path);
    }
}

template <int N>
static void free_variant_set(SoundClip (&set)[N])
{
    for (int i = 0; i < N; i++)
        free_wav(&set[i]);
}

// app_enter ya paro las voces. Conservamos solo el ultimo banco de estos seis jefes.
void load_isle3_boss_audio(SoundBank &bank, int level)
{
    if (level == bank.isle3_sound_level) return;
    const char *name = nullptr;
    int count = 0;
    switch (level)
    {
    case LEVEL_PIRATE: name = "pirate"; count = isle3_audio::pirate::ClipCount; break;
    case LEVEL_MOUSE: name = "mouse"; count = isle3_audio::mouse::ClipCount; break;
    case LEVEL_ROBOT: name = "robot"; count = isle3_audio::robot::ClipCount; break;
    case LEVEL_SALLY: name = "sally"; count = isle3_audio::sally::ClipCount; break;
    case LEVEL_MERMAID: name = "mermaid"; count = isle3_audio::mermaid::ClipCount; break;
    case LEVEL_TRAIN: name = "train"; count = isle3_audio::train::ClipCount; break;
    default: return;
    }
    if (count > int(sizeof(bank.isle3_boss) / sizeof(SoundClip))) return;
    free_variant_set(bank.isle3_boss);
    for (int i = 0; i < count; ++i)
    {
        char path[80];
        std::snprintf(path, sizeof(path), "assets/audio/sfx_%s_%d.wav", name, i);
        bank.isle3_boss[i] = load_wav(path);
    }
    bank.isle3_sound_level = level;
}

SoundBank load_sound_bank()
{
    SoundBank bank = {};
    load_variant_set(bank.sfx_jump, 3, "assets/audio/sfx_jump.wav", "assets/audio/sfx_jump_%02d.wav", 2);
    load_variant_set(bank.sfx_dash, 3, "assets/audio/sfx_dash.wav", "assets/audio/sfx_dash_%02d.wav", 2);
    bank.sfx_shoot = load_wav("assets/audio/sfx_shoot.wav");
    bank.sfx_shoot_loop = load_wav("assets/audio/sfx_shoot_loop.wav");
    load_variant_set(bank.sfx_parry, 2, "assets/audio/sfx_parry.wav", "assets/audio/sfx_parry_%02d.wav", 2);
    load_variant_set(bank.sfx_hit, 5, "assets/audio/sfx_hit.wav", "assets/audio/sfx_hit_%02d.wav", 2);
    load_variant_set(bank.sfx_potato_spit, 3, "assets/audio/sfx_potato_spit.wav", "assets/audio/sfx_potato_spit_%02d.wav", 2);
    load_variant_set(bank.sfx_carrot_beam, 2, "assets/audio/sfx_carrot_beam.wav", "assets/audio/sfx_carrot_beam_%02d.wav", 2);
    load_variant_set(bank.sfx_carrot_bomb, 4, "assets/audio/sfx_carrot_bomb_1.wav", "assets/audio/sfx_carrot_bomb_%d.wav", 2);
    bank.sfx_knockout = load_wav("assets/audio/sfx_knockout.wav");
    load_variant_set(bank.sfx_ex_fire, 4, "assets/audio/sfx_ex_fire.wav", "assets/audio/sfx_ex_fire_%02d.wav", 2);
    load_variant_set(bank.sfx_ex_hit, 3, "assets/audio/sfx_ex_hit.wav", "assets/audio/sfx_ex_hit_%02d.wav", 2);
    bank.sfx_parry_full = load_wav("assets/audio/sfx_parry_full.wav");
    load_variant_set(bank.sfx_land, 2, "assets/audio/sfx_land.wav", "assets/audio/sfx_land_%02d.wav", 2);
    load_variant_set(bank.sfx_parry_power, 2, "assets/audio/sfx_parry_power.wav", "assets/audio/sfx_parry_power_%02d.wav", 2);
    load_variant_set(bank.sfx_damage_crack, 4, "assets/audio/sfx_damage_crack.wav", "assets/audio/sfx_damage_crack_%d.wav", 2);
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
    bank.sfx_ko_voice = load_wav("assets/audio/sfx_ko_voice.wav");
    bank.sfx_defeat_sting = load_wav("assets/audio/sfx_defeat_sting.wav");
    load_variant_set(bank.sfx_announcer_ready, 5, "assets/audio/sfx_announcer_ready.wav", "assets/audio/sfx_announcer_ready_%d.wav", 2);
    load_variant_set(bank.sfx_announcer_begin, 5, "assets/audio/sfx_announcer_begin.wav", "assets/audio/sfx_announcer_begin_%d.wav", 2);
    load_variant_set(bank.sfx_player_death, 2, "assets/audio/sfx_player_death_01.wav", "assets/audio/sfx_player_death_%02d.wav", 2);
    load_variant_set(bank.sfx_vinyl_scratch, 2, "assets/audio/sfx_vinyl_scratch_01.wav", "assets/audio/sfx_vinyl_scratch_%02d.wav", 2);
    bank.sfx_menu_card_up = load_wav("assets/audio/sfx_menu_card_up.wav");
    bank.sfx_menu_card_down = load_wav("assets/audio/sfx_menu_card_down.wav");
    bank.sfx_menu_move = load_wav("assets/audio/sfx_menu_move.wav");
    bank.sfx_menu_select = load_wav("assets/audio/sfx_menu_select.wav");
    load_variant_set(bank.sfx_win_tick, 2, "assets/audio/sfx_win_tick_01.wav", "assets/audio/sfx_win_tick_%02d.wav", 2);
    load_variant_set(bank.sfx_win_chalk, 2, "assets/audio/sfx_win_chalk_01.wav", "assets/audio/sfx_win_chalk_%02d.wav", 2);
    load_variant_set(bank.sfx_win_ping, 2, "assets/audio/sfx_win_ping_01.wav", "assets/audio/sfx_win_ping_%02d.wav", 2);
    bank.sfx_win_time_loop = load_wav("assets/audio/sfx_win_time_loop.wav");
    bank.sfx_win_time_end = load_wav("assets/audio/sfx_win_time_end.wav");
    bank.sfx_radish_voice_intro = load_wav("assets/audio/sfx_radish_voice_intro.wav");
    bank.sfx_radish_bonk = load_wav("assets/audio/sfx_radish_bonk.wav");
    bank.sfx_radish_loop = load_wav("assets/audio/sfx_radish_loop.wav");
    bank.sfx_carrot_mindmeld_loop = load_wav("assets/audio/sfx_carrot_mindmeld_loop.wav");
    bank.sfx_devil_intro_pupils = load_wav("assets/audio/sfx_devil_intro_pupils.wav");
    bank.sfx_devil_ram_start = load_wav("assets/audio/sfx_devil_ram_start.wav");
    load_variant_set(bank.sfx_devil_ram_clap, 2, "assets/audio/sfx_devil_ram_clap_1.wav", "assets/audio/sfx_devil_ram_clap_%d.wav", 2);
    bank.sfx_devil_ram_slap = load_wav("assets/audio/sfx_devil_ram_slap.wav");
    bank.sfx_devil_ram_end = load_wav("assets/audio/sfx_devil_ram_end.wav");
    bank.sfx_devil_spider_intro = load_wav("assets/audio/sfx_devil_spider_intro.wav");
    load_variant_set(bank.sfx_devil_spider_fall, 2, "assets/audio/sfx_devil_spider_fall_1.wav", "assets/audio/sfx_devil_spider_fall_%d.wav", 2);
    load_variant_set(bank.sfx_devil_spider_hit, 2, "assets/audio/sfx_devil_spider_hit_1.wav", "assets/audio/sfx_devil_spider_hit_%d.wav", 2);
    bank.sfx_devil_spider_end = load_wav("assets/audio/sfx_devil_spider_end.wav");
    bank.sfx_devil_dragon_start = load_wav("assets/audio/sfx_devil_dragon_start.wav");
    bank.sfx_devil_dragon_end = load_wav("assets/audio/sfx_devil_dragon_end.wav");
    bank.sfx_devil_trident_start = load_wav("assets/audio/sfx_devil_trident_start.wav");
    bank.sfx_devil_trident_head = load_wav("assets/audio/sfx_devil_trident_head.wav");
    load_variant_set(bank.sfx_devil_trident_atk, 2, "assets/audio/sfx_devil_trident_atk_1.wav", "assets/audio/sfx_devil_trident_atk_%d.wav", 2);
    bank.sfx_devil_trident_end = load_wav("assets/audio/sfx_devil_trident_end.wav");
    bank.sfx_devil_proj_start = load_wav("assets/audio/sfx_devil_proj_start.wav");
    bank.sfx_devil_proj_stop = load_wav("assets/audio/sfx_devil_proj_stop.wav");
    load_variant_set(bank.sfx_devil_bounce, 2, "assets/audio/sfx_devil_bounce_1.wav", "assets/audio/sfx_devil_bounce_%d.wav", 2);
    load_variant_set(bank.sfx_devil_ring, 2, "assets/audio/sfx_devil_ring_1.wav", "assets/audio/sfx_devil_ring_%d.wav", 2);
    load_variant_set(bank.sfx_devil_imp_spawn, 2, "assets/audio/sfx_devil_imp_spawn_1.wav", "assets/audio/sfx_devil_imp_spawn_%d.wav", 2);
    load_variant_set(bank.sfx_devil_imp_death, 2, "assets/audio/sfx_devil_imp_death_1.wav", "assets/audio/sfx_devil_imp_death_%d.wav", 2);
    bank.sfx_devil_p1_death = load_wav("assets/audio/sfx_devil_p1_death.wav");
    bank.sfx_devil_firewall = load_wav("assets/audio/sfx_devil_firewall.wav");
    bank.sfx_devil_amb_hell = load_wav("assets/audio/sfx_devil_amb_hell.wav");
    bank.sfx_devil_trans_sting = load_wav("assets/audio/sfx_devil_trans_sting.wav");
    bank.sfx_player_intro_scared = load_wav("assets/audio/sfx_player_intro_scared.wav");
    load_variant_set(bank.sfx_devil_imp_step, 2, "assets/audio/sfx_devil_imp_step_1.wav", "assets/audio/sfx_devil_imp_step_%d.wav", 2);
    bank.sfx_devil_p3_intro_end = load_wav("assets/audio/sfx_devil_p3_intro_end.wav");
    bank.sfx_devil_p3_bomb_appear = load_wav("assets/audio/sfx_devil_p3_bomb_appear.wav");
    bank.sfx_devil_p3_bomb_atk = load_wav("assets/audio/sfx_devil_p3_bomb_atk.wav");
    load_variant_set(bank.sfx_devil_p3_bomb_explo, 2, "assets/audio/sfx_devil_p3_bomb_explo_1.wav", "assets/audio/sfx_devil_p3_bomb_explo_%d.wav", 2);
    bank.sfx_devil_p3_spiral_atk = load_wav("assets/audio/sfx_devil_p3_spiral_atk.wav");
    load_variant_set(bank.sfx_devil_p3_hurt_trans, 2, "assets/audio/sfx_devil_p3_hurt_trans_1.wav", "assets/audio/sfx_devil_p3_hurt_trans_%d.wav", 2);
    bank.sfx_devil_p3_hand_rel = load_wav("assets/audio/sfx_devil_p3_hand_rel.wav");
    load_variant_set(bank.sfx_devil_p3_fat_spawn, 2, "assets/audio/sfx_devil_p3_fat_spawn_1.wav", "assets/audio/sfx_devil_p3_fat_spawn_%d.wav", 2);
    load_variant_set(bank.sfx_devil_p3_fat_atk, 2, "assets/audio/sfx_devil_p3_fat_atk_1.wav", "assets/audio/sfx_devil_p3_fat_atk_%d.wav", 2);
    load_variant_set(bank.sfx_devil_p3_fat_die, 2, "assets/audio/sfx_devil_p3_fat_die_1.wav", "assets/audio/sfx_devil_p3_fat_die_%d.wav", 2);
    load_variant_set(bank.sfx_devil_p3_swoop_atk, 2, "assets/audio/sfx_devil_p3_swoop_atk_1.wav", "assets/audio/sfx_devil_p3_swoop_atk_%d.wav", 2);
    load_variant_set(bank.sfx_devil_p3_swoop_die, 2, "assets/audio/sfx_devil_p3_swoop_die_1.wav", "assets/audio/sfx_devil_p3_swoop_die_%d.wav", 2);
    bank.sfx_devil_p3_swoop_spin = load_wav("assets/audio/sfx_devil_p3_swoop_spin.wav");
    load_variant_set(bank.sfx_devil_p3_swoop_end, 2, "assets/audio/sfx_devil_p3_swoop_end_1.wav", "assets/audio/sfx_devil_p3_swoop_end_%d.wav", 2);
    load_variant_set(bank.sfx_devil_p3_cry, 2, "assets/audio/sfx_devil_p3_cry_1.wav", "assets/audio/sfx_devil_p3_cry_%d.wav", 2);
    bank.sfx_devil_p3_dead_loop = load_wav("assets/audio/sfx_devil_p3_dead_loop.wav");
    // 'Ruse of an Ooze'
    bank.sfx_slime_intro = load_wav("assets/audio/sfx_slime_intro.wav");
    load_variant_set(bank.sfx_slime_tiphat, 3, "assets/audio/sfx_slime_tiphat_01.wav", "assets/audio/sfx_slime_tiphat_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_small_jump, 4, "assets/audio/sfx_slime_small_jump_01.wav", "assets/audio/sfx_slime_small_jump_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_small_land, 5, "assets/audio/sfx_slime_small_land_01.wav", "assets/audio/sfx_slime_small_land_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_big_jump, 5, "assets/audio/sfx_slime_big_jump_01.wav", "assets/audio/sfx_slime_big_jump_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_big_land, 6, "assets/audio/sfx_slime_big_land_01.wav", "assets/audio/sfx_slime_big_land_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_big_punch, 4, "assets/audio/sfx_slime_big_punch_01.wav", "assets/audio/sfx_slime_big_punch_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_stretch_punch, 2, "assets/audio/sfx_slime_stretch_punch_01.wav", "assets/audio/sfx_slime_stretch_punch_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_blink, 3, "assets/audio/sfx_slime_blink_01.wav", "assets/audio/sfx_slime_blink_%02d.wav", 2);
    load_variant_set(bank.sfx_slime_tomb_splat, 5, "assets/audio/sfx_slime_tomb_splat_01.wav", "assets/audio/sfx_slime_tomb_splat_%02d.wav", 2);
    bank.sfx_slime_tomb_taunt[0] = load_wav("assets/audio/sfx_slime_tomb_taunt_01.wav");
    bank.sfx_slime_tomb_taunt[1] = load_wav("assets/audio/sfx_slime_tomb_taunt_02.wav");
    bank.sfx_slime_tomb_taunt[2] = load_wav("assets/audio/sfx_slime_tomb_taunt_04.wav");
    bank.sfx_slime_tomb_taunt[3] = load_wav("assets/audio/sfx_slime_tomb_taunt_05.wav");
    bank.sfx_slime_transform = load_wav("assets/audio/sfx_slime_transform.wav");
    bank.sfx_slime_big_death = load_wav("assets/audio/sfx_slime_big_death.wav");
    bank.sfx_slime_tomb_drop = load_wav("assets/audio/sfx_slime_tomb_drop.wav");
    load_variant_set(bank.sfx_slime_tomb_slide, 5, "assets/audio/sfx_slime_tomb_slide_01.wav", "assets/audio/sfx_slime_tomb_slide_%02d.wav", 2);
    bank.sfx_slime_tomb_splat_start = load_wav("assets/audio/sfx_slime_tomb_splat_start.wav");
    for (int k = 0; k < 23; k++)
        for (int i = 0; i < FROGS_ONESHOTS[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/frg_%s_%02d.wav", FROGS_ONESHOTS[k].name, i + 1);
            bank.sfx_frogs[k][i] = load_wav(path);
        }
    for (int k = 0; k < 9; k++)
        for (int i = 0; i < FROGS_LOOPS[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/frg_%s_%02d.wav", FROGS_LOOPS[k].name, i + 1);
            bank.sfx_frogs_loops[k][i] = load_wav(path);
        }
    for (int k = 0; k < 25; k++)
        for (int i = 0; i < FLOWER_ONESHOTS[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/flw_%s_%02d.wav", FLOWER_ONESHOTS[k].name, i + 1);
            bank.sfx_flower[k][i] = load_wav(path);
        }
    for (int k = 0; k < 2; k++)
    {
        char path[96];
        std::snprintf(path, sizeof(path), "assets/audio/flw_%s_01.wav", FLOWER_LOOPS[k].name);
        bank.sfx_flower_loops[k][0] = load_wav(path);
    }
    static_assert(FOREST_SFX_ROWS == 24, "SoundBank::sfx_forest");
    for (int k = 0; k < FOREST_SFX_ROWS; k++)
        for (int i = 0; i < FOREST_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/fst_%s_%02d.wav", FOREST_SFX[k].name, i + 1);
            bank.sfx_forest[k][i] = load_wav(path);
        }
    static_assert(TREE_SFX_ROWS == 20, "SoundBank::sfx_tree");
    for (int k = 0; k < TREE_SFX_ROWS; k++)
        for (int i = 0; i < TREE_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/tst_%s_%02d.wav", TREE_SFX[k].name, i + 1);
            bank.sfx_tree[k][i] = load_wav(path);
        }
    static_assert(CIRCUS_SFX_ROWS == 31 && CIRCUS_SFX_TAKES == 10, "SoundBank::sfx_circus");
    for (int k = 0; k < CIRCUS_SFX_ROWS; k++)
        for (int i = 0; i < CIRCUS_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/csf_%s_%02d.wav", CIRCUS_SFX[k].name, i + 1);
            bank.sfx_circus[k][i] = load_wav(path);
        }
    static_assert(MOUNTAIN_SFX_ROWS == 32 && MOUNTAIN_SFX_TAKES == 10, "SoundBank::sfx_mountain");
    for (int k = 0; k < MOUNTAIN_SFX_ROWS; k++)
        for (int i = 0; i < MOUNTAIN_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/mtsf_%s_%02d.wav", MOUNTAIN_SFX[k].name, i + 1);
            bank.sfx_mountain[k][i] = load_wav(path);
        }
    for (int k = 0; k < 32; k++)
        for (int i = 0; i < BLIMP_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/blp_%s_%02d.wav", BLIMP_SFX[k].name, i + 1);
            bank.sfx_blimp[k][i] = load_wav(path);
        }
    for (int k = 0; k < BLIMP_PLANE_COUNT; k++)
        for (int i = 0; i < BLIMP_PLANE_SFX[k].count; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/blp_%s_%02d.wav", BLIMP_PLANE_SFX[k].name, i + 1);
            bank.sfx_blimp_plane[k][i] = load_wav(path);
        }
    for (int k = 0; k < BLIMP_PLAYER_COUNT; k++)
        for (int i = 0; i < BLIMP_PLAYER_SFX[k].count && i < 16; i++)
        {
            char path[96];
            std::snprintf(path, sizeof(path), "assets/audio/blp_%s_%02d.wav", BLIMP_PLAYER_SFX[k].name, i + 1);
            bank.sfx_blimp_player[k][i] = load_wav(path);
        }
    bank.sfx_slime_tomb_death = load_wav("assets/audio/sfx_slime_tomb_death.wav");
    bank.sfx_super_beam_start = load_wav("assets/audio/sfx_super_beam_start.wav");
    bank.sfx_super_beam_loop = load_wav("assets/audio/sfx_super_beam_loop.wav");
    bank.sfx_super_beam_end = load_wav("assets/audio/sfx_super_beam_end.wav");
    bank.sfx_super_beam_hit = load_wav("assets/audio/sfx_super_beam_hit.wav");
    bank.sfx_super_invincibility = load_wav("assets/audio/sfx_super_invincibility.wav");
    bank.sfx_super_ghost = load_wav("assets/audio/sfx_super_ghost.wav");
    load_variant_set(bank.sfx_super_ghost_voice, 4, "assets/audio/sfx_super_ghost_voice_01.wav",
                     "assets/audio/sfx_super_ghost_voice_%02d.wav", 2);
    load_variant_set(bank.sfx_bravo, 4, "assets/audio/sfx_bravo_01.wav", "assets/audio/sfx_bravo_%02d.wav", 4);
    load_variant_set(bank.sfx_clown, int(sizeof(bank.sfx_clown)/sizeof(SoundClip)), "assets/audio/sfx_clown_0.wav", "assets/audio/sfx_clown_%d.wav", 1);
    load_variant_set(bank.sfx_baroness, int(sizeof(bank.sfx_baroness)/sizeof(SoundClip)), "assets/audio/sfx_baroness_0.wav", "assets/audio/sfx_baroness_%d.wav", 1);
    load_variant_set(bank.sfx_bee, int(sizeof(bank.sfx_bee)/sizeof(SoundClip)), "assets/audio/sfx_bee_0.wav", "assets/audio/sfx_bee_%d.wav", 1);
    load_variant_set(bank.sfx_grim, int(sizeof(bank.sfx_grim)/sizeof(SoundClip)), "assets/audio/sfx_grim_0.wav", "assets/audio/sfx_grim_%d.wav", 1);
    load_variant_set(bank.sfx_djimmi, int(sizeof(bank.sfx_djimmi)/sizeof(SoundClip)), "assets/audio/sfx_djimmi_0.wav", "assets/audio/sfx_djimmi_%d.wav", 1);
    load_variant_set(bank.sfx_wally, int(sizeof(bank.sfx_wally)/sizeof(SoundClip)), "assets/audio/sfx_wally_0.wav", "assets/audio/sfx_wally_%d.wav", 1);
    return bank;
}

void free_sound_bank(SoundBank &bank)
{
    free_variant_set(bank.sfx_clown);
    free_variant_set(bank.sfx_baroness);
    free_variant_set(bank.sfx_grim);
    free_variant_set(bank.sfx_bee);
    free_variant_set(bank.isle3_boss);
    palace_audio::unload(bank);
    free_variant_set(bank.sfx_djimmi);
    free_variant_set(bank.sfx_wally);
    free_variant_set(bank.sfx_jump);
    free_variant_set(bank.sfx_dash);
    free_wav(&bank.sfx_shoot);
    free_wav(&bank.sfx_shoot_loop);
    free_variant_set(bank.sfx_parry);
    free_variant_set(bank.sfx_hit);
    free_variant_set(bank.sfx_potato_spit);
    free_variant_set(bank.sfx_carrot_beam);
    free_variant_set(bank.sfx_carrot_bomb);
    free_wav(&bank.sfx_knockout);
    free_variant_set(bank.sfx_ex_fire);
    free_variant_set(bank.sfx_ex_hit);
    free_wav(&bank.sfx_parry_full);
    free_variant_set(bank.sfx_land);
    free_variant_set(bank.sfx_parry_power);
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
    free_wav(&bank.sfx_ko_voice);
    free_wav(&bank.sfx_defeat_sting);
    free_variant_set(bank.sfx_announcer_ready);
    free_variant_set(bank.sfx_announcer_begin);
    free_variant_set(bank.sfx_player_death);
    free_variant_set(bank.sfx_vinyl_scratch);
    free_wav(&bank.sfx_menu_card_up);
    free_wav(&bank.sfx_menu_card_down);
    free_wav(&bank.sfx_menu_move);
    free_wav(&bank.sfx_menu_select);
    free_variant_set(bank.sfx_win_tick);
    free_variant_set(bank.sfx_win_chalk);
    free_variant_set(bank.sfx_win_ping);
    free_wav(&bank.sfx_win_time_loop);
    free_wav(&bank.sfx_win_time_end);
    free_wav(&bank.sfx_radish_voice_intro);
    free_wav(&bank.sfx_radish_bonk);
    free_wav(&bank.sfx_radish_loop);
    free_wav(&bank.sfx_carrot_mindmeld_loop);
    free_wav(&bank.sfx_devil_intro_pupils);
    free_wav(&bank.sfx_devil_ram_start);
    free_variant_set(bank.sfx_devil_ram_clap);
    free_wav(&bank.sfx_devil_ram_slap);
    free_wav(&bank.sfx_devil_ram_end);
    free_wav(&bank.sfx_devil_spider_intro);
    free_variant_set(bank.sfx_devil_spider_fall);
    free_variant_set(bank.sfx_devil_spider_hit);
    free_wav(&bank.sfx_devil_spider_end);
    free_wav(&bank.sfx_devil_dragon_start);
    free_wav(&bank.sfx_devil_dragon_end);
    free_wav(&bank.sfx_devil_trident_start);
    free_wav(&bank.sfx_devil_trident_head);
    free_variant_set(bank.sfx_devil_trident_atk);
    free_wav(&bank.sfx_devil_trident_end);
    free_wav(&bank.sfx_devil_proj_start);
    free_wav(&bank.sfx_devil_proj_stop);
    free_variant_set(bank.sfx_devil_bounce);
    free_variant_set(bank.sfx_devil_ring);
    free_variant_set(bank.sfx_devil_imp_spawn);
    free_variant_set(bank.sfx_devil_imp_death);
    free_wav(&bank.sfx_devil_p1_death);
    free_wav(&bank.sfx_devil_firewall);
    free_wav(&bank.sfx_devil_amb_hell);
    free_wav(&bank.sfx_devil_trans_sting);
    free_wav(&bank.sfx_player_intro_scared);
    free_variant_set(bank.sfx_devil_imp_step);
    free_wav(&bank.sfx_devil_p3_intro_end);
    free_wav(&bank.sfx_devil_p3_bomb_appear);
    free_wav(&bank.sfx_devil_p3_bomb_atk);
    free_variant_set(bank.sfx_devil_p3_bomb_explo);
    free_wav(&bank.sfx_devil_p3_spiral_atk);
    free_variant_set(bank.sfx_devil_p3_hurt_trans);
    free_wav(&bank.sfx_devil_p3_hand_rel);
    free_variant_set(bank.sfx_devil_p3_fat_spawn);
    free_variant_set(bank.sfx_devil_p3_fat_atk);
    free_variant_set(bank.sfx_devil_p3_fat_die);
    free_variant_set(bank.sfx_devil_p3_swoop_atk);
    free_variant_set(bank.sfx_devil_p3_swoop_die);
    free_wav(&bank.sfx_devil_p3_swoop_spin);
    free_variant_set(bank.sfx_devil_p3_swoop_end);
    free_variant_set(bank.sfx_devil_p3_cry);
    free_wav(&bank.sfx_devil_p3_dead_loop);
    free_wav(&bank.sfx_slime_intro);
    free_variant_set(bank.sfx_slime_tiphat);
    free_variant_set(bank.sfx_slime_small_jump);
    free_variant_set(bank.sfx_slime_small_land);
    free_variant_set(bank.sfx_slime_big_jump);
    free_variant_set(bank.sfx_slime_big_land);
    free_variant_set(bank.sfx_slime_big_punch);
    free_variant_set(bank.sfx_slime_stretch_punch);
    free_variant_set(bank.sfx_slime_blink);
    free_variant_set(bank.sfx_slime_tomb_splat);
    free_variant_set(bank.sfx_slime_tomb_taunt);
    free_wav(&bank.sfx_slime_transform);
    free_wav(&bank.sfx_slime_big_death);
    free_wav(&bank.sfx_slime_tomb_drop);
    free_variant_set(bank.sfx_slime_tomb_slide);
    free_wav(&bank.sfx_slime_tomb_splat_start);
    for (int k = 0; k < 23; k++)
        for (int i = 0; i < FROGS_ONESHOTS[k].count; i++)
            free_wav(&bank.sfx_frogs[k][i]);
    for (int k = 0; k < 9; k++)
        for (int i = 0; i < FROGS_LOOPS[k].count; i++)
            free_wav(&bank.sfx_frogs_loops[k][i]);
    for (int k = 0; k < 25; k++)
        for (int i = 0; i < FLOWER_ONESHOTS[k].count; i++)
            free_wav(&bank.sfx_flower[k][i]);
    for (int k = 0; k < 2; k++)
        free_wav(&bank.sfx_flower_loops[k][0]);
    for (int k = 0; k < FOREST_SFX_ROWS; k++)
        for (int i = 0; i < FOREST_SFX[k].count; i++)
            free_wav(&bank.sfx_forest[k][i]);
    for (int k = 0; k < TREE_SFX_ROWS; k++)
        for (int i = 0; i < TREE_SFX[k].count; i++)
            free_wav(&bank.sfx_tree[k][i]);
    for (int k = 0; k < CIRCUS_SFX_ROWS; k++)
        for (int i = 0; i < CIRCUS_SFX[k].count; i++)
            free_wav(&bank.sfx_circus[k][i]);
    for (int k = 0; k < MOUNTAIN_SFX_ROWS; k++)
        for (int i = 0; i < MOUNTAIN_SFX[k].count; i++)
            free_wav(&bank.sfx_mountain[k][i]);
    for (int k = 0; k < 32; k++)
        for (int i = 0; i < BLIMP_SFX[k].count; i++)
            free_wav(&bank.sfx_blimp[k][i]);
    for (int k = 0; k < BLIMP_PLANE_COUNT; k++)
        for (int i = 0; i < BLIMP_PLANE_SFX[k].count; i++)
            free_wav(&bank.sfx_blimp_plane[k][i]);
    for (int k = 0; k < BLIMP_PLAYER_COUNT; k++)
        for (int i = 0; i < BLIMP_PLAYER_SFX[k].count && i < 16; i++)
            free_wav(&bank.sfx_blimp_player[k][i]);
    free_wav(&bank.sfx_slime_tomb_death);
    free_wav(&bank.sfx_super_beam_start);
    free_wav(&bank.sfx_super_beam_loop);
    free_wav(&bank.sfx_super_beam_end);
    free_wav(&bank.sfx_super_beam_hit);
    free_wav(&bank.sfx_super_invincibility);
    free_wav(&bank.sfx_super_ghost);
    free_variant_set(bank.sfx_super_ghost_voice);
    free_variant_set(bank.sfx_bravo);
}
