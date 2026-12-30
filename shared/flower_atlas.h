#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int FLOWER_ATLAS_PAGES = 26;

enum FlowerAnim {
    FL_MAN_0_INTROSTART = 0,
    FL_MAN_1_IDLE = 1,
    FL_MAN_2_INTRO = 2,
    FL_MAN_3_TOPLASERATTACKSTART = 3,
    FL_MAN_4_TOPLASERATTACKPAUSE = 4,
    FL_MAN_5_TOPLASERATTACKPAUSEENDED = 5,
    FL_MAN_6_TOPLASERATTACK = 6,
    FL_MAN_7_TOPLASERATTACKEND = 7,
    FL_MAN_8_BOTTOMLASERATTACKSTART = 8,
    FL_MAN_9_BOTTOMLASERATTACKPAUSE = 9,
    FL_MAN_10_BOTTOMLASERATTACKPAUSEENDED = 10,
    FL_MAN_11_BOTTOMLASERATTACK = 11,
    FL_MAN_12_BOTTOMLASERATTACKEND = 12,
    FL_MAN_13_POTHANDSSTART = 13,
    FL_MAN_14_POTHANDSATTACKHOLD = 14,
    FL_MAN_15_POTHANDSOPEN = 15,
    FL_MAN_16_POTHANDSOPENHOLD = 16,
    FL_MAN_17_POTHANDSOPENHOLDEND = 17,
    FL_MAN_18_POTHANDSEND = 18,
    FL_MAN_19_GATTLINGGUNSTART = 19,
    FL_MAN_20_GATTLINGGUNLOOP = 20,
    FL_MAN_21_GATTLINGGUNEND = 21,
    FL_MAN_22_PHASEONEDEATH = 22,
    FL_MAN_23_TRANSITIONINTOPHASE2 = 23,
    FL_MAN_24_PHASETWOIDLE = 24,
    FL_MAN_25_PHASETWODEATH = 25,
    FL_MAN_26_POLLENATTACKSTART = 26,
    FL_MAN_27_POLLENATTACKEND = 27,
    FL_MAN_28_POLLENATTACKREPEAT = 28,
    FL_MAN_29_BLINK = 29,
    FL_MAN_L1_0_OFF = 30,
    FL_MAN_L1_1_MAINVINEINTRO = 31,
    FL_MAN_L1_2_MAINVINELOOP = 32,
    FL_MAN_L2_0_OFF = 33,
    FL_MAN_L2_1_TWINKLE = 34,
    FL_BOOM_0_IDLE = 35,
    FL_BOOM_L1_0_IDLE = 36,
    FL_BUL_0_SPIN = 37,
    FL_BUL_1_IDLE = 38,
    FL_BUL_2_FLOWERBULLETPOOF = 39,
    FL_CHOMP_0_SPROUTSTART = 40,
    FL_CHOMP_1_SPROUTEND = 41,
    FL_CHOMP_2_OFF = 42,
    FL_CHOMP_L1_0_OFF = 43,
    FL_CHOMP_L1_1_TRIGGERPLANT = 44,
    FL_CHOMP_L1_2_IDLE1 = 45,
    FL_CHOMP_L1_3_IDLE2 = 46,
    FL_CHOMP_L1_4_IDLE3 = 47,
    FL_CHOMP_L1_5_DEATH = 48,
    FL_CLOUD_0_IDLE = 49,
    FL_CLOUD_1_EXPLODING = 50,
    FL_EXPLO_0_OFF = 51,
    FL_EXPLO_1_CHOMPERDEATH = 52,
    FL_EXPLO_2_MINIFLOWERDEATH = 53,
    FL_EXPLO_3_DEATH = 54,
    FL_MINI_0_SPROUT = 55,
    FL_MINI_1_FLYLOOPRED = 56,
    FL_MINI_2_FLYLOOPBLUE = 57,
    FL_MINI_3_SHOOTINGLOOPRED = 58,
    FL_MINI_4_SHOOTINGLOOPBLUE = 59,
    FL_MINI_5_TRANSITIONREDTOBLUE = 60,
    FL_MINI_6_DEATH = 61,
    FL_MINI_7_OFF = 62,
    FL_MBUL_0_IDLE = 63,
    FL_MBUL_1_DEATH = 64,
    FL_POLLEN_0_IDLE = 65,
    FL_POLLEN_1_PINKIDLE = 66,
    FL_SEED_0_SEEDFALLING = 67,
    FL_SEED_1_GROUNDBURSTEND = 68,
    FL_SEED_2_GROUNDBURSTSTART = 69,
    FL_SEED_3_OFF = 70,
    FL_SEED_4_VENUSFALLINGONE = 71,
    FL_SEED_5_VENUSFALLINGTWO = 72,
    FL_SEED_6_VENUSFALLINGTHREE = 73,
    FL_SEED_7_CHOMPERFALLINGONE = 74,
    FL_SEED_8_CHOMPERFALLINGTWO = 75,
    FL_SEED_9_CHOMPERFALLINGTHREE = 76,
    FL_SEED_10_MINIFLOWERFALLINGONE = 77,
    FL_SEED_11_MINIFLOWERFALLINGTWO = 78,
    FL_SEED_12_MINIFLOWERFALLINGTHREE = 79,
    FL_SEED_13_CHOMPER = 80,
    FL_SEED_14_VENUS = 81,
    FL_SEED_15_MINIFLOWER = 82,
    FL_SEED_16_CHOMPERLANDING = 83,
    FL_SEED_17_VENUSLANDING = 84,
    FL_SEED_18_MINIFLOWERLAND = 85,
    FL_SEED_19_FALLINGFINISHED = 86,
    FL_SEED_L1_0_OFF = 87,
    FL_SEED_L1_1_TRIGGERVINE = 88,
    FL_SEED_L1_2_VINESPROUTA = 89,
    FL_SEED_L1_3_VINESPROUTB = 90,
    FL_SEED_L1_4_VINESPROUTC = 91,
    FL_SEED_L1_5_GROUNDBURST = 92,
    FL_VENUS_0_SPAWN = 93,
    FL_VENUS_1_PATHASTART = 94,
    FL_VENUS_2_PATHBSTART = 95,
    FL_VENUS_3_PATHACHOMP1 = 96,
    FL_VENUS_4_PATHBCHOMP1 = 97,
    FL_VENUS_5_DEATH = 98,
    FL_VENUS_6_OFF = 99,
    FL_VENUS_7_PATHACHOMP2 = 100,
    FL_VENUS_8_PATHACHOMP3 = 101,
    FL_VENUS_9_PATHBCHOMP2 = 102,
    FL_VENUS_10_PATHBCHOMP3 = 103,
    FL_VINE_0_FRONTSTART = 104,
    FL_VINE_1_FRONTFIRSTHOLD = 105,
    FL_VINE_2_FRONTGROW = 106,
    FL_VINE_3_FRONTSECONDHOLD = 107,
    FL_VINE_4_FRONTRETRACT = 108,
    FL_VINE_L1_0_OFF = 109,
    FL_VINE_L1_1_BACKFIRSTHOLD = 110,
    FL_VINE_L1_2_BACKGROW = 111,
    FL_VINE_L1_3_BACKSECONDHOLD = 112,
    FL_VINE_L1_4_BACKRETRACT = 113,
    FL_VINE_L1_5_BACKSTART = 114,
    FL_X_PLAT_A = 115,
    FL_X_PLAT_B = 116,
    FL_X_PLAT_C = 117,
    FL_X_PLAT_PROP = 118,
    FL_X_PLAT_SHADOW = 119,
    FL_X_HAND_F_START = 120,
    FL_X_HAND_F_FIRST = 121,
    FL_X_HAND_F_GROW = 122,
    FL_X_HAND_F_SECOND = 123,
    FL_X_HAND_F_RETRACT = 124,
    FL_X_HAND_B_START = 125,
    FL_X_HAND_B_FIRST = 126,
    FL_X_HAND_B_GROW = 127,
    FL_X_HAND_B_SECOND = 128,
    FL_X_HAND_B_RETRACT = 129,
    FL_X_GAT_FX = 130,
    FL_X_POD_FX = 131,
    FL_X_PETAL_A = 132,
    FL_X_PETAL_B = 133,
    FL_X_PETAL_PINK_A = 134,
    FL_X_PETAL_PINK_B = 135,
    FL_X_LEAF_A = 136,
    FL_X_LEAF_B = 137,
    FL_X_SPROUT_A = 138,
    FL_X_SPROUT_B = 139,
    FL_X_SPROUT_C = 140,
    FL_X_CHOMP_DEATH_EXPLO = 141,
    FL_X_MINI_DEATH_EXPLO = 142,
    FL_X_MBUL_DEATH = 143,
    FL_X_BOOM_SHADOW = 144,
    FL_BG_TWINKLE = 145,
    FL_BG_0 = 146,
    FL_BG_1 = 147,
    FL_BG_2 = 148,
    FL_BG_3 = 149,
    FL_BG_4 = 150,
    FL_BG_5 = 151,
    FL_BG_6 = 152,
    FL_BG_7 = 153,
    FL_BG_8 = 154,
    FL_X_MINI_PETAL_A = 155,
    FL_X_MINI_PETAL_B = 156,
    FL_X_MINI_PETAL_BLUE_A = 157,
    FL_X_MINI_PETAL_BLUE_B = 158,
    FLOWER_ANIM_COUNT = 159
};

// Grupos de carga (tools/repack_level_atlas.py): common, phase1, phase2
const int FLOWER_GROUP_COUNT_N = 4;
CH_RODATA int FLOWER_GROUP_FIRST[4] = {0, 7, 17, 25};
CH_RODATA int FLOWER_GROUP_COUNT[4] = {7, 10, 8, 1};
CH_RODATA uint8_t FLOWER_ANIM_GROUP[FLOWER_ANIM_COUNT] = {0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1};

CH_RODATA SpriteAnimDef FLOWER_ANIMS[FLOWER_ANIM_COUNT] = {
    {   0,   3, 12.0f, true  }, // FL_MAN_0_INTROSTART
    {   3,  24, 24.0f, true  }, // FL_MAN_1_IDLE
    {  27,  35, 24.0f, true  }, // FL_MAN_2_INTRO
    {  62,   4, 18.0f, true  }, // FL_MAN_3_TOPLASERATTACKSTART
    {  66,   2, 18.0f, true  }, // FL_MAN_4_TOPLASERATTACKPAUSE
    {  68,   4, 18.0f, true  }, // FL_MAN_5_TOPLASERATTACKPAUSEENDED
    {  72,   4, 18.0f, true  }, // FL_MAN_6_TOPLASERATTACK
    {  76,   5, 18.0f, true  }, // FL_MAN_7_TOPLASERATTACKEND
    {  81,   4, 18.0f, true  }, // FL_MAN_8_BOTTOMLASERATTACKSTART
    {  85,   2, 18.0f, true  }, // FL_MAN_9_BOTTOMLASERATTACKPAUSE
    {  87,   4, 18.0f, true  }, // FL_MAN_10_BOTTOMLASERATTACKPAUSEENDED
    {  91,   4, 18.0f, true  }, // FL_MAN_11_BOTTOMLASERATTACK
    {  95,   5, 18.0f, true  }, // FL_MAN_12_BOTTOMLASERATTACKEND
    { 100,  10, 24.0f, true  }, // FL_MAN_13_POTHANDSSTART
    { 110,   3, 12.0f, true  }, // FL_MAN_14_POTHANDSATTACKHOLD
    { 113,   6, 24.0f, true  }, // FL_MAN_15_POTHANDSOPEN
    { 119,   4, 24.0f, true  }, // FL_MAN_16_POTHANDSOPENHOLD
    { 123,   3, 24.0f, true  }, // FL_MAN_17_POTHANDSOPENHOLDEND
    { 126,   5, 24.0f, true  }, // FL_MAN_18_POTHANDSEND
    { 131,   8, 24.0f, true  }, // FL_MAN_19_GATTLINGGUNSTART
    { 139,   8, 24.0f, true  }, // FL_MAN_20_GATTLINGGUNLOOP
    { 147,   7, 24.0f, true  }, // FL_MAN_21_GATTLINGGUNEND
    { 154,   7, 24.0f, true  }, // FL_MAN_22_PHASEONEDEATH
    { 161,  87, 24.0f, true  }, // FL_MAN_23_TRANSITIONINTOPHASE2
    { 248,  16, 24.0f, true  }, // FL_MAN_24_PHASETWOIDLE
    { 264,  12, 24.0f, true  }, // FL_MAN_25_PHASETWODEATH
    { 276,  10, 24.0f, true  }, // FL_MAN_26_POLLENATTACKSTART
    { 286,  12, 24.0f, true  }, // FL_MAN_27_POLLENATTACKEND
    { 298,   2, 24.0f, true  }, // FL_MAN_28_POLLENATTACKREPEAT
    { 300,   7, 24.0f, true  }, // FL_MAN_29_BLINK
    { 307,   0, 24.0f, false }, // FL_MAN_L1_0_OFF
    { 307,  20, 24.0f, true  }, // FL_MAN_L1_1_MAINVINEINTRO
    { 327,   3, 12.0f, true  }, // FL_MAN_L1_2_MAINVINELOOP
    { 330,   0, 24.0f, false }, // FL_MAN_L2_0_OFF
    { 330,  15, 24.0f, true  }, // FL_MAN_L2_1_TWINKLE
    { 345,   8, 24.0f, true  }, // FL_BOOM_0_IDLE
    { 353,   8, 24.0f, true  }, // FL_BOOM_L1_0_IDLE
    { 361,   8, 24.0f, true  }, // FL_BUL_0_SPIN
    { 369,   4, 12.0f, true  }, // FL_BUL_1_IDLE
    { 373,  11, 24.0f, false }, // FL_BUL_2_FLOWERBULLETPOOF
    { 384,   6, 24.0f, false }, // FL_CHOMP_0_SPROUTSTART
    { 390,   4, 12.0f, false }, // FL_CHOMP_1_SPROUTEND
    { 394,   0, 24.0f, false }, // FL_CHOMP_2_OFF
    { 394,   0, 24.0f, false }, // FL_CHOMP_L1_0_OFF
    { 394,   0, 24.0f, false }, // FL_CHOMP_L1_1_TRIGGERPLANT
    { 394,   9, 24.0f, true  }, // FL_CHOMP_L1_2_IDLE1
    { 403,  10, 24.0f, true  }, // FL_CHOMP_L1_3_IDLE2
    { 413,  11, 24.0f, true  }, // FL_CHOMP_L1_4_IDLE3
    { 424,   3, 12.0f, false }, // FL_CHOMP_L1_5_DEATH
    { 427,   0, 24.0f, false }, // FL_CLOUD_0_IDLE
    { 427,   0, 24.0f, true  }, // FL_CLOUD_1_EXPLODING
    { 427,   0, 24.0f, false }, // FL_EXPLO_0_OFF
    { 427,  12, 12.0f, false }, // FL_EXPLO_1_CHOMPERDEATH
    { 439,  14, 12.0f, false }, // FL_EXPLO_2_MINIFLOWERDEATH
    { 453,   0, 24.0f, false }, // FL_EXPLO_3_DEATH
    { 453,   5, 24.0f, true  }, // FL_MINI_0_SPROUT
    { 458,   8, 12.0f, true  }, // FL_MINI_1_FLYLOOPRED
    { 466,   8, 12.0f, true  }, // FL_MINI_2_FLYLOOPBLUE
    { 474,  32, 12.0f, true  }, // FL_MINI_3_SHOOTINGLOOPRED
    { 506,  32, 12.0f, true  }, // FL_MINI_4_SHOOTINGLOOPBLUE
    { 538,  20, 12.0f, true  }, // FL_MINI_5_TRANSITIONREDTOBLUE
    { 558,   3, 12.0f, false }, // FL_MINI_6_DEATH
    { 561,   0, 24.0f, false }, // FL_MINI_7_OFF
    { 561,   4, 24.0f, true  }, // FL_MBUL_0_IDLE
    { 565,   5, 12.0f, false }, // FL_MBUL_1_DEATH
    { 570,   8, 24.0f, true  }, // FL_POLLEN_0_IDLE
    { 578,   8, 24.0f, true  }, // FL_POLLEN_1_PINKIDLE
    { 586,   0, 24.0f, false }, // FL_SEED_0_SEEDFALLING
    { 586,   4, 24.0f, false }, // FL_SEED_1_GROUNDBURSTEND
    { 590,   6, 12.0f, false }, // FL_SEED_2_GROUNDBURSTSTART
    { 596,   0, 24.0f, false }, // FL_SEED_3_OFF
    { 596,  22, 12.0f, true  }, // FL_SEED_4_VENUSFALLINGONE
    { 618,  22, 12.0f, true  }, // FL_SEED_5_VENUSFALLINGTWO
    { 640,  22, 12.0f, true  }, // FL_SEED_6_VENUSFALLINGTHREE
    { 662,  22, 12.0f, true  }, // FL_SEED_7_CHOMPERFALLINGONE
    { 684,  22, 12.0f, true  }, // FL_SEED_8_CHOMPERFALLINGTWO
    { 706,  22, 12.0f, true  }, // FL_SEED_9_CHOMPERFALLINGTHREE
    { 728,  22, 12.0f, true  }, // FL_SEED_10_MINIFLOWERFALLINGONE
    { 750,  22, 12.0f, true  }, // FL_SEED_11_MINIFLOWERFALLINGTWO
    { 772,  22, 12.0f, true  }, // FL_SEED_12_MINIFLOWERFALLINGTHREE
    { 794,   0, 24.0f, false }, // FL_SEED_13_CHOMPER
    { 794,   0, 24.0f, false }, // FL_SEED_14_VENUS
    { 794,   0, 24.0f, false }, // FL_SEED_15_MINIFLOWER
    { 794,  10, 12.0f, true  }, // FL_SEED_16_CHOMPERLANDING
    { 804,  10, 12.0f, true  }, // FL_SEED_17_VENUSLANDING
    { 814,  10, 12.0f, true  }, // FL_SEED_18_MINIFLOWERLAND
    { 824,   0, 24.0f, false }, // FL_SEED_19_FALLINGFINISHED
    { 824,   0, 24.0f, false }, // FL_SEED_L1_0_OFF
    { 824,   0, 24.0f, false }, // FL_SEED_L1_1_TRIGGERVINE
    { 824,  34, 12.0f, true  }, // FL_SEED_L1_2_VINESPROUTA
    { 858,  34, 12.0f, true  }, // FL_SEED_L1_3_VINESPROUTB
    { 892,  36, 12.0f, true  }, // FL_SEED_L1_4_VINESPROUTC
    { 928,   4, 12.0f, false }, // FL_SEED_L1_5_GROUNDBURST
    { 932,   6, 24.0f, false }, // FL_VENUS_0_SPAWN
    { 938,   2, 12.0f, true  }, // FL_VENUS_1_PATHASTART
    { 940,   2, 12.0f, true  }, // FL_VENUS_2_PATHBSTART
    { 942,   5, 24.0f, true  }, // FL_VENUS_3_PATHACHOMP1
    { 947,   5, 12.0f, true  }, // FL_VENUS_4_PATHBCHOMP1
    { 952,  12, 12.0f, false }, // FL_VENUS_5_DEATH
    { 964,   0, 24.0f, false }, // FL_VENUS_6_OFF
    { 964,   6, 12.0f, true  }, // FL_VENUS_7_PATHACHOMP2
    { 970,   7, 12.0f, true  }, // FL_VENUS_8_PATHACHOMP3
    { 977,   6, 12.0f, true  }, // FL_VENUS_9_PATHBCHOMP2
    { 983,   7, 12.0f, true  }, // FL_VENUS_10_PATHBCHOMP3
    { 990,   8, 24.0f, true  }, // FL_VINE_0_FRONTSTART
    { 998,   3, 12.0f, true  }, // FL_VINE_1_FRONTFIRSTHOLD
    { 1001,   7, 24.0f, true  }, // FL_VINE_2_FRONTGROW
    { 1008,   3, 12.0f, true  }, // FL_VINE_3_FRONTSECONDHOLD
    { 1011,  12, 24.0f, true  }, // FL_VINE_4_FRONTRETRACT
    { 1023,   0, 24.0f, false }, // FL_VINE_L1_0_OFF
    { 1023,   3, 12.0f, true  }, // FL_VINE_L1_1_BACKFIRSTHOLD
    { 1026,   6, 24.0f, true  }, // FL_VINE_L1_2_BACKGROW
    { 1032,   3, 12.0f, true  }, // FL_VINE_L1_3_BACKSECONDHOLD
    { 1035,  12, 24.0f, true  }, // FL_VINE_L1_4_BACKRETRACT
    { 1047,   6, 24.0f, true  }, // FL_VINE_L1_5_BACKSTART
    { 1053,   3, 12.0f, true  }, // FL_X_PLAT_A
    { 1056,   3, 12.0f, true  }, // FL_X_PLAT_B
    { 1059,   3, 12.0f, true  }, // FL_X_PLAT_C
    { 1062,   9, 12.0f, true  }, // FL_X_PLAT_PROP
    { 1071,   4, 12.0f, true  }, // FL_X_PLAT_SHADOW
    { 1075,   8, 24.0f, true  }, // FL_X_HAND_F_START
    { 1083,   3, 12.0f, true  }, // FL_X_HAND_F_FIRST
    { 1086,   7, 24.0f, true  }, // FL_X_HAND_F_GROW
    { 1093,   3, 12.0f, true  }, // FL_X_HAND_F_SECOND
    { 1096,  12, 24.0f, true  }, // FL_X_HAND_F_RETRACT
    { 1108,   6, 24.0f, true  }, // FL_X_HAND_B_START
    { 1114,   3, 12.0f, true  }, // FL_X_HAND_B_FIRST
    { 1117,   6, 24.0f, true  }, // FL_X_HAND_B_GROW
    { 1123,   3, 12.0f, true  }, // FL_X_HAND_B_SECOND
    { 1126,  12, 24.0f, true  }, // FL_X_HAND_B_RETRACT
    { 1138,  11, 24.0f, true  }, // FL_X_GAT_FX
    { 1149,  15, 24.0f, true  }, // FL_X_POD_FX
    { 1164,  32, 24.0f, true  }, // FL_X_PETAL_A
    { 1196,  32, 24.0f, true  }, // FL_X_PETAL_B
    { 1228,  32, 24.0f, true  }, // FL_X_PETAL_PINK_A
    { 1260,  32, 24.0f, true  }, // FL_X_PETAL_PINK_B
    { 1292,  20, 12.0f, true  }, // FL_X_LEAF_A
    { 1312,  20, 12.0f, true  }, // FL_X_LEAF_B
    { 1332,  34, 12.0f, true  }, // FL_X_SPROUT_A
    { 1366,  34, 12.0f, true  }, // FL_X_SPROUT_B
    { 1400,  36, 12.0f, true  }, // FL_X_SPROUT_C
    { 1436,  12, 12.0f, false }, // FL_X_CHOMP_DEATH_EXPLO
    { 1448,  14, 12.0f, false }, // FL_X_MINI_DEATH_EXPLO
    { 1462,   5, 12.0f, false }, // FL_X_MBUL_DEATH
    { 1467,   3, 12.0f, true  }, // FL_X_BOOM_SHADOW
    { 1470,  46, 12.0f, true  }, // FL_BG_TWINKLE
    { 1516,   1, 12.0f, false }, // FL_BG_0
    { 1517,   1, 12.0f, false }, // FL_BG_1
    { 1518,   1, 12.0f, false }, // FL_BG_2
    { 1519,   1, 12.0f, false }, // FL_BG_3
    { 1520,   1, 12.0f, false }, // FL_BG_4
    { 1521,   1, 12.0f, false }, // FL_BG_5
    { 1522,   1, 12.0f, false }, // FL_BG_6
    { 1523,   1, 12.0f, false }, // FL_BG_7
    { 1524,   1, 12.0f, false }, // FL_BG_8
    { 1525,  20, 24.0f, true  }, // FL_X_MINI_PETAL_A
    { 1545,  20, 24.0f, true  }, // FL_X_MINI_PETAL_B
    { 1565,  10, 12.0f, true  }, // FL_X_MINI_PETAL_BLUE_A
    { 1575,  20, 12.0f, true  }, // FL_X_MINI_PETAL_BLUE_B
};

