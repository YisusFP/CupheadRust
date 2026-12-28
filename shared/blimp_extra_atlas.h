#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int BLIMP_EXTRA_ATLAS_PAGES = 8;

enum BlimpExtraAnim {
    BEB_0_ENEMYIDLE = 0,
    BEB_1_ENEMYATTACK = 1,
    BEB_2_ENEMYTURN = 2,
    BEB_3_ENEMYEXPLODE = 3,
    BEB_4_OFF = 4,
    BX_SHRUNK_A = 5,
    BX_SHRUNK_B = 6,
    BX_SHRUNK_DEATH_A = 7,
    BX_SHRUNK_DEATH_B = 8,
    BX_MUG_MAIN = 9,
    BX_MUG_MAGICAL = 10,
    BX_MUG_MOON = 11,
    BX_SUPER_INTRO = 12,
    BX_SUPER_EXPLODE = 13,
    BX_SUPER_BOOM = 14,
    BX_EX_INTRO = 15,
    BX_EX_LOOP = 16,
    BX_EX_FIRE_INTRO = 17,
    BX_EX_FIRE_LOOP = 18,
    BX_EX_SPARK = 19,
    BXC_GEMTOP_0 = 20,
    BXC_GEMTOP_1 = 21,
    BXC_GEMTOP_2 = 22,
    BXC_GEMTOP_3 = 23,
    BXC_GEMTOP_4 = 24,
    BXC_GEMTOP_5 = 25,
    BXC_GEMTOP_6 = 26,
    BXC_GEMTOP_7 = 27,
    BXC_GEMTOP_8 = 28,
    BXC_GEMTOP_9 = 29,
    BXC_GEMTOP_10 = 30,
    BXC_GEMTOP_11 = 31,
    BXC_GEMTOP_12 = 32,
    BXC_GEMTOP_13 = 33,
    BXC_GEMTOP_14 = 34,
    BXC_GEMTOP_15 = 35,
    BXC_GEMTOP_16 = 36,
    BXC_GEMTOP_17 = 37,
    BXC_GEMTOP_18 = 38,
    BXC_GEMTOP_19 = 39,
    BXC_GEMTOP_20 = 40,
    BXC_GEMTOP_21 = 41,
    BXC_GEMTOP_22 = 42,
    BXC_GEMTOP_23 = 43,
    BXC_GEMTOP_24 = 44,
    BXC_GEMTOP_25 = 45,
    BXC_GEMTOP_26 = 46,
    BXC_GEMTOP_27 = 47,
    BXC_SAGARROW_0 = 48,
    BXC_SAGARROW_1 = 49,
    BXC_SAGARROW_2 = 50,
    BXC_SAGARROW_3 = 51,
    BXC_SAGARROW_4 = 52,
    BXC_SAGARROW_5 = 53,
    BXC_SAGARROW_6 = 54,
    BXC_SAGARROW_7 = 55,
    BXC_SAGARROW_8 = 56,
    BXC_SAGARROW_9 = 57,
    BXC_SAGARROW_10 = 58,
    BXC_SAGARROW_11 = 59,
    BXC_SAGARROW_12 = 60,
    BXC_SAGARROW_13 = 61,
    BXC_SAGARROW_14 = 62,
    BXC_SAGARROW_15 = 63,
    BXC_SAGARROW_16 = 64,
    BXC_SAGARROW_17 = 65,
    BXC_SAGARROW_18 = 66,
    BXC_SAGARROW_19 = 67,
    BXC_SAGARROW_20 = 68,
    BXC_SAGARROW_21 = 69,
    BXC_SAGARROW_22 = 70,
    BXC_SAGARROW_23 = 71,
    BXC_SAGARROW_24 = 72,
    BXC_SAGARROW_25 = 73,
    BXC_SAGARROW_26 = 74,
    BXC_SAGARROW_27 = 75,
    BXC_SAGTOP_0 = 76,
    BXC_SAGTOP_1 = 77,
    BXC_BOTTOM_0 = 78,
    BXC_BOTTOM_1 = 79,
    BXC_BOTTOM_2 = 80,
    BXC_BOTTOM_3 = 81,
    BXC_BOTTOM_4 = 82,
    BXC_BOTTOM_5 = 83,
    BXC_BOTTOM_6 = 84,
    BXC_BOTTOM_7 = 85,
    BXC_BOTTOM_8 = 86,
    BXC_BOTTOM_9 = 87,
    BXC_BOTTOM_10 = 88,
    BXC_SPARK_A_0 = 89,
    BXC_SPARK_A_1 = 90,
    BXC_SPARK_A_2 = 91,
    BXC_SPARK_A_3 = 92,
    BXC_SPARK_A_4 = 93,
    BXC_SPARK_B_0 = 94,
    BXC_SPARK_B_1 = 95,
    BXC_SPARK_B_2 = 96,
    BXC_SPARK_B_3 = 97,
    BXC_SPARK_B_4 = 98,
    BXC_BOMB_0 = 99,
    BXC_BOMB_1 = 100,
    BXC_BOMB_2 = 101,
    BXC_BOMB_3 = 102,
    BXC_BOMB_4 = 103,
    BXC_BOMB_5 = 104,
    BXC_BOMB_6 = 105,
    BXC_BOMB_7 = 106,
    BXC_BOMB_8 = 107,
    BXC_BOMB_9 = 108,
    BXC_BOMB_10 = 109,
    BXC_BOMB_11 = 110,
    BXC_BOMB_12 = 111,
    BXC_BOMB_13 = 112,
    BXC_BOMB_14 = 113,
    BXC_BOMB_15 = 114,
    BXC_BOMB_16 = 115,
    BXC_BOMB_17 = 116,
    BXC_BOMB_18 = 117,
    BXC_BOMB_19 = 118,
    BXC_BOMB_20 = 119,
    BXC_BOMB_21 = 120,
    BXC_BOMB_22 = 121,
    BXC_BOMB_23 = 122,
    BXC_BOMB_24 = 123,
    BXC_BOMB_25 = 124,
    BXC_BOMB_26 = 125,
    BXC_BOMB_27 = 126,
    BXC_BOMB_28 = 127,
    BXC_BOMB_29 = 128,
    BXC_BOMB_30 = 129,
    BXC_BOMB_31 = 130,
    BXC_BOMB_32 = 131,
    BLIMP_EXTRA_ANIM_COUNT = 132
};

