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

// anim_level_veggies_potato_death.anim: 85 frames @24fps, loop=0 | sustituye 1->0 3->2 5->4 7->6 9->8 11->10 13->12 15->14 17->16 19->18 21->20 23->22 25->24 27->26 29->28 31->30 33->32
static const int16_t POTATO_KF_DEATH_F[85] = {50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 50, 50, 51, 52, 53, 54, 55, 55, 56, 56, 55, 54, 53, 52, 51, 57, 57, 58, 58, 59, 59, 60, 60, 61, 61, 62, 62, 63, 63, 64, 64, 65, 65, 66, 66, 67, 67, 68, 68, 69, 69, 70, 70, 71, 71, 72, 72, 73, 73, 74, -1, -1, -1, -1, -1};
static const VeggiesKf POTATO_KF_DEATH = {POTATO_KF_DEATH_F, 85, false};

// anim_level_veggies_onion_in.anim: 67 frames @24fps, loop=0
static const int16_t ONION_KF_IN_F[67] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 33, 33, 34, 35, 36, 35, 34, 37, 34, 36, 35, 37, 34, 36, 35, 38, 39, 39, 39, 39, 40, 41, 41, 42, 42, 43, 43, 44, 44, 42, 42, 43, 45};
static const VeggiesKf ONION_KF_IN = {ONION_KF_IN_F, 67, false};

// anim_level_veggies_onion_in_idle.anim: 38 frames @24fps, loop=1 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13
static const int16_t ONION_KF_IN_IDLE_F[38] = {2, 2, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 5, 6, 6, 7, 5, 6, 6, 7, 5, 4, 4, 3, 3};
static const VeggiesKf ONION_KF_IN_IDLE = {ONION_KF_IN_IDLE_F, 38, true};

// anim_level_veggies_onion_sad_start.anim: 31 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 12->11 14->13
static const int16_t ONION_KF_SAD_START_F[31] = {88, 88, 86, 86, 86, 86, 87, 87, 87, 86, 86, 86, 86, 87, 87, 87, 86, 86, 86, 86, 87, 87, 87, 91, 91, 92, 92, 8, 9, 10, 11};
static const VeggiesKf ONION_KF_SAD_START = {ONION_KF_SAD_START_F, 31, false};

// anim_level_veggies_onion_sad_cry_attack.anim: 4 frames @24fps, loop=1
static const int16_t ONION_KF_CRY_ATTACK_F[4] = {12, 13, 14, 15};
static const VeggiesKf ONION_KF_CRY_ATTACK = {ONION_KF_CRY_ATTACK_F, 4, true};

// anim_level_veggies_onion_sad_cry_break.anim: 22 frames @24fps, loop=0 | sustituye 8->7 10->9 12->11 14->13
static const int16_t ONION_KF_CRY_BREAK_F[22] = {92, 91, 91, 90, 90, 89, 89, 89, 89, 89, 89, 89, 90, 90, 91, 91, 92, 92, 8, 9, 10, 11};
static const VeggiesKf ONION_KF_CRY_BREAK = {ONION_KF_CRY_BREAK_F, 22, false};

// anim_level_veggies_onion_die.anim: 62 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13 16->15 18->17 20->19 22->21 24->23 26->25 28->27 30->29 32->31
static const int16_t ONION_KF_DIE_F[62] = {46, 46, 47, 47, 48, 48, 48, 47, 47, 46, 46, 46, 47, 47, 48, 48, 48, 47, 47, 46, 46, 46, 47, 47, 48, 48, 48, 47, 47, 46, 54, 54, 55, 55, 56, 56, 57, 57, 58, 58, 59, 59, 60, 60, 61, 61, 62, 62, 63, 63, 64, 64, 65, 65, 66, 66, 67, 67, 68, 68, 69, 69};
static const VeggiesKf ONION_KF_DIE = {ONION_KF_DIE_F, 62, false};

// anim_level_veggies_onion_bashful_exit.anim: 90 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13 16->15 18->17 20->19 22->21 24->23 26->25 28->27 30->29 32->31
static const int16_t ONION_KF_BASHFUL_F[90] = {2, 2, 0, 0, 1, 1, 2, 2, 3, 3, 93, 93, 93, 94, 94, 94, 94, 94, 94, 94, 94, 95, 95, 96, 96, 97, 97, 97, 98, 98, 99, 99, 98, 98, 97, 97, 97, 97, 97, 98, 98, 99, 99, 98, 98, 97, 97, 97, 97, 97, 98, 98, 99, 99, 98, 98, 97, 97, 100, 100, 101, 101, 102, 102, 103, 103, 104, 104, 105, 105, 106, 106, 107, 107, 108, 108, 109, 109, 110, 110, 111, 111, 112, 112, 113, 113, 114, 114, 115, 115};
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