#ifndef __PSP__
CH_RODATA SpriteFrame FLOWER_FRAMES[1595] = {
    {  1, 1691,  671,  298,  550,  -136,  -456 }, // flower_intro_0001
    {  1, 1394,  671,  295,  552,  -132,  -458 }, // flower_intro_0002
    {  2, 1477,  619,  296,  550,  -133,  -455 }, // flower_intro_0003
    {  4, 1434,  632,  514,  621,  -278,  -529 }, // flower_idle_0001
    {  4, 1434,  632,  514,  621,  -278,  -529 }, // flower_idle_0001
    {  4, 1434,  632,  514,  621,  -278,  -529 }, // flower_idle_0001
    {  4, 1434,  632,  514,  621,  -278,  -529 }, // flower_idle_0001
    {  3,  343, 1410,  492,  635,  -287,  -542 }, // flower_idle_0002
    {  4,    2,  656,  485,  651,  -282,  -559 }, // flower_idle_0003
    {  3, 1556,    2,  474,  663,  -280,  -572 }, // flower_idle_0004
    {  0, 1452,  824,  455,  677,  -260,  -586 }, // flower_idle_0005
    {  1, 1404,    2,  414,  667,  -237,  -576 }, // flower_idle_0006
    {  3, 1485, 1384,  371,  653,  -208,  -563 }, // flower_idle_0007
    {  3,    2, 1403,  339,  639,  -188,  -549 }, // flower_idle_0008
    {  4, 1152,    2,  319,  628,  -174,  -537 }, // flower_idle_0009
    {  4, 1572, 1255,  308,  621,  -169,  -530 }, // flower_idle_0010
    {  4, 1572, 1255,  308,  621,  -169,  -530 }, // flower_idle_0010
    {  4, 1572, 1255,  308,  621,  -169,  -530 }, // flower_idle_0010
    {  4, 1572, 1255,  308,  621,  -169,  -530 }, // flower_idle_0010
    {  4, 1261, 1267,  309,  625,  -158,  -539 }, // flower_idle_0011
    {  4,  401, 1309,  333,  632,  -161,  -547 }, // flower_idle_0012
    {  4,  364,    2,  333,  645,  -145,  -559 }, // flower_idle_0013
    {  4,    2,    2,  360,  652,  -152,  -569 }, // flower_idle_0014
    {  4,    2, 1309,  397,  644,  -182,  -564 }, // flower_idle_0015
    {  4,  980,  635,  452,  630,  -208,  -550 }, // flower_idle_0016
    {  4,  489,  649,  489,  631,  -242,  -541 }, // flower_idle_0017
    {  4, 1473,    2,  508,  627,  -262,  -533 }, // flower_idle_0018
    {  1, 1691,  671,  298,  550,  -136,  -456 }, // flower_intro_0001
    {  1, 1691,  671,  298,  550,  -136,  -456 }, // flower_intro_0001
    {  1, 1394,  671,  295,  552,  -132,  -458 }, // flower_intro_0002
    {  1, 1394,  671,  295,  552,  -132,  -458 }, // flower_intro_0002
    {  2, 1477,  619,  296,  550,  -133,  -455 }, // flower_intro_0003
    {  2, 1477,  619,  296,  550,  -133,  -455 }, // flower_intro_0003
    {  0, 1418, 1503,  536,  541,  -378,  -444 }, // flower_intro_0004
    {  6,    2,  594,  302,  517,  -147,  -420 }, // flower_intro_0005
    {  6,    2, 1113,  317,  500,  -175,  -406 }, // flower_intro_0006
    {  5, 1663, 1214,  376,  530,  -245,  -437 }, // flower_intro_0007
    {  2, 1067,  619,  408,  556,  -296,  -483 }, // flower_intro_0008
    {  4,  736, 1282,  523,  630,  -351,  -559 }, // flower_intro_0009
    {  3,    2,  719,  757,  682,  -509,  -606 }, // flower_intro_0010
    {  2, 1066, 1197,  820,  725,  -580,  -627 }, // flower_intro_0011
    {  1, 1080, 1225,  823,  715,  -589,  -621 }, // flower_intro_0012
    {  3,    2,    2,  785,  715,  -566,  -624 }, // flower_intro_0013
    {  3,  789,    2,  765,  719,  -539,  -625 }, // flower_intro_0014
    {  1, 1080, 1225,  823,  715,  -589,  -621 }, // flower_intro_0012
    {  3,    2,    2,  785,  715,  -566,  -624 }, // flower_intro_0013
    {  3,  789,    2,  765,  719,  -539,  -625 }, // flower_intro_0014
    {  1, 1080, 1225,  823,  715,  -589,  -621 }, // flower_intro_0012
    {  3,    2,    2,  785,  715,  -566,  -624 }, // flower_intro_0013
    {  3,  789,    2,  765,  719,  -539,  -625 }, // flower_intro_0014
    {  1, 1080, 1225,  823,  715,  -589,  -621 }, // flower_intro_0012
    {  3,    2,    2,  785,  715,  -566,  -624 }, // flower_intro_0013
    {  3,  789,    2,  765,  719,  -539,  -625 }, // flower_intro_0014
    {  1, 1080, 1225,  823,  715,  -589,  -621 }, // flower_intro_0012
    {  3,    2,    2,  785,  715,  -566,  -624 }, // flower_intro_0013
    {  3,  789,    2,  765,  719,  -539,  -625 }, // flower_intro_0014
    {  3,  761,  723,  722,  685,  -509,  -605 }, // flower_intro_0015
    {  2, 1069,    2,  797,  615,  -498,  -532 }, // flower_intro_0016
    {  5, 1059, 1239,  602,  591,  -265,  -503 }, // flower_intro_0017
    {  6,    2,    2,  583,  590,  -243,  -500 }, // flower_intro_0018
    {  5, 1034,  621,  555,  616,  -242,  -523 }, // flower_intro_0019
    {  5, 1034,    2,  537,  617,  -265,  -528 }, // flower_intro_0020
    { 11,    2,    2,  344,  875,  -163,  -781 }, // flower_phase_one_laser_top_0001
    {  8, 1157,  730,  888,  876,  -654,  -781 }, // flower_phase_one_laser_top_0002
    { 10,    2,    2, 1047,  821,  -772,  -725 }, // flower_phase_one_laser_top_0003
    { 11,    2,  879,  398,  874,  -107,  -781 }, // flower_phase_one_laser_top_0004
    {  9, 1143,  881,  400,  877,   -95,  -781 }, // flower_phase_one_laser_top_0005
    { 11,  348,    2,  398,  822,   -87,  -725 }, // flower_phase_one_laser_top_0006
    {  7, 1232,  917,  679,  880,  -456,  -781 }, // flower_phase_one_laser_top_0007
    {  9, 1545,  881,  420,  875,  -194,  -781 }, // flower_phase_one_laser_top_0008
    {  9, 1149,    2,  554,  877,  -382,  -781 }, // flower_phase_one_laser_top_0009
    {  7, 1253,    2,  752,  913,  -598,  -818 }, // flower_phase_one_laser_top_0010
    {  9,    2,  686, 1139,  725,  -992,  -630 }, // flower_phase_one_laser_top_0011
    {  8,    2,  730, 1153,  688,  -997,  -593 }, // flower_phase_one_laser_top_0012
    {  9,    2,    2, 1145,  682,  -997,  -588 }, // flower_phase_one_laser_top_0013
    {  8,    2,    2, 1160,  726,  -997,  -632 }, // flower_phase_one_laser_top_0014
    { 10,    2,  825, 1045,  674,  -896,  -569 }, // flower_phase_one_laser_top_0015
    { 10, 1051,  715,  993,  733,  -844,  -629 }, // flower_phase_one_laser_top_0016
    { 11, 1305,    2,  463,  669,  -314,  -574 }, // flower_phase_one_laser_top_0017
    { 11, 1515, 1336,  351,  652,  -214,  -561 }, // flower_phase_one_laser_top_0018
    { 10, 1051,    2,  995,  711,  -841,  -621 }, // flower_phase_one_laser_top_0019
    { 12, 1727,    2,  304,  609,  -141,  -521 }, // flower_phase_one_laser_bottom_0001
    {  8,    2, 1420, 1116,  490,  -871,  -397 }, // flower_phase_one_laser_bottom_0002
    { 16,  450, 1624,  367,  409,   -95,  -317 }, // flower_phase_one_laser_bottom_0003
    { 16,    2, 1624,  446,  419,  -166,  -327 }, // flower_phase_one_laser_bottom_0004
    { 16,  902,  550,  373,  373,   -85,  -282 }, // flower_phase_one_laser_bottom_0005
    { 16,  939,    2,  360,  369,   -81,  -275 }, // flower_phase_one_laser_bottom_0006
    { 15,  498, 1189,  552,  586,  -282,  -495 }, // flower_phase_one_laser_bottom_0007
    { 16,  512,  550,  388,  366,  -126,  -272 }, // flower_phase_one_laser_bottom_0008
    {  8, 1120, 1608,  585,  438,  -322,  -265 }, // flower_phase_one_laser_bottom_0009
    { 10,    2, 1501,  727,  450,  -497,  -237 }, // flower_phase_one_laser_bottom_0010
    {  7,    2, 1198, 1225,  412, -1018,  -212 }, // flower_phase_one_laser_bottom_0011
    {  7,    2,    2, 1249,  394, -1045,  -228 }, // flower_phase_one_laser_bottom_0012
    {  7,    2,  398, 1236,  403, -1032,  -232 }, // flower_phase_one_laser_bottom_0013
    {  7,    2,  803, 1228,  393, -1024,  -205 }, // flower_phase_one_laser_bottom_0014
    {  7,    2, 1612, 1173,  404,  -971,  -243 }, // flower_phase_one_laser_bottom_0015
    {  9,    2, 1413, 1107,  522,  -926,  -390 }, // flower_phase_one_laser_bottom_0016
    {  8, 1164,    2,  878,  574,  -740,  -485 }, // flower_phase_one_laser_bottom_0017
    { 15,  508,  593,  571,  578,  -412,  -489 }, // flower_phase_one_laser_bottom_0018
    { 13,  548, 1242,  612,  612,  -383,  -521 }, // flower_phase_one_laser_bottom_0019
    { 12, 1646,  633,  356,  619,  -200,  -538 }, // flower_phase_one_hands_0001
    { 11,  958,  673,  420,  665,  -227,  -580 }, // flower_phase_one_hands_0002
    { 11, 1380,  673,  421,  661,  -233,  -576 }, // flower_phase_one_hands_0003
    { 12,  553, 1314,  477,  644,  -255,  -558 }, // flower_phase_one_hands_0004
    { 12, 1452, 1286,  510,  624,  -261,  -536 }, // flower_phase_one_hands_0005
    { 13,    2, 1246,  544,  618,  -270,  -528 }, // flower_phase_one_hands_0006
    { 14, 1041,  604,  554,  597,  -264,  -504 }, // flower_phase_one_hands_0007
    { 15,  447,    2,  570,  589,  -270,  -487 }, // flower_phase_one_hands_0008
    { 10, 1049, 1450,  586,  595,  -278,  -492 }, // flower_phase_one_hands_0009
    { 14,  613,    2,  595,  600,  -285,  -494 }, // flower_phase_one_hands_0010
    { 13, 1093,  617,  606,  612,  -295,  -503 }, // flower_phase_one_hands_0012a
    { 14,    2,    2,  609,  608,  -297,  -499 }, // flower_phase_one_hands_0012b
    { 13, 1162, 1231,  605,  611,  -295,  -500 }, // flower_phase_one_hands_0012c
    { 14,    2,  612,  602,  607,  -295,  -494 }, // flower_phase_one_hands_0013
    { 13,  511,  625,  580,  615,  -276,  -504 }, // flower_phase_one_hands_0014
    { 12, 1093,  651,  551,  633,  -242,  -518 }, // flower_phase_one_hands_0015
    { 12,    2, 1316,  549,  653,  -242,  -540 }, // flower_phase_one_hands_0016
    { 11,  402,  826,  554,  674,  -244,  -562 }, // flower_phase_one_hands_0017
    { 12,    2,    2,  555,  656,  -244,  -547 }, // flower_phase_one_hands_0018
    { 12,  540,  660,  551,  652,  -241,  -541 }, // flower_phase_one_hands_0019
    { 11,  958, 1340,  555,  661,  -245,  -549 }, // flower_phase_one_hands_0020
    { 11,  748,    2,  555,  669,  -240,  -555 }, // flower_phase_one_hands_0021
    { 11,  958, 1340,  555,  661,  -245,  -549 }, // flower_phase_one_hands_0020
    { 12,  559,    2,  568,  647,  -256,  -536 }, // flower_phase_one_hands_0022
    { 12, 1129,    2,  596,  629,  -288,  -519 }, // flower_phase_one_hands_0023
    { 13,    2,    2,  610,  621,  -300,  -511 }, // flower_phase_one_hands_0024
    { 12,    2,  660,  536,  654,  -237,  -542 }, // flower_phase_one_hands_0025
    { 12, 1032, 1314,  418,  637,  -195,  -528 }, // flower_phase_one_hands_0026
    { 13, 1012,    2,  434,  613,  -214,  -511 }, // flower_phase_one_hands_0027
    { 14,  489, 1221,  469,  601,  -253,  -500 }, // flower_phase_one_hands_0028
    { 13, 1448,    2,  522,  606,  -292,  -514 }, // flower_phase_one_hands_0029
    {  9, 1705,    2,  323,  621,  -171,  -532 }, // flower_phase_one_gatling_0001
    { 13,  614,    2,  396,  614,  -231,  -528 }, // flower_phase_one_gatling_0002
    { 15,    2,  596,  504,  591,  -279,  -504 }, // flower_phase_one_gatling_0003
    { 15, 1019,    2,  495,  574,  -233,  -487 }, // flower_phase_one_gatling_0004
    { 14,  960, 1215,  457,  600,  -170,  -514 }, // flower_phase_one_gatling_0005
    { 15,    2, 1189,  494,  589,  -170,  -503 }, // flower_phase_one_gatling_0006
    { 16,    2,  557,  508,  547,  -168,  -461 }, // flower_phase_one_gatling_0007
    { 14, 1210,    2,  488,  594,  -160,  -509 }, // flower_phase_one_gatling_0008
    { 14, 1419, 1203,  468,  593,  -149,  -510 }, // flower_phase_one_gatling_0009
    { 16,    2,    2,  453,  553,  -131,  -474 }, // flower_phase_one_gatling_0010
    { 15,    2,    2,  443,  592,  -124,  -510 }, // flower_phase_one_gatling_0011
    { 15, 1081, 1144,  426,  562,  -102,  -479 }, // flower_phase_one_gatling_0012
    { 14,  606,  612,  433,  601,  -112,  -517 }, // flower_phase_one_gatling_0013
    { 15, 1081,  578,  430,  564,  -105,  -481 }, // flower_phase_one_gatling_0014
    { 14, 1597,  598,  444,  593,  -123,  -511 }, // flower_phase_one_gatling_0015
    { 15, 1513, 1138,  454,  562,  -132,  -478 }, // flower_phase_one_gatling_0016
    { 15, 1516,  570,  458,  566,  -129,  -483 }, // flower_phase_one_gatling_0017
    { 11,  402, 1502,  482,  536,  -139,  -449 }, // flower_phase_one_gatling_0018
    { 16,    2, 1106,  507,  516,  -160,  -430 }, // flower_phase_one_gatling_0019
    { 16,  457,    2,  480,  546,  -156,  -461 }, // flower_phase_one_gatling_0020
    { 15, 1516,    2,  460,  566,  -186,  -474 }, // flower_phase_one_gatling_0021
    { 14,    2, 1221,  485,  603,  -254,  -514 }, // flower_phase_one_gatling_0022
    { 13,    2,  625,  507,  619,  -277,  -529 }, // flower_phase_one_gatling_0023
    {  5, 1573,    2,  427,  605,  -189,  -540 }, // flower_phase2_trans_0004
    {  5, 1591,  609,  446,  603,  -193,  -543 }, // flower_phase2_trans_0005
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5, 1591,  609,  446,  603,  -193,  -543 }, // flower_phase2_trans_0005
    { 22, 1504,  621,  426,  611,  -217,  -531 }, // flower_phase2_trans_0001
    { 23,  519,  534,  445,  606,  -221,  -531 }, // flower_phase2_trans_0002
    { 23,  966,    2,  397,  604,  -184,  -537 }, // flower_phase2_trans_0003
    {  5, 1573,    2,  427,  605,  -189,  -540 }, // flower_phase2_trans_0004
    {  5, 1573,    2,  427,  605,  -189,  -540 }, // flower_phase2_trans_0004
    {  5, 1591,  609,  446,  603,  -193,  -543 }, // flower_phase2_trans_0005
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    {  5,  518,  625,  514,  615,  -195,  -554 }, // flower_phase2_trans_0006
    {  5,  518, 1242,  539,  611,  -207,  -552 }, // flower_phase2_trans_0007
    { 23,    2,  534,  515,  609,  -223,  -551 }, // flower_phase2_trans_0008
    { 18,    2, 1413,  667,  610,  -317,  -543 }, // flower_phase2_trans_0009
    { 19,    2,    2,  665,  597,  -325,  -530 }, // flower_phase2_trans_0010
    { 23,    2, 1145,  607,  580,  -304,  -515 }, // flower_phase2_trans_0011
    { 24,    2,    2,  568,  575,  -277,  -507 }, // flower_phase2_trans_0012
    { 22, 1505, 1234,  538,  609,  -263,  -541 }, // flower_phase2_trans_0013
    { 22,  981,  621,  521,  616,  -245,  -544 }, // flower_phase2_trans_0014
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,    2,  627,  536,  622,  -222,  -548 }, // flower_phase2_trans_0015
    { 22,  977, 1246,  526,  616,  -253,  -545 }, // flower_phase2_trans_0016
    { 22,  446, 1251,  529,  621,  -175,  -543 }, // flower_phase2_trans_0017
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  929,  650,  344,  644,  -153,  -548 }, // flower_phase2_trans_0018
    { 17,  449,  726,  316,  638,  -134,  -548 }, // flower_phase2_trans_0019
    { 21,    2,    2,  329,  632,  -141,  -547 }, // flower_phase2_trans_0020
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20, 1450,    2,  367,  638,  -158,  -544 }, // flower_phase2_trans_0022
    { 20, 1663,  642,  331,  634,  -142,  -550 }, // flower_phase2_trans_0021
    { 20,  938, 1296,  376,  639,  -164,  -536 }, // flower_phase2_trans_0023
    { 20, 1450,    2,  367,  638,  -158,  -544 }, // flower_phase2_trans_0022
    { 19,  880,    2,  391,  656,  -162,  -542 }, // flower_phase2_trans_0025
    { 20, 1275,  646,  386,  638,  -167,  -530 }, // flower_phase2_trans_0024
    { 19,  414, 1267,  399,  659,  -161,  -544 }, // flower_phase2_trans_0026
    { 19,  880,    2,  391,  656,  -162,  -542 }, // flower_phase2_trans_0025
    { 19,    2, 1267,  410,  664,  -156,  -544 }, // flower_phase2_trans_0027
    { 19,  414, 1267,  399,  659,  -161,  -544 }, // flower_phase2_trans_0026
    { 19,  880,    2,  391,  656,  -162,  -542 }, // flower_phase2_trans_0025
    { 19,    2, 1267,  410,  664,  -156,  -544 }, // flower_phase2_trans_0027
    { 19,  414, 1267,  399,  659,  -161,  -544 }, // flower_phase2_trans_0026
    { 19,    2,  601,  425,  664,  -159,  -544 }, // flower_phase2_trans_0028
    { 19,    2, 1267,  410,  664,  -156,  -544 }, // flower_phase2_trans_0027
    { 19,  414, 1267,  399,  659,  -161,  -544 }, // flower_phase2_trans_0026
    { 19,    2,  601,  425,  664,  -159,  -544 }, // flower_phase2_trans_0028
    { 19,    2, 1267,  410,  664,  -156,  -544 }, // flower_phase2_trans_0027
    { 18, 1523, 1365,  438,  664,  -158,  -539 }, // flower_phase2_trans_0029
    { 19,  429,  601,  449,  658,  -159,  -533 }, // flower_phase2_trans_0030
    { 19, 1284,  661,  453,  651,  -159,  -525 }, // flower_phase2_idle_0001
    { 20,    2,  653,  460,  647,  -160,  -514 }, // flower_phase2_idle_0002
    { 20,  464,  653,  463,  646,  -158,  -506 }, // flower_phase2_idle_0003
    { 20,    2, 1302,  466,  646,  -157,  -501 }, // flower_phase2_idle_0004
    { 20,  470, 1301,  466,  645,  -161,  -496 }, // flower_phase2_idle_0005
    { 19,  815, 1261,  467,  657,  -163,  -503 }, // flower_phase2_idle_0006
    { 18, 1505,    2,  467,  680,  -171,  -519 }, // flower_phase2_idle_0007
    { 18,    2,  712,  467,  699,  -174,  -535 }, // flower_phase2_idle_0008
    { 17, 1282,  872,  495,  710,  -182,  -547 }, // flower_phase2_idle_0009
    { 17,  767,  872,  513,  710,  -196,  -550 }, // flower_phase2_idle_0010
    { 18,    2,    2,  518,  708,  -201,  -553 }, // flower_phase2_idle_0011
    { 18,  471,  712,  513,  698,  -195,  -551 }, // flower_phase2_idle_0012
    { 18, 1002,    2,  501,  684,  -185,  -542 }, // flower_phase2_idle_0013
    { 18,  522,    2,  478,  685,  -171,  -539 }, // flower_phase2_idle_0014
    { 18, 1505,  684,  470,  679,  -169,  -536 }, // flower_phase2_idle_0015
    { 18,  986,  689,  463,  667,  -163,  -533 }, // flower_phase2_idle_0016
    { 21,  333,    2,  457,  631,  -170,  -485 }, // flower_phase2_death_0001
    { 21,    2, 1269,  479,  630,  -183,  -484 }, // flower_phase2_death_0002
    { 22,    2,    2,  467,  623,  -173,  -472 }, // flower_phase2_death_0003
    { 22,  471,    2,  470,  622,  -176,  -468 }, // flower_phase2_death_0004
    { 21, 1455, 1199,  480,  625,  -183,  -466 }, // flower_phase2_death_0005
    { 21,  792,    2,  483,  629,  -178,  -467 }, // flower_phase2_death_0006
    { 21, 1277,    2,  495,  626,  -184,  -464 }, // flower_phase2_death_0007
    { 21,    2,  636,  479,  631,  -183,  -471 }, // flower_phase2_death_0008
    { 21,  981, 1263,  472,  626,  -175,  -476 }, // flower_phase2_death_0009
    { 21,  483, 1267,  496,  628,  -164,  -480 }, // flower_phase2_death_0010
    { 21,  945,  633,  465,  628,  -170,  -482 }, // flower_phase2_death_0011
    { 21,  483,  635,  460,  630,  -163,  -483 }, // flower_phase2_death_0012
    { 17,    2,  726,  445,  767,  -159,  -528 }, // flower_phase2_spit_0001
    { 20,  508,    2,  438,  646,  -154,  -522 }, // flower_phase2_spit_0002
    { 22,    2, 1251,  442,  622,  -150,  -501 }, // flower_phase2_spit_0003
    { 23, 1051, 1192,  451,  587,  -140,  -482 }, // flower_phase2_spit_0004
    { 22, 1542,    2,  492,  608,  -141,  -508 }, // flower_phase2_spit_0005
    { 20,    2,    2,  504,  649,  -142,  -552 }, // flower_phase2_spit_0006
    { 19, 1284, 1314,  508,  649,  -141,  -552 }, // flower_phase2_spit_0007
    { 20,  948,    2,  500,  642,  -137,  -538 }, // flower_phase2_spit_0008
    { 23, 1365,    2,  509,  596,  -144,  -493 }, // flower_phase2_spit_0009
    { 24,    2,  579,  511,  575,  -149,  -472 }, // flower_phase2_spit_0010
    { 18,  986, 1365,  535,  673,  -169,  -455 }, // flower_phase2_spit_0011
    { 24,    2, 1156,  547,  567,  -200,  -452 }, // flower_phase2_spit_0012
    { 23, 1365,  600,  576,  590,  -243,  -471 }, // flower_phase2_spit_0013
    { 22,  943,    2,  597,  617,  -288,  -474 }, // flower_phase2_spit_0014
    { 21, 1412,  630,  625,  567,  -335,  -429 }, // flower_phase2_spit_0015
    { 23,    2,    2,  612,  530,  -326,  -396 }, // flower_phase2_spit_0016
    { 24,  515,  579,  537,  560,  -255,  -423 }, // flower_phase2_spit_0017
    { 23, 1504, 1192,  510,  586,  -229,  -452 }, // flower_phase2_spit_0018
    { 23,  611, 1142,  438,  606,  -162,  -477 }, // flower_phase2_spit_0019
    { 22,  540,  626,  439,  618,  -159,  -490 }, // flower_phase2_spit_0020
    { 20, 1316, 1286,  469,  635,  -180,  -508 }, // flower_phase2_spit_0021
    { 19, 1284,    2,  456,  657,  -162,  -529 }, // flower_phase2_spit_0022
    { 20, 1316, 1286,  469,  635,  -180,  -508 }, // flower_phase2_spit_0021
    { 19, 1284,    2,  456,  657,  -162,  -529 }, // flower_phase2_spit_0022
    {  4,  699,    2,  451,  631,  -207,  -549 }, // flower_blink_0016
    {  3,  837, 1410,  488,  632,  -241,  -540 }, // flower_blink_0017
    {  3, 1485,  723,  507,  659,  -261,  -563 }, // flower_blink_0018
    {  5,    2,    2,  514,  621,  -278,  -529 }, // flower_blink_0018A
    {  5,    2,  625,  514,  621,  -278,  -529 }, // flower_blink_0018B
    {  5,    2, 1248,  514,  621,  -278,  -529 }, // flower_blink_0018C
    {  5,  518,    2,  514,  621,  -278,  -529 }, // flower_blink_0018D
    { 17, 1663,  694,  114,  102,  -146,   -82 }, // flower_phase2_ground_vine_0001
    { 17, 1906,    2,  139,  158,  -155,  -137 }, // flower_phase2_ground_vine_0002
    { 17, 1779,  752,  202,  194,  -231,  -171 }, // flower_phase2_ground_vine_0003
    { 17, 1779,  558,  250,  192,  -274,  -165 }, // flower_phase2_ground_vine_0004
    { 19,  880,  871,  325,  200,  -347,  -167 }, // flower_phase2_ground_vine_0005
    { 19,  880,  660,  366,  209,  -384,  -173 }, // flower_phase2_ground_vine_0006
    { 21, 1455, 1826,  433,  201,  -451,  -161 }, // flower_phase2_ground_vine_0007
    { 17, 1336, 1812,  513,  209,  -541,  -159 }, // flower_phase2_ground_vine_0008
    { 17, 1336, 1584,  577,  226,  -606,  -178 }, // flower_phase2_ground_vine_0009
    { 17,  695, 1686,  639,  220,  -666,  -169 }, // flower_phase2_ground_vine_0010
    { 17,    2, 1686,  691,  203,  -716,  -152 }, // flower_phase2_ground_vine_0011
    { 17,    2, 1495,  763,  189,  -789,  -136 }, // flower_phase2_ground_vine_0012
    { 17,  845,  694,  816,  176,  -841,  -122 }, // flower_phase2_ground_vine_0013
    { 17,    2,  570,  841,  154,  -866,   -99 }, // flower_phase2_ground_vine_0014
    { 17,  899,  558,  870,  134,  -896,   -80 }, // flower_phase2_ground_vine_0015
    { 17,    2,  445,  895,  123,  -920,   -71 }, // flower_phase2_ground_vine_0016
    { 17,  934,  433,  908,  123,  -932,   -69 }, // flower_phase2_ground_vine_0017
    { 17,    2,  324,  930,  119,  -955,   -70 }, // flower_phase2_ground_vine_0018
    { 17,  948,  300,  940,  131,  -967,   -72 }, // flower_phase2_ground_vine_0019
    { 17,    2,  201,  944,  121,  -973,   -73 }, // flower_phase2_ground_vine_0020
    { 17,  954,  180,  948,  118,  -976,   -71 }, // flower_phase2_ground_vine_0021
    { 17,    2,    2,  950,  197,  -977,  -140 }, // flower_phase2_ground_vine_0022
    { 17,  954,    2,  950,  176,  -977,  -125 }, // flower_phase2_ground_vine_0023
    {  2, 1723, 1924,  112,   98,   -20,    11 }, // flower_hand_fx_0001
    {  5, 1663, 1746,  181,  297,   -91,  -138 }, // flower_hand_fx_0002
    {  6,  587,    2,  176,  408,   -87,  -212 }, // flower_hand_fx_0003
    {  6,  496, 1033,  177,  420,   -87,  -217 }, // flower_hand_fx_0004
    {  6,    2, 1615,  184,  430,   -91,  -223 }, // flower_hand_fx_0005
    {  6,  481,  594,  177,  437,   -87,  -224 }, // flower_hand_fx_0006
    {  6,  321, 1047,  173,  446,   -85,  -227 }, // flower_hand_fx_0007
    {  6,  306,  594,  173,  451,   -87,  -230 }, // flower_hand_fx_0008
    {  6,  353, 1495,  176,  422,   -89,  -212 }, // flower_hand_fx_0009
    {  6,  188, 1615,  163,  428,   -88,  -213 }, // flower_hand_fx_0010
    {  4, 1882, 1255,  163,  434,   -93,  -219 }, // flower_hand_fx_0011
    {  2, 1888, 1427,  141,  441,   -65,  -221 }, // flower_hand_fx_0012
    {  2, 1888,  981,  140,  444,   -64,  -223 }, // flower_hand_fx_0013
    {  1, 1905, 1223,  135,  447,   -63,  -225 }, // flower_hand_fx_0014
    {  0, 1909,  824,  130,  450,   -58,  -226 }, // flower_hand_fx_0015
    {  8, 1352,  578,  170,  118,   -68,   -62 }, // flower_boomerang_0001
    {  8,    2, 1912,  215,  129,  -105,   -79 }, // flower_boomerang_0002
    { 15,  510, 1907,  161,  117,   -98,   -65 }, // flower_boomerang_0003
    {  8,  604, 1912,  173,   93,   -91,   -52 }, // flower_boomerang_0004
    {  9,  304, 1937,  129,   97,   -66,   -60 }, // flower_boomerang_0005
    {  8,  219, 1912,  201,   94,  -106,   -54 }, // flower_boomerang_0006
    {  9,    2, 1937,  160,  101,   -70,   -64 }, // flower_boomerang_0007
    {  8,  422, 1912,  180,  122,   -87,   -71 }, // flower_boomerang_0008
    {  8, 1352,  578,  170,  118,   -68,   -62 }, // flower_boomerang_0001
    {  8,    2, 1912,  215,  129,  -105,   -79 }, // flower_boomerang_0002
    { 15,  510, 1907,  161,  117,   -98,   -65 }, // flower_boomerang_0003
    {  8,  604, 1912,  173,   93,   -91,   -52 }, // flower_boomerang_0004
    {  9,  304, 1937,  129,   97,   -66,   -60 }, // flower_boomerang_0005
    {  8,  219, 1912,  201,   94,  -106,   -54 }, // flower_boomerang_0006
    {  9,    2, 1937,  160,  101,   -70,   -64 }, // flower_boomerang_0007
    {  8,  422, 1912,  180,  122,   -87,   -71 }, // flower_boomerang_0008
    { 15, 1972, 1208,   72,   64,   -27,   -27 }, // flower_acorn_spin_0001
    { 14, 1912, 1984,   66,   62,   -26,   -29 }, // flower_acorn_spin_0002
    { 15, 1978,    2,   66,   67,   -27,   -30 }, // flower_acorn_spin_0003
    { 15, 1978,  276,   64,   63,   -24,   -28 }, // flower_acorn_spin_0004
    { 15, 1976,  706,   70,   63,   -27,   -28 }, // flower_acorn_spin_0005
    { 15,  982, 1933,   66,   68,   -22,   -27 }, // flower_acorn_spin_0006
    { 15, 1727, 1975,   64,   71,   -24,   -30 }, // flower_acorn_spin_0007
    { 15, 1978,  209,   64,   65,   -22,   -27 }, // flower_acorn_spin_0008
    { 11,  886, 2003,   92,   42,   -37,   -12 }, // flower_acorn_shoot_0001
    { 11,  980, 2003,   89,   42,   -37,   -13 }, // flower_acorn_shoot_0002
    {  8, 1707, 2006,   92,   40,   -37,   -11 }, // flower_acorn_shoot_0003
    {  8, 1810, 2005,   92,   41,   -36,   -12 }, // flower_acorn_shoot_0004
    { 14, 1311, 1817,  103,  106,   -52,   -46 }, // flower_acorn_explode_0001
    { 16, 1277,  785,  124,  130,   -63,   -58 }, // flower_acorn_explode_0002
    { 16, 1301,  138,  146,  151,   -70,   -68 }, // flower_acorn_explode_0003
    { 14,  819, 1824,  158,  164,   -76,   -74 }, // flower_acorn_explode_0004
    { 13,  361, 1866,  160,  171,   -79,   -77 }, // flower_acorn_explode_0005
    { 13,  191, 1866,  168,  177,   -81,   -80 }, // flower_acorn_explode_0006
    { 16, 1277,  648,  131,  135,   -60,   -57 }, // flower_acorn_explode_0007
    { 16,  933, 1360,  134,  142,   -59,   -59 }, // flower_acorn_explode_0008
    { 16,  933, 1213,  136,  145,   -61,   -62 }, // flower_acorn_explode_0009
    {  9,  164, 1937,  138,   59,   -61,   -63 }, // flower_acorn_explode_0010
    {  8, 2019, 1608,   25,   24,   -60,   -63 }, // flower_acorn_explode_0011
    {  8,  604, 2007,   81,   32,   -39,    21 }, // flower_vine_groundburst_0001
    { 11, 1071, 2003,   82,   42,   -40,    11 }, // flower_vine_groundburst_0002
    { 11, 1706, 1990,   82,   50,   -40,     3 }, // flower_vine_groundburst_0003
    { 11, 1071, 2003,   82,   42,   -40,    11 }, // flower_vine_groundburst_0002
    {  8,  604, 2007,   81,   32,   -39,    21 }, // flower_vine_groundburst_0001
    { 11, 1706, 1990,   82,   50,   -40,     3 }, // flower_vine_groundburst_0003
    {  8, 1904, 2005,   76,   41,   -36,    -4 }, // flower_vine_groundburst_0004
    {  9,  164, 1998,   97,   45,   -45,   -18 }, // flower_vine_groundburst_0005
    {  9,  941, 1996,  118,   49,   -57,   -33 }, // flower_vine_groundburst_0006
    {  8,  219, 2008,  133,   35,   -61,   -22 }, // flower_vine_groundburst_0007
    { 15, 1793, 1975,   65,   69,   -33,   -16 }, // flower_chomper_0001
    { 15, 1580, 1975,   76,   71,   -41,   -21 }, // flower_chomper_0002
    {  7, 1177, 1612,   50,  128,   -25,   -84 }, // flower_chomper_0003
    { 11, 1991,  204,   49,  108,   -26,   -65 }, // flower_chomper_0004
    { 13, 1701, 1123,   55,  106,   -28,   -63 }, // flower_chomper_0005
    { 13, 1073, 1856,   62,  102,   -31,   -56 }, // flower_chomper_0006
    { 14, 1985,  325,   61,   86,   -32,   -38 }, // flower_chomper_0007
    { 14, 1232, 1946,   77,   62,   -37,    -8 }, // flower_chomper_0008
    { 15, 1972, 1138,   73,   68,   -34,   -12 }, // flower_chomper_0009
    { 15, 1793, 1975,   65,   69,   -33,   -16 }, // flower_chomper_0001
    { 15, 1580, 1975,   76,   71,   -41,   -21 }, // flower_chomper_0002
    {  7, 1177, 1612,   50,  128,   -25,   -84 }, // flower_chomper_0003
    { 11, 1991,  204,   49,  108,   -26,   -65 }, // flower_chomper_0004
    { 13, 1701, 1123,   55,  106,   -28,   -63 }, // flower_chomper_0005
    { 13, 1073, 1856,   62,  102,   -31,   -56 }, // flower_chomper_0006
    { 14, 1985,  325,   61,   86,   -32,   -38 }, // flower_chomper_0007
    { 14, 1232, 1946,   77,   62,   -37,    -8 }, // flower_chomper_0008
    { 15, 1972, 1138,   73,   68,   -34,   -12 }, // flower_chomper_0009
    { 15, 1972, 1138,   73,   68,   -34,   -12 }, // flower_chomper_0009
    { 15, 1793, 1975,   65,   69,   -33,   -16 }, // flower_chomper_0001
    { 15, 1793, 1975,   65,   69,   -33,   -16 }, // flower_chomper_0001
    { 15, 1580, 1975,   76,   71,   -41,   -21 }, // flower_chomper_0002
    {  7, 1177, 1612,   50,  128,   -25,   -84 }, // flower_chomper_0003
    { 11, 1991,  204,   49,  108,   -26,   -65 }, // flower_chomper_0004
    { 13, 1701, 1123,   55,  106,   -28,   -63 }, // flower_chomper_0005
    { 13, 1073, 1856,   62,  102,   -31,   -56 }, // flower_chomper_0006
    { 14, 1985,  325,   61,   86,   -32,   -38 }, // flower_chomper_0007
    { 14, 1232, 1946,   77,   62,   -37,    -8 }, // flower_chomper_0008
    { 15, 1972, 1138,   73,   68,   -34,   -12 }, // flower_chomper_0009
    { 15, 1972, 1138,   73,   68,   -34,   -12 }, // flower_chomper_0009
    { 14, 1067, 1955,   77,   89,   -42,   -22 }, // flower_chomper_death_0001
    { 14, 1067, 1955,   77,   89,   -42,   -22 }, // flower_chomper_death_0001
    { 13, 1073, 1960,   70,   86,   -39,   -24 }, // flower_chomper_death_0002
    { 16, 1411,  291,  123,  121,   -70,   -58 }, // flower_chomper_death_0003
    { 13, 1162, 1844,  224,  201,  -109,  -104 }, // flower_chomper_death_0004
    { 13, 1769, 1841,  221,  204,  -105,  -105 }, // flower_chomper_death_0005
    { 13, 1584, 1844,  176,  200,   -91,  -103 }, // flower_chomper_death_0006
    { 13, 1388, 1844,  194,  201,   -90,  -109 }, // flower_chomper_death_0007
    { 14, 1419, 1798,  219,  230,  -107,  -129 }, // flower_chomper_death_0008
    {  7, 1395, 1799,  230,  240,  -107,  -131 }, // flower_chomper_death_0009
    { 15,  261, 1780,  247,  262,  -119,  -144 }, // flower_chomper_death_0010
    { 15,    2, 1780,  257,  265,  -123,  -143 }, // flower_chomper_death_0011
    { 13, 1769, 1562,  276,  277,  -127,  -148 }, // flower_chomper_death_0012
    {  9, 1111, 1760,  282,  286,  -130,  -152 }, // flower_chomper_death_0013
    {  9, 1675, 1758,  285,  284,  -130,  -147 }, // flower_chomper_death_0014
    { 16, 1403,  508,  134,  133,   -64,   -72 }, // mini_flower_death_0003
    { 15, 1334, 1708,  244,  276,  -123,  -142 }, // mini_flower_death_0004
    { 14, 1700,    2,  296,  321,  -139,  -178 }, // mini_flower_death_0005
    { 13, 1701,  610,  341,  370,  -171,  -195 }, // mini_flower_death_0006
    { 16,  819, 1543,  377,  397,  -188,  -205 }, // mini_flower_death_0007
    { 10, 1637, 1450,  406,  418,  -202,  -213 }, // mini_flower_death_0008
    { 16,  511, 1106,  420,  435,  -215,  -219 }, // mini_flower_death_0009
    { 14,  453, 1826,  190,  201,   -92,   -96 }, // mini_flower_death_0010
    { 14,  645, 1824,  172,  197,   -88,   -93 }, // mini_flower_death_0011
    { 13,  748, 1856,  156,  188,   -82,   -83 }, // mini_flower_death_0012
    { 10, 1836, 1870,  192,  164,   -82,   -70 }, // mini_flower_death_0013
    { 16,  822,  925,  152,  137,   -80,   -66 }, // mini_flower_death_0014
    { 16, 1181,  925,  134,  138,   -76,   -76 }, // mini_flower_death_0015
    { 16, 1181, 1065,  125,  115,   -70,   -56 }, // mini_flower_death_0016
    {  7, 2007,  546,   38,   30,   -16,    -1 }, // flower_mini_intro_0001
    { 11, 1409, 2003,   60,   38,   -26,   -12 }, // flower_mini_intro_0002
    { 11, 1622, 1990,   82,   51,   -36,   -25 }, // flower_mini_intro_0003
    { 12,  870, 1960,  101,   63,   -48,   -37 }, // flower_mini_intro_0004
    { 12,  446, 1971,  106,   66,   -51,   -42 }, // flower_mini_intro_0005
    { 12,  229, 1971,  107,   70,   -51,   -39 }, // flower_mini_fly_0001
    { 10,    2, 1953,  118,   67,   -57,   -43 }, // flower_mini_fly_0002
    {  9,  694, 1937,  122,  108,   -58,   -82 }, // flower_mini_fly_0003
    { 10,  359, 1953,  115,   68,   -57,   -44 }, // flower_mini_fly_0004
    { 10,  241, 1953,  116,   64,   -57,   -41 }, // flower_mini_fly_0005
    { 12,    2, 1971,  112,   70,   -56,   -44 }, // flower_mini_fly_0006
    { 12,  554, 1960,  105,   81,   -51,   -48 }, // flower_mini_fly_0007
    { 12, 1247, 1953,  100,   80,   -48,   -47 }, // flower_mini_fly_0008
    { 12,  338, 1971,  106,   71,   -50,   -39 }, // blue_flower_mini_fly_0001
    { 10,  122, 1953,  117,   68,   -56,   -43 }, // blue_flower_mini_fly_0002
    {  9,  818, 1937,  121,  109,   -57,   -82 }, // blue_flower_mini_fly_0003
    { 10,  593, 1953,  113,   69,   -56,   -44 }, // blue_flower_mini_fly_0004
    { 10,  476, 1953,  115,   65,   -56,   -41 }, // blue_flower_mini_fly_0005
    { 12,  116, 1971,  111,   71,   -55,   -44 }, // blue_flower_mini_fly_0006
    { 12,  661, 1960,  103,   82,   -50,   -48 }, // blue_flower_mini_fly_0007
    { 12, 1349, 1953,   99,   81,   -47,   -47 }, // blue_flower_mini_fly_0008
    { 12, 1032, 1953,  106,   90,   -51,   -53 }, // flower_mini_shoot_0001
    {  9,  435, 1937,  128,   99,   -61,   -64 }, // flower_mini_shoot_0002
    { 15,  832, 1933,  148,  110,   -73,   -68 }, // flower_mini_shoot_0003
    {  8,  779, 1912,  170,  127,   -83,   -77 }, // flower_mini_shoot_0004
    { 12, 1619, 1912,  165,  125,   -79,   -74 }, // flower_mini_shoot_0005
    {  8,  951, 1912,  167,  128,   -78,   -75 }, // flower_mini_shoot_0006
    { 15, 1807, 1832,  162,  129,   -77,   -77 }, // flower_mini_shoot_0007
    { 14, 1760, 1821,  163,  128,   -78,   -75 }, // flower_mini_shoot_0008
    { 15,  673, 1777,  160,  130,   -76,   -74 }, // flower_mini_shoot_0009
    { 12, 1452, 1912,  165,  131,   -82,   -69 }, // flower_mini_shoot_0010
    { 11,  748,  673,  166,  151,   -83,   -93 }, // flower_mini_shoot_0011
    { 16,  939,  373,  156,  154,   -74,   -88 }, // flower_mini_shoot_0012
    { 16, 1301,    2,  152,  134,   -70,   -79 }, // flower_mini_shoot_0013
    { 16, 1071, 1185,  139,  135,   -68,   -79 }, // flower_mini_shoot_0014
    { 16, 1097,  373,  156,  133,   -75,   -76 }, // flower_mini_shoot_0015
    { 14,  979, 1817,  164,  136,   -76,   -76 }, // flower_mini_shoot_0016
    { 16,  512,  925,  153,  134,   -74,   -71 }, // flower_mini_shoot_0017
    { 12, 1452, 1912,  165,  131,   -82,   -69 }, // flower_mini_shoot_0010
    { 11,  748,  673,  166,  151,   -83,   -93 }, // flower_mini_shoot_0011
    { 16,  939,  373,  156,  154,   -74,   -88 }, // flower_mini_shoot_0012
    { 16, 1301,    2,  152,  134,   -70,   -79 }, // flower_mini_shoot_0013
    { 16, 1071, 1185,  139,  135,   -68,   -79 }, // flower_mini_shoot_0014
    { 16, 1097,  373,  156,  133,   -75,   -76 }, // flower_mini_shoot_0015
    { 14,  979, 1817,  164,  136,   -76,   -76 }, // flower_mini_shoot_0016
    { 16,  512,  925,  153,  134,   -74,   -71 }, // flower_mini_shoot_0017
    { 14, 1760, 1821,  163,  128,   -78,   -75 }, // flower_mini_shoot_0008
    { 15, 1807, 1832,  162,  129,   -77,   -77 }, // flower_mini_shoot_0007
    {  8,  951, 1912,  167,  128,   -78,   -75 }, // flower_mini_shoot_0006
    {  8,  779, 1912,  170,  127,   -83,   -77 }, // flower_mini_shoot_0004
    { 15,  832, 1933,  148,  110,   -73,   -68 }, // flower_mini_shoot_0003
    {  9,  435, 1937,  128,   99,   -61,   -64 }, // flower_mini_shoot_0002
    { 12, 1032, 1953,  106,   90,   -51,   -53 }, // flower_mini_shoot_0001
    { 12, 1140, 1953,  105,   91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    {  9,  565, 1937,  127,  100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 16,  976,  925,  147,  111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    {  8, 1524,  578,  169,  128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 12, 1786, 1912,  165,  125,   -79,   -74 }, // blue_flower_mini_shoot_0005
    { 10,  731, 1896,  166,  128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 15, 1807, 1702,  163,  128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 14, 1145, 1817,  164,  127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 15,  510, 1777,  161,  128,   -76,   -73 }, // blue_flower_mini_shoot_0009
    {  8, 1864,  578,  166,  130,   -82,   -69 }, // blue_flower_mini_shoot_0010
    {  8, 1695,  578,  167,  150,   -83,   -93 }, // blue_flower_mini_shoot_0011
    { 15,  835, 1777,  158,  154,   -74,   -88 }, // blue_flower_mini_shoot_0012
    { 16,  667,  925,  153,  133,   -70,   -79 }, // blue_flower_mini_shoot_0013
    { 16, 1069, 1360,  140,  133,   -68,   -78 }, // blue_flower_mini_shoot_0014
    { 15,  673, 1909,  157,  132,   -75,   -76 }, // blue_flower_mini_shoot_0015
    { 13,  906, 1856,  165,  135,   -76,   -76 }, // blue_flower_mini_shoot_0016
    { 16, 1255,  373,  154,  133,   -74,   -71 }, // blue_flower_mini_shoot_0017
    {  8, 1864,  578,  166,  130,   -82,   -69 }, // blue_flower_mini_shoot_0010
    {  8, 1695,  578,  167,  150,   -83,   -93 }, // blue_flower_mini_shoot_0011
    { 15,  835, 1777,  158,  154,   -74,   -88 }, // blue_flower_mini_shoot_0012
    { 16,  667,  925,  153,  133,   -70,   -79 }, // blue_flower_mini_shoot_0013
    { 16, 1069, 1360,  140,  133,   -68,   -78 }, // blue_flower_mini_shoot_0014
    { 15,  673, 1909,  157,  132,   -75,   -76 }, // blue_flower_mini_shoot_0015
    { 13,  906, 1856,  165,  135,   -76,   -76 }, // blue_flower_mini_shoot_0016
    { 16, 1255,  373,  154,  133,   -74,   -71 }, // blue_flower_mini_shoot_0017
    { 14, 1145, 1817,  164,  127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 15, 1807, 1702,  163,  128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 10,  731, 1896,  166,  128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    {  8, 1524,  578,  169,  128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 16,  976,  925,  147,  111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    {  9,  565, 1937,  127,  100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 12, 1140, 1953,  105,   91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    { 16,  976,  925,  147,  111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    { 10,  731, 1896,  166,  128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 14, 1145, 1817,  164,  127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 13,    2, 1866,  187,  154,   -89,   -94 }, // blue_flower_mini_oh_0001
    { 13,  548, 1856,  198,  187,   -95,  -128 }, // blue_flower_mini_oh_0002
    { 14,   95, 1826,  185,  206,   -88,  -147 }, // blue_flower_mini_oh_0003
    { 14,   95, 1826,  185,  206,   -88,  -147 }, // blue_flower_mini_oh_0003
    { 14,  282, 1826,  169,  203,   -80,  -145 }, // blue_flower_mini_oh_0004
    { 14, 1889, 1455,  155,  198,   -75,  -144 }, // blue_flower_mini_oh_0005
    { 14, 1889, 1455,  155,  198,   -75,  -144 }, // blue_flower_mini_oh_0005
    { 14,  282, 1826,  169,  203,   -80,  -145 }, // blue_flower_mini_oh_0004
    { 13,  548, 1856,  198,  187,   -95,  -128 }, // blue_flower_mini_oh_0002
    { 13,    2, 1866,  187,  154,   -89,   -94 }, // blue_flower_mini_oh_0001
    { 14, 1145, 1817,  164,  127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 15, 1807, 1702,  163,  128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 10,  731, 1896,  166,  128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    {  8, 1524,  578,  169,  128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 16,  976,  925,  147,  111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    {  9,  565, 1937,  127,  100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 12, 1140, 1953,  105,   91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    {  8, 1164,  578,  186,  141,   -91,   -66 }, // mini_flower_death_0001
    {  8, 1164,  578,  186,  141,   -91,   -66 }, // mini_flower_death_0001
    { 10, 1637, 1870,  197,  175,   -98,   -89 }, // mini_flower_death_0002
    {  7, 2007,  182,   35,   53,   -18,   -31 }, // flower_mini_pink_bullet_0001
    {  7, 2007,    2,   35,   64,   -18,   -42 }, // flower_mini_pink_bullet_0002
    {  7, 2007,  127,   36,   53,   -18,   -33 }, // flower_mini_pink_bullet_0003
    {  7, 2007,   68,   35,   57,   -17,   -37 }, // flower_mini_pink_bullet_0004
    { 15, 1658, 1975,   67,   71,   -35,   -35 }, // flower_mini_pink_bullet_death_0001
    { 14,  979, 1955,   86,   89,   -42,   -45 }, // flower_mini_pink_bullet_death_0002
    { 16,  819, 1942,   96,  101,   -47,   -51 }, // flower_mini_pink_bullet_death_0003
    { 16, 1449,  138,  110,  107,   -53,   -55 }, // flower_mini_pink_bullet_death_0004
    { 14, 1311, 1925,  106,  103,   -53,   -50 }, // flower_mini_pink_bullet_death_0005
    { 17, 1983,  752,   59,   60,   -29,   -31 }, // flower_puffball_0001
    { 17, 1983,  875,   56,   58,   -28,   -31 }, // flower_puffball_0002
    { 17, 1915,  948,   54,   57,   -26,   -29 }, // flower_puffball_0003
    { 17,  845,  570,   52,   55,   -26,   -28 }, // flower_puffball_0004
    { 17,  845,  627,   50,   53,   -25,   -27 }, // flower_puffball_0005
    { 17,  845,  570,   52,   55,   -26,   -28 }, // flower_puffball_0004
    { 17, 1915,  948,   54,   57,   -26,   -29 }, // flower_puffball_0003
    { 17, 1983,  875,   56,   58,   -28,   -31 }, // flower_puffball_0002
    { 17, 1983,  814,   60,   59,   -31,   -30 }, // pink_flower_puffball_0001
    { 17, 1983,  935,   57,   57,   -30,   -30 }, // pink_flower_puffball_0002
    { 17, 1663,  798,   55,   56,   -28,   -28 }, // pink_flower_puffball_0003
    { 17, 1720,  798,   53,   54,   -28,   -27 }, // pink_flower_puffball_0004
    { 17, 1971,  994,   51,   52,   -27,   -26 }, // pink_flower_puffball_0005
    { 17, 1720,  798,   53,   54,   -28,   -27 }, // pink_flower_puffball_0004
    { 17, 1663,  798,   55,   56,   -28,   -28 }, // pink_flower_puffball_0003
    { 17, 1983,  935,   57,   57,   -30,   -30 }, // pink_flower_puffball_0002
    {  8, 1904, 2005,   76,   41,   -36,    -4 }, // flower_vine_groundburst_0004
    {  9,  164, 1998,   97,   45,   -45,   -18 }, // flower_vine_groundburst_0005
    {  9,  941, 1996,  118,   49,   -57,   -33 }, // flower_vine_groundburst_0006
    {  8,  219, 2008,  133,   35,   -61,   -22 }, // flower_vine_groundburst_0007
    {  8,  604, 2007,   81,   32,   -39,    21 }, // flower_vine_groundburst_0001
    { 11, 1071, 2003,   82,   42,   -40,    11 }, // flower_vine_groundburst_0002
    { 11, 1706, 1990,   82,   50,   -40,     3 }, // flower_vine_groundburst_0003
    { 11, 1071, 2003,   82,   42,   -40,    11 }, // flower_vine_groundburst_0002
    {  8,  604, 2007,   81,   32,   -39,    21 }, // flower_vine_groundburst_0001
    { 11, 1706, 1990,   82,   50,   -40,     3 }, // flower_vine_groundburst_0003
    { 15, 1976,  835,   47,   62,   -28,   -30 }, // a_pod_one_0001
    { 15, 1976,  835,   47,   62,   -28,   -30 }, // a_pod_one_0001
    {  9, 1062, 1937,   47,   63,   -28,   -31 }, // a_pod_one_0002
    { 14, 1998,  132,   47,   63,   -27,   -31 }, // a_pod_one_0003
    { 13, 1992, 1975,   48,   63,   -27,   -31 }, // a_pod_one_0004
    { 15, 1976,  899,   47,   62,   -25,   -31 }, // a_pod_one_0005
    { 15, 1978,  405,   48,   62,   -25,   -31 }, // a_pod_one_0006
    { 15, 1978,  469,   48,   62,   -23,   -31 }, // a_pod_one_0007
    { 14, 1998,  262,   47,   61,   -22,   -32 }, // a_pod_one_0008
    { 15, 1451, 1986,   47,   60,   -22,   -31 }, // a_pod_one_0009
    { 15, 1972, 1653,   46,   60,   -20,   -31 }, // a_pod_one_0010
    { 16,  649, 1543,   47,   59,   -20,   -31 }, // a_pod_one_0011
    { 16,  649, 1543,   47,   59,   -20,   -31 }, // a_pod_one_0011
    { 15, 1972, 1653,   46,   60,   -20,   -31 }, // a_pod_one_0010
    { 15, 1451, 1986,   47,   60,   -22,   -31 }, // a_pod_one_0009
    { 14, 1998,  262,   47,   61,   -22,   -32 }, // a_pod_one_0008
    { 15, 1978,  469,   48,   62,   -23,   -31 }, // a_pod_one_0007
    { 15, 1978,  405,   48,   62,   -25,   -31 }, // a_pod_one_0006
    { 15, 1976,  899,   47,   62,   -25,   -31 }, // a_pod_one_0005
    { 13, 1992, 1975,   48,   63,   -27,   -31 }, // a_pod_one_0004
    { 14, 1998,  132,   47,   63,   -27,   -31 }, // a_pod_one_0003
    {  9, 1062, 1937,   47,   63,   -28,   -31 }, // a_pod_one_0002
    { 16, 1982,   62,   45,   57,   -18,   -31 }, // a_pod_two_0001
    { 16, 1982,   62,   45,   57,   -18,   -31 }, // a_pod_two_0001
    { 16, 1923,  119,   45,   57,   -17,   -31 }, // a_pod_two_0002
    { 16, 1500,    2,   45,   58,   -19,   -31 }, // a_pod_two_0003
    { 16, 1500,   62,   45,   58,   -19,   -31 }, // a_pod_two_0004
    { 15, 1972, 1715,   46,   60,   -20,   -32 }, // a_pod_two_0005
    { 16,  511, 1543,   44,   60,   -19,   -30 }, // a_pod_two_0006
    { 16, 1301,  291,   45,   59,   -21,   -30 }, // a_pod_two_0007
    { 16, 1458,  414,   44,   59,   -21,   -30 }, // a_pod_two_0008
    { 16, 1504,  414,   44,   59,   -22,   -29 }, // a_pod_two_0009
    { 16, 1594,   62,   44,   58,   -23,   -29 }, // a_pod_two_0010
    { 16, 1547,    2,   45,   58,   -24,   -28 }, // a_pod_two_0011
    { 16, 1547,    2,   45,   58,   -24,   -28 }, // a_pod_two_0011
    { 16, 1594,   62,   44,   58,   -23,   -29 }, // a_pod_two_0010
    { 16, 1504,  414,   44,   59,   -22,   -29 }, // a_pod_two_0009
    { 16, 1458,  414,   44,   59,   -21,   -30 }, // a_pod_two_0008
    { 16, 1301,  291,   45,   59,   -21,   -30 }, // a_pod_two_0007
    { 16,  511, 1543,   44,   60,   -19,   -30 }, // a_pod_two_0006
    { 15, 1972, 1715,   46,   60,   -20,   -32 }, // a_pod_two_0005
    { 16, 1500,   62,   45,   58,   -19,   -31 }, // a_pod_two_0004
    { 16, 1500,    2,   45,   58,   -19,   -31 }, // a_pod_two_0003
    { 16, 1923,  119,   45,   57,   -17,   -31 }, // a_pod_two_0002
    { 16, 1608,  122,   44,   57,   -17,   -29 }, // a_pod_three_0001
    { 16, 1608,  122,   44,   57,   -17,   -29 }, // a_pod_three_0001
    { 16, 1743,  236,   44,   56,   -17,   -29 }, // a_pod_three_0002
    { 16, 1733,    2,   43,   58,   -17,   -29 }, // a_pod_three_0003
    { 16, 1196, 1942,   43,   59,   -17,   -30 }, // a_pod_three_0004
    { 16, 1778,    2,   43,   58,   -19,   -29 }, // a_pod_three_0005
    { 16, 1823,    2,   43,   58,   -19,   -29 }, // a_pod_three_0006
    { 16, 1868,    2,   43,   58,   -20,   -29 }, // a_pod_three_0007
    { 12, 2004,  613,   42,   58,   -21,   -29 }, // a_pod_three_0008
    { 16, 1746,  122,   43,   57,   -22,   -28 }, // a_pod_three_0009
    { 16, 1791,  122,   43,   57,   -24,   -28 }, // a_pod_three_0010
    { 16, 1836,  180,   43,   57,   -23,   -28 }, // a_pod_three_0011
    { 16, 1836,  180,   43,   57,   -23,   -28 }, // a_pod_three_0011
    { 16, 1791,  122,   43,   57,   -24,   -28 }, // a_pod_three_0010
    { 16, 1746,  122,   43,   57,   -22,   -28 }, // a_pod_three_0009
    { 12, 2004,  613,   42,   58,   -21,   -29 }, // a_pod_three_0008
    { 16, 1868,    2,   43,   58,   -20,   -29 }, // a_pod_three_0007
    { 16, 1823,    2,   43,   58,   -19,   -29 }, // a_pod_three_0006
    { 16, 1778,    2,   43,   58,   -19,   -29 }, // a_pod_three_0005
    { 16, 1196, 1942,   43,   59,   -17,   -30 }, // a_pod_three_0004
    { 16, 1733,    2,   43,   58,   -17,   -29 }, // a_pod_three_0003
    { 16, 1743,  236,   44,   56,   -17,   -29 }, // a_pod_three_0002
    { 15, 1976,  963,   47,   62,   -28,   -30 }, // b_pod_one_0001
    { 15, 1976,  963,   47,   62,   -28,   -30 }, // b_pod_one_0001
    { 14, 1998,  197,   47,   63,   -28,   -31 }, // b_pod_one_0002
    { 14, 1985,  480,   47,   63,   -27,   -31 }, // b_pod_one_0003
    { 14, 1998,    2,   48,   63,   -27,   -31 }, // b_pod_one_0004
    { 15, 1976, 1027,   47,   62,   -25,   -31 }, // b_pod_one_0005
    { 15, 1860, 1963,   48,   62,   -25,   -31 }, // b_pod_one_0006
    { 15, 1910, 1963,   48,   62,   -23,   -31 }, // b_pod_one_0007
    { 15, 1972, 1465,   47,   61,   -22,   -32 }, // b_pod_one_0008
    { 15, 1500, 1986,   47,   60,   -22,   -31 }, // b_pod_one_0009
    { 15, 1972, 1777,   46,   60,   -20,   -31 }, // b_pod_one_0010
    { 16,  698, 1543,   47,   59,   -20,   -31 }, // b_pod_one_0011
    { 16,  698, 1543,   47,   59,   -20,   -31 }, // b_pod_one_0011
    { 15, 1972, 1777,   46,   60,   -20,   -31 }, // b_pod_one_0010
    { 15, 1500, 1986,   47,   60,   -22,   -31 }, // b_pod_one_0009
    { 15, 1972, 1465,   47,   61,   -22,   -32 }, // b_pod_one_0008
    { 15, 1910, 1963,   48,   62,   -23,   -31 }, // b_pod_one_0007
    { 15, 1860, 1963,   48,   62,   -25,   -31 }, // b_pod_one_0006
    { 15, 1976, 1027,   47,   62,   -25,   -31 }, // b_pod_one_0005
    { 14, 1998,    2,   48,   63,   -27,   -31 }, // b_pod_one_0004
    { 14, 1985,  480,   47,   63,   -27,   -31 }, // b_pod_one_0003
    { 14, 1998,  197,   47,   63,   -28,   -31 }, // b_pod_one_0002
    { 16, 1865,  121,   45,   57,   -18,   -31 }, // b_pod_two_0001
    { 16, 1865,  121,   45,   57,   -18,   -31 }, // b_pod_two_0001
    { 16, 1970,  121,   45,   57,   -17,   -31 }, // b_pod_two_0002
    { 16, 1547,   62,   45,   58,   -19,   -31 }, // b_pod_two_0003
    { 16, 1536,  247,   45,   58,   -19,   -31 }, // b_pod_two_0004
    { 15, 1971, 1839,   46,   60,   -20,   -32 }, // b_pod_two_0005
    { 16,  557, 1543,   44,   60,   -19,   -30 }, // b_pod_two_0006
    { 16, 1348,  291,   45,   59,   -21,   -30 }, // b_pod_two_0007
    { 16, 1012, 1942,   44,   59,   -21,   -30 }, // b_pod_two_0008
    { 16, 1058, 1942,   44,   59,   -22,   -29 }, // b_pod_two_0009
    { 16, 1641,    2,   44,   58,   -23,   -29 }, // b_pod_two_0010
    { 16, 1536,  307,   45,   58,   -24,   -28 }, // b_pod_two_0011
    { 16, 1536,  307,   45,   58,   -24,   -28 }, // b_pod_two_0011
    { 16, 1641,    2,   44,   58,   -23,   -29 }, // b_pod_two_0010
    { 16, 1058, 1942,   44,   59,   -22,   -29 }, // b_pod_two_0009
    { 16, 1012, 1942,   44,   59,   -21,   -30 }, // b_pod_two_0008
    { 16, 1348,  291,   45,   59,   -21,   -30 }, // b_pod_two_0007
    { 16,  557, 1543,   44,   60,   -19,   -30 }, // b_pod_two_0006
    { 15, 1971, 1839,   46,   60,   -20,   -32 }, // b_pod_two_0005
    { 16, 1536,  247,   45,   58,   -19,   -31 }, // b_pod_two_0004
    { 16, 1547,   62,   45,   58,   -19,   -31 }, // b_pod_two_0003
    { 16, 1970,  121,   45,   57,   -17,   -31 }, // b_pod_two_0002
    { 16, 1654,  122,   44,   57,   -17,   -29 }, // b_pod_three_0001
    { 16, 1654,  122,   44,   57,   -17,   -29 }, // b_pod_three_0001
    { 16, 1789,  236,   44,   56,   -17,   -29 }, // b_pod_three_0002
    { 16, 1913,    2,   43,   58,   -17,   -29 }, // b_pod_three_0003
    { 16, 1455,    2,   43,   59,   -17,   -30 }, // b_pod_three_0004
    { 16, 1958,    2,   43,   58,   -19,   -29 }, // b_pod_three_0005
    { 16, 2003,    2,   43,   58,   -19,   -29 }, // b_pod_three_0006
    { 16, 1640,   62,   43,   58,   -20,   -29 }, // b_pod_three_0007
    { 12, 2004,  673,   42,   58,   -21,   -29 }, // b_pod_three_0008
    { 16, 1881,  237,   43,   57,   -22,   -28 }, // b_pod_three_0009
    { 16, 1926,  239,   43,   57,   -24,   -28 }, // b_pod_three_0010
    { 16, 1971,  239,   43,   57,   -23,   -28 }, // b_pod_three_0011
    { 16, 1971,  239,   43,   57,   -23,   -28 }, // b_pod_three_0011
    { 16, 1926,  239,   43,   57,   -24,   -28 }, // b_pod_three_0010
    { 16, 1881,  237,   43,   57,   -22,   -28 }, // b_pod_three_0009
    { 12, 2004,  673,   42,   58,   -21,   -29 }, // b_pod_three_0008
    { 16, 1640,   62,   43,   58,   -20,   -29 }, // b_pod_three_0007
    { 16, 2003,    2,   43,   58,   -19,   -29 }, // b_pod_three_0006
    { 16, 1958,    2,   43,   58,   -19,   -29 }, // b_pod_three_0005
    { 16, 1455,    2,   43,   59,   -17,   -30 }, // b_pod_three_0004
    { 16, 1913,    2,   43,   58,   -17,   -29 }, // b_pod_three_0003
    { 16, 1789,  236,   44,   56,   -17,   -29 }, // b_pod_three_0002
    { 15, 1972, 1274,   47,   62,   -28,   -30 }, // c_pod_one_0001
    { 15, 1972, 1274,   47,   62,   -28,   -30 }, // c_pod_one_0001
    { 15,  995, 1777,   47,   63,   -28,   -31 }, // c_pod_one_0002
    { 15,  995, 1842,   47,   63,   -27,   -31 }, // c_pod_one_0003
    { 14, 1998,   67,   48,   63,   -27,   -31 }, // c_pod_one_0004
    { 15, 1972, 1338,   47,   62,   -25,   -31 }, // c_pod_one_0005
    { 15, 1960, 1963,   48,   62,   -25,   -31 }, // c_pod_one_0006
    { 15, 1976,  771,   48,   62,   -23,   -31 }, // c_pod_one_0007
    { 15, 1972, 1528,   47,   61,   -22,   -32 }, // c_pod_one_0008
    { 15, 1972, 1591,   47,   60,   -22,   -31 }, // c_pod_one_0009
    { 15, 1971, 1901,   46,   60,   -20,   -31 }, // c_pod_one_0010
    { 16,  747, 1543,   47,   59,   -20,   -31 }, // c_pod_one_0011
    { 16,  747, 1543,   47,   59,   -20,   -31 }, // c_pod_one_0011
    { 15, 1971, 1901,   46,   60,   -20,   -31 }, // c_pod_one_0010
    { 15, 1972, 1591,   47,   60,   -22,   -31 }, // c_pod_one_0009
    { 15, 1972, 1528,   47,   61,   -22,   -32 }, // c_pod_one_0008
    { 15, 1976,  771,   48,   62,   -23,   -31 }, // c_pod_one_0007
    { 15, 1960, 1963,   48,   62,   -25,   -31 }, // c_pod_one_0006
    { 15, 1972, 1338,   47,   62,   -25,   -31 }, // c_pod_one_0005
    { 14, 1998,   67,   48,   63,   -27,   -31 }, // c_pod_one_0004
    { 15,  995, 1842,   47,   63,   -27,   -31 }, // c_pod_one_0003
    { 15,  995, 1777,   47,   63,   -28,   -31 }, // c_pod_one_0002
    { 16, 1912,  178,   45,   57,   -18,   -31 }, // c_pod_two_0001
    { 16, 1912,  178,   45,   57,   -18,   -31 }, // c_pod_two_0001
    { 16, 1959,  180,   45,   57,   -17,   -31 }, // c_pod_two_0002
    { 16, 1561,  122,   45,   58,   -19,   -31 }, // c_pod_two_0003
    { 16, 1561,  182,   45,   58,   -19,   -31 }, // c_pod_two_0004
    { 16, 1125,  925,   46,   60,   -20,   -32 }, // c_pod_two_0005
    { 16,  603, 1543,   44,   60,   -19,   -30 }, // c_pod_two_0006
    { 16, 1411,  414,   45,   59,   -21,   -30 }, // c_pod_two_0007
    { 16, 1104, 1942,   44,   59,   -21,   -30 }, // c_pod_two_0008
    { 16, 1150, 1942,   44,   59,   -22,   -29 }, // c_pod_two_0009
    { 16, 1687,    2,   44,   58,   -23,   -29 }, // c_pod_two_0010
    { 16, 1594,    2,   45,   58,   -24,   -28 }, // c_pod_two_0011
    { 16, 1594,    2,   45,   58,   -24,   -28 }, // c_pod_two_0011
    { 16, 1687,    2,   44,   58,   -23,   -29 }, // c_pod_two_0010
    { 16, 1150, 1942,   44,   59,   -22,   -29 }, // c_pod_two_0009
    { 16, 1104, 1942,   44,   59,   -21,   -30 }, // c_pod_two_0008
    { 16, 1411,  414,   45,   59,   -21,   -30 }, // c_pod_two_0007
    { 16,  603, 1543,   44,   60,   -19,   -30 }, // c_pod_two_0006
    { 16, 1125,  925,   46,   60,   -20,   -32 }, // c_pod_two_0005
    { 16, 1561,  182,   45,   58,   -19,   -31 }, // c_pod_two_0004
    { 16, 1561,  122,   45,   58,   -19,   -31 }, // c_pod_two_0003
    { 16, 1959,  180,   45,   57,   -17,   -31 }, // c_pod_two_0002
    { 16, 1700,  122,   44,   57,   -17,   -29 }, // c_pod_three_0001
    { 16, 1700,  122,   44,   57,   -17,   -29 }, // c_pod_three_0001
    { 16, 1835,  239,   44,   56,   -17,   -29 }, // c_pod_three_0002
    { 16, 1685,   62,   43,   58,   -17,   -29 }, // c_pod_three_0003
    { 16, 1455,   63,   43,   59,   -17,   -30 }, // c_pod_three_0004
    { 16, 1730,   62,   43,   58,   -19,   -29 }, // c_pod_three_0005
    { 16, 1775,   62,   43,   58,   -19,   -29 }, // c_pod_three_0006
    { 16, 1820,   62,   43,   58,   -20,   -29 }, // c_pod_three_0007
    { 12, 2004,  733,   42,   58,   -21,   -29 }, // c_pod_three_0008
    { 16, 1608,  181,   43,   57,   -22,   -28 }, // c_pod_three_0009
    { 16, 1653,  181,   43,   57,   -24,   -28 }, // c_pod_three_0010
    { 16, 1698,  181,   43,   57,   -23,   -28 }, // c_pod_three_0011
    { 16, 1698,  181,   43,   57,   -23,   -28 }, // c_pod_three_0011
    { 16, 1653,  181,   43,   57,   -24,   -28 }, // c_pod_three_0010
    { 16, 1608,  181,   43,   57,   -22,   -28 }, // c_pod_three_0009
    { 12, 2004,  733,   42,   58,   -21,   -29 }, // c_pod_three_0008
    { 16, 1820,   62,   43,   58,   -20,   -29 }, // c_pod_three_0007
    { 16, 1775,   62,   43,   58,   -19,   -29 }, // c_pod_three_0006
    { 16, 1730,   62,   43,   58,   -19,   -29 }, // c_pod_three_0005
    { 16, 1455,   63,   43,   59,   -17,   -30 }, // c_pod_three_0004
    { 16, 1685,   62,   43,   58,   -17,   -29 }, // c_pod_three_0003
    { 16, 1835,  239,   44,   56,   -17,   -29 }, // c_pod_three_0002
    { 13, 1992, 1908,   52,   65,   -28,   -35 }, // b_pod_planting_0001
    { 15, 1972, 1402,   56,   61,   -30,   -28 }, // b_pod_planting_0002
    { 16, 1865,   62,   56,   57,   -29,   -23 }, // b_pod_planting_0003
    {  7, 1177, 1742,   51,   54,   -27,   -19 }, // b_pod_planting_0004
    { 16, 1717,  294,   53,   50,   -25,   -17 }, // b_pod_planting_0005
    { 13,  974, 1993,   59,   42,   -27,   -11 }, // b_pod_planting_0006
    { 11, 1155, 2003,   63,   36,   -30,    -5 }, // b_pod_planting_0007
    {  8,  354, 2008,   66,   29,   -32,     2 }, // b_pod_planting_0008
    {  7, 1895, 1799,   16,   14,   -10,    16 }, // b_pod_planting_0009
    {  7, 1895, 1828,   15,   12,   -10,    19 }, // b_pod_planting_0010
    { 13, 1992, 1841,   54,   65,   -29,   -35 }, // a_pod_planting_0001
    { 15, 1393, 1986,   56,   60,   -30,   -28 }, // a_pod_planting_0002
    { 14,  879, 1990,   57,   56,   -29,   -23 }, // a_pod_planting_0003
    { 16, 1663,  240,   52,   53,   -27,   -19 }, // a_pod_planting_0004
    { 16, 1125,  987,   54,   49,   -25,   -17 }, // a_pod_planting_0005
    { 11, 1347, 2003,   60,   41,   -27,   -11 }, // a_pod_planting_0006
    {  8, 1982, 2005,   64,   35,   -30,    -5 }, // a_pod_planting_0007
    {  7,  439, 2018,   66,   28,   -32,     2 }, // a_pod_planting_0008
    {  7, 1232,  818,   17,   13,   -10,    16 }, // a_pod_planting_0009
    {  7, 1895, 1815,   16,   11,   -10,    19 }, // a_pod_planting_0010
    { 14, 1985,  413,   55,   65,   -31,   -36 }, // c_pod_planting_0001
    { 15, 1334, 1986,   57,   60,   -32,   -29 }, // c_pod_planting_0002
    { 14,  819, 1990,   58,   56,   -31,   -24 }, // c_pod_planting_0003
    { 16, 1608,  240,   53,   53,   -29,   -20 }, // c_pod_planting_0004
    { 14, 1985,  545,   55,   49,   -27,   -18 }, // c_pod_planting_0005
    { 11, 1284, 2003,   61,   41,   -29,   -12 }, // c_pod_planting_0006
    {  9, 1962, 2005,   65,   35,   -32,    -6 }, // c_pod_planting_0007
    {  7,  369, 2018,   68,   28,   -34,     1 }, // c_pod_planting_0008
    {  7, 1232,  803,   18,   13,   -12,    15 }, // c_pod_planting_0009
    {  7, 1232,  833,   17,   11,   -12,    18 }, // c_pod_planting_0010
    { 11, 1991,  314,   49,   69,   -24,   -26 }, // flower_vine_a_0002
    { 11, 1803, 1235,   55,   95,   -18,   -53 }, // flower_vine_a_0003
    { 13, 1701,  982,   61,  139,   -18,   -98 }, // flower_vine_a_0004
    { 11,  886, 1826,   61,  157,   -16,  -116 }, // flower_vine_a_0005
    { 10,  959, 1853,   54,  189,   -18,  -144 }, // flower_vine_a_0006
    { 11, 1803,  667,   61,  214,   -27,  -172 }, // flower_vine_a_0007
    {  7, 1323, 1799,   70,  241,   -30,  -198 }, // flower_vine_a_0008
    {  9, 1705,  625,   70,  249,   -29,  -208 }, // flower_vine_a_0009
    { 11, 1952, 1382,   72,  266,   -32,  -222 }, // flower_vine_a_0010
    { 12, 1964, 1254,   69,  262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1770,  394,   71,  271,   -34,  -228 }, // flower_vine_a_0012
    { 11, 1952, 1650,   79,  263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1868, 1677,   77,  263,   -39,  -220 }, // flower_vine_a_0014
    { 12, 1964, 1781,   74,  261,   -34,  -218 }, // flower_vine_a_0015
    { 14, 1889, 1193,   73,  260,   -31,  -219 }, // flower_vine_a_0016
    { 13, 1972,  265,   73,  261,   -33,  -219 }, // flower_vine_a_0017
    { 12, 1964, 1518,   75,  261,   -34,  -218 }, // flower_vine_a_0018
    { 13, 1972,  265,   73,  261,   -33,  -219 }, // flower_vine_a_0017
    { 14, 1889, 1193,   73,  260,   -31,  -219 }, // flower_vine_a_0016
    { 12, 1964, 1781,   74,  261,   -34,  -218 }, // flower_vine_a_0015
    { 11, 1868, 1677,   77,  263,   -39,  -220 }, // flower_vine_a_0014
    { 11, 1952, 1650,   79,  263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1770,  394,   71,  271,   -34,  -228 }, // flower_vine_a_0012
    { 12, 1964, 1254,   69,  262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1952, 1382,   72,  266,   -32,  -222 }, // flower_vine_a_0010
    {  9, 1705,  625,   70,  249,   -29,  -208 }, // flower_vine_a_0009
    {  7, 1323, 1799,   70,  241,   -30,  -198 }, // flower_vine_a_0008
    { 11, 1803,  667,   61,  214,   -27,  -172 }, // flower_vine_a_0007
    { 10,  959, 1853,   54,  189,   -18,  -144 }, // flower_vine_a_0006
    { 11,  886, 1826,   61,  157,   -16,  -116 }, // flower_vine_a_0005
    { 13, 1701,  982,   61,  139,   -18,   -98 }, // flower_vine_a_0004
    { 11, 1803, 1235,   55,   95,   -18,   -53 }, // flower_vine_a_0003
    { 11, 1991,  314,   49,   69,   -24,   -26 }, // flower_vine_a_0002
    { 11, 1220, 2003,   62,   34,   -32,     8 }, // flower_vine_a_0001
    { 12,  973, 1960,   53,   80,   -26,   -40 }, // flower_vine_b_0002
    { 11, 1868, 1942,   53,  104,   -24,   -63 }, // flower_vine_b_0003
    { 11, 1947, 1915,   62,  129,   -25,   -87 }, // flower_vine_b_0004
    { 11, 1803, 1067,   62,  166,   -25,  -125 }, // flower_vine_b_0005
    { 11, 1991,    2,   55,  200,   -26,  -159 }, // flower_vine_b_0006
    {  9, 1777,  625,   61,  249,   -35,  -207 }, // flower_vine_b_0007
    {  7, 1980, 1728,   65,  289,   -31,  -247 }, // flower_vine_b_0008
    {  7, 1913, 1728,   65,  307,   -31,  -266 }, // flower_vine_b_0009
    { 11,  886, 1502,   64,  322,   -27,  -279 }, // flower_vine_b_0010
    {  9, 1967, 1338,   64,  332,   -30,  -290 }, // flower_vine_b_0011
    {  9, 1967, 1000,   76,  336,   -31,  -294 }, // flower_vine_b_0012
    {  9, 1967, 1672,   76,  331,   -31,  -288 }, // flower_vine_b_0013
    { 11, 1955,  394,   73,  329,   -31,  -286 }, // flower_vine_b_0014
    { 11, 1868,  726,   73,  326,   -27,  -283 }, // flower_vine_b_0015
    { 11, 1958, 1055,   82,  325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1868, 1055,   88,  325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1955,  725,   87,  328,   -31,  -285 }, // flower_vine_b_0018
    { 11, 1868, 1055,   88,  325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1958, 1055,   82,  325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1868,  726,   73,  326,   -27,  -283 }, // flower_vine_b_0015
    { 11, 1955,  394,   73,  329,   -31,  -286 }, // flower_vine_b_0014
    {  9, 1967, 1672,   76,  331,   -31,  -288 }, // flower_vine_b_0013
    {  9, 1967, 1000,   76,  336,   -31,  -294 }, // flower_vine_b_0012
    {  9, 1967, 1338,   64,  332,   -30,  -290 }, // flower_vine_b_0011
    { 11,  886, 1502,   64,  322,   -27,  -279 }, // flower_vine_b_0010
    {  7, 1913, 1728,   65,  307,   -31,  -266 }, // flower_vine_b_0009
    {  7, 1980, 1728,   65,  289,   -31,  -247 }, // flower_vine_b_0008
    {  9, 1777,  625,   61,  249,   -35,  -207 }, // flower_vine_b_0007
    { 11, 1991,    2,   55,  200,   -26,  -159 }, // flower_vine_b_0006
    { 11, 1803, 1067,   62,  166,   -25,  -125 }, // flower_vine_b_0005
    { 11, 1947, 1915,   62,  129,   -25,   -87 }, // flower_vine_b_0004
    { 11, 1868, 1942,   53,  104,   -24,   -63 }, // flower_vine_b_0003
    { 12,  973, 1960,   53,   80,   -26,   -40 }, // flower_vine_b_0002
    { 11, 1790, 1990,   67,   50,   -37,    -8 }, // flower_vine_b_0001
    { 10,  899, 1895,   48,  115,   -27,   -76 }, // flower_vine_c_0002
    { 11, 1803,  883,   58,  182,   -39,  -141 }, // flower_vine_c_0003
    {  7, 1839, 1799,   54,  225,   -30,  -183 }, // flower_vine_c_0004
    { 13, 1972,    2,   74,  261,   -36,  -219 }, // flower_vine_c_0005
    { 11,  288, 1755,   74,  263,   -37,  -218 }, // flower_vine_c_0006
    { 11, 1868, 1382,   82,  293,   -35,  -248 }, // flower_vine_c_0007
    { 11, 1868,  394,   85,  330,   -41,  -285 }, // flower_vine_c_0008
    { 10,  959, 1501,   80,  350,   -41,  -307 }, // flower_vine_c_0009
    {  9, 1967,  625,   79,  373,   -45,  -331 }, // flower_vine_c_0010
    { 11, 1770,    2,   94,  390,   -55,  -347 }, // flower_vine_c_0011
    {  8, 1922, 1608,   95,  395,   -59,  -351 }, // flower_vine_c_0012
    {  8, 1707, 1608,  101,  396,   -64,  -354 }, // flower_vine_c_0013
    {  7, 1913, 1330,  107,  396,   -70,  -352 }, // flower_vine_c_0014
    {  8, 1810, 1608,  110,  395,   -71,  -352 }, // flower_vine_c_0015
    { 10,  731, 1501,  108,  393,   -70,  -349 }, // flower_vine_c_0016
    { 10,  841, 1501,  116,  392,   -75,  -350 }, // flower_vine_c_0017
    { 11, 1868,    2,  121,  390,   -75,  -348 }, // flower_vine_c_0018
    {  7, 1913,  917,  119,  411,   -74,  -369 }, // flower_vine_c_0019
    { 11, 1868,    2,  121,  390,   -75,  -348 }, // flower_vine_c_0018
    { 10,  841, 1501,  116,  392,   -75,  -350 }, // flower_vine_c_0017
    { 10,  731, 1501,  108,  393,   -70,  -349 }, // flower_vine_c_0016
    {  8, 1810, 1608,  110,  395,   -71,  -352 }, // flower_vine_c_0015
    {  7, 1913, 1330,  107,  396,   -70,  -352 }, // flower_vine_c_0014
    {  8, 1707, 1608,  101,  396,   -64,  -354 }, // flower_vine_c_0013
    {  8, 1922, 1608,   95,  395,   -59,  -351 }, // flower_vine_c_0012
    { 11, 1770,    2,   94,  390,   -55,  -347 }, // flower_vine_c_0011
    {  9, 1967,  625,   79,  373,   -45,  -331 }, // flower_vine_c_0010
    { 10,  959, 1501,   80,  350,   -41,  -307 }, // flower_vine_c_0009
    { 11, 1868,  394,   85,  330,   -41,  -285 }, // flower_vine_c_0008
    { 11, 1868, 1382,   82,  293,   -35,  -248 }, // flower_vine_c_0007
    { 11,  288, 1755,   74,  263,   -37,  -218 }, // flower_vine_c_0006
    { 13, 1972,    2,   74,  261,   -36,  -219 }, // flower_vine_c_0005
    {  7, 1839, 1799,   54,  225,   -30,  -183 }, // flower_vine_c_0004
    { 11, 1803,  883,   58,  182,   -39,  -141 }, // flower_vine_c_0003
    { 10,  899, 1895,   48,  115,   -27,   -76 }, // flower_vine_c_0002
    { 13,  906, 1993,   66,   45,   -34,    -1 }, // flower_vine_c_0001
    {  8, 1904, 2005,   76,   41,   -36,    -4 }, // flower_vine_groundburst_0004
    {  9,  164, 1998,   97,   45,   -45,   -18 }, // flower_vine_groundburst_0005
    {  9,  941, 1996,  118,   49,   -57,   -33 }, // flower_vine_groundburst_0006
    {  8,  219, 2008,  133,   35,   -61,   -22 }, // flower_vine_groundburst_0007
    {  9, 1111, 1413,   28,   27,    -8,     4 }, // flower_venus_grow_0001
    {  7, 2007,  358,   39,   33,   -14,    -5 }, // flower_venus_grow_0002
    {  9, 1061, 2002,   45,   43,   -18,   -13 }, // flower_venus_grow_0003
    { 11,  348,  826,   49,   45,   -21,   -18 }, // flower_venus_grow_0004
    { 16, 1743,  181,   56,   53,   -27,   -24 }, // flower_venus_grow_0005
    { 16, 1923,   62,   57,   55,   -27,   -25 }, // flower_venus_grow_0006
    { 15, 1978,  341,   60,   62,   -28,   -29 }, // flower_venus_grow_0007
    { 15, 1978,  140,   64,   67,   -28,   -30 }, // flower_venus_a_grow_0008
    { 15, 1978,  341,   60,   62,   -28,   -29 }, // flower_venus_grow_0007
    { 14, 1980, 1984,   62,   62,   -27,   -29 }, // flower_venus_b_grow_0008
    { 15, 1976,  570,   70,   67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 14, 1146, 1946,   84,   70,   -36,   -34 }, // flower_venus_a_chomp_0002
    {  9,  941, 1937,  119,   57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 14, 1825, 1984,   85,   62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 14, 1964, 1348,   78,   66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 15, 1978,   71,   66,   67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 14, 1964, 1279,   80,   67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 11, 1515, 1990,  105,   54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 12,  766, 1960,  102,   63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 15, 1976,  639,   70,   65,   -30,   -30 }, // flower_venus_b_chomp_0005
    { 13, 1972,  528,   73,   71,   -33,   -39 }, // flower_venus_death_0001
    { 14, 1964, 1193,   82,   84,   -33,   -43 }, // flower_venus_death_0002
    { 14, 1964, 1193,   82,   84,   -33,   -43 }, // flower_venus_death_0002
    { 16,  933, 1064,  128,  147,   -56,   -76 }, // flower_venus_death_0003
    {  7, 1627, 1799,  210,  236,   -95,  -127 }, // flower_venus_death_0004
    { 15, 1580, 1702,  225,  271,   -99,  -144 }, // flower_venus_death_0005
    { 13, 1769,  982,  255,  293,  -118,  -156 }, // flower_venus_death_0006
    { 15, 1052, 1708,  280,  302,  -127,  -160 }, // flower_venus_death_0007
    { 14, 1700,  325,  283,  259,  -133,  -123 }, // flower_venus_death_0008
    { 11,    2, 1755,  284,  272,  -138,  -130 }, // flower_venus_death_0009
    {  9, 1395, 1760,  278,  286,  -131,  -141 }, // flower_venus_death_0010
    { 13, 1769, 1277,  248,  283,   -90,  -139 }, // flower_venus_death_0011
    { 15, 1976,  570,   70,   67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 14, 1146, 1946,   84,   70,   -36,   -34 }, // flower_venus_a_chomp_0002
    {  9,  941, 1937,  119,   57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 14, 1825, 1984,   85,   62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 14, 1825, 1984,   85,   62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 14, 1964, 1348,   78,   66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 15, 1976,  570,   70,   67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 15, 1976,  570,   70,   67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 14, 1146, 1946,   84,   70,   -36,   -34 }, // flower_venus_a_chomp_0002
    {  9,  941, 1937,  119,   57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 14, 1825, 1984,   85,   62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 14, 1825, 1984,   85,   62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 14, 1964, 1348,   78,   66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 15, 1978,   71,   66,   67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 14, 1964, 1279,   80,   67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 11, 1515, 1990,  105,   54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 12,  766, 1960,  102,   63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 12,  766, 1960,  102,   63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 15, 1976,  639,   70,   65,   -30,   -30 }, // flower_venus_b_chomp_0005
    { 15, 1978,   71,   66,   67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 15, 1978,   71,   66,   67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 14, 1964, 1279,   80,   67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 11, 1515, 1990,  105,   54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 12,  766, 1960,  102,   63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 12,  766, 1960,  102,   63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 15, 1976,  639,   70,   65,   -30,   -30 }, // flower_venus_b_chomp_0005
    {  0, 1962,  165,   78,   76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    {  2, 1775,  981,  109,   90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    {  2, 1888, 1870,  127,  160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    {  0, 1909, 1276,  129,  183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    {  3, 1858, 1844,  143,  202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    {  6,  839, 1819,  120,  226,   -56,  -237 }, // flower_phase_two_front_vinehand_0006
    {  6,  970,  593,  124,  237,   -58,  -249 }, // flower_phase_two_front_vinehand_0007
    {  6,  843, 1109,  126,  245,   -57,  -255 }, // flower_phase_two_front_vinehand_0008
    {  6,  928,    2,  125,  270,   -57,  -278 }, // flower_phase_two_front_vinehand_0009
    {  6,  843,  860,  125,  247,   -57,  -256 }, // flower_phase_two_front_vinehand_0010
    {  6,  839, 1566,  131,  251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    {  6,  838,  593,  130,  265,   -61,  -273 }, // flower_phase_two_front_vinehand_0012
    {  5, 1846, 1746,  131,  283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    {  1, 1905, 1672,  132,  333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    {  6,  531, 1455,  145,  360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    {  3, 1327, 1410,  147,  417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    {  3, 1858, 1384,  168,  458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    {  1, 1820,    2,  163,  489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    {  2, 1868,  492,  164,  487,   -82,  -501 }, // flower_phase_two_front_vinehand_0019
    {  2, 1868,    2,  165,  488,   -84,  -501 }, // flower_phase_two_front_vinehand_0020
    {  1, 1111,  732,  163,  490,   -81,  -501 }, // flower_phase_two_front_vinehand_0021
    {  1, 1820,    2,  163,  489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    {  3, 1858, 1384,  168,  458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    {  3, 1327, 1410,  147,  417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    {  6,  531, 1455,  145,  360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    {  1, 1905, 1672,  132,  333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    {  5, 1846, 1746,  131,  283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    {  6,  839, 1566,  131,  251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    {  3, 1858, 1844,  143,  202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    {  0, 1909, 1276,  129,  183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    {  2, 1888, 1870,  127,  160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    {  2, 1775,  981,  109,   90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    {  0, 1962,  165,   78,   76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    {  1, 1820,  493,  111,  172,   -57,  -222 }, // flower_phase_two_back_vinehand_0007
    {  1, 1933,  493,  112,  170,   -57,  -221 }, // flower_phase_two_back_vinehand_0008
    {  1, 1276,  905,  112,  170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    {  3, 1327, 1829,  124,  182,   -66,  -232 }, // flower_phase_two_back_vinehand_0010
    {  6,  678, 1566,  159,  256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    {  6,  824,  320,  162,  271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    {  6,  675, 1035,  166,  266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    {  6,  678, 1303,  163,  261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    {  6,  675,  732,  161,  301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    {  6,  765,    2,  161,  316,   -95,  -367 }, // flower_phase_two_back_vinehand_0016
    {  4, 1882, 1691,  161,  319,   -96,  -369 }, // flower_phase_two_back_vinehand_0017
    {  6,  660,  412,  162,  318,   -94,  -368 }, // flower_phase_two_back_vinehand_0018
    {  6,  675,  732,  161,  301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    {  6,  678, 1303,  163,  261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    {  6,  675, 1035,  166,  266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    {  6,  824,  320,  162,  271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    {  6,  678, 1566,  159,  256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    {  1, 1276,  905,  112,  170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    {  1, 1276, 1077,  106,  119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    {  0, 1962,    2,   84,   86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1962,    2,   84,   86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    {  1, 1276, 1077,  106,  119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    {  4,  736, 1914,  140,  132,   -49,  -183 }, // flower_phase_two_back_vinehand_0004
    {  4, 1572, 1878,  152,  154,   -55,  -205 }, // flower_phase_two_back_vinehand_0005
    {  1, 1276,  732,  114,  171,   -55,  -218 }, // flower_phase_two_back_vinehand_0006
    {  1, 1069, 1942,  164,   95,   -83,   -33 }, // flowerPlatformA_0001
    {  1, 1567, 1942,  164,   94,   -83,   -33 }, // flowerPlatformA_0002
    {  2, 1229, 1924,  163,   96,   -83,   -33 }, // flowerPlatformA_0003
    {  2, 1063, 1924,  164,   93,   -82,   -32 }, // flowerPlatformB_0001
    {  2, 1559, 1924,  162,   94,   -82,   -32 }, // flowerPlatformB_0002
    {  2, 1394, 1924,  163,   93,   -82,   -32 }, // flowerPlatformB_0003
    {  1, 1235, 1942,  164,   95,   -83,   -32 }, // flowerPlatformC_0001
    {  1, 1401, 1942,  164,   95,   -83,   -33 }, // flowerPlatformC_0002
    {  1, 1733, 1942,  164,   94,   -83,   -32 }, // flowerPlatformC_0003
    {  0, 1909, 1461,  121,   40,   -55,    40 }, // flowerPlatHeli_0001
    {  1,    2, 1998,  117,   40,   -54,    40 }, // flowerPlatHeli_0002
    {  1,  121, 1998,  114,   39,   -51,    41 }, // flowerPlatHeli_0003
    {  1,  237, 1998,  113,   40,   -52,    42 }, // flowerPlatHeli_0004
    {  0, 1088, 1978,  119,   42,   -55,    40 }, // flowerPlatHeli_0005
    {  1,  467, 1998,  111,   39,   -51,    41 }, // flowerPlatHeli_0006
    {  1,  352, 1998,  113,   38,   -53,    42 }, // flowerPlatHeli_0007
    {  0, 1209, 1978,  119,   40,   -55,    40 }, // flowerPlatHeli_0008
    {  1, 1899, 2007,  115,   38,   -52,    43 }, // flowerPlatHeli_0009
    {  0, 1284, 2020,   94,   25,   -47,   -13 }, // flowerPlatShA_0001
    {  0, 1088, 2022,   97,   22,   -49,   -12 }, // flowerPlatShA_0002
    {  0, 1187, 2022,   95,   24,   -48,   -13 }, // flowerPlatShA_0003
    {  0, 1088, 2022,   97,   22,   -49,   -12 }, // flowerPlatShA_0002
    {  0, 1962,  165,   78,   76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    {  2, 1775,  981,  109,   90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    {  2, 1888, 1870,  127,  160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    {  0, 1909, 1276,  129,  183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    {  3, 1858, 1844,  143,  202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    {  6,  839, 1819,  120,  226,   -56,  -237 }, // flower_phase_two_front_vinehand_0006
    {  6,  970,  593,  124,  237,   -58,  -249 }, // flower_phase_two_front_vinehand_0007
    {  6,  843, 1109,  126,  245,   -57,  -255 }, // flower_phase_two_front_vinehand_0008
    {  6,  928,    2,  125,  270,   -57,  -278 }, // flower_phase_two_front_vinehand_0009
    {  6,  843,  860,  125,  247,   -57,  -256 }, // flower_phase_two_front_vinehand_0010
    {  6,  839, 1566,  131,  251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    {  6,  838,  593,  130,  265,   -61,  -273 }, // flower_phase_two_front_vinehand_0012
    {  5, 1846, 1746,  131,  283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    {  1, 1905, 1672,  132,  333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    {  6,  531, 1455,  145,  360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    {  3, 1327, 1410,  147,  417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    {  3, 1858, 1384,  168,  458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    {  1, 1820,    2,  163,  489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    {  2, 1868,  492,  164,  487,   -82,  -501 }, // flower_phase_two_front_vinehand_0019
    {  2, 1868,    2,  165,  488,   -84,  -501 }, // flower_phase_two_front_vinehand_0020
    {  1, 1111,  732,  163,  490,   -81,  -501 }, // flower_phase_two_front_vinehand_0021
    {  1, 1820,    2,  163,  489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    {  3, 1858, 1384,  168,  458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    {  3, 1327, 1410,  147,  417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    {  6,  531, 1455,  145,  360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    {  1, 1905, 1672,  132,  333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    {  5, 1846, 1746,  131,  283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    {  6,  839, 1566,  131,  251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    {  3, 1858, 1844,  143,  202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    {  0, 1909, 1276,  129,  183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    {  2, 1888, 1870,  127,  160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    {  2, 1775,  981,  109,   90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    {  0, 1962,  165,   78,   76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1962,    2,   84,   86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    {  1, 1276, 1077,  106,  119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    {  4,  736, 1914,  140,  132,   -49,  -183 }, // flower_phase_two_back_vinehand_0004
    {  4, 1572, 1878,  152,  154,   -55,  -205 }, // flower_phase_two_back_vinehand_0005
    {  1, 1276,  732,  114,  171,   -55,  -218 }, // flower_phase_two_back_vinehand_0006
    {  1, 1820,  493,  111,  172,   -57,  -222 }, // flower_phase_two_back_vinehand_0007
    {  1, 1933,  493,  112,  170,   -57,  -221 }, // flower_phase_two_back_vinehand_0008
    {  1, 1276,  905,  112,  170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    {  3, 1327, 1829,  124,  182,   -66,  -232 }, // flower_phase_two_back_vinehand_0010
    {  6,  678, 1566,  159,  256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    {  6,  824,  320,  162,  271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    {  6,  675, 1035,  166,  266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    {  6,  678, 1303,  163,  261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    {  6,  675,  732,  161,  301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    {  6,  765,    2,  161,  316,   -95,  -367 }, // flower_phase_two_back_vinehand_0016
    {  4, 1882, 1691,  161,  319,   -96,  -369 }, // flower_phase_two_back_vinehand_0017
    {  6,  660,  412,  162,  318,   -94,  -368 }, // flower_phase_two_back_vinehand_0018
    {  6,  675,  732,  161,  301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    {  6,  678, 1303,  163,  261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    {  6,  675, 1035,  166,  266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    {  6,  824,  320,  162,  271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    {  6,  678, 1566,  159,  256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    {  1, 1276,  905,  112,  170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    {  1, 1276, 1077,  106,  119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    {  0, 1962,    2,   84,   86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    {  0, 1452,  668,   62,   62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 14,    2, 1826,   91,  220,   -34,  -271 }, // flower_gatling_fx_0009
    {  8,  687, 2007,   68,   31,    -9,   -95 }, // flower_gatling_fx_0010
    { 14, 1760, 1951,   63,   87,    -8,   -94 }, // flower_gatling_fx_0011
    { 16,  917, 1942,   93,  101,   -47,  -112 }, // flower_gatling_fx_0001
    { 16, 1277,  508,  124,  138,   -60,  -175 }, // flower_gatling_fx_0002
    { 14, 1640, 1798,  118,  230,   -66,  -242 }, // flower_gatling_fx_0003
    { 14, 1889, 1655,  115,  164,   -69,  -193 }, // flower_gatling_fx_0004
    {  7, 1177, 1799,  144,  242,   -83,  -255 }, // flower_gatling_fx_0005
    { 16, 1063, 1038,  116,  145,   -40,  -178 }, // flower_gatling_fx_0006
    {  9, 1840,  625,  106,  234,   -35,  -245 }, // flower_gatling_fx_0007
    { 14, 1925, 1821,  118,  161,   -35,  -199 }, // flower_gatling_fx_0008
    {  2, 1723, 1924,  112,   98,   -20,    11 }, // flower_hand_fx_0001
    {  5, 1663, 1746,  181,  297,   -91,  -138 }, // flower_hand_fx_0002
    {  6,  587,    2,  176,  408,   -87,  -212 }, // flower_hand_fx_0003
    {  6,  496, 1033,  177,  420,   -87,  -217 }, // flower_hand_fx_0004
    {  6,    2, 1615,  184,  430,   -91,  -223 }, // flower_hand_fx_0005
    {  6,  481,  594,  177,  437,   -87,  -224 }, // flower_hand_fx_0006
    {  6,  321, 1047,  173,  446,   -85,  -227 }, // flower_hand_fx_0007
    {  6,  306,  594,  173,  451,   -87,  -230 }, // flower_hand_fx_0008
    {  6,  353, 1495,  176,  422,   -89,  -212 }, // flower_hand_fx_0009
    {  6,  188, 1615,  163,  428,   -88,  -213 }, // flower_hand_fx_0010
    {  4, 1882, 1255,  163,  434,   -93,  -219 }, // flower_hand_fx_0011
    {  2, 1888, 1427,  141,  441,   -65,  -221 }, // flower_hand_fx_0012
    {  2, 1888,  981,  140,  444,   -64,  -223 }, // flower_hand_fx_0013
    {  1, 1905, 1223,  135,  447,   -63,  -225 }, // flower_hand_fx_0014
    {  0, 1909,  824,  130,  450,   -58,  -226 }, // flower_hand_fx_0015
    { 10, 1015, 1853,   32,   27,   -40,   -12 }, // flower_puffpetal_a_0001
    { 10,  263, 2019,   34,   27,   -39,   -12 }, // flower_puffpetal_a_0002
    {  8, 1120, 1457,   35,   25,   -38,   -11 }, // flower_puffpetal_a_0003
    {  8, 1120, 1511,   35,   24,   -36,   -10 }, // flower_puffpetal_a_0004
    { 10,    2, 2023,   36,   23,   -33,    -8 }, // flower_puffpetal_a_0005
    {  7,  966, 2018,   37,   22,   -31,    -6 }, // flower_puffpetal_a_0006
    {  7, 1044, 2018,   37,   21,   -27,    -5 }, // flower_puffpetal_a_0007
    {  7, 2007,  610,   38,   18,   -23,    -3 }, // flower_puffpetal_a_0008
    {  8, 1864,  710,   37,   18,   -18,    -1 }, // flower_puffpetal_a_0009
    {  7, 2007,  650,   38,   17,   -13,    -1 }, // flower_puffpetal_a_0010
    {  7, 2007,  669,   38,   17,   -10,    -1 }, // flower_puffpetal_a_0011
    {  8, 1394,  708,   37,   19,    -3,    -4 }, // flower_puffpetal_a_0012
    { 10,  624, 2024,   35,   21,     3,    -7 }, // flower_puffpetal_a_0013
    { 10,  550, 2024,   35,   22,     5,    -8 }, // flower_puffpetal_a_0014
    { 10,  115, 2023,   35,   23,     5,    -9 }, // flower_puffpetal_a_0015
    { 11, 2011, 1951,   34,   24,     7,   -10 }, // flower_puffpetal_a_0016
    { 11,  364, 1788,   33,   24,     9,   -12 }, // flower_puffpetal_a_0017
    { 11, 2011, 1951,   34,   24,     7,   -10 }, // flower_puffpetal_a_0016
    { 10,  115, 2023,   35,   23,     5,    -9 }, // flower_puffpetal_a_0015
    { 10,  550, 2024,   35,   22,     5,    -8 }, // flower_puffpetal_a_0014
    { 10,  624, 2024,   35,   21,     3,    -7 }, // flower_puffpetal_a_0013
    {  8, 1394,  708,   37,   19,    -3,    -4 }, // flower_puffpetal_a_0012
    {  7, 2007,  669,   38,   17,   -10,    -1 }, // flower_puffpetal_a_0011
    {  7, 2007,  650,   38,   17,   -13,    -1 }, // flower_puffpetal_a_0010
    {  8, 1864,  710,   37,   18,   -18,    -1 }, // flower_puffpetal_a_0009
    {  7, 2007,  610,   38,   18,   -23,    -3 }, // flower_puffpetal_a_0008
    {  7, 1044, 2018,   37,   21,   -27,    -5 }, // flower_puffpetal_a_0007
    {  7,  966, 2018,   37,   22,   -31,    -6 }, // flower_puffpetal_a_0006
    { 10,    2, 2023,   36,   23,   -33,    -8 }, // flower_puffpetal_a_0005
    {  8, 1120, 1511,   35,   24,   -36,   -10 }, // flower_puffpetal_a_0004
    {  8, 1120, 1457,   35,   25,   -38,   -11 }, // flower_puffpetal_a_0003
    { 10,  263, 2019,   34,   27,   -39,   -12 }, // flower_puffpetal_a_0002
    { 11,  324, 2020,   33,   26,    -3,   -11 }, // flower_puffpetal_b_0001
    { 11, 2011, 1977,   34,   24,    -5,   -10 }, // flower_puffpetal_b_0002
    {  8, 1120, 1537,   35,   24,    -6,   -10 }, // flower_puffpetal_b_0003
    {  8, 1120, 1563,   35,   24,    -7,    -9 }, // flower_puffpetal_b_0004
    { 10,  152, 2023,   35,   23,    -8,    -8 }, // flower_puffpetal_b_0005
    {  7, 1839, 2026,   37,   20,   -11,    -6 }, // flower_puffpetal_b_0006
    {  8, 1433,  708,   37,   19,   -15,    -4 }, // flower_puffpetal_b_0007
    {  8, 1942,  710,   36,   18,   -16,    -3 }, // flower_puffpetal_b_0008
    {  8, 1120, 1589,   35,   17,   -17,    -2 }, // flower_puffpetal_b_0009
    {  8, 1587,  708,   34,   18,   -18,    -3 }, // flower_puffpetal_b_0010
    {  7, 1878, 2026,   29,   20,   -20,    -5 }, // flower_puffpetal_b_0011
    {  9, 1111, 1442,   28,   23,   -22,    -8 }, // flower_puffpetal_b_0012
    {  7, 2022, 1554,   24,   24,   -22,   -10 }, // flower_puffpetal_b_0013
    {  7, 2022, 1446,   24,   25,   -23,   -12 }, // flower_puffpetal_b_0014
    {  7, 2022, 1473,   24,   25,   -24,   -13 }, // flower_puffpetal_b_0015
    {  7, 2022, 1330,   24,   27,   -24,   -15 }, // flower_puffpetal_b_0016
    {  7, 2022, 1388,   23,   27,   -24,   -15 }, // flower_puffpetal_b_0017
    {  7, 2022, 1330,   24,   27,   -24,   -15 }, // flower_puffpetal_b_0016
    {  7, 2022, 1473,   24,   25,   -24,   -13 }, // flower_puffpetal_b_0015
    {  7, 2022, 1446,   24,   25,   -23,   -12 }, // flower_puffpetal_b_0014
    {  7, 2022, 1554,   24,   24,   -22,   -10 }, // flower_puffpetal_b_0013
    {  9, 1111, 1442,   28,   23,   -22,    -8 }, // flower_puffpetal_b_0012
    {  7, 1878, 2026,   29,   20,   -20,    -5 }, // flower_puffpetal_b_0011
    {  8, 1587,  708,   34,   18,   -18,    -3 }, // flower_puffpetal_b_0010
    {  8, 1120, 1589,   35,   17,   -17,    -2 }, // flower_puffpetal_b_0009
    {  8, 1942,  710,   36,   18,   -16,    -3 }, // flower_puffpetal_b_0008
    {  8, 1433,  708,   37,   19,   -15,    -4 }, // flower_puffpetal_b_0007
    {  7, 1839, 2026,   37,   20,   -11,    -6 }, // flower_puffpetal_b_0006
    { 10,  152, 2023,   35,   23,    -8,    -8 }, // flower_puffpetal_b_0005
    {  8, 1120, 1563,   35,   24,    -7,    -9 }, // flower_puffpetal_b_0004
    {  8, 1120, 1537,   35,   24,    -6,   -10 }, // flower_puffpetal_b_0003
    { 11, 2011, 1977,   34,   24,    -5,   -10 }, // flower_puffpetal_b_0002
    { 10, 1015, 1882,   32,   27,   -40,   -14 }, // pink_flower_puffpetal_a_0001
    { 10,  299, 2019,   34,   27,   -39,   -14 }, // pink_flower_puffpetal_a_0002
    {  8, 1120, 1484,   35,   25,   -38,   -13 }, // pink_flower_puffpetal_a_0003
    { 10,   78, 2022,   35,   24,   -36,   -12 }, // pink_flower_puffpetal_a_0004
    { 10,   40, 2023,   36,   23,   -33,   -10 }, // pink_flower_puffpetal_a_0005
    {  7, 1005, 2018,   37,   22,   -31,    -8 }, // pink_flower_puffpetal_a_0006
    {  7, 1083, 2018,   37,   21,   -27,    -7 }, // pink_flower_puffpetal_a_0007
    {  7, 2007,  630,   38,   18,   -23,    -5 }, // pink_flower_puffpetal_a_0008
    {  8, 1903,  710,   37,   18,   -18,    -3 }, // pink_flower_puffpetal_a_0009
    {  7, 2007,  688,   38,   17,   -13,    -3 }, // pink_flower_puffpetal_a_0010
    {  7, 2007,  707,   38,   17,   -10,    -3 }, // pink_flower_puffpetal_a_0011
    {  8, 1472,  708,   37,   19,    -3,    -6 }, // pink_flower_puffpetal_a_0012
    { 10,  661, 2024,   35,   21,     3,    -9 }, // pink_flower_puffpetal_a_0013
    { 10,  587, 2024,   35,   22,     5,   -10 }, // pink_flower_puffpetal_a_0014
    { 10,  189, 2023,   35,   23,     5,   -11 }, // pink_flower_puffpetal_a_0015
    { 11, 2011, 2003,   34,   24,     7,   -12 }, // pink_flower_puffpetal_a_0016
    { 11,  364, 1814,   33,   24,     9,   -14 }, // pink_flower_puffpetal_a_0017
    { 11, 2011, 2003,   34,   24,     7,   -12 }, // pink_flower_puffpetal_a_0016
    { 10,  189, 2023,   35,   23,     5,   -11 }, // pink_flower_puffpetal_a_0015
    { 10,  587, 2024,   35,   22,     5,   -10 }, // pink_flower_puffpetal_a_0014
    { 10,  661, 2024,   35,   21,     3,    -9 }, // pink_flower_puffpetal_a_0013
    {  8, 1472,  708,   37,   19,    -3,    -6 }, // pink_flower_puffpetal_a_0012
    {  7, 2007,  707,   38,   17,   -10,    -3 }, // pink_flower_puffpetal_a_0011
    {  7, 2007,  688,   38,   17,   -13,    -3 }, // pink_flower_puffpetal_a_0010
    {  8, 1903,  710,   37,   18,   -18,    -3 }, // pink_flower_puffpetal_a_0009
    {  7, 2007,  630,   38,   18,   -23,    -5 }, // pink_flower_puffpetal_a_0008
    {  7, 1083, 2018,   37,   21,   -27,    -7 }, // pink_flower_puffpetal_a_0007
    {  7, 1005, 2018,   37,   22,   -31,    -8 }, // pink_flower_puffpetal_a_0006
    { 10,   40, 2023,   36,   23,   -33,   -10 }, // pink_flower_puffpetal_a_0005
    { 10,   78, 2022,   35,   24,   -36,   -12 }, // pink_flower_puffpetal_a_0004
    {  8, 1120, 1484,   35,   25,   -38,   -13 }, // pink_flower_puffpetal_a_0003
    { 10,  299, 2019,   34,   27,   -39,   -14 }, // pink_flower_puffpetal_a_0002
    { 11,  359, 2020,   33,   26,    -3,    -9 }, // pink_flower_puffpetal_b_0001
    { 11,  288, 2020,   34,   24,    -5,    -8 }, // pink_flower_puffpetal_b_0002
    { 10,  476, 2020,   35,   24,    -6,    -8 }, // pink_flower_puffpetal_b_0003
    { 10,  513, 2020,   35,   24,    -7,    -7 }, // pink_flower_puffpetal_b_0004
    { 10,  226, 2023,   35,   23,    -8,    -6 }, // pink_flower_puffpetal_b_0005
    {  7, 1122, 2018,   37,   20,   -11,    -4 }, // pink_flower_puffpetal_b_0006
    {  8, 1511,  708,   37,   19,   -15,    -2 }, // pink_flower_puffpetal_b_0007
    {  8, 1980,  710,   36,   18,   -16,    -1 }, // pink_flower_puffpetal_b_0008
    {  8, 1550,  708,   35,   17,   -17,     0 }, // pink_flower_puffpetal_b_0009
    {  8, 1623,  708,   34,   18,   -18,    -1 }, // pink_flower_puffpetal_b_0010
    {  8, 1659,  708,   29,   20,   -20,    -3 }, // pink_flower_puffpetal_b_0011
    {  9, 1111, 1467,   28,   23,   -22,    -6 }, // pink_flower_puffpetal_b_0012
    {  7, 2022, 1580,   24,   24,   -22,    -8 }, // pink_flower_puffpetal_b_0013
    {  7, 2022, 1500,   24,   25,   -23,   -10 }, // pink_flower_puffpetal_b_0014
    {  7, 2022, 1527,   24,   25,   -24,   -11 }, // pink_flower_puffpetal_b_0015
    {  7, 2022, 1359,   24,   27,   -24,   -13 }, // pink_flower_puffpetal_b_0016
    {  7, 2022, 1417,   23,   27,   -24,   -13 }, // pink_flower_puffpetal_b_0017
    {  7, 2022, 1359,   24,   27,   -24,   -13 }, // pink_flower_puffpetal_b_0016
    {  7, 2022, 1527,   24,   25,   -24,   -11 }, // pink_flower_puffpetal_b_0015
    {  7, 2022, 1500,   24,   25,   -23,   -10 }, // pink_flower_puffpetal_b_0014
    {  7, 2022, 1580,   24,   24,   -22,    -8 }, // pink_flower_puffpetal_b_0013
    {  9, 1111, 1467,   28,   23,   -22,    -6 }, // pink_flower_puffpetal_b_0012
    {  8, 1659,  708,   29,   20,   -20,    -3 }, // pink_flower_puffpetal_b_0011
    {  8, 1623,  708,   34,   18,   -18,    -1 }, // pink_flower_puffpetal_b_0010
    {  8, 1550,  708,   35,   17,   -17,     0 }, // pink_flower_puffpetal_b_0009
    {  8, 1980,  710,   36,   18,   -16,    -1 }, // pink_flower_puffpetal_b_0008
    {  8, 1511,  708,   37,   19,   -15,    -2 }, // pink_flower_puffpetal_b_0007
    {  7, 1122, 2018,   37,   20,   -11,    -4 }, // pink_flower_puffpetal_b_0006
    { 10,  226, 2023,   35,   23,    -8,    -6 }, // pink_flower_puffpetal_b_0005
    { 10,  513, 2020,   35,   24,    -7,    -7 }, // pink_flower_puffpetal_b_0004
    { 10,  476, 2020,   35,   24,    -6,    -8 }, // pink_flower_puffpetal_b_0003
    { 11,  288, 2020,   34,   24,    -5,    -8 }, // pink_flower_puffpetal_b_0002
    {  7, 2007,  322,   39,   34,     0,   -18 }, // flower_enemy_leaf_a_0001
    {  7, 2007,  322,   39,   34,     0,   -18 }, // flower_enemy_leaf_a_0001
    {  7, 2007,  322,   39,   34,     0,   -18 }, // flower_enemy_leaf_a_0001
    {  9,  263, 1998,   36,   32,     2,   -15 }, // flower_enemy_leaf_a_0002
    {  7, 2007,  393,   39,   31,    -5,   -14 }, // flower_enemy_leaf_a_0003
    {  7,  507, 2018,   41,   28,   -11,    -8 }, // flower_enemy_leaf_a_0004
    {  7, 2007,  489,   39,   27,   -19,    -5 }, // flower_enemy_leaf_a_0005
    {  7, 2007,  518,   39,   26,   -21,    -4 }, // flower_enemy_leaf_a_0006
    {  7,  888, 2018,   37,   28,   -27,    -8 }, // flower_enemy_leaf_a_0007
    {  7, 2007,  765,   37,   31,   -32,   -13 }, // flower_enemy_leaf_a_0008
    {  7, 2007,  726,   34,   37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    {  7, 2007,  726,   34,   37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    {  7, 2007,  726,   34,   37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    { 11,  364, 1755,   36,   31,   -31,   -11 }, // flower_enemy_leaf_a_0010
    {  7, 2007,  426,   39,   30,   -31,    -9 }, // flower_enemy_leaf_a_0011
    {  7,  763, 2018,   40,   26,   -23,    -5 }, // flower_enemy_leaf_a_0012
    {  7,  721, 2018,   40,   27,   -19,    -4 }, // flower_enemy_leaf_a_0013
    {  7,  927, 2018,   37,   28,   -10,    -8 }, // flower_enemy_leaf_a_0014
    {  7, 2007,  798,   37,   30,    -6,   -12 }, // flower_enemy_leaf_a_0015
    { 10,  899, 2012,   36,   32,    -2,   -15 }, // flower_enemy_leaf_a_0016
    {  7, 2007,  578,   38,   30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    {  7, 2007,  578,   38,   30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    {  7, 2007,  578,   38,   30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    {  7,  679, 2018,   40,   28,   -32,    -9 }, // flower_enemy_leaf_b_0002
    {  7,  550, 2018,   41,   27,   -30,    -6 }, // flower_enemy_leaf_b_0003
    {  7,  636, 2018,   41,   24,   -21,    -2 }, // flower_enemy_leaf_b_0004
    {  7, 1980, 2019,   43,   27,   -18,    -4 }, // flower_enemy_leaf_b_0005
    {  8, 1352,  698,   40,   30,    -8,    -8 }, // flower_enemy_leaf_b_0006
    {  8, 1120, 1420,   31,   35,     3,   -18 }, // flower_enemy_leaf_b_0007
    {  7, 2007,  869,   29,   37,     7,   -21 }, // flower_enemy_leaf_b_0008
    {  7, 2007,  237,   28,   41,     9,   -25 }, // flower_enemy_leaf_b_0009
    {  7, 2007,  237,   28,   41,     9,   -25 }, // flower_enemy_leaf_b_0009
    {  7, 2007,  237,   28,   41,     9,   -25 }, // flower_enemy_leaf_b_0009
    {  7, 2007,  280,   29,   40,     7,   -21 }, // flower_enemy_leaf_b_0010
    {  7, 2007,  830,   30,   37,     2,   -16 }, // flower_enemy_leaf_b_0011
    { 11, 2011, 1915,   34,   34,    -5,   -10 }, // flower_enemy_leaf_b_0012
    {  7,  593, 2018,   41,   26,   -19,    -2 }, // flower_enemy_leaf_b_0013
    {  7,  805, 2018,   40,   26,   -22,    -2 }, // flower_enemy_leaf_b_0014
    {  7,  847, 2018,   39,   28,   -32,    -9 }, // flower_enemy_leaf_b_0015
    {  7, 2007,  458,   39,   29,   -35,   -11 }, // flower_enemy_leaf_b_0016
    { 11, 1991,  314,   49,   69,   -24,   -26 }, // flower_vine_a_0002
    { 11, 1803, 1235,   55,   95,   -18,   -53 }, // flower_vine_a_0003
    { 13, 1701,  982,   61,  139,   -18,   -98 }, // flower_vine_a_0004
    { 11,  886, 1826,   61,  157,   -16,  -116 }, // flower_vine_a_0005
    { 10,  959, 1853,   54,  189,   -18,  -144 }, // flower_vine_a_0006
    { 11, 1803,  667,   61,  214,   -27,  -172 }, // flower_vine_a_0007
    {  7, 1323, 1799,   70,  241,   -30,  -198 }, // flower_vine_a_0008
    {  9, 1705,  625,   70,  249,   -29,  -208 }, // flower_vine_a_0009
    { 11, 1952, 1382,   72,  266,   -32,  -222 }, // flower_vine_a_0010
    { 12, 1964, 1254,   69,  262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1770,  394,   71,  271,   -34,  -228 }, // flower_vine_a_0012
    { 11, 1952, 1650,   79,  263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1868, 1677,   77,  263,   -39,  -220 }, // flower_vine_a_0014
    { 12, 1964, 1781,   74,  261,   -34,  -218 }, // flower_vine_a_0015
    { 14, 1889, 1193,   73,  260,   -31,  -219 }, // flower_vine_a_0016
    { 13, 1972,  265,   73,  261,   -33,  -219 }, // flower_vine_a_0017
    { 12, 1964, 1518,   75,  261,   -34,  -218 }, // flower_vine_a_0018
    { 13, 1972,  265,   73,  261,   -33,  -219 }, // flower_vine_a_0017
    { 14, 1889, 1193,   73,  260,   -31,  -219 }, // flower_vine_a_0016
    { 12, 1964, 1781,   74,  261,   -34,  -218 }, // flower_vine_a_0015
    { 11, 1868, 1677,   77,  263,   -39,  -220 }, // flower_vine_a_0014
    { 11, 1952, 1650,   79,  263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1770,  394,   71,  271,   -34,  -228 }, // flower_vine_a_0012
    { 12, 1964, 1254,   69,  262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1952, 1382,   72,  266,   -32,  -222 }, // flower_vine_a_0010
    {  9, 1705,  625,   70,  249,   -29,  -208 }, // flower_vine_a_0009
    {  7, 1323, 1799,   70,  241,   -30,  -198 }, // flower_vine_a_0008
    { 11, 1803,  667,   61,  214,   -27,  -172 }, // flower_vine_a_0007
    { 10,  959, 1853,   54,  189,   -18,  -144 }, // flower_vine_a_0006
    { 11,  886, 1826,   61,  157,   -16,  -116 }, // flower_vine_a_0005
    { 13, 1701,  982,   61,  139,   -18,   -98 }, // flower_vine_a_0004
    { 11, 1803, 1235,   55,   95,   -18,   -53 }, // flower_vine_a_0003
    { 11, 1991,  314,   49,   69,   -24,   -26 }, // flower_vine_a_0002
    { 11, 1220, 2003,   62,   34,   -32,     8 }, // flower_vine_a_0001
    { 12,  973, 1960,   53,   80,   -26,   -40 }, // flower_vine_b_0002
    { 11, 1868, 1942,   53,  104,   -24,   -63 }, // flower_vine_b_0003
    { 11, 1947, 1915,   62,  129,   -25,   -87 }, // flower_vine_b_0004
    { 11, 1803, 1067,   62,  166,   -25,  -125 }, // flower_vine_b_0005
    { 11, 1991,    2,   55,  200,   -26,  -159 }, // flower_vine_b_0006
    {  9, 1777,  625,   61,  249,   -35,  -207 }, // flower_vine_b_0007
    {  7, 1980, 1728,   65,  289,   -31,  -247 }, // flower_vine_b_0008
    {  7, 1913, 1728,   65,  307,   -31,  -266 }, // flower_vine_b_0009
    { 11,  886, 1502,   64,  322,   -27,  -279 }, // flower_vine_b_0010
    {  9, 1967, 1338,   64,  332,   -30,  -290 }, // flower_vine_b_0011
    {  9, 1967, 1000,   76,  336,   -31,  -294 }, // flower_vine_b_0012
    {  9, 1967, 1672,   76,  331,   -31,  -288 }, // flower_vine_b_0013
    { 11, 1955,  394,   73,  329,   -31,  -286 }, // flower_vine_b_0014
    { 11, 1868,  726,   73,  326,   -27,  -283 }, // flower_vine_b_0015
    { 11, 1958, 1055,   82,  325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1868, 1055,   88,  325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1955,  725,   87,  328,   -31,  -285 }, // flower_vine_b_0018
    { 11, 1868, 1055,   88,  325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1958, 1055,   82,  325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1868,  726,   73,  326,   -27,  -283 }, // flower_vine_b_0015
    { 11, 1955,  394,   73,  329,   -31,  -286 }, // flower_vine_b_0014
    {  9, 1967, 1672,   76,  331,   -31,  -288 }, // flower_vine_b_0013
    {  9, 1967, 1000,   76,  336,   -31,  -294 }, // flower_vine_b_0012
    {  9, 1967, 1338,   64,  332,   -30,  -290 }, // flower_vine_b_0011
    { 11,  886, 1502,   64,  322,   -27,  -279 }, // flower_vine_b_0010
    {  7, 1913, 1728,   65,  307,   -31,  -266 }, // flower_vine_b_0009
    {  7, 1980, 1728,   65,  289,   -31,  -247 }, // flower_vine_b_0008
    {  9, 1777,  625,   61,  249,   -35,  -207 }, // flower_vine_b_0007
    { 11, 1991,    2,   55,  200,   -26,  -159 }, // flower_vine_b_0006
    { 11, 1803, 1067,   62,  166,   -25,  -125 }, // flower_vine_b_0005
    { 11, 1947, 1915,   62,  129,   -25,   -87 }, // flower_vine_b_0004
    { 11, 1868, 1942,   53,  104,   -24,   -63 }, // flower_vine_b_0003
    { 12,  973, 1960,   53,   80,   -26,   -40 }, // flower_vine_b_0002
    { 11, 1790, 1990,   67,   50,   -37,    -8 }, // flower_vine_b_0001
    { 10,  899, 1895,   48,  115,   -27,   -76 }, // flower_vine_c_0002
    { 11, 1803,  883,   58,  182,   -39,  -141 }, // flower_vine_c_0003
    {  7, 1839, 1799,   54,  225,   -30,  -183 }, // flower_vine_c_0004
    { 13, 1972,    2,   74,  261,   -36,  -219 }, // flower_vine_c_0005
    { 11,  288, 1755,   74,  263,   -37,  -218 }, // flower_vine_c_0006
    { 11, 1868, 1382,   82,  293,   -35,  -248 }, // flower_vine_c_0007
    { 11, 1868,  394,   85,  330,   -41,  -285 }, // flower_vine_c_0008
    { 10,  959, 1501,   80,  350,   -41,  -307 }, // flower_vine_c_0009
    {  9, 1967,  625,   79,  373,   -45,  -331 }, // flower_vine_c_0010
    { 11, 1770,    2,   94,  390,   -55,  -347 }, // flower_vine_c_0011
    {  8, 1922, 1608,   95,  395,   -59,  -351 }, // flower_vine_c_0012
    {  8, 1707, 1608,  101,  396,   -64,  -354 }, // flower_vine_c_0013
    {  7, 1913, 1330,  107,  396,   -70,  -352 }, // flower_vine_c_0014
    {  8, 1810, 1608,  110,  395,   -71,  -352 }, // flower_vine_c_0015
    { 10,  731, 1501,  108,  393,   -70,  -349 }, // flower_vine_c_0016
    { 10,  841, 1501,  116,  392,   -75,  -350 }, // flower_vine_c_0017
    { 11, 1868,    2,  121,  390,   -75,  -348 }, // flower_vine_c_0018
    {  7, 1913,  917,  119,  411,   -74,  -369 }, // flower_vine_c_0019
    { 11, 1868,    2,  121,  390,   -75,  -348 }, // flower_vine_c_0018
    { 10,  841, 1501,  116,  392,   -75,  -350 }, // flower_vine_c_0017
    { 10,  731, 1501,  108,  393,   -70,  -349 }, // flower_vine_c_0016
    {  8, 1810, 1608,  110,  395,   -71,  -352 }, // flower_vine_c_0015
    {  7, 1913, 1330,  107,  396,   -70,  -352 }, // flower_vine_c_0014
    {  8, 1707, 1608,  101,  396,   -64,  -354 }, // flower_vine_c_0013
    {  8, 1922, 1608,   95,  395,   -59,  -351 }, // flower_vine_c_0012
    { 11, 1770,    2,   94,  390,   -55,  -347 }, // flower_vine_c_0011
    {  9, 1967,  625,   79,  373,   -45,  -331 }, // flower_vine_c_0010
    { 10,  959, 1501,   80,  350,   -41,  -307 }, // flower_vine_c_0009
    { 11, 1868,  394,   85,  330,   -41,  -285 }, // flower_vine_c_0008
    { 11, 1868, 1382,   82,  293,   -35,  -248 }, // flower_vine_c_0007
    { 11,  288, 1755,   74,  263,   -37,  -218 }, // flower_vine_c_0006
    { 13, 1972,    2,   74,  261,   -36,  -219 }, // flower_vine_c_0005
    {  7, 1839, 1799,   54,  225,   -30,  -183 }, // flower_vine_c_0004
    { 11, 1803,  883,   58,  182,   -39,  -141 }, // flower_vine_c_0003
    { 10,  899, 1895,   48,  115,   -27,   -76 }, // flower_vine_c_0002
    { 13,  906, 1993,   66,   45,   -34,    -1 }, // flower_vine_c_0001
    { 16, 1411,  291,  123,  121,   -70,   -58 }, // flower_chomper_death_0003
    { 13, 1162, 1844,  224,  201,  -109,  -104 }, // flower_chomper_death_0004
    { 13, 1769, 1841,  221,  204,  -105,  -105 }, // flower_chomper_death_0005
    { 13, 1584, 1844,  176,  200,   -91,  -103 }, // flower_chomper_death_0006
    { 13, 1388, 1844,  194,  201,   -90,  -109 }, // flower_chomper_death_0007
    { 14, 1419, 1798,  219,  230,  -107,  -129 }, // flower_chomper_death_0008
    {  7, 1395, 1799,  230,  240,  -107,  -131 }, // flower_chomper_death_0009
    { 15,  261, 1780,  247,  262,  -119,  -144 }, // flower_chomper_death_0010
    { 15,    2, 1780,  257,  265,  -123,  -143 }, // flower_chomper_death_0011
    { 13, 1769, 1562,  276,  277,  -127,  -148 }, // flower_chomper_death_0012
    {  9, 1111, 1760,  282,  286,  -130,  -152 }, // flower_chomper_death_0013
    {  9, 1675, 1758,  285,  284,  -130,  -147 }, // flower_chomper_death_0014
    { 16, 1403,  508,  134,  133,   -64,   -72 }, // mini_flower_death_0003
    { 15, 1334, 1708,  244,  276,  -123,  -142 }, // mini_flower_death_0004
    { 14, 1700,    2,  296,  321,  -139,  -178 }, // mini_flower_death_0005
    { 13, 1701,  610,  341,  370,  -171,  -195 }, // mini_flower_death_0006
    { 16,  819, 1543,  377,  397,  -188,  -205 }, // mini_flower_death_0007
    { 10, 1637, 1450,  406,  418,  -202,  -213 }, // mini_flower_death_0008
    { 16,  511, 1106,  420,  435,  -215,  -219 }, // mini_flower_death_0009
    { 14,  453, 1826,  190,  201,   -92,   -96 }, // mini_flower_death_0010
    { 14,  645, 1824,  172,  197,   -88,   -93 }, // mini_flower_death_0011
    { 13,  748, 1856,  156,  188,   -82,   -83 }, // mini_flower_death_0012
    { 10, 1836, 1870,  192,  164,   -82,   -70 }, // mini_flower_death_0013
    { 16,  822,  925,  152,  137,   -80,   -66 }, // mini_flower_death_0014
    { 16, 1181,  925,  134,  138,   -76,   -76 }, // mini_flower_death_0015
    { 16, 1181, 1065,  125,  115,   -70,   -56 }, // mini_flower_death_0016
    { 15, 1658, 1975,   67,   71,   -35,   -35 }, // flower_mini_pink_bullet_death_0001
    { 14,  979, 1955,   86,   89,   -42,   -45 }, // flower_mini_pink_bullet_death_0002
    { 16,  819, 1942,   96,  101,   -47,   -51 }, // flower_mini_pink_bullet_death_0003
    { 16, 1449,  138,  110,  107,   -53,   -55 }, // flower_mini_pink_bullet_death_0004
    { 14, 1311, 1925,  106,  103,   -53,   -50 }, // flower_mini_pink_bullet_death_0005
    {  7,  252, 2018,  115,   21,   -57,    -2 }, // flower_boomerang_shadow_0001
    {  7,  131, 2018,  119,   26,   -59,    -5 }, // flower_boomerang_shadow_0002
    {  7,    2, 2018,  127,   25,   -65,    -4 }, // flower_boomerang_shadow_0003
    {  2,    2, 1905, 1059,   68,  -534,   -42 }, // flower_bg_water_twinkle_0001
    {  2,    2, 1975, 1059,   68,  -534,   -42 }, // flower_bg_water_twinkle_0002
    {  2,    2, 1769, 1060,   66,  -533,   -40 }, // flower_bg_water_twinkle_0003
    {  2,    2, 1837, 1060,   66,  -533,   -40 }, // flower_bg_water_twinkle_0004
    {  2,    2,  335, 1063,   71,  -533,   -41 }, // flower_bg_water_twinkle_0005
    {  2,    2,  408, 1063,   71,  -533,   -41 }, // flower_bg_water_twinkle_0006
    {  2,    2, 1633, 1061,   66,  -533,   -40 }, // flower_bg_water_twinkle_0007
    {  2,    2, 1701, 1061,   66,  -533,   -40 }, // flower_bg_water_twinkle_0008
    {  2,    2,   71, 1065,   64,  -533,   -38 }, // flower_bg_water_twinkle_0009
    {  2,    2,  137, 1065,   64,  -533,   -38 }, // flower_bg_water_twinkle_0010
    {  2,    2,  203, 1064,   64,  -533,   -38 }, // flower_bg_water_twinkle_0011
    {  2,    2,  269, 1064,   64,  -533,   -38 }, // flower_bg_water_twinkle_0012
    {  1,    2, 1929, 1065,   67,  -534,   -41 }, // flower_bg_water_twinkle_0013
    {  2,    2,    2, 1065,   67,  -534,   -41 }, // flower_bg_water_twinkle_0014
    {  2,    2, 1197, 1062,   72,  -535,   -45 }, // flower_bg_water_twinkle_0015
    {  2,    2, 1271, 1062,   72,  -535,   -45 }, // flower_bg_water_twinkle_0016
    {  2,    2,  481, 1063,   70,  -536,   -43 }, // flower_bg_water_twinkle_0017
    {  2,    2,  553, 1063,   70,  -536,   -43 }, // flower_bg_water_twinkle_0018
    {  2,    2,  913, 1063,   69,  -535,   -42 }, // flower_bg_water_twinkle_0019
    {  2,    2,  984, 1063,   69,  -535,   -42 }, // flower_bg_water_twinkle_0020
    {  2,    2, 1493, 1061,   68,  -534,   -42 }, // flower_bg_water_twinkle_0021
    {  2,    2, 1563, 1061,   68,  -534,   -42 }, // flower_bg_water_twinkle_0022
    {  2,    2,  625, 1063,   70,  -535,   -44 }, // flower_bg_water_twinkle_0023
    {  2,    2,  697, 1063,   70,  -535,   -44 }, // flower_bg_water_twinkle_0024
    {  2,    2, 1345, 1062,   72,  -535,   -45 }, // flower_bg_water_twinkle_0025
    {  2,    2, 1419, 1062,   72,  -535,   -45 }, // flower_bg_water_twinkle_0026
    {  2,    2,  769, 1063,   70,  -535,   -43 }, // flower_bg_water_twinkle_0027
    {  2,    2,  841, 1063,   70,  -535,   -43 }, // flower_bg_water_twinkle_0028
    {  2,    2, 1055, 1063,   69,  -535,   -42 }, // flower_bg_water_twinkle_0029
    {  2,    2, 1126, 1063,   69,  -535,   -42 }, // flower_bg_water_twinkle_0030
    {  1,    2, 1519, 1072,   65,  -535,   -38 }, // flower_bg_water_twinkle_0031
    {  1,    2, 1586, 1072,   65,  -535,   -38 }, // flower_bg_water_twinkle_0032
    {  1,    2, 1653, 1069,   65,  -535,   -38 }, // flower_bg_water_twinkle_0033
    {  1,    2, 1720, 1069,   65,  -535,   -38 }, // flower_bg_water_twinkle_0034
    {  1,    2,  939, 1078,   67,  -542,   -40 }, // flower_bg_water_twinkle_0035
    {  1,    2, 1008, 1078,   67,  -542,   -40 }, // flower_bg_water_twinkle_0036
    {  0,    2, 1978, 1084,   67,  -546,   -41 }, // flower_bg_water_twinkle_0037
    {  1,    2,  870, 1084,   67,  -546,   -41 }, // flower_bg_water_twinkle_0038
    {  1,    2, 1225, 1076,   66,  -537,   -40 }, // flower_bg_water_twinkle_0039
    {  1,    2, 1293, 1076,   66,  -537,   -40 }, // flower_bg_water_twinkle_0040
    {  1,    2, 1361, 1074,   77,  -537,   -40 }, // flower_bg_water_twinkle_0041
    {  1,    2, 1440, 1074,   77,  -537,   -40 }, // flower_bg_water_twinkle_0042
    {  1,    2, 1077, 1077,   72,  -539,   -40 }, // flower_bg_water_twinkle_0043
    {  1,    2, 1151, 1077,   72,  -539,   -40 }, // flower_bg_water_twinkle_0044
    {  1,    2, 1787, 1065,   69,  -539,   -40 }, // flower_bg_water_twinkle_0045
    {  1,    2, 1858, 1065,   69,  -539,   -40 }, // flower_bg_water_twinkle_0046
    {  0,    2, 1495, 1414,  481,  -707,  -240 }, // flower_bg_sky
    {  0, 1962,   90,   79,   73,   -40,   -36 }, // flower_bg_sun
    {  0,    2,    2, 1525,  350,  -762,  -175 }, // flower_bg_clouds_b
    {  1,    2,    2, 1400,  201,  -700,  -100 }, // flower_bg_clouds_a
    {  1,    2,  205, 1390,  525,  -695,  -262 }, // flower_bg_hills
    {  1,    2,  732, 1107,  136,  -554,   -68 }, // flower_bg_sea
    {  0,    2,  668, 1448,  825,  -724,  -412 }, // flower_bg_main
    {  0,    2,  354, 1466,  312,  -733,  -156 }, // flower_bg_fg
    {  0, 1529,    2,  431,  820,  -216,  -410 }, // flower_bg_fg-bush
    { 25,  776,   69,  87,  64,   -26,   -26 }, // mini_flower_petalA_0004
    { 25,  776,   69,  87,  64,   -26,   -26 }, // mini_flower_petalA_0004
    { 25,  861,  209,  86,  64,   -43,   -20 }, // mini_flower_petalA_0005
    { 25,  861,  209,  86,  64,   -43,   -20 }, // mini_flower_petalA_0005
    { 25,  687,    2,  89,  65,   -59,   -21 }, // mini_flower_petalA_0006
    { 25,  687,    2,  89,  65,   -59,   -21 }, // mini_flower_petalA_0006
    { 25,  172,  215,  83,  64,   -71,   -22 }, // mini_flower_petalA_0007
    { 25,  172,  215,  83,  64,   -71,   -22 }, // mini_flower_petalA_0007
    { 25,  776,   69,  87,  64,   -26,   -26 }, // mini_flower_petalA_0004
    { 25,  861,  209,  86,  64,   -43,   -20 }, // mini_flower_petalA_0005
    { 25,  687,    2,  89,  65,   -59,   -21 }, // mini_flower_petalA_0006
    { 25,  172,  215,  83,  64,   -71,   -22 }, // mini_flower_petalA_0007
    { 25,    2,  210,  83,  65,   -78,   -26 }, // mini_flower_petalA_0008
    { 25,  170,  354,  81,  70,   -86,   -35 }, // mini_flower_petalA_0009
    { 25,  170,  354,  81,  70,   -86,   -35 }, // mini_flower_petalA_0009
    { 25,  170,  354,  81,  70,   -86,   -35 }, // mini_flower_petalA_0009
    { 25,  464,   74,  85,  69,   -76,   -29 }, // mini_flower_petalA_0010
    { 25,  274,  145,  84,  63,   -68,   -23 }, // mini_flower_petalA_0011
    { 25,  685,  143,  86,  65,   -54,   -20 }, // mini_flower_petalA_0012
    { 25,  376,   74,  86,  63,   -44,   -21 }, // mini_flower_petalA_0013
    { 25,  359,  285,  81,  73,   -98,   -44 }, // mini_flower_petalB_0001
    { 25,  359,  285,  81,  73,   -98,   -44 }, // mini_flower_petalB_0001
    { 25,  359,  285,  81,  73,   -98,   -44 }, // mini_flower_petalB_0001
    { 25,    2,  277,  82,  73,   -89,   -40 }, // mini_flower_petalB_0002
    { 25,  463,  145,  84,  70,   -82,   -35 }, // mini_flower_petalB_0003
    { 25,  596,   73,  87,  69,   -64,   -28 }, // mini_flower_petalB_0004
    { 25,    2,   72,  92,  66,   -41,   -24 }, // mini_flower_petalB_0005
    { 25,    2,  140,  91,  68,   -18,   -24 }, // mini_flower_petalB_0006
    { 25,    2,    2, 202,  68,  -111,   -27 }, // mini_flower_petalB_0007
    { 25,  170,  281,  82,  71,    13,   -35 }, // mini_flower_petalB_0008
    { 25,  549,  210,  76,  81,    25,   -47 }, // mini_flower_petalB_0009
    { 25,  549,  210,  76,  81,    25,   -47 }, // mini_flower_petalB_0009
    { 25,  549,  210,  76,  81,    25,   -47 }, // mini_flower_petalB_0009
    { 25,    2,  425,  80,  72,    17,   -35 }, // mini_flower_petalB_0010
    { 25,  865,  142,  86,  65,     3,   -24 }, // mini_flower_petalB_0011
    { 25,  376,  139,  85,  68,   -10,   -23 }, // mini_flower_petalB_0012
    { 25,  190,   72,  91,  71,   -40,   -23 }, // mini_flower_petalB_0013
    { 25,  504,    2,  90,  70,   -62,   -26 }, // mini_flower_petalB_0014
    { 25,  869,   68,  87,  72,   -79,   -32 }, // mini_flower_petalB_0015
    { 25,  360,  209,  83,  74,   -87,   -38 }, // mini_flower_petalB_0016
    { 25,  776,  135,  87,  64,   -26,   -26 }, // blue_mini_flower_petalA_0004
    { 25,  869,    2,  88,  64,   -45,   -20 }, // blue_mini_flower_petalA_0005
    { 25,  778,    2,  89,  65,   -59,   -21 }, // blue_mini_flower_petalA_0006
    { 25,  551,  144,  85,  64,   -73,   -22 }, // blue_mini_flower_petalA_0007
    { 25,  776,  135,  87,  64,   -26,   -26 }, // blue_mini_flower_petalA_0004
    { 25,  869,    2,  88,  64,   -45,   -20 }, // blue_mini_flower_petalA_0005
    { 25,  778,    2,  89,  65,   -59,   -21 }, // blue_mini_flower_petalA_0006
    { 25,  551,  144,  85,  64,   -73,   -22 }, // blue_mini_flower_petalA_0007
    { 25,   87,  210,  83,  65,   -78,   -26 }, // blue_mini_flower_petalA_0008
    { 25,   86,  424,  81,  70,   -86,   -35 }, // blue_mini_flower_petalA_0009
    { 25,  254,  286,  81,  73,   -98,   -44 }, // blue_mini_flower_petalB_0001
    { 25,  254,  286,  81,  73,   -98,   -44 }, // blue_mini_flower_petalB_0001
    { 25,  254,  286,  81,  73,   -98,   -44 }, // blue_mini_flower_petalB_0001
    { 25,   86,  277,  82,  73,   -89,   -40 }, // blue_mini_flower_petalB_0002
    { 25,   86,  352,  82,  70,   -82,   -35 }, // blue_mini_flower_petalB_0003
    { 25,  596,    2,  89,  69,   -64,   -28 }, // blue_mini_flower_petalB_0004
    { 25,   96,   72,  92,  66,   -41,   -24 }, // blue_mini_flower_petalB_0005
    { 25,   95,  140,  91,  68,   -18,   -24 }, // blue_mini_flower_petalB_0006
    { 25,  206,    2, 202,  68,  -111,   -27 }, // blue_mini_flower_petalB_0007
    { 25,    2,  352,  82,  71,    13,   -35 }, // blue_mini_flower_petalB_0008
    { 25,  445,  217,  76,  81,    25,   -47 }, // blue_mini_flower_petalB_0009
    { 25,  445,  217,  76,  81,    25,   -47 }, // blue_mini_flower_petalB_0009
    { 25,  445,  217,  76,  81,    25,   -47 }, // blue_mini_flower_petalB_0009
    { 25,  627,  210,  80,  72,    17,   -35 }, // blue_mini_flower_petalB_0010
    { 25,  773,  201,  86,  65,     3,   -24 }, // blue_mini_flower_petalB_0011
    { 25,  188,  145,  84,  68,    -9,   -23 }, // blue_mini_flower_petalB_0012
    { 25,  283,   72,  91,  71,   -40,   -23 }, // blue_mini_flower_petalB_0013
    { 25,  410,    2,  92,  70,   -62,   -26 }, // blue_mini_flower_petalB_0014
    { 25,  687,   69,  87,  72,   -79,   -32 }, // blue_mini_flower_petalB_0015
    { 25,  274,  210,  83,  74,   -87,   -38 }, // blue_mini_flower_petalB_0016
};
#endif

// base de cada grupo de controller (suma el indice de estado del core)
const int FL_BASE_MAN = 0;
const int FL_BASE_MAN_L1 = 30;
const int FL_BASE_MAN_L2 = 33;
const int FL_BASE_BOOM = 35;
const int FL_BASE_BOOM_L1 = 36;
const int FL_BASE_BUL = 37;
const int FL_BASE_CHOMP = 40;
const int FL_BASE_CHOMP_L1 = 43;
const int FL_BASE_CLOUD = 49;
const int FL_BASE_EXPLO = 51;
const int FL_BASE_MINI = 55;
const int FL_BASE_MBUL = 63;
const int FL_BASE_POLLEN = 65;
const int FL_BASE_SEED = 67;
const int FL_BASE_SEED_L1 = 87;
const int FL_BASE_VENUS = 93;
const int FL_BASE_VINE = 104;
const int FL_BASE_VINE_L1 = 109;