CH_RODATA SpriteAnimDef BLIMP_EXTRA_ANIMS[BLIMP_EXTRA_ANIM_COUNT] = {
    {   0,  12, 24.0f, true  }, // BEB_0_ENEMYIDLE
    {  12,  17, 24.0f, false }, // BEB_1_ENEMYATTACK
    {  29,   8, 24.0f, false }, // BEB_2_ENEMYTURN
    {  37,  15, 24.0f, false }, // BEB_3_ENEMYEXPLODE
    {  52,   0, 24.0f, false }, // BEB_4_OFF
    {  52,   7, 24.0f, true  }, // BX_SHRUNK_A
    {  59,   7, 24.0f, true  }, // BX_SHRUNK_B
    {  66,   4, 24.0f, true  }, // BX_SHRUNK_DEATH_A
    {  70,   4, 24.0f, true  }, // BX_SHRUNK_DEATH_B
    {  74,   1, 12.0f, false }, // BX_MUG_MAIN
    {  75,   1, 12.0f, false }, // BX_MUG_MAGICAL
    {  76,   1, 12.0f, false }, // BX_MUG_MOON
    {  77,  34, 24.0f, false }, // BX_SUPER_INTRO
    { 111,  35, 24.0f, false }, // BX_SUPER_EXPLODE
    { 146,  35, 24.0f, false }, // BX_SUPER_BOOM
    { 181,   5, 24.0f, false }, // BX_EX_INTRO
    { 186,  24, 24.0f, true  }, // BX_EX_LOOP
    { 210,   5, 24.0f, false }, // BX_EX_FIRE_INTRO
    { 215,   4, 24.0f, true  }, // BX_EX_FIRE_LOOP
    { 219,   0, 24.0f, false }, // BX_EX_SPARK
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_0
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_1
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_2
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_3
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_4
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_5
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_6
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_7
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_8
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_9
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_10
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_11
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_12
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_13
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_14
    { 219,   0, 24.0f, false }, // BXC_GEMTOP_15
    { 219,  11, 24.0f, false }, // BXC_GEMTOP_16
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_17
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_18
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_19
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_20
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_21
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_22
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_23
    { 230,   0, 24.0f, false }, // BXC_GEMTOP_24
    { 230,  46, 24.0f, false }, // BXC_GEMTOP_25
    { 276,  21, 24.0f, false }, // BXC_GEMTOP_26
    { 297,   0, 24.0f, false }, // BXC_GEMTOP_27
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_0
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_1
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_2
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_3
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_4
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_5
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_6
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_7
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_8
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_9
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_10
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_11
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_12
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_13
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_14
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_15
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_16
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_17
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_18
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_19
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_20
    { 297,   0, 24.0f, false }, // BXC_SAGARROW_21
    { 297,   9, 24.0f, false }, // BXC_SAGARROW_22
    { 306,   0, 24.0f, false }, // BXC_SAGARROW_23
    { 306,   0, 24.0f, false }, // BXC_SAGARROW_24
    { 306,   0, 24.0f, false }, // BXC_SAGARROW_25
    { 306,   0, 24.0f, false }, // BXC_SAGARROW_26
    { 306,   0, 24.0f, false }, // BXC_SAGARROW_27
    { 306,   0, 24.0f, false }, // BXC_SAGTOP_0
    { 306,  12, 24.0f, true  }, // BXC_SAGTOP_1
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_0
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_1
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_2
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_3
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_4
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_5
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_6
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_7
    { 318,   0, 24.0f, false }, // BXC_BOTTOM_8
    { 318,   8, 24.0f, true  }, // BXC_BOTTOM_9
    { 326,   0, 24.0f, false }, // BXC_BOTTOM_10
    { 326,   0, 24.0f, false }, // BXC_SPARK_A_0
    { 326,   0, 24.0f, false }, // BXC_SPARK_A_1
    { 326,   0, 24.0f, false }, // BXC_SPARK_A_2
    { 326,  15, 24.0f, false }, // BXC_SPARK_A_3
    { 341,   0, 24.0f, false }, // BXC_SPARK_A_4
    { 341,   0, 24.0f, false }, // BXC_SPARK_B_0
    { 341,   0, 24.0f, false }, // BXC_SPARK_B_1
    { 341,   0, 24.0f, false }, // BXC_SPARK_B_2
    { 341,  15, 24.0f, false }, // BXC_SPARK_B_3
    { 356,   0, 24.0f, false }, // BXC_SPARK_B_4
    { 356,   4, 24.0f, true  }, // BXC_BOMB_0
    { 360,  12, 24.0f, false }, // BXC_BOMB_1
    { 372,  10, 24.0f, false }, // BXC_BOMB_2
    { 382,   4, 24.0f, true  }, // BXC_BOMB_3
    { 386,   4, 24.0f, true  }, // BXC_BOMB_4
    { 390,   6, 24.0f, false }, // BXC_BOMB_5
    { 396,   5, 24.0f, false }, // BXC_BOMB_6
    { 401,   0, 24.0f, false }, // BXC_BOMB_7
    { 401,   0, 24.0f, false }, // BXC_BOMB_8
    { 401,   0, 24.0f, false }, // BXC_BOMB_9
    { 401,   0, 24.0f, false }, // BXC_BOMB_10
    { 401,   0, 24.0f, false }, // BXC_BOMB_11
    { 401,   0, 24.0f, false }, // BXC_BOMB_12
    { 401,   0, 24.0f, false }, // BXC_BOMB_13
    { 401,   0, 24.0f, false }, // BXC_BOMB_14
    { 401,   0, 24.0f, false }, // BXC_BOMB_15
    { 401,   0, 24.0f, false }, // BXC_BOMB_16
    { 401,   0, 24.0f, false }, // BXC_BOMB_17
    { 401,   0, 24.0f, false }, // BXC_BOMB_18
    { 401,   0, 24.0f, false }, // BXC_BOMB_19
    { 401,   0, 24.0f, false }, // BXC_BOMB_20
    { 401,   0, 24.0f, false }, // BXC_BOMB_21
    { 401,   0, 24.0f, false }, // BXC_BOMB_22
    { 401,   0, 24.0f, false }, // BXC_BOMB_23
    { 401,   0, 24.0f, false }, // BXC_BOMB_24
    { 401,   0, 24.0f, false }, // BXC_BOMB_25
    { 401,   0, 24.0f, false }, // BXC_BOMB_26
    { 401,   0, 24.0f, false }, // BXC_BOMB_27
    { 401,   0, 24.0f, false }, // BXC_BOMB_28
    { 401,   0, 24.0f, false }, // BXC_BOMB_29
    { 401,   0, 24.0f, false }, // BXC_BOMB_30
    { 401,   0, 24.0f, false }, // BXC_BOMB_31
    { 401,   0, 24.0f, false }, // BXC_BOMB_32
};