// anim_level_veggies_onion_tear_projectile_death_a.anim: 7 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5
static const int16_t ONION_KF_TEAR_DIE_F[7] = {125, 125, 126, 126, 127, 127, 128};
static const VeggiesKf ONION_KF_TEAR_DIE = {ONION_KF_TEAR_DIE_F, 7, false};

// anim_level_veggies_carrot_idle.anim: 22 frames @24fps, loop=1 | sustituye 2->1 3->1 5->4 6->4 8->7 9->7 11->10 12->10 14->13 15->13 17->16 18->16 20->19 21->19
static const int16_t CARROT_KF_IDLE_F[22] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 7};
static const VeggiesKf CARROT_KF_IDLE = {CARROT_KF_IDLE_F, 22, true};

// anim_level_veggies_carrot_attack_start.anim: 10 frames @24fps, loop=0
static const int16_t CARROT_KF_ATTACK_START_F[10] = {65, 77, 66, 75, 67, 73, 68, 71, 71, 69};
static const VeggiesKf CARROT_KF_ATTACK_START = {CARROT_KF_ATTACK_START_F, 10, false};

// anim_level_veggies_carrot_attack_idle.anim (Sprite + Eyes): 12 frames @24fps, loop=1 | sustituye 3->1
static const int16_t CARROT_KF_ATTACK_IDLE_F[12] = {8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
static const VeggiesKf CARROT_KF_ATTACK_IDLE = {CARROT_KF_ATTACK_IDLE_F, 12, true};

// anim_level_veggies_carrot_attack_end.anim: 9 frames @24fps, loop=0
static const int16_t CARROT_KF_ATTACK_END_F[9] = {69, 71, 68, 73, 67, 75, 66, 77, 65};
static const VeggiesKf CARROT_KF_ATTACK_END = {CARROT_KF_ATTACK_END_F, 9, false};

// anim_level_veggies_carrot_death.anim: 35 frames @24fps, loop=1
static const int16_t CARROT_KF_DEATH_F[35] = {45, 45, 45, 46, 47, 48, 49, 50, 50, 51, 51, 52, 53, 54, 55, 56, 57, 57, 57, 57, 57, 56, 55, 54, 53, 52, 52, 51, 51, 50, 49, 48, 47, 46, 45};
static const VeggiesKf CARROT_KF_DEATH = {CARROT_KF_DEATH_F, 35, true};

// anim_level_veggies_carrot_in.anim: 47 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13 16->15 18->17 20->19 22->21 24->23
static const int16_t CARROT_KF_IN_F[47] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 32, 32, 33, 33, 34, 34, 35, 35, 36, 36, 37, 37, 38, 38, 39, 39, 40, 40, 41, 41, 42, 42, 43, 43, 44};
static const VeggiesKf CARROT_KF_IN = {CARROT_KF_IN_F, 47, false};

// anim_level_veggies_carrot_hypno_effect_a.anim: 18 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13 16->15 18->17
static const int16_t CARROT_KF_SPARK_F[18] = {79, 79, 80, 80, 81, 81, 82, 82, 83, 83, 84, 84, 85, 85, 86, 86, 87, 87};
static const VeggiesKf CARROT_KF_SPARK = {CARROT_KF_SPARK_F, 18, false};

// anim_level_veggies_carrot_projectile_in.anim (Sprite): 6 frames @24fps, loop=1
static const int16_t CARROT_KF_BOMB_F[6] = {14, 15, 16, 17, 18, 19};
static const VeggiesKf CARROT_KF_BOMB = {CARROT_KF_BOMB_F, 6, true};

// anim_level_veggies_carrot_projectile_dead_a.anim (Sprite): 14 frames @24fps, loop=0 | sustituye 2->1 4->3 6->5 8->7 10->9 12->11 14->13
static const int16_t CARROT_KF_BOMB_DEATH_A_F[14] = {58, 58, 59, 59, 60, 60, 61, 61, 62, 62, 63, 63, 64, 64};
static const VeggiesKf CARROT_KF_BOMB_DEATH_A = {CARROT_KF_BOMB_DEATH_A_F, 14, false};

// anim_level_veggies_carrot_projectile_dead_b.anim (Sprite): 10 frames @24fps, loop=0
static const int16_t CARROT_KF_BOMB_DEATH_B_F[10] = {125, 126, 127, 128, 129, 130, 131, 132, 133, 134};
static const VeggiesKf CARROT_KF_BOMB_DEATH_B = {CARROT_KF_BOMB_DEATH_B_F, 10, false};

inline int veggies_kf_frame(const VeggiesKf &kf, float t)
{
    int i = (t > 0.0f) ? (int)(t * 24.0f) : 0;
    if (kf.loop)
        i %= kf.len;
    else if (i >= kf.len)
        i = kf.len - 1;
    return kf.f[i];
}
