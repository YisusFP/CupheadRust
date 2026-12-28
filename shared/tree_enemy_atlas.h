#pragma once
#include "atlas_types.h"
#include "forest_atlas.h"
// GENERADO por tools/pack_tree_enemies.py desde los Animator de Treetop Trouble. No editar a mano.
// Clip = un estado de un Animator (TEN_<OBJ> + indice del estado en su controller) -> pistas (un SpriteRenderer
// cada una: transformacion de su padre respecto a la raiz, capa y orden) -> llaves (tiempo, sprite, posicion local).
// Las pistas con len > 0 son de un Animator hijo (ramitas): van en bucle con su propio reloj.

#ifdef __PSP__
const int TREE_EN_ATLAS_PAGES = TREE_EN_NAT_PAGES;
#else
const int TREE_EN_ATLAS_PAGES = 17;
#endif

struct TreeEnKey { float t; int16_t spr; float dx, dy; };
// sel: SelectColor de la mariposa (1 Purple, 2 Yellow, 3 Pink); 0 = siempre.
struct TreeEnTrack { uint16_t key0, nkeys; int16_t order; uint8_t layer; float px, py, rot, sx, sy, psx, psy, len; uint8_t sel; };
struct TreeEnClip { float len, end; uint8_t loop, ntracks; uint16_t track0; };

enum TreeEnClipId : uint16_t
{
    TEN_WOODPECKER_FALSE = 0, // 
    TEN_WOODPECKER_ATTACK_WARNING = 1, // anim_platforming_woodpecker_attack_warning.anim
    TEN_WOODPECKER_ATTACK = 2, // anim_platforming_woodpecker_attack_start.anim
    TEN_WOODPECKER_MOVING_UP = 3, // anim_platforming_woodpecker_moving_up.anim
    TEN_WOODPECKER_MOVING_DOWN = 4, // anim_platforming_woodpecker_moving_down.anim
    TEN_WOODPECKER_L1_FALSE = 5, // 
    TEN_WOODPECKER_L1_FX = 6, // anim_platforming_woodpecker_fx.anim
    TEN_BEETLE_IDLE = 7, // anim_platforming_level_beetle_idle.anim
    TEN_BEETLE_TURN = 8, // anim_platforming_level_beetle_turn_1.anim
    TEN_BEETLE_IDLE_2 = 9, // anim_platforming_level_beetle_idle_2.anim
    TEN_DRAGONFLY_IDLE = 10, // anim_platforming_dragonfly_idle.anim
    TEN_DRAGONFLY_WARNING_START = 11, // anim_platforming_dragonfly_attack_warning_start.anim
    TEN_DRAGONFLY_WARNING_LOOP = 12, // anim_platforming_dragonfly_attack_warning_loop.anim
    TEN_DRAGONFLY_WARNING_END = 13, // anim_platforming_dragonfly_attack_warning_end.anim
    TEN_DRAGONFLY_ATTACK_START = 14, // anim_platforming_dragonfly_attack_start.anim
    TEN_DRAGONFLY_ATTACK_LOOP = 15, // anim_platforming_dragonfly_attack_loop.anim
    TEN_DRAGONFLY_ATTACK_END = 16, // anim_platforming_dragonfly_attack_end.anim
    TEN_DRAGONFLY_ATTACK_TO_IDLE = 17, // anim_platforming_dragonfly_attack_to_idle.anim
    TEN_DRAGONFLY_DEATH = 18, // anim_platforming_dragonfly_death.anim
    TEN_MOSQUITO_PICK_TYPE = 19, // 
    TEN_MOSQUITO_AA_TRANS = 20, // anim_platforming_mosquito_aa_trans.anim
    TEN_MOSQUITO_AA_STRUGGLE = 21, // anim_platforming_mosquito_aa_struggle.anim
    TEN_MOSQUITO_A_DEATH = 22, // anim_platforming_mosquito_a_death.anim
    TEN_MOSQUITO_AB_IDLE = 23, // anim_platforming_mosquito_ab_idle.anim
    TEN_MOSQUITO_AB_STRUGGLE = 24, // anim_platforming_mosquito_ab_struggle.anim
    TEN_MOSQUITO_AB_TRANS = 25, // anim_platforming_mosquito_ab_trans.anim
    TEN_MOSQUITO_AC_IDLE = 26, // anim_platforming_mosquito_ac_idle.anim
    TEN_MOSQUITO_AC_TRANS = 27, // anim_platforming_mosquito_ac_trans.anim
    TEN_MOSQUITO_AC_STRUGGLE = 28, // anim_platforming_mosquito_ac_struggle.anim
    TEN_MOSQUITO_BA_IDLE = 29, // anim_platforming_mosquito_ba_idle.anim
    TEN_MOSQUITO_B_DEATH = 30, // anim_platforming_mosquito_b_death.anim
    TEN_MOSQUITO_BA_TRANS = 31, // anim_platforming_mosquito_ba_trans.anim
    TEN_MOSQUITO_BA_STRUGGLE = 32, // anim_platforming_mosquito_ba_struggle.anim
    TEN_MOSQUITO_BB_IDLE = 33, // anim_platforming_mosquito_bb_idle.anim
    TEN_MOSQUITO_BB_STRUGGLE = 34, // anim_platforming_mosquito_bb_struggle.anim
    TEN_MOSQUITO_BB_TRANS = 35, // anim_platforming_mosquito_bb_trans.anim
    TEN_MOSQUITO_BC_IDLE = 36, // anim_platforming_mosquito_bc_idle.anim
    TEN_MOSQUITO_BC_STRUGGLE = 37, // anim_platforming_mosquito_bc_struggle.anim
    TEN_MOSQUITO_BC_TRANS = 38, // anim_platforming_mosquito_bc_trans.anim
    TEN_MOSQUITO_CA_IDLE = 39, // anim_platforming_mosquito_ca_idle.anim
    TEN_MOSQUITO_CA_TRANS = 40, // anim_platforming_mosquito_ca_trans.anim
    TEN_MOSQUITO_CA_STRUGGLE = 41, // anim_platforming_mosquito_ca_struggle.anim
    TEN_MOSQUITO_C_DEATH = 42, // anim_platforming_mosquito_c_death.anim
    TEN_MOSQUITO_CB_IDLE = 43, // anim_platforming_mosquito_cb_idle.anim
    TEN_MOSQUITO_CB_STRUGGLE = 44, // anim_platforming_mosquito_cb_struggle.anim
    TEN_MOSQUITO_CB_TRANS = 45, // anim_platforming_mosquito_cb_trans.anim
    TEN_MOSQUITO_CC_IDLE = 46, // anim_platforming_mosquito_cc_idle.anim
    TEN_MOSQUITO_AA_IDLE = 47, // anim_platforming_mosquito_aa_idle.anim
    TEN_MOSQUITO_CC_TRANS = 48, // anim_platforming_mosquito_cc_trans.anim
    TEN_MOSQUITO_CC_STRUGGLE = 49, // anim_platforming_mosquito_cc_struggle.anim
    TEN_LOG_A_PICK = 50, // 
    TEN_LOG_A_A_ATTACK_LEGS = 51, // anim_platforming_log_a_legs_attack.anim
    TEN_LOG_A_A_IDLE = 52, // anim_platforming_log_a_idle.anim
    TEN_LOG_A_A_ATTACK = 53, // anim_platforming_log_a_attack.anim
    TEN_LOG_A_A_IDLE_LEGS = 54, // anim_platforming_log_a_legs_idle.anim
    TEN_LOG_B_PICK = 55, // 
    TEN_LOG_B_B_ATTACK = 56, // anim_platforming_log_b_attack.anim
    TEN_LOG_B_B_LEGS_IDLE = 57, // anim_platforming_log_b_legs_idle.anim
    TEN_LOG_B_B_LEGS_ATTACK = 58, // anim_platforming_log_b_legs_attack.anim
    TEN_LOG_B_B_IDLE = 59, // anim_platforming_log_b_idle.anim
    TEN_LOG_C_PICK = 60, // 
    TEN_LOG_C_C_LEGS_ATTACK = 61, // anim_platforming_log_c_legs_attack.anim
    TEN_LOG_C_C_IDLE = 62, // anim_platforming_log_c_idle.anim
    TEN_LOG_C_C_ATTACK = 63, // anim_platforming_log_c_attack.anim
    TEN_LOG_C_C_LEGS_IDLE = 64, // anim_platforming_log_c_legs_idle.anim
    TEN_LOG_D_ANIM_PLATFORMING_LOG_D_IDLE = 65, // anim_platforming_log_d_idle.anim
    TEN_LOG_D_ANIM_PLATFORMING_LOG_D__LEGSIDLE = 66, // anim_platforming_log_d_legs_idle.anim
    TEN_LOG_E_ANIM_PLATFORMING_LOG_E_IDLE = 67, // anim_platforming_log_e_idle.anim
    TEN_LOG_E_ANIM_PLATFORMING_LOG_E_LEGS_IDLE = 68, // anim_platforming_log_e_legs_idle.anim
    TEN_LOG_F_ANIM_PLATFORMING_LOG_F_IDLE = 69, // anim_platforming_log_f_idle.anim
    TEN_LOG_F_ANIM_PLATFORMING_LOG_F_LEGS_IDLE = 70, // anim_platforming_log_f_legs_idle.anim
    TEN_LADYBUG_FAST_GROUND = 71, // anim_platforming_ladybug_fast_ground.anim
    TEN_LADYBUG_FAST_BOUNCE = 72, // anim_platforming_ladybug_fast_bounce.anim
    TEN_LADYBUG_SLOW_GROUND = 73, // anim_platforming_ladybug_slow_ground.anim
    TEN_LADYBUG_SLOW_BOUNCE = 74, // anim_platforming_ladybug_slow_bounce.anim
    TEN_LADYBUG_PINK_SLOW_GROUND = 75, // anim_platforming_ladybug_pink_slow_bounce.anim
    TEN_LOG_SHOT_START = 76, // 
    TEN_LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE = 77, // anim_platforming_log_projectile.anim
    TEN_LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE_PINK = 78, // anim_platforming_log_projectile_pink.anim
    TEN_DF_SHOT_ANIM_LEVEL_DICE_PALACE_CIGAR_BULLET = 79, // anim_level_dice_palace_cigar_bullet.anim
    TEN_BUTTERFLY_PICK = 80, // 
    TEN_BUTTERFLY_P2 = 81, // anim_platforming_small_butterfly_p2.anim
    TEN_BUTTERFLY_P3 = 82, // anim_platforming_small_butterfly_p3.anim
    TEN_BUTTERFLY_P4 = 83, // anim_platforming_small_butterfly_p4.anim
    TEN_BUTTERFLY_P1 = 84, // anim_platforming_small_butterfly_p1.anim
    TEN_LOG_PUFF_ANIM_PLATFORMING_LOG_PUFF = 85, // anim_platforming_log_puff.anim
    TEN_LOG_FX_ANIM_PLATFORMING_LOG_FX = 86, // anim_platforming_log_FX.anim
    TEN_LOG_EXPLODE_ANIM_PLATFORMING_EXPLODE_FX = 87, // anim_platforming_explode_FX.anim
    TEN_DF_SHOT_FX_ANIM_LEVEL_DICE_PALACE_CIGAR_BULLET_FX = 88, // anim_level_dice_palace_cigar_bullet_fx.anim
    TEN_LOG_PIECE_1_A_ANIM_PLATFORMING_LOG_PIECE_1_A = 89, // anim_platforming_log_piece_1_a.anim
    TEN_LOG_PIECE_1_B_ANIM_PLATFORMING_LOG_PIECE_1_B = 90, // anim_platforming_log_piece_1_b.anim
    TEN_LOG_PIECE_1_C_ANIM_PLATFORMING_LOG_PIECE_1_C = 91, // anim_platforming_log_piece_1_c.anim
    TEN_LOG_PIECE_1_D_ANIM_PLATFORMING_LOG_PIECE_1_D = 92, // anim_platforming_log_piece_1_d.anim
    TEN_LOG_PIECE_2_A_ANIM_PLATFORMING_LOG_PIECE_2_A = 93, // anim_platforming_log_piece_2_a.anim
    TEN_LOG_PIECE_2_B_ANIM_PLATFORMING_LOG_PIECE_2_B = 94, // anim_platforming_log_piece_2_b.anim
    TEN_LOG_PIECE_2_C_ANIM_PLATFORMING_LOG_PIECE_2_C = 95, // anim_platforming_log_piece_2_c.anim
    TEN_LOG_PIECE_2_D_ANIM_PLATFORMING_LOG_PIECE_2_D = 96, // anim_platforming_log_piece_2_d.anim
    TEN_LOG_PIECE_3_A_ANIM_PLATFORMING_LOG_PIECE_3_A = 97, // anim_platforming_log_piece_3_a.anim
    TEN_LOG_PIECE_3_B_ANIM_PLATFORMING_LOG_PIECE_3_B = 98, // anim_platforming_log_piece_3_b.anim
    TEN_LOG_PIECE_3_C_ANIM_PLATFORMING_LOG_PIECE_3_C = 99, // anim_platforming_log_piece_3_c.anim
    TEN_LOG_PIECE_3_D_ANIM_PLATFORMING_LOG_PIECE_3_D = 100, // anim_platforming_log_piece_3_d.anim
    TEN_LOG_PIECE_4_A_ANIM_PLATFORMING_LOG_PIECE_4_A = 101, // anim_platforming_log_piece_4_a.anim
    TEN_LOG_PIECE_4_B_ANIM_PLATFORMING_LOG_PIECE_4_B = 102, // anim_platforming_log_piece_4_B.anim
    TEN_LOG_PIECE_4_C_ANIM_PLATFORMING_LOG_PIECE_4_C = 103, // anim_platforming_log_piece_4_c.anim
    TEN_LOG_PIECE_4_D_ANIM_PLATFORMING_LOG_PIECE_4_D = 104, // anim_platforming_log_piece_4_d.anim
    TEN_LOG_PIECE_5_A_ANIM_PLATFORMING_LOG_PIECE_5_A = 105, // anim_platforming_log_piece_5_a.anim
    TEN_LOG_PIECE_5_A_ANIM_PLATFORMING_LOG_PIECE_5_B = 106, // 
    TEN_LOG_PIECE_5_B_ANIM_PLATFORMING_LOG_PIECE_5_B = 107, // anim_platforming_log_piece_5_b.anim
    TEN_LOG_PIECE_5_C_ANIM_PLATFORMING_LOG_PIECE_5_C = 108, // anim_platforming_log_piece_5_C.anim
    TEN_LOG_PIECE_5_D_ANIM_PLATFORMING_LOG_PIECE_5_D = 109, // anim_platforming_log_piece_5_d.anim
    TEN_PROPELLER = 110, // anim_platforming_level_propellor
    TEN_COIN_IDLE = 111, // anim_level_coin_idle
    TEN_COIN_DEATH = 112, // anim_level_coin_death
    TEN_BIG_EXPLOSION_A = 113, // anim_platformer_big_explosion_A
    TEN_BIG_EXPLOSION_B = 114, // anim_platformer_big_explosion_B
    TEN_BIG_EXPLOSION_C = 115, // anim_platformer_big_explosion_C
    TEN_SMALL_EXPLOSION_A = 116, // anim_platformer_small_explosion_A
    TEN_SMALL_EXPLOSION_B = 117, // anim_platformer_small_explosion_B
    TEN_SMALL_EXPLOSION_C = 118, // anim_platformer_small_explosion_C
    TEN_BIG_LIGHTNING = 119, // anim_platformer_big_explosion_lightning
    TEN_SMALL_LIGHTNING = 120, // anim_platformer_small_explosion_lightning
    TEN_BIG_STARS_A = 121, // anim_platformer_big_explosion_stars_A
    TEN_BIG_STARS_B = 122, // anim_platformer_big_explosion_stars_B
    TEN_SMALL_STARS_A = 123, // anim_platformer_small_explosion_stars_A
    TEN_SMALL_STARS_B = 124, // anim_platformer_small_explosion_stars_B
    TEN_CLIP_COUNT = 125
};
// Primer clip y numero de estados de cada capa de cada Animator
const int TEN_WOODPECKER_BASE = 0, TEN_WOODPECKER_STATES = 5; // capa Base Layer
const int TEN_WOODPECKER_FX_BASE = 5, TEN_WOODPECKER_FX_STATES = 2; // capa FX
const int TEN_BEETLE_BASE = 7, TEN_BEETLE_STATES = 3; // capa Base Layer
const int TEN_DRAGONFLY_BASE = 10, TEN_DRAGONFLY_STATES = 9; // capa Base Layer
const int TEN_MOSQUITO_BASE = 19, TEN_MOSQUITO_STATES = 31; // capa Base Layer
const int TEN_LOG_A_BASE = 50, TEN_LOG_A_STATES = 5; // capa Base Layer
const int TEN_LOG_B_BASE = 55, TEN_LOG_B_STATES = 5; // capa Base Layer
const int TEN_LOG_C_BASE = 60, TEN_LOG_C_STATES = 5; // capa Base Layer
const int TEN_LOG_D_BASE = 65, TEN_LOG_D_STATES = 2; // capa Base Layer
const int TEN_LOG_E_BASE = 67, TEN_LOG_E_STATES = 2; // capa Base Layer
const int TEN_LOG_F_BASE = 69, TEN_LOG_F_STATES = 2; // capa Base Layer
const int TEN_LADYBUG_BASE = 71, TEN_LADYBUG_STATES = 5; // capa Base Layer
const int TEN_LOG_SHOT_BASE = 76, TEN_LOG_SHOT_STATES = 3; // capa Base Layer
const int TEN_DF_SHOT_BASE = 79, TEN_DF_SHOT_STATES = 1; // capa Base Layer
const int TEN_BUTTERFLY_BASE = 80, TEN_BUTTERFLY_STATES = 5; // capa Base Layer
const int TEN_LOG_PUFF_BASE = 85, TEN_LOG_PUFF_STATES = 1; // capa Base Layer
const int TEN_LOG_FX_BASE = 86, TEN_LOG_FX_STATES = 1; // capa Base Layer
const int TEN_LOG_EXPLODE_BASE = 87, TEN_LOG_EXPLODE_STATES = 1; // capa Base Layer
const int TEN_DF_SHOT_FX_BASE = 88, TEN_DF_SHOT_FX_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_1_A_BASE = 89, TEN_LOG_PIECE_1_A_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_1_B_BASE = 90, TEN_LOG_PIECE_1_B_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_1_C_BASE = 91, TEN_LOG_PIECE_1_C_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_1_D_BASE = 92, TEN_LOG_PIECE_1_D_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_2_A_BASE = 93, TEN_LOG_PIECE_2_A_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_2_B_BASE = 94, TEN_LOG_PIECE_2_B_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_2_C_BASE = 95, TEN_LOG_PIECE_2_C_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_2_D_BASE = 96, TEN_LOG_PIECE_2_D_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_3_A_BASE = 97, TEN_LOG_PIECE_3_A_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_3_B_BASE = 98, TEN_LOG_PIECE_3_B_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_3_C_BASE = 99, TEN_LOG_PIECE_3_C_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_3_D_BASE = 100, TEN_LOG_PIECE_3_D_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_4_A_BASE = 101, TEN_LOG_PIECE_4_A_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_4_B_BASE = 102, TEN_LOG_PIECE_4_B_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_4_C_BASE = 103, TEN_LOG_PIECE_4_C_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_4_D_BASE = 104, TEN_LOG_PIECE_4_D_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_5_A_BASE = 105, TEN_LOG_PIECE_5_A_STATES = 2; // capa Base Layer
const int TEN_LOG_PIECE_5_B_BASE = 107, TEN_LOG_PIECE_5_B_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_5_C_BASE = 108, TEN_LOG_PIECE_5_C_STATES = 1; // capa Base Layer
const int TEN_LOG_PIECE_5_D_BASE = 109, TEN_LOG_PIECE_5_D_STATES = 1; // capa Base Layer
// localScale de la raiz de cada objeto en la escena o el prefab (el core solo da el espejo)
const float TEN_WOODPECKER_SX = 0.94f, TEN_WOODPECKER_SY = 0.94f;
const float TEN_BEETLE_SX = 1.0f, TEN_BEETLE_SY = 1.0f;
const float TEN_DRAGONFLY_SX = 0.94f, TEN_DRAGONFLY_SY = 0.94f;
const float TEN_MOSQUITO_SX = 0.94f, TEN_MOSQUITO_SY = 0.94f;
const float TEN_LOG_A_SX = 1.0f, TEN_LOG_A_SY = 1.0f;
const float TEN_LOG_B_SX = 1.0f, TEN_LOG_B_SY = 1.0f;
const float TEN_LOG_C_SX = 1.0f, TEN_LOG_C_SY = 1.0f;
const float TEN_LOG_D_SX = 1.0f, TEN_LOG_D_SY = 1.0f;
const float TEN_LOG_E_SX = 1.0f, TEN_LOG_E_SY = 1.0f;
const float TEN_LOG_F_SX = 1.0f, TEN_LOG_F_SY = 1.0f;
const float TEN_LADYBUG_SX = 0.94f, TEN_LADYBUG_SY = 0.94f;
const float TEN_LOG_SHOT_SX = 0.8f, TEN_LOG_SHOT_SY = 0.8f;
const float TEN_DF_SHOT_SX = 1.25f, TEN_DF_SHOT_SY = 1.25f;
const float TEN_BUTTERFLY_SX = 1.0f, TEN_BUTTERFLY_SY = 1.0f;
const float TEN_LOG_PUFF_SX = 1.0f, TEN_LOG_PUFF_SY = 1.0f;
const float TEN_LOG_FX_SX = 1.0f, TEN_LOG_FX_SY = 1.0f;
const float TEN_LOG_EXPLODE_SX = 1.0f, TEN_LOG_EXPLODE_SY = 1.0f;
const float TEN_DF_SHOT_FX_SX = 1.0f, TEN_DF_SHOT_FX_SY = 1.0f;
const float TEN_LOG_PIECE_1_A_SX = 1.0f, TEN_LOG_PIECE_1_A_SY = 1.0f;
const float TEN_LOG_PIECE_1_B_SX = 1.0f, TEN_LOG_PIECE_1_B_SY = 1.0f;
const float TEN_LOG_PIECE_1_C_SX = 1.0f, TEN_LOG_PIECE_1_C_SY = 1.0f;
const float TEN_LOG_PIECE_1_D_SX = 1.0f, TEN_LOG_PIECE_1_D_SY = 1.0f;
const float TEN_LOG_PIECE_2_A_SX = 1.0f, TEN_LOG_PIECE_2_A_SY = 1.0f;
const float TEN_LOG_PIECE_2_B_SX = 1.0f, TEN_LOG_PIECE_2_B_SY = 1.0f;
const float TEN_LOG_PIECE_2_C_SX = 1.0f, TEN_LOG_PIECE_2_C_SY = 1.0f;
const float TEN_LOG_PIECE_2_D_SX = 1.0f, TEN_LOG_PIECE_2_D_SY = 1.0f;
const float TEN_LOG_PIECE_3_A_SX = 1.0f, TEN_LOG_PIECE_3_A_SY = 1.0f;
const float TEN_LOG_PIECE_3_B_SX = 1.0f, TEN_LOG_PIECE_3_B_SY = 1.0f;
const float TEN_LOG_PIECE_3_C_SX = 1.0f, TEN_LOG_PIECE_3_C_SY = 1.0f;
const float TEN_LOG_PIECE_3_D_SX = 1.0f, TEN_LOG_PIECE_3_D_SY = 1.0f;
const float TEN_LOG_PIECE_4_A_SX = 1.0f, TEN_LOG_PIECE_4_A_SY = 1.0f;
const float TEN_LOG_PIECE_4_B_SX = 1.0f, TEN_LOG_PIECE_4_B_SY = 1.0f;
const float TEN_LOG_PIECE_4_C_SX = 1.0f, TEN_LOG_PIECE_4_C_SY = 1.0f;
const float TEN_LOG_PIECE_4_D_SX = 1.0f, TEN_LOG_PIECE_4_D_SY = 1.0f;
const float TEN_LOG_PIECE_5_A_SX = 1.0f, TEN_LOG_PIECE_5_A_SY = 1.0f;
const float TEN_LOG_PIECE_5_B_SX = 1.0f, TEN_LOG_PIECE_5_B_SY = 1.0f;
const float TEN_LOG_PIECE_5_C_SX = 1.0f, TEN_LOG_PIECE_5_C_SY = 1.0f;
const float TEN_LOG_PIECE_5_D_SX = 1.0f, TEN_LOG_PIECE_5_D_SY = 1.0f;

