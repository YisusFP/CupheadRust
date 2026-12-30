#pragma once
// GENERADO desde los AnimationClip de cuphead-unity-pruebas (m_PPtrCurves) y los nombres de
// sprite de potato_atlas.h / onion_atlas.h / carrot_atlas.h. Un valor por frame de 24 fps = indice global en
// POTATO_FRAMES / ONION_FRAMES / CARROT_FRAMES; -1 = sprite nulo. Si el atlas no trae el sprite exacto se usa el
// mas cercano de la misma familia (numero menor), anotado como "sustituye N->M".
#include <cstdint>

struct VeggiesKf
{
    const int16_t *f;
    uint16_t len;
    bool loop;
};

// anim_level_veggies_potato_idle.anim: 13 frames @24fps, loop=1
static const int16_t POTATO_KF_IDLE_F[13] = {0, 0, 0, 1, 3, 3, 3, 4, 4, 3, 3, 1, 0};
static const VeggiesKf POTATO_KF_IDLE = {POTATO_KF_IDLE_F, 13, true};

// anim_level_veggies_potato_death: 85 frames @24fps, loop=0
static const int16_t POTATO_KF_DEATH_F[85] = {50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 57, 91, 58, 92, 59, 93, 60, 94, 61, 95, 62, 96, 63, 97, 64, 98, 65, 99, 66, 100, 67, 101, 68, 102, 69, 103, 70, 104, 71, 105, 72, 106, 73, 107, 74, -1, -1, -1, -1, -1};
static const VeggiesKf POTATO_KF_DEATH = {POTATO_KF_DEATH_F, 85, false};

// anim_level_veggies_onion_in.anim: 67 frames @24fps, loop=0
static const int16_t ONION_KF_IN_F[67] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 33, 33, 34, 35, 36, 35, 34, 37, 34, 36, 35, 37, 34, 36, 35, 38, 39, 39, 39, 39, 40, 41, 41, 42, 42, 43, 43, 44, 44, 42, 42, 43, 45};
static const VeggiesKf ONION_KF_IN = {ONION_KF_IN_F, 67, false};

// anim_level_veggies_onion_in_idle: 38 frames @24fps, loop=1
static const int16_t ONION_KF_IN_IDLE_F[38] = {181, 2, 0, 182, 1, 183, 0, 182, 1, 183, 0, 182, 1, 183, 2, 181, 3, 184, 4, 185, 5, 186, 6, 187, 7, 186, 6, 187, 7, 186, 6, 187, 7, 5, 185, 4, 184, 3};
static const VeggiesKf ONION_KF_IN_IDLE = {ONION_KF_IN_IDLE_F, 38, true};

// anim_level_veggies_onion_sad_start: 31 frames @24fps, loop=0
static const int16_t ONION_KF_SAD_START_F[31] = {88, 188, 86, 86, 189, 189, 87, 87, 190, 86, 86, 189, 189, 87, 87, 190, 86, 86, 189, 189, 87, 87, 190, 91, 191, 92, 192, 8, 9, 10, 11};
static const VeggiesKf ONION_KF_SAD_START = {ONION_KF_SAD_START_F, 31, false};

// anim_level_veggies_onion_sad_cry_attack.anim: 4 frames @24fps, loop=1
static const int16_t ONION_KF_CRY_ATTACK_F[4] = {12, 13, 14, 15};
static const VeggiesKf ONION_KF_CRY_ATTACK = {ONION_KF_CRY_ATTACK_F, 4, true};

// anim_level_veggies_onion_sad_cry_break: 22 frames @24fps, loop=0
static const int16_t ONION_KF_CRY_BREAK_F[22] = {92, 191, 91, 193, 90, 194, 89, 89, 89, 89, 89, 194, 90, 193, 91, 191, 92, 192, 8, 9, 10, 11};
static const VeggiesKf ONION_KF_CRY_BREAK = {ONION_KF_CRY_BREAK_F, 22, false};

// anim_level_veggies_onion_die: 62 frames @24fps, loop=0
static const int16_t ONION_KF_DIE_F[62] = {46, 195, 47, 196, 48, 197, 48, 196, 47, 195, 46, 195, 47, 196, 48, 197, 48, 196, 47, 195, 46, 195, 47, 196, 48, 197, 48, 196, 47, 195, 54, 198, 55, 199, 56, 200, 57, 201, 58, 202, 59, 203, 60, 204, 61, 205, 62, 206, 63, 207, 64, 208, 65, 209, 66, 210, 67, 211, 68, 212, 69, 213};
static const VeggiesKf ONION_KF_DIE = {ONION_KF_DIE_F, 62, false};

// anim_level_veggies_onion_bashful_exit: 90 frames @24fps, loop=0
static const int16_t ONION_KF_BASHFUL_F[90] = {181, 2, 0, 182, 1, 183, 2, 181, 3, 184, 93, 214, 214, 94, 94, 94, 94, 94, 94, 94, 215, 95, 216, 96, 217, 97, 97, 218, 98, 219, 99, 99, 219, 98, 218, 218, 97, 97, 218, 98, 219, 99, 99, 219, 98, 218, 218, 97, 97, 218, 98, 219, 99, 99, 219, 98, 218, 218, 100, 220, 101, 221, 102, 222, 103, 223, 104, 224, 105, 225, 106, 226, 107, 227, 108, 228, 109, 229, 110, 230, 111, 231, 112, 232, 113, 233, 114, 234, 115, 235};
static const VeggiesKf ONION_KF_BASHFUL = {ONION_KF_BASHFUL_F, 90, false};