#ifndef __PSP__
CH_RODATA SpriteFrame BLIMP_EXTRA_FRAMES[401] = {
    { 4,  321, 1950, 149,  92,   -81,   -44 }, // a_blimp_enemy_idle_0001
    { 3, 1178, 1953, 161,  93,   -85,   -45 }, // a_blimp_enemy_idle_0002
    { 3,  513, 1953, 166,  91,   -86,   -43 }, // a_blimp_enemy_idle_0003
    { 3,    2, 1953, 169,  93,   -91,   -43 }, // a_blimp_enemy_idle_0004
    { 3,  344, 1953, 167,  93,   -90,   -42 }, // a_blimp_enemy_idle_0005
    { 3,  173, 1953, 169,  91,   -90,   -41 }, // a_blimp_enemy_idle_0006
    { 0, 1804,  800, 174,  91,   -92,   -43 }, // a_blimp_enemy_idle_0007
    { 2, 1841,  408, 172,  92,   -91,   -44 }, // a_blimp_enemy_idle_0008
    { 3,  681, 1953, 165,  92,   -85,   -44 }, // a_blimp_enemy_idle_0009
    { 3, 1014, 1953, 162,  90,   -88,   -42 }, // a_blimp_enemy_idle_0010
    { 2,  728, 1475, 148,  93,   -80,   -44 }, // a_blimp_enemy_idle_0011
    { 4,  169, 1950, 150,  93,   -82,   -45 }, // a_blimp_enemy_idle_0012
    { 3,  848, 1953, 164,  91,   -84,   -43 }, // a_blimp_enemy_attack_0001
    { 4, 1871, 1957, 153,  89,   -72,   -42 }, // a_blimp_enemy_attack_0002
    { 4, 1904,  546, 137,  89,   -60,   -42 }, // a_blimp_enemy_attack_0003
    { 4, 1904,  846, 130,  90,   -58,   -42 }, // a_blimp_enemy_attack_0004
    { 1, 1918,  798, 128,  88,   -58,   -40 }, // a_blimp_enemy_attack_0005
    { 1, 1918,  798, 128,  88,   -58,   -40 }, // a_blimp_enemy_attack_0005
    { 3, 1920,    2, 126,  93,   -53,   -43 }, // a_blimp_enemy_attack_0006
    { 2,  728, 1906, 138,  92,   -66,   -41 }, // a_blimp_enemy_attack_0007
    { 2,  728, 1714, 139,  89,   -65,   -39 }, // a_blimp_enemy_attack_0008
    { 4, 1904,  637, 135,  89,   -59,   -39 }, // a_blimp_enemy_attack_0009
    { 4, 1904, 1028, 129,  90,   -56,   -41 }, // a_blimp_enemy_attack_0010
    { 1, 1918,  798, 128,  88,   -58,   -40 }, // a_blimp_enemy_attack_0005
    { 1, 1918,  798, 128,  88,   -58,   -40 }, // a_blimp_enemy_attack_0005
    { 4, 1904,  846, 130,  90,   -58,   -42 }, // a_blimp_enemy_attack_0004
    { 4, 1904,  546, 137,  89,   -60,   -42 }, // a_blimp_enemy_attack_0003
    { 4, 1871, 1957, 153,  89,   -72,   -42 }, // a_blimp_enemy_attack_0002
    { 3,  848, 1953, 164,  91,   -84,   -43 }, // a_blimp_enemy_attack_0001
    { 0, 1628,  800, 174,  95,   -79,   -46 }, // a_blimp_enemy_turn_0001
    { 2,  728, 1805, 138,  99,   -74,   -47 }, // a_blimp_enemy_turn_0002
    { 6, 1441, 1356, 105, 102,   -42,   -49 }, // a_blimp_enemy_turn_0003
    { 5,  827, 1895, 102, 102,   -45,   -49 }, // a_blimp_enemy_turn_0004
    { 1, 1953, 1826,  91, 102,   -35,   -48 }, // a_blimp_enemy_turn_0005
    { 1, 1934,  583, 111,  94,   -38,   -44 }, // a_blimp_enemy_turn_0006
    { 4,  472, 1950, 136,  94,   -44,   -44 }, // a_blimp_enemy_turn_0007
    { 4,  321, 1950, 149,  92,   -81,   -44 }, // a_blimp_enemy_idle_0001
    { 5, 1826,  731, 124, 101,  -106,   -53 }, // blimp_enemy_explode_0001
    { 0, 1846,  400, 189, 167,  -139,   -85 }, // blimp_enemy_explode_0002
    { 2, 1804, 1052, 231, 193,  -162,   -96 }, // blimp_enemy_explode_0003
    { 7,  346, 1827, 258, 217,  -172,  -108 }, // blimp_enemy_explode_0004
    { 6, 1478, 1827, 262, 213,  -166,  -108 }, // blimp_enemy_explode_0005
    { 6, 1209, 1827, 267, 217,  -154,  -108 }, // blimp_enemy_explode_0006
    { 5, 1755, 1819, 282, 210,  -145,  -108 }, // blimp_enemy_explode_0007
    { 1, 1367, 1826, 291, 210,  -143,  -109 }, // blimp_enemy_explode_0008
    { 2, 1734, 1823, 288, 206,  -136,  -105 }, // blimp_enemy_explode_0009
    { 1, 1660, 1826, 291, 202,  -128,  -105 }, // blimp_enemy_explode_0010
    { 5, 1755, 1620, 285, 197,  -120,  -103 }, // blimp_enemy_explode_0011
    { 1, 1071, 1826, 294, 195,  -118,  -101 }, // blimp_enemy_explode_0012
    { 6,  812, 1852, 261, 193,  -105,  -101 }, // blimp_enemy_explode_0013
    { 6, 1742, 1827, 260, 199,  -100,  -108 }, // blimp_enemy_explode_0014
    { 6, 1742, 1827, 260, 199,  -100,  -108 }, // blimp_enemy_explode_0014
    { 0, 2022,  893,  24,  16,   -14,    -9 }, // weaponPshotA_0001
    { 0, 2022,  911,  23,  17,   -13,    -7 }, // weaponPshotA_0002
    { 0, 2029,  205,  16,  16,    -5,    -7 }, // weaponPshotA_0003
    { 0,  155, 2027,  19,  17,    -9,    -9 }, // weaponPshotA_0004
    { 0, 1804,  893,  22,  15,   -12,    -7 }, // weaponPshotA_0005
    { 0, 2022,  874,  24,  17,   -14,    -7 }, // weaponPshotA_0006
    { 0,    2, 2027,  28,  19,   -18,    -7 }, // weaponPshotA_0007
    { 0, 1851,  893,  19,  15,   -10,    -7 }, // weaponPshotB_0001
    { 0, 1828,  893,  21,  15,   -12,    -6 }, // weaponPshotB_0002
    { 0,  110, 2027,  21,  18,   -13,    -7 }, // weaponPshotB_0003
    { 0,  196, 2027,  18,  16,    -9,    -5 }, // weaponPshotB_0004
    { 0,   62, 2027,  22,  17,   -13,    -6 }, // weaponPshotB_0005
    { 0,   32, 2027,  28,  18,   -19,    -7 }, // weaponPshotB_0006
    { 0,   86, 2027,  22,  17,   -15,    -9 }, // weaponPshotB_0007
    { 0,  176, 2027,  18,  18,    -9,    -7 }, // weaponPshotADeath_0001
    { 0, 1980,  874,  28,  30,   -13,   -13 }, // weaponPshotADeath_0002
    { 0, 1073, 2004,  37,  40,   -20,   -18 }, // weaponPshotADeath_0003
    { 2,  868, 1993,  44,  49,   -24,   -23 }, // weaponPshotADeath_0004
    { 0,  133, 2027,  20,  19,   -12,    -8 }, // weaponPshotBDeath_0001
    { 0, 1198, 1536,  35,  35,   -19,   -17 }, // weaponPshotBDeath_0002
    { 1,  822, 1998,  39,  46,   -21,   -22 }, // weaponPshotBDeath_0003
    { 1, 1979, 1762,  47,  52,   -24,   -26 }, // weaponPshotBDeath_0004
    { 7, 1188,  996, 221, 221,  -112,  -111 }, // death_card_mugshot_blimp
    { 6, 1209, 1592, 221, 227,  -112,  -119 }, // death_card_mugshot_blimp1
    { 7,  606, 1827, 225, 219,  -116,  -111 }, // death_card_mugshot_moon
    { 1, 1953, 1930,  93,  97,   -65,   -80 }, // ch_shmup_super_intro_0001
    { 3, 1762,  549, 103,  86,   -72,   -68 }, // ch_shmup_super_intro_0002
    { 6, 1441, 1061, 109, 100,   -79,   -80 }, // ch_shmup_super_intro_0003
    { 1, 1934,  383, 111, 101,   -79,   -80 }, // ch_shmup_super_intro_0004
    { 4, 1904,  728, 131, 116,   -93,   -88 }, // ch_shmup_super_intro_0005
    { 5,  545, 1895, 153, 140,  -107,   -99 }, // ch_shmup_super_intro_0006
    { 4, 1871, 1783, 164, 172,  -113,  -122 }, // ch_shmup_super_intro_0007
    { 3, 1867,  919, 167, 179,  -114,  -129 }, // ch_shmup_super_intro_0008
    { 0, 1846,    2, 185, 201,  -119,  -143 }, // shmup_super_fx_flash_0001
    { 3, 1867,  549, 169, 183,  -114,  -132 }, // ch_shmup_super_intro_0010
    { 0, 1846,    2, 185, 201,  -119,  -143 }, // shmup_super_fx_flash_0001
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 3, 1867,  734, 166, 183,  -111,  -132 }, // ch_shmup_super_intro_0012
    { 2, 1841,  218, 185, 188,  -115,  -134 }, // ch_shmup_super_intro_0014
    { 5, 1826,  542, 186, 187,  -115,  -133 }, // ch_shmup_super_intro_0015
    { 5, 1373, 1620, 188, 156,  -115,  -108 }, // ch_shmup_super_intro_0016
    { 3, 1341, 1953, 158,  93,   -95,   -63 }, // ch_shmup_super_intro_0017
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 7, 1413,  748, 314, 272,  -167,  -115 }, // shmup_super_explode_0001
    { 1,    2, 1582, 535, 441,  -255,  -201 }, // shmup_super_explode_0002
    { 0, 1434, 1536, 578, 469,  -285,  -214 }, // shmup_super_explode_0003
    { 3,  808,  639, 759, 638,  -367,  -314 }, // shmup_super_explode_0004
    { 3,  797, 1283, 792, 668,  -379,  -336 }, // shmup_super_explode_0005
    { 2,    2,  763, 874, 710,  -460,  -353 }, // shmup_super_explode_0006
    { 2,  878, 1264, 854, 727,  -431,  -359 }, // shmup_super_explode_0007
    { 2,  922,  516, 880, 746,  -436,  -370 }, // shmup_super_explode_0008
    { 2,    2,    2, 918, 759,  -452,  -380 }, // shmup_super_explode_0009
    { 1,    2,  802, 936, 767,  -461,  -386 }, // shmup_super_explode_0010
    { 1,  968,  798, 948, 782,  -465,  -389 }, // shmup_super_explode_0011
    { 1,  968,    2, 964, 794,  -474,  -396 }, // shmup_super_explode_0012
    { 1,    2,    2, 964, 798,  -474,  -398 }, // shmup_super_explode_0013
    { 5,  721,    2, 716, 700,  -363,  -342 }, // shmup_super_explode_0014
    { 5,    2,  645, 699, 705,  -366,  -348 }, // shmup_super_explode_0015
    { 5,    2,    2, 717, 641,  -372,  -319 }, // shmup_super_explode_0016
    { 4,  732, 1303, 724, 642,  -376,  -320 }, // shmup_super_explode_0017
    { 4,    2, 1303, 728, 645,  -368,  -325 }, // shmup_super_explode_0018
    { 4,    2,  659, 747, 642,  -383,  -322 }, // shmup_super_explode_0019
    { 4,  785,  652, 749, 649,  -379,  -325 }, // shmup_super_explode_0020
    { 4,  785,    2, 757, 648,  -387,  -327 }, // shmup_super_explode_0021
    { 4,    2,    2, 781, 655,  -399,  -330 }, // shmup_super_explode_0022
    { 3,    2, 1283, 793, 655,  -408,  -327 }, // shmup_super_explode_0023
    { 3,    2,  634, 804, 647,  -412,  -331 }, // shmup_super_explode_0024
    { 3,  822,    2, 805, 635,  -411,  -330 }, // shmup_super_explode_0025
    { 3,    2,    2, 818, 630,  -419,  -330 }, // shmup_super_explode_0026
    { 0, 1198,  910, 822, 624,  -419,  -332 }, // shmup_super_explode_0027
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 5,    2, 1896, 274, 140,  -116,   -50 }, // shmup_super_boom_0001
    { 7, 1416,  498, 332, 248,  -156,   -67 }, // shmup_super_boom_0002_0
    { 1,  539, 1582, 530, 286,  -167,  -181 }, // shmup_super_boom_0003_0
    { 0, 1628,  591, 416, 207,  -197,   -89 }, // shmup_super_boom_0004
    { 1, 1071, 1582, 479, 241,  -231,  -103 }, // shmup_super_boom_0005
    { 4, 1458, 1303, 550, 478,  -276,  -321 }, // shmup_super_boom_0006_0
    { 0,  786, 1577, 646, 425,  -334,  -178 }, // shmup_super_boom_0007
    { 0,    2, 1577, 782, 448,  -411,  -227 }, // shmup_super_boom_0008
    { 2,  922,    2, 917, 512,  -492,  -256 }, // shmup_super_boom_0009
    { 0,    2,  910, 1194, 665,  -629,  -331 }, // shmup_super_boom_0010_0
    { 0,    2,    2, 1624, 906,  -816,  -459 }, // shmup_super_boom_0011_0
    { 0,    2,    2, 1624, 906,  -816,  -459 }, // shmup_super_boom_0011_0
    { 0,    2,    2, 1624, 906,  -816,  -459 }, // shmup_super_boom_0011_0
    { 0,    2,    2, 1624, 906,  -816,  -459 }, // shmup_super_boom_0011_0
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 1, 1979, 1644,  63,  52,   -28,   -28 }, // ch_shmup_ex_bullet_0001
    { 1, 1918, 1515,  79,  63,   -32,   -33 }, // ch_shmup_ex_bullet_0002
    { 6,    2, 1959,  97,  76,   -34,   -42 }, // ch_shmup_ex_bullet_0003
    { 4, 1927, 1206, 115,  87,   -38,   -46 }, // ch_shmup_ex_bullet_0004
    { 6, 1877, 1365, 123,  94,   -36,   -49 }, // ch_shmup_ex_bullet_0005
    { 4, 1682,  546, 135, 102,   -42,   -53 }, // ch_shmup_ex_bullet_0012
    { 4, 1001, 1947, 132,  97,   -40,   -50 }, // ch_shmup_ex_bullet_0013
    { 6, 1842, 1688, 122,  94,   -41,   -49 }, // ch_shmup_ex_bullet_0014
    { 6, 1441, 1163, 109,  94,   -39,   -47 }, // ch_shmup_ex_bullet_0015
    { 6,  248, 1858, 121,  92,   -39,   -47 }, // ch_shmup_ex_bullet_0016
    { 4, 1135, 1947, 132,  92,   -38,   -46 }, // ch_shmup_ex_bullet_0017
    { 3, 1867, 1100, 131,  85,   -38,   -43 }, // ch_shmup_ex_bullet_0018
    { 4, 1904,  938, 130,  88,   -40,   -45 }, // ch_shmup_ex_bullet_0019
    { 6,  125, 1860, 121,  95,   -39,   -46 }, // ch_shmup_ex_bullet_0020
    { 1, 1934,  486, 111,  95,   -38,   -47 }, // ch_shmup_ex_bullet_0021
    { 4,  610, 1950, 119,  96,   -40,   -48 }, // ch_shmup_ex_bullet_0022
    { 4, 1536, 1196, 130,  99,   -40,   -49 }, // ch_shmup_ex_bullet_0023
    { 4, 1544,  546, 136, 104,   -39,   -52 }, // ch_shmup_ex_bullet_0024
    { 4,  867, 1947, 132,  99,   -40,   -50 }, // ch_shmup_ex_bullet_0025
    { 6,    2, 1860, 121,  97,   -37,   -50 }, // ch_shmup_ex_bullet_0026
    { 6,  371, 1860, 113,  95,   -38,   -49 }, // ch_shmup_ex_bullet_0027
    { 6,  248, 1952, 121,  92,   -37,   -46 }, // ch_shmup_ex_bullet_0028
    { 4, 1269, 1947, 132,  90,   -35,   -45 }, // ch_shmup_ex_bullet_0029
    { 4, 1904, 1120, 129,  84,   -35,   -44 }, // ch_shmup_ex_bullet_0006
    { 1, 1918,  888, 128,  88,   -36,   -46 }, // ch_shmup_ex_bullet_0007
    { 3, 1920,   97, 126,  91,   -38,   -47 }, // ch_shmup_ex_bullet_0008
    { 4,    2, 1950, 165,  95,   -88,   -51 }, // ch_shmup_ex_bullet_0009
    { 5, 1826,  834, 124,  98,   -42,   -52 }, // ch_shmup_ex_bullet_0010
    { 4,  732, 1947, 133,  99,   -42,   -52 }, // ch_shmup_ex_bullet_0011
    { 0, 1980,  800,  63,  72,   -67,   -38 }, // shmup_ex_fire_0001
    { 4, 1973,   87,  68,  71,   -72,   -36 }, // shmup_ex_fire_0002
    { 4, 1973,    2,  73,  83,   -75,   -38 }, // shmup_ex_fire_0003
    { 3, 1501, 1953,  85,  81,   -86,   -43 }, // shmup_ex_fire_0004
    { 5,  830, 1246,  99,  83,  -101,   -43 }, // shmup_ex_fire_0005
    { 1, 1934,  679, 111,  90,  -111,   -51 }, // shmup_ex_fire_0006
    { 1, 1934,  215, 112,  83,  -111,   -46 }, // shmup_ex_fire_0007
    { 1, 1934,  118, 112,  95,  -111,   -51 }, // shmup_ex_fire_0008
    { 1, 1934,  300, 112,  81,  -111,   -45 }, // shmup_ex_fire_0009
    { 6,    2,  539, 243, 535,  -197,  -209 }, // gemini_idle_0017
    { 5,  703,  704, 266, 540,  -192,  -197 }, // gemini_idle_0018
    { 7,    2,  526, 279, 522,  -188,  -183 }, // gemini_idle_0019
    { 7,  523, 1047, 300, 516,  -178,  -179 }, // gemini_idle_0020
    { 7,  320,    2, 307, 516,  -174,  -179 }, // gemini_idle_0021
    { 7,    2,    2, 316, 522,  -175,  -184 }, // gemini_idle_0022
    { 6, 1456,    2, 305, 528,  -159,  -187 }, // gemini_idle_0023
    { 6, 1140,    2, 314, 528,  -146,  -189 }, // gemini_idle_0024
    { 6,  526,    2, 251, 530,   -78,  -192 }, // gemini_idle_0025
    { 5,    2, 1352, 265, 542,   -70,  -204 }, // gemini_idle_0026
    { 3, 1569,  639, 296, 547,   -60,  -211 }, // gemini_idle_0027
    { 2,  477, 1475, 249, 559,   -32,  -251 }, // gemini_b_attack_0001
    { 3, 1629,    2, 289, 545,   -35,  -239 }, // gemini_b_attack_0003
    { 4, 1536,  652, 366, 542,   -77,  -234 }, // gemini_b_attack_0004
    { 4, 1544,    2, 427, 542,  -116,  -232 }, // gemini_b_attack_0005
    { 5,  933, 1246, 438, 535,  -119,  -225 }, // gemini_b_attack_0006
    { 5, 1439,    2, 422, 538,  -113,  -220 }, // gemini_b_attack_0007
    { 5,  269, 1352, 412, 541,  -103,  -224 }, // gemini_b_attack_0008
    { 3, 1591, 1188, 404, 543,   -97,  -224 }, // gemini_b_attack_0009
    { 5, 1439,  542, 385, 538,   -83,  -224 }, // gemini_b_attack_0010
    { 6,    2, 1076, 402, 534,   -91,  -224 }, // gemini_b_attack_0011
    { 6, 1553,  532, 403, 524,  -100,  -220 }, // gemini_b_attack_0012
    { 6,  923,  533, 372, 528,   -82,  -219 }, // gemini_b_attack_0013
    { 6,  779,    2, 359, 529,   -76,  -220 }, // gemini_b_attack_0014
    { 5, 1404, 1082, 400, 536,   -99,  -222 }, // gemini_b_attack_0015
    { 6,  498,  536, 423, 530,  -109,  -218 }, // gemini_b_attack_0016
    { 5,  971,  704, 431, 536,  -116,  -223 }, // gemini_b_attack_0017
    { 5,  933, 1246, 438, 535,  -119,  -225 }, // gemini_b_attack_0006
    { 5, 1439,    2, 422, 538,  -113,  -220 }, // gemini_b_attack_0007
    { 5,  269, 1352, 412, 541,  -103,  -224 }, // gemini_b_attack_0008
    { 3, 1591, 1188, 404, 543,   -97,  -224 }, // gemini_b_attack_0009
    { 5, 1439,  542, 385, 538,   -83,  -224 }, // gemini_b_attack_0010
    { 6,    2, 1076, 402, 534,   -91,  -224 }, // gemini_b_attack_0011
    { 6, 1553,  532, 403, 524,  -100,  -220 }, // gemini_b_attack_0012
    { 6,  923,  533, 372, 528,   -82,  -219 }, // gemini_b_attack_0013
    { 6,  779,    2, 359, 529,   -76,  -220 }, // gemini_b_attack_0014
    { 5, 1404, 1082, 400, 536,   -99,  -222 }, // gemini_b_attack_0015
    { 6,  498,  536, 423, 530,  -109,  -218 }, // gemini_b_attack_0016
    { 5,  971,  704, 431, 536,  -116,  -223 }, // gemini_b_attack_0017
    { 5,  933, 1246, 438, 535,  -119,  -225 }, // gemini_b_attack_0006
    { 5, 1439,    2, 422, 538,  -113,  -220 }, // gemini_b_attack_0007
    { 5,  269, 1352, 412, 541,  -103,  -224 }, // gemini_b_attack_0008
    { 3, 1591, 1188, 404, 543,   -97,  -224 }, // gemini_b_attack_0009
    { 5, 1439,  542, 385, 538,   -83,  -224 }, // gemini_b_attack_0010
    { 6,    2, 1076, 402, 534,   -91,  -224 }, // gemini_b_attack_0011
    { 6, 1553,  532, 403, 524,  -100,  -220 }, // gemini_b_attack_0012
    { 6,  923,  533, 372, 528,   -82,  -219 }, // gemini_b_attack_0013
    { 6,  779,    2, 359, 529,   -76,  -220 }, // gemini_b_attack_0014
    { 5, 1404, 1082, 400, 536,   -99,  -222 }, // gemini_b_attack_0015
    { 6,  498,  536, 423, 530,  -109,  -218 }, // gemini_b_attack_0016
    { 5,  971,  704, 431, 536,  -116,  -223 }, // gemini_b_attack_0017
    { 4, 1544,    2, 427, 542,  -116,  -232 }, // gemini_b_attack_0005
    { 4, 1536,  652, 366, 542,   -77,  -234 }, // gemini_b_attack_0004
    { 3, 1629,    2, 289, 545,   -35,  -239 }, // gemini_b_attack_0003
    { 2, 1734, 1264, 272, 557,   -34,  -252 }, // gemini_b_attack_0002
    { 2,  477, 1475, 249, 559,   -32,  -251 }, // gemini_b_attack_0001
    { 2,  477, 1475, 249, 559,   -32,  -251 }, // gemini_b_attack_0001
    { 2,  211, 1475, 264, 560,   -54,  -224 }, // gemini_idle_0028
    { 2,    2, 1475, 207, 569,     5,  -238 }, // gemini_idle_0029
    { 0, 1628,    2, 216, 587,   -10,  -259 }, // gemini_idle_0030
    { 2, 1804,  516, 223, 534,   -18,  -265 }, // gemini_idle_0031
    { 7,  283,  526, 252, 519,   -44,  -268 }, // gemini_idle_0032
    { 7,  802,  519, 258, 505,   -61,  -273 }, // gemini_idle_0001
    { 7,  629,    2, 261, 515,   -72,  -282 }, // gemini_idle_0002
    { 7,  265, 1050, 256, 521,   -75,  -284 }, // gemini_idle_0003
    { 7,    2, 1050, 261, 522,   -93,  -284 }, // gemini_idle_0004
    { 6, 1297,  532, 254, 527,   -91,  -290 }, // gemini_idle_0005
    { 6,  406, 1074, 244, 531,  -102,  -293 }, // gemini_idle_0006
    { 6,  247,  539, 249, 533,  -114,  -295 }, // gemini_idle_0007
    { 6,  918, 1068, 253, 529,  -134,  -292 }, // gemini_idle_0008
    { 6,  652, 1068, 264, 529,  -156,  -291 }, // gemini_idle_0009
    { 6, 1553, 1058, 322, 524,  -225,  -290 }, // gemini_idle_0010
    { 6, 1763,    2, 247, 528,  -165,  -289 }, // gemini_idle_0011
    { 6, 1173, 1063, 266, 527,  -192,  -275 }, // gemini_idle_0012
    { 7,  537,  520, 263, 515,  -201,  -251 }, // gemini_idle_0013
    { 5,  683, 1352, 248, 541,  -194,  -242 }, // gemini_idle_0014
    { 6,    2,    2, 256, 535,  -194,  -238 }, // gemini_idle_0015
    { 6,  260,    2, 264, 532,  -209,  -219 }, // gemini_idle_0016
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 1, 1979, 1580,  66,  62,  -171,   -98 }, // sagg_arrow_appear_0001
    { 6, 1441, 1460, 105,  95,  -191,  -113 }, // sagg_arrow_appear_0002
    { 6, 1441, 1259, 107,  95,  -191,  -111 }, // sagg_arrow_appear_0003
    { 5, 1563, 1620, 186, 109,  -233,  -123 }, // sagg_arrow_appear_0004
    { 1,  822, 1870, 235, 126,  -279,  -133 }, // sagg_arrow_appear_0005
    { 5,  278, 1895, 265, 137,  -326,  -143 }, // sagg_arrow_appear_0006
    { 1,  539, 1870, 281, 143,  -323,  -144 }, // sagg_arrow_appear_0007
    { 0,  786, 2007, 285,  30,  -323,   -75 }, // sagg_arrow_appear_0008
    { 7,  397, 1573, 385, 252,    46,   -13 }, // sagg_cloud_top_0001
    { 5,  933, 1783, 409, 243,    45,    -5 }, // sagg_cloud_top_0002
    { 1, 1552, 1582, 425, 242,    43,    -2 }, // sagg_cloud_top_0003
    { 3, 1591, 1733, 411, 250,    48,    -9 }, // sagg_cloud_top_0004
    { 6, 1441, 1584, 399, 241,    50,     1 }, // sagg_cloud_top_0005
    { 5, 1344, 1783, 409, 240,    48,     0 }, // sagg_cloud_top_0006
    { 4, 1458, 1783, 411, 246,    43,    -6 }, // sagg_cloud_top_0007
    { 6,    2, 1612, 406, 244,    44,    -5 }, // sagg_cloud_top_0008
    { 6,  410, 1607, 400, 251,    46,   -13 }, // sagg_cloud_top_0009
    { 7,    2, 1574, 393, 247,    47,    -7 }, // sagg_cloud_top_0010
    { 6,  812, 1599, 395, 251,    48,    -9 }, // sagg_cloud_top_0011
    { 7,  784, 1565, 377, 255,    52,   -14 }, // sagg_cloud_top_0012
    { 7, 1416,  267, 343, 229,   121,  -225 }, // back_blimp_moon_attack_0013
    { 7,    2, 1823, 342, 223,   116,  -250 }, // back_blimp_moon_attack_0014
    { 7, 1630,    2, 354, 263,   112,  -246 }, // back_blimp_moon_attack_0015
    { 7, 1270,    2, 358, 263,   105,  -262 }, // back_blimp_moon_attack_0016
    { 7, 1062,  697, 349, 297,   114,  -282 }, // back_blimp_moon_attack_0017
    { 7,  892,    2, 376, 338,    88,  -291 }, // back_blimp_moon_attack_0018
    { 7,  825, 1026, 361, 320,   105,  -281 }, // back_blimp_moon_attack_0019
    { 7, 1062,  342, 352, 353,   114,  -296 }, // back_blimp_moon_attack_0020
    { 1, 1999, 1515,  46,  55,   -24,   -26 }, // blimp_enemy_spark_0001
    { 1, 1979, 1698,  57,  62,   -29,   -33 }, // blimp_enemy_spark_0002
    { 1, 1934,    2, 106, 114,   -50,   -56 }, // blimp_enemy_spark_0003
    { 2,  728, 1570, 134, 142,   -67,   -72 }, // blimp_enemy_spark_0004
    { 0, 1846,  205, 181, 193,   -92,   -98 }, // blimp_enemy_spark_0005
    { 2, 1841,    2, 201, 214,   -99,  -108 }, // blimp_enemy_spark_0006
    { 5, 1806, 1329, 226, 230,  -114,  -114 }, // blimp_enemy_spark_0007
    { 5, 1806, 1082, 230, 245,  -113,  -120 }, // blimp_enemy_spark_0008
    { 7, 1761,  267, 241, 253,  -118,  -121 }, // blimp_enemy_spark_0009
    { 7, 1761,  267, 241, 253,  -118,  -121 }, // blimp_enemy_spark_0009
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 1, 1999, 1515,  46,  55,   -24,   -26 }, // blimp_enemy_spark_0001
    { 1, 1979, 1698,  57,  62,   -29,   -33 }, // blimp_enemy_spark_0002
    { 1, 1934,    2, 106, 114,   -50,   -56 }, // blimp_enemy_spark_0003
    { 2,  728, 1570, 134, 142,   -67,   -72 }, // blimp_enemy_spark_0004
    { 0, 1846,  205, 181, 193,   -92,   -98 }, // blimp_enemy_spark_0005
    { 2, 1841,    2, 201, 214,   -99,  -108 }, // blimp_enemy_spark_0006
    { 5, 1806, 1329, 226, 230,  -114,  -114 }, // blimp_enemy_spark_0007
    { 5, 1806, 1082, 230, 245,  -113,  -120 }, // blimp_enemy_spark_0008
    { 7, 1761,  267, 241, 253,  -118,  -121 }, // blimp_enemy_spark_0009
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 0,    0,    0,   0,   0,     0,     0 }, // null
    { 1, 1918, 1058, 128,  75,   -86,   -54 }, // ch_shmup_super_idle_straight_0001
    { 1, 1918, 1135, 128,  74,   -85,   -52 }, // ch_shmup_super_idle_straight_0002
    { 1, 1918, 1288, 127,  74,   -84,   -53 }, // ch_shmup_super_idle_straight_0003
    { 3, 1920,  430, 126,  75,   -84,   -53 }, // ch_shmup_super_idle_straight_0004
    { 3, 1629,  549, 131,  75,   -86,   -52 }, // ch_shmup_super_trans_up_0001
    { 1, 1918, 1440, 127,  73,   -84,   -51 }, // ch_shmup_super_trans_up_0002
    { 5, 1863,   80, 125,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0003
    { 5, 1863,  157, 125,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0004
    { 5,  700, 1971, 125,  73,   -83,   -52 }, // ch_shmup_super_trans_up_0005
    { 6, 1075, 1852, 124,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0006
    { 5, 1863,  234, 125,  75,   -84,   -53 }, // ch_shmup_super_trans_up_0007
    { 6, 1075, 1929, 124,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0008
    { 6, 1877, 1058, 124,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0009
    { 1, 1918, 1364, 127,  74,   -85,   -52 }, // ch_shmup_super_trans_up_0010
    { 3, 1920,  190, 126,  78,   -84,   -56 }, // ch_shmup_super_trans_up_0011
    { 3, 1920,  270, 126,  78,   -84,   -56 }, // ch_shmup_super_trans_up_0012
    { 1, 1918, 1211, 127,  75,   -85,   -52 }, // ch_shmup_super_trans_down_0001
    { 5, 1863,  388, 125,  74,   -84,   -52 }, // ch_shmup_super_trans_down_0002
    { 4, 1799, 1206, 126,  74,   -84,   -52 }, // ch_shmup_super_trans_down_0003
    { 6, 1877, 1461, 123,  75,   -83,   -52 }, // ch_shmup_super_trans_down_0004
    { 6, 1877, 1135, 124,  75,   -84,   -53 }, // ch_shmup_super_trans_down_0005
    { 5, 1826,  934, 124,  76,   -83,   -54 }, // ch_shmup_super_trans_down_0006
    { 6, 1842, 1614, 123,  72,   -82,   -50 }, // ch_shmup_super_trans_down_0007
    { 6, 1877, 1289, 124,  74,   -82,   -52 }, // ch_shmup_super_trans_down_0008
    { 5, 1863,  464, 125,  74,   -82,   -52 }, // ch_shmup_super_trans_down_0009
    { 5,  700, 1895, 125,  74,   -82,   -52 }, // ch_shmup_super_trans_down_0010
    { 5,  703, 1246, 125,  78,   -83,   -55 }, // ch_shmup_super_idle_up_0001
    { 1, 1918,  978, 128,  78,   -86,   -56 }, // ch_shmup_super_idle_up_0002
    { 3, 1920,  350, 126,  78,   -85,   -55 }, // ch_shmup_super_idle_up_0003
    { 4, 1668, 1206, 129,  76,   -86,   -55 }, // ch_shmup_super_idle_up_0004
    { 5, 1863,    2, 125,  76,   -84,   -53 }, // ch_shmup_super_idle_down_0001
    { 6, 1877, 1212, 124,  75,   -83,   -53 }, // ch_shmup_super_idle_down_0002
    { 6, 1877, 1538, 123,  74,   -80,   -52 }, // ch_shmup_super_idle_down_0003
    { 5, 1863,  311, 125,  75,   -83,   -53 }, // ch_shmup_super_idle_down_0004
    { 3, 1920,  270, 126,  78,   -84,   -56 }, // ch_shmup_super_trans_up_0012
    { 1, 1918, 1364, 127,  74,   -85,   -52 }, // ch_shmup_super_trans_up_0010
    { 6, 1075, 1929, 124,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0008
    { 6, 1075, 1852, 124,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0006
    { 5, 1863,  157, 125,  75,   -83,   -53 }, // ch_shmup_super_trans_up_0004
    { 1, 1918, 1440, 127,  73,   -84,   -51 }, // ch_shmup_super_trans_up_0002
    { 5,  700, 1895, 125,  74,   -82,   -52 }, // ch_shmup_super_trans_down_0010
    { 6, 1877, 1289, 124,  74,   -82,   -52 }, // ch_shmup_super_trans_down_0008
    { 5, 1826,  934, 124,  76,   -83,   -54 }, // ch_shmup_super_trans_down_0006
    { 6, 1877, 1461, 123,  75,   -83,   -52 }, // ch_shmup_super_trans_down_0004
    { 5, 1863,  388, 125,  74,   -84,   -52 }, // ch_shmup_super_trans_down_0002
};
#endif

// Generado por tools/pack_blimp_extra_atlas.py; base del grupo del canonero B (indice de estado del core)
const int BLX_BASE_BEB = 0;
// sprites de hijos animados por el mismo clip (CHILD_TRACKS): base + estado de la capa
const int BLX_BASE_C_GEMTOP = 20;
const int BLX_BASE_C_SAGARROW = 48;
const int BLX_BASE_C_SAGTOP = 76;
const int BLX_BASE_C_BOTTOM = 78;
const int BLX_BASE_C_SPARK_A = 89;
const int BLX_BASE_C_SPARK_B = 94;
const int BLX_BASE_C_BOMB = 99;