#ifndef __PSP__
const SpriteFrame TREE_EN_FRAMES[990] = {
    {8, 524, 1696, 914, 294, 0, 0},
    {9, 522, 0, 914, 293, 0, 0},
    {8, 514, 808, 932, 292, 0, 0},
    {0, 0, 1650, 940, 304, 0, 0},
    {10, 0, 0, 857, 274, 0, 0},
    {8, 894, 1400, 925, 294, 0, 0},
    {4, 0, 1720, 957, 325, 0, 0},
    {8, 0, 1120, 892, 313, 0, 0},
    {8, 511, 0, 884, 319, 0, 0},
    {8, 894, 1102, 919, 296, 0, 0},
    {8, 894, 500, 900, 306, 0, 0},
    {7, 536, 1715, 890, 324, 0, 0},
    {0, 942, 1611, 878, 323, 0, 0},
    {4, 959, 1772, 904, 268, 0, 0},
    {5, 1137, 1780, 909, 242, 0, 0},
    {10, 457, 915, 916, 234, 0, 0},
    {10, 457, 1151, 900, 231, 0, 0},
    {3, 0, 1913, 375, 132, 0, 0},
    {1, 933, 1907, 389, 138, 0, 0},
    {1, 539, 1907, 392, 138, 0, 0},
    {13, 1405, 1924, 347, 121, 0, 0},
    {14, 1269, 1146, 164, 149, 0, 0},
    {1, 678, 1118, 165, 149, 0, 0},
    {5, 1845, 965, 166, 149, 0, 0},
    {15, 478, 1113, 164, 149, 0, 0},
    {15, 456, 1413, 162, 144, 0, 0},
    {15, 1889, 1366, 153, 147, 0, 0},
    {8, 1862, 1902, 170, 143, 0, 0},
    {8, 1862, 1607, 172, 144, 0, 0},
    {12, 1870, 841, 174, 148, 0, 0},
    {9, 1259, 295, 174, 146, 0, 0},
    {8, 1862, 1753, 167, 147, 0, 0},
    {13, 1189, 796, 178, 145, 0, 0},
    {4, 1865, 1772, 177, 143, 0, 0},
    {15, 0, 1391, 152, 143, 0, 0},
    {15, 463, 1264, 164, 147, 0, 0},
    {3, 0, 1302, 719, 609, 0, 0},
    {3, 733, 0, 761, 601, 0, 0},
    {1, 1497, 1285, 508, 744, 0, 0},
    {4, 670, 1111, 668, 604, 0, 0},
    {4, 0, 1111, 668, 607, 0, 0},
    {1, 678, 1285, 817, 620, 0, 0},
    {6, 1191, 548, 524, 624, 0, 0},
    {3, 733, 603, 712, 632, 0, 0},
    {2, 0, 1235, 739, 639, 0, 0},
    {2, 0, 0, 788, 635, 0, 0},
    {2, 1490, 0, 545, 640, 0, 0},
    {5, 1137, 1197, 604, 581, 0, 0},
    {4, 0, 542, 722, 567, 0, 0},
    {4, 1340, 1215, 700, 555, 0, 0},
    {2, 0, 688, 877, 545, 0, 0},
    {5, 1231, 0, 663, 544, 0, 0},
    {4, 0, 0, 799, 540, 0, 0},
    {2, 879, 688, 816, 537, 0, 0},
    {0, 910, 0, 922, 793, 0, 0},
    {0, 910, 795, 884, 814, 0, 0},
    {0, 0, 827, 836, 821, 0, 0},
    {0, 0, 0, 908, 825, 0, 0},
    {12, 1757, 1745, 288, 290, 0, 0},
    {11, 1807, 402, 236, 329, 0, 0},
    {7, 1428, 1592, 236, 335, 0, 0},
    {10, 1799, 0, 246, 348, 0, 0},
    {1, 0, 0, 843, 771, 0, 0},
    {0, 1796, 795, 245, 296, 0, 0},
    {1, 845, 617, 774, 666, 0, 0},
    {3, 0, 0, 731, 628, 0, 0},
    {1, 845, 0, 895, 615, 0, 0},
    {1, 0, 773, 676, 805, 0, 0},
    {6, 556, 1181, 423, 789, 0, 0},
    {6, 1396, 1174, 407, 795, 0, 0},
    {7, 0, 0, 410, 776, 0, 0},
    {7, 1669, 1048, 367, 776, 0, 0},
    {6, 981, 1174, 413, 790, 0, 0},
    {14, 1021, 1146, 246, 180, 0, 0},
    {15, 1241, 182, 248, 174, 0, 0},
    {15, 990, 178, 249, 175, 0, 0},
    {15, 990, 355, 248, 174, 0, 0},
    {15, 1240, 358, 247, 174, 0, 0},
    {15, 1743, 177, 249, 173, 0, 0},
    {13, 1916, 1732, 92, 190, 0, 0},
    {8, 1953, 194, 93, 189, 0, 0},
    {13, 1935, 579, 110, 189, 0, 0},
    {12, 224, 1189, 111, 182, 0, 0},
    {12, 1949, 0, 90, 191, 0, 0},
    {13, 1420, 796, 254, 190, 0, 0},
    {14, 251, 192, 251, 190, 0, 0},
    {14, 510, 0, 254, 189, 0, 0},
    {13, 1677, 964, 254, 190, 0, 0},
    {14, 1526, 0, 253, 188, 0, 0},
    {13, 1419, 1137, 256, 189, 0, 0},
    {13, 1677, 1156, 254, 190, 0, 0},
    {14, 1781, 0, 253, 188, 0, 0},
    {13, 1677, 579, 256, 189, 0, 0},
    {13, 1672, 1348, 254, 190, 0, 0},
    {14, 1526, 190, 253, 188, 0, 0},
    {14, 510, 191, 253, 189, 0, 0},
    {14, 1740, 1697, 253, 174, 0, 0},
    {14, 1230, 1870, 254, 174, 0, 0},
    {15, 0, 0, 253, 174, 0, 0},
    {14, 992, 1507, 253, 175, 0, 0},
    {14, 1740, 1873, 254, 173, 0, 0},
    {3, 1780, 1863, 256, 182, 0, 0},
    {14, 1230, 1684, 243, 182, 0, 0},
    {15, 255, 0, 243, 181, 0, 0},
    {15, 1247, 0, 243, 180, 0, 0},
    {14, 1475, 1318, 243, 182, 0, 0},
    {6, 1805, 1863, 241, 180, 0, 0},
    {15, 0, 359, 241, 180, 0, 0},
    {14, 1720, 1329, 243, 182, 0, 0},
    {15, 0, 176, 243, 181, 0, 0},
    {15, 496, 183, 241, 180, 0, 0},
    {14, 1475, 1502, 243, 182, 0, 0},
    {15, 500, 0, 243, 181, 0, 0},
    {15, 745, 178, 243, 180, 0, 0},
    {15, 0, 541, 241, 177, 0, 0},
    {15, 488, 722, 243, 171, 0, 0},
    {2, 407, 1876, 241, 170, 0, 0},
    {15, 243, 892, 243, 171, 0, 0},
    {15, 733, 714, 244, 171, 0, 0},
    {15, 0, 896, 241, 168, 0, 0},
    {14, 1267, 383, 248, 190, 0, 0},
    {14, 1016, 384, 248, 190, 0, 0},
    {14, 1781, 190, 249, 191, 0, 0},
    {14, 0, 578, 248, 189, 0, 0},
    {14, 251, 576, 247, 190, 0, 0},
    {14, 765, 192, 249, 191, 0, 0},
    {14, 1517, 573, 248, 189, 0, 0},
    {14, 754, 385, 248, 190, 0, 0},
    {14, 1519, 380, 247, 191, 0, 0},
    {14, 502, 575, 248, 190, 0, 0},
    {14, 504, 382, 248, 191, 0, 0},
    {14, 0, 192, 249, 192, 0, 0},
    {13, 1917, 1540, 91, 190, 0, 0},
    {12, 1949, 193, 92, 186, 0, 0},
    {10, 1197, 1857, 118, 189, 0, 0},
    {13, 1928, 1348, 116, 181, 0, 0},
    {12, 628, 1802, 86, 188, 0, 0},
    {14, 1502, 954, 250, 183, 0, 0},
    {15, 745, 0, 249, 176, 0, 0},
    {15, 996, 0, 249, 176, 0, 0},
    {15, 739, 360, 248, 174, 0, 0},
    {15, 243, 360, 248, 174, 0, 0},
    {15, 1492, 176, 249, 174, 0, 0},
    {13, 1661, 1540, 254, 190, 0, 0},
    {13, 1661, 1732, 253, 190, 0, 0},
    {13, 1717, 0, 254, 191, 0, 0},
    {13, 1164, 1137, 253, 192, 0, 0},
    {7, 1666, 1826, 255, 192, 0, 0},
    {10, 477, 276, 256, 192, 0, 0},
    {13, 1160, 1338, 254, 192, 0, 0},
    {9, 1002, 295, 255, 192, 0, 0},
    {13, 1717, 193, 254, 191, 0, 0},
    {13, 1677, 770, 252, 192, 0, 0},
    {14, 1020, 0, 251, 190, 0, 0},
    {6, 228, 1786, 256, 191, 0, 0},
    {14, 988, 1329, 253, 176, 0, 0},
    {14, 0, 1146, 256, 176, 0, 0},
    {14, 1486, 1870, 252, 175, 0, 0},
    {14, 735, 1329, 251, 178, 0, 0},
    {14, 258, 1146, 256, 175, 0, 0},
    {2, 1697, 1040, 256, 184, 0, 0},
    {14, 250, 768, 243, 187, 0, 0},
    {14, 1738, 1140, 242, 187, 0, 0},
    {14, 245, 1329, 243, 185, 0, 0},
    {14, 0, 769, 243, 187, 0, 0},
    {14, 245, 957, 243, 186, 0, 0},
    {14, 245, 1516, 243, 185, 0, 0},
    {14, 500, 767, 243, 188, 0, 0},
    {14, 1766, 949, 243, 189, 0, 0},
    {14, 744, 1686, 241, 185, 0, 0},
    {14, 745, 767, 243, 187, 0, 0},
    {6, 1805, 1674, 241, 187, 0, 0},
    {14, 255, 1703, 243, 185, 0, 0},
    {15, 493, 365, 243, 177, 0, 0},
    {15, 1239, 534, 242, 175, 0, 0},
    {15, 243, 715, 243, 175, 0, 0},
    {15, 738, 536, 243, 176, 0, 0},
    {15, 0, 720, 241, 174, 0, 0},
    {14, 1720, 1513, 243, 182, 0, 0},
    {13, 1189, 602, 253, 192, 0, 0},
    {14, 766, 0, 252, 190, 0, 0},
    {13, 1478, 386, 254, 191, 0, 0},
    {13, 1223, 281, 253, 192, 0, 0},
    {14, 0, 0, 253, 190, 0, 0},
    {13, 1734, 386, 254, 191, 0, 0},
    {13, 1164, 943, 254, 192, 0, 0},
    {13, 1462, 0, 253, 192, 0, 0},
    {13, 1405, 1532, 254, 191, 0, 0},
    {13, 1405, 1725, 254, 190, 0, 0},
    {14, 255, 0, 253, 190, 0, 0},
    {13, 1416, 1331, 254, 191, 0, 0},
    {14, 771, 1146, 248, 180, 0, 0},
    {15, 1744, 0, 248, 175, 0, 0},
    {15, 245, 183, 249, 175, 0, 0},
    {15, 989, 531, 248, 173, 0, 0},
    {15, 1492, 0, 250, 174, 0, 0},
    {15, 1491, 352, 249, 173, 0, 0},
    {8, 1953, 0, 92, 192, 0, 0},
    {13, 1933, 1145, 90, 190, 0, 0},
    {13, 1933, 770, 113, 189, 0, 0},
    {13, 1933, 961, 111, 182, 0, 0},
    {15, 1167, 1569, 85, 191, 0, 0},
    {14, 516, 1146, 253, 177, 0, 0},
    {14, 1480, 1139, 256, 177, 0, 0},
    {14, 744, 1873, 256, 173, 0, 0},
    {14, 0, 1705, 253, 178, 0, 0},
    {14, 735, 1509, 255, 175, 0, 0},
    {14, 1767, 573, 254, 184, 0, 0},
    {14, 990, 767, 243, 187, 0, 0},
    {14, 0, 958, 243, 186, 0, 0},
    {14, 987, 1686, 241, 185, 0, 0},
    {14, 745, 956, 243, 187, 0, 0},
    {14, 490, 957, 243, 186, 0, 0},
    {14, 490, 1329, 243, 185, 0, 0},
    {14, 990, 956, 243, 187, 0, 0},
    {14, 0, 1329, 243, 186, 0, 0},
    {14, 490, 1516, 243, 185, 0, 0},
    {14, 1235, 957, 243, 187, 0, 0},
    {14, 0, 1517, 243, 186, 0, 0},
    {14, 500, 1703, 242, 185, 0, 0},
    {14, 752, 577, 248, 188, 0, 0},
    {14, 1266, 575, 248, 189, 0, 0},
    {14, 251, 384, 249, 190, 0, 0},
    {14, 1768, 383, 250, 188, 0, 0},
    {14, 1254, 766, 246, 189, 0, 0},
    {14, 0, 386, 249, 190, 0, 0},
    {14, 1767, 759, 248, 188, 0, 0},
    {14, 1267, 192, 250, 189, 0, 0},
    {14, 1273, 0, 251, 190, 0, 0},
    {14, 1516, 764, 248, 188, 0, 0},
    {14, 1004, 576, 248, 189, 0, 0},
    {14, 1016, 192, 249, 190, 0, 0},
    {14, 1475, 1686, 243, 182, 0, 0},
    {15, 243, 536, 243, 177, 0, 0},
    {15, 488, 544, 243, 176, 0, 0},
    {15, 1489, 527, 243, 175, 0, 0},
    {15, 1742, 352, 243, 176, 0, 0},
    {15, 983, 706, 241, 174, 0, 0},
    {6, 1367, 1971, 85, 75, 0, 0},
    {6, 1454, 1971, 84, 75, 0, 0},
    {15, 1672, 1555, 89, 78, 0, 0},
    {15, 1670, 1194, 228, 106, 0, 0},
    {15, 1203, 1045, 233, 105, 0, 0},
    {15, 231, 1281, 229, 105, 0, 0},
    {15, 1427, 1253, 228, 106, 0, 0},
    {15, 1693, 978, 231, 106, 0, 0},
    {15, 0, 1283, 226, 106, 0, 0},
    {15, 231, 1173, 230, 106, 0, 0},
    {15, 968, 995, 233, 107, 0, 0},
    {15, 228, 1388, 226, 106, 0, 0},
    {15, 1189, 1260, 228, 106, 0, 0},
    {15, 952, 1719, 194, 83, 0, 0},
    {15, 952, 1804, 191, 84, 0, 0},
    {5, 922, 1197, 194, 85, 0, 0},
    {15, 949, 1925, 194, 83, 0, 0},
    {15, 1254, 1670, 190, 84, 0, 0},
    {15, 1145, 1890, 190, 84, 0, 0},
    {15, 1446, 1665, 193, 82, 0, 0},
    {16, 0, 0, 187, 83, 0, 0},
    {16, 189, 0, 187, 83, 0, 0},
    {15, 1723, 1911, 185, 84, 0, 0},
    {15, 1531, 1749, 187, 84, 0, 0},
    {15, 1672, 1657, 189, 83, 0, 0},
    {16, 378, 0, 189, 81, 0, 0},
    {15, 755, 1934, 192, 84, 0, 0},
    {15, 1337, 1890, 191, 83, 0, 0},
    {15, 1338, 1756, 191, 83, 0, 0},
    {15, 599, 1752, 191, 85, 0, 0},
    {15, 402, 1762, 195, 84, 0, 0},
    {15, 1720, 1742, 191, 82, 0, 0},
    {15, 1530, 1926, 191, 82, 0, 0},
    {15, 1530, 1841, 190, 83, 0, 0},
    {15, 1722, 1826, 188, 83, 0, 0},
    {15, 1145, 1804, 191, 84, 0, 0},
    {15, 170, 1881, 193, 92, 0, 0},
    {15, 562, 1934, 191, 85, 0, 0},
    {15, 758, 1839, 192, 84, 0, 0},
    {15, 562, 1848, 194, 84, 0, 0},
    {15, 1443, 1037, 231, 106, 0, 0},
    {15, 1419, 1361, 228, 105, 0, 0},
    {15, 1676, 1086, 230, 106, 0, 0},
    {15, 725, 998, 233, 106, 0, 0},
    {15, 872, 1319, 228, 106, 0, 0},
    {15, 1438, 1145, 230, 106, 0, 0},
    {15, 488, 1005, 233, 106, 0, 0},
    {15, 0, 1175, 229, 106, 0, 0},
    {15, 1657, 1302, 230, 105, 0, 0},
    {15, 243, 1065, 233, 106, 0, 0},
    {15, 958, 1211, 229, 106, 0, 0},
    {15, 629, 1322, 228, 104, 0, 0},
    {15, 960, 1104, 233, 105, 0, 0},
    {15, 0, 1066, 229, 107, 0, 0},
    {15, 1195, 1152, 230, 106, 0, 0},
    {15, 723, 1106, 233, 105, 0, 0},
    {15, 644, 1213, 226, 107, 0, 0},
    {2, 285, 637, 78, 49, 0, 0},
    {2, 365, 637, 78, 49, 0, 0},
    {15, 212, 1602, 80, 48, 0, 0},
    {15, 1338, 1841, 75, 45, 0, 0},
    {15, 1415, 1841, 75, 45, 0, 0},
    {2, 526, 637, 73, 45, 0, 0},
    {5, 965, 1936, 169, 110, 0, 0},
    {15, 1254, 1562, 175, 106, 0, 0},
    {15, 859, 1427, 186, 104, 0, 0},
    {13, 1223, 475, 194, 104, 0, 0},
    {15, 154, 1496, 189, 104, 0, 0},
    {15, 1102, 1368, 185, 105, 0, 0},
    {4, 1865, 1917, 167, 116, 0, 0},
    {1, 1324, 1907, 168, 118, 0, 0},
    {15, 620, 1523, 168, 114, 0, 0},
    {15, 557, 1639, 164, 111, 0, 0},
    {14, 0, 1885, 237, 117, 0, 0},
    {10, 1799, 350, 235, 119, 0, 0},
    {6, 1813, 368, 233, 118, 0, 0},
    {13, 1420, 988, 237, 117, 0, 0},
    {14, 239, 1890, 235, 118, 0, 0},
    {6, 1813, 247, 233, 119, 0, 0},
    {2, 887, 1918, 237, 120, 0, 0},
    {6, 1813, 0, 232, 122, 0, 0},
    {13, 1160, 1532, 235, 123, 0, 0},
    {13, 1754, 1924, 237, 121, 0, 0},
    {2, 650, 1918, 235, 122, 0, 0},
    {6, 1813, 124, 233, 121, 0, 0},
    {2, 1126, 1918, 237, 118, 0, 0},
    {3, 377, 1913, 235, 119, 0, 0},
    {14, 476, 1890, 233, 118, 0, 0},
    {15, 997, 1569, 168, 110, 0, 0},
    {15, 1497, 1555, 173, 108, 0, 0},
    {15, 382, 1652, 166, 108, 0, 0},
    {15, 212, 1652, 168, 108, 0, 0},
    {15, 0, 1881, 168, 106, 0, 0},
    {15, 1977, 643, 67, 87, 0, 0},
    {11, 1292, 983, 67, 89, 0, 0},
    {11, 1292, 1074, 67, 89, 0, 0},
    {11, 349, 1318, 40, 51, 0, 0},
    {10, 1320, 1384, 37, 52, 0, 0},
    {1, 2007, 1385, 39, 49, 0, 0},
    {0, 1435, 1936, 240, 110, 0, 0},
    {13, 1146, 1930, 245, 111, 0, 0},
    {0, 1677, 1936, 240, 110, 0, 0},
    {15, 1734, 643, 241, 112, 0, 0},
    {7, 1090, 1592, 241, 121, 0, 0},
    {0, 942, 1936, 246, 110, 0, 0},
    {15, 1734, 530, 245, 111, 0, 0},
    {0, 1190, 1936, 243, 109, 0, 0},
    {5, 721, 1936, 242, 109, 0, 0},
    {15, 1483, 704, 242, 108, 0, 0},
    {15, 488, 895, 235, 108, 0, 0},
    {15, 365, 1878, 195, 90, 0, 0},
    {0, 493, 1956, 198, 90, 0, 0},
    {15, 0, 1695, 199, 91, 0, 0},
    {0, 292, 1956, 199, 90, 0, 0},
    {15, 790, 1626, 202, 91, 0, 0},
    {0, 693, 1956, 198, 90, 0, 0},
    {15, 0, 1788, 198, 91, 0, 0},
    {15, 1047, 1475, 205, 92, 0, 0},
    {13, 891, 1944, 211, 91, 0, 0},
    {15, 790, 1533, 205, 91, 0, 0},
    {15, 620, 1428, 206, 93, 0, 0},
    {0, 1834, 666, 208, 103, 0, 0},
    {15, 345, 1559, 210, 91, 0, 0},
    {15, 0, 1602, 210, 91, 0, 0},
    {8, 300, 1957, 210, 89, 0, 0},
    {15, 1289, 1468, 206, 92, 0, 0},
    {13, 907, 943, 207, 88, 0, 0},
    {15, 200, 1788, 200, 88, 0, 0},
    {15, 1210, 935, 231, 108, 0, 0},
    {15, 733, 887, 233, 109, 0, 0},
    {7, 1428, 1929, 234, 109, 0, 0},
    {15, 1696, 868, 234, 108, 0, 0},
    {15, 1226, 711, 237, 109, 0, 0},
    {15, 1727, 757, 234, 109, 0, 0},
    {15, 1457, 927, 234, 108, 0, 0},
    {16, 569, 0, 160, 93, 0, 0},
    {16, 1055, 0, 159, 92, 0, 0},
    {16, 162, 85, 160, 92, 0, 0},
    {15, 1465, 814, 229, 111, 0, 0},
    {14, 1247, 1530, 226, 112, 0, 0},
    {11, 1818, 847, 227, 111, 0, 0},
    {16, 378, 83, 160, 93, 0, 0},
    {16, 1216, 0, 159, 92, 0, 0},
    {16, 731, 0, 160, 92, 0, 0},
    {5, 1291, 1124, 100, 71, 0, 0},
    {11, 1028, 1973, 98, 73, 0, 0},
    {6, 1267, 1966, 98, 78, 0, 0},
    {15, 1226, 822, 229, 111, 0, 0},
    {14, 1002, 1873, 226, 112, 0, 0},
    {11, 1818, 960, 227, 111, 0, 0},
    {16, 0, 85, 160, 93, 0, 0},
    {16, 1377, 0, 159, 92, 0, 0},
    {16, 893, 0, 160, 92, 0, 0},
    {2, 445, 637, 79, 48, 0, 0},
    {15, 1102, 1319, 79, 47, 0, 0},
    {4, 1260, 1056, 78, 47, 0, 0},
    {11, 1128, 1973, 87, 72, 0, 0},
    {6, 501, 1972, 84, 74, 0, 0},
    {16, 476, 359, 89, 77, 0, 0},
    {15, 979, 882, 229, 111, 0, 0},
    {11, 1818, 733, 226, 112, 0, 0},
    {11, 1818, 1073, 227, 111, 0, 0},
    {7, 1923, 1826, 123, 118, 0, 0},
    {15, 1913, 1773, 119, 117, 0, 0},
    {16, 360, 345, 114, 112, 0, 0},
    {16, 0, 290, 124, 106, 0, 0},
    {16, 1939, 570, 107, 109, 0, 0},
    {12, 1390, 704, 117, 118, 0, 0},
    {16, 1891, 115, 121, 111, 0, 0},
    {1, 539, 1713, 132, 127, 0, 0},
    {8, 764, 1562, 125, 116, 0, 0},
    {12, 1390, 824, 120, 115, 0, 0},
    {16, 1319, 94, 113, 111, 0, 0},
    {16, 0, 180, 122, 108, 0, 0},
    {16, 1714, 615, 106, 107, 0, 0},
    {16, 1881, 228, 115, 116, 0, 0},
    {16, 162, 179, 121, 109, 0, 0},
    {11, 1908, 0, 133, 122, 0, 0},
    {16, 0, 517, 110, 118, 0, 0},
    {16, 1775, 0, 114, 120, 0, 0},
    {16, 1655, 0, 118, 116, 0, 0},
    {16, 126, 290, 115, 114, 0, 0},
    {16, 1266, 445, 111, 108, 0, 0},
    {16, 1313, 232, 120, 103, 0, 0},
    {16, 649, 215, 121, 108, 0, 0},
    {16, 1838, 460, 109, 108, 0, 0},
    {9, 1943, 417, 102, 109, 0, 0},
    {16, 232, 409, 109, 117, 0, 0},
    {3, 614, 1913, 104, 118, 0, 0},
    {16, 1637, 353, 111, 110, 0, 0},
    {16, 1180, 315, 115, 106, 0, 0},
    {10, 735, 276, 117, 125, 0, 0},
    {15, 1936, 1515, 108, 129, 0, 0},
    {16, 1772, 122, 107, 125, 0, 0},
    {16, 1763, 249, 108, 114, 0, 0},
    {16, 731, 94, 112, 119, 0, 0},
    {16, 324, 178, 116, 114, 0, 0},
    {16, 1198, 202, 113, 111, 0, 0},
    {16, 1379, 490, 111, 108, 0, 0},
    {16, 956, 94, 122, 106, 0, 0},
    {16, 772, 216, 121, 106, 0, 0},
    {16, 1605, 615, 107, 107, 0, 0},
    {16, 1822, 676, 104, 109, 0, 0},
    {16, 1652, 238, 109, 113, 0, 0},
    {16, 1414, 371, 104, 117, 0, 0},
    {16, 1155, 423, 109, 110, 0, 0},
    {16, 1297, 337, 115, 106, 0, 0},
    {16, 1538, 0, 115, 120, 0, 0},
    {16, 540, 95, 107, 124, 0, 0},
    {16, 845, 94, 109, 120, 0, 0},
    {16, 1527, 332, 108, 114, 0, 0},
    {16, 0, 398, 112, 117, 0, 0},
    {16, 114, 406, 116, 112, 0, 0},
    {16, 1065, 207, 113, 111, 0, 0},
    {16, 1492, 588, 111, 106, 0, 0},
    {16, 1528, 122, 120, 104, 0, 0},
    {16, 1198, 94, 119, 106, 0, 0},
    {16, 1928, 681, 107, 105, 0, 0},
    {16, 772, 324, 102, 107, 0, 0},
    {16, 1873, 346, 107, 112, 0, 0},
    {16, 1609, 465, 102, 116, 0, 0},
    {16, 1713, 505, 109, 108, 0, 0},
    {16, 1824, 570, 113, 104, 0, 0},
    {16, 1655, 118, 115, 118, 0, 0},
    {16, 442, 221, 107, 122, 0, 0},
    {16, 956, 202, 107, 120, 0, 0},
    {16, 1044, 459, 83, 81, 0, 0},
    {15, 1908, 1103, 87, 83, 0, 0},
    {5, 1896, 451, 89, 90, 0, 0},
    {15, 872, 1213, 84, 85, 0, 0},
    {16, 1129, 535, 81, 83, 0, 0},
    {6, 1963, 993, 82, 82, 0, 0},
    {16, 1212, 555, 83, 81, 0, 0},
    {9, 1259, 443, 87, 87, 0, 0},
    {8, 1953, 385, 89, 90, 0, 0},
    {16, 1949, 460, 84, 84, 0, 0},
    {16, 1297, 600, 81, 83, 0, 0},
    {6, 1963, 1077, 82, 82, 0, 0},
    {12, 1921, 381, 125, 121, 0, 0},
    {15, 1926, 978, 120, 123, 0, 0},
    {11, 1908, 124, 131, 123, 0, 0},
    {15, 792, 1719, 131, 118, 0, 0},
    {1, 539, 1580, 130, 131, 0, 0},
    {12, 1921, 504, 125, 119, 0, 0},
    {11, 1908, 249, 129, 123, 0, 0},
    {8, 764, 1435, 128, 125, 0, 0},
    {0, 1919, 1894, 125, 118, 0, 0},
    {16, 1891, 0, 119, 113, 0, 0},
    {16, 1080, 94, 116, 111, 0, 0},
    {16, 243, 294, 115, 113, 0, 0},
    {16, 112, 520, 115, 110, 0, 0},
    {15, 1932, 868, 113, 108, 0, 0},
    {16, 1528, 228, 122, 102, 0, 0},
    {15, 1913, 1657, 124, 114, 0, 0},
    {12, 1136, 339, 38, 37, 0, 0},
    {1, 2007, 1436, 39, 40, 0, 0},
    {14, 1435, 1199, 38, 43, 0, 0},
    {7, 2011, 1946, 35, 39, 0, 0},
    {11, 349, 1466, 40, 34, 0, 0},
    {14, 1435, 1283, 38, 39, 0, 0},
    {10, 1320, 1520, 37, 38, 0, 0},
    {7, 245, 2005, 38, 41, 0, 0},
    {9, 845, 2002, 38, 44, 0, 0},
    {7, 285, 2005, 34, 41, 0, 0},
    {1, 2007, 1517, 38, 35, 0, 0},
    {9, 921, 2006, 37, 40, 0, 0},
    {10, 1320, 1438, 37, 39, 0, 0},
    {7, 203, 2005, 40, 41, 0, 0},
    {9, 803, 2002, 40, 44, 0, 0},
    {7, 321, 2005, 34, 41, 0, 0},
    {1, 2007, 1554, 38, 35, 0, 0},
    {9, 960, 2006, 37, 40, 0, 0},
    {0, 2021, 456, 25, 47, 0, 0},
    {5, 2013, 965, 33, 50, 0, 0},
    {1, 2007, 1333, 39, 50, 0, 0},
    {12, 739, 342, 28, 49, 0, 0},
    {9, 969, 949, 31, 44, 0, 0},
    {15, 1492, 1841, 27, 47, 0, 0},
    {0, 1796, 1370, 24, 49, 0, 0},
    {16, 2014, 0, 32, 51, 0, 0},
    {1, 2007, 1280, 39, 51, 0, 0},
    {12, 309, 1373, 27, 50, 0, 0},
    {11, 780, 1687, 30, 46, 0, 0},
    {14, 2020, 383, 26, 48, 0, 0},
    {0, 1796, 1421, 24, 48, 0, 0},
    {16, 2014, 53, 32, 51, 0, 0},
    {14, 1435, 1146, 38, 51, 0, 0},
    {12, 739, 393, 27, 50, 0, 0},
    {11, 780, 1735, 30, 45, 0, 0},
    {12, 1921, 323, 26, 49, 0, 0},
    {9, 885, 2002, 34, 44, 0, 0},
    {9, 760, 2002, 41, 44, 0, 0},
    {3, 1995, 1383, 51, 42, 0, 0},
    {10, 1320, 1479, 37, 39, 0, 0},
    {14, 121, 2010, 43, 36, 0, 0},
    {15, 1375, 1408, 42, 37, 0, 0},
    {5, 2013, 1017, 33, 45, 0, 0},
    {11, 349, 1419, 40, 45, 0, 0},
    {13, 563, 1793, 50, 43, 0, 0},
    {4, 2010, 588, 36, 41, 0, 0},
    {14, 1435, 1244, 42, 37, 0, 0},
    {14, 1427, 1644, 41, 38, 0, 0},
    {5, 2013, 1064, 33, 45, 0, 0},
    {11, 349, 1371, 40, 46, 0, 0},
    {13, 563, 1838, 50, 43, 0, 0},
    {4, 2010, 631, 36, 40, 0, 0},
    {12, 1985, 625, 43, 37, 0, 0},
    {15, 1375, 1368, 41, 38, 0, 0},
    {14, 2017, 759, 29, 48, 0, 0},
    {11, 780, 1782, 30, 45, 0, 0},
    {0, 893, 1956, 47, 44, 0, 0},
    {14, 2020, 433, 26, 38, 0, 0},
    {7, 2011, 1987, 35, 36, 0, 0},
    {11, 391, 877, 33, 45, 0, 0},
    {13, 729, 1997, 26, 49, 0, 0},
    {14, 2017, 809, 29, 46, 0, 0},
    {11, 2000, 1612, 46, 45, 0, 0},
    {0, 1796, 1471, 24, 40, 0, 0},
    {0, 903, 1611, 34, 37, 0, 0},
    {9, 969, 901, 31, 46, 0, 0},
    {13, 757, 1997, 26, 49, 0, 0},
    {14, 2017, 857, 29, 46, 0, 0},
    {11, 2000, 1659, 46, 45, 0, 0},
    {0, 1796, 1513, 24, 39, 0, 0},
    {10, 823, 403, 34, 37, 0, 0},
    {9, 969, 852, 31, 47, 0, 0},
    {8, 1270, 321, 124, 145, 0, 0},
    {5, 1393, 1124, 96, 70, 0, 0},
    {11, 838, 471, 99, 302, 0, 0},
    {11, 912, 1973, 114, 72, 0, 0},
    {5, 1165, 1124, 124, 69, 0, 0},
    {11, 780, 1973, 130, 73, 0, 0},
    {12, 1390, 941, 138, 64, 0, 0},
    {15, 1145, 1976, 140, 70, 0, 0},
    {15, 1287, 1976, 142, 68, 0, 0},
    {8, 514, 744, 134, 61, 0, 0},
    {7, 0, 2005, 201, 41, 0, 0},
    {4, 959, 1717, 237, 52, 0, 0},
    {6, 228, 1979, 271, 66, 0, 0},
    {6, 981, 1971, 284, 75, 0, 0},
    {0, 0, 1956, 290, 81, 0, 0},
    {8, 0, 1957, 298, 86, 0, 0},
    {3, 1118, 1896, 260, 145, 0, 0},
    {5, 586, 1197, 334, 85, 0, 0},
    {5, 0, 1938, 369, 105, 0, 0},
    {10, 0, 1236, 375, 130, 0, 0},
    {3, 721, 1896, 395, 145, 0, 0},
    {10, 797, 1861, 398, 159, 0, 0},
    {2, 0, 1876, 405, 167, 0, 0},
    {8, 879, 321, 389, 172, 0, 0},
    {10, 0, 1861, 393, 178, 0, 0},
    {3, 1386, 1863, 392, 181, 0, 0},
    {2, 1422, 1866, 397, 179, 0, 0},
    {1, 1621, 1111, 401, 167, 0, 0},
    {10, 395, 1861, 400, 167, 0, 0},
    {9, 489, 1376, 398, 160, 0, 0},
    {5, 371, 1938, 348, 103, 0, 0},
    {0, 838, 827, 70, 67, 0, 0},
    {16, 343, 459, 79, 77, 0, 0},
    {16, 649, 405, 80, 79, 0, 0},
    {15, 1963, 757, 82, 82, 0, 0},
    {9, 1348, 443, 86, 84, 0, 0},
    {15, 1289, 1368, 84, 83, 0, 0},
    {16, 567, 405, 80, 83, 0, 0},
    {7, 412, 545, 74, 77, 0, 0},
    {4, 724, 542, 73, 69, 0, 0},
    {3, 670, 630, 61, 60, 0, 0},
    {14, 1965, 1642, 55, 53, 0, 0},
    {3, 1995, 1227, 51, 50, 0, 0},
    {13, 1419, 532, 43, 45, 0, 0},
    {1, 2007, 1478, 39, 37, 0, 0},
    {12, 739, 445, 28, 29, 0, 0},
    {15, 557, 1559, 55, 78, 0, 0},
    {15, 86, 1989, 73, 57, 0, 0},
    {8, 1100, 1992, 84, 53, 0, 0},
    {5, 1165, 717, 64, 77, 0, 0},
    {15, 1994, 0, 52, 72, 0, 0},
    {2, 1490, 642, 75, 44, 0, 0},
    {0, 838, 954, 68, 56, 0, 0},
    {13, 1990, 140, 55, 79, 0, 0},
    {11, 1293, 1970, 55, 76, 0, 0},
    {4, 1260, 999, 76, 55, 0, 0},
    {15, 0, 1989, 84, 55, 0, 0},
    {5, 1165, 796, 64, 77, 0, 0},
    {15, 1994, 74, 52, 72, 0, 0},
    {9, 889, 1424, 77, 45, 0, 0},
    {0, 838, 1012, 68, 56, 0, 0},
    {2, 1365, 1918, 55, 80, 0, 0},
    {13, 1990, 463, 55, 77, 0, 0},
    {6, 1813, 488, 73, 57, 0, 0},
    {8, 1186, 1992, 84, 53, 0, 0},
    {5, 1165, 875, 64, 77, 0, 0},
    {13, 1993, 1924, 53, 72, 0, 0},
    {15, 1254, 1756, 77, 46, 0, 0},
    {0, 838, 896, 70, 56, 0, 0},
    {13, 1990, 221, 55, 79, 0, 0},
    {13, 1990, 383, 55, 78, 0, 0},
    {6, 1888, 488, 73, 57, 0, 0},
    {12, 628, 1992, 86, 53, 0, 0},
    {5, 1165, 954, 64, 77, 0, 0},
    {6, 587, 1972, 53, 74, 0, 0},
    {9, 889, 1376, 78, 46, 0, 0},
    {0, 838, 1070, 68, 56, 0, 0},
    {13, 1990, 302, 55, 79, 0, 0},
    {5, 1165, 1092, 53, 30, 0, 0},
    {7, 1503, 1048, 54, 34, 0, 0},
    {3, 1995, 1427, 51, 42, 0, 0},
    {2, 601, 637, 55, 49, 0, 0},
    {13, 563, 1997, 54, 49, 0, 0},
    {9, 592, 2006, 54, 38, 0, 0},
    {2, 1955, 1198, 52, 27, 0, 0},
    {7, 1615, 1048, 52, 27, 0, 0},
    {6, 566, 1149, 53, 30, 0, 0},
    {7, 1559, 1048, 54, 34, 0, 0},
    {9, 1112, 489, 52, 42, 0, 0},
    {13, 1993, 1998, 53, 48, 0, 0},
    {13, 675, 1997, 52, 49, 0, 0},
    {9, 648, 2006, 54, 38, 0, 0},
    {11, 1292, 1165, 52, 27, 0, 0},
    {10, 1429, 915, 50, 25, 0, 0},
    {6, 621, 1149, 53, 30, 0, 0},
    {13, 1990, 542, 54, 34, 0, 0},
    {9, 1002, 489, 53, 42, 0, 0},
    {2, 658, 637, 55, 49, 0, 0},
    {8, 1383, 1992, 54, 50, 0, 0},
    {9, 704, 2006, 54, 38, 0, 0},
    {13, 563, 1883, 50, 27, 0, 0},
    {15, 1994, 202, 52, 27, 0, 0},
    {6, 676, 1149, 53, 30, 0, 0},
    {14, 65, 2010, 54, 34, 0, 0},
    {9, 1057, 489, 53, 42, 0, 0},
    {2, 715, 637, 55, 49, 0, 0},
    {13, 619, 1997, 54, 49, 0, 0},
    {9, 536, 2006, 54, 40, 0, 0},
    {2, 1996, 2017, 50, 28, 0, 0},
    {10, 1375, 915, 52, 25, 0, 0},
    {0, 1822, 1894, 86, 38, 0, 0},
    {3, 670, 943, 61, 38, 0, 0},
    {6, 486, 1924, 60, 46, 0, 0},
    {3, 670, 747, 61, 50, 0, 0},
    {6, 1963, 488, 62, 57, 0, 0},
    {12, 1921, 625, 62, 37, 0, 0},
    {0, 1834, 771, 60, 22, 0, 0},
    {7, 1664, 2020, 60, 26, 0, 0},
    {14, 1247, 1644, 88, 38, 0, 0},
    {3, 670, 983, 60, 38, 0, 0},
    {3, 670, 847, 60, 46, 0, 0},
    {3, 670, 692, 61, 53, 0, 0},
    {11, 428, 411, 62, 57, 0, 0},
    {3, 670, 1063, 61, 37, 0, 0},
    {0, 1896, 771, 58, 22, 0, 0},
    {7, 1726, 2020, 60, 26, 0, 0},
    {14, 1337, 1644, 88, 38, 0, 0},
    {5, 1987, 505, 58, 38, 0, 0},
    {3, 670, 895, 60, 46, 0, 0},
    {5, 1987, 451, 59, 52, 0, 0},
    {5, 1165, 1033, 62, 57, 0, 0},
    {0, 838, 1611, 63, 37, 0, 0},
    {9, 1985, 528, 61, 24, 0, 0},
    {7, 1788, 2020, 60, 26, 0, 0},
    {2, 650, 1876, 86, 38, 0, 0},
    {3, 670, 1023, 60, 38, 0, 0},
    {3, 670, 799, 61, 46, 0, 0},
    {6, 1130, 601, 59, 52, 0, 0},
    {14, 1982, 1140, 63, 56, 0, 0},
    {14, 0, 2010, 63, 36, 0, 0},
    {4, 1499, 588, 60, 23, 0, 0},
    {7, 1850, 2020, 60, 26, 0, 0},
    {11, 2000, 1562, 46, 48, 0, 0},
    {12, 670, 1278, 48, 47, 0, 0},
    {15, 1994, 148, 52, 52, 0, 0},
    {11, 1350, 1987, 54, 55, 0, 0},
    {11, 1462, 1987, 53, 55, 0, 0},
    {12, 670, 1128, 48, 48, 0, 0},
    {2, 1567, 642, 49, 44, 0, 0},
    {3, 670, 1245, 49, 42, 0, 0},
    {12, 670, 1178, 48, 48, 0, 0},
    {12, 670, 1077, 48, 49, 0, 0},
    {3, 1995, 1279, 51, 50, 0, 0},
    {8, 1272, 1992, 54, 53, 0, 0},
    {11, 1517, 1987, 53, 55, 0, 0},
    {2, 1996, 1917, 50, 48, 0, 0},
    {2, 1618, 642, 48, 44, 0, 0},
    {2, 1365, 2000, 49, 46, 0, 0},
    {3, 1995, 1331, 51, 50, 0, 0},
    {13, 1419, 475, 55, 55, 0, 0},
    {11, 1572, 1987, 53, 55, 0, 0},
    {2, 1996, 1967, 50, 48, 0, 0},
    {3, 670, 1198, 49, 45, 0, 0},
    {3, 670, 1102, 49, 46, 0, 0},
    {12, 670, 1228, 48, 48, 0, 0},
    {2, 1996, 1866, 50, 49, 0, 0},
    {8, 1328, 1992, 53, 51, 0, 0},
    {11, 1406, 1987, 54, 55, 0, 0},
    {6, 1130, 655, 55, 55, 0, 0},
    {13, 563, 1743, 50, 48, 0, 0},
    {0, 893, 2002, 47, 44, 0, 0},
    {3, 670, 1150, 49, 46, 0, 0},
    {14, 1965, 1468, 81, 85, 0, 0},
    {4, 1260, 751, 78, 81, 0, 0},
    {5, 1667, 1124, 74, 71, 0, 0},
    {12, 224, 1373, 83, 63, 0, 0},
    {5, 1579, 1124, 86, 70, 0, 0},
    {16, 476, 438, 86, 77, 0, 0},
    {7, 980, 1084, 86, 81, 0, 0},
    {16, 964, 324, 82, 82, 0, 0},
    {16, 649, 95, 80, 85, 0, 0},
    {4, 1260, 917, 77, 80, 0, 0},
    {7, 412, 624, 74, 72, 0, 0},
    {8, 650, 744, 83, 62, 0, 0},
    {5, 1491, 1124, 86, 71, 0, 0},
    {16, 647, 325, 88, 78, 0, 0},
    {10, 735, 403, 86, 81, 0, 0},
    {16, 876, 405, 82, 82, 0, 0},
    {6, 1963, 907, 81, 84, 0, 0},
    {15, 644, 1113, 77, 81, 0, 0},
    {7, 412, 698, 74, 72, 0, 0},
    {15, 0, 1536, 83, 64, 0, 0},
    {15, 1431, 1975, 84, 69, 0, 0},
    {16, 1380, 600, 86, 78, 0, 0},
    {7, 1923, 1946, 86, 81, 0, 0},
    {16, 1468, 696, 82, 81, 0, 0},
    {14, 1965, 1555, 81, 85, 0, 0},
    {4, 1260, 834, 78, 81, 0, 0},
    {11, 1217, 1973, 74, 72, 0, 0},
    {15, 170, 1975, 81, 64, 0, 0},
    {11, 838, 775, 86, 69, 0, 0},
    {16, 1380, 680, 86, 78, 0, 0},
    {16, 876, 324, 86, 79, 0, 0},
    {16, 960, 408, 82, 82, 0, 0},
    {15, 1497, 1468, 148, 51, 0, 0},
    {8, 811, 1992, 144, 51, 0, 0},
    {8, 957, 1992, 141, 50, 0, 0},
    {4, 1198, 1717, 139, 51, 0, 0},
    {8, 512, 1992, 147, 53, 0, 0},
    {1, 539, 1842, 137, 50, 0, 0},
    {2, 0, 637, 141, 49, 0, 0},
    {8, 661, 1992, 148, 51, 0, 0},
    {2, 143, 637, 140, 48, 0, 0},
    {5, 1165, 579, 64, 136, 0, 0},
    {11, 1292, 846, 67, 135, 0, 0},
    {10, 377, 1236, 71, 138, 0, 0},
    {4, 1260, 613, 78, 136, 0, 0},
    {16, 1750, 365, 86, 138, 0, 0},
    {16, 1065, 320, 88, 137, 0, 0},
    {16, 1435, 232, 90, 137, 0, 0},
    {16, 1434, 94, 92, 136, 0, 0},
    {9, 1943, 0, 98, 137, 0, 0},
    {16, 551, 221, 94, 136, 0, 0},
    {9, 1943, 139, 92, 136, 0, 0},
    {9, 1943, 277, 89, 138, 0, 0},
    {16, 1520, 448, 87, 138, 0, 0},
    {14, 1965, 1329, 79, 137, 0, 0},
    {13, 1973, 0, 72, 138, 0, 0},
    {6, 486, 1786, 68, 136, 0, 0},
    {5, 1896, 0, 143, 151, 0, 0},
    {2, 1821, 1866, 173, 178, 0, 0},
    {13, 1444, 579, 215, 206, 0, 0},
    {6, 1805, 1442, 240, 230, 0, 0},
    {13, 615, 1374, 273, 311, 0, 0},
    {10, 0, 755, 455, 479, 0, 0},
    {9, 1580, 1499, 463, 505, 0, 0},
    {9, 489, 852, 478, 522, 0, 0},
    {9, 0, 522, 483, 542, 0, 0},
    {8, 0, 563, 512, 555, 0, 0},
    {8, 0, 0, 509, 561, 0, 0},
    {7, 980, 512, 521, 570, 0, 0},
    {7, 0, 1424, 534, 579, 0, 0},
    {3, 1496, 0, 550, 592, 0, 0},
    {6, 0, 1181, 554, 603, 0, 0},
    {6, 0, 572, 564, 607, 0, 0},
    {5, 586, 579, 577, 616, 0, 0},
    {3, 1447, 603, 579, 622, 0, 0},
    {5, 0, 647, 584, 637, 0, 0},
    {5, 0, 0, 583, 645, 0, 0},
    {5, 569, 1286, 566, 648, 0, 0},
    {5, 0, 1286, 567, 650, 0, 0},
    {7, 0, 778, 487, 644, 0, 0},
    {7, 489, 545, 489, 620, 0, 0},
    {15, 1793, 1515, 141, 140, 0, 0},
    {0, 1796, 1093, 246, 275, 0, 0},
    {12, 716, 1758, 306, 287, 0, 0},
    {12, 1542, 323, 377, 339, 0, 0},
    {11, 812, 1607, 407, 364, 0, 0},
    {11, 391, 924, 432, 380, 0, 0},
    {11, 1362, 402, 443, 399, 0, 0},
    {10, 1530, 490, 483, 450, 0, 0},
    {10, 0, 276, 475, 477, 0, 0},
    {10, 1332, 0, 465, 488, 0, 0},
    {7, 1566, 0, 463, 499, 0, 0},
    {9, 1505, 533, 478, 519, 0, 0},
    {9, 0, 1066, 487, 530, 0, 0},
    {9, 1438, 0, 503, 531, 0, 0},
    {13, 1478, 194, 186, 183, 0, 0},
    {11, 0, 1607, 368, 437, 0, 0},
    {1, 1621, 617, 422, 492, 0, 0},
    {9, 522, 295, 478, 555, 0, 0},
    {4, 1499, 0, 540, 586, 0, 0},
    {6, 617, 0, 572, 599, 0, 0},
    {3, 1386, 1237, 607, 624, 0, 0},
    {2, 1422, 1227, 619, 637, 0, 0},
    {3, 721, 1237, 663, 657, 0, 0},
    {3, 0, 630, 668, 670, 0, 0},
    {2, 741, 1235, 679, 681, 0, 0},
    {2, 790, 0, 698, 686, 0, 0},
    {5, 1231, 546, 612, 576, 0, 0},
    {6, 0, 0, 615, 570, 0, 0},
    {10, 859, 0, 471, 484, 0, 0},
    {9, 969, 1040, 483, 500, 0, 0},
    {9, 1002, 533, 501, 505, 0, 0},
    {9, 0, 0, 520, 520, 0, 0},
    {8, 0, 1435, 522, 520, 0, 0},
    {7, 1503, 512, 535, 534, 0, 0},
    {7, 536, 1167, 552, 546, 0, 0},
    {7, 412, 0, 560, 543, 0, 0},
    {6, 566, 601, 562, 546, 0, 0},
    {5, 1896, 153, 143, 151, 0, 0},
    {12, 1870, 664, 171, 175, 0, 0},
    {5, 1845, 754, 186, 209, 0, 0},
    {10, 1579, 1801, 207, 241, 0, 0},
    {12, 0, 1189, 222, 249, 0, 0},
    {6, 1805, 1174, 240, 266, 0, 0},
    {1, 1742, 332, 295, 277, 0, 0},
    {8, 1771, 808, 264, 291, 0, 0},
    {13, 898, 1034, 264, 302, 0, 0},
    {13, 636, 0, 279, 326, 0, 0},
    {13, 621, 688, 284, 344, 0, 0},
    {13, 322, 688, 297, 331, 0, 0},
    {13, 308, 1399, 305, 342, 0, 0},
    {13, 0, 1045, 309, 352, 0, 0},
    {13, 0, 346, 311, 353, 0, 0},
    {12, 1725, 1393, 319, 350, 0, 0},
    {12, 1421, 1400, 299, 340, 0, 0},
    {15, 1649, 1409, 142, 144, 0, 0},
    {1, 678, 773, 162, 181, 0, 0},
    {0, 1834, 456, 185, 208, 0, 0},
    {0, 1834, 0, 208, 229, 0, 0},
    {0, 1822, 1640, 224, 252, 0, 0},
    {8, 524, 1435, 238, 259, 0, 0},
    {13, 1146, 1657, 257, 271, 0, 0},
    {13, 1194, 0, 266, 279, 0, 0},
    {13, 0, 1744, 282, 293, 0, 0},
    {5, 1743, 1463, 299, 306, 0, 0},
    {13, 635, 345, 306, 317, 0, 0},
    {13, 311, 1045, 317, 327, 0, 0},
    {13, 313, 346, 320, 340, 0, 0},
    {6, 1717, 548, 328, 357, 0, 0},
    {11, 1713, 1194, 331, 366, 0, 0},
    {12, 0, 804, 336, 383, 0, 0},
    {2, 1697, 642, 344, 396, 0, 0},
    {11, 1633, 1584, 365, 401, 0, 0},
    {12, 0, 0, 357, 409, 0, 0},
    {12, 0, 411, 368, 391, 0, 0},
    {5, 1896, 306, 147, 143, 0, 0},
    {1, 678, 956, 164, 160, 0, 0},
    {10, 1852, 1604, 170, 191, 0, 0},
    {5, 1845, 546, 193, 206, 0, 0},
    {0, 1834, 231, 203, 223, 0, 0},
    {8, 1821, 1359, 216, 246, 0, 0},
    {8, 1821, 1101, 225, 256, 0, 0},
    {8, 1796, 500, 242, 273, 0, 0},
    {13, 891, 1657, 253, 285, 0, 0},
    {13, 890, 1355, 268, 300, 0, 0},
    {13, 615, 1687, 274, 308, 0, 0},
    {12, 1096, 1068, 291, 316, 0, 0},
    {1, 1742, 0, 299, 330, 0, 0},
    {13, 0, 1399, 306, 343, 0, 0},
    {12, 1725, 1037, 321, 354, 0, 0},
    {12, 338, 1077, 330, 363, 0, 0},
    {12, 1530, 664, 338, 371, 0, 0},
    {12, 370, 701, 348, 374, 0, 0},
    {12, 1177, 0, 363, 376, 0, 0},
    {10, 1320, 1801, 257, 243, 0, 0},
    {12, 0, 1756, 340, 287, 0, 0},
    {8, 1440, 1696, 420, 346, 0, 0},
    {11, 838, 846, 452, 387, 0, 0},
    {10, 1375, 942, 494, 434, 0, 0},
    {9, 536, 1542, 526, 448, 0, 0},
    {7, 974, 0, 590, 510, 0, 0},
    {6, 1191, 0, 620, 546, 0, 0},
    {5, 585, 0, 644, 577, 0, 0},
    {4, 1340, 613, 668, 600, 0, 0},
    {4, 801, 0, 696, 611, 0, 0},
    {14, 1247, 1328, 214, 200, 0, 0},
    {12, 342, 1802, 284, 240, 0, 0},
    {11, 0, 1318, 347, 287, 0, 0},
    {12, 720, 1068, 374, 321, 0, 0},
    {11, 1221, 1607, 410, 361, 0, 0},
    {11, 825, 1235, 439, 370, 0, 0},
    {10, 1359, 1378, 491, 421, 0, 0},
    {9, 1064, 1542, 514, 458, 0, 0},
    {4, 724, 613, 534, 481, 0, 0},
    {8, 1397, 0, 554, 498, 0, 0},
    {7, 1090, 1084, 577, 506, 0, 0},
    {2, 1955, 1040, 90, 156, 0, 0},
    {0, 1822, 1370, 219, 268, 0, 0},
    {13, 0, 0, 320, 344, 0, 0},
    {12, 370, 342, 367, 357, 0, 0},
    {11, 391, 1306, 419, 379, 0, 0},
    {11, 1362, 803, 454, 389, 0, 0},
    {11, 1434, 0, 472, 400, 0, 0},
    {11, 0, 0, 502, 409, 0, 0},
    {10, 1012, 490, 516, 423, 0, 0},
    {9, 1454, 1054, 531, 443, 0, 0},
    {9, 0, 1598, 534, 445, 0, 0},
    {1, 0, 1580, 537, 451, 0, 0},
    {10, 477, 486, 533, 420, 0, 0},
    {11, 939, 0, 493, 396, 0, 0},
    {6, 0, 1786, 226, 258, 0, 0},
    {15, 1910, 1911, 112, 134, 0, 0},
    {10, 1852, 1378, 186, 224, 0, 0},
    {13, 630, 1034, 266, 319, 0, 0},
    {11, 1292, 1194, 419, 388, 0, 0},
    {8, 514, 321, 363, 421, 0, 0},
    {11, 0, 877, 389, 439, 0, 0},
    {11, 428, 471, 408, 451, 0, 0},
    {11, 0, 411, 426, 464, 0, 0},
    {10, 881, 1384, 437, 471, 0, 0},
    {10, 441, 1384, 438, 475, 0, 0},
    {10, 0, 1378, 439, 476, 0, 0},
    {11, 504, 0, 433, 469, 0, 0},
    {11, 939, 398, 421, 446, 0, 0},
    {12, 769, 339, 365, 363, 0, 0},
    {7, 1333, 1592, 67, 121, 0, 0},
    {10, 1871, 942, 167, 208, 0, 0},
    {6, 1717, 907, 244, 265, 0, 0},
    {13, 943, 325, 278, 275, 0, 0},
    {8, 1448, 808, 321, 291, 0, 0},
    {12, 1409, 1745, 346, 298, 0, 0},
    {12, 1044, 1706, 363, 307, 0, 0},
    {12, 0, 1442, 381, 312, 0, 0},
    {12, 1136, 378, 392, 324, 0, 0},
    {12, 769, 0, 406, 337, 0, 0},
    {12, 359, 0, 408, 340, 0, 0},
    {11, 370, 1687, 408, 345, 0, 0},
    {12, 1542, 0, 405, 321, 0, 0},
    {12, 1044, 1400, 375, 304, 0, 0},
    {10, 1871, 1152, 171, 201, 0, 0},
    {15, 1793, 1409, 85, 104, 0, 0},
    {15, 1900, 1194, 141, 170, 0, 0},
    {10, 1788, 1801, 205, 243, 0, 0},
    {13, 284, 1744, 277, 297, 0, 0},
    {13, 917, 0, 275, 323, 0, 0},
    {5, 1743, 1124, 296, 337, 0, 0},
    {13, 322, 0, 312, 343, 0, 0},
    {12, 716, 1400, 326, 356, 0, 0},
    {12, 1390, 1037, 333, 361, 0, 0},
    {12, 720, 704, 333, 362, 0, 0},
    {12, 1055, 704, 333, 362, 0, 0},
    {12, 383, 1442, 331, 358, 0, 0},
    {13, 0, 701, 320, 342, 0, 0},
    {13, 907, 664, 280, 277, 0, 0},
};
const ForestSprite TREE_EN_SPRITES[990] = {
    {8, 524, 1696, 914, 294, -452.5116, 166.5103}, // lv1-2_woodpecker_attack_warning_0001
    {9, 522, 0, 914, 293, -450.4678, 164.4819}, // lv1-2_woodpecker_attack_warning_0002
    {8, 514, 808, 932, 292, -443.4963, 163.5096}, // lv1-2_woodpecker_attack_warning_0003
    {0, 0, 1650, 940, 304, -459.4843, 159.5042}, // lv1-2_woodpecker_peck_0004
    {10, 0, 0, 857, 274, -396.4943, 140.5264}, // lv1-2_woodpecker_peck_0001
    {8, 894, 1400, 925, 294, -457.4992, 149.4844}, // lv1-2_woodpecker_peck_0002
    {4, 0, 1720, 957, 325, -485.4759, 169.5098}, // lv1-2_woodpecker_peck_0003
    {8, 0, 1120, 892, 313, -419.4722, 176.5024}, // lv1-2_woodpecker_up_0001
    {8, 511, 0, 884, 319, -415.4953, 179.5035}, // lv1-2_woodpecker_up_0002
    {8, 894, 1102, 919, 296, -431.4797, 163.508}, // lv1-2_woodpecker_up_0003
    {8, 894, 500, 900, 306, -418.4792, 170.4905}, // lv1-2_woodpecker_up_0004
    {7, 536, 1715, 890, 324, -408.4938, 183.5245}, // lv1-2_woodpecker_up_0005
    {0, 942, 1611, 878, 323, -412.4953, 180.524}, // lv1-2_woodpecker_up_0006
    {4, 959, 1772, 904, 268, -433.4969, 137.4816}, // lv1-2_woodpecker_down_0001
    {5, 1137, 1780, 909, 242, -445.4863, 116.5232}, // lv1-2_woodpecker_down_0002
    {10, 457, 915, 916, 234, -435.4961, 108.472}, // lv1-2_woodpecker_down_0003
    {10, 457, 1151, 900, 231, -428.4806, 103.4928}, // lv1-2_woodpecker_down_0004
    {3, 0, 1913, 375, 132, -181.523, 76.0115}, // lv1-2_woodpecker_fx_0002
    {1, 933, 1907, 389, 138, -186.5226, 73.9789}, // lv1-2_woodpecker_fx_0003
    {1, 539, 1907, 392, 138, -186.4961, 72.9921}, // lv1-2_woodpecker_fx_0004
    {13, 1405, 1924, 347, 121, -172.4991, 73.0157}, // lv1-2_woodpecker_fx_0001
    {14, 1269, 1146, 164, 149, -95.6825, 70.4986}, // lv1-2_flying_beetle_idle_0001
    {1, 678, 1118, 165, 149, -99.6847, 70.4986}, // lv1-2_flying_beetle_idle_0002
    {5, 1845, 965, 166, 149, -101.6364, 70.4726}, // lv1-2_flying_beetle_idle_0003
    {15, 478, 1113, 164, 149, -96.6633, 69.4807}, // lv1-2_flying_beetle_idle_0004
    {15, 456, 1413, 162, 144, -95.6635, 66.4715}, // lv1-2_flying_beetle_idle_0005
    {15, 1889, 1366, 153, 147, -92.6437, 70.5044}, // lv1-2_flying_beetle_idle_0006
    {8, 1862, 1902, 170, 143, -92.6559, 71.5247}, // lv1-2_flying_beetle_turn_0001
    {8, 1862, 1607, 172, 144, -89.6272, 74.5009}, // lv1-2_flying_beetle_turn_0002
    {12, 1870, 841, 174, 148, -86.6376, 77.5012}, // lv1-2_flying_beetle_turn_0003
    {9, 1259, 295, 174, 146, -89.6391, 77.5016}, // lv1-2_flying_beetle_turn_0004
    {8, 1862, 1753, 167, 147, -99.6645, 73.5123}, // lv1-2_flying_beetle_idle_0007
    {13, 1189, 796, 178, 145, -106.6579, 73.5254}, // lv1-2_flying_beetle_idle_0008
    {4, 1865, 1772, 177, 143, -106.6752, 73.5007}, // lv1-2_flying_beetle_idle_0009
    {15, 0, 1391, 152, 143, -93.6561, 73.4767}, // lv1-2_flying_beetle_idle_0010
    {15, 463, 1264, 164, 147, -99.6705, 77.5198}, // lv1-2_flying_beetle_idle_0011
    {3, 0, 1302, 719, 609, -262.5006, 225.5112}, // lv1_2_dragonfly_idle_0001
    {3, 733, 0, 761, 601, -359.5315, 225.4625}, // lv1_2_dragonfly_idle_0002
    {1, 1497, 1285, 508, 744, -241.4957, 369.4751}, // lv1_2_dragonfly_idle_0003
    {4, 670, 1111, 668, 604, -332.5245, 230.4631}, // lv1_2_dragonfly_idle_0004
    {4, 0, 1111, 668, 607, -329.4873, 232.4633}, // lv1_2_dragonfly_idle_0005
    {1, 678, 1285, 817, 620, -392.5227, 238.4827}, // lv1_2_dragonfly_idle_0006
    {6, 1191, 548, 524, 624, -271.5015, 240.494}, // lv1_2_dragonfly_idle_0007
    {3, 733, 603, 712, 632, -363.5259, 242.4902}, // lv1_2_dragonfly_idle_0008
    {2, 0, 1235, 739, 639, -394.5052, 245.4827}, // lv1_2_dragonfly_idle_0009
    {2, 0, 0, 788, 635, -407.5028, 243.5029}, // lv1_2_dragonfly_idle_0010
    {2, 1490, 0, 545, 640, -249.5116, 244.4824}, // lv1_2_dragonfly_idle_0011
    {5, 1137, 1197, 604, 581, -306.4689, 223.4637}, // lv1_2_dragonfly_attack_warning_0001
    {4, 0, 542, 722, 567, -341.4726, 217.4698}, // lv1_2_dragonfly_attack_warning_0002
    {4, 1340, 1215, 700, 555, -336.4971, 214.4827}, // lv1_2_dragonfly_attack_warning_0003
    {2, 0, 688, 877, 545, -428.4994, 209.484}, // lv1_2_dragonfly_attack_warning_0004
    {5, 1231, 0, 663, 544, -336.5255, 209.5029}, // lv1_2_dragonfly_attack_warning_0005
    {4, 0, 0, 799, 540, -392.4987, 207.4697}, // lv1_2_dragonfly_attack_warning_0006
    {2, 879, 688, 816, 537, -418.5259, 204.4938}, // lv1_2_dragonfly_attack_warning_0007
    {0, 910, 0, 922, 793, -464.5454, 384.523}, // lv1_2_dragonfly_attack_0001
    {0, 910, 795, 884, 814, -463.4971, 370.5148}, // lv1_2_dragonfly_attack_0002
    {0, 0, 827, 836, 821, -433.5059, 369.4973}, // lv1_2_dragonfly_attack_0003
    {0, 0, 0, 908, 825, -464.4695, 369.4771}, // lv1_2_dragonfly_attack_0004
    {12, 1757, 1745, 288, 290, -185.5077, 235.5074}, // lv1_2_dragonfly_attack_top_0001
    {11, 1807, 402, 236, 329, -165.5108, 278.5246}, // lv1_2_dragonfly_attack_top_0002
    {7, 1428, 1592, 236, 335, -164.545, 267.5189}, // lv1_2_dragonfly_attack_top_0003
    {10, 1799, 0, 246, 348, -162.4918, 282.5137}, // lv1_2_dragonfly_attack_top_0004
    {1, 0, 0, 843, 771, -453.5057, 347.5195}, // lv1_2_dragonfly_attack_0005
    {0, 1796, 795, 245, 296, -159.523, 240.5133}, // lv1_2_dragonfly_attack_top_0005
    {1, 845, 617, 774, 666, -397.5042, 260.4906}, // lv1_2_dragonfly_trans_to_idle_0001
    {3, 0, 0, 731, 628, -377.493, 238.4935}, // lv1_2_dragonfly_trans_to_idle_0002
    {1, 845, 0, 895, 615, -430.4734, 229.4805}, // lv1_2_dragonfly_trans_to_idle_0003
    {1, 0, 773, 676, 805, -253.4811, 442.4803}, // lv1_2_dragonfly_death_0001
    {6, 556, 1181, 423, 789, -237.4816, 428.5022}, // lv1_2_dragonfly_death_0002
    {6, 1396, 1174, 407, 795, -242.5225, 437.4803}, // lv1_2_dragonfly_death_0003
    {7, 0, 0, 410, 776, -243.4825, 418.5286}, // lv1_2_dragonfly_death_0004
    {7, 1669, 1048, 367, 776, -209.5217, 422.4696}, // lv1_2_dragonfly_death_0005
    {6, 981, 1174, 413, 790, -221.4789, 437.488}, // lv1_2_dragonfly_death_0006
    {14, 1021, 1146, 246, 180, -119.4993, 97.9793}, // lv1-2_mosquito_a_trans_a_0001
    {15, 1241, 182, 248, 174, -121.508, 97.9732}, // lv1-2_mosquito_a_struggle_a_0001
    {15, 990, 178, 249, 175, -122.4901, 98.9814}, // lv1-2_mosquito_a_struggle_a_0002
    {15, 990, 355, 248, 174, -121.4993, 98.0087}, // lv1-2_mosquito_a_struggle_a_0003
    {15, 1240, 358, 247, 174, -120.508, 97.9928}, // lv1-2_mosquito_a_struggle_a_0004
    {15, 1743, 177, 249, 173, -122.4901, 98.9821}, // lv1-2_mosquito_a_struggle_a_0005
    {13, 1916, 1732, 92, 190, -43.4959, 91.9732}, // lv1-2_mosquito_a_death_0001
    {8, 1953, 194, 93, 189, -44.5141, 88.996}, // lv1-2_mosquito_a_death_0002
    {13, 1935, 579, 110, 189, -48.4707, 89.9956}, // lv1-2_mosquito_a_death_0003
    {12, 224, 1189, 111, 182, -54.5081, 87.9728}, // lv1-2_mosquito_a_death_0004
    {12, 1949, 0, 90, 191, -46.4969, 88.9719}, // lv1-2_mosquito_a_death_0005
    {13, 1420, 796, 254, 190, -114.4931, 97.9764}, // lv1-2_mosquito_a_idle_b_0001
    {14, 251, 192, 251, 190, -114.4934, 100.0011}, // lv1-2_mosquito_a_idle_b_0002
    {14, 510, 0, 254, 189, -113.4703, 98.9772}, // lv1-2_mosquito_a_idle_b_0003
    {13, 1677, 964, 254, 190, -114.4931, 97.9764}, // lv1-2_mosquito_a_idle_b_0004
    {14, 1526, 0, 253, 188, -114.4934, 98.0011}, // lv1-2_mosquito_a_idle_b_0005
    {13, 1419, 1137, 256, 189, -115.4703, 98.9772}, // lv1-2_mosquito_a_idle_b_0006
    {13, 1677, 1156, 254, 190, -114.4931, 97.9764}, // lv1-2_mosquito_a_idle_b_0007
    {14, 1781, 0, 253, 188, -114.4934, 98.0011}, // lv1-2_mosquito_a_idle_b_0008
    {13, 1677, 579, 256, 189, -115.4703, 98.9772}, // lv1-2_mosquito_a_idle_b_0009
    {13, 1672, 1348, 254, 190, -114.4931, 97.9764}, // lv1-2_mosquito_a_idle_b_0010
    {14, 1526, 190, 253, 188, -114.4934, 98.0011}, // lv1-2_mosquito_a_idle_b_0011
    {14, 510, 191, 253, 189, -113.4703, 98.9772}, // lv1-2_mosquito_a_idle_b_0012
    {14, 1740, 1697, 253, 174, -116.4934, 97.9954}, // lv1-2_mosquito_a_struggle_b_0001
    {14, 1230, 1870, 254, 174, -113.4703, 98.9814}, // lv1-2_mosquito_a_struggle_b_0002
    {15, 0, 0, 253, 174, -115.4931, 98.0087}, // lv1-2_mosquito_a_struggle_b_0003
    {14, 992, 1507, 253, 175, -114.4934, 100.0151}, // lv1-2_mosquito_a_struggle_b_0004
    {14, 1740, 1873, 254, 173, -113.4703, 98.9821}, // lv1-2_mosquito_a_struggle_b_0005
    {3, 1780, 1863, 256, 182, -116.4931, 97.9787}, // lv1-2_mosquito_a_trans_b_0001
    {14, 1230, 1684, 243, 182, -122.5012, 95.0009}, // lv1-2_mosquito_a_idle_c_0001
    {15, 255, 0, 243, 181, -121.4881, 94.9857}, // lv1-2_mosquito_a_idle_c_0002
    {15, 1247, 0, 243, 180, -121.5104, 94.9776}, // lv1-2_mosquito_a_idle_c_0003
    {14, 1475, 1318, 243, 182, -122.5012, 95.0009}, // lv1-2_mosquito_a_idle_c_0004
    {6, 1805, 1863, 241, 180, -121.4881, 94.9857}, // lv1-2_mosquito_a_idle_c_0005
    {15, 0, 359, 241, 180, -121.5104, 94.9776}, // lv1-2_mosquito_a_idle_c_0006
    {14, 1720, 1329, 243, 182, -122.5012, 95.0009}, // lv1-2_mosquito_a_idle_c_0007
    {15, 0, 176, 243, 181, -121.4881, 94.9857}, // lv1-2_mosquito_a_idle_c_0008
    {15, 496, 183, 241, 180, -121.5104, 94.9776}, // lv1-2_mosquito_a_idle_c_0009
    {14, 1475, 1502, 243, 182, -122.5012, 95.0009}, // lv1-2_mosquito_a_idle_c_0010
    {15, 500, 0, 243, 181, -121.4881, 94.9857}, // lv1-2_mosquito_a_idle_c_0011
    {15, 745, 178, 243, 180, -121.5104, 94.9776}, // lv1-2_mosquito_a_idle_c_0012
    {15, 0, 541, 241, 177, -122.5012, 95.0016}, // lv1-2_mosquito_a_trans_c_0001
    {15, 488, 722, 243, 171, -121.4881, 94.9725}, // lv1-2_mosquito_a_struggle_c_0001
    {2, 407, 1876, 241, 170, -121.5104, 94.9804}, // lv1-2_mosquito_a_struggle_c_0002
    {15, 243, 892, 243, 171, -122.5012, 95.0298}, // lv1-2_mosquito_a_struggle_c_0003
    {15, 733, 714, 244, 171, -122.4881, 94.9919}, // lv1-2_mosquito_a_struggle_c_0004
    {15, 0, 896, 241, 168, -121.5104, 94.981}, // lv1-2_mosquito_a_struggle_c_0005
    {14, 1267, 383, 248, 190, -121.4993, 98.9772}, // lv1-2_mosquito_b_idle_a_0001
    {14, 1016, 384, 248, 190, -121.508, 98.9769}, // lv1-2_mosquito_b_idle_a_0002
    {14, 1781, 190, 249, 191, -121.4897, 99.9769}, // lv1-2_mosquito_b_idle_a_0003
    {14, 0, 578, 248, 189, -121.4993, 98.9772}, // lv1-2_mosquito_b_idle_a_0004
    {14, 251, 576, 247, 190, -120.508, 98.9769}, // lv1-2_mosquito_b_idle_a_0005
    {14, 765, 192, 249, 191, -121.4897, 99.9769}, // lv1-2_mosquito_b_idle_a_0006
    {14, 1517, 573, 248, 189, -121.4993, 98.9772}, // lv1-2_mosquito_b_idle_a_0007
    {14, 754, 385, 248, 190, -121.508, 98.9769}, // lv1-2_mosquito_b_idle_a_0008
    {14, 1519, 380, 247, 191, -119.4897, 99.9769}, // lv1-2_mosquito_b_idle_a_0009
    {14, 502, 575, 248, 190, -121.4993, 98.9772}, // lv1-2_mosquito_b_idle_a_0010
    {14, 504, 382, 248, 191, -121.508, 98.9769}, // lv1-2_mosquito_b_idle_a_0011
    {14, 0, 192, 249, 192, -121.4897, 99.9769}, // lv1-2_mosquito_b_idle_a_0012
    {13, 1917, 1540, 91, 190, -42.4934, 91.9732}, // lv1-2_mosquito_b_death_0001
    {12, 1949, 193, 92, 186, -41.5255, 87.996}, // lv1-2_mosquito_b_death_0002
    {10, 1197, 1857, 118, 189, -54.4827, 89.9956}, // lv1-2_mosquito_b_death_0003
    {13, 1928, 1348, 116, 181, -50.4689, 85.9728}, // lv1-2_mosquito_b_death_0004
    {12, 628, 1802, 86, 188, -47.4794, 88.987}, // lv1-2_mosquito_b_death_0005
    {14, 1502, 954, 250, 183, -121.4993, 98.9795}, // lv1-2_mosquito_b_trans_a_0001
    {15, 745, 0, 249, 176, -120.508, 98.9811}, // lv1-2_mosquito_b_struggle_a_0001
    {15, 996, 0, 249, 176, -121.4897, 99.9817}, // lv1-2_mosquito_b_struggle_a_0002
    {15, 739, 360, 248, 174, -121.4993, 99.0095}, // lv1-2_mosquito_b_struggle_a_0003
    {15, 243, 360, 248, 174, -121.508, 98.9931}, // lv1-2_mosquito_b_struggle_a_0004
    {15, 1492, 176, 249, 174, -121.4897, 99.9823}, // lv1-2_mosquito_b_struggle_a_0005
    {13, 1661, 1540, 254, 190, -125.4997, 97.9769}, // lv1-2_mosquito_b_idle_b_0001
    {13, 1661, 1732, 253, 190, -124.4994, 100.0014}, // lv1-2_mosquito_b_idle_b_0002
    {13, 1717, 0, 254, 191, -123.4743, 100.9777}, // lv1-2_mosquito_b_idle_b_0003
    {13, 1164, 1137, 253, 192, -126.4997, 99.9769}, // lv1-2_mosquito_b_idle_b_0004
    {7, 1666, 1826, 255, 192, -126.4994, 102.0014}, // lv1-2_mosquito_b_idle_b_0005
    {10, 477, 276, 256, 192, -125.4743, 100.9777}, // lv1-2_mosquito_b_idle_b_0006
    {13, 1160, 1338, 254, 192, -125.4997, 99.9769}, // lv1-2_mosquito_b_idle_b_0007
    {9, 1002, 295, 255, 192, -126.4994, 102.0014}, // lv1-2_mosquito_b_idle_b_0008
    {13, 1717, 193, 254, 191, -123.4743, 100.9777}, // lv1-2_mosquito_b_idle_b_0009
    {13, 1677, 770, 252, 192, -125.4997, 99.9769}, // lv1-2_mosquito_b_idle_b_0010
    {14, 1020, 0, 251, 190, -124.4994, 100.0014}, // lv1-2_mosquito_b_idle_b_0011
    {6, 228, 1786, 256, 191, -125.4743, 100.9777}, // lv1-2_mosquito_b_idle_b_0012
    {14, 988, 1329, 253, 176, -126.4994, 100.0034}, // lv1-2_mosquito_b_struggle_b_0001
    {14, 0, 1146, 256, 176, -125.4743, 100.9819}, // lv1-2_mosquito_b_struggle_b_0002
    {14, 1486, 1870, 252, 175, -125.4997, 100.0099}, // lv1-2_mosquito_b_struggle_b_0003
    {14, 735, 1329, 251, 178, -124.4994, 102.0154}, // lv1-2_mosquito_b_struggle_b_0004
    {14, 258, 1146, 256, 175, -125.4743, 100.9826}, // lv1-2_mosquito_b_struggle_b_0005
    {2, 1697, 1040, 256, 184, -127.4997, 99.9792}, // lv1-2_mosquito_b_trans_b_0001
    {14, 250, 768, 243, 187, -122.5012, 100.0016}, // lv1-2_mosquito_b_idle_c_0001
    {14, 1738, 1140, 242, 187, -121.4881, 100.9875}, // lv1-2_mosquito_b_idle_c_0002
    {14, 245, 1329, 243, 185, -121.5104, 99.9789}, // lv1-2_mosquito_b_idle_c_0003
    {14, 0, 769, 243, 187, -122.5012, 100.0016}, // lv1-2_mosquito_b_idle_c_0004
    {14, 245, 957, 243, 186, -121.4881, 100.9875}, // lv1-2_mosquito_b_idle_c_0005
    {14, 245, 1516, 243, 185, -121.5104, 99.9789}, // lv1-2_mosquito_b_idle_c_0006
    {14, 500, 767, 243, 188, -122.5012, 100.0016}, // lv1-2_mosquito_b_idle_c_0007
    {14, 1766, 949, 243, 189, -121.4881, 100.9875}, // lv1-2_mosquito_b_idle_c_0008
    {14, 744, 1686, 241, 185, -121.5104, 99.9789}, // lv1-2_mosquito_b_idle_c_0009
    {14, 745, 767, 243, 187, -122.5012, 100.0016}, // lv1-2_mosquito_b_idle_c_0010
    {6, 1805, 1674, 241, 187, -121.4881, 100.9875}, // lv1-2_mosquito_b_idle_c_0011
    {14, 255, 1703, 243, 185, -121.5104, 99.9789}, // lv1-2_mosquito_b_idle_c_0012
    {15, 493, 365, 243, 177, -121.4881, 100.9816}, // lv1-2_mosquito_b_struggle_c_0001
    {15, 1239, 534, 242, 175, -121.5104, 99.9817}, // lv1-2_mosquito_b_struggle_c_0002
    {15, 243, 715, 243, 175, -122.5012, 100.0314}, // lv1-2_mosquito_b_struggle_c_0003
    {15, 738, 536, 243, 176, -121.4881, 100.9937}, // lv1-2_mosquito_b_struggle_c_0004
    {15, 0, 720, 241, 174, -121.5104, 99.9823}, // lv1-2_mosquito_b_struggle_c_0005
    {14, 1720, 1513, 243, 182, -122.5012, 100.0023}, // lv1-2_mosquito_b_trans_c_0001
    {13, 1189, 602, 253, 192, -125.4997, 99.9774}, // lv1-2_mosquito_c_idle_b_0001
    {14, 766, 0, 252, 190, -125.5, 100.0279}, // lv1-2_mosquito_c_idle_b_0002
    {13, 1478, 386, 254, 191, -124.4747, 100.9783}, // lv1-2_mosquito_c_idle_b_0003
    {13, 1223, 281, 253, 192, -125.4997, 99.9774}, // lv1-2_mosquito_c_idle_b_0004
    {14, 0, 0, 253, 190, -125.5, 100.0279}, // lv1-2_mosquito_c_idle_b_0005
    {13, 1734, 386, 254, 191, -124.4747, 100.9783}, // lv1-2_mosquito_c_idle_b_0006
    {13, 1164, 943, 254, 192, -125.4997, 99.9774}, // lv1-2_mosquito_c_idle_b_0007
    {13, 1462, 0, 253, 192, -125.5, 102.0279}, // lv1-2_mosquito_c_idle_b_0008
    {13, 1405, 1532, 254, 191, -124.4747, 100.9783}, // lv1-2_mosquito_c_idle_b_0009
    {13, 1405, 1725, 254, 190, -125.4997, 97.9774}, // lv1-2_mosquito_c_idle_b_0010
    {14, 255, 0, 253, 190, -125.5, 100.0279}, // lv1-2_mosquito_c_idle_b_0011
    {13, 1416, 1331, 254, 191, -124.4747, 100.9783}, // lv1-2_mosquito_c_idle_b_0012
    {14, 771, 1146, 248, 180, -121.4993, 97.9799}, // lv1-2_mosquito_c_trans_a_0001
    {15, 1744, 0, 248, 175, -121.508, 97.9868}, // lv1-2_mosquito_c_struggle_a_0001
    {15, 245, 183, 249, 175, -122.4901, 98.9821}, // lv1-2_mosquito_c_struggle_a_0002
    {15, 989, 531, 248, 173, -121.4993, 98.0101}, // lv1-2_mosquito_c_struggle_a_0003
    {15, 1492, 0, 250, 174, -121.508, 97.9818}, // lv1-2_mosquito_c_struggle_a_0004
    {15, 1491, 352, 249, 173, -122.4901, 98.9827}, // lv1-2_mosquito_c_struggle_a_0005
    {8, 1953, 0, 92, 192, -43.4943, 93.9984}, // lv1-2_mosquito_c_death_0001
    {13, 1933, 1145, 90, 190, -44.4855, 91.9976}, // lv1-2_mosquito_c_death_0002
    {13, 1933, 770, 113, 189, -51.4998, 89.9972}, // lv1-2_mosquito_c_death_0003
    {13, 1933, 961, 111, 182, -53.4943, 87.9739}, // lv1-2_mosquito_c_death_0004
    {15, 1167, 1569, 85, 191, -46.5018, 90.9972}, // lv1-2_mosquito_c_death_0005
    {14, 516, 1146, 253, 177, -127.5, 100.0092}, // lv1-2_mosquito_c_struggle_b_0001
    {14, 1480, 1139, 256, 177, -126.4747, 100.9826}, // lv1-2_mosquito_c_struggle_b_0002
    {14, 744, 1873, 256, 173, -127.4997, 98.0109}, // lv1-2_mosquito_c_struggle_b_0003
    {14, 0, 1705, 253, 178, -125.5, 102.0039}, // lv1-2_mosquito_c_struggle_b_0004
    {14, 735, 1509, 255, 175, -125.4747, 100.9832}, // lv1-2_mosquito_c_struggle_b_0005
    {14, 1767, 573, 254, 184, -125.4997, 99.9798}, // lv1-2_mosquito_c_trans_b_0001
    {14, 990, 767, 243, 187, -121.5006, 100.0283}, // lv1-2_mosquito_c_idle_c_0001
    {14, 0, 958, 243, 186, -121.4881, 99.9879}, // lv1-2_mosquito_c_idle_c_0002
    {14, 987, 1686, 241, 185, -120.5099, 99.9795}, // lv1-2_mosquito_c_idle_c_0003
    {14, 745, 956, 243, 187, -121.5006, 100.0283}, // lv1-2_mosquito_c_idle_c_0004
    {14, 490, 957, 243, 186, -121.4881, 99.9879}, // lv1-2_mosquito_c_idle_c_0005
    {14, 490, 1329, 243, 185, -120.5099, 99.9795}, // lv1-2_mosquito_c_idle_c_0006
    {14, 990, 956, 243, 187, -121.5006, 100.0283}, // lv1-2_mosquito_c_idle_c_0007
    {14, 0, 1329, 243, 186, -121.4881, 99.9879}, // lv1-2_mosquito_c_idle_c_0008
    {14, 490, 1516, 243, 185, -120.5099, 99.9795}, // lv1-2_mosquito_c_idle_c_0009
    {14, 1235, 957, 243, 187, -121.5006, 100.0283}, // lv1-2_mosquito_c_idle_c_0010
    {14, 0, 1517, 243, 186, -121.4881, 99.9879}, // lv1-2_mosquito_c_idle_c_0011
    {14, 500, 1703, 242, 185, -120.5099, 99.9795}, // lv1-2_mosquito_c_idle_c_0012
    {14, 752, 577, 248, 188, -121.4993, 97.9769}, // lv1-2_mosquito_a_idle_a_0001
    {14, 1266, 575, 248, 189, -121.508, 97.9766}, // lv1-2_mosquito_a_idle_a_0002
    {14, 251, 384, 249, 190, -122.4901, 98.9766}, // lv1-2_mosquito_a_idle_a_0003
    {14, 1768, 383, 250, 188, -121.4993, 97.9769}, // lv1-2_mosquito_a_idle_a_0004
    {14, 1254, 766, 246, 189, -119.508, 97.9766}, // lv1-2_mosquito_a_idle_a_0005
    {14, 0, 386, 249, 190, -120.4901, 98.9766}, // lv1-2_mosquito_a_idle_a_0006
    {14, 1767, 759, 248, 188, -121.4993, 97.9769}, // lv1-2_mosquito_a_idle_a_0007
    {14, 1267, 192, 250, 189, -121.508, 97.9766}, // lv1-2_mosquito_a_idle_a_0008
    {14, 1273, 0, 251, 190, -122.4901, 98.9766}, // lv1-2_mosquito_a_idle_a_0009
    {14, 1516, 764, 248, 188, -119.4993, 97.9769}, // lv1-2_mosquito_a_idle_a_0010
    {14, 1004, 576, 248, 189, -121.508, 97.9766}, // lv1-2_mosquito_a_idle_a_0011
    {14, 1016, 192, 249, 190, -122.4901, 98.9766}, // lv1-2_mosquito_a_idle_a_0012
    {14, 1475, 1686, 243, 182, -121.5006, 100.0026}, // lv1-2_mosquito_c_trans_c_0001
    {15, 243, 536, 243, 177, -121.4881, 99.9874}, // lv1-2_mosquito_c_struggle_c_0001
    {15, 488, 544, 243, 176, -120.5099, 99.9823}, // lv1-2_mosquito_c_struggle_c_0002
    {15, 1489, 527, 243, 175, -121.5006, 100.0321}, // lv1-2_mosquito_c_struggle_c_0003
    {15, 1742, 352, 243, 176, -121.4881, 99.9823}, // lv1-2_mosquito_c_struggle_c_0004
    {15, 983, 706, 241, 174, -120.5099, 99.983}, // lv1-2_mosquito_c_struggle_c_0005
    {6, 1367, 1971, 85, 75, 62.5968, 46.5158}, // lv1-2_logstacker_twigs_three_a_0001
    {6, 1454, 1971, 84, 75, 60.5992, 46.5158}, // lv1-2_logstacker_twigs_three_a_0002
    {15, 1672, 1555, 89, 78, 60.5952, 49.4875}, // lv1-2_logstacker_twigs_three_a_0003
    {15, 1670, 1194, 228, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_attack_with_legs_0001
    {15, 1203, 1045, 233, 105, -120.5032, 37.4606}, // lv1-2_logstacker_a_attack_with_legs_0002
    {15, 231, 1281, 229, 105, -117.4898, 37.4556}, // lv1-2_logstacker_a_attack_with_legs_0003
    {15, 1427, 1253, 228, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_attack_with_legs_0004
    {15, 1693, 978, 231, 106, -120.5032, 38.4612}, // lv1-2_logstacker_a_attack_with_legs_0005
    {15, 0, 1283, 226, 106, -117.4898, 38.4965}, // lv1-2_logstacker_a_attack_with_legs_0006
    {15, 231, 1173, 230, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_attack_with_legs_0007
    {15, 968, 995, 233, 107, -120.5032, 39.4618}, // lv1-2_logstacker_a_attack_with_legs_0008
    {15, 228, 1388, 226, 106, -117.4898, 38.4562}, // lv1-2_logstacker_a_attack_with_legs_0009
    {15, 1189, 1260, 228, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_attack_with_legs_0010
    {15, 952, 1719, 194, 83, -114.505, 38.4945}, // lv1-2_logstacker_a_idle_0001
    {15, 952, 1804, 191, 84, -111.5338, 37.4918}, // lv1-2_logstacker_a_idle_0002
    {5, 922, 1197, 194, 85, -113.4845, 38.4928}, // lv1-2_logstacker_a_idle_0003
    {15, 949, 1925, 194, 83, -113.5136, 38.4945}, // lv1-2_logstacker_a_idle_0004
    {15, 1254, 1670, 190, 84, -111.5144, 38.4936}, // lv1-2_logstacker_a_idle_0005
    {15, 1145, 1890, 190, 84, -111.5049, 38.4936}, // lv1-2_logstacker_a_idle_0006
    {15, 1446, 1665, 193, 82, -113.5141, 38.4954}, // lv1-2_logstacker_a_idle_0007
    {16, 0, 0, 187, 83, -109.5193, 38.4945}, // lv1-2_logstacker_a_idle_0008
    {16, 189, 0, 187, 83, -108.5129, 37.4927}, // lv1-2_logstacker_a_idle_0009
    {15, 1723, 1911, 185, 84, -107.5046, 38.4936}, // lv1-2_logstacker_a_idle_0010
    {15, 1531, 1749, 187, 84, -108.5334, 38.4936}, // lv1-2_logstacker_a_idle_0011
    {15, 1672, 1657, 189, 83, -110.5339, 38.4651}, // lv1-2_logstacker_a_idle_0012
    {16, 378, 0, 189, 81, -110.5136, 37.4651}, // lv1-2_logstacker_a_idle_0013
    {15, 755, 1934, 192, 84, -111.5335, 39.4955}, // lv1-2_logstacker_a_idle_0014
    {15, 1337, 1890, 191, 83, -111.5338, 38.4945}, // lv1-2_logstacker_a_idle_0015
    {15, 1338, 1756, 191, 83, -111.4939, 37.4927}, // lv1-2_logstacker_a_idle_0016
    {15, 599, 1752, 191, 85, -110.5044, 39.4946}, // lv1-2_logstacker_a_idle_0017
    {15, 402, 1762, 195, 84, -116.4857, 38.4936}, // lv1-2_logstacker_a_attack_0001
    {15, 1720, 1742, 191, 82, -111.5047, 37.4935}, // lv1-2_logstacker_a_attack_0002
    {15, 1530, 1926, 191, 82, -111.4996, 37.4935}, // lv1-2_logstacker_a_attack_0003
    {15, 1530, 1841, 190, 83, -109.533, 38.4945}, // lv1-2_logstacker_a_attack_0004
    {15, 1722, 1826, 188, 83, -108.5263, 38.4945}, // lv1-2_logstacker_a_attack_0005
    {15, 1145, 1804, 191, 84, -110.4933, 38.5279}, // lv1-2_logstacker_a_attack_0006
    {15, 170, 1881, 193, 92, -113.4848, 38.476}, // lv1-2_logstacker_a_attack_0007
    {15, 562, 1934, 191, 85, -111.5192, 39.4946}, // lv1-2_logstacker_a_attack_0008
    {15, 758, 1839, 192, 84, -111.4841, 38.4936}, // lv1-2_logstacker_a_attack_0009
    {15, 562, 1848, 194, 84, -114.5144, 38.4936}, // lv1-2_logstacker_a_attack_0010
    {15, 1443, 1037, 231, 106, -120.5032, 38.4612}, // lv1-2_logstacker_a_idle_with_legs_0001
    {15, 1419, 1361, 228, 105, -117.503, 37.4556}, // lv1-2_logstacker_a_idle_with_legs_0002
    {15, 1676, 1086, 230, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_idle_with_legs_0003
    {15, 725, 998, 233, 106, -120.5032, 38.4612}, // lv1-2_logstacker_a_idle_with_legs_0004
    {15, 872, 1319, 228, 106, -117.503, 38.4562}, // lv1-2_logstacker_a_idle_with_legs_0005
    {15, 1438, 1145, 230, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_idle_with_legs_0006
    {15, 488, 1005, 233, 106, -120.5032, 38.4612}, // lv1-2_logstacker_a_idle_with_legs_0007
    {15, 0, 1175, 229, 106, -117.4898, 38.4562}, // lv1-2_logstacker_a_idle_with_legs_0008
    {15, 1657, 1302, 230, 105, -118.5029, 37.4664}, // lv1-2_logstacker_a_idle_with_legs_0009
    {15, 243, 1065, 233, 106, -120.5032, 38.4612}, // lv1-2_logstacker_a_idle_with_legs_0010
    {15, 958, 1211, 229, 106, -117.4898, 38.4562}, // lv1-2_logstacker_a_idle_with_legs_0011
    {15, 629, 1322, 228, 104, -118.5029, 38.4671}, // lv1-2_logstacker_a_idle_with_legs_0012
    {15, 960, 1104, 233, 105, -120.5032, 37.4606}, // lv1-2_logstacker_a_idle_with_legs_0013
    {15, 0, 1066, 229, 107, -117.4898, 39.4567}, // lv1-2_logstacker_a_idle_with_legs_0014
    {15, 1195, 1152, 230, 106, -118.5029, 38.4671}, // lv1-2_logstacker_a_idle_with_legs_0015
    {15, 723, 1106, 233, 105, -120.5032, 37.4606}, // lv1-2_logstacker_a_idle_with_legs_0016
    {15, 644, 1213, 226, 107, -117.4898, 39.4567}, // lv1-2_logstacker_a_idle_with_legs_0017
    {2, 285, 637, 78, 49, 54.6739, 41.5479}, // lv1-2_logstacker_twigs_one_b_0001
    {2, 365, 637, 78, 49, 53.5838, 39.5467}, // lv1-2_logstacker_twigs_one_b_0002
    {15, 212, 1602, 80, 48, 52.6739, 39.5563}, // lv1-2_logstacker_twigs_one_b_0003
    {15, 1338, 1841, 75, 45, -145.6463, 63.6202}, // lv1-2_logstacker_twigs_two_b_0001
    {15, 1415, 1841, 75, 45, -142.71, 62.6164}, // lv1-2_logstacker_twigs_two_b_0002
    {2, 526, 637, 73, 45, -141.6157, 62.5701}, // lv1-2_logstacker_twigs_two_b_0003
    {5, 965, 1936, 169, 110, -88.5201, 51.4951}, // lv1-2_logstacker_b_attack_0001
    {15, 1254, 1562, 175, 106, -93.5288, 53.5037}, // lv1-2_logstacker_b_attack_0002
    {15, 859, 1427, 186, 104, -105.5053, 54.5115}, // lv1-2_logstacker_b_attack_0003
    {13, 1223, 475, 194, 104, -114.4821, 55.5282}, // lv1-2_logstacker_b_attack_0004
    {15, 154, 1496, 189, 104, -110.5317, 54.5272}, // lv1-2_logstacker_b_attack_0005
    {15, 1102, 1368, 185, 105, -105.5324, 54.5148}, // lv1-2_logstacker_b_attack_0006
    {4, 1865, 1917, 167, 116, -87.5278, 53.4979}, // lv1-2_logstacker_b_attack_0007
    {1, 1324, 1907, 168, 118, -87.478, 51.4687}, // lv1-2_logstacker_b_attack_0008
    {15, 620, 1523, 168, 114, -86.5031, 51.4926}, // lv1-2_logstacker_b_attack_0009
    {15, 557, 1639, 164, 111, -85.4866, 50.478}, // lv1-2_logstacker_b_attack_0010
    {14, 0, 1885, 237, 117, -117.5, 50.5255}, // lv1-2_logstacker_b_idle_with_legs_0001
    {10, 1799, 350, 235, 119, -116.4684, 51.4624}, // lv1-2_logstacker_b_idle_with_legs_0002
    {6, 1813, 368, 233, 118, -116.5, 50.489}, // lv1-2_logstacker_b_idle_with_legs_0003
    {13, 1420, 988, 237, 117, -117.5, 50.4896}, // lv1-2_logstacker_b_idle_with_legs_0004
    {14, 239, 1890, 235, 118, -116.4684, 50.462}, // lv1-2_logstacker_b_idle_with_legs_0005
    {6, 1813, 247, 233, 119, -116.5, 51.4898}, // lv1-2_logstacker_b_attack_with_legs_0001
    {2, 887, 1918, 237, 120, -117.5, 53.5191}, // lv1-2_logstacker_b_attack_with_legs_0002
    {6, 1813, 0, 232, 122, -116.4684, 54.4727}, // lv1-2_logstacker_b_attack_with_legs_0003
    {13, 1160, 1532, 235, 123, -116.5, 55.5197}, // lv1-2_logstacker_b_attack_with_legs_0004
    {13, 1754, 1924, 237, 121, -117.5, 54.5196}, // lv1-2_logstacker_b_attack_with_legs_0005
    {2, 650, 1918, 235, 122, -116.4684, 54.4774}, // lv1-2_logstacker_b_attack_with_legs_0006
    {6, 1813, 124, 233, 121, -116.5, 53.5187}, // lv1-2_logstacker_b_attack_with_legs_0007
    {2, 1126, 1918, 237, 118, -117.5, 51.4687}, // lv1-2_logstacker_b_attack_with_legs_0008
    {3, 377, 1913, 235, 119, -116.4684, 51.4624}, // lv1-2_logstacker_b_attack_with_legs_0009
    {14, 476, 1890, 233, 118, -116.5, 50.489}, // lv1-2_logstacker_b_attack_with_legs_0010
    {15, 997, 1569, 168, 110, -86.4802, 50.5053}, // lv1-2_logstacker_b_idle_0001
    {15, 1497, 1555, 173, 108, -92.4894, 51.4729}, // lv1-2_logstacker_b_idle_0002
    {15, 382, 1652, 166, 108, -85.4774, 50.472}, // lv1-2_logstacker_b_idle_0003
    {15, 212, 1652, 168, 108, -86.5191, 50.472}, // lv1-2_logstacker_b_idle_0004
    {15, 0, 1881, 168, 106, -86.5105, 50.4964}, // lv1-2_logstacker_b_idle_0005
    {15, 1977, 643, 67, 87, 46.6791, 44.5247}, // lv1-2_logstacker_twigs_five_c_0001
    {11, 1292, 983, 67, 89, 46.6623, 44.4983}, // lv1-2_logstacker_twigs_five_c_0002
    {11, 1292, 1074, 67, 89, 46.6457, 43.4983}, // lv1-2_logstacker_twigs_five_c_0003
    {11, 349, 1318, 40, 51, -107.7682, 73.6155}, // lv1-2_logstacker_twigs_four_c_0001
    {10, 1320, 1384, 37, 52, -104.767, 74.5714}, // lv1-2_logstacker_twigs_four_c_0002
    {1, 2007, 1385, 39, 49, -105.77, 71.6078}, // lv1-2_logstacker_twigs_four_c_0003
    {0, 1435, 1936, 240, 110, -126.4943, 49.4948}, // lv1-2_logstacker_c_attack_with_legs_0001
    {13, 1146, 1930, 245, 111, -131.5137, 50.5201}, // lv1-2_logstacker_c_attack_with_legs_0002
    {0, 1677, 1936, 240, 110, -127.5278, 50.5205}, // lv1-2_logstacker_c_attack_with_legs_0003
    {15, 1734, 643, 241, 112, -127.4944, 51.5073}, // lv1-2_logstacker_c_attack_with_legs_0004
    {7, 1090, 1592, 241, 121, -129.5056, 62.5024}, // lv1-2_logstacker_c_attack_with_legs_0005
    {0, 942, 1936, 246, 110, -131.5286, 50.5153}, // lv1-2_logstacker_c_attack_with_legs_0006
    {15, 1734, 530, 245, 111, -131.472, 50.5113}, // lv1-2_logstacker_c_attack_with_legs_0007
    {0, 1190, 1936, 243, 109, -131.5062, 48.4916}, // lv1-2_logstacker_c_attack_with_legs_0008
    {5, 721, 1936, 242, 109, -127.5163, 49.493}, // lv1-2_logstacker_c_attack_with_legs_0009
    {15, 1483, 704, 242, 108, -128.483, 47.4908}, // lv1-2_logstacker_c_attack_with_legs_0010
    {15, 488, 895, 235, 108, -122.5271, 47.5263}, // lv1-2_logstacker_c_attack_with_legs_0011
    {15, 365, 1878, 195, 90, -116.5152, 48.5059}, // lv1-2_logstacker_c_idle_0001
    {0, 493, 1956, 198, 90, -119.5241, 48.4793}, // lv1-2_logstacker_c_idle_0002
    {15, 0, 1695, 199, 91, -120.5167, 48.505}, // lv1-2_logstacker_c_idle_0003
    {0, 292, 1956, 199, 90, -120.5021, 48.5059}, // lv1-2_logstacker_c_idle_0004
    {15, 790, 1626, 202, 91, -123.5161, 48.505}, // lv1-2_logstacker_c_idle_0005
    {0, 693, 1956, 198, 90, -120.5171, 48.5287}, // lv1-2_logstacker_c_idle_0006
    {15, 0, 1788, 198, 91, -120.5159, 48.4787}, // lv1-2_logstacker_c_idle_0007
    {15, 1047, 1475, 205, 92, -126.5217, 49.4812}, // lv1-2_logstacker_c_attack_0001
    {13, 891, 1944, 211, 91, -131.5254, 50.5304}, // lv1-2_logstacker_c_attack_0002
    {15, 790, 1533, 205, 91, -127.5376, 50.5304}, // lv1-2_logstacker_c_attack_0003
    {15, 620, 1428, 206, 93, -127.5271, 51.5193}, // lv1-2_logstacker_c_attack_0004
    {0, 1834, 666, 208, 103, -129.5275, 62.5418}, // lv1-2_logstacker_c_attack_0005
    {15, 345, 1559, 210, 91, -131.5112, 50.5261}, // lv1-2_logstacker_c_attack_0006
    {15, 0, 1602, 210, 91, -131.4887, 50.5232}, // lv1-2_logstacker_c_attack_0007
    {8, 300, 1957, 210, 89, -131.5198, 48.5069}, // lv1-2_logstacker_c_attack_0008
    {15, 1289, 1468, 206, 92, -127.528, 49.5058}, // lv1-2_logstacker_c_attack_0009
    {13, 907, 943, 207, 88, -128.4974, 47.5061}, // lv1-2_logstacker_c_attack_0010
    {15, 200, 1788, 200, 88, -122.5062, 47.5061}, // lv1-2_logstacker_c_attack_0011
    {15, 1210, 935, 231, 108, -116.5256, 48.4922}, // lv1-2_logstacker_c_idle_with_legs_0001
    {15, 733, 887, 233, 109, -119.4794, 48.4916}, // lv1-2_logstacker_c_idle_with_legs_0002
    {7, 1428, 1929, 234, 109, -120.5029, 48.4916}, // lv1-2_logstacker_c_idle_with_legs_0003
    {15, 1696, 868, 234, 108, -120.5146, 48.4922}, // lv1-2_logstacker_c_idle_with_legs_0004
    {15, 1226, 711, 237, 109, -123.4941, 48.4916}, // lv1-2_logstacker_c_idle_with_legs_0005
    {15, 1727, 757, 234, 109, -120.5029, 48.519}, // lv1-2_logstacker_c_idle_with_legs_0006
    {15, 1457, 927, 234, 108, -120.5264, 48.4922}, // lv1-2_logstacker_c_idle_with_legs_0007
    {16, 569, 0, 160, 93, -80.5005, 51.5082}, // lv1-2_logstacker_d_idle_0001
    {16, 1055, 0, 159, 92, -79.501, 51.537}, // lv1-2_logstacker_d_idle_0002
    {16, 162, 85, 160, 92, -80.5087, 51.5091}, // lv1-2_logstacker_d_idle_0003
    {15, 1465, 814, 229, 111, -114.5006, 51.4716}, // lv1-2_logstacker_d_idle_with_legs_0001_1
    {14, 1247, 1530, 226, 112, -112.4686, 51.5128}, // lv1-2_logstacker_d_idle_with_legs_0002
    {11, 1818, 847, 227, 111, -113.5007, 51.4945}, // lv1-2_logstacker_d_idle_with_legs_0003_1
    {16, 378, 83, 160, 93, -80.5005, 51.5082}, // lv1-2_logstacker_e_idle_0001
    {16, 1216, 0, 159, 92, -79.501, 51.537}, // lv1-2_logstacker_e_idle_0002
    {16, 731, 0, 160, 92, -80.5087, 51.5091}, // lv1-2_logstacker_e_idle_0003
    {5, 1291, 1124, 100, 71, 51.5788, 45.5215}, // lv1-2_logstacker_twigs_two_a_right_0001
    {11, 1028, 1973, 98, 73, 53.5538, 45.5188}, // lv1-2_logstacker_twigs_two_a_right_0002
    {6, 1267, 1966, 98, 78, 53.573, 46.5346}, // lv1-2_logstacker_twigs_two_a_right_0003
    {15, 1226, 822, 229, 111, -114.5006, 51.4716}, // lv1-2_logstacker_d_idle_with_legs_0001_0
    {14, 1002, 1873, 226, 112, -112.4686, 51.5128}, // lv1-2_logstacker_d_idle_with_legs_0002_0
    {11, 1818, 960, 227, 111, -113.5007, 51.4945}, // lv1-2_logstacker_d_idle_with_legs_0003
    {16, 0, 85, 160, 93, -80.5005, 51.5082}, // lv1-2_logstacker_f_idle_0001
    {16, 1377, 0, 159, 92, -79.501, 51.537}, // lv1-2_logstacker_f_idle_0002
    {16, 893, 0, 160, 92, -80.5087, 51.5091}, // lv1-2_logstacker_f_idle_0003
    {2, 445, 637, 79, 48, 49.6244, 37.5258}, // lv1-2_logstacker_twigs_one_c_0001
    {15, 1102, 1319, 79, 47, 48.6617, 36.5005}, // lv1-2_logstacker_twigs_one_c_0002
    {4, 1260, 1056, 78, 47, 49.612, 36.5131}, // lv1-2_logstacker_twigs_one_c_0003
    {11, 1128, 1973, 87, 72, 59.6367, 51.4963}, // lv1-2_logstacker_twigs_three_c_0001
    {6, 501, 1972, 84, 74, 59.598, 53.4963}, // lv1-2_logstacker_twigs_three_c_0002
    {16, 476, 359, 89, 77, 58.593, 56.4974}, // lv1-2_logstacker_twigs_three_c_0003
    {15, 979, 882, 229, 111, -114.5006, 51.4716}, // lv1-2_logstacker_d_idle_with_legs_0001
    {11, 1818, 733, 226, 112, -112.4686, 51.5128}, // lv1-2_logstacker_d_idle_with_legs_0002_1
    {11, 1818, 1073, 227, 111, -113.5007, 51.4945}, // lv1-2_logstacker_d_idle_with_legs_0003_0
    {7, 1923, 1826, 123, 118, -55.9781, 107.26}, // lv1-2_ladybug_fast_0001
    {15, 1913, 1773, 119, 117, -62.9774, 105.2585}, // lv1-2_ladybug_fast_0002
    {16, 360, 345, 114, 112, -54.9991, 99.2601}, // lv1-2_ladybug_fast_0003
    {16, 0, 290, 124, 106, -58.9963, 94.263}, // lv1-2_ladybug_fast_0004
    {16, 1939, 570, 107, 109, -48.9701, 97.2606}, // lv1-2_ladybug_fast_0005
    {12, 1390, 704, 117, 118, -55.9967, 106.2625}, // lv1-2_ladybug_fast_0006
    {16, 1891, 115, 121, 111, -56.9956, 98.2563}, // lv1-2_ladybug_fast_0007
    {1, 539, 1713, 132, 127, -64.9994, 116.2613}, // lv1-2_ladybug_fast_0008
    {8, 764, 1562, 125, 116, -56.9781, 107.219}, // lv1-2_ladybug_fast_bounce_0001
    {12, 1390, 824, 120, 115, -61.9858, 105.218}, // lv1-2_ladybug_fast_bounce_0002
    {16, 1319, 94, 113, 111, -53.9818, 99.2189}, // lv1-2_ladybug_fast_bounce_0003
    {16, 0, 180, 122, 108, -58.9975, 94.1968}, // lv1-2_ladybug_fast_bounce_0004
    {16, 1714, 615, 106, 107, -47.9936, 97.2197}, // lv1-2_ladybug_fast_bounce_0005
    {16, 1881, 228, 115, 116, -53.9967, 104.2344}, // lv1-2_ladybug_fast_bounce_0006
    {16, 162, 179, 121, 109, -56.9969, 98.2404}, // lv1-2_ladybug_fast_bounce_0007
    {11, 1908, 0, 133, 122, -65.9994, 116.2706}, // lv1-2_ladybug_fast_bounce_0008
    {16, 0, 517, 110, 118, -53.9913, 107.26}, // lv1-2_ladybug_slow_0001
    {16, 1775, 0, 114, 120, -60.0242, 108.2211}, // lv1-2_ladybug_slow_0002
    {16, 1655, 0, 118, 116, -60.977, 104.2641}, // lv1-2_ladybug_slow_0003
    {16, 126, 290, 115, 114, -56.9748, 102.2581}, // lv1-2_ladybug_slow_0004
    {16, 1266, 445, 111, 108, -53.973, 95.2625}, // lv1-2_ladybug_slow_0005
    {16, 1313, 232, 120, 103, -56.9982, 91.2629}, // lv1-2_ladybug_slow_0006
    {16, 649, 215, 121, 108, -55.9943, 94.263}, // lv1-2_ladybug_slow_0007
    {16, 1838, 460, 109, 108, -46.0027, 95.2557}, // lv1-2_ladybug_slow_0008
    {9, 1943, 417, 102, 109, -43.9883, 97.2606}, // lv1-2_ladybug_slow_0009
    {16, 232, 409, 109, 117, -45.9673, 104.214}, // lv1-2_ladybug_slow_0010
    {3, 614, 1913, 104, 118, -45.007, 106.2643}, // lv1-2_ladybug_slow_0011
    {16, 1637, 353, 111, 110, -50.9978, 99.2588}, // lv1-2_ladybug_slow_0012
    {16, 1180, 315, 115, 106, -56.9829, 93.2557}, // lv1-2_ladybug_slow_0013
    {10, 735, 276, 117, 125, -56.974, 113.265}, // lv1-2_ladybug_slow_0014
    {15, 1936, 1515, 108, 129, -50.9928, 118.2661}, // lv1-2_ladybug_slow_0015
    {16, 1772, 122, 107, 125, -50.9897, 112.2584}, // lv1-2_ladybug_slow_0016
    {16, 1763, 249, 108, 114, -53.9926, 105.219}, // lv1-2_ladybug_slow_bounce_0001
    {16, 731, 94, 112, 119, -59.9993, 108.2366}, // lv1-2_ladybug_slow_bounce_0002
    {16, 324, 178, 116, 114, -60.9788, 104.2222}, // lv1-2_ladybug_slow_bounce_0003
    {16, 1198, 202, 113, 111, -56.9766, 100.2617}, // lv1-2_ladybug_slow_bounce_0004
    {16, 1379, 490, 111, 108, -53.9748, 96.2209}, // lv1-2_ladybug_slow_bounce_0005
    {16, 956, 94, 122, 106, -58.9991, 93.2345}, // lv1-2_ladybug_slow_bounce_0006
    {16, 772, 216, 121, 106, -57.9969, 92.1968}, // lv1-2_ladybug_slow_bounce_0007
    {16, 1605, 615, 107, 107, -45.9763, 95.2594}, // lv1-2_ladybug_slow_bounce_0008
    {16, 1822, 676, 104, 109, -45.9694, 99.2197}, // lv1-2_ladybug_slow_bounce_0009
    {16, 1652, 238, 109, 113, -47.9763, 103.2631}, // lv1-2_ladybug_slow_bounce_0010
    {16, 1414, 371, 104, 117, -47.0085, 105.236}, // lv1-2_ladybug_slow_bounce_0011
    {16, 1155, 423, 109, 110, -50.9903, 99.2434}, // lv1-2_ladybug_slow_bounce_0012
    {16, 1297, 337, 115, 106, -58.9849, 95.2607}, // lv1-2_ladybug_slow_bounce_0013
    {16, 1538, 0, 115, 120, -57.0007, 113.239}, // lv1-2_ladybug_slow_bounce_0014
    {16, 540, 95, 107, 124, -50.9817, 118.2714}, // lv1-2_ladybug_slow_bounce_0015
    {16, 845, 94, 109, 120, -52.991, 110.2185}, // lv1-2_ladybug_slow_bounce_0016
    {16, 1527, 332, 108, 114, -53.9919, 105.2226}, // lv1-2_ladybug_slow_bounce_pink_0001
    {16, 0, 398, 112, 117, -59.9988, 106.2342}, // lv1-2_ladybug_slow_bounce_pink_0002
    {16, 114, 406, 116, 112, -60.978, 102.2221}, // lv1-2_ladybug_slow_bounce_pink_0003
    {16, 1065, 207, 113, 111, -56.9758, 100.2614}, // lv1-2_ladybug_slow_bounce_pink_0004
    {16, 1492, 588, 111, 106, -53.9739, 94.2153}, // lv1-2_ladybug_slow_bounce_pink_0005
    {16, 1528, 122, 120, 104, -56.9987, 91.2344}, // lv1-2_ladybug_slow_bounce_pink_0006
    {16, 1198, 94, 119, 106, -55.9955, 92.1967}, // lv1-2_ladybug_slow_bounce_pink_0007
    {16, 1928, 681, 107, 105, -46.0032, 93.2591}, // lv1-2_ladybug_slow_bounce_pink_0008
    {16, 772, 324, 102, 107, -43.9682, 97.2196}, // lv1-2_ladybug_slow_bounce_pink_0009
    {16, 1873, 346, 107, 112, -45.975, 102.2672}, // lv1-2_ladybug_slow_bounce_pink_0010
    {16, 1609, 465, 102, 116, -45.0077, 104.2334}, // lv1-2_ladybug_slow_bounce_pink_0011
    {16, 1713, 505, 109, 108, -50.9983, 97.2481}, // lv1-2_ladybug_slow_bounce_pink_0012
    {16, 1824, 570, 113, 104, -56.9839, 93.2604}, // lv1-2_ladybug_slow_bounce_pink_0013
    {16, 1655, 118, 115, 118, -56.9993, 111.2389}, // lv1-2_ladybug_slow_bounce_pink_0014
    {16, 442, 221, 107, 122, -50.9936, 116.2697}, // lv1-2_ladybug_slow_bounce_pink_0015
    {16, 956, 202, 107, 120, -50.9903, 110.2184}, // lv1-2_ladybug_slow_bounce_pink_0016
    {16, 1044, 459, 83, 81, -40.9982, 43.0008}, // blue_spiker_0001
    {15, 1908, 1103, 87, 83, -43.9991, 41.9981}, // blue_spiker_0002
    {5, 1896, 451, 89, 90, -43.9975, 44.0}, // blue_spiker_0003
    {15, 872, 1213, 84, 85, -41.9868, 41.0006}, // blue_spiker_0004
    {16, 1129, 535, 81, 83, -40.9991, 40.9965}, // blue_spiker_0005
    {6, 1963, 993, 82, 82, -39.9964, 43.0155}, // blue_spiker_0006
    {16, 1212, 555, 83, 81, -40.9982, 43.0008}, // pink_spiker_0001
    {9, 1259, 443, 87, 87, -43.9991, 43.9981}, // pink_spiker_0002
    {8, 1953, 385, 89, 90, -43.9975, 44.0}, // pink_spiker_0003
    {16, 1949, 460, 84, 84, -41.9868, 41.0006}, // pink_spiker_0004
    {16, 1297, 600, 81, 83, -40.9991, 40.9965}, // pink_spiker_0005
    {6, 1963, 1077, 82, 82, -39.9964, 43.0155}, // pink_spiker_0006
    {12, 1921, 381, 125, 121, -70.5, 58.5}, // cigar_fire_bullet_0001
    {15, 1926, 978, 120, 123, -68.5, 56.5}, // cigar_fire_bullet_0002
    {11, 1908, 124, 131, 123, -66.5, 55.5}, // cigar_fire_bullet_0003
    {15, 792, 1719, 131, 118, -63.5, 53.5}, // cigar_fire_bullet_0004
    {1, 539, 1580, 130, 131, -63.5, 65.5}, // cigar_fire_bullet_0005
    {12, 1921, 504, 125, 119, -57.5, 63.5}, // cigar_fire_bullet_0006
    {11, 1908, 249, 129, 123, -60.5, 64.5}, // cigar_fire_bullet_0007
    {8, 764, 1435, 128, 125, -63.5, 66.5}, // cigar_fire_bullet_0008
    {0, 1919, 1894, 125, 118, -60.5, 63.5}, // cigar_fire_bullet_0009
    {16, 1891, 0, 119, 113, -60.5, 58.5}, // cigar_fire_bullet_0010
    {16, 1080, 94, 116, 111, -59.5, 55.5}, // cigar_fire_bullet_0011
    {16, 243, 294, 115, 113, -57.5, 58.5}, // cigar_fire_bullet_0012
    {16, 112, 520, 115, 110, -56.5, 56.5}, // cigar_fire_bullet_0013
    {15, 1932, 868, 113, 108, -56.5, 57.5}, // cigar_fire_bullet_0014
    {16, 1528, 228, 122, 102, -68.5, 59.5}, // cigar_fire_bullet_0015
    {15, 1913, 1657, 124, 114, -69.5, 61.5}, // cigar_fire_bullet_0016
    {12, 1136, 339, 38, 37, -15.0003, 26.5147}, // lv1-2_butterfy_pink_small_p2_0001
    {1, 2007, 1436, 39, 40, -16.9987, 25.5422}, // lv1-2_butterfy_pink_small_p2_0002
    {14, 1435, 1199, 38, 43, -14.9952, 22.5032}, // lv1-2_butterfy_pink_small_p2_0003
    {7, 2011, 1946, 35, 39, -14.001, 11.4789}, // lv1-2_butterfy_pink_small_p2_0004
    {11, 349, 1466, 40, 34, -18.0009, 17.4873}, // lv1-2_butterfy_pink_small_p2_0005
    {14, 1435, 1283, 38, 39, -18.0223, 25.5071}, // lv1-2_butterfy_pink_small_p2_0006
    {10, 1320, 1520, 37, 38, -12.0084, 25.5131}, // lv1-2_butterfy_purple_small_p2_0001
    {7, 245, 2005, 38, 41, -13.9962, 24.5413}, // lv1-2_butterfy_purple_small_p2_0002
    {9, 845, 2002, 38, 44, -11.9999, 21.4984}, // lv1-2_butterfy_purple_small_p2_0003
    {7, 285, 2005, 34, 41, -11.0085, 10.4768}, // lv1-2_butterfy_purple_small_p2_0004
    {1, 2007, 1517, 38, 35, -15.0053, 16.4726}, // lv1-2_butterfy_purple_small_p2_0005
    {9, 921, 2006, 37, 40, -14.9665, 24.5021}, // lv1-2_butterfy_purple_small_p2_0006
    {10, 1320, 1438, 37, 39, -13.9984, 25.5131}, // lv1-2_butterfy_yellow_small_p2_0001
    {7, 203, 2005, 40, 41, -15.9975, 24.5097}, // lv1-2_butterfy_yellow_small_p2_0002
    {9, 803, 2002, 40, 44, -14.9938, 21.4984}, // lv1-2_butterfy_yellow_small_p2_0003
    {7, 321, 2005, 34, 41, -12.999, 10.4768}, // lv1-2_butterfy_yellow_small_p2_0004
    {1, 2007, 1554, 38, 35, -16.9997, 16.4803}, // lv1-2_butterfy_yellow_small_p2_0005
    {9, 960, 2006, 37, 40, -17.021, 24.5021}, // lv1-2_butterfy_yellow_small_p2_0006
    {0, 2021, 456, 25, 47, -16.9912, 26.4813}, // lv1-2_butterfy_pink_small_p3_0001
    {5, 2013, 965, 33, 50, -20.0345, 26.5042}, // lv1-2_butterfy_pink_small_p3_0002
    {1, 2007, 1333, 39, 50, -24.0009, 24.5113}, // lv1-2_butterfy_pink_small_p3_0003
    {12, 739, 342, 28, 49, -16.0241, 23.5228}, // lv1-2_butterfy_pink_small_p3_0004
    {9, 969, 949, 31, 44, -18.0179, 22.4915}, // lv1-2_butterfy_pink_small_p3_0005
    {15, 1492, 1841, 27, 47, -18.0398, 26.4998}, // lv1-2_butterfy_pink_small_p3_0006
    {0, 1796, 1370, 24, 49, -14.0109, 25.4782}, // lv1-2_butterfy_purple_small_p3_0001
    {16, 2014, 0, 32, 51, -17.0042, 25.5}, // lv1-2_butterfy_purple_small_p3_0002
    {1, 2007, 1280, 39, 51, -22.0073, 23.4944}, // lv1-2_butterfy_purple_small_p3_0003
    {12, 309, 1373, 27, 50, -13.0231, 22.4861}, // lv1-2_butterfy_purple_small_p3_0004
    {11, 780, 1687, 30, 46, -15.0, 22.4874}, // lv1-2_butterfy_purple_small_p3_0005
    {14, 2020, 383, 26, 48, -15.0317, 25.5044}, // lv1-2_butterfy_purple_small_p3_0006
    {0, 1796, 1421, 24, 48, -15.99, 25.4782}, // lv1-2_butterfy_yellow_small_p3_0001
    {16, 2014, 53, 32, 51, -19.0334, 25.5}, // lv1-2_butterfy_yellow_small_p3_0002
    {14, 1435, 1146, 38, 51, -22.9997, 23.4944}, // lv1-2_butterfy_yellow_small_p3_0003
    {12, 739, 393, 27, 50, -15.0225, 22.4861}, // lv1-2_butterfy_yellow_small_p3_0004
    {11, 780, 1735, 30, 45, -17.0169, 21.4874}, // lv1-2_butterfy_yellow_small_p3_0005
    {12, 1921, 323, 26, 49, -17.0385, 25.5044}, // lv1-2_butterfy_yellow_small_p3_0006
    {9, 885, 2002, 34, 44, -17.0, 26.505}, // lv1-2_butterfy_pink_small_p4_0001
    {9, 760, 2002, 41, 44, -20.9968, 23.5035}, // lv1-2_butterfy_pink_small_p4_0002
    {3, 1995, 1383, 51, 42, -27.0139, 25.5149}, // lv1-2_butterfy_pink_small_p4_0003
    {10, 1320, 1479, 37, 39, -20.9815, 22.5037}, // lv1-2_butterfy_pink_small_p4_0004
    {14, 121, 2010, 43, 36, -24.0081, 21.5134}, // lv1-2_butterfy_pink_small_p4_0005
    {15, 1375, 1408, 42, 37, -23.018, 21.5382}, // lv1-2_butterfy_pink_small_p4_0006
    {5, 2013, 1017, 33, 45, -13.9897, 25.531}, // lv1-2_butterfy_purple_small_p4_0001
    {11, 349, 1419, 40, 45, -17.9976, 22.4983}, // lv1-2_butterfy_purple_small_p4_0002
    {13, 563, 1793, 50, 43, -24.9753, 24.5034}, // lv1-2_butterfy_purple_small_p4_0003
    {4, 2010, 588, 36, 41, -17.9753, 21.5283}, // lv1-2_butterfy_purple_small_p4_0004
    {14, 1435, 1244, 42, 37, -21.0, 20.5075}, // lv1-2_butterfy_purple_small_p4_0005
    {14, 1427, 1644, 41, 38, -19.9983, 20.5284}, // lv1-2_butterfy_purple_small_p4_0006
    {5, 2013, 1064, 33, 45, -15.9979, 25.531}, // lv1-2_butterfy_yellow_small_p4_0001
    {11, 349, 1371, 40, 46, -19.9958, 23.5}, // lv1-2_butterfy_yellow_small_p4_0002
    {13, 563, 1838, 50, 43, -27.0139, 24.5034}, // lv1-2_butterfy_yellow_small_p4_0003
    {4, 2010, 631, 36, 40, -19.9804, 21.5283}, // lv1-2_butterfy_yellow_small_p4_0004
    {12, 1985, 625, 43, 37, -23.0066, 20.5075}, // lv1-2_butterfy_yellow_small_p4_0005
    {15, 1375, 1368, 41, 38, -22.0167, 20.5284}, // lv1-2_butterfy_yellow_small_p4_0006
    {14, 2017, 759, 29, 48, -11.007, 24.4763}, // lv1-2_butterfy_pink_small_p1_0001
    {11, 780, 1782, 30, 45, -12.991, 23.4879}, // lv1-2_butterfy_pink_small_p1_0002
    {0, 893, 1956, 47, 44, -22.01, 24.4989}, // lv1-2_butterfy_pink_small_p1_0003
    {14, 2020, 433, 26, 38, -15.0132, 19.4825}, // lv1-2_butterfy_pink_small_p1_0004
    {7, 2011, 1987, 35, 36, -18.002, 19.4923}, // lv1-2_butterfy_pink_small_p1_0005
    {11, 391, 877, 33, 45, -14.9985, 24.5062}, // lv1-2_butterfy_pink_small_p1_0006
    {13, 729, 1997, 26, 49, -7.9968, 23.5228}, // lv1-2_butterfy_purple_small_p1_0001
    {14, 2017, 809, 29, 46, -9.9701, 22.4985}, // lv1-2_butterfy_purple_small_p1_0002
    {11, 2000, 1612, 46, 45, -18.9758, 23.5183}, // lv1-2_butterfy_purple_small_p1_0003
    {0, 1796, 1471, 24, 40, -12.0, 18.5029}, // lv1-2_butterfy_purple_small_p1_0004
    {0, 903, 1611, 34, 37, -14.992, 18.4895}, // lv1-2_butterfy_purple_small_p1_0005
    {9, 969, 901, 31, 46, -12.0144, 23.5015}, // lv1-2_butterfy_purple_small_p1_0006
    {13, 757, 1997, 26, 49, -10.0047, 23.5228}, // lv1-2_butterfy_yellow_small_p1_0001
    {14, 2017, 857, 29, 46, -11.9884, 22.4985}, // lv1-2_butterfy_yellow_small_p1_0002
    {11, 2000, 1659, 46, 45, -21.0092, 23.5268}, // lv1-2_butterfy_yellow_small_p1_0003
    {0, 1796, 1513, 24, 39, -14.0109, 18.5016}, // lv1-2_butterfy_yellow_small_p1_0004
    {10, 823, 403, 34, 37, -17.0, 18.4895}, // lv1-2_butterfy_yellow_small_p1_0005
    {9, 969, 852, 31, 47, -13.9977, 24.5015}, // lv1-2_butterfy_yellow_small_p1_0006
    {8, 1270, 321, 124, 145, -57.9952, 107.5358}, // lobber_fx_b_0001
    {5, 1393, 1124, 96, 70, -53.022, 120.6438}, // lobber_fx_b_0002
    {11, 838, 471, 99, 302, -57.9932, 128.4902}, // lobber_fx_b_0003
    {11, 912, 1973, 114, 72, -59.9982, 134.6792}, // lobber_fx_b_0004
    {5, 1165, 1124, 124, 69, -62.9896, 139.7194}, // lobber_fx_b_0005
    {11, 780, 1973, 130, 73, -65.9761, 144.6915}, // lobber_fx_b_0006
    {12, 1390, 941, 138, 64, -71.0022, 144.7524}, // lobber_fx_b_0007
    {15, 1145, 1976, 140, 70, -72.9774, 151.7402}, // lobber_fx_b_0008
    {15, 1287, 1976, 142, 68, -72.001, 153.7532}, // lobber_fx_b_0009
    {8, 514, 744, 134, 61, -73.0157, 155.7934}, // lobber_fx_b_0010
    {7, 0, 2005, 201, 41, -106.5045, 12.468}, // lv1-2_logstacker_spark_0001
    {4, 959, 1717, 237, 52, -120.5012, 9.4528}, // lv1-2_logstacker_spark_0002
    {6, 228, 1979, 271, 66, -142.5039, 6.455}, // lv1-2_logstacker_spark_0003
    {6, 981, 1971, 284, 75, -148.504, 9.5094}, // lv1-2_logstacker_spark_0004
    {0, 0, 1956, 290, 81, -152.5039, 7.4408}, // lv1-2_logstacker_spark_0005
    {8, 0, 1957, 298, 86, -153.5025, 11.4867}, // lv1-2_logstacker_spark_0006
    {3, 1118, 1896, 260, 145, -102.4591, 99.529}, // lv1-2_logstacker_explode_0001
    {5, 586, 1197, 334, 85, -167.5002, 20.4546}, // lv1-2_logstacker_explode_0002
    {5, 0, 1938, 369, 105, -181.4983, 32.4862}, // lv1-2_logstacker_explode_0003
    {10, 0, 1236, 375, 130, -184.4745, 52.4787}, // lv1-2_logstacker_explode_0004
    {3, 721, 1896, 395, 145, -199.4758, 61.4964}, // lv1-2_logstacker_explode_0005
    {10, 797, 1861, 398, 159, -202.4762, 69.4945}, // lv1-2_logstacker_explode_0006
    {2, 0, 1876, 405, 167, -208.4731, 76.4926}, // lv1-2_logstacker_explode_0007
    {8, 879, 321, 389, 172, -188.4856, 79.4942}, // lv1-2_logstacker_explode_0008
    {10, 0, 1861, 393, 178, -190.4992, 81.507}, // lv1-2_logstacker_explode_0009
    {3, 1386, 1863, 392, 181, -188.5194, 84.5213}, // lv1-2_logstacker_explode_0010
    {2, 1422, 1866, 397, 179, -190.4871, 84.5301}, // lv1-2_logstacker_explode_0011
    {1, 1621, 1111, 401, 167, -189.4958, 93.4815}, // lv1-2_logstacker_explode_0012
    {10, 395, 1861, 400, 167, -190.522, 93.5086}, // lv1-2_logstacker_explode_0013
    {9, 489, 1376, 398, 160, -189.4964, 97.486}, // lv1-2_logstacker_explode_0014
    {5, 371, 1938, 348, 103, -149.4898, 98.5223}, // lv1-2_logstacker_explode_0015
    {0, 838, 827, 70, 67, -33.0, 34.5}, // cigar_fire_bullet_trail_0001
    {16, 343, 459, 79, 77, -39.0, 37.5}, // cigar_fire_bullet_trail_0002
    {16, 649, 405, 80, 79, -41.0, 39.5}, // cigar_fire_bullet_trail_0003
    {15, 1963, 757, 82, 82, -41.0, 41.5}, // cigar_fire_bullet_trail_0004
    {9, 1348, 443, 86, 84, -43.0, 40.5}, // cigar_fire_bullet_trail_0005
    {15, 1289, 1368, 84, 83, -41.0, 40.5}, // cigar_fire_bullet_trail_0006
    {16, 567, 405, 80, 83, -41.0, 39.5}, // cigar_fire_bullet_trail_0007
    {7, 412, 545, 74, 77, -37.0, 36.5}, // cigar_fire_bullet_trail_0008
    {4, 724, 542, 73, 69, -35.0, 32.5}, // cigar_fire_bullet_trail_0009
    {3, 670, 630, 61, 60, -32.0, 29.5}, // cigar_fire_bullet_trail_0010
    {14, 1965, 1642, 55, 53, -30.0, 26.5}, // cigar_fire_bullet_trail_0011
    {3, 1995, 1227, 51, 50, -26.0, 25.5}, // cigar_fire_bullet_trail_0012
    {13, 1419, 532, 43, 45, -17.0, 21.5}, // cigar_fire_bullet_trail_0013
    {1, 2007, 1478, 39, 37, -16.0, 18.5}, // cigar_fire_bullet_trail_0014
    {12, 739, 445, 28, 29, -11.0, 18.5}, // cigar_fire_bullet_trail_0015
    {15, 557, 1559, 55, 78, -27.4852, 35.9967}, // lv1-2_logstacker_piece_one_a_0001
    {15, 86, 1989, 73, 57, -40.5079, 23.9855}, // lv1-2_logstacker_piece_one_a_0002
    {8, 1100, 1992, 84, 53, -43.5026, 25.0238}, // lv1-2_logstacker_piece_one_a_0003
    {5, 1165, 717, 64, 77, -33.5034, 32.9831}, // lv1-2_logstacker_piece_one_a_0004
    {15, 1994, 0, 52, 72, -29.48, 31.9938}, // lv1-2_logstacker_piece_one_a_0005
    {2, 1490, 642, 75, 44, -33.4811, 15.9859}, // lv1-2_logstacker_piece_one_a_0006
    {0, 838, 954, 68, 56, -33.4967, 26.9973}, // lv1-2_logstacker_piece_one_a_0007
    {13, 1990, 140, 55, 79, -19.4759, 40.9982}, // lv1-2_logstacker_piece_one_a_0008
    {11, 1293, 1970, 55, 76, -27.4852, 35.9967}, // lv1-2_logstacker_piece_one_b_0001
    {4, 1260, 999, 76, 55, -42.5079, 23.9855}, // lv1-2_logstacker_piece_one_b_0002
    {15, 0, 1989, 84, 55, -43.5026, 27.0238}, // lv1-2_logstacker_piece_one_b_0003
    {5, 1165, 796, 64, 77, -33.5034, 32.9831}, // lv1-2_logstacker_piece_one_b_0004
    {15, 1994, 74, 52, 72, -29.48, 31.9938}, // lv1-2_logstacker_piece_one_b_0005
    {9, 889, 1424, 77, 45, -35.4811, 15.9859}, // lv1-2_logstacker_piece_one_b_0006
    {0, 838, 1012, 68, 56, -33.4967, 26.9973}, // lv1-2_logstacker_piece_one_b_0007
    {2, 1365, 1918, 55, 80, -19.4759, 41.9982}, // lv1-2_logstacker_piece_one_b_0008
    {13, 1990, 463, 55, 77, -27.4852, 35.9967}, // lv1-2_logstacker_piece_one_c_0001
    {6, 1813, 488, 73, 57, -40.5079, 23.9855}, // lv1-2_logstacker_piece_one_c_0002
    {8, 1186, 1992, 84, 53, -43.5026, 25.0238}, // lv1-2_logstacker_piece_one_c_0003
    {5, 1165, 875, 64, 77, -33.5034, 32.9831}, // lv1-2_logstacker_piece_one_c_0004
    {13, 1993, 1924, 53, 72, -29.48, 31.9938}, // lv1-2_logstacker_piece_one_c_0005
    {15, 1254, 1756, 77, 46, -35.4811, 15.9859}, // lv1-2_logstacker_piece_one_c_0006
    {0, 838, 896, 70, 56, -33.4967, 26.9973}, // lv1-2_logstacker_piece_one_c_0007
    {13, 1990, 221, 55, 79, -19.4759, 40.9982}, // lv1-2_logstacker_piece_one_c_0008
    {13, 1990, 383, 55, 78, -27.4852, 35.9967}, // lv1-2_logstacker_piece_one_d_0001
    {6, 1888, 488, 73, 57, -40.5079, 23.9855}, // lv1-2_logstacker_piece_one_d_0002
    {12, 628, 1992, 86, 53, -45.5026, 25.0238}, // lv1-2_logstacker_piece_one_d_0003
    {5, 1165, 954, 64, 77, -33.5034, 32.9831}, // lv1-2_logstacker_piece_one_d_0004
    {6, 587, 1972, 53, 74, -29.48, 33.9938}, // lv1-2_logstacker_piece_one_d_0005
    {9, 889, 1376, 78, 46, -35.4811, 15.9859}, // lv1-2_logstacker_piece_one_d_0006
    {0, 838, 1070, 68, 56, -33.4967, 26.9973}, // lv1-2_logstacker_piece_one_d_0007
    {13, 1990, 302, 55, 79, -19.4759, 40.9982}, // lv1-2_logstacker_piece_one_d_0008
    {5, 1165, 1092, 53, 30, -30.483, 11.9933}, // lv1-2_logstacker_piece_two_a_0001
    {7, 1503, 1048, 54, 34, -30.4911, 12.9984}, // lv1-2_logstacker_piece_two_a_0002
    {3, 1995, 1427, 51, 42, -27.4811, 18.9682}, // lv1-2_logstacker_piece_two_a_0003
    {2, 601, 637, 55, 49, -29.5019, 20.967}, // lv1-2_logstacker_piece_two_a_0004
    {13, 563, 1997, 54, 49, -31.5333, 22.9775}, // lv1-2_logstacker_piece_two_a_0005
    {9, 592, 2006, 54, 38, -31.4839, 16.9885}, // lv1-2_logstacker_piece_two_a_0006
    {2, 1955, 1198, 52, 27, -29.5103, 7.9657}, // lv1-2_logstacker_piece_two_a_0007
    {7, 1615, 1048, 52, 27, -28.5073, 7.9688}, // lv1-2_logstacker_piece_two_a_0008
    {6, 566, 1149, 53, 30, -30.483, 11.9933}, // lv1-2_logstacker_piece_two_b_0001
    {7, 1559, 1048, 54, 34, -30.4911, 12.9984}, // lv1-2_logstacker_piece_two_b_0002
    {9, 1112, 489, 52, 42, -28.4811, 18.9682}, // lv1-2_logstacker_piece_two_b_0003
    {13, 1993, 1998, 53, 48, -27.5019, 20.967}, // lv1-2_logstacker_piece_two_b_0004
    {13, 675, 1997, 52, 49, -29.5333, 22.9775}, // lv1-2_logstacker_piece_two_b_0005
    {9, 648, 2006, 54, 38, -31.4839, 16.9885}, // lv1-2_logstacker_piece_two_b_0006
    {11, 1292, 1165, 52, 27, -29.5103, 7.9657}, // lv1-2_logstacker_piece_two_b_0007
    {10, 1429, 915, 50, 25, -28.5073, 7.9688}, // lv1-2_logstacker_piece_two_b_0008
    {6, 621, 1149, 53, 30, -30.483, 11.9933}, // lv1-2_logstacker_piece_two_c_0001
    {13, 1990, 542, 54, 34, -30.4911, 12.9984}, // lv1-2_logstacker_piece_two_c_0002
    {9, 1002, 489, 53, 42, -29.4811, 18.9682}, // lv1-2_logstacker_piece_two_c_0003
    {2, 658, 637, 55, 49, -29.5019, 20.967}, // lv1-2_logstacker_piece_two_c_0004
    {8, 1383, 1992, 54, 50, -31.5333, 22.9775}, // lv1-2_logstacker_piece_two_c_0005
    {9, 704, 2006, 54, 38, -31.4839, 16.9885}, // lv1-2_logstacker_piece_two_c_0006
    {13, 563, 1883, 50, 27, -27.5103, 7.9657}, // lv1-2_logstacker_piece_two_c_0007
    {15, 1994, 202, 52, 27, -28.5073, 7.9688}, // lv1-2_logstacker_piece_two_c_0008
    {6, 676, 1149, 53, 30, -30.483, 11.9933}, // lv1-2_logstacker_piece_two_d_0001
    {14, 65, 2010, 54, 34, -30.4911, 12.9984}, // lv1-2_logstacker_piece_two_d_0002
    {9, 1057, 489, 53, 42, -29.4811, 18.9682}, // lv1-2_logstacker_piece_two_d_0003
    {2, 715, 637, 55, 49, -29.5019, 20.967}, // lv1-2_logstacker_piece_two_d_0004
    {13, 619, 1997, 54, 49, -31.5333, 22.9775}, // lv1-2_logstacker_piece_two_d_0005
    {9, 536, 2006, 54, 40, -31.4839, 16.9885}, // lv1-2_logstacker_piece_two_d_0006
    {2, 1996, 2017, 50, 28, -27.5103, 7.9657}, // lv1-2_logstacker_piece_two_d_0007
    {10, 1375, 915, 52, 25, -28.5073, 7.9688}, // lv1-2_logstacker_piece_two_d_0008
    {0, 1822, 1894, 86, 38, -49.5098, 20.0079}, // lv1-2_logstacker_piece_three_a_0001
    {3, 670, 943, 61, 38, -23.5139, 16.0047}, // lv1-2_logstacker_piece_three_a_0002
    {6, 486, 1924, 60, 46, -25.5032, 20.0079}, // lv1-2_logstacker_piece_three_a_0003
    {3, 670, 747, 61, 50, -28.5147, 21.003}, // lv1-2_logstacker_piece_three_a_0004
    {6, 1963, 488, 62, 57, -32.4926, 30.0005}, // lv1-2_logstacker_piece_three_a_0005
    {12, 1921, 625, 62, 37, -28.4953, 18.9765}, // lv1-2_logstacker_piece_three_a_0006
    {0, 1834, 771, 60, 22, -25.4914, 6.9584}, // lv1-2_logstacker_piece_three_a_0007
    {7, 1664, 2020, 60, 26, -25.5041, 12.0174}, // lv1-2_logstacker_piece_three_a_0008
    {14, 1247, 1644, 88, 38, -49.5098, 20.0079}, // lv1-2_logstacker_piece_three_b_0001
    {3, 670, 983, 60, 38, -24.5139, 16.0047}, // lv1-2_logstacker_piece_three_b_0002
    {3, 670, 847, 60, 46, -25.5032, 20.0079}, // lv1-2_logstacker_piece_three_b_0003
    {3, 670, 692, 61, 53, -28.5147, 23.003}, // lv1-2_logstacker_piece_three_b_0004
    {11, 428, 411, 62, 57, -32.4926, 30.0005}, // lv1-2_logstacker_piece_three_b_0005
    {3, 670, 1063, 61, 37, -28.4953, 18.9765}, // lv1-2_logstacker_piece_three_b_0006
    {0, 1896, 771, 58, 22, -25.4914, 6.9584}, // lv1-2_logstacker_piece_three_b_0007
    {7, 1726, 2020, 60, 26, -25.5041, 12.0174}, // lv1-2_logstacker_piece_three_b_0008
    {14, 1337, 1644, 88, 38, -49.5098, 20.0079}, // lv1-2_logstacker_piece_three_c_0001
    {5, 1987, 505, 58, 38, -22.5139, 16.0047}, // lv1-2_logstacker_piece_three_c_0002
    {3, 670, 895, 60, 46, -25.5032, 20.0079}, // lv1-2_logstacker_piece_three_c_0003
    {5, 1987, 451, 59, 52, -28.5147, 23.003}, // lv1-2_logstacker_piece_three_c_0004
    {5, 1165, 1033, 62, 57, -32.4926, 30.0005}, // lv1-2_logstacker_piece_three_c_0005
    {0, 838, 1611, 63, 37, -28.4953, 18.9765}, // lv1-2_logstacker_piece_three_c_0006
    {9, 1985, 528, 61, 24, -26.4914, 6.9584}, // lv1-2_logstacker_piece_three_c_0007
    {7, 1788, 2020, 60, 26, -25.5041, 12.0174}, // lv1-2_logstacker_piece_three_c_0008
    {2, 650, 1876, 86, 38, -49.5098, 20.0079}, // lv1-2_logstacker_piece_three_d_0001
    {3, 670, 1023, 60, 38, -22.5139, 16.0047}, // lv1-2_logstacker_piece_three_d_0002
    {3, 670, 799, 61, 46, -26.5032, 20.0079}, // lv1-2_logstacker_piece_three_d_0003
    {6, 1130, 601, 59, 52, -28.5147, 23.003}, // lv1-2_logstacker_piece_three_d_0004
    {14, 1982, 1140, 63, 56, -33.4926, 30.0005}, // lv1-2_logstacker_piece_three_d_0005
    {14, 0, 2010, 63, 36, -28.4953, 17.9765}, // lv1-2_logstacker_piece_three_d_0006
    {4, 1499, 588, 60, 23, -25.4914, 6.9584}, // lv1-2_logstacker_piece_three_d_0007
    {7, 1850, 2020, 60, 26, -25.5041, 12.0174}, // lv1-2_logstacker_piece_three_d_0008
    {11, 2000, 1562, 46, 48, -22.5006, 24.0}, // lv1-2_logstacker_piece_four_a_0001
    {12, 670, 1278, 48, 47, -24.5237, 20.9721}, // lv1-2_logstacker_piece_four_a_0002
    {15, 1994, 148, 52, 52, -26.5164, 26.0}, // lv1-2_logstacker_piece_four_a_0003
    {11, 1350, 1987, 54, 55, -25.4906, 25.9985}, // lv1-2_logstacker_piece_four_a_0004
    {11, 1462, 1987, 53, 55, -27.5179, 28.9781}, // lv1-2_logstacker_piece_four_a_0005
    {12, 670, 1128, 48, 48, -22.4985, 21.9989}, // lv1-2_logstacker_piece_four_a_0006
    {2, 1567, 642, 49, 44, -24.5, 18.9934}, // lv1-2_logstacker_piece_four_a_0007
    {3, 670, 1245, 49, 42, -22.4711, 18.9977}, // lv1-2_logstacker_piece_four_a_0008
    {12, 670, 1178, 48, 48, -24.5006, 24.0}, // lv1-2_logstacker_piece_four_ba_0001
    {12, 670, 1077, 48, 49, -22.5237, 22.9721}, // lv1-2_logstacker_piece_four_ba_0002
    {3, 1995, 1279, 51, 50, -25.5164, 24.0}, // lv1-2_logstacker_piece_four_ba_0003
    {8, 1272, 1992, 54, 53, -25.4906, 23.9985}, // lv1-2_logstacker_piece_four_ba_0004
    {11, 1517, 1987, 53, 55, -27.5179, 28.9781}, // lv1-2_logstacker_piece_four_ba_0005
    {2, 1996, 1917, 50, 48, -24.4985, 21.9989}, // lv1-2_logstacker_piece_four_ba_0006
    {2, 1618, 642, 48, 44, -23.5, 18.9934}, // lv1-2_logstacker_piece_four_ba_0007
    {2, 1365, 2000, 49, 46, -22.4711, 20.9977}, // lv1-2_logstacker_piece_four_ba_0008
    {3, 1995, 1331, 51, 50, -25.5164, 24.0}, // lv1-2_logstacker_piece_four_c_0003
    {13, 1419, 475, 55, 55, -26.4906, 25.9985}, // lv1-2_logstacker_piece_four_c_0004
    {11, 1572, 1987, 53, 55, -27.5179, 28.9781}, // lv1-2_logstacker_piece_four_c_0005
    {2, 1996, 1967, 50, 48, -24.4985, 21.9989}, // lv1-2_logstacker_piece_four_c_0006
    {3, 670, 1198, 49, 45, -24.5, 19.9934}, // lv1-2_logstacker_piece_four_c_0007
    {3, 670, 1102, 49, 46, -22.4711, 20.9977}, // lv1-2_logstacker_piece_four_c_0008
    {12, 670, 1228, 48, 48, -24.5006, 24.0}, // lv1-2_logstacker_piece_four_d_0001
    {2, 1996, 1866, 50, 49, -24.5237, 22.9721}, // lv1-2_logstacker_piece_four_d_0002
    {8, 1328, 1992, 53, 51, -27.5164, 25.0}, // lv1-2_logstacker_piece_four_d_0003
    {11, 1406, 1987, 54, 55, -25.4906, 25.9985}, // lv1-2_logstacker_piece_four_d_0004
    {6, 1130, 655, 55, 55, -29.5179, 28.9781}, // lv1-2_logstacker_piece_four_d_0005
    {13, 563, 1743, 50, 48, -24.4985, 21.9989}, // lv1-2_logstacker_piece_four_d_0006
    {0, 893, 2002, 47, 44, -22.5, 18.9934}, // lv1-2_logstacker_piece_four_d_0007
    {3, 670, 1150, 49, 46, -22.4711, 20.9977}, // lv1-2_logstacker_piece_four_d_0008
    {14, 1965, 1468, 81, 85, -41.5019, 42.0005}, // lv1-2_logstacker_piece_five_a_0001
    {4, 1260, 751, 78, 81, -39.5174, 41.0078}, // lv1-2_logstacker_piece_five_a_0002
    {5, 1667, 1124, 74, 71, -35.4969, 34.9852}, // lv1-2_logstacker_piece_five_a_0003
    {12, 224, 1373, 83, 63, -40.474, 31.0184}, // lv1-2_logstacker_piece_five_a_0004
    {5, 1579, 1124, 86, 70, -45.4783, 31.0047}, // lv1-2_logstacker_piece_five_a_0005
    {16, 476, 438, 86, 77, -45.4868, 37.9981}, // lv1-2_logstacker_piece_five_a_0006
    {7, 980, 1084, 86, 81, -46.4882, 40.0003}, // lv1-2_logstacker_piece_five_a_0007
    {16, 964, 324, 82, 82, -42.4856, 40.9848}, // lv1-2_logstacker_piece_five_a_0008
    {16, 649, 95, 80, 85, -41.5019, 42.0005}, // lv1-2_logstacker_piece_five_b_0001
    {4, 1260, 917, 77, 80, -38.5174, 41.0078}, // lv1-2_logstacker_piece_five_b_0002
    {7, 412, 624, 74, 72, -35.4969, 34.9852}, // lv1-2_logstacker_piece_five_b_0003
    {8, 650, 744, 83, 62, -40.474, 32.0184}, // lv1-2_logstacker_piece_five_b_0004
    {5, 1491, 1124, 86, 71, -45.4783, 31.0047}, // lv1-2_logstacker_piece_five_b_0005
    {16, 647, 325, 88, 78, -46.4868, 36.9981}, // lv1-2_logstacker_piece_five_b_0006
    {10, 735, 403, 86, 81, -46.4882, 40.0003}, // lv1-2_logstacker_piece_five_b_0007
    {16, 876, 405, 82, 82, -42.4856, 40.9848}, // lv1-2_logstacker_piece_five_b_0008
    {6, 1963, 907, 81, 84, -41.5019, 41.0005}, // lv1-2_logstacker_piece_five_c_0001
    {15, 644, 1113, 77, 81, -38.5174, 42.0078}, // lv1-2_logstacker_piece_five_c_0002
    {7, 412, 698, 74, 72, -35.4969, 34.9852}, // lv1-2_logstacker_piece_five_c_0003
    {15, 0, 1536, 83, 64, -40.474, 32.0184}, // lv1-2_logstacker_piece_five_c_0004
    {15, 1431, 1975, 84, 69, -45.4783, 31.0047}, // lv1-2_logstacker_piece_five_c_0005
    {16, 1380, 600, 86, 78, -46.4868, 36.9981}, // lv1-2_logstacker_piece_five_c_0006
    {7, 1923, 1946, 86, 81, -46.4882, 40.0003}, // lv1-2_logstacker_piece_five_c_0007
    {16, 1468, 696, 82, 81, -42.4856, 41.9848}, // lv1-2_logstacker_piece_five_c_0008
    {14, 1965, 1555, 81, 85, -41.5019, 42.0005}, // lv1-2_logstacker_piece_five_d_0001
    {4, 1260, 834, 78, 81, -39.5174, 42.0078}, // lv1-2_logstacker_piece_five_d_0002
    {11, 1217, 1973, 74, 72, -35.4969, 35.9852}, // lv1-2_logstacker_piece_five_d_0003
    {15, 170, 1975, 81, 64, -38.474, 33.0184}, // lv1-2_logstacker_piece_five_d_0004
    {11, 838, 775, 86, 69, -45.4783, 31.0047}, // lv1-2_logstacker_piece_five_d_0005
    {16, 1380, 680, 86, 78, -46.4868, 36.9981}, // lv1-2_logstacker_piece_five_d_0006
    {16, 876, 324, 86, 79, -46.4882, 40.0003}, // lv1-2_logstacker_piece_five_d_0007
    {16, 960, 408, 82, 82, -42.4856, 40.9848}, // lv1-2_logstacker_piece_five_d_0008
    {15, 1497, 1468, 148, 51, -72.0337, 17.976}, // platform_propellor_a_0001
    {8, 811, 1992, 144, 51, -71.9867, 18.0082}, // platform_propellor_a_0002
    {8, 957, 1992, 141, 50, -68.9735, 16.9529}, // platform_propellor_a_0003
    {4, 1198, 1717, 139, 51, -68.0162, 15.9698}, // platform_propellor_a_0004
    {8, 512, 1992, 147, 53, -71.9995, 17.9748}, // platform_propellor_a_0005
    {1, 539, 1842, 137, 50, -68.9995, 16.9903}, // platform_propellor_a_0006
    {2, 0, 637, 141, 49, -71.0005, 15.9611}, // platform_propellor_a_0007
    {8, 661, 1992, 148, 51, -74.012, 17.9804}, // platform_propellor_a_0008
    {2, 143, 637, 140, 48, -67.9993, 13.9952}, // platform_propellor_a_0009
    {5, 1165, 579, 64, 136, -34.5081, 65.4924}, // level_coin_0001
    {11, 1292, 846, 67, 135, -36.4948, 64.4665}, // level_coin_0002
    {10, 377, 1236, 71, 138, -38.5288, 66.4922}, // level_coin_0003
    {4, 1260, 613, 78, 136, -40.5185, 65.4731}, // level_coin_0004
    {16, 1750, 365, 86, 138, -44.5054, 66.4922}, // level_coin_0005
    {16, 1065, 320, 88, 137, -46.5012, 65.4665}, // level_coin_0006
    {16, 1435, 232, 90, 137, -47.5014, 65.4921}, // level_coin_0007
    {16, 1434, 94, 92, 136, -48.4939, 65.5229}, // level_coin_0008
    {9, 1943, 0, 98, 137, -51.5005, 65.4922}, // level_coin_0009
    {16, 551, 221, 94, 136, -49.5129, 65.4933}, // level_coin_0010
    {9, 1943, 139, 92, 136, -47.4937, 65.4922}, // level_coin_0011
    {9, 1943, 277, 89, 138, -46.5264, 66.4985}, // level_coin_0012
    {16, 1520, 448, 87, 138, -45.4775, 66.5049}, // level_coin_0013
    {14, 1965, 1329, 79, 137, -41.5079, 65.4922}, // level_coin_0014
    {13, 1973, 0, 72, 138, -37.501, 66.4922}, // level_coin_0015
    {6, 486, 1786, 68, 136, -35.5005, 64.4921}, // level_coin_0016
    {5, 1896, 0, 143, 151, -69.5233, 78.503}, // level_coin_death_0001
    {2, 1821, 1866, 173, 178, -81.5167, 91.5007}, // level_coin_death_0002
    {13, 1444, 579, 215, 206, -98.4711, 103.4753}, // level_coin_death_0003
    {6, 1805, 1442, 240, 230, -113.5062, 115.5003}, // level_coin_death_0004
    {13, 615, 1374, 273, 311, -117.5053, 157.501}, // generic_lg_explosion_a_0001
    {10, 0, 755, 455, 479, -211.5108, 236.4749}, // generic_lg_explosion_a_0002
    {9, 1580, 1499, 463, 505, -221.5225, 243.4992}, // generic_lg_explosion_a_0003
    {9, 489, 852, 478, 522, -232.4739, 250.499}, // generic_lg_explosion_a_0004
    {9, 0, 522, 483, 542, -237.4745, 259.5227}, // generic_lg_explosion_a_0005
    {8, 0, 563, 512, 555, -256.5002, 264.5018}, // generic_lg_explosion_a_0006
    {8, 0, 0, 509, 561, -252.4994, 267.4989}, // generic_lg_explosion_a_0007
    {7, 980, 512, 521, 570, -258.512, 270.5222}, // generic_lg_explosion_a_0008
    {7, 0, 1424, 534, 579, -264.4916, 277.5132}, // generic_lg_explosion_a_0009
    {3, 1496, 0, 550, 592, -273.4917, 283.4734}, // generic_lg_explosion_a_0010
    {6, 0, 1181, 554, 603, -273.5117, 290.4975}, // generic_lg_explosion_a_0011
    {6, 0, 572, 564, 607, -282.4999, 291.4735}, // generic_lg_explosion_a_0012
    {5, 586, 579, 577, 616, -286.4997, 298.5063}, // generic_lg_explosion_a_0013
    {3, 1447, 603, 579, 622, -286.524, 303.5114}, // generic_lg_explosion_a_0014
    {5, 0, 647, 584, 637, -288.5157, 314.4998}, // generic_lg_explosion_a_0015
    {5, 0, 0, 583, 645, -300.5262, 317.499}, // generic_lg_explosion_a_0016
    {5, 569, 1286, 566, 648, -298.5157, 321.4996}, // generic_lg_explosion_a_0017
    {5, 0, 1286, 567, 650, -296.4777, 319.4826}, // generic_lg_explosion_a_0018
    {7, 0, 778, 487, 644, -306.5277, 319.4996}, // generic_lg_explosion_a_0019
    {7, 489, 545, 489, 620, -307.5196, 311.5006}, // generic_lg_explosion_a_0020
    {15, 1793, 1515, 141, 140, -74.5053, 58.4669}, // generic_lg_explosion_b_0001
    {0, 1796, 1093, 246, 275, -153.5286, 85.4632}, // generic_lg_explosion_b_0002
    {12, 716, 1758, 306, 287, -151.5164, 129.5108}, // generic_lg_explosion_b_0003
    {12, 1542, 323, 377, 339, -187.5, 161.4964}, // generic_lg_explosion_b_0004
    {11, 812, 1607, 407, 364, -194.4967, 168.494}, // generic_lg_explosion_b_0005
    {11, 391, 924, 432, 380, -209.4977, 169.5192}, // generic_lg_explosion_b_0006
    {11, 1362, 402, 443, 399, -216.4994, 186.5214}, // generic_lg_explosion_b_0007
    {10, 1530, 490, 483, 450, -238.518, 215.5066}, // generic_lg_explosion_b_0008
    {10, 0, 276, 475, 477, -242.5258, 232.4993}, // generic_lg_explosion_b_0009
    {10, 1332, 0, 465, 488, -250.4795, 238.4742}, // generic_lg_explosion_b_0010
    {7, 1566, 0, 463, 499, -250.514, 243.4741}, // generic_lg_explosion_b_0011
    {9, 1505, 533, 478, 519, -256.5011, 254.4743}, // generic_lg_explosion_b_0012
    {9, 0, 1066, 487, 530, -262.4795, 258.4982}, // generic_lg_explosion_b_0013
    {9, 1438, 0, 503, 531, -271.5022, 264.4749}, // generic_lg_explosion_b_0014
    {13, 1478, 194, 186, 183, -106.5108, 98.5157}, // generic_lg_explosion_c_0001
    {11, 0, 1607, 368, 437, -204.5084, 196.4974}, // generic_lg_explosion_c_0002
    {1, 1621, 617, 422, 492, -231.48, 240.5235}, // generic_lg_explosion_c_0003
    {9, 522, 295, 478, 555, -276.5327, 271.4744}, // generic_lg_explosion_c_0004
    {4, 1499, 0, 540, 586, -306.51, 286.474}, // generic_lg_explosion_c_0005
    {6, 617, 0, 572, 599, -330.5041, 296.4992}, // generic_lg_explosion_c_0006
    {3, 1386, 1237, 607, 624, -348.504, 307.5239}, // generic_lg_explosion_c_0007
    {2, 1422, 1227, 619, 637, -353.4826, 311.4994}, // generic_lg_explosion_c_0008
    {3, 721, 1237, 663, 657, -380.511, 322.5238}, // generic_lg_explosion_c_0009
    {3, 0, 630, 668, 670, -381.5107, 326.491}, // generic_lg_explosion_c_0010
    {2, 741, 1235, 679, 681, -386.5036, 334.4956}, // generic_lg_explosion_c_0011
    {2, 790, 0, 698, 686, -401.483, 341.4995}, // generic_lg_explosion_c_0012
    {5, 1231, 546, 612, 576, -403.5367, 250.4688}, // generic_lg_explosion_c_0013
    {6, 0, 0, 615, 570, -404.4822, 242.4766}, // generic_lg_explosion_c_0014
    {10, 859, 0, 471, 484, -252.5051, 251.4901}, // generic_lg_explosion_c_0015
    {9, 969, 1040, 483, 500, -255.5014, 262.4864}, // generic_lg_explosion_c_0016
    {9, 1002, 533, 501, 505, -267.4786, 262.4857}, // generic_lg_explosion_c_0017
    {9, 0, 0, 520, 520, -274.5053, 272.4778}, // generic_lg_explosion_c_0018
    {8, 0, 1435, 522, 520, -272.49, 272.5142}, // generic_lg_explosion_c_0019
    {7, 1503, 512, 535, 534, -279.5031, 282.5016}, // generic_lg_explosion_c_0020
    {7, 536, 1167, 552, 546, -289.5153, 288.5015}, // generic_lg_explosion_c_0021
    {7, 412, 0, 560, 543, -289.5023, 294.5067}, // generic_lg_explosion_c_0022
    {6, 566, 601, 562, 546, -291.5145, 300.4805}, // generic_lg_explosion_c_0023
    {5, 1896, 153, 143, 151, -73.0046, 74.9985}, // generic_sm_explosion_a_0001
    {12, 1870, 664, 171, 175, -87.0135, 80.9709}, // generic_sm_explosion_a_0002
    {5, 1845, 754, 186, 209, -96.0006, 90.9682}, // generic_sm_explosion_a_0003
    {10, 1579, 1801, 207, 241, -105.0011, 105.9687}, // generic_sm_explosion_a_0004
    {12, 0, 1189, 222, 249, -111.0081, 111.9971}, // generic_sm_explosion_a_0005
    {6, 1805, 1174, 240, 266, -120.988, 120.0193}, // generic_sm_explosion_a_0006
    {1, 1742, 332, 295, 277, -174.0042, 125.0045}, // generic_sm_explosion_a_0007
    {8, 1771, 808, 264, 291, -134.9847, 131.0192}, // generic_sm_explosion_a_0008
    {13, 898, 1034, 264, 302, -133.0, 131.9873}, // generic_sm_explosion_a_0009
    {13, 636, 0, 279, 326, -142.0177, 138.9864}, // generic_sm_explosion_a_0010
    {13, 621, 688, 284, 344, -141.9995, 144.9707}, // generic_sm_explosion_a_0011
    {13, 322, 688, 297, 331, -150.9839, 143.0014}, // generic_sm_explosion_a_0012
    {13, 308, 1399, 305, 342, -155.9843, 150.969}, // generic_sm_explosion_a_0013
    {13, 0, 1045, 309, 352, -158.0155, 162.9979}, // generic_sm_explosion_a_0014
    {13, 0, 346, 311, 353, -161.0177, 164.0076}, // generic_sm_explosion_a_0015
    {12, 1725, 1393, 319, 350, -165.0117, 165.9957}, // generic_sm_explosion_a_0016
    {12, 1421, 1400, 299, 340, -167.9923, 166.9982}, // generic_sm_explosion_a_0017
    {15, 1649, 1409, 142, 144, -79.0095, 74.9893}, // generic_sm_explosion_b_0001
    {1, 678, 773, 162, 181, -88.0026, 98.0022}, // generic_sm_explosion_b_0002
    {0, 1834, 456, 185, 208, -102.9954, 111.988}, // generic_sm_explosion_b_0003
    {0, 1834, 0, 208, 229, -115.9817, 124.9888}, // generic_sm_explosion_b_0004
    {0, 1822, 1640, 224, 252, -120.9799, 137.9802}, // generic_sm_explosion_b_0005
    {8, 524, 1435, 238, 259, -131.026, 143.008}, // generic_sm_explosion_b_0006
    {13, 1146, 1657, 257, 271, -137.9795, 145.0019}, // generic_sm_explosion_b_0007
    {13, 1194, 0, 266, 279, -144.9803, 151.0022}, // generic_sm_explosion_b_0008
    {13, 0, 1744, 282, 293, -149.0048, 154.9783}, // generic_sm_explosion_b_0009
    {5, 1743, 1463, 299, 306, -161.0063, 161.004}, // generic_sm_explosion_b_0010
    {13, 635, 345, 306, 317, -164.0059, 167.994}, // generic_sm_explosion_b_0011
    {13, 311, 1045, 317, 327, -172.0204, 171.978}, // generic_sm_explosion_b_0012
    {13, 313, 346, 320, 340, -171.0108, 179.0274}, // generic_sm_explosion_b_0013
    {6, 1717, 548, 328, 357, -172.9826, 194.0066}, // generic_sm_explosion_b_0014
    {11, 1713, 1194, 331, 366, -169.0007, 197.0021}, // generic_sm_explosion_b_0015
    {12, 0, 804, 336, 383, -177.0045, 207.9958}, // generic_sm_explosion_b_0016
    {2, 1697, 642, 344, 396, -177.0187, 217.0296}, // generic_sm_explosion_b_0017
    {11, 1633, 1584, 365, 401, -195.002, 219.0221}, // generic_sm_explosion_b_0018
    {12, 0, 0, 357, 409, -188.9863, 224.0026}, // generic_sm_explosion_b_0019
    {12, 0, 411, 368, 391, -191.0269, 219.982}, // generic_sm_explosion_b_0020
    {5, 1896, 306, 147, 143, -77.0264, 68.0058}, // generic_sm_explosion_c_0001
    {1, 678, 956, 164, 160, -92.0123, 79.983}, // generic_sm_explosion_c_0002
    {10, 1852, 1604, 170, 191, -90.9783, 89.9898}, // generic_sm_explosion_c_0003
    {5, 1845, 546, 193, 206, -108.0302, 100.0034}, // generic_sm_explosion_c_0004
    {0, 1834, 231, 203, 223, -109.9877, 110.0235}, // generic_sm_explosion_c_0005
    {8, 1821, 1359, 216, 246, -120.9815, 124.0}, // generic_sm_explosion_c_0006
    {8, 1821, 1101, 225, 256, -125.0044, 127.9998}, // generic_sm_explosion_c_0007
    {8, 1796, 500, 242, 273, -134.0302, 137.9836}, // generic_sm_explosion_c_0008
    {13, 891, 1657, 253, 285, -139.9919, 141.9996}, // generic_sm_explosion_c_0009
    {13, 890, 1355, 268, 300, -148.0296, 151.0213}, // generic_sm_explosion_c_0010
    {13, 615, 1687, 274, 308, -149.0216, 156.976}, // generic_sm_explosion_c_0011
    {12, 1096, 1068, 291, 316, -159.0071, 162.0014}, // generic_sm_explosion_c_0012
    {1, 1742, 0, 299, 330, -160.9946, 167.9861}, // generic_sm_explosion_c_0013
    {13, 0, 1399, 306, 343, -163.0018, 170.024}, // generic_sm_explosion_c_0014
    {12, 1725, 1037, 321, 354, -170.0277, 178.0}, // generic_sm_explosion_c_0015
    {12, 338, 1077, 330, 363, -175.0028, 185.0323}, // generic_sm_explosion_c_0016
    {12, 1530, 664, 338, 371, -179.004, 186.9755}, // generic_sm_explosion_c_0017
    {12, 370, 701, 348, 374, -187.9999, 190.9761}, // generic_sm_explosion_c_0018
    {12, 1177, 0, 363, 376, -193.0017, 194.002}, // generic_sm_explosion_c_0019
    {10, 1320, 1801, 257, 243, -113.9921, 121.9998}, // lg_generic_lightning_0001
    {12, 0, 1756, 340, 287, -173.0011, 160.0059}, // lg_generic_lightning_0002
    {8, 1440, 1696, 420, 346, -221.0043, 198.0124}, // lg_generic_lightning_0003
    {11, 838, 846, 452, 387, -237.0036, 222.0101}, // lg_generic_lightning_0004
    {10, 1375, 942, 494, 434, -266.0178, 238.0027}, // lg_generic_lightning_0005
    {9, 536, 1542, 526, 448, -260.9994, 236.0025}, // lg_generic_lightning_0006
    {7, 974, 0, 590, 510, -309.0036, 267.0154}, // lg_generic_lightning_0007
    {6, 1191, 0, 620, 546, -323.0034, 274.0027}, // lg_generic_lightning_0008
    {5, 585, 0, 644, 577, -339.004, 292.0005}, // lg_generic_lightning_0009
    {4, 1340, 613, 668, 600, -351.0039, 304.0005}, // lg_generic_lightning_0010
    {4, 801, 0, 696, 611, -366.0039, 310.0033}, // lg_generic_lightning_0011
    {14, 1247, 1328, 214, 200, -95.4926, 99.4972}, // sm_generic_lightning_0001
    {12, 342, 1802, 284, 240, -143.5013, 133.5058}, // sm_generic_lightning_0002
    {11, 0, 1318, 347, 287, -183.5043, 165.5074}, // sm_generic_lightning_0003
    {12, 720, 1068, 374, 321, -196.5038, 184.4996}, // sm_generic_lightning_0004
    {11, 1221, 1607, 410, 361, -220.5057, 197.5048}, // sm_generic_lightning_0005
    {11, 825, 1235, 439, 370, -217.4997, 194.5025}, // sm_generic_lightning_0006
    {10, 1359, 1378, 491, 421, -256.5037, 221.5024}, // sm_generic_lightning_0007
    {9, 1064, 1542, 514, 458, -267.5036, 229.5026}, // sm_generic_lightning_0008
    {4, 724, 613, 534, 481, -281.5041, 242.5129}, // sm_generic_lightning_0009
    {8, 1397, 0, 554, 498, -290.5037, 252.5005}, // sm_generic_lightning_0010
    {7, 1090, 1084, 577, 506, -303.5039, 256.5033}, // sm_generic_lightning_0011
    {2, 1955, 1040, 90, 156, -73.0481, 75.9944}, // lg_generic_star_a_0001
    {0, 1822, 1370, 219, 268, -143.0238, 136.0254}, // lg_generic_star_a_0002
    {13, 0, 0, 320, 344, -190.0226, 188.0181}, // lg_generic_star_a_0003
    {12, 370, 342, 367, 357, -200.0072, 197.0026}, // lg_generic_star_a_0004
    {11, 391, 1306, 419, 379, -210.0005, 212.0086}, // lg_generic_star_a_0005
    {11, 1362, 803, 454, 389, -214.9963, 213.9936}, // lg_generic_star_a_0006
    {11, 1434, 0, 472, 400, -217.9893, 219.9893}, // lg_generic_star_a_0007
    {11, 0, 0, 502, 409, -224.9838, 224.0187}, // lg_generic_star_a_0008
    {10, 1012, 490, 516, 423, -229.9921, 228.0285}, // lg_generic_star_a_0009
    {9, 1454, 1054, 531, 443, -237.9922, 241.0088}, // lg_generic_star_a_0010
    {9, 0, 1598, 534, 445, -237.9698, 238.015}, // lg_generic_star_a_0011
    {1, 0, 1580, 537, 451, -230.9897, 236.9799}, // lg_generic_star_a_0012
    {10, 477, 486, 533, 420, -223.9882, 229.0179}, // lg_generic_star_a_0013
    {11, 939, 0, 493, 396, -193.9839, 226.0247}, // lg_generic_star_a_0014
    {6, 0, 1786, 226, 258, 69.1061, 95.9701}, // lg_generic_star_a_0015
    {15, 1910, 1911, 112, 134, -58.004, 60.9985}, // lg_generic_star_b_0001
    {10, 1852, 1378, 186, 224, -103.0089, 93.9948}, // lg_generic_star_b_0002
    {13, 630, 1034, 266, 319, -132.0243, 146.993}, // lg_generic_star_b_0003
    {11, 1292, 1194, 419, 388, -243.0125, 192.9873}, // lg_generic_star_b_0004
    {8, 514, 321, 363, 421, -175.9979, 208.9951}, // lg_generic_star_b_0005
    {11, 0, 877, 389, 439, -196.001, 220.0164}, // lg_generic_star_b_0006
    {11, 428, 471, 408, 451, -210.0026, 222.9992}, // lg_generic_star_b_0007
    {11, 0, 411, 426, 464, -217.9888, 230.0009}, // lg_generic_star_b_0008
    {10, 881, 1384, 437, 471, -226.0039, 232.9992}, // lg_generic_star_b_0009
    {10, 441, 1384, 438, 475, -229.0038, 233.9844}, // lg_generic_star_b_0010
    {10, 0, 1378, 439, 476, -236.993, 227.9977}, // lg_generic_star_b_0011
    {11, 504, 0, 433, 469, -236.0068, 222.0011}, // lg_generic_star_b_0012
    {11, 939, 398, 421, 446, -233.0085, 206.992}, // lg_generic_star_b_0013
    {12, 769, 339, 365, 363, -224.0176, 128.985}, // lg_generic_star_b_0014
    {7, 1333, 1592, 67, 121, -56.0167, 61.0006}, // sm_generic_star_a_0001
    {10, 1871, 942, 167, 208, -110.0443, 107.0029}, // sm_generic_star_a_0002
    {6, 1717, 907, 244, 265, -145.0344, 145.9899}, // sm_generic_star_a_0003
    {13, 943, 325, 278, 275, -150.9799, 152.0085}, // sm_generic_star_a_0004
    {8, 1448, 808, 321, 291, -160.9755, 163.0096}, // sm_generic_star_a_0005
    {12, 1409, 1745, 346, 298, -163.9727, 164.0081}, // sm_generic_star_a_0006
    {12, 1044, 1706, 363, 307, -167.0075, 171.0086}, // sm_generic_star_a_0007
    {12, 0, 1442, 381, 312, -170.9701, 173.0082}, // sm_generic_star_a_0008
    {12, 1136, 378, 392, 324, -173.9807, 175.014}, // sm_generic_star_a_0009
    {12, 769, 0, 406, 337, -181.0192, 185.0074}, // sm_generic_star_a_0010
    {12, 359, 0, 408, 340, -179.9695, 183.0289}, // sm_generic_star_a_0011
    {11, 370, 1687, 408, 345, -175.981, 181.9911}, // sm_generic_star_a_0012
    {12, 1542, 0, 405, 321, -170.0191, 176.0075}, // sm_generic_star_a_0013
    {12, 1044, 1400, 375, 304, -146.967, 174.0324}, // sm_generic_star_a_0014
    {10, 1871, 1152, 171, 201, 54.1214, 76.9639}, // sm_generic_star_a_0015
    {15, 1793, 1409, 85, 104, -42.9996, 48.0082}, // sm_generic_star_b_0001
    {15, 1900, 1194, 141, 170, -78.9923, 73.0122}, // sm_generic_star_b_0002
    {10, 1788, 1801, 205, 243, -101.9916, 113.0022}, // sm_generic_star_b_0003
    {13, 284, 1744, 277, 297, -142.05, 147.9959}, // sm_generic_star_b_0004
    {13, 917, 0, 275, 323, -132.9688, 161.0002}, // sm_generic_star_b_0005
    {5, 1743, 1124, 296, 337, -149.0008, 169.0251}, // sm_generic_star_b_0006
    {13, 322, 0, 312, 343, -161.0192, 170.9998}, // sm_generic_star_b_0007
    {12, 716, 1400, 326, 356, -166.9787, 177.0}, // sm_generic_star_b_0008
    {12, 1390, 1037, 333, 361, -173.0017, 178.9998}, // sm_generic_star_b_0009
    {12, 720, 704, 333, 362, -173.0055, 179.9996}, // sm_generic_star_b_0010
    {12, 1055, 704, 333, 362, -180.9795, 174.9975}, // sm_generic_star_b_0011
    {12, 383, 1442, 331, 358, -177.9795, 170.9966}, // sm_generic_star_b_0012
    {13, 0, 701, 320, 342, -175.9943, 160.996}, // sm_generic_star_b_0013
    {13, 907, 664, 280, 277, -172.0365, 100.9797}, // sm_generic_star_b_0014
};
#endif
const TreeEnKey TREE_EN_KEYS[1195] = {
    {0.0, 0, 0.0, 0.0},
    {0.0833, 1, 0.0, 0.0},
    {0.1667, 2, 0.0, 0.0},
    {0.0, 3, 0.0, 0.0},
    {0.0417, 4, 0.0, 0.0},
    {0.0833, 5, 0.0, 0.0},
    {0.125, 6, 0.0, 0.0},
    {0.1667, 4, 0.0, 0.0},
    {0.2083, 5, 0.0, 0.0},
    {0.25, 6, 0.0, 0.0},
    {0.0, 7, 0.0, 0.0},
    {0.0417, 8, 0.0, 0.0},
    {0.0833, 9, 0.0, 0.0},
    {0.125, 10, 0.0, 0.0},
    {0.1667, 11, 0.0, 0.0},
    {0.2083, 12, 0.0, 0.0},
    {0.25, 11, 0.0, 0.0},
    {0.2917, 10, 0.0, 0.0},
    {0.3333, 9, 0.0, 0.0},
    {0.375, 8, 0.0, 0.0},
    {0.0, 13, 0.0, 0.0},
    {0.0333, 14, 0.0, 0.0},
    {0.0667, 15, 0.0, 0.0},
    {0.1, 16, 0.0, 0.0},
    {0.0, 17, -393.0, -76.0},
    {0.0417, 18, -393.0, -76.0},
    {0.1, 19, -393.0, -76.0},
    {0.1333, 20, -393.0, -76.0},
    {0.0, 21, 25.0, 0.0},
    {0.0417, 22, 25.0, 0.0},
    {0.0833, 23, 25.0, 0.0},
    {0.125, 24, 25.0, 0.0},
    {0.1667, 25, 25.0, 0.0},
    {0.2083, 26, 25.0, 0.0},
    {0.0, 21, 25.0, 0.0},
    {0.0417, 22, 25.0, 0.0},
    {0.0833, 23, 25.0, 0.0},
    {0.125, 24, 25.0, 0.0},
    {0.1667, 25, 25.0, 0.0},
    {0.2083, 26, 25.0, 0.0},
    {0.25, 27, 25.0, 0.0},
    {0.2917, 28, 25.0, 0.0},
    {0.3333, 29, 25.0, 0.0},
    {0.375, 30, 25.0, 0.0},
    {0.4583, 29, 25.0, 0.0},
    {0.5, 28, 25.0, 0.0},
    {0.5417, 27, 25.0, 0.0},
    {0.5833, 26, 25.0, 0.0},
    {0.625, 25, 25.0, 0.0},
    {0.6667, 24, 25.0, 0.0},
    {0.7083, 23, 25.0, 0.0},
    {0.75, 22, 25.0, 0.0},
    {0.7917, 21, 25.0, 0.0},
    {0.0, 31, 25.0, 0.0},
    {0.0417, 32, 25.0, 0.0},
    {0.0833, 33, 25.0, 0.0},
    {0.125, 34, 25.0, 0.0},
    {0.1667, 35, 25.0, 0.0},
    {0.25, 31, 25.0, 0.0},
    {0.2917, 26, 25.0, 0.0},
    {0.3333, 25, 25.0, 0.0},
    {0.375, 24, 25.0, 0.0},
    {0.0, 36, 0.0, 0.0},
    {0.0417, 37, 0.0, 0.0},
    {0.0833, 38, 0.0, 0.0},
    {0.125, 39, 0.0, 0.0},
    {0.1667, 40, 0.0, 0.0},
    {0.2083, 41, 0.0, 0.0},
    {0.25, 42, 0.0, 0.0},
    {0.2917, 43, 0.0, 0.0},
    {0.3333, 44, 0.0, 0.0},
    {0.375, 45, 0.0, 0.0},
    {0.4167, 46, 0.0, 0.0},
    {0.4583, 45, 0.0, 0.0},
    {0.5, 44, 0.0, 0.0},
    {0.5417, 43, 0.0, 0.0},
    {0.5833, 42, 0.0, 0.0},
    {0.625, 41, 0.0, 0.0},
    {0.6667, 40, 0.0, 0.0},
    {0.7083, 39, 0.0, 0.0},
    {0.75, 38, 0.0, 0.0},
    {0.7917, 37, 0.0, 0.0},
    {0.0, 47, 0.0, 0.0},
    {0.0417, 48, 0.0, 0.0},
    {0.0833, 49, 0.0, 0.0},
    {0.125, 50, 0.0, 0.0},
    {0.1667, 51, 0.0, 0.0},
    {0.2083, 52, 0.0, 0.0},
    {0.25, 53, 0.0, 0.0},
    {0.2917, 52, 0.0, 0.0},
    {0.3333, 51, 0.0, 0.0},
    {0.0, 53, 0.0, 0.0},
    {0.0417, 51, 0.0, 0.0},
    {0.0833, 52, 0.0, 0.0},
    {0.125, 53, 0.0, 0.0},
    {0.1667, 52, 0.0, 0.0},
    {0.2083, 51, 0.0, 0.0},
    {0.0, 53, 0.0, 0.0},
    {0.0417, 51, 0.0, 0.0},
    {0.0833, 52, 0.0, 0.0},
    {0.0, 54, 0.0, 0.0},
    {0.0417, 55, 0.0, 0.0},
    {0.0833, 56, 0.0, 0.0},
    {0.125, 57, 0.0, 0.0},
    {0.1667, 55, 0.0, 0.0},
    {0.0, 58, 0.0, 0.0},
    {0.0417, 59, 0.0, 0.0},
    {0.0833, 60, 0.0, 0.0},
    {0.125, 61, 0.0, 0.0},
    {0.1667, 59, 0.0, 0.0},
    {0.0, 56, 0.0, 0.0},
    {0.0417, 57, 0.0, 0.0},
    {0.0833, 56, 0.0, 0.0},
    {0.125, 55, 0.0, 0.0},
    {0.1667, 56, 0.0, 0.0},
    {0.2083, 57, 0.0, 0.0},
    {0.25, 56, 0.0, 0.0},
    {0.2917, 55, 0.0, 0.0},
    {0.0, 60, 0.0, 0.0},
    {0.0417, 61, 0.0, 0.0},
    {0.0833, 60, 0.0, 0.0},
    {0.125, 59, 0.0, 0.0},
    {0.1667, 60, 0.0, 0.0},
    {0.2083, 61, 0.0, 0.0},
    {0.25, 60, 0.0, 0.0},
    {0.2917, 59, 0.0, 0.0},
    {0.0, 56, 0.0, 0.0},
    {0.0417, 57, 0.0, 0.0},
    {0.0833, 56, 0.0, 0.0},
    {0.125, 62, 0.0, 0.0},
    {0.0, 60, 0.0, 0.0},
    {0.0417, 61, 0.0, 0.0},
    {0.0833, 60, 0.0, 0.0},
    {0.125, 63, 0.0, 0.0},
    {0.0, 64, 0.0, 0.0},
    {0.0417, 65, 0.0, 0.0},
    {0.0833, 66, 0.0, 0.0},
    {0.0, 67, 0.0, 0.0},
    {0.0417, 68, 0.0, 0.0},
    {0.0833, 69, 0.0, 0.0},
    {0.125, 70, 0.0, 0.0},
    {0.1667, 71, 0.0, 0.0},
    {0.2083, 72, 0.0, 0.0},
    {0.0, 73, 0.0, 0.0},
    {0.0, 74, 0.0, 0.0},
    {0.0417, 75, 0.0, 0.0},
    {0.0833, 76, 0.0, 0.0},
    {0.125, 77, 0.0, 0.0},
    {0.1667, 78, 0.0, 0.0},
    {0.2083, 77, 0.0, 0.0},
    {0.25, 76, 0.0, 0.0},
    {0.2917, 75, 0.0, 0.0},
    {0.0, 79, 0.0, 0.0},
    {0.0417, 80, 0.0, 0.0},
    {0.0833, 81, 0.0, 0.0},
    {0.125, 82, 0.0, 0.0},
    {0.1667, 83, 0.0, 0.0},
    {0.0, 84, 0.0, 0.0},
    {0.0417, 85, 0.0, 0.0},
    {0.0833, 86, 0.0, 0.0},
    {0.125, 87, 0.0, 0.0},
    {0.1667, 88, 0.0, 0.0},
    {0.2083, 89, 0.0, 0.0},
    {0.25, 90, 0.0, 0.0},
    {0.2917, 91, 0.0, 0.0},
    {0.3333, 92, 0.0, 0.0},
    {0.375, 93, 0.0, 0.0},
    {0.4167, 94, 0.0, 0.0},
    {0.4583, 95, 0.0, 0.0},
    {0.0, 96, 0.0, 0.0},
    {0.0417, 97, 0.0, 0.0},
    {0.0833, 98, 0.0, 0.0},
    {0.125, 99, 0.0, 0.0},
    {0.1667, 100, 0.0, 0.0},
    {0.2083, 99, 0.0, 0.0},
    {0.25, 98, 0.0, 0.0},
    {0.2917, 97, 0.0, 0.0},
    {0.0, 101, 0.0, 0.0},
    {0.0, 102, 0.0, 0.0},
    {0.0417, 103, 0.0, 0.0},
    {0.0833, 104, 0.0, 0.0},
    {0.125, 105, 0.0, 0.0},
    {0.1667, 106, 0.0, 0.0},
    {0.2083, 107, 0.0, 0.0},
    {0.25, 108, 0.0, 0.0},
    {0.2917, 109, 0.0, 0.0},
    {0.3333, 110, 0.0, 0.0},
    {0.375, 111, 0.0, 0.0},
    {0.4167, 112, 0.0, 0.0},
    {0.4583, 113, 0.0, 0.0},
    {0.0, 114, 0.0, 0.0},
    {0.0, 115, 0.0, 0.0},
    {0.0417, 116, 0.0, 0.0},
    {0.0833, 117, 0.0, 0.0},
    {0.125, 118, 0.0, 0.0},
    {0.1667, 119, 0.0, 0.0},
    {0.2083, 118, 0.0, 0.0},
    {0.25, 117, 0.0, 0.0},
    {0.2917, 116, 0.0, 0.0},
    {0.0, 120, 0.0, 0.0},
    {0.0417, 121, 0.0, 0.0},
    {0.0833, 122, 0.0, 0.0},
    {0.125, 123, 0.0, 0.0},
    {0.1667, 124, 0.0, 0.0},
    {0.2083, 125, 0.0, 0.0},
    {0.25, 126, 0.0, 0.0},
    {0.2917, 127, 0.0, 0.0},
    {0.3333, 128, 0.0, 0.0},
    {0.375, 129, 0.0, 0.0},
    {0.4167, 130, 0.0, 0.0},
    {0.4583, 131, 0.0, 0.0},
    {0.0, 132, 0.0, 0.0},
    {0.0417, 133, 0.0, 0.0},
    {0.0833, 134, 0.0, 0.0},
    {0.125, 135, 0.0, 0.0},
    {0.1667, 136, 0.0, 0.0},
    {0.0, 137, 0.0, 0.0},
    {0.0, 138, 0.0, 0.0},
    {0.0417, 139, 0.0, 0.0},
    {0.0833, 140, 0.0, 0.0},
    {0.125, 141, 0.0, 0.0},
    {0.1667, 142, 0.0, 0.0},
    {0.2083, 141, 0.0, 0.0},
    {0.25, 140, 0.0, 0.0},
    {0.2917, 139, 0.0, 0.0},
    {0.0, 143, 0.0, 0.0},
    {0.0417, 144, 0.0, 0.0},
    {0.0833, 145, 0.0, 0.0},
    {0.125, 146, 0.0, 0.0},
    {0.1667, 147, 0.0, 0.0},
    {0.2083, 148, 0.0, 0.0},
    {0.25, 149, 0.0, 0.0},
    {0.2917, 150, 0.0, 0.0},
    {0.3333, 151, 0.0, 0.0},
    {0.375, 152, 0.0, 0.0},
    {0.4167, 153, 0.0, 0.0},
    {0.4583, 154, 0.0, 0.0},
    {0.0, 155, 0.0, 0.0},
    {0.0417, 156, 0.0, 0.0},
    {0.0833, 157, 0.0, 0.0},
    {0.125, 158, 0.0, 0.0},
    {0.1667, 159, 0.0, 0.0},
    {0.2083, 158, 0.0, 0.0},
    {0.25, 157, 0.0, 0.0},
    {0.2917, 156, 0.0, 0.0},
    {0.0, 160, 0.0, 0.0},
    {0.0, 161, 0.0, 0.0},
    {0.0417, 162, 0.0, 0.0},
    {0.0833, 163, 0.0, 0.0},
    {0.125, 164, 0.0, 0.0},
    {0.1667, 165, 0.0, 0.0},
    {0.2083, 166, 0.0, 0.0},
    {0.25, 167, 0.0, 0.0},
    {0.2917, 168, 0.0, 0.0},
    {0.3333, 169, 0.0, 0.0},
    {0.375, 170, 0.0, 0.0},
    {0.4167, 171, 0.0, 0.0},
    {0.4583, 172, 0.0, 0.0},
    {0.0, 173, 0.0, 0.0},
    {0.0417, 174, 0.0, 0.0},
    {0.0833, 175, 0.0, 0.0},
    {0.125, 176, 0.0, 0.0},
    {0.1667, 177, 0.0, 0.0},
    {0.2083, 176, 0.0, 0.0},
    {0.25, 175, 0.0, 0.0},
    {0.2917, 174, 0.0, 0.0},
    {0.0, 178, 0.0, 0.0},
    {0.0, 179, 0.0, 0.0},
    {0.0417, 180, 0.0, 0.0},
    {0.0833, 181, 0.0, 0.0},
    {0.125, 182, 0.0, 0.0},
    {0.1667, 183, 0.0, 0.0},
    {0.2083, 184, 0.0, 0.0},
    {0.25, 185, 0.0, 0.0},
    {0.2917, 186, 0.0, 0.0},
    {0.3333, 187, 0.0, 0.0},
    {0.375, 188, 0.0, 0.0},
    {0.4167, 189, 0.0, 0.0},
    {0.4583, 190, 0.0, 0.0},
    {0.0, 191, 0.0, 0.0},
    {0.0, 192, 0.0, 0.0},
    {0.0417, 193, 0.0, 0.0},
    {0.0833, 194, 0.0, 0.0},
    {0.125, 195, 0.0, 0.0},
    {0.1667, 196, 0.0, 0.0},
    {0.2083, 195, 0.0, 0.0},
    {0.25, 194, 0.0, 0.0},
    {0.2917, 193, 0.0, 0.0},
    {0.0, 197, 0.0, 0.0},
    {0.0417, 198, 0.0, 0.0},
    {0.0833, 199, 0.0, 0.0},
    {0.125, 200, 0.0, 0.0},
    {0.1667, 201, 0.0, 0.0},
    {0.0, 179, 0.0, 0.0},
    {0.0417, 180, 0.0, 0.0},
    {0.0833, 181, 0.0, 0.0},
    {0.125, 182, 0.0, 0.0},
    {0.1667, 183, 0.0, 0.0},
    {0.2083, 184, 0.0, 0.0},
    {0.25, 185, 0.0, 0.0},
    {0.2917, 186, 0.0, 0.0},
    {0.3333, 187, 0.0, 0.0},
    {0.375, 188, 0.0, 0.0},
    {0.4167, 189, 0.0, 0.0},
    {0.4583, 190, 0.0, 0.0},
    {0.0, 202, 0.0, 0.0},
    {0.0417, 203, 0.0, 0.0},
    {0.0833, 204, 0.0, 0.0},
    {0.125, 205, 0.0, 0.0},
    {0.1667, 206, 0.0, 0.0},
    {0.2083, 205, 0.0, 0.0},
    {0.25, 204, 0.0, 0.0},
    {0.2917, 203, 0.0, 0.0},
    {0.0, 207, 0.0, 0.0},
    {0.0, 208, 0.0, 0.0},
    {0.0417, 209, 0.0, 0.0},
    {0.0833, 210, 0.0, 0.0},
    {0.125, 211, 0.0, 0.0},
    {0.1667, 212, 0.0, 0.0},
    {0.2083, 213, 0.0, 0.0},
    {0.25, 214, 0.0, 0.0},
    {0.2917, 215, 0.0, 0.0},
    {0.3333, 216, 0.0, 0.0},
    {0.375, 217, 0.0, 0.0},
    {0.4167, 218, 0.0, 0.0},
    {0.4583, 219, 0.0, 0.0},
    {0.0, 220, 0.0, 0.0},
    {0.0417, 221, 0.0, 0.0},
    {0.0833, 222, 0.0, 0.0},
    {0.125, 223, 0.0, 0.0},
    {0.1667, 224, 0.0, 0.0},
    {0.2083, 225, 0.0, 0.0},
    {0.25, 226, 0.0, 0.0},
    {0.2917, 227, 0.0, 0.0},
    {0.3333, 228, 0.0, 0.0},
    {0.375, 229, 0.0, 0.0},
    {0.4167, 230, 0.0, 0.0},
    {0.4583, 231, 0.0, 0.0},
    {0.0, 232, 0.0, 0.0},
    {0.0, 233, 0.0, 0.0},
    {0.0417, 234, 0.0, 0.0},
    {0.0833, 235, 0.0, 0.0},
    {0.125, 236, 0.0, 0.0},
    {0.1667, 237, 0.0, 0.0},
    {0.2083, 236, 0.0, 0.0},
    {0.25, 235, 0.0, 0.0},
    {0.2917, 234, 0.0, 0.0},
    {0.0, 238, -6.7, 7.8},
    {0.0833, 239, -6.7, 7.8},
    {0.1667, 240, -6.7, 7.8},
    {0.0, 241, 0.0, 0.0},
    {0.0417, 242, 0.0, 0.0},
    {0.0833, 243, 0.0, 0.0},
    {0.125, 244, 0.0, 0.0},
    {0.1667, 245, 0.0, 0.0},
    {0.2083, 246, 0.0, 0.0},
    {0.25, 247, 0.0, 0.0},
    {0.2917, 248, 0.0, 0.0},
    {0.3333, 249, 0.0, 0.0},
    {0.375, 250, 0.0, 0.0},
    {0.0, 238, -6.7, 7.8},
    {0.0833, 239, -6.7, 7.8},
    {0.1667, 240, -6.7, 7.8},
    {0.0, 251, 0.0, 0.0},
    {0.0417, 252, 0.0, 0.0},
    {0.0833, 253, 0.0, 0.0},
    {0.125, 254, 0.0, 0.0},
    {0.1667, 255, 0.0, 0.0},
    {0.2083, 256, 0.0, 0.0},
    {0.25, 257, 0.0, 0.0},
    {0.2917, 258, 0.0, 0.0},
    {0.3333, 259, 0.0, 0.0},
    {0.375, 260, 0.0, 0.0},
    {0.4167, 261, 0.0, 0.0},
    {0.4583, 262, 0.0, 0.0},
    {0.5, 263, 0.0, 0.0},
    {0.5417, 264, 0.0, 0.0},
    {0.5833, 265, 0.0, 0.0},
    {0.625, 266, 0.0, 0.0},
    {0.6667, 267, 0.0, 0.0},
    {0.0, 238, -6.7, 7.8},
    {0.0833, 239, -6.7, 7.8},
    {0.1667, 240, -6.7, 7.8},
    {0.0, 268, 0.0, 0.0},
    {0.0417, 269, 0.0, 0.0},
    {0.0833, 270, 0.0, 0.0},
    {0.125, 271, 0.0, 0.0},
    {0.1667, 272, 0.0, 0.0},
    {0.2083, 273, 0.0, 0.0},
    {0.25, 274, 0.0, 0.0},
    {0.2917, 275, 0.0, 0.0},
    {0.3333, 276, 0.0, 0.0},
    {0.375, 277, 0.0, 0.0},
    {0.0, 238, -6.7, 7.8},
    {0.0833, 239, -6.7, 7.8},
    {0.1667, 240, -6.7, 7.8},
    {0.0, 278, 0.0, 0.0},
    {0.0417, 279, 0.0, 0.0},
    {0.0833, 280, 0.0, 0.0},
    {0.125, 281, 0.0, 0.0},
    {0.1667, 282, 0.0, 0.0},
    {0.2083, 283, 0.0, 0.0},
    {0.25, 284, 0.0, 0.0},
    {0.2917, 285, 0.0, 0.0},
    {0.3333, 286, 0.0, 0.0},
    {0.375, 287, 0.0, 0.0},
    {0.4167, 288, 0.0, 0.0},
    {0.4583, 289, 0.0, 0.0},
    {0.5, 290, 0.0, 0.0},
    {0.5417, 291, 0.0, 0.0},
    {0.5833, 292, 0.0, 0.0},
    {0.625, 293, 0.0, 0.0},
    {0.6667, 294, 0.0, 0.0},
    {0.0, 238, -6.7, 7.8},
    {0.0833, 239, -6.7, 7.8},
    {0.1667, 240, -6.7, 7.8},
    {0.0, 295, 1.4, 0.1},
    {0.0833, 296, 1.4, 0.1},
    {0.1667, 297, 1.4, 0.1},
    {0.0, 298, -0.8, -11.9},
    {0.0833, 299, -0.8, -11.9},
    {0.1667, 300, -0.8, -11.9},
    {0.0, 301, 0.0, 0.0},
    {0.0417, 302, 0.0, 0.0},
    {0.0833, 303, 0.0, 0.0},
    {0.125, 304, 0.0, 0.0},
    {0.1667, 305, 0.0, 0.0},
    {0.2083, 306, 0.0, 0.0},
    {0.25, 307, 0.0, 0.0},
    {0.2917, 308, 0.0, 0.0},
    {0.3333, 309, 0.0, 0.0},
    {0.375, 310, 0.0, 0.0},
    {0.0, 295, 1.4, 0.1},
    {0.0833, 296, 1.4, 0.1},
    {0.1667, 297, 1.4, 0.1},
    {0.0, 298, -0.8, -11.9},
    {0.0833, 299, -0.8, -11.9},
    {0.1667, 300, -0.8, -11.9},
    {0.0, 311, 0.0, 0.0},
    {0.0833, 312, 0.0, 0.0},
    {0.125, 313, 0.0, 0.0},
    {0.1667, 314, 0.0, 0.0},
    {0.2083, 315, 0.0, 0.0},
    {0.2917, 314, 0.0, 0.0},
    {0.3333, 313, 0.0, 0.0},
    {0.375, 312, 0.0, 0.0},
    {0.0, 295, 1.4, 0.1},
    {0.0833, 296, 1.4, 0.1},
    {0.1667, 297, 1.4, 0.1},
    {0.0, 298, -0.8, -11.9},
    {0.0833, 299, -0.8, -11.9},
    {0.1667, 300, -0.8, -11.9},
    {0.0, 316, 0.0, 0.0},
    {0.0417, 317, 0.0, 0.0},
    {0.0833, 318, 0.0, 0.0},
    {0.125, 319, 0.0, 0.0},
    {0.1667, 320, 0.0, 0.0},
    {0.2083, 321, 0.0, 0.0},
    {0.25, 322, 0.0, 0.0},
    {0.2917, 323, 0.0, 0.0},
    {0.3333, 324, 0.0, 0.0},
    {0.375, 325, 0.0, 0.0},
    {0.0, 295, 1.4, 0.1},
    {0.0833, 296, 1.4, 0.1},
    {0.1667, 297, 1.4, 0.1},
    {0.0, 298, -0.8, -11.9},
    {0.0833, 299, -0.8, -11.9},
    {0.1667, 300, -0.8, -11.9},
    {0.0, 326, 0.0, 0.0},
    {0.0833, 327, 0.0, 0.0},
    {0.125, 328, 0.0, 0.0},
    {0.1667, 329, 0.0, 0.0},
    {0.2083, 330, 0.0, 0.0},
    {0.2917, 329, 0.0, 0.0},
    {0.3333, 328, 0.0, 0.0},
    {0.375, 327, 0.0, 0.0},
    {0.0, 295, 1.4, 0.1},
    {0.0833, 296, 1.4, 0.1},
    {0.1667, 297, 1.4, 0.1},
    {0.0, 298, -0.8, -11.9},
    {0.0833, 299, -0.8, -11.9},
    {0.1667, 300, -0.8, -11.9},
    {0.0, 331, 0.0, 6.8},
    {0.0833, 332, 0.0, 6.8},
    {0.1667, 333, 0.0, 6.8},
    {0.0, 334, -2.2, -8.8},
    {0.0833, 335, -2.2, -8.8},
    {0.1667, 336, -2.2, -8.8},
    {0.0, 337, 0.0, 0.0},
    {0.0417, 338, 0.0, 0.0},
    {0.0833, 339, 0.0, 0.0},
    {0.125, 340, 0.0, 0.0},
    {0.1667, 341, 0.0, 0.0},
    {0.2083, 342, 0.0, 0.0},
    {0.25, 343, 0.0, 0.0},
    {0.2917, 344, 0.0, 0.0},
    {0.3333, 345, 0.0, 0.0},
    {0.375, 346, 0.0, 0.0},
    {0.4167, 347, 0.0, 0.0},
    {0.0, 331, 0.0, 6.8},
    {0.0833, 332, 0.0, 6.8},
    {0.1667, 333, 0.0, 6.8},
    {0.0, 334, -2.2, -8.8},
    {0.0833, 335, -2.2, -8.8},
    {0.1667, 336, -2.2, -8.8},
    {0.0, 348, 0.0, 0.0},
    {0.0833, 349, 0.0, 0.0},
    {0.125, 350, 0.0, 0.0},
    {0.1667, 351, 0.0, 0.0},
    {0.2083, 352, 0.0, 0.0},
    {0.25, 353, 0.0, 0.0},
    {0.2917, 354, 0.0, 0.0},
    {0.375, 353, 0.0, 0.0},
    {0.4167, 352, 0.0, 0.0},
    {0.4583, 351, 0.0, 0.0},
    {0.5, 350, 0.0, 0.0},
    {0.5417, 349, 0.0, 0.0},
    {0.0, 331, 0.0, 6.8},
    {0.0833, 332, 0.0, 6.8},
    {0.1667, 333, 0.0, 6.8},
    {0.0, 334, -2.2, -8.8},
    {0.0833, 335, -2.2, -8.8},
    {0.1667, 336, -2.2, -8.8},
    {0.0, 355, 0.0, 0.0},
    {0.0417, 356, 0.0, 0.0},
    {0.0833, 357, 0.0, 0.0},
    {0.125, 358, 0.0, 0.0},
    {0.1667, 359, 0.0, 0.0},
    {0.2083, 360, 0.0, 0.0},
    {0.25, 361, 0.0, 0.0},
    {0.2917, 362, 0.0, 0.0},
    {0.3333, 363, 0.0, 0.0},
    {0.375, 364, 0.0, 0.0},
    {0.4167, 365, 0.0, 0.0},
    {0.0, 331, 0.0, 6.8},
    {0.0833, 332, 0.0, 6.8},
    {0.1667, 333, 0.0, 6.8},
    {0.0, 334, -2.2, -8.8},
    {0.0833, 335, -2.2, -8.8},
    {0.1667, 336, -2.2, -8.8},
    {0.0, 366, 0.0, 0.0},
    {0.0833, 367, 0.0, 0.0},
    {0.125, 368, 0.0, 0.0},
    {0.1667, 369, 0.0, 0.0},
    {0.2083, 370, 0.0, 0.0},
    {0.25, 371, 0.0, 0.0},
    {0.2917, 372, 0.0, 0.0},
    {0.375, 371, 0.0, 0.0},
    {0.4167, 370, 0.0, 0.0},
    {0.4583, 369, 0.0, 0.0},
    {0.5, 368, 0.0, 0.0},
    {0.5417, 367, 0.0, 0.0},
    {0.0, 331, 0.0, 6.8},
    {0.0833, 332, 0.0, 6.8},
    {0.1667, 333, 0.0, 6.8},
    {0.0, 334, -2.2, -8.8},
    {0.0833, 335, -2.2, -8.8},
    {0.1667, 336, -2.2, -8.8},
    {0.0, 373, 0.0, 0.0},
    {0.0833, 374, 0.0, 0.0},
    {0.1667, 375, 0.0, 0.0},
    {0.0, 298, -3.0, -27.0},
    {0.0833, 299, -3.0, -27.0},
    {0.1667, 300, -3.0, -27.0},
    {0.0, 376, 0.0, 0.0},
    {0.0833, 377, 0.0, 0.0},
    {0.1667, 378, 0.0, 0.0},
    {0.0, 298, -3.0, -27.0},
    {0.0833, 299, -3.0, -27.0},
    {0.1667, 300, -3.0, -27.0},
    {0.0, 379, 0.0, 0.0},
    {0.0833, 380, 0.0, 0.0},
    {0.1667, 381, 0.0, 0.0},
    {0.0, 382, 0.0, 10.9},
    {0.0833, 383, 0.0, 10.9},
    {0.1667, 384, 0.0, 10.9},
    {0.0, 385, 0.0, 0.0},
    {0.0833, 386, 0.0, 0.0},
    {0.1667, 387, 0.0, 0.0},
    {0.0, 382, 0.0, 10.9},
    {0.0833, 383, 0.0, 10.9},
    {0.1667, 384, 0.0, 10.9},
    {0.0, 388, 0.0, 0.0},
    {0.0833, 389, 0.0, 0.0},
    {0.1667, 390, 0.0, 0.0},
    {0.0, 391, 0.0, 13.9},
    {0.0833, 392, 0.0, 13.9},
    {0.1667, 393, 0.0, 13.9},
    {0.0, 394, 1.8, -3.0},
    {0.0833, 395, 1.8, -3.0},
    {0.1667, 396, 1.8, -3.0},
    {0.0, 397, 0.0, 0.0},
    {0.0833, 398, 0.0, 0.0},
    {0.1667, 399, 0.0, 0.0},
    {0.0, 391, 0.0, 13.9},
    {0.0833, 392, 0.0, 13.9},
    {0.1667, 393, 0.0, 13.9},
    {0.0, 394, 1.8, -3.0},
    {0.0833, 395, 1.8, -3.0},
    {0.1667, 396, 1.8, -3.0},
    {0.0, 400, 0.0, 0.0},
    {0.0417, 401, 0.0, 0.0},
    {0.0833, 402, 0.0, 0.0},
    {0.125, 403, 0.0, 0.0},
    {0.1667, 404, 0.0, 0.0},
    {0.2083, 405, 0.0, 0.0},
    {0.25, 406, 0.0, 0.0},
    {0.2917, 407, 0.0, 0.0},
    {0.0, 408, 0.0, 0.0},
    {0.0417, 409, 0.0, 0.0},
    {0.0833, 410, 0.0, 0.0},
    {0.125, 411, 0.0, 0.0},
    {0.1667, 412, 0.0, 0.0},
    {0.2083, 413, 0.0, 0.0},
    {0.25, 414, 0.0, 0.0},
    {0.2917, 415, 0.0, 0.0},
    {0.0, 416, 0.0, 0.0},
    {0.0417, 417, 0.0, 0.0},
    {0.0833, 418, 0.0, 0.0},
    {0.125, 419, 0.0, 0.0},
    {0.1667, 420, 0.0, 0.0},
    {0.2083, 421, 0.0, 0.0},
    {0.25, 422, 0.0, 0.0},
    {0.2917, 423, 0.0, 0.0},
    {0.3333, 424, 0.0, 0.0},
    {0.375, 425, 0.0, 0.0},
    {0.4167, 426, 0.0, 0.0},
    {0.4583, 427, 0.0, 0.0},
    {0.5, 428, 0.0, 0.0},
    {0.5417, 429, 0.0, 0.0},
    {0.5833, 430, 0.0, 0.0},
    {0.625, 431, 0.0, 0.0},
    {0.0, 432, 0.0, 0.0},
    {0.0417, 433, 0.0, 0.0},
    {0.0833, 434, 0.0, 0.0},
    {0.125, 435, 0.0, 0.0},
    {0.1667, 436, 0.0, 0.0},
    {0.2083, 437, 0.0, 0.0},
    {0.25, 438, 0.0, 0.0},
    {0.2917, 439, 0.0, 0.0},
    {0.3333, 440, 0.0, 0.0},
    {0.375, 441, 0.0, 0.0},
    {0.4167, 442, 0.0, 0.0},
    {0.4583, 443, 0.0, 0.0},
    {0.5, 444, 0.0, 0.0},
    {0.5417, 445, 0.0, 0.0},
    {0.5833, 446, 0.0, 0.0},
    {0.625, 447, 0.0, 0.0},
    {0.0, 448, 0.0, 0.0},
    {0.0417, 449, 0.0, 0.0},
    {0.0833, 450, 0.0, 0.0},
    {0.125, 451, 0.0, 0.0},
    {0.1667, 452, 0.0, 0.0},
    {0.2083, 453, 0.0, 0.0},
    {0.25, 454, 0.0, 0.0},
    {0.2917, 455, 0.0, 0.0},
    {0.3333, 456, 0.0, 0.0},
    {0.375, 457, 0.0, 0.0},
    {0.4167, 458, 0.0, 0.0},
    {0.4583, 459, 0.0, 0.0},
    {0.5, 460, 0.0, 0.0},
    {0.5417, 461, 0.0, 0.0},
    {0.5833, 462, 0.0, 0.0},
    {0.625, 463, 0.0, 0.0},
    {0.0, 464, 0.0, 0.0},
    {0.0417, 465, 0.0, 0.0},
    {0.0833, 466, 0.0, 0.0},
    {0.125, 467, 0.0, 0.0},
    {0.1667, 468, 0.0, 0.0},
    {0.2083, 469, 0.0, 0.0},
    {0.0, 470, 0.0, 0.0},
    {0.0417, 471, 0.0, 0.0},
    {0.0833, 472, 0.0, 0.0},
    {0.125, 473, 0.0, 0.0},
    {0.1667, 474, 0.0, 0.0},
    {0.2083, 475, 0.0, 0.0},
    {0.0, 476, 0.0, 0.0},
    {0.0417, 477, 0.0, 0.0},
    {0.0833, 478, 0.0, 0.0},
    {0.125, 479, 0.0, 0.0},
    {0.1667, 480, 0.0, 0.0},
    {0.2083, 481, 0.0, 0.0},
    {0.25, 482, 0.0, 0.0},
    {0.2917, 483, 0.0, 0.0},
    {0.3333, 484, 0.0, 0.0},
    {0.375, 485, 0.0, 0.0},
    {0.4167, 486, 0.0, 0.0},
    {0.4583, 487, 0.0, 0.0},
    {0.5, 488, 0.0, 0.0},
    {0.5417, 489, 0.0, 0.0},
    {0.5833, 490, 0.0, 0.0},
    {0.625, 491, 0.0, 0.0},
    {0.0, 492, 0.0, 0.0},
    {0.0833, 493, 0.0, 0.0},
    {0.125, 494, 0.0, 0.0},
    {0.1667, 495, 0.0, 0.0},
    {0.25, 496, 0.0, 0.0},
    {0.2917, 497, 0.0, 0.0},
    {0.0, 498, 0.0, 0.0},
    {0.0833, 499, 0.0, 0.0},
    {0.125, 500, 0.0, 0.0},
    {0.1667, 501, 0.0, 0.0},
    {0.25, 502, 0.0, 0.0},
    {0.2917, 503, 0.0, 0.0},
    {0.0, 504, 0.0, 0.0},
    {0.0833, 505, 0.0, 0.0},
    {0.125, 506, 0.0, 0.0},
    {0.1667, 507, 0.0, 0.0},
    {0.25, 508, 0.0, 0.0},
    {0.2917, 509, 0.0, 0.0},
    {0.0, 510, 0.0, 0.0},
    {0.0833, 511, 0.0, 0.0},
    {0.125, 512, 0.0, 0.0},
    {0.1667, 513, 0.0, 0.0},
    {0.25, 514, 0.0, 0.0},
    {0.2917, 515, 0.0, 0.0},
    {0.0, 516, 0.0, 0.0},
    {0.0833, 517, 0.0, 0.0},
    {0.125, 518, 0.0, 0.0},
    {0.1667, 519, 0.0, 0.0},
    {0.25, 520, 0.0, 0.0},
    {0.2917, 521, 0.0, 0.0},
    {0.0, 522, 0.0, 0.0},
    {0.0833, 523, 0.0, 0.0},
    {0.125, 524, 0.0, 0.0},
    {0.1667, 525, 0.0, 0.0},
    {0.25, 526, 0.0, 0.0},
    {0.2917, 527, 0.0, 0.0},
    {0.0, 528, 0.0, 0.0},
    {0.0833, 529, 0.0, 0.0},
    {0.125, 530, 0.0, 0.0},
    {0.1667, 531, 0.0, 0.0},
    {0.25, 532, 0.0, 0.0},
    {0.2917, 533, 0.0, 0.0},
    {0.0, 534, 0.0, 0.0},
    {0.0833, 535, 0.0, 0.0},
    {0.125, 536, 0.0, 0.0},
    {0.1667, 537, 0.0, 0.0},
    {0.25, 538, 0.0, 0.0},
    {0.2917, 539, 0.0, 0.0},
    {0.0, 540, 0.0, 0.0},
    {0.0833, 541, 0.0, 0.0},
    {0.125, 542, 0.0, 0.0},
    {0.1667, 543, 0.0, 0.0},
    {0.25, 544, 0.0, 0.0},
    {0.2917, 545, 0.0, 0.0},
    {0.0, 546, 0.0, 0.0},
    {0.0833, 547, 0.0, 0.0},
    {0.125, 548, 0.0, 0.0},
    {0.1667, 549, 0.0, 0.0},
    {0.25, 550, 0.0, 0.0},
    {0.2917, 551, 0.0, 0.0},
    {0.0, 552, 0.0, 0.0},
    {0.0833, 553, 0.0, 0.0},
    {0.125, 554, 0.0, 0.0},
    {0.1667, 555, 0.0, 0.0},
    {0.25, 556, 0.0, 0.0},
    {0.2917, 557, 0.0, 0.0},
    {0.0, 558, 0.0, 0.0},
    {0.0833, 559, 0.0, 0.0},
    {0.125, 560, 0.0, 0.0},
    {0.1667, 561, 0.0, 0.0},
    {0.25, 562, 0.0, 0.0},
    {0.2917, 563, 0.0, 0.0},
    {0.0, 564, 0.0, 0.0},
    {0.0417, 565, 0.0, 0.0},
    {0.0833, 566, 0.0, 0.0},
    {0.125, 567, 0.0, 0.0},
    {0.1667, 568, 0.0, 0.0},
    {0.2083, 569, 0.0, 0.0},
    {0.25, 570, 0.0, 0.0},
    {0.2917, 571, 0.0, 0.0},
    {0.3333, 572, 0.0, 0.0},
    {0.375, 573, 0.0, 0.0},
    {0.0, 574, 0.0, 0.0},
    {0.0417, 575, 0.0, 0.0},
    {0.0833, 576, 0.0, 0.0},
    {0.125, 577, 0.0, 0.0},
    {0.1667, 578, 0.0, 0.0},
    {0.2083, 579, 0.0, 0.0},
    {0.25, -1, 0.0, 0.0},
    {0.0, 580, 0.0, 0.0},
    {0.0417, 581, 0.0, 0.0},
    {0.0833, 582, 0.0, 0.0},
    {0.125, 583, 0.0, 0.0},
    {0.1667, 584, 0.0, 0.0},
    {0.2083, 585, 0.0, 0.0},
    {0.25, 586, 0.0, 0.0},
    {0.2917, 587, 0.0, 0.0},
    {0.3333, 588, 0.0, 0.0},
    {0.375, 589, 0.0, 0.0},
    {0.4167, 590, 0.0, 0.0},
    {0.4583, 591, 0.0, 0.0},
    {0.5, 592, 0.0, 0.0},
    {0.5417, 593, 0.0, 0.0},
    {0.5833, 594, 0.0, 0.0},
    {0.625, -1, 0.0, 0.0},
    {0.0, 595, 0.0, 0.0},
    {0.0417, 596, 0.0, 0.0},
    {0.0833, 597, 0.0, 0.0},
    {0.125, 598, 0.0, 0.0},
    {0.1667, 599, 0.0, 0.0},
    {0.2083, 600, 0.0, 0.0},
    {0.25, 601, 0.0, 0.0},
    {0.2917, 602, 0.0, 0.0},
    {0.3333, 603, 0.0, 0.0},
    {0.375, 604, 0.0, 0.0},
    {0.4167, 605, 0.0, 0.0},
    {0.4583, 606, 0.0, 0.0},
    {0.5, 607, 0.0, 0.0},
    {0.5417, 608, 0.0, 0.0},
    {0.5833, 609, 0.0, 0.0},
    {0.625, -1, 0.0, 0.0},
    {0.0, 610, 0.0, 0.0},
    {0.0417, 611, 0.0, 0.0},
    {0.0833, 612, 0.0, 0.0},
    {0.125, 613, 0.0, 0.0},
    {0.1667, 614, 0.0, 0.0},
    {0.2083, 615, 0.0, 0.0},
    {0.25, 616, 0.0, 0.0},
    {0.2917, 617, 0.0, 0.0},
    {0.0, 618, 0.0, 0.0},
    {0.0417, 619, 0.0, 0.0},
    {0.0833, 620, 0.0, 0.0},
    {0.125, 621, 0.0, 0.0},
    {0.1667, 622, 0.0, 0.0},
    {0.2083, 623, 0.0, 0.0},
    {0.25, 624, 0.0, 0.0},
    {0.2917, 625, 0.0, 0.0},
    {0.0, 626, 0.0, 0.0},
    {0.0417, 627, 0.0, 0.0},
    {0.0833, 628, 0.0, 0.0},
    {0.125, 629, 0.0, 0.0},
    {0.1667, 630, 0.0, 0.0},
    {0.2083, 631, 0.0, 0.0},
    {0.25, 632, 0.0, 0.0},
    {0.2917, 633, 0.0, 0.0},
    {0.0, 634, 0.0, 0.0},
    {0.0417, 635, 0.0, 0.0},
    {0.0833, 636, 0.0, 0.0},
    {0.125, 637, 0.0, 0.0},
    {0.1667, 638, 0.0, 0.0},
    {0.2083, 639, 0.0, 0.0},
    {0.25, 640, 0.0, 0.0},
    {0.2917, 641, 0.0, 0.0},
    {0.0, 642, 0.0, 0.0},
    {0.0417, 643, 0.0, 0.0},
    {0.0833, 644, 0.0, 0.0},
    {0.125, 645, 0.0, 0.0},
    {0.1667, 646, 0.0, 0.0},
    {0.2083, 647, 0.0, 0.0},
    {0.25, 648, 0.0, 0.0},
    {0.2917, 649, 0.0, 0.0},
    {0.0, 650, 0.0, 0.0},
    {0.0417, 651, 0.0, 0.0},
    {0.0833, 652, 0.0, 0.0},
    {0.125, 653, 0.0, 0.0},
    {0.1667, 654, 0.0, 0.0},
    {0.2083, 655, 0.0, 0.0},
    {0.25, 656, 0.0, 0.0},
    {0.2917, 657, 0.0, 0.0},
    {0.0, 658, 0.0, 0.0},
    {0.0417, 659, 0.0, 0.0},
    {0.0833, 660, 0.0, 0.0},
    {0.125, 661, 0.0, 0.0},
    {0.1667, 662, 0.0, 0.0},
    {0.2083, 663, 0.0, 0.0},
    {0.25, 664, 0.0, 0.0},
    {0.2917, 665, 0.0, 0.0},
    {0.0, 666, 0.0, 0.0},
    {0.0417, 667, 0.0, 0.0},
    {0.0833, 668, 0.0, 0.0},
    {0.125, 669, 0.0, 0.0},
    {0.1667, 670, 0.0, 0.0},
    {0.2083, 671, 0.0, 0.0},
    {0.25, 672, 0.0, 0.0},
    {0.2917, 673, 0.0, 0.0},
    {0.0, 674, 0.0, 0.0},
    {0.0417, 675, 0.0, 0.0},
    {0.0833, 676, 0.0, 0.0},
    {0.125, 677, 0.0, 0.0},
    {0.1667, 678, 0.0, 0.0},
    {0.2083, 679, 0.0, 0.0},
    {0.25, 680, 0.0, 0.0},
    {0.2917, 681, 0.0, 0.0},
    {0.0, 682, 0.0, 0.0},
    {0.0417, 683, 0.0, 0.0},
    {0.0833, 684, 0.0, 0.0},
    {0.125, 685, 0.0, 0.0},
    {0.1667, 686, 0.0, 0.0},
    {0.2083, 687, 0.0, 0.0},
    {0.25, 688, 0.0, 0.0},
    {0.2917, 689, 0.0, 0.0},
    {0.0, 690, 0.0, 0.0},
    {0.0417, 691, 0.0, 0.0},
    {0.0833, 692, 0.0, 0.0},
    {0.125, 693, 0.0, 0.0},
    {0.1667, 694, 0.0, 0.0},
    {0.2083, 695, 0.0, 0.0},
    {0.25, 696, 0.0, 0.0},
    {0.2917, 697, 0.0, 0.0},
    {0.0, 698, 0.0, 0.0},
    {0.0417, 699, 0.0, 0.0},
    {0.0833, 700, 0.0, 0.0},
    {0.125, 701, 0.0, 0.0},
    {0.1667, 702, 0.0, 0.0},
    {0.2083, 703, 0.0, 0.0},
    {0.25, 704, 0.0, 0.0},
    {0.2917, 705, 0.0, 0.0},
    {0.0, 706, 0.0, 0.0},
    {0.0417, 707, 0.0, 0.0},
    {0.0833, 708, 0.0, 0.0},
    {0.125, 709, 0.0, 0.0},
    {0.1667, 710, 0.0, 0.0},
    {0.2083, 711, 0.0, 0.0},
    {0.25, 712, 0.0, 0.0},
    {0.2917, 713, 0.0, 0.0},
    {0.0, 714, 0.0, 0.0},
    {0.0417, 715, 0.0, 0.0},
    {0.0833, 716, 0.0, 0.0},
    {0.125, 717, 0.0, 0.0},
    {0.1667, 718, 0.0, 0.0},
    {0.2083, 719, 0.0, 0.0},
    {0.25, 720, 0.0, 0.0},
    {0.2917, 721, 0.0, 0.0},
    {0.0, 722, 0.0, 0.0},
    {0.0417, 723, 0.0, 0.0},
    {0.0833, 724, 0.0, 0.0},
    {0.125, 725, 0.0, 0.0},
    {0.1667, 726, 0.0, 0.0},
    {0.2083, 727, 0.0, 0.0},
    {0.0, 728, 0.0, 0.0},
    {0.0417, 729, 0.0, 0.0},
    {0.0833, 730, 0.0, 0.0},
    {0.125, 731, 0.0, 0.0},
    {0.1667, 732, 0.0, 0.0},
    {0.2083, 733, 0.0, 0.0},
    {0.25, 734, 0.0, 0.0},
    {0.2917, 735, 0.0, 0.0},
    {0.0, 736, 0.0, 0.0},
    {0.0417, 737, 0.0, 0.0},
    {0.0833, 738, 0.0, 0.0},
    {0.125, 739, 0.0, 0.0},
    {0.1667, 740, 0.0, 0.0},
    {0.2083, 741, 0.0, 0.0},
    {0.25, 742, 0.0, 0.0},
    {0.2917, 743, 0.0, 0.0},
    {0.0, 744, 0.0, 0.0},
    {0.0417, 745, 0.0, 0.0},
    {0.0833, 746, 0.0, 0.0},
    {0.125, 747, 0.0, 0.0},
    {0.1667, 748, 0.0, 0.0},
    {0.2083, 749, 0.0, 0.0},
    {0.25, 750, 0.0, 0.0},
    {0.2917, 751, 0.0, 0.0},
    {0.0, 752, 0.0, 0.0},
    {0.0417, 753, 0.0, 0.0},
    {0.0833, 754, 0.0, 0.0},
    {0.125, 755, 0.0, 0.0},
    {0.1667, 756, 0.0, 0.0},
    {0.2083, 757, 0.0, 0.0},
    {0.25, 758, 0.0, 0.0},
    {0.2917, 759, 0.0, 0.0},
    {0.0, 760, 0.0, 0.0},
    {0.0417, 761, 0.0, 0.0},
    {0.0833, 762, 0.0, 0.0},
    {0.125, 763, 0.0, 0.0},
    {0.1667, 764, 0.0, 0.0},
    {0.2083, 765, 0.0, 0.0},
    {0.25, 766, 0.0, 0.0},
    {0.2917, 767, 0.0, 0.0},
    {0.0, 768, 0.0, 0.0},
    {0.0417, 769, 0.0, 0.0},
    {0.0833, 770, 0.0, 0.0},
    {0.125, 771, 0.0, 0.0},
    {0.1667, 772, 0.0, 0.0},
    {0.2083, 773, 0.0, 0.0},
    {0.25, 774, 0.0, 0.0},
    {0.2917, 775, 0.0, 0.0},
    {0.3333, 776, 0.0, 0.0},
    {0.0, 777, 0.0, 0.0},
    {0.0417, 778, 0.0, 0.0},
    {0.0833, 779, 0.0, 0.0},
    {0.125, 780, 0.0, 0.0},
    {0.1667, 781, 0.0, 0.0},
    {0.2083, 782, 0.0, 0.0},
    {0.25, 783, 0.0, 0.0},
    {0.2917, 784, 0.0, 0.0},
    {0.3333, 785, 0.0, 0.0},
    {0.375, 786, 0.0, 0.0},
    {0.4167, 787, 0.0, 0.0},
    {0.4583, 788, 0.0, 0.0},
    {0.5, 789, 0.0, 0.0},
    {0.5417, 790, 0.0, 0.0},
    {0.5833, 791, 0.0, 0.0},
    {0.625, 792, 0.0, 0.0},
    {0.0, 793, 0.0, 0.0},
    {0.0417, 794, 0.0, 0.0},
    {0.0833, 795, 0.0, 0.0},
    {0.125, 796, 0.0, 0.0},
    {0.1667, -1, 0.0, 0.0},
    {0.0, 797, 0.0, 0.0},
    {0.0417, 798, 0.0, 0.0},
    {0.0833, 799, 0.0, 0.0},
    {0.125, 800, 0.0, 0.0},
    {0.1667, 801, 0.0, 0.0},
    {0.2083, 802, 0.0, 0.0},
    {0.25, 803, 0.0, 0.0},
    {0.2917, 804, 0.0, 0.0},
    {0.3333, 805, 0.0, 0.0},
    {0.375, 806, 0.0, 0.0},
    {0.4167, 807, 0.0, 0.0},
    {0.4583, 808, 0.0, 0.0},
    {0.5, 809, 0.0, 0.0},
    {0.5417, 810, 0.0, 0.0},
    {0.5833, 811, 0.0, 0.0},
    {0.625, 812, 0.0, 0.0},
    {0.6667, 813, 0.0, 0.0},
    {0.7083, 814, 0.0, 0.0},
    {0.75, 815, 0.0, 0.0},
    {0.7917, 816, 0.0, 0.0},
    {0.0, 817, 0.0, 0.0},
    {0.0417, 818, 0.0, 0.0},
    {0.0833, 819, 0.0, 0.0},
    {0.125, 820, 0.0, 0.0},
    {0.1667, 821, 0.0, 0.0},
    {0.2083, 822, 0.0, 0.0},
    {0.25, 823, 0.0, 0.0},
    {0.2917, 824, 0.0, 0.0},
    {0.3333, 825, 0.0, 0.0},
    {0.375, 826, 0.0, 0.0},
    {0.4167, 827, 0.0, 0.0},
    {0.4583, 828, 0.0, 0.0},
    {0.5, 829, 0.0, 0.0},
    {0.5417, 830, 0.0, 0.0},
    {0.0, 831, 0.0, 0.0},
    {0.0417, 832, 0.0, 0.0},
    {0.0833, 833, 0.0, 0.0},
    {0.125, 834, 0.0, 0.0},
    {0.1667, 835, 0.0, 0.0},
    {0.2083, 836, 0.0, 0.0},
    {0.25, 837, 0.0, 0.0},
    {0.2917, 838, 0.0, 0.0},
    {0.3333, 839, 0.0, 0.0},
    {0.375, 840, 0.0, 0.0},
    {0.4167, 841, 0.0, 0.0},
    {0.4583, 842, 0.0, 0.0},
    {0.5, 843, 0.0, 0.0},
    {0.5417, 844, 0.0, 0.0},
    {0.5833, 845, 0.0, 0.0},
    {0.625, 846, 0.0, 0.0},
    {0.6667, 847, 0.0, 0.0},
    {0.7083, 848, 0.0, 0.0},
    {0.75, 849, 0.0, 0.0},
    {0.7917, 850, 0.0, 0.0},
    {0.8333, 851, 0.0, 0.0},
    {0.875, 852, 0.0, 0.0},
    {0.9167, 853, 0.0, 0.0},
    {0.0, 854, 0.0, 0.0},
    {0.0417, 855, 0.0, 0.0},
    {0.0833, 856, 0.0, 0.0},
    {0.125, 857, 0.0, 0.0},
    {0.1667, 858, 0.0, 0.0},
    {0.2083, 859, 0.0, 0.0},
    {0.25, 860, 0.0, 0.0},
    {0.2917, 861, 0.0, 0.0},
    {0.3333, 862, 0.0, 0.0},
    {0.375, 863, 0.0, 0.0},
    {0.4167, 864, 0.0, 0.0},
    {0.4583, 865, 0.0, 0.0},
    {0.5, 866, 0.0, 0.0},
    {0.5417, 867, 0.0, 0.0},
    {0.5833, 868, 0.0, 0.0},
    {0.625, 869, 0.0, 0.0},
    {0.6667, 870, 0.0, 0.0},
    {0.7083, -1, 0.0, 0.0},
    {0.0, 871, 0.0, 0.0},
    {0.0417, 872, 0.0, 0.0},
    {0.0833, 873, 0.0, 0.0},
    {0.125, 874, 0.0, 0.0},
    {0.1667, 875, 0.0, 0.0},
    {0.2083, 876, 0.0, 0.0},
    {0.25, 877, 0.0, 0.0},
    {0.2917, 878, 0.0, 0.0},
    {0.3333, 879, 0.0, 0.0},
    {0.375, 880, 0.0, 0.0},
    {0.4167, 881, 0.0, 0.0},
    {0.4583, 882, 0.0, 0.0},
    {0.5, 883, 0.0, 0.0},
    {0.5417, 884, 0.0, 0.0},
    {0.5833, 885, 0.0, 0.0},
    {0.625, 886, 0.0, 0.0},
    {0.6667, 887, 0.0, 0.0},
    {0.7083, 888, 0.0, 0.0},
    {0.75, 889, 0.0, 0.0},
    {0.7917, 890, 0.0, 0.0},
    {0.0, 891, 0.0, 0.0},
    {0.0417, 892, 0.0, 0.0},
    {0.0833, 893, 0.0, 0.0},
    {0.125, 894, 0.0, 0.0},
    {0.1667, 895, 0.0, 0.0},
    {0.2083, 896, 0.0, 0.0},
    {0.25, 897, 0.0, 0.0},
    {0.2917, 898, 0.0, 0.0},
    {0.3333, 899, 0.0, 0.0},
    {0.375, 900, 0.0, 0.0},
    {0.4167, 901, 0.0, 0.0},
    {0.4583, 902, 0.0, 0.0},
    {0.5, 903, 0.0, 0.0},
    {0.5417, 904, 0.0, 0.0},
    {0.5833, 905, 0.0, 0.0},
    {0.625, 906, 0.0, 0.0},
    {0.6667, 907, 0.0, 0.0},
    {0.7083, 908, 0.0, 0.0},
    {0.75, 909, 0.0, 0.0},
    {0.0, 910, 0.0, 0.0},
    {0.0417, 911, 0.0, 0.0},
    {0.0833, 912, 0.0, 0.0},
    {0.125, 913, 0.0, 0.0},
    {0.1667, 914, 0.0, 0.0},
    {0.2083, 915, 0.0, 0.0},
    {0.25, 916, 0.0, 0.0},
    {0.2917, 917, 0.0, 0.0},
    {0.3333, 918, 0.0, 0.0},
    {0.375, 919, 0.0, 0.0},
    {0.4167, 920, 0.0, 0.0},
    {0.0, 921, 0.0, 0.0},
    {0.0417, 922, 0.0, 0.0},
    {0.0833, 923, 0.0, 0.0},
    {0.125, 924, 0.0, 0.0},
    {0.1667, 925, 0.0, 0.0},
    {0.2083, 926, 0.0, 0.0},
    {0.25, 927, 0.0, 0.0},
    {0.2917, 928, 0.0, 0.0},
    {0.3333, 929, 0.0, 0.0},
    {0.375, 930, 0.0, 0.0},
    {0.4167, 931, 0.0, 0.0},
    {0.0, 932, 0.0, 0.0},
    {0.0417, 933, 0.0, 0.0},
    {0.0833, 934, 0.0, 0.0},
    {0.125, 935, 0.0, 0.0},
    {0.1667, 936, 0.0, 0.0},
    {0.2083, 937, 0.0, 0.0},
    {0.25, 938, 0.0, 0.0},
    {0.2917, 939, 0.0, 0.0},
    {0.3333, 940, 0.0, 0.0},
    {0.375, 941, 0.0, 0.0},
    {0.4167, 942, 0.0, 0.0},
    {0.4583, 943, 0.0, 0.0},
    {0.5, 944, 0.0, 0.0},
    {0.5417, 945, 0.0, 0.0},
    {0.5833, 946, 0.0, 0.0},
    {0.0, 947, 0.0, 0.0},
    {0.0417, 948, 0.0, 0.0},
    {0.0833, 949, 0.0, 0.0},
    {0.125, 950, 0.0, 0.0},
    {0.1667, 951, 0.0, 0.0},
    {0.2083, 952, 0.0, 0.0},
    {0.25, 953, 0.0, 0.0},
    {0.2917, 954, 0.0, 0.0},
    {0.3333, 955, 0.0, 0.0},
    {0.375, 956, 0.0, 0.0},
    {0.4167, 957, 0.0, 0.0},
    {0.4583, 958, 0.0, 0.0},
    {0.5, 959, 0.0, 0.0},
    {0.5417, 960, 0.0, 0.0},
    {0.0, 961, 0.0, 0.0},
    {0.0417, 962, 0.0, 0.0},
    {0.0833, 963, 0.0, 0.0},
    {0.125, 964, 0.0, 0.0},
    {0.1667, 965, 0.0, 0.0},
    {0.2083, 966, 0.0, 0.0},
    {0.25, 967, 0.0, 0.0},
    {0.2917, 968, 0.0, 0.0},
    {0.3333, 969, 0.0, 0.0},
    {0.375, 970, 0.0, 0.0},
    {0.4167, 971, 0.0, 0.0},
    {0.4583, 972, 0.0, 0.0},
    {0.5, 973, 0.0, 0.0},
    {0.5417, 974, 0.0, 0.0},
    {0.5833, 975, 0.0, 0.0},
    {0.0, 976, 0.0, 0.0},
    {0.0417, 977, 0.0, 0.0},
    {0.0833, 978, 0.0, 0.0},
    {0.125, 979, 0.0, 0.0},
    {0.1667, 980, 0.0, 0.0},
    {0.2083, 981, 0.0, 0.0},
    {0.25, 982, 0.0, 0.0},
    {0.2917, 983, 0.0, 0.0},
    {0.3333, 984, 0.0, 0.0},
    {0.375, 985, 0.0, 0.0},
    {0.4167, 986, 0.0, 0.0},
    {0.4583, 987, 0.0, 0.0},
    {0.5, 988, 0.0, 0.0},
    {0.5417, 989, 0.0, 0.0},
};
const TreeEnTrack TREE_EN_TRACKS[160] = {
    {0, 3, 0, 7, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {3, 7, 0, 7, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {10, 10, 0, 7, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {20, 4, 0, 7, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {24, 4, 0, 1, 0.0, 0.0, 270.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // FX
    {28, 6, 5, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // BeetleSprite
    {34, 19, 5, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // BeetleSprite
    {53, 9, 5, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // BeetleSprite
    {62, 20, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {82, 9, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {91, 6, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {97, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {100, 5, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {105, 5, 1, 1, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // Top
    {110, 8, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {118, 8, 1, 1, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // Top
    {126, 4, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {130, 4, 1, 1, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // Top
    {134, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {137, 6, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {143, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {144, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {152, 5, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {157, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {169, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {177, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {178, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {190, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {191, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {199, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {211, 5, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {216, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {217, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {225, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {237, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {245, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {246, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {258, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {266, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {267, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {279, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {280, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {288, 5, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {293, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {305, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {313, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {314, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {326, 12, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {338, 1, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {339, 8, 0, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {347, 3, 4, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_A
    {350, 10, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {360, 3, 4, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_A
    {363, 17, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {380, 3, 4, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_A
    {383, 10, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {393, 3, 4, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_A
    {396, 17, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {413, 3, 4, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_A
    {416, 3, 1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_B
    {419, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {422, 10, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {432, 3, 1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_B
    {435, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {438, 8, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {446, 3, 1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_B
    {449, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {452, 10, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {462, 3, 1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_B
    {465, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {468, 8, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {476, 3, 1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_B
    {479, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {482, 3, 2, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_5_C
    {485, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_4_C
    {488, 11, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {499, 3, 2, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_5_C
    {502, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_4_C
    {505, 12, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {517, 3, 2, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_5_C
    {520, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_4_C
    {523, 11, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {534, 3, 2, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_5_C
    {537, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_4_C
    {540, 12, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {552, 3, 2, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_5_C
    {555, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_4_C
    {558, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {561, 3, -1, 2, 0.0, 0.0, 126.1597, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {564, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {567, 3, -1, 2, 0.0, 0.0, 126.1597, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Left_B
    {570, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {573, 3, 400, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Right_A
    {576, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {579, 3, 400, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_2_Right_A
    {582, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {585, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_C
    {588, 3, 400, 2, 0.0, 0.0, 11.3846, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_C
    {591, 3, 0, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {594, 3, -1, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_1_C
    {597, 3, 400, 2, 0.0, 0.0, 11.3846, 1.0, 1.0, 1.0, 1.0, 0.25, 0}, // Twigs_3_C
    {600, 8, 50, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {608, 8, 50, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {616, 16, 50, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {632, 16, 50, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {648, 16, 50, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {664, 6, 0, 5, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {670, 6, 0, 5, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {676, 16, 0, 5, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {692, 6, 10, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 3}, // Pink
    {698, 6, 20, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1}, // Purple
    {704, 6, 30, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 2}, // Yellow
    {710, 6, 10, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 3}, // Pink
    {716, 6, 20, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1}, // Purple
    {722, 6, 30, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 2}, // Yellow
    {728, 6, 10, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 3}, // Pink
    {734, 6, 20, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1}, // Purple
    {740, 6, 30, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 2}, // Yellow
    {746, 6, 10, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 3}, // Pink
    {752, 6, 20, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1}, // Purple
    {758, 6, 30, 2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 2}, // Yellow
    {764, 10, 1, 5, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {774, 7, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {781, 16, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {797, 16, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {813, 8, 1, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {821, 8, 1, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {829, 8, 1, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {837, 8, 1, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {845, 8, 2, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {853, 8, 2, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {861, 8, 2, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {869, 8, 2, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {877, 8, 3, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {885, 8, 3, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {893, 8, 3, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {901, 8, 3, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {909, 8, 4, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {917, 8, 4, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {925, 6, 4, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {931, 8, 4, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {939, 8, 5, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {947, 8, 5, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {955, 8, 5, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {963, 8, 5, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {971, 9, -1, 0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {980, 16, 0, 1, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {996, 5, 0, 1, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1001, 20, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1021, 14, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1035, 23, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1058, 18, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1076, 20, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1096, 19, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1115, 11, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1126, 11, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1137, 15, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1152, 14, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1166, 15, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
    {1181, 14, 0, 6, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0}, // (raiz)
};
const TreeEnClip TREE_EN_CLIPS[125] = {
    {0.0, 0.0, 0, 0, 0}, // WOODPECKER_FALSE
    {0.25, 0.25, 1, 1, 0}, // WOODPECKER_ATTACK_WARNING
    {0.2917, 0.2917, 1, 1, 1}, // WOODPECKER_ATTACK
    {0.4167, 0.4167, 1, 1, 2}, // WOODPECKER_MOVING_UP
    {0.1333, 0.1333, 1, 1, 3}, // WOODPECKER_MOVING_DOWN
    {0.0, 0.0, 0, 0, 4}, // WOODPECKER_L1_FALSE
    {0.1667, 0.1667, 1, 1, 4}, // WOODPECKER_L1_FX
    {0.25, 0.25, 0, 1, 5}, // BEETLE_IDLE
    {0.8333, 0.8333, 0, 1, 6}, // BEETLE_TURN
    {0.4167, 0.4167, 0, 1, 7}, // BEETLE_IDLE_2
    {0.8333, 0.8333, 1, 1, 8}, // DRAGONFLY_IDLE
    {0.375, 0.375, 1, 1, 9}, // DRAGONFLY_WARNING_START
    {0.25, 0.25, 1, 1, 10}, // DRAGONFLY_WARNING_LOOP
    {0.125, 0.125, 1, 1, 11}, // DRAGONFLY_WARNING_END
    {0.2083, 0.2083, 1, 2, 12}, // DRAGONFLY_ATTACK_START
    {0.3333, 0.3333, 1, 2, 14}, // DRAGONFLY_ATTACK_LOOP
    {0.1667, 0.1667, 1, 2, 16}, // DRAGONFLY_ATTACK_END
    {0.125, 0.125, 1, 1, 18}, // DRAGONFLY_ATTACK_TO_IDLE
    {0.25, 0.25, 1, 1, 19}, // DRAGONFLY_DEATH
    {0.0, 0.0, 0, 0, 20}, // MOSQUITO_PICK_TYPE
    {0.0417, 0.0417, 1, 1, 20}, // MOSQUITO_AA_TRANS
    {0.3333, 0.3333, 1, 1, 21}, // MOSQUITO_AA_STRUGGLE
    {0.2083, 0.2083, 1, 1, 22}, // MOSQUITO_A_DEATH
    {0.5, 0.5, 1, 1, 23}, // MOSQUITO_AB_IDLE
    {0.3333, 0.3333, 1, 1, 24}, // MOSQUITO_AB_STRUGGLE
    {0.0417, 0.0417, 1, 1, 25}, // MOSQUITO_AB_TRANS
    {0.5, 0.5, 1, 1, 26}, // MOSQUITO_AC_IDLE
    {0.0417, 0.0417, 1, 1, 27}, // MOSQUITO_AC_TRANS
    {0.3333, 0.3333, 1, 1, 28}, // MOSQUITO_AC_STRUGGLE
    {0.5, 0.5, 1, 1, 29}, // MOSQUITO_BA_IDLE
    {0.2083, 0.2083, 1, 1, 30}, // MOSQUITO_B_DEATH
    {0.0417, 0.0417, 1, 1, 31}, // MOSQUITO_BA_TRANS
    {0.3333, 0.3333, 1, 1, 32}, // MOSQUITO_BA_STRUGGLE
    {0.5, 0.5, 1, 1, 33}, // MOSQUITO_BB_IDLE
    {0.3333, 0.3333, 1, 1, 34}, // MOSQUITO_BB_STRUGGLE
    {0.0417, 0.0417, 1, 1, 35}, // MOSQUITO_BB_TRANS
    {0.5, 0.5, 1, 1, 36}, // MOSQUITO_BC_IDLE
    {0.3333, 0.3333, 1, 1, 37}, // MOSQUITO_BC_STRUGGLE
    {0.0417, 0.0417, 1, 1, 38}, // MOSQUITO_BC_TRANS
    {0.5, 0.5, 1, 1, 39}, // MOSQUITO_CA_IDLE
    {0.0417, 0.0417, 1, 1, 40}, // MOSQUITO_CA_TRANS
    {0.3333, 0.3333, 1, 1, 41}, // MOSQUITO_CA_STRUGGLE
    {0.2083, 0.2083, 1, 1, 42}, // MOSQUITO_C_DEATH
    {0.5, 0.5, 1, 1, 43}, // MOSQUITO_CB_IDLE
    {0.3333, 0.3333, 1, 1, 44}, // MOSQUITO_CB_STRUGGLE
    {0.0417, 0.0417, 1, 1, 45}, // MOSQUITO_CB_TRANS
    {0.5, 0.5, 1, 1, 46}, // MOSQUITO_CC_IDLE
    {0.5, 0.5, 1, 1, 47}, // MOSQUITO_AA_IDLE
    {0.0417, 0.0417, 1, 1, 48}, // MOSQUITO_CC_TRANS
    {0.3333, 0.3333, 1, 1, 49}, // MOSQUITO_CC_STRUGGLE
    {0.0, 0.0, 0, 1, 50}, // LOG_A_PICK
    {0.4167, 0.4167, 1, 2, 51}, // LOG_A_A_ATTACK_LEGS
    {0.7083, 0.7083, 1, 2, 53}, // LOG_A_A_IDLE
    {0.4167, 0.4167, 1, 2, 55}, // LOG_A_A_ATTACK
    {0.7083, 0.7083, 1, 2, 57}, // LOG_A_A_IDLE_LEGS
    {0.0, 0.0, 0, 2, 59}, // LOG_B_PICK
    {0.4167, 0.4167, 1, 3, 61}, // LOG_B_B_ATTACK
    {0.4167, 0.4167, 1, 3, 64}, // LOG_B_B_LEGS_IDLE
    {0.4167, 0.4167, 1, 3, 67}, // LOG_B_B_LEGS_ATTACK
    {0.4167, 0.4167, 1, 3, 70}, // LOG_B_B_IDLE
    {0.0, 0.0, 0, 2, 73}, // LOG_C_PICK
    {0.4583, 0.4583, 1, 3, 75}, // LOG_C_C_LEGS_ATTACK
    {0.5833, 0.5833, 1, 3, 78}, // LOG_C_C_IDLE
    {0.4583, 0.4583, 1, 3, 81}, // LOG_C_C_ATTACK
    {0.5833, 0.5833, 1, 3, 84}, // LOG_C_C_LEGS_IDLE
    {0.25, 0.25, 1, 2, 87}, // LOG_D_ANIM_PLATFORMING_LOG_D_IDLE
    {0.25, 0.25, 1, 2, 89}, // LOG_D_ANIM_PLATFORMING_LOG_D__LEGSIDLE
    {0.25, 0.25, 1, 2, 91}, // LOG_E_ANIM_PLATFORMING_LOG_E_IDLE
    {0.25, 0.25, 1, 2, 93}, // LOG_E_ANIM_PLATFORMING_LOG_E_LEGS_IDLE
    {0.25, 0.25, 1, 3, 95}, // LOG_F_ANIM_PLATFORMING_LOG_F_IDLE
    {0.25, 0.25, 1, 3, 98}, // LOG_F_ANIM_PLATFORMING_LOG_F_LEGS_IDLE
    {0.3333, 0.3333, 1, 1, 101}, // LADYBUG_FAST_GROUND
    {0.3333, 0.3333, 1, 1, 102}, // LADYBUG_FAST_BOUNCE
    {0.6667, 0.6667, 1, 1, 103}, // LADYBUG_SLOW_GROUND
    {0.6667, 0.6667, 1, 1, 104}, // LADYBUG_SLOW_BOUNCE
    {0.6667, 0.6667, 1, 1, 105}, // LADYBUG_PINK_SLOW_GROUND
    {0.0, 0.0, 0, 0, 106}, // LOG_SHOT_START
    {0.25, 0.25, 1, 1, 106}, // LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE
    {0.25, 0.25, 1, 1, 107}, // LOG_SHOT_ANIM_PLATFORMING_LOG_PROJECTILE_PINK
    {0.6667, 0.6667, 1, 1, 108}, // DF_SHOT_ANIM_LEVEL_DICE_PALACE_CIGAR_BULLET
    {0.0, 0.0, 0, 0, 109}, // BUTTERFLY_PICK
    {0.3333, 0.3333, 1, 3, 109}, // BUTTERFLY_P2
    {0.3333, 0.3333, 1, 3, 112}, // BUTTERFLY_P3
    {0.3333, 0.3333, 1, 3, 115}, // BUTTERFLY_P4
    {0.3333, 0.3333, 1, 3, 118}, // BUTTERFLY_P1
    {0.4167, 0.375, 0, 1, 121}, // LOG_PUFF_ANIM_PLATFORMING_LOG_PUFF
    {0.2917, 0.25, 1, 1, 122}, // LOG_FX_ANIM_PLATFORMING_LOG_FX
    {0.6667, 0.625, 1, 1, 123}, // LOG_EXPLODE_ANIM_PLATFORMING_EXPLODE_FX
    {0.6667, 0.625, 1, 1, 124}, // DF_SHOT_FX_ANIM_LEVEL_DICE_PALACE_CIGAR_BULLET_FX
    {0.3333, 0.3333, 1, 1, 125}, // LOG_PIECE_1_A_ANIM_PLATFORMING_LOG_PIECE_1_A
    {0.3333, 0.3333, 1, 1, 126}, // LOG_PIECE_1_B_ANIM_PLATFORMING_LOG_PIECE_1_B
    {0.3333, 0.3333, 1, 1, 127}, // LOG_PIECE_1_C_ANIM_PLATFORMING_LOG_PIECE_1_C
    {0.3333, 0.3333, 1, 1, 128}, // LOG_PIECE_1_D_ANIM_PLATFORMING_LOG_PIECE_1_D
    {0.3333, 0.3333, 1, 1, 129}, // LOG_PIECE_2_A_ANIM_PLATFORMING_LOG_PIECE_2_A
    {0.3333, 0.3333, 1, 1, 130}, // LOG_PIECE_2_B_ANIM_PLATFORMING_LOG_PIECE_2_B
    {0.3333, 0.3333, 1, 1, 131}, // LOG_PIECE_2_C_ANIM_PLATFORMING_LOG_PIECE_2_C
    {0.3333, 0.3333, 1, 1, 132}, // LOG_PIECE_2_D_ANIM_PLATFORMING_LOG_PIECE_2_D
    {0.3333, 0.3333, 1, 1, 133}, // LOG_PIECE_3_A_ANIM_PLATFORMING_LOG_PIECE_3_A
    {0.3333, 0.3333, 1, 1, 134}, // LOG_PIECE_3_B_ANIM_PLATFORMING_LOG_PIECE_3_B
    {0.3333, 0.3333, 1, 1, 135}, // LOG_PIECE_3_C_ANIM_PLATFORMING_LOG_PIECE_3_C
    {0.3333, 0.3333, 1, 1, 136}, // LOG_PIECE_3_D_ANIM_PLATFORMING_LOG_PIECE_3_D
    {0.3333, 0.3333, 1, 1, 137}, // LOG_PIECE_4_A_ANIM_PLATFORMING_LOG_PIECE_4_A
    {0.3333, 0.3333, 1, 1, 138}, // LOG_PIECE_4_B_ANIM_PLATFORMING_LOG_PIECE_4_B
    {0.25, 0.25, 1, 1, 139}, // LOG_PIECE_4_C_ANIM_PLATFORMING_LOG_PIECE_4_C
    {0.3333, 0.3333, 1, 1, 140}, // LOG_PIECE_4_D_ANIM_PLATFORMING_LOG_PIECE_4_D
    {0.3333, 0.3333, 1, 1, 141}, // LOG_PIECE_5_A_ANIM_PLATFORMING_LOG_PIECE_5_A
    {0.0, 0.0, 0, 0, 142}, // LOG_PIECE_5_A_ANIM_PLATFORMING_LOG_PIECE_5_B
    {0.3333, 0.3333, 1, 1, 142}, // LOG_PIECE_5_B_ANIM_PLATFORMING_LOG_PIECE_5_B
    {0.3333, 0.3333, 1, 1, 143}, // LOG_PIECE_5_C_ANIM_PLATFORMING_LOG_PIECE_5_C
    {0.3333, 0.3333, 1, 1, 144}, // LOG_PIECE_5_D_ANIM_PLATFORMING_LOG_PIECE_5_D
    {0.375, 0.375, 1, 1, 145}, // PROPELLER
    {0.6667, 0.6667, 1, 1, 146}, // COIN_IDLE
    {0.7083, 0.6667, 1, 1, 147}, // COIN_DEATH
    {1.0833, 0.8333, 0, 1, 148}, // BIG_EXPLOSION_A
    {0.875, 0.5833, 0, 1, 149}, // BIG_EXPLOSION_B
    {1.2083, 0.9583, 0, 1, 150}, // BIG_EXPLOSION_C
    {0.75, 0.7083, 0, 1, 151}, // SMALL_EXPLOSION_A
    {0.875, 0.8333, 0, 1, 152}, // SMALL_EXPLOSION_B
    {0.8333, 0.7917, 0, 1, 153}, // SMALL_EXPLOSION_C
    {0.8333, 0.4583, 0, 1, 154}, // BIG_LIGHTNING
    {0.7917, 0.4583, 0, 1, 155}, // SMALL_LIGHTNING
    {0.9583, 0.625, 0, 1, 156}, // BIG_STARS_A
    {0.9583, 0.5833, 0, 1, 157}, // BIG_STARS_B
    {0.9167, 0.625, 0, 1, 158}, // SMALL_STARS_A
    {0.875, 0.5833, 0, 1, 159}, // SMALL_STARS_B
};