// anim_level_veggies_onion_in.anim (Arms): 67 frames @24fps, loop=0
static const int16_t ONION_KF_ARMS_IN_F[67] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 157, 158, 159, 160, 161, 161, 161, 162, 163, 164, 163, 162, 165, 162, 164, 163, 165, 162, 164, 163, 166, 167, 167, 167, 167, 168, 169, 169, 170, 170, 171, 171, 172, 172, 170, 170, 171, 173};
static const VeggiesKf ONION_KF_ARMS_IN = {ONION_KF_ARMS_IN_F, 67, false};

// anim_level_veggies_onion_bashful_exit.anim (Arms): 90 frames @24fps, loop=0
static const int16_t ONION_KF_ARMS_BASHFUL_F[90] = {154, 153, 149, 150, 151, 152, 153, 154, 155, 156, 174, 175, 175, 176, 176, 176, 176, 176, 176, 176, 177, 178, 179, 180, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
static const VeggiesKf ONION_KF_ARMS_BASHFUL = {ONION_KF_ARMS_BASHFUL_F, 90, false};

// anim_level_veggies_onion_tear_projectile_a.anim: 6 frames @24fps, loop=1
static const int16_t ONION_KF_TEAR_F[6] = {16, 16, 17, 17, 18, 18};
static const VeggiesKf ONION_KF_TEAR = {ONION_KF_TEAR_F, 6, true};

// anim_level_veggies_onion_tear_projectile_pink.anim: 6 frames @24fps, loop=0
static const int16_t ONION_KF_PINK_F[6] = {19, 19, 20, 20, 21, 21};
static const VeggiesKf ONION_KF_PINK = {ONION_KF_PINK_F, 6, false};

// anim_level_veggies_onion_tear_projectile_death_a: 7 frames @24fps, loop=0
static const int16_t ONION_KF_TEAR_DIE_F[7] = {125, 236, 126, 237, 127, 238, 128};
static const VeggiesKf ONION_KF_TEAR_DIE = {ONION_KF_TEAR_DIE_F, 7, false};

// anim_level_veggies_carrot_idle: 22 frames @24fps, loop=1
static const int16_t CARROT_KF_IDLE_F[22] = {0, 135, 136, 1, 137, 138, 2, 139, 140, 3, 141, 142, 4, 143, 144, 5, 145, 146, 6, 147, 148, 7};
static const VeggiesKf CARROT_KF_IDLE = {CARROT_KF_IDLE_F, 22, true};

// anim_level_veggies_carrot_attack_start.anim: 10 frames @24fps, loop=0
static const int16_t CARROT_KF_ATTACK_START_F[10] = {65, 77, 66, 75, 67, 73, 68, 71, 71, 69};
static const VeggiesKf CARROT_KF_ATTACK_START = {CARROT_KF_ATTACK_START_F, 10, false};

// anim_level_veggies_carrot_attack_idle (Sprite + Eyes): 12 frames @24fps, loop=1
static const int16_t CARROT_KF_ATTACK_IDLE_F[12] = {8, 8, 9, 9, 10, 10, 11, 11, 170, 170, 13, 13};
static const VeggiesKf CARROT_KF_ATTACK_IDLE = {CARROT_KF_ATTACK_IDLE_F, 12, true};

// anim_level_veggies_carrot_attack_end.anim: 9 frames @24fps, loop=0
static const int16_t CARROT_KF_ATTACK_END_F[9] = {69, 71, 68, 73, 67, 75, 66, 77, 65};
static const VeggiesKf CARROT_KF_ATTACK_END = {CARROT_KF_ATTACK_END_F, 9, false};

// anim_level_veggies_carrot_death.anim: 35 frames @24fps, loop=1
static const int16_t CARROT_KF_DEATH_F[35] = {45, 45, 45, 46, 47, 48, 49, 50, 50, 51, 51, 52, 53, 54, 55, 56, 57, 57, 57, 57, 57, 56, 55, 54, 53, 52, 52, 51, 51, 50, 49, 48, 47, 46, 45};
static const VeggiesKf CARROT_KF_DEATH = {CARROT_KF_DEATH_F, 35, true};

// anim_level_veggies_carrot_in: 47 frames @24fps, loop=0
static const int16_t CARROT_KF_IN_F[47] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 32, 149, 33, 150, 34, 151, 35, 152, 36, 153, 37, 154, 38, 155, 39, 156, 40, 157, 41, 158, 42, 159, 43, 160, 44};
static const VeggiesKf CARROT_KF_IN = {CARROT_KF_IN_F, 47, false};

// anim_level_veggies_carrot_hypno_effect_a: 18 frames @24fps, loop=0
static const int16_t CARROT_KF_SPARK_F[18] = {79, 161, 80, 162, 81, 163, 82, 164, 83, 165, 84, 166, 85, 167, 86, 168, 87, 169};
static const VeggiesKf CARROT_KF_SPARK = {CARROT_KF_SPARK_F, 18, false};

// anim_level_veggies_carrot_projectile_in.anim (Sprite): 6 frames @24fps, loop=1
static const int16_t CARROT_KF_BOMB_F[6] = {14, 15, 16, 17, 18, 19};
static const VeggiesKf CARROT_KF_BOMB = {CARROT_KF_BOMB_F, 6, true};

// anim_level_veggies_carrot_projectile_dead_a: 14 frames @24fps, loop=0
static const int16_t CARROT_KF_BOMB_DEATH_A_F[14] = {58, 171, 59, 172, 60, 173, 61, 174, 62, 175, 63, 176, 64, 177};
static const VeggiesKf CARROT_KF_BOMB_DEATH_A = {CARROT_KF_BOMB_DEATH_A_F, 14, false};

// anim_level_veggies_carrot_projectile_dead_b.anim (Sprite): 10 frames @24fps, loop=0
static const int16_t CARROT_KF_BOMB_DEATH_B_F[10] = {125, 126, 127, 128, 129, 130, 131, 132, 133, 134};
static const VeggiesKf CARROT_KF_BOMB_DEATH_B = {CARROT_KF_BOMB_DEATH_B_F, 10, false};

// anim_level_veggies_potato_spit_effect_a: 14 frames @24fps, loop=0
static const int16_t POTATO_KF_SPIT_FX_F[14] = {75, 108, 76, 109, 77, 110, 78, 111, 79, 112, 80, 113, 81, 114};
static const VeggiesKf POTATO_KF_SPIT_FX = {POTATO_KF_SPIT_FX_F, 14, false};

// anim_level_veggies_potato_projectile_a_death: 7 frames @24fps, loop=0
static const int16_t POTATO_KF_SHOT_DIE_F[7] = {82, 115, 83, 116, 84, 117, 85};
static const VeggiesKf POTATO_KF_SHOT_DIE = {POTATO_KF_SHOT_DIE_F, 7, false};

// anim_level_veggies_onion_in_idle (Arms): 38 frames @24fps, loop=1
static const int16_t ONION_KF_ARMS_IDLE_F[38] = {154, 153, 149, 150, 151, 152, 149, 150, 151, 152, 149, 150, 151, 152, 153, 154, 155, 156, 239, 240, 241, 242, 243, 244, 245, 242, 243, 244, 245, 242, 243, 244, 245, 241, 240, 239, 156, 155};
static const VeggiesKf ONION_KF_ARMS_IDLE = {ONION_KF_ARMS_IDLE_F, 38, true};

// anim_level_veggies_onion_in (Dirt): 67 frames @24fps, loop=0
static const int16_t ONION_KF_DIRT_IN_F[67] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
static const VeggiesKf ONION_KF_DIRT_IN = {ONION_KF_DIRT_IN_F, 67, false};

// anim_level_veggies_radish_intro: 46 frames @24fps, loop=0
static const int16_t RADISH_KF_INTRO_F[46] = {0, 75, 76, 1, 77, 78, 2, 79, 80, 3, 81, 82, 4, 83, 84, 5, 85, 86, 6, 87, 88, 7, 6, 87, 88, 7, 6, 87, 88, 7, 6, 87, 88, 7, 6, 87, 88, 7, 89, 90, 8, 91, 92, 9, 93, 94};
static const VeggiesKf RADISH_KF_INTRO = {RADISH_KF_INTRO_F, 46, false};

// anim_level_veggies_radish_move: 4 frames @24fps, loop=1
static const int16_t RADISH_KF_MOVE_F[4] = {10, 11, 12, 13};
static const VeggiesKf RADISH_KF_MOVE = {RADISH_KF_MOVE_F, 4, true};

// anim_level_veggies_radish_death: 63 frames @24fps, loop=0
static const int16_t RADISH_KF_DEATH_F[63] = {14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, -1};
static const VeggiesKf RADISH_KF_DEATH = {RADISH_KF_DEATH_F, 63, false};

// anim_level_veggies_radish_death (Leaves): 63 frames @24fps, loop=0
static const int16_t RADISH_KF_DEATH_LEAVES_F[63] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, -1, -1};
static const VeggiesKf RADISH_KF_DEATH_LEAVES = {RADISH_KF_DEATH_LEAVES_F, 63, false};

// anim_level_veggies_potato_shoot (Dirt_Front): 22 frames @24fps, loop=0
static const int16_t DIRT_KF_SHOOT_F[22] = {17, 17, 17, 17, 17, 17, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29};
static const VeggiesKf DIRT_KF_SHOOT = {DIRT_KF_SHOOT_F, 22, false};

inline int veggies_kf_frame(const VeggiesKf &kf, float t)
{
    int i = (t > 0.0f) ? (int)(t * 24.0f) : 0;
    if (kf.loop)
        i %= kf.len;
    else if (i >= kf.len)
        i = kf.len - 1;
    return kf.f[i];
}
