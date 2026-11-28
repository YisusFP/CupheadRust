#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int FLOWER_ATLAS_PAGES = 23;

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
    FLOWER_ANIM_COUNT = 155
};

static const SpriteAnimDef FLOWER_ANIMS[FLOWER_ANIM_COUNT] = {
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
    { 373,  11, 24.0f, true  }, // FL_BUL_2_FLOWERBULLETPOOF
    { 384,   6, 24.0f, true  }, // FL_CHOMP_0_SPROUTSTART
    { 390,   4, 12.0f, true  }, // FL_CHOMP_1_SPROUTEND
    { 394,   0, 24.0f, false }, // FL_CHOMP_2_OFF
    { 394,   0, 24.0f, false }, // FL_CHOMP_L1_0_OFF
    { 394,   0, 24.0f, false }, // FL_CHOMP_L1_1_TRIGGERPLANT
    { 394,   9, 24.0f, true  }, // FL_CHOMP_L1_2_IDLE1
    { 403,  10, 24.0f, true  }, // FL_CHOMP_L1_3_IDLE2
    { 413,  11, 24.0f, true  }, // FL_CHOMP_L1_4_IDLE3
    { 424,   3, 12.0f, true  }, // FL_CHOMP_L1_5_DEATH
    { 427,   0, 24.0f, false }, // FL_CLOUD_0_IDLE
    { 427,   0, 24.0f, true  }, // FL_CLOUD_1_EXPLODING
    { 427,   0, 24.0f, false }, // FL_EXPLO_0_OFF
    { 427,  12, 12.0f, true  }, // FL_EXPLO_1_CHOMPERDEATH
    { 439,  14, 12.0f, true  }, // FL_EXPLO_2_MINIFLOWERDEATH
    { 453,   0, 24.0f, false }, // FL_EXPLO_3_DEATH
    { 453,   5, 24.0f, true  }, // FL_MINI_0_SPROUT
    { 458,   8, 12.0f, true  }, // FL_MINI_1_FLYLOOPRED
    { 466,   8, 12.0f, true  }, // FL_MINI_2_FLYLOOPBLUE
    { 474,  32, 12.0f, true  }, // FL_MINI_3_SHOOTINGLOOPRED
    { 506,  32, 12.0f, true  }, // FL_MINI_4_SHOOTINGLOOPBLUE
    { 538,  20, 12.0f, true  }, // FL_MINI_5_TRANSITIONREDTOBLUE
    { 558,   3, 12.0f, true  }, // FL_MINI_6_DEATH
    { 561,   0, 24.0f, false }, // FL_MINI_7_OFF
    { 561,   4, 24.0f, true  }, // FL_MBUL_0_IDLE
    { 565,   5, 12.0f, true  }, // FL_MBUL_1_DEATH
    { 570,   8, 24.0f, true  }, // FL_POLLEN_0_IDLE
    { 578,   8, 24.0f, true  }, // FL_POLLEN_1_PINKIDLE
    { 586,   0, 24.0f, false }, // FL_SEED_0_SEEDFALLING
    { 586,   4, 24.0f, true  }, // FL_SEED_1_GROUNDBURSTEND
    { 590,   6, 12.0f, true  }, // FL_SEED_2_GROUNDBURSTSTART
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
    { 928,   4, 12.0f, true  }, // FL_SEED_L1_5_GROUNDBURST
    { 932,   6, 24.0f, true  }, // FL_VENUS_0_SPAWN
    { 938,   2, 12.0f, true  }, // FL_VENUS_1_PATHASTART
    { 940,   2, 12.0f, true  }, // FL_VENUS_2_PATHBSTART
    { 942,   5, 24.0f, true  }, // FL_VENUS_3_PATHACHOMP1
    { 947,   5, 12.0f, true  }, // FL_VENUS_4_PATHBCHOMP1
    { 952,  12, 12.0f, true  }, // FL_VENUS_5_DEATH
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
    { 1436,  12, 12.0f, true  }, // FL_X_CHOMP_DEATH_EXPLO
    { 1448,  14, 12.0f, true  }, // FL_X_MINI_DEATH_EXPLO
    { 1462,   5, 12.0f, true  }, // FL_X_MBUL_DEATH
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
};

static const SpriteFrame FLOWER_FRAMES[1525] = {
    { 16, 1669,  620, 298, 550,  -136,  -456 }, // flower_intro_0001
    { 6, 1742, 1450, 295, 552,  -132,  -458 }, // flower_intro_0002
    { 17, 1653,    2, 296, 550,  -133,  -455 }, // flower_intro_0003
    { 15,  474,    2, 514, 621,  -278,  -529 }, // flower_idle_0001
    { 15,  474,    2, 514, 621,  -278,  -529 }, // flower_idle_0001
    { 15,  474,    2, 514, 621,  -278,  -529 }, // flower_idle_0001
    { 15,  474,    2, 514, 621,  -278,  -529 }, // flower_idle_0001
    { 12, 1228,  641, 492, 635,  -287,  -542 }, // flower_idle_0002
    { 11,  355, 1310, 485, 651,  -282,  -559 }, // flower_idle_0003
    { 9, 1484, 1339, 474, 663,  -280,  -572 }, // flower_idle_0004
    { 9,  471, 1369, 455, 677,  -260,  -586 }, // flower_idle_0005
    { 7, 1622,    2, 414, 667,  -237,  -576 }, // flower_idle_0006
    { 10, 1567,    2, 371, 653,  -208,  -563 }, // flower_idle_0007
    { 12,  841,    2, 339, 639,  -188,  -549 }, // flower_idle_0008
    { 12, 1722,  638, 319, 628,  -174,  -537 }, // flower_idle_0009
    { 15, 1455, 1248, 308, 621,  -169,  -530 }, // flower_idle_0010
    { 15, 1455, 1248, 308, 621,  -169,  -530 }, // flower_idle_0010
    { 15, 1455, 1248, 308, 621,  -169,  -530 }, // flower_idle_0010
    { 15, 1455, 1248, 308, 621,  -169,  -530 }, // flower_idle_0010
    { 14,  974,    2, 309, 625,  -158,  -539 }, // flower_idle_0011
    { 12, 1709, 1278, 333, 632,  -161,  -547 }, // flower_idle_0012
    { 11, 1635,    2, 333, 645,  -145,  -559 }, // flower_idle_0013
    { 11,    2,  656, 360, 652,  -152,  -569 }, // flower_idle_0014
    { 12,  442,    2, 397, 644,  -182,  -564 }, // flower_idle_0015
    { 13,  946, 1267, 452, 630,  -208,  -550 }, // flower_idle_0016
    { 13,    2, 1271, 489, 631,  -242,  -541 }, // flower_idle_0017
    { 14,    2, 1262, 508, 627,  -262,  -533 }, // flower_idle_0018
    { 16, 1669,  620, 298, 550,  -136,  -456 }, // flower_intro_0001
    { 16, 1669,  620, 298, 550,  -136,  -456 }, // flower_intro_0001
    { 6, 1742, 1450, 295, 552,  -132,  -458 }, // flower_intro_0002
    { 6, 1742, 1450, 295, 552,  -132,  -458 }, // flower_intro_0002
    { 17, 1653,    2, 296, 550,  -133,  -455 }, // flower_intro_0003
    { 17, 1653,    2, 296, 550,  -133,  -455 }, // flower_intro_0003
    { 22,    2, 1099, 536, 541,  -378,  -444 }, // flower_intro_0004
    { 18, 1105,  610, 302, 517,  -147,  -420 }, // flower_intro_0005
    { 19, 1155, 1197, 317, 500,  -175,  -406 }, // flower_intro_0006
    { 6,  643, 1501, 376, 530,  -245,  -437 }, // flower_intro_0007
    { 21, 1460,  564, 408, 556,  -296,  -483 }, // flower_intro_0008
    { 13,  814,  635, 523, 630,  -351,  -559 }, // flower_intro_0009
    { 8,    2,    2, 757, 682,  -509,  -606 }, // flower_intro_0010
    { 7,    2,  826, 820, 725,  -580,  -627 }, // flower_intro_0011
    { 4, 1143,    2, 823, 715,  -589,  -621 }, // flower_intro_0012
    { 7,  835,    2, 785, 715,  -566,  -624 }, // flower_intro_0013
    { 7,  835,  719, 765, 719,  -539,  -625 }, // flower_intro_0014
    { 4, 1143,    2, 823, 715,  -589,  -621 }, // flower_intro_0012
    { 7,  835,    2, 785, 715,  -566,  -624 }, // flower_intro_0013
    { 7,  835,  719, 765, 719,  -539,  -625 }, // flower_intro_0014
    { 4, 1143,    2, 823, 715,  -589,  -621 }, // flower_intro_0012
    { 7,  835,    2, 785, 715,  -566,  -624 }, // flower_intro_0013
    { 7,  835,  719, 765, 719,  -539,  -625 }, // flower_intro_0014
    { 4, 1143,    2, 823, 715,  -589,  -621 }, // flower_intro_0012
    { 7,  835,    2, 785, 715,  -566,  -624 }, // flower_intro_0013
    { 7,  835,  719, 765, 719,  -539,  -625 }, // flower_intro_0014
    { 4, 1143,    2, 823, 715,  -589,  -621 }, // flower_intro_0012
    { 7,  835,    2, 785, 715,  -566,  -624 }, // flower_intro_0013
    { 7,  835,  719, 765, 719,  -539,  -625 }, // flower_intro_0014
    { 8,  761,    2, 722, 685,  -509,  -605 }, // flower_intro_0015
    { 4, 1076, 1362, 797, 615,  -498,  -532 }, // flower_intro_0016
    { 19,    2,    2, 602, 591,  -265,  -503 }, // flower_intro_0017
    { 20,    2, 1191, 583, 590,  -243,  -500 }, // flower_intro_0018
    { 16,  801,    2, 555, 616,  -242,  -523 }, // flower_intro_0019
    { 16,  548,  622, 537, 617,  -265,  -528 }, // flower_intro_0020
    { 5, 1490,    2, 344, 875,  -163,  -781 }, // flower_phase_one_laser_top_0001
    { 3, 1157,    2, 888, 876,  -654,  -781 }, // flower_phase_one_laser_top_0002
    { 6,    2,    2, 1047, 821,  -772,  -725 }, // flower_phase_one_laser_top_0003
    { 5, 1468,  879, 398, 874,  -107,  -781 }, // flower_phase_one_laser_top_0004
    { 5, 1066,  996, 400, 877,   -95,  -781 }, // flower_phase_one_laser_top_0005
    { 7,    2,    2, 398, 822,   -87,  -725 }, // flower_phase_one_laser_top_0006
    { 2, 1229,    2, 679, 880,  -456,  -781 }, // flower_phase_one_laser_top_0007
    { 5, 1068,    2, 420, 875,  -194,  -781 }, // flower_phase_one_laser_top_0008
    { 0, 1470,  354, 554, 877,  -382,  -781 }, // flower_phase_one_laser_top_0009
    { 1, 1253,  732, 752, 913,  -598,  -818 }, // flower_phase_one_laser_top_0010
    { 4,    2,    2, 1139, 725,  -992,  -630 }, // flower_phase_one_laser_top_0011
    { 3,    2,    2, 1153, 688,  -997,  -593 }, // flower_phase_one_laser_top_0012
    { 3,    2,  692, 1145, 682,  -997,  -588 }, // flower_phase_one_laser_top_0013
    { 2,    2,  822, 1160, 726,  -997,  -632 }, // flower_phase_one_laser_top_0014
    { 6,    2,  825, 1045, 674,  -896,  -569 }, // flower_phase_one_laser_top_0015
    { 6, 1051,  715, 993, 733,  -844,  -629 }, // flower_phase_one_laser_top_0016
    { 9,    2, 1370, 463, 669,  -314,  -574 }, // flower_phase_one_laser_top_0017
    { 11,    2, 1310, 351, 652,  -214,  -561 }, // flower_phase_one_laser_top_0018
    { 6, 1051,    2, 995, 711,  -841,  -621 }, // flower_phase_one_laser_top_0019
    { 14, 1139, 1257, 304, 609,  -141,  -521 }, // flower_phase_one_laser_bottom_0001
    { 2,    2, 1550, 1116, 490,  -871,  -397 }, // flower_phase_one_laser_bottom_0002
    { 22,  540, 1509, 367, 409,   -95,  -317 }, // flower_phase_one_laser_bottom_0003
    { 21,  983, 1134, 446, 419,  -166,  -327 }, // flower_phase_one_laser_bottom_0004
    { 22,  909, 1509, 373, 373,   -85,  -282 }, // flower_phase_one_laser_bottom_0005
    { 21, 1405, 1677, 360, 369,   -81,  -275 }, // flower_phase_one_laser_bottom_0006
    { 20,  587, 1189, 552, 586,  -282,  -495 }, // flower_phase_one_laser_bottom_0007
    { 6, 1240, 1655, 388, 366,  -126,  -272 }, // flower_phase_one_laser_bottom_0008
    { 7,    2, 1553, 585, 438,  -322,  -265 }, // flower_phase_one_laser_bottom_0009
    { 3, 1111, 1497, 727, 450,  -497,  -237 }, // flower_phase_one_laser_bottom_0010
    { 2,    2,    2, 1225, 412, -1018,  -212 }, // flower_phase_one_laser_bottom_0011
    { 1,    2,  732, 1249, 394, -1045,  -228 }, // flower_phase_one_laser_bottom_0012
    { 1,    2, 1128, 1236, 403, -1032,  -232 }, // flower_phase_one_laser_bottom_0013
    { 1,    2, 1533, 1228, 393, -1024,  -205 }, // flower_phase_one_laser_bottom_0014
    { 2,    2,  416, 1173, 404,  -971,  -243 }, // flower_phase_one_laser_bottom_0015
    { 3,    2, 1376, 1107, 522,  -926,  -390 }, // flower_phase_one_laser_bottom_0016
    { 2, 1164,  884, 878, 574,  -740,  -485 }, // flower_phase_one_laser_bottom_0017
    { 20, 1141, 1181, 571, 578,  -412,  -489 }, // flower_phase_one_laser_bottom_0018
    { 17,    2,  617, 612, 612,  -383,  -521 }, // flower_phase_one_laser_bottom_0019
    { 16,    2,    2, 356, 619,  -200,  -538 }, // flower_phase_one_hands_0001
    { 7, 1622,  671, 420, 665,  -227,  -580 }, // flower_phase_one_hands_0002
    { 10,    2,  665, 421, 661,  -233,  -576 }, // flower_phase_one_hands_0003
    { 12,    2,  650, 477, 644,  -255,  -558 }, // flower_phase_one_hands_0004
    { 14, 1285,    2, 510, 624,  -261,  -536 }, // flower_phase_one_hands_0005
    { 16,    2,  623, 544, 618,  -270,  -528 }, // flower_phase_one_hands_0006
    { 19,  599, 1197, 554, 597,  -264,  -504 }, // flower_phase_one_hands_0007
    { 20,  448,    2, 570, 589,  -270,  -487 }, // flower_phase_one_hands_0008
    { 19,  896,  600, 586, 595,  -278,  -492 }, // flower_phase_one_hands_0009
    { 19,    2, 1198, 595, 600,  -285,  -494 }, // flower_phase_one_hands_0010
    { 17,  438,    2, 606, 612,  -295,  -503 }, // flower_phase_one_hands_0012a
    { 17,  616, 1229, 609, 608,  -297,  -499 }, // flower_phase_one_hands_0012b
    { 17, 1046,    2, 605, 611,  -295,  -500 }, // flower_phase_one_hands_0012c
    { 18,    2, 1223, 602, 607,  -295,  -494 }, // flower_phase_one_hands_0013
    { 16, 1087,  620, 580, 615,  -276,  -504 }, // flower_phase_one_hands_0014
    { 13,    2,    2, 551, 633,  -242,  -518 }, // flower_phase_one_hands_0015
    { 10, 1373, 1316, 549, 653,  -242,  -540 }, // flower_phase_one_hands_0016
    { 9,  928, 1369, 554, 674,  -244,  -562 }, // flower_phase_one_hands_0017
    { 10, 1010,    2, 555, 656,  -244,  -547 }, // flower_phase_one_hands_0018
    { 11,    2,    2, 551, 652,  -241,  -541 }, // flower_phase_one_hands_0019
    { 10,    2,    2, 555, 661,  -245,  -549 }, // flower_phase_one_hands_0020
    { 9, 1484,    2, 555, 669,  -240,  -555 }, // flower_phase_one_hands_0021
    { 10,    2,    2, 555, 661,  -245,  -549 }, // flower_phase_one_hands_0020
    { 11, 1065,    2, 568, 647,  -256,  -536 }, // flower_phase_one_hands_0022
    { 13, 1339,  634, 596, 629,  -288,  -519 }, // flower_phase_one_hands_0023
    { 15,    2, 1250, 610, 621,  -300,  -511 }, // flower_phase_one_hands_0024
    { 10, 1284,  660, 536, 654,  -237,  -542 }, // flower_phase_one_hands_0025
    { 12, 1182,    2, 418, 637,  -195,  -528 }, // flower_phase_one_hands_0026
    { 17,    2,    2, 434, 613,  -214,  -511 }, // flower_phase_one_hands_0027
    { 18, 1541, 1215, 469, 601,  -253,  -500 }, // flower_phase_one_hands_0028
    { 18,  519,    2, 522, 606,  -292,  -514 }, // flower_phase_one_hands_0029
    { 15, 1130, 1248, 323, 621,  -171,  -532 }, // flower_phase_one_gatling_0001
    { 16, 1640, 1237, 396, 614,  -231,  -528 }, // flower_phase_one_gatling_0002
    { 19,  606,    2, 504, 591,  -279,  -504 }, // flower_phase_one_gatling_0003
    { 20, 1537,  591, 495, 574,  -233,  -487 }, // flower_phase_one_gatling_0004
    { 19,  437,  595, 457, 600,  -170,  -514 }, // flower_phase_one_gatling_0005
    { 20, 1020,    2, 494, 589,  -170,  -503 }, // flower_phase_one_gatling_0006
    { 22,    2,    2, 508, 547,  -168,  -461 }, // flower_phase_one_gatling_0007
    { 19, 1484,  600, 488, 594,  -160,  -509 }, // flower_phase_one_gatling_0008
    { 19, 1484, 1196, 468, 593,  -149,  -510 }, // flower_phase_one_gatling_0009
    { 21, 1433, 1122, 453, 553,  -131,  -474 }, // flower_phase_one_gatling_0010
    { 20,    2,  597, 443, 592,  -124,  -510 }, // flower_phase_one_gatling_0011
    { 21, 1032,    2, 426, 562,  -102,  -479 }, // flower_phase_one_gatling_0012
    { 19,    2,  595, 433, 601,  -112,  -517 }, // flower_phase_one_gatling_0013
    { 21,  551, 1147, 430, 564,  -105,  -481 }, // flower_phase_one_gatling_0014
    { 20,    2,    2, 444, 593,  -123,  -511 }, // flower_phase_one_gatling_0015
    { 21,  977,  570, 454, 562,  -132,  -478 }, // flower_phase_one_gatling_0016
    { 21,  572,    2, 458, 566,  -129,  -483 }, // flower_phase_one_gatling_0017
    { 22,  484,  551, 482, 536,  -139,  -449 }, // flower_phase_one_gatling_0018
    { 22,  512,    2, 507, 516,  -160,  -430 }, // flower_phase_one_gatling_0019
    { 22,    2,  551, 480, 546,  -156,  -461 }, // flower_phase_one_gatling_0020
    { 21,  515,  579, 460, 566,  -186,  -474 }, // flower_phase_one_gatling_0021
    { 18,  606, 1215, 485, 603,  -254,  -514 }, // flower_phase_one_gatling_0022
    { 15, 1493,  625, 507, 619,  -277,  -529 }, // flower_phase_one_gatling_0023
    { 18, 1483,    2, 427, 605,  -189,  -540 }, // flower_phase2_trans_0004
    { 18, 1093, 1215, 446, 603,  -193,  -543 }, // flower_phase2_trans_0005
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 18, 1093, 1215, 446, 603,  -193,  -543 }, // flower_phase2_trans_0005
    { 17,  616,  616, 426, 611,  -217,  -531 }, // flower_phase2_trans_0001
    { 17, 1587,  615, 445, 606,  -221,  -531 }, // flower_phase2_trans_0002
    { 18, 1483,  609, 397, 604,  -184,  -537 }, // flower_phase2_trans_0003
    { 18, 1483,    2, 427, 605,  -189,  -540 }, // flower_phase2_trans_0004
    { 18, 1483,    2, 427, 605,  -189,  -540 }, // flower_phase2_trans_0004
    { 18, 1093, 1215, 446, 603,  -193,  -543 }, // flower_phase2_trans_0005
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 16, 1124, 1237, 514, 615,  -195,  -554 }, // flower_phase2_trans_0006
    { 17, 1046,  615, 539, 611,  -207,  -552 }, // flower_phase2_trans_0007
    { 18,    2,    2, 515, 609,  -223,  -551 }, // flower_phase2_trans_0008
    { 8,    2, 1414, 667, 610,  -317,  -543 }, // flower_phase2_trans_0009
    { 7,  824, 1440, 665, 597,  -325,  -530 }, // flower_phase2_trans_0010
    { 18,  496,  613, 607, 580,  -304,  -515 }, // flower_phase2_trans_0011
    { 21,    2,    2, 568, 575,  -277,  -507 }, // flower_phase2_trans_0012
    { 17, 1227, 1228, 538, 609,  -263,  -541 }, // flower_phase2_trans_0013
    { 16,  601, 1241, 521, 616,  -245,  -544 }, // flower_phase2_trans_0014
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 14, 1448, 1253, 536, 622,  -222,  -548 }, // flower_phase2_trans_0015
    { 16, 1358,    2, 526, 616,  -253,  -545 }, // flower_phase2_trans_0016
    { 15,  446,  626, 529, 621,  -175,  -543 }, // flower_phase2_trans_0017
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,    2, 1296, 344, 644,  -153,  -548 }, // flower_phase2_trans_0018
    { 8,  671, 1390, 316, 638,  -134,  -548 }, // flower_phase2_trans_0019
    { 13,    2,  637, 329, 632,  -141,  -547 }, // flower_phase2_trans_0020
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,  859,  643, 367, 638,  -158,  -544 }, // flower_phase2_trans_0022
    { 12, 1602,    2, 331, 634,  -142,  -550 }, // flower_phase2_trans_0021
    { 12,  481,  648, 376, 639,  -164,  -536 }, // flower_phase2_trans_0023
    { 12,  859,  643, 367, 638,  -158,  -544 }, // flower_phase2_trans_0022
    { 10,  980, 1321, 391, 656,  -162,  -542 }, // flower_phase2_trans_0025
    { 12,  850, 1289, 386, 638,  -167,  -530 }, // flower_phase2_trans_0024
    { 10,  425,  665, 399, 659,  -161,  -544 }, // flower_phase2_trans_0026
    { 10,  980, 1321, 391, 656,  -162,  -542 }, // flower_phase2_trans_0025
    { 9, 1408,  673, 410, 664,  -156,  -544 }, // flower_phase2_trans_0027
    { 10,  425,  665, 399, 659,  -161,  -544 }, // flower_phase2_trans_0026
    { 10,  980, 1321, 391, 656,  -162,  -542 }, // flower_phase2_trans_0025
    { 9, 1408,  673, 410, 664,  -156,  -544 }, // flower_phase2_trans_0027
    { 10,  425,  665, 399, 659,  -161,  -544 }, // flower_phase2_trans_0026
    { 9, 1042,    2, 425, 664,  -159,  -544 }, // flower_phase2_trans_0028
    { 9, 1408,  673, 410, 664,  -156,  -544 }, // flower_phase2_trans_0027
    { 10,  425,  665, 399, 659,  -161,  -544 }, // flower_phase2_trans_0026
    { 9, 1042,    2, 425, 664,  -159,  -544 }, // flower_phase2_trans_0028
    { 9, 1408,  673, 410, 664,  -156,  -544 }, // flower_phase2_trans_0027
    { 7, 1602, 1338, 438, 664,  -158,  -539 }, // flower_phase2_trans_0029
    { 10,  559,    2, 449, 658,  -159,  -533 }, // flower_phase2_trans_0030
    { 11,  364,  656, 453, 651,  -159,  -525 }, // flower_phase2_idle_0001
    { 11,  842, 1304, 460, 647,  -160,  -514 }, // flower_phase2_idle_0002
    { 11, 1325,  651, 463, 646,  -158,  -506 }, // flower_phase2_idle_0003
    { 11, 1304, 1304, 466, 646,  -157,  -501 }, // flower_phase2_idle_0004
    { 8, 1506, 1401, 466, 645,  -161,  -496 }, // flower_phase2_idle_0005
    { 10,  511, 1326, 467, 657,  -163,  -503 }, // flower_phase2_idle_0006
    { 9,    2,  688, 467, 680,  -171,  -519 }, // flower_phase2_idle_0007
    { 8,  522,  689, 467, 699,  -174,  -535 }, // flower_phase2_idle_0008
    { 8, 1485,    2, 495, 710,  -182,  -547 }, // flower_phase2_idle_0009
    { 1, 1404,    2, 513, 710,  -196,  -550 }, // flower_phase2_idle_0010
    { 8,    2,  686, 518, 708,  -201,  -553 }, // flower_phase2_idle_0011
    { 8,  991,  714, 513, 698,  -195,  -551 }, // flower_phase2_idle_0012
    { 9,    2,    2, 501, 684,  -185,  -542 }, // flower_phase2_idle_0013
    { 8, 1506,  714, 478, 685,  -171,  -539 }, // flower_phase2_idle_0014
    { 9,  471,  688, 470, 679,  -169,  -536 }, // flower_phase2_idle_0015
    { 9,  943,  677, 463, 667,  -163,  -533 }, // flower_phase2_idle_0016
    { 13,  555,    2, 457, 631,  -170,  -485 }, // flower_phase2_death_0001
    { 13, 1014,    2, 479, 630,  -183,  -484 }, // flower_phase2_death_0002
    { 14, 1448,  628, 467, 623,  -173,  -472 }, // flower_phase2_death_0003
    { 15,    2,    2, 470, 622,  -176,  -468 }, // flower_phase2_death_0004
    { 14,  966,  630, 480, 625,  -183,  -466 }, // flower_phase2_death_0005
    { 13, 1400, 1265, 483, 629,  -178,  -467 }, // flower_phase2_death_0006
    { 14,  469,  632, 495, 626,  -184,  -464 }, // flower_phase2_death_0007
    { 13,  333,  637, 479, 631,  -183,  -471 }, // flower_phase2_death_0008
    { 14,  500,    2, 472, 626,  -175,  -476 }, // flower_phase2_death_0009
    { 14,    2,    2, 496, 628,  -164,  -480 }, // flower_phase2_death_0010
    { 14,    2,  632, 465, 628,  -170,  -482 }, // flower_phase2_death_0011
    { 13, 1495,    2, 460, 630,  -163,  -483 }, // flower_phase2_death_0012
    { 0, 1452, 1233, 445, 767,  -159,  -528 }, // flower_phase2_spit_0001
    { 12,    2,    2, 438, 646,  -154,  -522 }, // flower_phase2_spit_0002
    { 15,    2,  626, 442, 622,  -150,  -501 }, // flower_phase2_spit_0003
    { 20, 1516,    2, 451, 587,  -140,  -482 }, // flower_phase2_spit_0004
    { 18,    2,  613, 492, 608,  -141,  -508 }, // flower_phase2_spit_0005
    { 11,  819,  653, 504, 649,  -142,  -552 }, // flower_phase2_spit_0006
    { 11,  555,    2, 508, 649,  -141,  -552 }, // flower_phase2_spit_0007
    { 12,  348, 1296, 500, 642,  -137,  -538 }, // flower_phase2_spit_0008
    { 19, 1155,    2, 509, 596,  -144,  -493 }, // flower_phase2_spit_0009
    { 21,    2,  579, 511, 575,  -149,  -472 }, // flower_phase2_spit_0010
    { 9,  505,    2, 535, 673,  -169,  -455 }, // flower_phase2_spit_0011
    { 21,    2, 1156, 547, 567,  -200,  -452 }, // flower_phase2_spit_0012
    { 20,  447,  597, 576, 590,  -243,  -471 }, // flower_phase2_spit_0013
    { 16,    2, 1243, 597, 617,  -288,  -474 }, // flower_phase2_spit_0014
    { 14,  512, 1260, 625, 567,  -335,  -429 }, // flower_phase2_spit_0015
    { 17,    2, 1231, 612, 530,  -326,  -396 }, // flower_phase2_spit_0016
    { 21, 1460,    2, 537, 560,  -255,  -423 }, // flower_phase2_spit_0017
    { 20, 1025,  593, 510, 586,  -229,  -452 }, // flower_phase2_spit_0018
    { 18, 1043,    2, 438, 606,  -162,  -477 }, // flower_phase2_spit_0019
    { 16,  360,    2, 439, 618,  -159,  -490 }, // flower_phase2_spit_0020
    { 12, 1238, 1278, 469, 635,  -180,  -508 }, // flower_phase2_spit_0021
    { 10,  826,  662, 456, 657,  -162,  -529 }, // flower_phase2_spit_0022
    { 12, 1238, 1278, 469, 635,  -180,  -508 }, // flower_phase2_spit_0021
    { 10,  826,  662, 456, 657,  -162,  -529 }, // flower_phase2_spit_0022
    { 13,  493, 1270, 451, 631,  -207,  -549 }, // flower_blink_0016
    { 8,  989, 1414, 488, 632,  -241,  -540 }, // flower_blink_0017
    { 10,    2, 1328, 507, 659,  -261,  -563 }, // flower_blink_0018
    { 15,  614, 1249, 514, 621,  -278,  -529 }, // flower_blink_0018A
    { 15,  977,  625, 514, 621,  -278,  -529 }, // flower_blink_0018B
    { 15,  990,    2, 514, 621,  -278,  -529 }, // flower_blink_0018C
    { 15, 1506,    2, 514, 621,  -278,  -529 }, // flower_blink_0018D
    { 12,  392, 1940, 114, 102,  -146,   -82 }, // flower_phase2_ground_vine_0001
    { 14, 1827, 1877, 139, 158,  -155,  -137 }, // flower_phase2_ground_vine_0002
    { 17, 1154, 1839, 202, 194,  -231,  -171 }, // flower_phase2_ground_vine_0003
    { 5,  764, 1844, 250, 192,  -274,  -165 }, // flower_phase2_ground_vine_0004
    { 5,  437, 1844, 325, 200,  -347,  -167 }, // flower_phase2_ground_vine_0005
    { 14,  512, 1829, 366, 209,  -384,  -173 }, // flower_phase2_ground_vine_0006
    { 5,    2, 1844, 433, 201,  -451,  -161 }, // flower_phase2_ground_vine_0007
    { 0, 1529,    2, 513, 209,  -541,  -159 }, // flower_phase2_ground_vine_0008
    { 5, 1468, 1755, 577, 226,  -606,  -178 }, // flower_phase2_ground_vine_0009
    { 6,    2, 1655, 639, 220,  -666,  -169 }, // flower_phase2_ground_vine_0010
    { 6, 1049, 1450, 691, 203,  -716,  -152 }, // flower_phase2_ground_vine_0011
    { 1, 1232, 1647, 763, 189,  -789,  -136 }, // flower_phase2_ground_vine_0012
    { 3, 1149, 1036, 816, 176,  -841,  -122 }, // flower_phase2_ground_vine_0013
    { 3, 1149,  880, 841, 154,  -866,   -99 }, // flower_phase2_ground_vine_0014
    { 2, 1120, 1800, 870, 134,  -896,   -80 }, // flower_phase2_ground_vine_0015
    { 2, 1120, 1675, 895, 123,  -920,   -71 }, // flower_phase2_ground_vine_0016
    { 2, 1120, 1550, 908, 123,  -932,   -69 }, // flower_phase2_ground_vine_0017
    { 3, 1111, 1376, 930, 119,  -955,   -70 }, // flower_phase2_ground_vine_0018
    { 4, 1078, 1229, 940, 131,  -967,   -72 }, // flower_phase2_ground_vine_0019
    { 4, 1080, 1106, 944, 121,  -973,   -73 }, // flower_phase2_ground_vine_0020
    { 1, 1088, 1928, 948, 118,  -976,   -71 }, // flower_phase2_ground_vine_0021
    { 4, 1082,  729, 950, 197,  -977,  -140 }, // flower_phase2_ground_vine_0022
    { 4, 1081,  928, 950, 176,  -977,  -125 }, // flower_phase2_ground_vine_0023
    { 12,  508, 1940, 112,  98,   -20,    11 }, // flower_hand_fx_0001
    { 20, 1714, 1471, 181, 297,   -91,  -138 }, // flower_hand_fx_0002
    { 19, 1845,    2, 176, 408,   -87,  -212 }, // flower_hand_fx_0003
    { 19, 1666,    2, 177, 420,   -87,  -217 }, // flower_hand_fx_0004
    { 14, 1797,    2, 184, 430,   -91,  -223 }, // flower_hand_fx_0005
    { 11, 1790, 1092, 177, 437,   -87,  -224 }, // flower_hand_fx_0006
    { 9, 1820,  673, 173, 446,   -85,  -227 }, // flower_hand_fx_0007
    { 7,  589, 1553, 173, 451,   -87,  -230 }, // flower_hand_fx_0008
    { 17, 1767, 1223, 176, 422,   -89,  -212 }, // flower_hand_fx_0009
    { 15, 1765, 1246, 163, 428,   -88,  -213 }, // flower_hand_fx_0010
    { 11, 1772, 1531, 163, 434,   -93,  -219 }, // flower_hand_fx_0011
    { 11, 1790,  649, 141, 441,   -65,  -221 }, // flower_hand_fx_0012
    { 10, 1822,  657, 140, 444,   -64,  -223 }, // flower_hand_fx_0013
    { 2, 1910,    2, 135, 447,   -63,  -225 }, // flower_hand_fx_0014
    { 0, 1899, 1233, 130, 450,   -58,  -226 }, // flower_hand_fx_0015
    { 6,    2, 1501, 170, 118,   -68,   -62 }, // flower_boomerang_0001
    { 0, 1529,  213, 215, 129,  -105,   -79 }, // flower_boomerang_0002
    { 12,  850, 1929, 161, 117,   -98,   -65 }, // flower_boomerang_0003
    { 2, 1120, 1936, 173,  93,   -91,   -52 }, // flower_boomerang_0004
    { 12,    2, 1942, 129,  97,   -66,   -60 }, // flower_boomerang_0005
    { 0, 1746,  213, 201,  94,  -106,   -54 }, // flower_boomerang_0006
    { 5, 1231,  879, 160, 101,   -70,   -64 }, // flower_boomerang_0007
    { 3, 1526, 1214, 180, 122,   -87,   -71 }, // flower_boomerang_0008
    { 6,    2, 1501, 170, 118,   -68,   -62 }, // flower_boomerang_0001
    { 0, 1529,  213, 215, 129,  -105,   -79 }, // flower_boomerang_0002
    { 12,  850, 1929, 161, 117,   -98,   -65 }, // flower_boomerang_0003
    { 2, 1120, 1936, 173,  93,   -91,   -52 }, // flower_boomerang_0004
    { 12,    2, 1942, 129,  97,   -66,   -60 }, // flower_boomerang_0005
    { 0, 1746,  213, 201,  94,  -106,   -54 }, // flower_boomerang_0006
    { 5, 1231,  879, 160, 101,   -70,   -64 }, // flower_boomerang_0007
    { 3, 1526, 1214, 180, 122,   -87,   -71 }, // flower_boomerang_0008
    { 4, 1604, 1979,  72,  64,   -27,   -27 }, // flower_acorn_spin_0001
    { 5, 1508, 1983,  66,  62,   -26,   -29 }, // flower_acorn_spin_0002
    { 10,  980, 1979,  66,  67,   -27,   -30 }, // flower_acorn_spin_0003
    { 5, 1576, 1983,  64,  63,   -24,   -28 }, // flower_acorn_spin_0004
    { 5, 1436, 1983,  70,  63,   -27,   -28 }, // flower_acorn_spin_0005
    { 10, 1815, 1971,  66,  68,   -22,   -27 }, // flower_acorn_spin_0006
    { 10, 1682, 1971,  64,  71,   -24,   -30 }, // flower_acorn_spin_0007
    { 10, 1182, 1979,  64,  65,   -22,   -27 }, // flower_acorn_spin_0008
    { 1,  916, 1997,  92,  42,   -37,   -12 }, // flower_acorn_shoot_0001
    { 4,    2, 1989,  89,  42,   -37,   -13 }, // flower_acorn_shoot_0002
    { 3, 1924, 1989,  92,  40,   -37,   -11 }, // flower_acorn_shoot_0003
    { 3, 1830, 1989,  92,  41,   -36,   -12 }, // flower_acorn_shoot_0004
    { 12,  622, 1940, 103, 106,   -52,   -46 }, // flower_acorn_explode_0001
    { 16, 1196, 1854, 124, 130,   -63,   -58 }, // flower_acorn_explode_0002
    { 15,  848, 1872, 146, 151,   -70,   -68 }, // flower_acorn_explode_0003
    { 14, 1418, 1877, 158, 164,   -76,   -74 }, // flower_acorn_explode_0004
    { 5, 1210, 1875, 160, 171,   -79,   -77 }, // flower_acorn_explode_0005
    { 16,  259, 1862, 168, 177,   -81,   -80 }, // flower_acorn_explode_0006
    { 16, 1063, 1859, 131, 135,   -60,   -57 }, // flower_acorn_explode_0007
    { 15, 1283, 1871, 134, 142,   -59,   -59 }, // flower_acorn_explode_0008
    { 15, 1145, 1871, 136, 145,   -61,   -62 }, // flower_acorn_explode_0009
    { 0, 1088, 1978, 138,  59,   -61,   -63 }, // flower_acorn_explode_0010
    { 2, 2019,  451,  25,  24,   -60,   -63 }, // flower_acorn_explode_0011
    { 2, 1938, 1516,  81,  32,   -39,    21 }, // flower_vine_groundburst_0001
    { 4,  177, 1989,  82,  42,   -40,    11 }, // flower_vine_groundburst_0002
    { 4,   93, 1989,  82,  50,   -40,     3 }, // flower_vine_groundburst_0003
    { 4,  177, 1989,  82,  42,   -40,    11 }, // flower_vine_groundburst_0002
    { 2, 1938, 1516,  81,  32,   -39,    21 }, // flower_vine_groundburst_0001
    { 4,   93, 1989,  82,  50,   -40,     3 }, // flower_vine_groundburst_0003
    { 1, 1010, 1997,  76,  41,   -36,    -4 }, // flower_vine_groundburst_0004
    { 1,  817, 1997,  97,  45,   -45,   -18 }, // flower_vine_groundburst_0005
    { 1,    2, 1997, 118,  49,   -57,   -33 }, // flower_vine_groundburst_0006
    { 0, 1746,  309, 133,  35,   -61,   -22 }, // flower_vine_groundburst_0007
    { 10, 1748, 1971,  65,  69,   -33,   -16 }, // flower_chomper_0001
    { 10, 1454, 1971,  76,  71,   -41,   -21 }, // flower_chomper_0002
    { 2, 1177,  416,  50, 128,   -25,   -84 }, // flower_chomper_0003
    { 1, 1997, 1764,  49, 108,   -26,   -65 }, // flower_chomper_0004
    { 5, 1393,  879,  55, 106,   -28,   -63 }, // flower_chomper_0005
    { 8, 1982,  577,  62, 102,   -31,   -56 }, // flower_chomper_0006
    { 11, 1421, 1952,  61,  86,   -32,   -38 }, // flower_chomper_0007
    { 4, 1525, 1979,  77,  62,   -37,    -8 }, // flower_chomper_0008
    { 10, 1607, 1971,  73,  68,   -34,   -12 }, // flower_chomper_0009
    { 10, 1748, 1971,  65,  69,   -33,   -16 }, // flower_chomper_0001
    { 10, 1454, 1971,  76,  71,   -41,   -21 }, // flower_chomper_0002
    { 2, 1177,  416,  50, 128,   -25,   -84 }, // flower_chomper_0003
    { 1, 1997, 1764,  49, 108,   -26,   -65 }, // flower_chomper_0004
    { 5, 1393,  879,  55, 106,   -28,   -63 }, // flower_chomper_0005
    { 8, 1982,  577,  62, 102,   -31,   -56 }, // flower_chomper_0006
    { 11, 1421, 1952,  61,  86,   -32,   -38 }, // flower_chomper_0007
    { 4, 1525, 1979,  77,  62,   -37,    -8 }, // flower_chomper_0008
    { 10, 1607, 1971,  73,  68,   -34,   -12 }, // flower_chomper_0009
    { 10, 1607, 1971,  73,  68,   -34,   -12 }, // flower_chomper_0009
    { 10, 1748, 1971,  65,  69,   -33,   -16 }, // flower_chomper_0001
    { 10, 1748, 1971,  65,  69,   -33,   -16 }, // flower_chomper_0001
    { 10, 1454, 1971,  76,  71,   -41,   -21 }, // flower_chomper_0002
    { 2, 1177,  416,  50, 128,   -25,   -84 }, // flower_chomper_0003
    { 1, 1997, 1764,  49, 108,   -26,   -65 }, // flower_chomper_0004
    { 5, 1393,  879,  55, 106,   -28,   -63 }, // flower_chomper_0005
    { 8, 1982,  577,  62, 102,   -31,   -56 }, // flower_chomper_0006
    { 11, 1421, 1952,  61,  86,   -32,   -38 }, // flower_chomper_0007
    { 4, 1525, 1979,  77,  62,   -37,    -8 }, // flower_chomper_0008
    { 10, 1607, 1971,  73,  68,   -34,   -12 }, // flower_chomper_0009
    { 10, 1607, 1971,  73,  68,   -34,   -12 }, // flower_chomper_0009
    { 11, 1256, 1953,  77,  89,   -42,   -22 }, // flower_chomper_death_0001
    { 11, 1256, 1953,  77,  89,   -42,   -22 }, // flower_chomper_death_0001
    { 9, 1883, 1210,  70,  86,   -39,   -24 }, // flower_chomper_death_0002
    { 16, 1449, 1854, 123, 121,   -70,   -58 }, // flower_chomper_death_0003
    { 14,  880, 1829, 224, 201,  -109,  -104 }, // flower_chomper_death_0004
    { 17,  573, 1839, 221, 204,  -105,  -105 }, // flower_chomper_death_0005
    { 18,  194, 1832, 176, 200,   -91,  -103 }, // flower_chomper_death_0006
    { 17, 1503, 1839, 194, 201,   -90,  -109 }, // flower_chomper_death_0007
    { 19,  846, 1796, 219, 230,  -107,  -129 }, // flower_chomper_death_0008
    { 19,  276, 1800, 230, 240,  -107,  -131 }, // flower_chomper_death_0009
    { 20,    2, 1783, 247, 262,  -119,  -144 }, // flower_chomper_death_0010
    { 20,  755, 1777, 257, 265,  -123,  -143 }, // flower_chomper_death_0011
    { 21,  566, 1713, 276, 277,  -127,  -148 }, // flower_chomper_death_0012
    { 21,    2, 1725, 282, 286,  -130,  -152 }, // flower_chomper_death_0013
    { 20, 1141, 1761, 285, 284,  -130,  -147 }, // flower_chomper_death_0014
    { 12, 1907, 1912, 134, 133,   -64,   -72 }, // mini_flower_death_0003
    { 20, 1678, 1770, 244, 276,  -123,  -142 }, // mini_flower_death_0004
    { 19, 1155, 1699, 296, 321,  -139,  -178 }, // mini_flower_death_0005
    { 22,  948, 1089, 341, 370,  -171,  -195 }, // mini_flower_death_0006
    { 22,    2, 1642, 377, 397,  -188,  -205 }, // mini_flower_death_0007
    { 22,  540, 1089, 406, 418,  -202,  -213 }, // mini_flower_death_0008
    { 21,  983, 1555, 420, 435,  -215,  -219 }, // mini_flower_death_0009
    { 18,    2, 1832, 190, 201,   -92,   -96 }, // mini_flower_death_0010
    { 18,  728, 1820, 172, 197,   -88,   -93 }, // mini_flower_death_0011
    { 4, 1875, 1853, 156, 188,   -82,   -83 }, // mini_flower_death_0012
    { 5, 1016, 1875, 192, 164,   -82,   -70 }, // mini_flower_death_0013
    { 15,  540, 1873, 152, 137,   -80,   -66 }, // mini_flower_death_0014
    { 16,  801, 1859, 134, 138,   -76,   -76 }, // mini_flower_death_0015
    { 16, 1322, 1854, 125, 115,   -70,   -56 }, // mini_flower_death_0016
    { 1, 2007, 1213,  38,  30,   -16,    -1 }, // flower_mini_intro_0001
    { 4,  650, 1989,  60,  38,   -26,   -12 }, // flower_mini_intro_0002
    { 2, 1959, 1991,  82,  51,   -36,   -25 }, // flower_mini_intro_0003
    { 4, 1173, 1979, 101,  63,   -48,   -37 }, // flower_mini_intro_0004
    { 2, 1723, 1460, 106,  66,   -51,   -42 }, // flower_mini_intro_0005
    { 2, 1506, 1460, 107,  70,   -51,   -39 }, // flower_mini_fly_0001
    { 1, 1353, 1838, 118,  67,   -57,   -43 }, // flower_mini_fly_0002
    { 10, 1924, 1895, 122, 108,   -58,   -82 }, // flower_mini_fly_0003
    { 1, 1710, 1838, 115,  68,   -57,   -44 }, // flower_mini_fly_0004
    { 1, 1592, 1838, 116,  64,   -57,   -41 }, // flower_mini_fly_0005
    { 2, 1279, 1460, 112,  70,   -56,   -44 }, // flower_mini_fly_0006
    { 2, 1831, 1460, 105,  81,   -51,   -48 }, // flower_mini_fly_0007
    { 11,  107, 1964, 100,  80,   -48,   -47 }, // flower_mini_fly_0008
    { 2, 1615, 1460, 106,  71,   -50,   -39 }, // blue_flower_mini_fly_0001
    { 1, 1473, 1838, 117,  68,   -56,   -43 }, // blue_flower_mini_fly_0002
    { 16, 1574, 1854, 121, 109,   -57,   -82 }, // blue_flower_mini_fly_0003
    { 2, 1164, 1460, 113,  69,   -56,   -44 }, // blue_flower_mini_fly_0004
    { 1, 1827, 1838, 115,  65,   -56,   -41 }, // blue_flower_mini_fly_0005
    { 2, 1393, 1460, 111,  71,   -55,   -44 }, // blue_flower_mini_fly_0006
    { 11,    2, 1964, 103,  82,   -50,   -48 }, // blue_flower_mini_fly_0007
    { 11,  209, 1964,  99,  81,   -47,   -47 }, // blue_flower_mini_fly_0008
    { 11,  953, 1953, 106,  90,   -51,   -53 }, // flower_mini_shoot_0001
    { 12,  133, 1942, 128,  99,   -61,   -64 }, // flower_mini_shoot_0002
    { 12, 1013, 1929, 148, 110,   -73,   -68 }, // flower_mini_shoot_0003
    { 3, 1708, 1214, 170, 127,   -83,   -77 }, // flower_mini_shoot_0004
    { 12, 1573, 1915, 165, 125,   -79,   -74 }, // flower_mini_shoot_0005
    { 6,    2, 1877, 167, 128,   -78,   -75 }, // flower_mini_shoot_0006
    { 13,  831, 1903, 162, 129,   -77,   -77 }, // flower_mini_shoot_0007
    { 13,  501, 1903, 163, 128,   -78,   -75 }, // flower_mini_shoot_0008
    { 13, 1158, 1899, 160, 130,   -76,   -74 }, // flower_mini_shoot_0009
    { 12, 1406, 1915, 165, 131,   -82,   -69 }, // flower_mini_shoot_0010
    { 6,  171, 1877, 166, 151,   -83,   -93 }, // flower_mini_shoot_0011
    { 14,  162, 1891, 156, 154,   -74,   -88 }, // flower_mini_shoot_0012
    { 15,  694, 1872, 152, 134,   -70,   -79 }, // flower_mini_shoot_0013
    { 16,  429, 1862, 139, 135,   -68,   -79 }, // flower_mini_shoot_0014
    { 13, 1479, 1896, 156, 133,   -75,   -76 }, // flower_mini_shoot_0015
    { 13,  169, 1904, 164, 136,   -76,   -76 }, // flower_mini_shoot_0016
    { 15,  230, 1873, 153, 134,   -74,   -71 }, // flower_mini_shoot_0017
    { 12, 1406, 1915, 165, 131,   -82,   -69 }, // flower_mini_shoot_0010
    { 6,  171, 1877, 166, 151,   -83,   -93 }, // flower_mini_shoot_0011
    { 14,  162, 1891, 156, 154,   -74,   -88 }, // flower_mini_shoot_0012
    { 15,  694, 1872, 152, 134,   -70,   -79 }, // flower_mini_shoot_0013
    { 16,  429, 1862, 139, 135,   -68,   -79 }, // flower_mini_shoot_0014
    { 13, 1479, 1896, 156, 133,   -75,   -76 }, // flower_mini_shoot_0015
    { 13,  169, 1904, 164, 136,   -76,   -76 }, // flower_mini_shoot_0016
    { 15,  230, 1873, 153, 134,   -74,   -71 }, // flower_mini_shoot_0017
    { 13,  501, 1903, 163, 128,   -78,   -75 }, // flower_mini_shoot_0008
    { 13,  831, 1903, 162, 129,   -77,   -77 }, // flower_mini_shoot_0007
    { 6,    2, 1877, 167, 128,   -78,   -75 }, // flower_mini_shoot_0006
    { 3, 1708, 1214, 170, 127,   -83,   -77 }, // flower_mini_shoot_0004
    { 12, 1013, 1929, 148, 110,   -73,   -68 }, // flower_mini_shoot_0003
    { 12,  133, 1942, 128,  99,   -61,   -64 }, // flower_mini_shoot_0002
    { 11,  953, 1953, 106,  90,   -51,   -53 }, // flower_mini_shoot_0001
    { 11, 1061, 1953, 105,  91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    { 12,  263, 1942, 127, 100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 15,  996, 1872, 147, 111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    { 6,  174, 1501, 169, 128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 12, 1740, 1912, 165, 125,   -79,   -74 }, // blue_flower_mini_shoot_0005
    { 12, 1238, 1915, 166, 128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 13,  666, 1903, 163, 128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 13,  335, 1904, 164, 127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 13,  995, 1899, 161, 128,   -76,   -73 }, // blue_flower_mini_shoot_0009
    { 6,  339, 1877, 166, 130,   -82,   -69 }, // blue_flower_mini_shoot_0010
    { 6,  345, 1501, 167, 150,   -83,   -93 }, // blue_flower_mini_shoot_0011
    { 14,    2, 1891, 158, 154,   -74,   -88 }, // blue_flower_mini_shoot_0012
    { 15,  385, 1873, 153, 133,   -70,   -79 }, // blue_flower_mini_shoot_0013
    { 15, 1419, 1871, 140, 133,   -68,   -78 }, // blue_flower_mini_shoot_0014
    { 13, 1320, 1899, 157, 132,   -75,   -76 }, // blue_flower_mini_shoot_0015
    { 13,    2, 1904, 165, 135,   -76,   -76 }, // blue_flower_mini_shoot_0016
    { 13, 1637, 1896, 154, 133,   -74,   -71 }, // blue_flower_mini_shoot_0017
    { 6,  339, 1877, 166, 130,   -82,   -69 }, // blue_flower_mini_shoot_0010
    { 6,  345, 1501, 167, 150,   -83,   -93 }, // blue_flower_mini_shoot_0011
    { 14,    2, 1891, 158, 154,   -74,   -88 }, // blue_flower_mini_shoot_0012
    { 15,  385, 1873, 153, 133,   -70,   -79 }, // blue_flower_mini_shoot_0013
    { 15, 1419, 1871, 140, 133,   -68,   -78 }, // blue_flower_mini_shoot_0014
    { 13, 1320, 1899, 157, 132,   -75,   -76 }, // blue_flower_mini_shoot_0015
    { 13,    2, 1904, 165, 135,   -76,   -76 }, // blue_flower_mini_shoot_0016
    { 13, 1637, 1896, 154, 133,   -74,   -71 }, // blue_flower_mini_shoot_0017
    { 13,  335, 1904, 164, 127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 13,  666, 1903, 163, 128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 12, 1238, 1915, 166, 128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 6,  174, 1501, 169, 128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 15,  996, 1872, 147, 111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    { 12,  263, 1942, 127, 100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 11, 1061, 1953, 105,  91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    { 15,  996, 1872, 147, 111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    { 12, 1238, 1915, 166, 128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 13,  335, 1904, 164, 127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 3, 1149, 1214, 187, 154,   -89,   -94 }, // blue_flower_mini_oh_0001
    { 16,  601, 1859, 198, 187,   -95,  -128 }, // blue_flower_mini_oh_0002
    { 17,  796, 1839, 185, 206,   -88,  -147 }, // blue_flower_mini_oh_0003
    { 17,  796, 1839, 185, 206,   -88,  -147 }, // blue_flower_mini_oh_0003
    { 17,  983, 1839, 169, 203,   -80,  -145 }, // blue_flower_mini_oh_0004
    { 18,  372, 1832, 155, 198,   -75,  -144 }, // blue_flower_mini_oh_0005
    { 18,  372, 1832, 155, 198,   -75,  -144 }, // blue_flower_mini_oh_0005
    { 17,  983, 1839, 169, 203,   -80,  -145 }, // blue_flower_mini_oh_0004
    { 16,  601, 1859, 198, 187,   -95,  -128 }, // blue_flower_mini_oh_0002
    { 3, 1149, 1214, 187, 154,   -89,   -94 }, // blue_flower_mini_oh_0001
    { 13,  335, 1904, 164, 127,   -78,   -75 }, // blue_flower_mini_shoot_0008
    { 13,  666, 1903, 163, 128,   -77,   -77 }, // blue_flower_mini_shoot_0007
    { 12, 1238, 1915, 166, 128,   -78,   -75 }, // blue_flower_mini_shoot_0006
    { 6,  174, 1501, 169, 128,   -82,   -77 }, // blue_flower_mini_shoot_0004
    { 15,  996, 1872, 147, 111,   -72,   -68 }, // blue_flower_mini_shoot_0003
    { 12,  263, 1942, 127, 100,   -60,   -64 }, // blue_flower_mini_shoot_0002
    { 11, 1061, 1953, 105,  91,   -50,   -53 }, // blue_flower_mini_shoot_0001
    { 3, 1338, 1214, 186, 141,   -91,   -66 }, // mini_flower_death_0001
    { 3, 1338, 1214, 186, 141,   -91,   -66 }, // mini_flower_death_0001
    { 14, 1106, 1868, 197, 175,   -98,   -89 }, // mini_flower_death_0002
    { 1, 2007,  904,  35,  53,   -18,   -31 }, // flower_mini_pink_bullet_0001
    { 1, 2007,  724,  35,  64,   -18,   -42 }, // flower_mini_pink_bullet_0002
    { 1, 2007,  849,  36,  53,   -18,   -33 }, // flower_mini_pink_bullet_0003
    { 1, 2007,  790,  35,  57,   -17,   -37 }, // flower_mini_pink_bullet_0004
    { 8, 1974, 1965,  67,  71,   -35,   -35 }, // flower_mini_pink_bullet_death_0001
    { 11, 1168, 1953,  86,  89,   -42,   -45 }, // flower_mini_pink_bullet_death_0002
    { 10, 1822, 1103,  96, 101,   -47,   -51 }, // flower_mini_pink_bullet_death_0003
    { 16, 1697, 1853, 110, 107,   -53,   -55 }, // flower_mini_pink_bullet_death_0004
    { 12,  727, 1940, 106, 103,   -53,   -50 }, // flower_mini_pink_bullet_death_0005
    { 10,  569, 1985,  59,  60,   -29,   -31 }, // flower_puffball_0001
    { 11, 1970,  535,  56,  58,   -28,   -31 }, // flower_puffball_0002
    { 10,    2, 1989,  54,  57,   -26,   -29 }, // flower_puffball_0003
    { 15, 1053, 1985,  52,  55,   -26,   -28 }, // flower_puffball_0004
    { 7,  282, 1993,  50,  53,   -25,   -27 }, // flower_puffball_0005
    { 15, 1053, 1985,  52,  55,   -26,   -28 }, // flower_puffball_0004
    { 10,    2, 1989,  54,  57,   -26,   -29 }, // flower_puffball_0003
    { 11, 1970,  535,  56,  58,   -28,   -31 }, // flower_puffball_0002
    { 10,  630, 1985,  60,  59,   -31,   -30 }, // pink_flower_puffball_0001
    { 4,  833, 1989,  57,  57,   -30,   -30 }, // pink_flower_puffball_0002
    { 15,  996, 1985,  55,  56,   -28,   -28 }, // pink_flower_puffball_0003
    { 15, 1703, 1871,  53,  54,   -28,   -27 }, // pink_flower_puffball_0004
    { 7,  389, 1993,  51,  52,   -27,   -26 }, // pink_flower_puffball_0005
    { 15, 1703, 1871,  53,  54,   -28,   -27 }, // pink_flower_puffball_0004
    { 15,  996, 1985,  55,  56,   -28,   -28 }, // pink_flower_puffball_0003
    { 4,  833, 1989,  57,  57,   -30,   -30 }, // pink_flower_puffball_0002
    { 1, 1010, 1997,  76,  41,   -36,    -4 }, // flower_vine_groundburst_0004
    { 1,  817, 1997,  97,  45,   -45,   -18 }, // flower_vine_groundburst_0005
    { 1,    2, 1997, 118,  49,   -57,   -33 }, // flower_vine_groundburst_0006
    { 0, 1746,  309, 133,  35,   -61,   -22 }, // flower_vine_groundburst_0007
    { 2, 1938, 1516,  81,  32,   -39,    21 }, // flower_vine_groundburst_0001
    { 4,  177, 1989,  82,  42,   -40,    11 }, // flower_vine_groundburst_0002
    { 4,   93, 1989,  82,  50,   -40,     3 }, // flower_vine_groundburst_0003
    { 4,  177, 1989,  82,  42,   -40,    11 }, // flower_vine_groundburst_0002
    { 2, 1938, 1516,  81,  32,   -39,    21 }, // flower_vine_groundburst_0001
    { 4,   93, 1989,  82,  50,   -40,     3 }, // flower_vine_groundburst_0003
    { 8, 1986, 1199,  47,  62,   -28,   -30 }, // a_pod_one_0001
    { 8, 1986, 1199,  47,  62,   -28,   -30 }, // a_pod_one_0001
    { 2, 1177,  812,  47,  63,   -28,   -31 }, // a_pod_one_0002
    { 4, 1822, 1979,  47,  63,   -27,   -31 }, // a_pod_one_0003
    { 2, 1177,  617,  48,  63,   -27,   -31 }, // a_pod_one_0004
    { 8, 1986, 1263,  47,  62,   -25,   -31 }, // a_pod_one_0005
    { 8, 1986,  815,  48,  62,   -25,   -31 }, // a_pod_one_0006
    { 8, 1986,  879,  48,  62,   -23,   -31 }, // a_pod_one_0007
    { 9, 1995,  865,  47,  61,   -22,   -32 }, // a_pod_one_0008
    { 9, 1995, 1054,  47,  60,   -22,   -31 }, // a_pod_one_0009
    { 10,  907, 1985,  46,  60,   -20,   -31 }, // a_pod_one_0010
    { 11, 1838, 1982,  47,  59,   -20,   -31 }, // a_pod_one_0011
    { 11, 1838, 1982,  47,  59,   -20,   -31 }, // a_pod_one_0011
    { 10,  907, 1985,  46,  60,   -20,   -31 }, // a_pod_one_0010
    { 9, 1995, 1054,  47,  60,   -22,   -31 }, // a_pod_one_0009
    { 9, 1995,  865,  47,  61,   -22,   -32 }, // a_pod_one_0008
    { 8, 1986,  879,  48,  62,   -23,   -31 }, // a_pod_one_0007
    { 8, 1986,  815,  48,  62,   -25,   -31 }, // a_pod_one_0006
    { 8, 1986, 1263,  47,  62,   -25,   -31 }, // a_pod_one_0005
    { 2, 1177,  617,  48,  63,   -27,   -31 }, // a_pod_one_0004
    { 4, 1822, 1979,  47,  63,   -27,   -31 }, // a_pod_one_0003
    { 2, 1177,  812,  47,  63,   -28,   -31 }, // a_pod_one_0002
    { 10,   58, 1989,  45,  57,   -18,   -31 }, // a_pod_two_0001
    { 10,   58, 1989,  45,  57,   -18,   -31 }, // a_pod_two_0001
    { 10,  105, 1989,  45,  57,   -17,   -31 }, // a_pod_two_0002
    { 12, 1163, 1929,  45,  58,   -19,   -31 }, // a_pod_two_0003
    { 13, 1793, 1896,  45,  58,   -19,   -31 }, // a_pod_two_0004
    { 10, 1248, 1979,  46,  60,   -20,   -32 }, // a_pod_two_0005
    { 7, 1555, 1838,  44,  60,   -19,   -30 }, // a_pod_two_0006
    { 11, 1985, 1982,  45,  59,   -21,   -30 }, // a_pod_two_0007
    { 11,  404, 1963,  44,  59,   -21,   -30 }, // a_pod_two_0008
    { 11,  450, 1963,  44,  59,   -22,   -29 }, // a_pod_two_0009
    { 14, 1986, 1249,  44,  58,   -23,   -29 }, // a_pod_two_0010
    { 13, 1793, 1956,  45,  58,   -24,   -28 }, // a_pod_two_0011
    { 13, 1793, 1956,  45,  58,   -24,   -28 }, // a_pod_two_0011
    { 14, 1986, 1249,  44,  58,   -23,   -29 }, // a_pod_two_0010
    { 11,  450, 1963,  44,  59,   -22,   -29 }, // a_pod_two_0009
    { 11,  404, 1963,  44,  59,   -21,   -30 }, // a_pod_two_0008
    { 11, 1985, 1982,  45,  59,   -21,   -30 }, // a_pod_two_0007
    { 7, 1555, 1838,  44,  60,   -19,   -30 }, // a_pod_two_0006
    { 10, 1248, 1979,  46,  60,   -20,   -32 }, // a_pod_two_0005
    { 13, 1793, 1896,  45,  58,   -19,   -31 }, // a_pod_two_0004
    { 12, 1163, 1929,  45,  58,   -19,   -31 }, // a_pod_two_0003
    { 10,  105, 1989,  45,  57,   -17,   -31 }, // a_pod_two_0002
    { 10,  340, 1989,  44,  57,   -17,   -29 }, // a_pod_three_0001
    { 10,  340, 1989,  44,  57,   -17,   -29 }, // a_pod_three_0001
    { 15, 2002,  861,  44,  56,   -17,   -29 }, // a_pod_three_0002
    { 13, 1840, 1896,  43,  58,   -17,   -29 }, // a_pod_three_0003
    { 11,  680, 1963,  43,  59,   -17,   -30 }, // a_pod_three_0004
    { 13, 1840, 1956,  43,  58,   -19,   -29 }, // a_pod_three_0005
    { 14, 1986, 1429,  43,  58,   -19,   -29 }, // a_pod_three_0006
    { 14, 1986, 1489,  43,  58,   -20,   -29 }, // a_pod_three_0007
    { 14, 1983,  122,  42,  58,   -21,   -29 }, // a_pod_three_0008
    { 12, 1163, 1989,  43,  57,   -22,   -28 }, // a_pod_three_0009
    { 14, 1983,  302,  43,  57,   -24,   -28 }, // a_pod_three_0010
    { 14, 1983,  361,  43,  57,   -23,   -28 }, // a_pod_three_0011
    { 14, 1983,  361,  43,  57,   -23,   -28 }, // a_pod_three_0011
    { 14, 1983,  302,  43,  57,   -24,   -28 }, // a_pod_three_0010
    { 12, 1163, 1989,  43,  57,   -22,   -28 }, // a_pod_three_0009
    { 14, 1983,  122,  42,  58,   -21,   -29 }, // a_pod_three_0008
    { 14, 1986, 1489,  43,  58,   -20,   -29 }, // a_pod_three_0007
    { 14, 1986, 1429,  43,  58,   -19,   -29 }, // a_pod_three_0006
    { 13, 1840, 1956,  43,  58,   -19,   -29 }, // a_pod_three_0005
    { 11,  680, 1963,  43,  59,   -17,   -30 }, // a_pod_three_0004
    { 13, 1840, 1896,  43,  58,   -17,   -29 }, // a_pod_three_0003
    { 15, 2002,  861,  44,  56,   -17,   -29 }, // a_pod_three_0002
    { 8, 1986, 1327,  47,  62,   -28,   -30 }, // b_pod_one_0001
    { 8, 1986, 1327,  47,  62,   -28,   -30 }, // b_pod_one_0001
    { 5, 1642, 1983,  47,  63,   -28,   -31 }, // b_pod_one_0002
    { 5, 1691, 1983,  47,  63,   -27,   -31 }, // b_pod_one_0003
    { 2, 1177,  682,  48,  63,   -27,   -31 }, // b_pod_one_0004
    { 9, 1995,  673,  47,  62,   -25,   -31 }, // b_pod_one_0005
    { 8, 1986,  943,  48,  62,   -25,   -31 }, // b_pod_one_0006
    { 8, 1986, 1007,  48,  62,   -23,   -31 }, // b_pod_one_0007
    { 9, 1995,  928,  47,  61,   -22,   -32 }, // b_pod_one_0008
    { 10,  809, 1985,  47,  60,   -22,   -31 }, // b_pod_one_0009
    { 10, 1296, 1979,  46,  60,   -20,   -31 }, // b_pod_one_0010
    { 11, 1887, 1967,  47,  59,   -20,   -31 }, // b_pod_one_0011
    { 11, 1887, 1967,  47,  59,   -20,   -31 }, // b_pod_one_0011
    { 10, 1296, 1979,  46,  60,   -20,   -31 }, // b_pod_one_0010
    { 10,  809, 1985,  47,  60,   -22,   -31 }, // b_pod_one_0009
    { 9, 1995,  928,  47,  61,   -22,   -32 }, // b_pod_one_0008
    { 8, 1986, 1007,  48,  62,   -23,   -31 }, // b_pod_one_0007
    { 8, 1986,  943,  48,  62,   -25,   -31 }, // b_pod_one_0006
    { 9, 1995,  673,  47,  62,   -25,   -31 }, // b_pod_one_0005
    { 2, 1177,  682,  48,  63,   -27,   -31 }, // b_pod_one_0004
    { 5, 1691, 1983,  47,  63,   -27,   -31 }, // b_pod_one_0003
    { 5, 1642, 1983,  47,  63,   -28,   -31 }, // b_pod_one_0002
    { 10,  152, 1989,  45,  57,   -18,   -31 }, // b_pod_two_0001
    { 10,  152, 1989,  45,  57,   -18,   -31 }, // b_pod_two_0001
    { 10,  199, 1989,  45,  57,   -17,   -31 }, // b_pod_two_0002
    { 13, 1937, 1056,  45,  58,   -19,   -31 }, // b_pod_two_0003
    { 13, 1984, 1056,  45,  58,   -19,   -31 }, // b_pod_two_0004
    { 11, 1648, 1982,  46,  60,   -20,   -32 }, // b_pod_two_0005
    { 7, 1555, 1900,  44,  60,   -19,   -30 }, // b_pod_two_0006
    { 11,  310, 1964,  45,  59,   -21,   -30 }, // b_pod_two_0007
    { 11,  496, 1963,  44,  59,   -21,   -30 }, // b_pod_two_0008
    { 11,  542, 1963,  44,  59,   -22,   -29 }, // b_pod_two_0009
    { 14, 1986, 1309,  44,  58,   -23,   -29 }, // b_pod_two_0010
    { 13, 1937, 1116,  45,  58,   -24,   -28 }, // b_pod_two_0011
    { 13, 1937, 1116,  45,  58,   -24,   -28 }, // b_pod_two_0011
    { 14, 1986, 1309,  44,  58,   -23,   -29 }, // b_pod_two_0010
    { 11,  542, 1963,  44,  59,   -22,   -29 }, // b_pod_two_0009
    { 11,  496, 1963,  44,  59,   -21,   -30 }, // b_pod_two_0008
    { 11,  310, 1964,  45,  59,   -21,   -30 }, // b_pod_two_0007
    { 7, 1555, 1900,  44,  60,   -19,   -30 }, // b_pod_two_0006
    { 11, 1648, 1982,  46,  60,   -20,   -32 }, // b_pod_two_0005
    { 13, 1984, 1056,  45,  58,   -19,   -31 }, // b_pod_two_0004
    { 13, 1937, 1056,  45,  58,   -19,   -31 }, // b_pod_two_0003
    { 10,  199, 1989,  45,  57,   -17,   -31 }, // b_pod_two_0002
    { 10,  386, 1989,  44,  57,   -17,   -29 }, // b_pod_three_0001
    { 10,  386, 1989,  44,  57,   -17,   -29 }, // b_pod_three_0001
    { 15, 2002,  919,  44,  56,   -17,   -29 }, // b_pod_three_0002
    { 14, 1986, 1549,  43,  58,   -17,   -29 }, // b_pod_three_0003
    { 11,  725, 1963,  43,  59,   -17,   -30 }, // b_pod_three_0004
    { 14, 1986, 1609,  43,  58,   -19,   -29 }, // b_pod_three_0005
    { 14, 1986, 1669,  43,  58,   -19,   -29 }, // b_pod_three_0006
    { 14, 1986, 1729,  43,  58,   -20,   -29 }, // b_pod_three_0007
    { 14, 1983,  182,  42,  58,   -21,   -29 }, // b_pod_three_0008
    { 14, 1968, 1909,  43,  57,   -22,   -28 }, // b_pod_three_0009
    { 14, 1968, 1968,  43,  57,   -24,   -28 }, // b_pod_three_0010
    { 15, 2002,  625,  43,  57,   -23,   -28 }, // b_pod_three_0011
    { 15, 2002,  625,  43,  57,   -23,   -28 }, // b_pod_three_0011
    { 14, 1968, 1968,  43,  57,   -24,   -28 }, // b_pod_three_0010
    { 14, 1968, 1909,  43,  57,   -22,   -28 }, // b_pod_three_0009
    { 14, 1983,  182,  42,  58,   -21,   -29 }, // b_pod_three_0008
    { 14, 1986, 1729,  43,  58,   -20,   -29 }, // b_pod_three_0007
    { 14, 1986, 1669,  43,  58,   -19,   -29 }, // b_pod_three_0006
    { 14, 1986, 1609,  43,  58,   -19,   -29 }, // b_pod_three_0005
    { 11,  725, 1963,  43,  59,   -17,   -30 }, // b_pod_three_0004
    { 14, 1986, 1549,  43,  58,   -17,   -29 }, // b_pod_three_0003
    { 15, 2002,  919,  44,  56,   -17,   -29 }, // b_pod_three_0002
    { 9, 1995,  737,  47,  62,   -28,   -30 }, // c_pod_one_0001
    { 9, 1995,  737,  47,  62,   -28,   -30 }, // c_pod_one_0001
    { 5, 1740, 1983,  47,  63,   -28,   -31 }, // c_pod_one_0002
    { 5, 1789, 1983,  47,  63,   -27,   -31 }, // c_pod_one_0003
    { 2, 1177,  747,  48,  63,   -27,   -31 }, // c_pod_one_0004
    { 9, 1995,  801,  47,  62,   -25,   -31 }, // c_pod_one_0005
    { 8, 1986, 1071,  48,  62,   -25,   -31 }, // c_pod_one_0006
    { 8, 1986, 1135,  48,  62,   -23,   -31 }, // c_pod_one_0007
    { 9, 1995,  991,  47,  61,   -22,   -32 }, // c_pod_one_0008
    { 10,  858, 1985,  47,  60,   -22,   -31 }, // c_pod_one_0009
    { 11, 1696, 1982,  46,  60,   -20,   -31 }, // c_pod_one_0010
    { 11, 1936, 1982,  47,  59,   -20,   -31 }, // c_pod_one_0011
    { 11, 1936, 1982,  47,  59,   -20,   -31 }, // c_pod_one_0011
    { 11, 1696, 1982,  46,  60,   -20,   -31 }, // c_pod_one_0010
    { 10,  858, 1985,  47,  60,   -22,   -31 }, // c_pod_one_0009
    { 9, 1995,  991,  47,  61,   -22,   -32 }, // c_pod_one_0008
    { 8, 1986, 1135,  48,  62,   -23,   -31 }, // c_pod_one_0007
    { 8, 1986, 1071,  48,  62,   -25,   -31 }, // c_pod_one_0006
    { 9, 1995,  801,  47,  62,   -25,   -31 }, // c_pod_one_0005
    { 2, 1177,  747,  48,  63,   -27,   -31 }, // c_pod_one_0004
    { 5, 1789, 1983,  47,  63,   -27,   -31 }, // c_pod_one_0003
    { 5, 1740, 1983,  47,  63,   -28,   -31 }, // c_pod_one_0002
    { 10,  246, 1989,  45,  57,   -18,   -31 }, // c_pod_two_0001
    { 10,  246, 1989,  45,  57,   -18,   -31 }, // c_pod_two_0001
    { 10,  293, 1989,  45,  57,   -17,   -31 }, // c_pod_two_0002
    { 13, 1984, 1116,  45,  58,   -19,   -31 }, // c_pod_two_0003
    { 13, 1937, 1176,  45,  58,   -19,   -31 }, // c_pod_two_0004
    { 11, 1744, 1982,  46,  60,   -20,   -32 }, // c_pod_two_0005
    { 11, 1792, 1982,  44,  60,   -19,   -30 }, // c_pod_two_0006
    { 11,  357, 1963,  45,  59,   -21,   -30 }, // c_pod_two_0007
    { 11,  588, 1963,  44,  59,   -21,   -30 }, // c_pod_two_0008
    { 11,  634, 1963,  44,  59,   -22,   -29 }, // c_pod_two_0009
    { 14, 1986, 1369,  44,  58,   -23,   -29 }, // c_pod_two_0010
    { 13, 1984, 1176,  45,  58,   -24,   -28 }, // c_pod_two_0011
    { 13, 1984, 1176,  45,  58,   -24,   -28 }, // c_pod_two_0011
    { 14, 1986, 1369,  44,  58,   -23,   -29 }, // c_pod_two_0010
    { 11,  634, 1963,  44,  59,   -22,   -29 }, // c_pod_two_0009
    { 11,  588, 1963,  44,  59,   -21,   -30 }, // c_pod_two_0008
    { 11,  357, 1963,  45,  59,   -21,   -30 }, // c_pod_two_0007
    { 11, 1792, 1982,  44,  60,   -19,   -30 }, // c_pod_two_0006
    { 11, 1744, 1982,  46,  60,   -20,   -32 }, // c_pod_two_0005
    { 13, 1937, 1176,  45,  58,   -19,   -31 }, // c_pod_two_0004
    { 13, 1984, 1116,  45,  58,   -19,   -31 }, // c_pod_two_0003
    { 10,  293, 1989,  45,  57,   -17,   -31 }, // c_pod_two_0002
    { 10,  432, 1989,  44,  57,   -17,   -29 }, // c_pod_three_0001
    { 10,  432, 1989,  44,  57,   -17,   -29 }, // c_pod_three_0001
    { 15, 2002,  977,  44,  56,   -17,   -29 }, // c_pod_three_0002
    { 14, 1986, 1789,  43,  58,   -17,   -29 }, // c_pod_three_0003
    { 11,  770, 1963,  43,  59,   -17,   -30 }, // c_pod_three_0004
    { 14, 1986, 1849,  43,  58,   -19,   -29 }, // c_pod_three_0005
    { 14, 1983,    2,  43,  58,   -19,   -29 }, // c_pod_three_0006
    { 14, 1983,   62,  43,  58,   -20,   -29 }, // c_pod_three_0007
    { 14, 1983,  242,  42,  58,   -21,   -29 }, // c_pod_three_0008
    { 15, 2002,  684,  43,  57,   -22,   -28 }, // c_pod_three_0009
    { 15, 2002,  743,  43,  57,   -24,   -28 }, // c_pod_three_0010
    { 15, 2002,  802,  43,  57,   -23,   -28 }, // c_pod_three_0011
    { 15, 2002,  802,  43,  57,   -23,   -28 }, // c_pod_three_0011
    { 15, 2002,  743,  43,  57,   -24,   -28 }, // c_pod_three_0010
    { 15, 2002,  684,  43,  57,   -22,   -28 }, // c_pod_three_0009
    { 14, 1983,  242,  42,  58,   -21,   -29 }, // c_pod_three_0008
    { 14, 1983,   62,  43,  58,   -20,   -29 }, // c_pod_three_0007
    { 14, 1983,    2,  43,  58,   -19,   -29 }, // c_pod_three_0006
    { 14, 1986, 1849,  43,  58,   -19,   -29 }, // c_pod_three_0005
    { 11,  770, 1963,  43,  59,   -17,   -30 }, // c_pod_three_0004
    { 14, 1986, 1789,  43,  58,   -17,   -29 }, // c_pod_three_0003
    { 15, 2002,  977,  44,  56,   -17,   -29 }, // c_pod_three_0002
    { 8, 1986,  748,  52,  65,   -28,   -35 }, // b_pod_planting_0001
    { 10,  511, 1985,  56,  61,   -30,   -28 }, // b_pod_planting_0002
    { 4,  892, 1989,  56,  57,   -29,   -23 }, // b_pod_planting_0003
    { 15, 1703, 1927,  51,  54,   -27,   -19 }, // b_pod_planting_0004
    { 7,  334, 1993,  53,  50,   -25,   -17 }, // b_pod_planting_0005
    { 4,  712, 1989,  59,  42,   -27,   -11 }, // b_pod_planting_0006
    { 4,  396, 1989,  63,  36,   -30,    -5 }, // b_pod_planting_0007
    { 0, 1881,  309,  66,  29,   -32,     2 }, // b_pod_planting_0008
    { 0, 1452,  668,  16,  14,   -10,    16 }, // b_pod_planting_0009
    { 0, 1900,  340,  15,  12,   -10,    19 }, // b_pod_planting_0010
    { 8, 1986,  681,  54,  65,   -29,   -35 }, // a_pod_planting_0001
    { 10,  751, 1985,  56,  60,   -30,   -28 }, // a_pod_planting_0002
    { 4,  950, 1989,  57,  56,   -29,   -23 }, // a_pod_planting_0003
    { 7,  228, 1993,  52,  53,   -27,   -19 }, // a_pod_planting_0004
    { 7,  117, 1993,  54,  49,   -25,   -17 }, // a_pod_planting_0005
    { 4,  588, 1989,  60,  41,   -27,   -11 }, // a_pod_planting_0006
    { 4,  330, 1989,  64,  35,   -30,    -5 }, // a_pod_planting_0007
    { 2, 1980,  849,  66,  28,   -32,     2 }, // a_pod_planting_0008
    { 0, 1722, 2030,  17,  13,   -10,    16 }, // a_pod_planting_0009
    { 0, 1452,  684,  16,  11,   -10,    19 }, // a_pod_planting_0010
    { 7,  764, 1939,  55,  65,   -31,   -36 }, // c_pod_planting_0001
    { 10,  692, 1985,  57,  60,   -32,   -29 }, // c_pod_planting_0002
    { 4,  773, 1989,  58,  56,   -31,   -24 }, // c_pod_planting_0003
    { 7,  173, 1993,  53,  53,   -29,   -20 }, // c_pod_planting_0004
    { 7,   60, 1993,  55,  49,   -27,   -18 }, // c_pod_planting_0005
    { 4,  525, 1989,  61,  41,   -29,   -12 }, // c_pod_planting_0006
    { 3, 1596, 1338,  65,  35,   -32,    -6 }, // c_pod_planting_0007
    { 3, 1526, 1343,  68,  28,   -34,     1 }, // c_pod_planting_0008
    { 0, 1418, 1963,  18,  13,   -12,    15 }, // c_pod_planting_0009
    { 0, 1881,  340,  17,  11,   -12,    18 }, // c_pod_planting_0010
    { 2, 1177,  546,  49,  69,   -24,   -26 }, // flower_vine_a_0002
    { 3, 1773, 1949,  55,  95,   -18,   -53 }, // flower_vine_a_0003
    { 0, 1949,  213,  61, 139,   -18,   -98 }, // flower_vine_a_0004
    { 3, 1880, 1214,  61, 157,   -16,  -116 }, // flower_vine_a_0005
    { 2, 1992, 1800,  54, 189,   -18,  -144 }, // flower_vine_a_0006
    { 9, 1820, 1121,  61, 214,   -27,  -172 }, // flower_vine_a_0007
    { 9, 1960, 1805,  70, 241,   -30,  -198 }, // flower_vine_a_0008
    { 15, 1928, 1771,  70, 249,   -29,  -208 }, // flower_vine_a_0009
    { 11, 1970,    2,  72, 266,   -32,  -222 }, // flower_vine_a_0010
    { 11, 1969, 1241,  69, 262,   -30,  -222 }, // flower_vine_a_0011
    { 8, 1974, 1692,  71, 271,   -34,  -228 }, // flower_vine_a_0012
    { 13, 1957,    2,  79, 263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1969,  976,  77, 263,   -39,  -220 }, // flower_vine_a_0014
    { 13, 1957,  530,  74, 261,   -34,  -218 }, // flower_vine_a_0015
    { 15, 1930, 1509,  73, 260,   -31,  -219 }, // flower_vine_a_0016
    { 15, 1930, 1246,  73, 261,   -33,  -219 }, // flower_vine_a_0017
    { 13, 1957,  267,  75, 261,   -34,  -218 }, // flower_vine_a_0018
    { 15, 1930, 1246,  73, 261,   -33,  -219 }, // flower_vine_a_0017
    { 15, 1930, 1509,  73, 260,   -31,  -219 }, // flower_vine_a_0016
    { 13, 1957,  530,  74, 261,   -34,  -218 }, // flower_vine_a_0015
    { 11, 1969,  976,  77, 263,   -39,  -220 }, // flower_vine_a_0014
    { 13, 1957,    2,  79, 263,   -41,  -222 }, // flower_vine_a_0013
    { 8, 1974, 1692,  71, 271,   -34,  -228 }, // flower_vine_a_0012
    { 11, 1969, 1241,  69, 262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1970,    2,  72, 266,   -32,  -222 }, // flower_vine_a_0010
    { 15, 1928, 1771,  70, 249,   -29,  -208 }, // flower_vine_a_0009
    { 9, 1960, 1805,  70, 241,   -30,  -198 }, // flower_vine_a_0008
    { 9, 1820, 1121,  61, 214,   -27,  -172 }, // flower_vine_a_0007
    { 2, 1992, 1800,  54, 189,   -18,  -144 }, // flower_vine_a_0006
    { 3, 1880, 1214,  61, 157,   -16,  -116 }, // flower_vine_a_0005
    { 0, 1949,  213,  61, 139,   -18,   -98 }, // flower_vine_a_0004
    { 3, 1773, 1949,  55,  95,   -18,   -53 }, // flower_vine_a_0003
    { 2, 1177,  546,  49,  69,   -24,   -26 }, // flower_vine_a_0002
    { 4,  461, 1989,  62,  34,   -32,     8 }, // flower_vine_a_0001
    { 1, 1986,  642,  53,  80,   -26,   -40 }, // flower_vine_b_0002
    { 3, 1992,  880,  53, 104,   -24,   -63 }, // flower_vine_b_0003
    { 7, 1491, 1838,  62, 129,   -25,   -87 }, // flower_vine_b_0004
    { 5, 1372, 1875,  62, 166,   -25,  -125 }, // flower_vine_b_0005
    { 7,  764, 1553,  55, 200,   -26,  -159 }, // flower_vine_b_0006
    { 8, 1982,  326,  61, 249,   -35,  -207 }, // flower_vine_b_0007
    { 8, 1974, 1401,  65, 289,   -31,  -247 }, // flower_vine_b_0008
    { 1, 1919,  415,  65, 307,   -31,  -266 }, // flower_vine_b_0009
    { 8, 1982,    2,  64, 322,   -27,  -279 }, // flower_vine_b_0010
    { 4, 1968,    2,  64, 332,   -30,  -290 }, // flower_vine_b_0011
    { 3, 1967, 1036,  76, 336,   -31,  -294 }, // flower_vine_b_0012
    { 4, 1968,  336,  76, 331,   -31,  -288 }, // flower_vine_b_0013
    { 10, 1964,  399,  73, 329,   -31,  -286 }, // flower_vine_b_0014
    { 10, 1964,  730,  73, 326,   -27,  -283 }, // flower_vine_b_0015
    { 12, 1935,    2,  82, 325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1933,  649,  88, 325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1937, 1531,  87, 328,   -31,  -285 }, // flower_vine_b_0018
    { 11, 1933,  649,  88, 325,   -32,  -283 }, // flower_vine_b_0017
    { 12, 1935,    2,  82, 325,   -30,  -284 }, // flower_vine_b_0016
    { 10, 1964,  730,  73, 326,   -27,  -283 }, // flower_vine_b_0015
    { 10, 1964,  399,  73, 329,   -31,  -286 }, // flower_vine_b_0014
    { 4, 1968,  336,  76, 331,   -31,  -288 }, // flower_vine_b_0013
    { 3, 1967, 1036,  76, 336,   -31,  -294 }, // flower_vine_b_0012
    { 4, 1968,    2,  64, 332,   -30,  -290 }, // flower_vine_b_0011
    { 8, 1982,    2,  64, 322,   -27,  -279 }, // flower_vine_b_0010
    { 1, 1919,  415,  65, 307,   -31,  -266 }, // flower_vine_b_0009
    { 8, 1974, 1401,  65, 289,   -31,  -247 }, // flower_vine_b_0008
    { 8, 1982,  326,  61, 249,   -35,  -207 }, // flower_vine_b_0007
    { 7,  764, 1553,  55, 200,   -26,  -159 }, // flower_vine_b_0006
    { 5, 1372, 1875,  62, 166,   -25,  -125 }, // flower_vine_b_0005
    { 7, 1491, 1838,  62, 129,   -25,   -87 }, // flower_vine_b_0004
    { 3, 1992,  880,  53, 104,   -24,   -63 }, // flower_vine_b_0003
    { 1, 1986,  642,  53,  80,   -26,   -40 }, // flower_vine_b_0002
    { 4,  261, 1989,  67,  50,   -37,    -8 }, // flower_vine_b_0001
    { 1, 1997, 1647,  48, 115,   -27,   -76 }, // flower_vine_c_0002
    { 7,  764, 1755,  58, 182,   -39,  -141 }, // flower_vine_c_0003
    { 1, 1986,  415,  54, 225,   -30,  -183 }, // flower_vine_c_0004
    { 13, 1937,  793,  74, 261,   -36,  -219 }, // flower_vine_c_0005
    { 11, 1970,  270,  74, 263,   -37,  -218 }, // flower_vine_c_0006
    { 12, 1935,  329,  82, 293,   -35,  -248 }, // flower_vine_c_0007
    { 9, 1960, 1473,  85, 330,   -41,  -285 }, // flower_vine_c_0008
    { 9, 1960, 1121,  80, 350,   -41,  -307 }, // flower_vine_c_0009
    { 6, 1630, 1655,  79, 373,   -45,  -331 }, // flower_vine_c_0010
    { 6, 1144, 1655,  94, 390,   -55,  -347 }, // flower_vine_c_0011
    { 10, 1940,    2,  95, 395,   -59,  -351 }, // flower_vine_c_0012
    { 7, 1491, 1440, 101, 396,   -64,  -354 }, // flower_vine_c_0013
    { 2, 1910,  451, 107, 396,   -70,  -352 }, // flower_vine_c_0014
    { 10, 1924, 1103, 110, 395,   -71,  -352 }, // flower_vine_c_0015
    { 10, 1924, 1500, 108, 393,   -70,  -349 }, // flower_vine_c_0016
    { 14, 1917,  434, 116, 392,   -75,  -350 }, // flower_vine_c_0017
    { 6, 1021, 1655, 121, 390,   -75,  -348 }, // flower_vine_c_0018
    { 1, 1919,    2, 119, 411,   -74,  -369 }, // flower_vine_c_0019
    { 6, 1021, 1655, 121, 390,   -75,  -348 }, // flower_vine_c_0018
    { 14, 1917,  434, 116, 392,   -75,  -350 }, // flower_vine_c_0017
    { 10, 1924, 1500, 108, 393,   -70,  -349 }, // flower_vine_c_0016
    { 10, 1924, 1103, 110, 395,   -71,  -352 }, // flower_vine_c_0015
    { 2, 1910,  451, 107, 396,   -70,  -352 }, // flower_vine_c_0014
    { 7, 1491, 1440, 101, 396,   -64,  -354 }, // flower_vine_c_0013
    { 10, 1940,    2,  95, 395,   -59,  -351 }, // flower_vine_c_0012
    { 6, 1144, 1655,  94, 390,   -55,  -347 }, // flower_vine_c_0011
    { 6, 1630, 1655,  79, 373,   -45,  -331 }, // flower_vine_c_0010
    { 9, 1960, 1121,  80, 350,   -41,  -307 }, // flower_vine_c_0009
    { 9, 1960, 1473,  85, 330,   -41,  -285 }, // flower_vine_c_0008
    { 12, 1935,  329,  82, 293,   -35,  -248 }, // flower_vine_c_0007
    { 11, 1970,  270,  74, 263,   -37,  -218 }, // flower_vine_c_0006
    { 13, 1937,  793,  74, 261,   -36,  -219 }, // flower_vine_c_0005
    { 1, 1986,  415,  54, 225,   -30,  -183 }, // flower_vine_c_0004
    { 7,  764, 1755,  58, 182,   -39,  -141 }, // flower_vine_c_0003
    { 1, 1997, 1647,  48, 115,   -27,   -76 }, // flower_vine_c_0002
    { 4, 1968,  669,  66,  45,   -34,    -1 }, // flower_vine_c_0001
    { 1, 1010, 1997,  76,  41,   -36,    -4 }, // flower_vine_groundburst_0004
    { 1,  817, 1997,  97,  45,   -45,   -18 }, // flower_vine_groundburst_0005
    { 1,    2, 1997, 118,  49,   -57,   -33 }, // flower_vine_groundburst_0006
    { 0, 1746,  309, 133,  35,   -61,   -22 }, // flower_vine_groundburst_0007
    { 0, 1418, 1797,  28,  27,    -8,     4 }, // flower_venus_grow_0001
    { 1, 2007,  995,  39,  33,   -14,    -5 }, // flower_venus_grow_0002
    { 0, 1843, 2002,  45,  43,   -18,   -13 }, // flower_venus_grow_0003
    { 3, 1992,  986,  49,  45,   -21,   -18 }, // flower_venus_grow_0004
    { 7,    2, 1993,  56,  53,   -27,   -24 }, // flower_venus_grow_0005
    { 4, 1009, 1989,  57,  55,   -27,   -25 }, // flower_venus_grow_0006
    { 5, 1966, 1983,  60,  62,   -28,   -29 }, // flower_venus_grow_0007
    { 10, 1116, 1979,  64,  67,   -28,   -30 }, // flower_venus_a_grow_0008
    { 5, 1966, 1983,  60,  62,   -28,   -29 }, // flower_venus_grow_0007
    { 5, 1838, 1983,  62,  62,   -27,   -29 }, // flower_venus_b_grow_0008
    { 4, 1678, 1979,  70,  67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 7, 1491, 1969,  84,  70,   -36,   -34 }, // flower_venus_a_chomp_0002
    { 1, 1232, 1838, 119,  57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 4, 1276, 1979,  85,  62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 4, 1445, 1979,  78,  66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 10, 1048, 1979,  66,  67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 4, 1363, 1979,  80,  67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 2, 1938, 1460, 105,  54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 4, 1069, 1979, 102,  63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 4, 1750, 1979,  70,  65,   -30,   -30 }, // flower_venus_b_chomp_0005
    { 10, 1532, 1971,  73,  71,   -33,   -39 }, // flower_venus_death_0001
    { 11, 1484, 1952,  82,  84,   -33,   -43 }, // flower_venus_death_0002
    { 11, 1484, 1952,  82,  84,   -33,   -43 }, // flower_venus_death_0002
    { 14, 1917, 1100, 128, 147,   -56,   -76 }, // flower_venus_death_0003
    { 19,  634, 1796, 210, 236,   -95,  -127 }, // flower_venus_death_0004
    { 22,  968,  520, 225, 271,   -99,  -144 }, // flower_venus_death_0005
    { 21, 1767, 1677, 255, 293,  -118,  -156 }, // flower_venus_death_0006
    { 20, 1714, 1167, 280, 302,  -127,  -160 }, // flower_venus_death_0007
    { 17,  288, 1763, 283, 259,  -133,  -123 }, // flower_venus_death_0008
    { 17,    2, 1763, 284, 272,  -138,  -130 }, // flower_venus_death_0009
    { 21,  286, 1725, 278, 286,  -131,  -141 }, // flower_venus_death_0010
    { 20, 1428, 1761, 248, 283,   -90,  -139 }, // flower_venus_death_0011
    { 4, 1678, 1979,  70,  67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 7, 1491, 1969,  84,  70,   -36,   -34 }, // flower_venus_a_chomp_0002
    { 1, 1232, 1838, 119,  57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 4, 1276, 1979,  85,  62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 4, 1276, 1979,  85,  62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 4, 1445, 1979,  78,  66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 4, 1678, 1979,  70,  67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 4, 1678, 1979,  70,  67,   -28,   -29 }, // flower_venus_a_chomp_0001
    { 7, 1491, 1969,  84,  70,   -36,   -34 }, // flower_venus_a_chomp_0002
    { 1, 1232, 1838, 119,  57,   -60,   -27 }, // flower_venus_a_chomp_0003
    { 4, 1276, 1979,  85,  62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 4, 1276, 1979,  85,  62,   -37,   -29 }, // flower_venus_a_chomp_0004
    { 4, 1445, 1979,  78,  66,   -31,   -30 }, // flower_venus_a_chomp_0005
    { 10, 1048, 1979,  66,  67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 4, 1363, 1979,  80,  67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 2, 1938, 1460, 105,  54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 4, 1069, 1979, 102,  63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 4, 1069, 1979, 102,  63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 4, 1750, 1979,  70,  65,   -30,   -30 }, // flower_venus_b_chomp_0005
    { 10, 1048, 1979,  66,  67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 10, 1048, 1979,  66,  67,   -31,   -32 }, // flower_venus_b_chomp_0001
    { 4, 1363, 1979,  80,  67,   -39,   -32 }, // flower_venus_b_chomp_0002
    { 2, 1938, 1460, 105,  54,   -49,   -24 }, // flower_venus_b_chomp_0003
    { 4, 1069, 1979, 102,  63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 4, 1069, 1979, 102,  63,   -54,   -28 }, // flower_venus_b_chomp_0004
    { 4, 1750, 1979,  70,  65,   -30,   -30 }, // flower_venus_b_chomp_0005
    { 11, 1568, 1967,  78,  76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    { 11,  842, 1953, 109,  90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    { 14, 1698, 1877, 127, 160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    { 16,    2, 1862, 129, 183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    { 17, 1358, 1839, 143, 202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    { 18,  606, 1820, 120, 226,   -56,  -237 }, // flower_phase_two_front_vinehand_0006
    { 19,  508, 1800, 124, 237,   -58,  -249 }, // flower_phase_two_front_vinehand_0007
    { 19,    2, 1800, 126, 245,   -57,  -255 }, // flower_phase_two_front_vinehand_0008
    { 14, 1917,  828, 125, 270,   -57,  -278 }, // flower_phase_two_front_vinehand_0009
    { 18, 1912,  255, 125, 247,   -57,  -256 }, // flower_phase_two_front_vinehand_0010
    { 18, 1912,    2, 131, 251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    { 16, 1886,  287, 130, 265,   -61,  -273 }, // flower_phase_two_front_vinehand_0012
    { 16, 1886,    2, 131, 283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    { 13, 1885, 1684, 132, 333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    { 0, 1899, 1685, 145, 360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    { 13, 1885, 1265, 147, 417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    { 5, 1868,  981, 168, 458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    { 4, 1875, 1362, 163, 489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    { 5, 1868,  492, 164, 487,   -82,  -501 }, // flower_phase_two_front_vinehand_0019
    { 5, 1868,    2, 165, 488,   -84,  -501 }, // flower_phase_two_front_vinehand_0020
    { 3, 1840, 1497, 163, 490,   -81,  -501 }, // flower_phase_two_front_vinehand_0021
    { 4, 1875, 1362, 163, 489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    { 5, 1868,  981, 168, 458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    { 13, 1885, 1265, 147, 417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    { 0, 1899, 1685, 145, 360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    { 13, 1885, 1684, 132, 333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    { 16, 1886,    2, 131, 283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    { 18, 1912,    2, 131, 251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    { 17, 1358, 1839, 143, 202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    { 16,    2, 1862, 129, 183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    { 14, 1698, 1877, 127, 160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    { 11,  842, 1953, 109,  90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    { 11, 1568, 1967,  78,  76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    { 14, 1305, 1868, 111, 172,   -57,  -222 }, // flower_phase_two_back_vinehand_0007
    { 15,    2, 1873, 112, 170,   -57,  -221 }, // flower_phase_two_back_vinehand_0008
    { 15,  116, 1873, 112, 170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    { 16,  133, 1862, 124, 182,   -66,  -232 }, // flower_phase_two_back_vinehand_0010
    { 20,  416, 1783, 159, 256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    { 18, 1882,  927, 162, 271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    { 20,  587, 1777, 166, 266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    { 20,  251, 1783, 163, 261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    { 5, 1868, 1441, 161, 301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    { 18, 1882,  609, 161, 316,   -95,  -367 }, // flower_phase_two_back_vinehand_0016
    { 15, 1765, 1676, 161, 319,   -96,  -369 }, // flower_phase_two_back_vinehand_0017
    { 17, 1767, 1647, 162, 318,   -94,  -368 }, // flower_phase_two_back_vinehand_0018
    { 5, 1868, 1441, 161, 301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    { 20,  251, 1783, 163, 261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    { 20,  587, 1777, 166, 266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    { 18, 1882,  927, 162, 271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    { 20,  416, 1783, 159, 256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    { 15,  116, 1873, 112, 170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    { 11, 1937, 1861, 106, 119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    { 11, 1335, 1952,  84,  86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 11, 1335, 1952,  84,  86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    { 11, 1937, 1861, 106, 119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    { 15, 1561, 1871, 140, 132,   -49,  -183 }, // flower_phase_two_back_vinehand_0004
    { 14,  320, 1891, 152, 154,   -55,  -205 }, // flower_phase_two_back_vinehand_0005
    { 14, 1797,  434, 114, 171,   -55,  -218 }, // flower_phase_two_back_vinehand_0006
    { 2, 1295, 1936, 164,  95,   -83,   -33 }, // flowerPlatformA_0001
    { 2, 1793, 1936, 164,  94,   -83,   -33 }, // flowerPlatformA_0002
    { 3, 1443, 1949, 163,  96,   -83,   -33 }, // flowerPlatformA_0003
    { 3, 1277, 1949, 164,  93,   -82,   -32 }, // flowerPlatformB_0001
    { 5, 1067,  879, 162,  94,   -82,   -32 }, // flowerPlatformB_0002
    { 3, 1608, 1949, 163,  93,   -82,   -32 }, // flowerPlatformB_0003
    { 2, 1461, 1936, 164,  95,   -83,   -32 }, // flowerPlatformC_0001
    { 2, 1627, 1936, 164,  95,   -83,   -33 }, // flowerPlatformC_0002
    { 3, 1111, 1949, 164,  94,   -83,   -32 }, // flowerPlatformC_0003
    { 0, 1357, 2002, 121,  40,   -55,    40 }, // flowerPlatHeli_0001
    { 1,  122, 1997, 117,  40,   -54,    40 }, // flowerPlatHeli_0002
    { 1,  358, 1997, 114,  39,   -51,    41 }, // flowerPlatHeli_0003
    { 1,  474, 1997, 113,  40,   -52,    42 }, // flowerPlatHeli_0004
    { 0, 1480, 2002, 119,  42,   -55,    40 }, // flowerPlatHeli_0005
    { 1,  704, 1997, 111,  39,   -51,    41 }, // flowerPlatHeli_0006
    { 1,  589, 1997, 113,  38,   -53,    42 }, // flowerPlatHeli_0007
    { 0, 1601, 2002, 119,  40,   -55,    40 }, // flowerPlatHeli_0008
    { 1,  241, 1997, 115,  38,   -52,    43 }, // flowerPlatHeli_0009
    { 1, 1944, 1874,  94,  25,   -47,   -13 }, // flowerPlatShA_0001
    { 0, 1345, 1978,  97,  22,   -49,   -12 }, // flowerPlatShA_0002
    { 1, 1232, 1897,  95,  24,   -48,   -13 }, // flowerPlatShA_0003
    { 0, 1345, 1978,  97,  22,   -49,   -12 }, // flowerPlatShA_0002
    { 11, 1568, 1967,  78,  76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    { 11,  842, 1953, 109,  90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    { 14, 1698, 1877, 127, 160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    { 16,    2, 1862, 129, 183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    { 17, 1358, 1839, 143, 202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    { 18,  606, 1820, 120, 226,   -56,  -237 }, // flower_phase_two_front_vinehand_0006
    { 19,  508, 1800, 124, 237,   -58,  -249 }, // flower_phase_two_front_vinehand_0007
    { 19,    2, 1800, 126, 245,   -57,  -255 }, // flower_phase_two_front_vinehand_0008
    { 14, 1917,  828, 125, 270,   -57,  -278 }, // flower_phase_two_front_vinehand_0009
    { 18, 1912,  255, 125, 247,   -57,  -256 }, // flower_phase_two_front_vinehand_0010
    { 18, 1912,    2, 131, 251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    { 16, 1886,  287, 130, 265,   -61,  -273 }, // flower_phase_two_front_vinehand_0012
    { 16, 1886,    2, 131, 283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    { 13, 1885, 1684, 132, 333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    { 0, 1899, 1685, 145, 360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    { 13, 1885, 1265, 147, 417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    { 5, 1868,  981, 168, 458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    { 4, 1875, 1362, 163, 489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    { 5, 1868,  492, 164, 487,   -82,  -501 }, // flower_phase_two_front_vinehand_0019
    { 5, 1868,    2, 165, 488,   -84,  -501 }, // flower_phase_two_front_vinehand_0020
    { 3, 1840, 1497, 163, 490,   -81,  -501 }, // flower_phase_two_front_vinehand_0021
    { 4, 1875, 1362, 163, 489,   -82,  -501 }, // flower_phase_two_front_vinehand_0018
    { 5, 1868,  981, 168, 458,   -88,  -470 }, // flower_phase_two_front_vinehand_0017
    { 13, 1885, 1265, 147, 417,   -69,  -427 }, // flower_phase_two_front_vinehand_0016
    { 0, 1899, 1685, 145, 360,   -72,  -372 }, // flower_phase_two_front_vinehand_0015
    { 13, 1885, 1684, 132, 333,   -60,  -345 }, // flower_phase_two_front_vinehand_0014
    { 16, 1886,    2, 131, 283,   -60,  -293 }, // flower_phase_two_front_vinehand_0013
    { 18, 1912,    2, 131, 251,   -63,  -258 }, // flower_phase_two_front_vinehand_0011
    { 17, 1358, 1839, 143, 202,   -66,  -212 }, // flower_phase_two_front_vinehand_0005
    { 16,    2, 1862, 129, 183,   -60,  -193 }, // flower_phase_two_front_vinehand_0004
    { 14, 1698, 1877, 127, 160,   -55,  -171 }, // flower_phase_two_front_vinehand_0003
    { 11,  842, 1953, 109,  90,   -46,  -102 }, // flower_phase_two_front_vinehand_0002
    { 11, 1568, 1967,  78,  76,   -30,   -86 }, // flower_phase_two_front_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 11, 1335, 1952,  84,  86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    { 11, 1937, 1861, 106, 119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    { 15, 1561, 1871, 140, 132,   -49,  -183 }, // flower_phase_two_back_vinehand_0004
    { 14,  320, 1891, 152, 154,   -55,  -205 }, // flower_phase_two_back_vinehand_0005
    { 14, 1797,  434, 114, 171,   -55,  -218 }, // flower_phase_two_back_vinehand_0006
    { 14, 1305, 1868, 111, 172,   -57,  -222 }, // flower_phase_two_back_vinehand_0007
    { 15,    2, 1873, 112, 170,   -57,  -221 }, // flower_phase_two_back_vinehand_0008
    { 15,  116, 1873, 112, 170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    { 16,  133, 1862, 124, 182,   -66,  -232 }, // flower_phase_two_back_vinehand_0010
    { 20,  416, 1783, 159, 256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    { 18, 1882,  927, 162, 271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    { 20,  587, 1777, 166, 266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    { 20,  251, 1783, 163, 261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    { 5, 1868, 1441, 161, 301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    { 18, 1882,  609, 161, 316,   -95,  -367 }, // flower_phase_two_back_vinehand_0016
    { 15, 1765, 1676, 161, 319,   -96,  -369 }, // flower_phase_two_back_vinehand_0017
    { 17, 1767, 1647, 162, 318,   -94,  -368 }, // flower_phase_two_back_vinehand_0018
    { 5, 1868, 1441, 161, 301,   -91,  -352 }, // flower_phase_two_back_vinehand_0015
    { 20,  251, 1783, 163, 261,   -93,  -309 }, // flower_phase_two_back_vinehand_0014
    { 20,  587, 1777, 166, 266,   -89,  -315 }, // flower_phase_two_back_vinehand_0013
    { 18, 1882,  927, 162, 271,   -88,  -320 }, // flower_phase_two_back_vinehand_0012
    { 20,  416, 1783, 159, 256,   -85,  -308 }, // flower_phase_two_back_vinehand_0011
    { 15,  116, 1873, 112, 170,   -56,  -220 }, // flower_phase_two_back_vinehand_0009
    { 11, 1937, 1861, 106, 119,   -27,  -168 }, // flower_phase_two_back_vinehand_0003
    { 11, 1335, 1952,  84,  86,   -15,  -134 }, // flower_phase_two_back_vinehand_0002
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 5, 1902, 1983,  62,  62,     3,  -112 }, // flower_phase_two_back_vinehand_0001
    { 17, 1951,    2,  91, 220,   -34,  -271 }, // flower_gatling_fx_0009
    { 2, 1910,  849,  68,  31,    -9,   -95 }, // flower_gatling_fx_0010
    { 9, 1883, 1121,  63,  87,    -8,   -94 }, // flower_gatling_fx_0011
    { 10, 1822, 1206,  93, 101,   -47,  -112 }, // flower_gatling_fx_0001
    { 16,  937, 1859, 124, 138,   -60,  -175 }, // flower_gatling_fx_0002
    { 19, 1453, 1791, 118, 230,   -66,  -242 }, // flower_gatling_fx_0003
    { 6,  507, 1877, 115, 164,   -69,  -193 }, // flower_gatling_fx_0004
    { 19,  130, 1800, 144, 242,   -83,  -255 }, // flower_gatling_fx_0005
    { 6,  514, 1501, 116, 145,   -40,  -178 }, // flower_gatling_fx_0006
    { 17, 1931, 1647, 106, 234,   -35,  -245 }, // flower_gatling_fx_0007
    { 14, 1578, 1877, 118, 161,   -35,  -199 }, // flower_gatling_fx_0008
    { 12,  508, 1940, 112,  98,   -20,    11 }, // flower_hand_fx_0001
    { 20, 1714, 1471, 181, 297,   -91,  -138 }, // flower_hand_fx_0002
    { 19, 1845,    2, 176, 408,   -87,  -212 }, // flower_hand_fx_0003
    { 19, 1666,    2, 177, 420,   -87,  -217 }, // flower_hand_fx_0004
    { 14, 1797,    2, 184, 430,   -91,  -223 }, // flower_hand_fx_0005
    { 11, 1790, 1092, 177, 437,   -87,  -224 }, // flower_hand_fx_0006
    { 9, 1820,  673, 173, 446,   -85,  -227 }, // flower_hand_fx_0007
    { 7,  589, 1553, 173, 451,   -87,  -230 }, // flower_hand_fx_0008
    { 17, 1767, 1223, 176, 422,   -89,  -212 }, // flower_hand_fx_0009
    { 15, 1765, 1246, 163, 428,   -88,  -213 }, // flower_hand_fx_0010
    { 11, 1772, 1531, 163, 434,   -93,  -219 }, // flower_hand_fx_0011
    { 11, 1790,  649, 141, 441,   -65,  -221 }, // flower_hand_fx_0012
    { 10, 1822,  657, 140, 444,   -64,  -223 }, // flower_hand_fx_0013
    { 2, 1910,    2, 135, 447,   -63,  -225 }, // flower_hand_fx_0014
    { 0, 1899, 1233, 130, 450,   -58,  -226 }, // flower_hand_fx_0015
    { 0, 1418, 1695,  32,  27,   -40,   -12 }, // flower_puffpetal_a_0001
    { 0, 2012,  288,  34,  27,   -39,   -12 }, // flower_puffpetal_a_0002
    { 1, 2007, 1610,  35,  25,   -38,   -11 }, // flower_puffpetal_a_0003
    { 3, 2005, 1699,  35,  24,   -36,   -10 }, // flower_puffpetal_a_0004
    { 1, 1987, 1901,  36,  23,   -33,    -8 }, // flower_puffpetal_a_0005
    { 1, 1592, 1904,  37,  22,   -31,    -6 }, // flower_puffpetal_a_0006
    { 1, 1827, 1905,  37,  21,   -27,    -5 }, // flower_puffpetal_a_0007
    { 1, 1329, 1908,  38,  18,   -23,    -3 }, // flower_puffpetal_a_0008
    { 1, 1709, 1908,  37,  18,   -18,    -1 }, // flower_puffpetal_a_0009
    { 0, 1228, 2029,  38,  17,   -13,    -1 }, // flower_puffpetal_a_0010
    { 0, 1268, 2029,  38,  17,   -10,    -1 }, // flower_puffpetal_a_0011
    { 1, 1409, 1907,  37,  19,    -3,    -4 }, // flower_puffpetal_a_0012
    { 3, 1779, 1343,  35,  21,     3,    -7 }, // flower_puffpetal_a_0013
    { 3, 2005, 1955,  35,  22,     5,    -8 }, // flower_puffpetal_a_0014
    { 3, 2005, 1855,  35,  23,     5,    -9 }, // flower_puffpetal_a_0015
    { 5, 1016, 1844,  34,  24,     7,   -10 }, // flower_puffpetal_a_0016
    { 6,  374, 2009,  33,  24,     9,   -12 }, // flower_puffpetal_a_0017
    { 5, 1016, 1844,  34,  24,     7,   -10 }, // flower_puffpetal_a_0016
    { 3, 2005, 1855,  35,  23,     5,    -9 }, // flower_puffpetal_a_0015
    { 3, 2005, 1955,  35,  22,     5,    -8 }, // flower_puffpetal_a_0014
    { 3, 1779, 1343,  35,  21,     3,    -7 }, // flower_puffpetal_a_0013
    { 1, 1409, 1907,  37,  19,    -3,    -4 }, // flower_puffpetal_a_0012
    { 0, 1268, 2029,  38,  17,   -10,    -1 }, // flower_puffpetal_a_0011
    { 0, 1228, 2029,  38,  17,   -13,    -1 }, // flower_puffpetal_a_0010
    { 1, 1709, 1908,  37,  18,   -18,    -1 }, // flower_puffpetal_a_0009
    { 1, 1329, 1908,  38,  18,   -23,    -3 }, // flower_puffpetal_a_0008
    { 1, 1827, 1905,  37,  21,   -27,    -5 }, // flower_puffpetal_a_0007
    { 1, 1592, 1904,  37,  22,   -31,    -6 }, // flower_puffpetal_a_0006
    { 1, 1987, 1901,  36,  23,   -33,    -8 }, // flower_puffpetal_a_0005
    { 3, 2005, 1699,  35,  24,   -36,   -10 }, // flower_puffpetal_a_0004
    { 1, 2007, 1610,  35,  25,   -38,   -11 }, // flower_puffpetal_a_0003
    { 0, 2012,  288,  34,  27,   -39,   -12 }, // flower_puffpetal_a_0002
    { 6,  110, 1621,  33,  26,    -3,   -11 }, // flower_puffpetal_b_0001
    { 6,    2, 1621,  34,  24,    -5,   -10 }, // flower_puffpetal_b_0002
    { 3, 2005, 1725,  35,  24,    -6,   -10 }, // flower_puffpetal_b_0003
    { 3, 2005, 1751,  35,  24,    -7,    -9 }, // flower_puffpetal_b_0004
    { 3, 2005, 1880,  35,  23,    -8,    -8 }, // flower_puffpetal_b_0005
    { 1, 1905, 1905,  37,  20,   -11,    -6 }, // flower_puffpetal_b_0006
    { 1, 2007, 1421,  37,  19,   -15,    -4 }, // flower_puffpetal_b_0007
    { 1, 1787, 1908,  36,  18,   -16,    -3 }, // flower_puffpetal_b_0008
    { 1, 1486, 1908,  35,  17,   -17,    -2 }, // flower_puffpetal_b_0009
    { 2, 1723, 1528,  34,  18,   -18,    -3 }, // flower_puffpetal_b_0010
    { 0, 1418, 1753,  29,  20,   -20,    -5 }, // flower_puffpetal_b_0011
    { 0, 1418, 1826,  28,  23,   -22,    -8 }, // flower_puffpetal_b_0012
    { 2, 2019,  585,  24,  24,   -22,   -10 }, // flower_puffpetal_b_0013
    { 2, 2019,  477,  24,  25,   -23,   -12 }, // flower_puffpetal_b_0014
    { 2, 2019,  504,  24,  25,   -24,   -13 }, // flower_puffpetal_b_0015
    { 0, 1418, 1876,  24,  27,   -24,   -15 }, // flower_puffpetal_b_0016
    { 0, 1418, 1934,  23,  27,   -24,   -15 }, // flower_puffpetal_b_0017
    { 0, 1418, 1876,  24,  27,   -24,   -15 }, // flower_puffpetal_b_0016
    { 2, 2019,  504,  24,  25,   -24,   -13 }, // flower_puffpetal_b_0015
    { 2, 2019,  477,  24,  25,   -23,   -12 }, // flower_puffpetal_b_0014
    { 2, 2019,  585,  24,  24,   -22,   -10 }, // flower_puffpetal_b_0013
    { 0, 1418, 1826,  28,  23,   -22,    -8 }, // flower_puffpetal_b_0012
    { 0, 1418, 1753,  29,  20,   -20,    -5 }, // flower_puffpetal_b_0011
    { 2, 1723, 1528,  34,  18,   -18,    -3 }, // flower_puffpetal_b_0010
    { 1, 1486, 1908,  35,  17,   -17,    -2 }, // flower_puffpetal_b_0009
    { 1, 1787, 1908,  36,  18,   -16,    -3 }, // flower_puffpetal_b_0008
    { 1, 2007, 1421,  37,  19,   -15,    -4 }, // flower_puffpetal_b_0007
    { 1, 1905, 1905,  37,  20,   -11,    -6 }, // flower_puffpetal_b_0006
    { 3, 2005, 1880,  35,  23,    -8,    -8 }, // flower_puffpetal_b_0005
    { 3, 2005, 1751,  35,  24,    -7,    -9 }, // flower_puffpetal_b_0004
    { 3, 2005, 1725,  35,  24,    -6,   -10 }, // flower_puffpetal_b_0003
    { 6,    2, 1621,  34,  24,    -5,   -10 }, // flower_puffpetal_b_0002
    { 0, 1418, 1724,  32,  27,   -40,   -14 }, // pink_flower_puffpetal_a_0001
    { 0, 2012,  317,  34,  27,   -39,   -14 }, // pink_flower_puffpetal_a_0002
    { 3, 1705, 1343,  35,  25,   -38,   -13 }, // pink_flower_puffpetal_a_0003
    { 3, 2005, 1777,  35,  24,   -36,   -12 }, // pink_flower_puffpetal_a_0004
    { 1, 2007, 1585,  36,  23,   -33,   -10 }, // pink_flower_puffpetal_a_0005
    { 1, 1631, 1904,  37,  22,   -31,    -8 }, // pink_flower_puffpetal_a_0006
    { 1, 1866, 1905,  37,  21,   -27,    -7 }, // pink_flower_puffpetal_a_0007
    { 1, 1369, 1908,  38,  18,   -23,    -5 }, // pink_flower_puffpetal_a_0008
    { 1, 1748, 1908,  37,  18,   -18,    -3 }, // pink_flower_puffpetal_a_0009
    { 0, 1308, 2029,  38,  17,   -13,    -3 }, // pink_flower_puffpetal_a_0010
    { 1, 2007, 1277,  38,  17,   -10,    -3 }, // pink_flower_puffpetal_a_0011
    { 1, 2007, 1442,  37,  19,    -3,    -6 }, // pink_flower_puffpetal_a_0012
    { 3, 1816, 1343,  35,  21,     3,    -9 }, // pink_flower_puffpetal_a_0013
    { 3, 1742, 1343,  35,  22,     5,   -10 }, // pink_flower_puffpetal_a_0014
    { 3, 2005, 1905,  35,  23,     5,   -11 }, // pink_flower_puffpetal_a_0015
    { 6,   38, 1621,  34,  24,     7,   -12 }, // pink_flower_puffpetal_a_0016
    { 6,  409, 2009,  33,  24,     9,   -14 }, // pink_flower_puffpetal_a_0017
    { 6,   38, 1621,  34,  24,     7,   -12 }, // pink_flower_puffpetal_a_0016
    { 3, 2005, 1905,  35,  23,     5,   -11 }, // pink_flower_puffpetal_a_0015
    { 3, 1742, 1343,  35,  22,     5,   -10 }, // pink_flower_puffpetal_a_0014
    { 3, 1816, 1343,  35,  21,     3,    -9 }, // pink_flower_puffpetal_a_0013
    { 1, 2007, 1442,  37,  19,    -3,    -6 }, // pink_flower_puffpetal_a_0012
    { 1, 2007, 1277,  38,  17,   -10,    -3 }, // pink_flower_puffpetal_a_0011
    { 0, 1308, 2029,  38,  17,   -13,    -3 }, // pink_flower_puffpetal_a_0010
    { 1, 1748, 1908,  37,  18,   -18,    -3 }, // pink_flower_puffpetal_a_0009
    { 1, 1369, 1908,  38,  18,   -23,    -5 }, // pink_flower_puffpetal_a_0008
    { 1, 1866, 1905,  37,  21,   -27,    -7 }, // pink_flower_puffpetal_a_0007
    { 1, 1631, 1904,  37,  22,   -31,    -8 }, // pink_flower_puffpetal_a_0006
    { 1, 2007, 1585,  36,  23,   -33,   -10 }, // pink_flower_puffpetal_a_0005
    { 3, 2005, 1777,  35,  24,   -36,   -12 }, // pink_flower_puffpetal_a_0004
    { 3, 1705, 1343,  35,  25,   -38,   -13 }, // pink_flower_puffpetal_a_0003
    { 0, 2012,  317,  34,  27,   -39,   -14 }, // pink_flower_puffpetal_a_0002
    { 6,  339, 2009,  33,  26,    -3,    -9 }, // pink_flower_puffpetal_b_0001
    { 6,   74, 1621,  34,  24,    -5,    -8 }, // pink_flower_puffpetal_b_0002
    { 3, 2005, 1803,  35,  24,    -6,    -8 }, // pink_flower_puffpetal_b_0003
    { 3, 2005, 1829,  35,  24,    -7,    -7 }, // pink_flower_puffpetal_b_0004
    { 3, 2005, 1930,  35,  23,    -8,    -6 }, // pink_flower_puffpetal_b_0005
    { 1, 1670, 1904,  37,  20,   -11,    -4 }, // pink_flower_puffpetal_b_0006
    { 1, 2007, 1463,  37,  19,   -15,    -2 }, // pink_flower_puffpetal_b_0007
    { 1, 1448, 1908,  36,  18,   -16,    -1 }, // pink_flower_puffpetal_b_0008
    { 1, 1523, 1908,  35,  17,   -17,     0 }, // pink_flower_puffpetal_b_0009
    { 2, 1759, 1528,  34,  18,   -18,    -1 }, // pink_flower_puffpetal_b_0010
    { 0, 1418, 1775,  29,  20,   -20,    -3 }, // pink_flower_puffpetal_b_0011
    { 0, 1418, 1851,  28,  23,   -22,    -6 }, // pink_flower_puffpetal_b_0012
    { 2, 2019,  611,  24,  24,   -22,    -8 }, // pink_flower_puffpetal_b_0013
    { 2, 2019,  531,  24,  25,   -23,   -10 }, // pink_flower_puffpetal_b_0014
    { 2, 2019,  558,  24,  25,   -24,   -11 }, // pink_flower_puffpetal_b_0015
    { 0, 1418, 1905,  24,  27,   -24,   -13 }, // pink_flower_puffpetal_b_0016
    { 2, 2021, 1516,  23,  27,   -24,   -13 }, // pink_flower_puffpetal_b_0017
    { 0, 1418, 1905,  24,  27,   -24,   -13 }, // pink_flower_puffpetal_b_0016
    { 2, 2019,  558,  24,  25,   -24,   -11 }, // pink_flower_puffpetal_b_0015
    { 2, 2019,  531,  24,  25,   -23,   -10 }, // pink_flower_puffpetal_b_0014
    { 2, 2019,  611,  24,  24,   -22,    -8 }, // pink_flower_puffpetal_b_0013
    { 0, 1418, 1851,  28,  23,   -22,    -6 }, // pink_flower_puffpetal_b_0012
    { 0, 1418, 1775,  29,  20,   -20,    -3 }, // pink_flower_puffpetal_b_0011
    { 2, 1759, 1528,  34,  18,   -18,    -1 }, // pink_flower_puffpetal_b_0010
    { 1, 1523, 1908,  35,  17,   -17,     0 }, // pink_flower_puffpetal_b_0009
    { 1, 1448, 1908,  36,  18,   -16,    -1 }, // pink_flower_puffpetal_b_0008
    { 1, 2007, 1463,  37,  19,   -15,    -2 }, // pink_flower_puffpetal_b_0007
    { 1, 1670, 1904,  37,  20,   -11,    -4 }, // pink_flower_puffpetal_b_0006
    { 3, 2005, 1930,  35,  23,    -8,    -6 }, // pink_flower_puffpetal_b_0005
    { 3, 2005, 1829,  35,  24,    -7,    -7 }, // pink_flower_puffpetal_b_0004
    { 3, 2005, 1803,  35,  24,    -6,    -8 }, // pink_flower_puffpetal_b_0003
    { 6,   74, 1621,  34,  24,    -5,    -8 }, // pink_flower_puffpetal_b_0002
    { 1, 2007,  959,  39,  34,     0,   -18 }, // flower_enemy_leaf_a_0001
    { 1, 2007,  959,  39,  34,     0,   -18 }, // flower_enemy_leaf_a_0001
    { 1, 2007,  959,  39,  34,     0,   -18 }, // flower_enemy_leaf_a_0001
    { 1, 2007, 1484,  36,  32,     2,   -15 }, // flower_enemy_leaf_a_0002
    { 1, 2007, 1030,  39,  31,    -5,   -14 }, // flower_enemy_leaf_a_0003
    { 3, 2005, 1497,  41,  28,   -11,    -8 }, // flower_enemy_leaf_a_0004
    { 1, 2007, 1156,  39,  27,   -19,    -5 }, // flower_enemy_leaf_a_0005
    { 1, 2007, 1185,  39,  26,   -21,    -4 }, // flower_enemy_leaf_a_0006
    { 1, 2007, 1361,  37,  28,   -27,    -8 }, // flower_enemy_leaf_a_0007
    { 1, 2007, 1296,  37,  31,   -32,   -13 }, // flower_enemy_leaf_a_0008
    { 0, 2012,  213,  34,  37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    { 0, 2012,  213,  34,  37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    { 0, 2012,  213,  34,  37,   -36,   -20 }, // flower_enemy_leaf_a_0009
    { 1, 2007, 1552,  36,  31,   -31,   -11 }, // flower_enemy_leaf_a_0010
    { 1, 2007, 1063,  39,  30,   -31,    -9 }, // flower_enemy_leaf_a_0011
    { 3, 2005, 1643,  40,  26,   -23,    -5 }, // flower_enemy_leaf_a_0012
    { 3, 2005, 1614,  40,  27,   -19,    -4 }, // flower_enemy_leaf_a_0013
    { 1, 2007, 1391,  37,  28,   -10,    -8 }, // flower_enemy_leaf_a_0014
    { 1, 2007, 1329,  37,  30,    -6,   -12 }, // flower_enemy_leaf_a_0015
    { 1, 2007, 1518,  36,  32,    -2,   -15 }, // flower_enemy_leaf_a_0016
    { 1, 2007, 1245,  38,  30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    { 1, 2007, 1245,  38,  30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    { 1, 2007, 1245,  38,  30,   -38,   -14 }, // flower_enemy_leaf_b_0001
    { 3, 2005, 1584,  40,  28,   -32,    -9 }, // flower_enemy_leaf_b_0002
    { 3, 2005, 1527,  41,  27,   -30,    -6 }, // flower_enemy_leaf_b_0003
    { 1, 1944, 1901,  41,  24,   -21,    -2 }, // flower_enemy_leaf_b_0004
    { 1, 1944, 1838,  43,  27,   -18,    -4 }, // flower_enemy_leaf_b_0005
    { 3, 1663, 1343,  40,  30,    -8,    -8 }, // flower_enemy_leaf_b_0006
    { 0, 1418, 1658,  31,  35,     3,   -18 }, // flower_enemy_leaf_b_0007
    { 0, 1418, 1619,  29,  37,     7,   -21 }, // flower_enemy_leaf_b_0008
    { 0, 1418, 1495,  28,  41,     9,   -25 }, // flower_enemy_leaf_b_0009
    { 0, 1418, 1495,  28,  41,     9,   -25 }, // flower_enemy_leaf_b_0009
    { 0, 1418, 1495,  28,  41,     9,   -25 }, // flower_enemy_leaf_b_0009
    { 0, 1418, 1538,  29,  40,     7,   -21 }, // flower_enemy_leaf_b_0010
    { 0, 1418, 1580,  30,  37,     2,   -16 }, // flower_enemy_leaf_b_0011
    { 0, 2012,  252,  34,  34,    -5,   -10 }, // flower_enemy_leaf_b_0012
    { 3, 2005, 1556,  41,  26,   -19,    -2 }, // flower_enemy_leaf_b_0013
    { 3, 2005, 1671,  40,  26,   -22,    -2 }, // flower_enemy_leaf_b_0014
    { 1, 2007, 1126,  39,  28,   -32,    -9 }, // flower_enemy_leaf_b_0015
    { 1, 2007, 1095,  39,  29,   -35,   -11 }, // flower_enemy_leaf_b_0016
    { 2, 1177,  546,  49,  69,   -24,   -26 }, // flower_vine_a_0002
    { 3, 1773, 1949,  55,  95,   -18,   -53 }, // flower_vine_a_0003
    { 0, 1949,  213,  61, 139,   -18,   -98 }, // flower_vine_a_0004
    { 3, 1880, 1214,  61, 157,   -16,  -116 }, // flower_vine_a_0005
    { 2, 1992, 1800,  54, 189,   -18,  -144 }, // flower_vine_a_0006
    { 9, 1820, 1121,  61, 214,   -27,  -172 }, // flower_vine_a_0007
    { 9, 1960, 1805,  70, 241,   -30,  -198 }, // flower_vine_a_0008
    { 15, 1928, 1771,  70, 249,   -29,  -208 }, // flower_vine_a_0009
    { 11, 1970,    2,  72, 266,   -32,  -222 }, // flower_vine_a_0010
    { 11, 1969, 1241,  69, 262,   -30,  -222 }, // flower_vine_a_0011
    { 8, 1974, 1692,  71, 271,   -34,  -228 }, // flower_vine_a_0012
    { 13, 1957,    2,  79, 263,   -41,  -222 }, // flower_vine_a_0013
    { 11, 1969,  976,  77, 263,   -39,  -220 }, // flower_vine_a_0014
    { 13, 1957,  530,  74, 261,   -34,  -218 }, // flower_vine_a_0015
    { 15, 1930, 1509,  73, 260,   -31,  -219 }, // flower_vine_a_0016
    { 15, 1930, 1246,  73, 261,   -33,  -219 }, // flower_vine_a_0017
    { 13, 1957,  267,  75, 261,   -34,  -218 }, // flower_vine_a_0018
    { 15, 1930, 1246,  73, 261,   -33,  -219 }, // flower_vine_a_0017
    { 15, 1930, 1509,  73, 260,   -31,  -219 }, // flower_vine_a_0016
    { 13, 1957,  530,  74, 261,   -34,  -218 }, // flower_vine_a_0015
    { 11, 1969,  976,  77, 263,   -39,  -220 }, // flower_vine_a_0014
    { 13, 1957,    2,  79, 263,   -41,  -222 }, // flower_vine_a_0013
    { 8, 1974, 1692,  71, 271,   -34,  -228 }, // flower_vine_a_0012
    { 11, 1969, 1241,  69, 262,   -30,  -222 }, // flower_vine_a_0011
    { 11, 1970,    2,  72, 266,   -32,  -222 }, // flower_vine_a_0010
    { 15, 1928, 1771,  70, 249,   -29,  -208 }, // flower_vine_a_0009
    { 9, 1960, 1805,  70, 241,   -30,  -198 }, // flower_vine_a_0008
    { 9, 1820, 1121,  61, 214,   -27,  -172 }, // flower_vine_a_0007
    { 2, 1992, 1800,  54, 189,   -18,  -144 }, // flower_vine_a_0006
    { 3, 1880, 1214,  61, 157,   -16,  -116 }, // flower_vine_a_0005
    { 0, 1949,  213,  61, 139,   -18,   -98 }, // flower_vine_a_0004
    { 3, 1773, 1949,  55,  95,   -18,   -53 }, // flower_vine_a_0003
    { 2, 1177,  546,  49,  69,   -24,   -26 }, // flower_vine_a_0002
    { 4,  461, 1989,  62,  34,   -32,     8 }, // flower_vine_a_0001
    { 1, 1986,  642,  53,  80,   -26,   -40 }, // flower_vine_b_0002
    { 3, 1992,  880,  53, 104,   -24,   -63 }, // flower_vine_b_0003
    { 7, 1491, 1838,  62, 129,   -25,   -87 }, // flower_vine_b_0004
    { 5, 1372, 1875,  62, 166,   -25,  -125 }, // flower_vine_b_0005
    { 7,  764, 1553,  55, 200,   -26,  -159 }, // flower_vine_b_0006
    { 8, 1982,  326,  61, 249,   -35,  -207 }, // flower_vine_b_0007
    { 8, 1974, 1401,  65, 289,   -31,  -247 }, // flower_vine_b_0008
    { 1, 1919,  415,  65, 307,   -31,  -266 }, // flower_vine_b_0009
    { 8, 1982,    2,  64, 322,   -27,  -279 }, // flower_vine_b_0010
    { 4, 1968,    2,  64, 332,   -30,  -290 }, // flower_vine_b_0011
    { 3, 1967, 1036,  76, 336,   -31,  -294 }, // flower_vine_b_0012
    { 4, 1968,  336,  76, 331,   -31,  -288 }, // flower_vine_b_0013
    { 10, 1964,  399,  73, 329,   -31,  -286 }, // flower_vine_b_0014
    { 10, 1964,  730,  73, 326,   -27,  -283 }, // flower_vine_b_0015
    { 12, 1935,    2,  82, 325,   -30,  -284 }, // flower_vine_b_0016
    { 11, 1933,  649,  88, 325,   -32,  -283 }, // flower_vine_b_0017
    { 11, 1937, 1531,  87, 328,   -31,  -285 }, // flower_vine_b_0018
    { 11, 1933,  649,  88, 325,   -32,  -283 }, // flower_vine_b_0017
    { 12, 1935,    2,  82, 325,   -30,  -284 }, // flower_vine_b_0016
    { 10, 1964,  730,  73, 326,   -27,  -283 }, // flower_vine_b_0015
    { 10, 1964,  399,  73, 329,   -31,  -286 }, // flower_vine_b_0014
    { 4, 1968,  336,  76, 331,   -31,  -288 }, // flower_vine_b_0013
    { 3, 1967, 1036,  76, 336,   -31,  -294 }, // flower_vine_b_0012
    { 4, 1968,    2,  64, 332,   -30,  -290 }, // flower_vine_b_0011
    { 8, 1982,    2,  64, 322,   -27,  -279 }, // flower_vine_b_0010
    { 1, 1919,  415,  65, 307,   -31,  -266 }, // flower_vine_b_0009
    { 8, 1974, 1401,  65, 289,   -31,  -247 }, // flower_vine_b_0008
    { 8, 1982,  326,  61, 249,   -35,  -207 }, // flower_vine_b_0007
    { 7,  764, 1553,  55, 200,   -26,  -159 }, // flower_vine_b_0006
    { 5, 1372, 1875,  62, 166,   -25,  -125 }, // flower_vine_b_0005
    { 7, 1491, 1838,  62, 129,   -25,   -87 }, // flower_vine_b_0004
    { 3, 1992,  880,  53, 104,   -24,   -63 }, // flower_vine_b_0003
    { 1, 1986,  642,  53,  80,   -26,   -40 }, // flower_vine_b_0002
    { 4,  261, 1989,  67,  50,   -37,    -8 }, // flower_vine_b_0001
    { 1, 1997, 1647,  48, 115,   -27,   -76 }, // flower_vine_c_0002
    { 7,  764, 1755,  58, 182,   -39,  -141 }, // flower_vine_c_0003
    { 1, 1986,  415,  54, 225,   -30,  -183 }, // flower_vine_c_0004
    { 13, 1937,  793,  74, 261,   -36,  -219 }, // flower_vine_c_0005
    { 11, 1970,  270,  74, 263,   -37,  -218 }, // flower_vine_c_0006
    { 12, 1935,  329,  82, 293,   -35,  -248 }, // flower_vine_c_0007
    { 9, 1960, 1473,  85, 330,   -41,  -285 }, // flower_vine_c_0008
    { 9, 1960, 1121,  80, 350,   -41,  -307 }, // flower_vine_c_0009
    { 6, 1630, 1655,  79, 373,   -45,  -331 }, // flower_vine_c_0010
    { 6, 1144, 1655,  94, 390,   -55,  -347 }, // flower_vine_c_0011
    { 10, 1940,    2,  95, 395,   -59,  -351 }, // flower_vine_c_0012
    { 7, 1491, 1440, 101, 396,   -64,  -354 }, // flower_vine_c_0013
    { 2, 1910,  451, 107, 396,   -70,  -352 }, // flower_vine_c_0014
    { 10, 1924, 1103, 110, 395,   -71,  -352 }, // flower_vine_c_0015
    { 10, 1924, 1500, 108, 393,   -70,  -349 }, // flower_vine_c_0016
    { 14, 1917,  434, 116, 392,   -75,  -350 }, // flower_vine_c_0017
    { 6, 1021, 1655, 121, 390,   -75,  -348 }, // flower_vine_c_0018
    { 1, 1919,    2, 119, 411,   -74,  -369 }, // flower_vine_c_0019
    { 6, 1021, 1655, 121, 390,   -75,  -348 }, // flower_vine_c_0018
    { 14, 1917,  434, 116, 392,   -75,  -350 }, // flower_vine_c_0017
    { 10, 1924, 1500, 108, 393,   -70,  -349 }, // flower_vine_c_0016
    { 10, 1924, 1103, 110, 395,   -71,  -352 }, // flower_vine_c_0015
    { 2, 1910,  451, 107, 396,   -70,  -352 }, // flower_vine_c_0014
    { 7, 1491, 1440, 101, 396,   -64,  -354 }, // flower_vine_c_0013
    { 10, 1940,    2,  95, 395,   -59,  -351 }, // flower_vine_c_0012
    { 6, 1144, 1655,  94, 390,   -55,  -347 }, // flower_vine_c_0011
    { 6, 1630, 1655,  79, 373,   -45,  -331 }, // flower_vine_c_0010
    { 9, 1960, 1121,  80, 350,   -41,  -307 }, // flower_vine_c_0009
    { 9, 1960, 1473,  85, 330,   -41,  -285 }, // flower_vine_c_0008
    { 12, 1935,  329,  82, 293,   -35,  -248 }, // flower_vine_c_0007
    { 11, 1970,  270,  74, 263,   -37,  -218 }, // flower_vine_c_0006
    { 13, 1937,  793,  74, 261,   -36,  -219 }, // flower_vine_c_0005
    { 1, 1986,  415,  54, 225,   -30,  -183 }, // flower_vine_c_0004
    { 7,  764, 1755,  58, 182,   -39,  -141 }, // flower_vine_c_0003
    { 1, 1997, 1647,  48, 115,   -27,   -76 }, // flower_vine_c_0002
    { 4, 1968,  669,  66,  45,   -34,    -1 }, // flower_vine_c_0001
    { 16, 1449, 1854, 123, 121,   -70,   -58 }, // flower_chomper_death_0003
    { 14,  880, 1829, 224, 201,  -109,  -104 }, // flower_chomper_death_0004
    { 17,  573, 1839, 221, 204,  -105,  -105 }, // flower_chomper_death_0005
    { 18,  194, 1832, 176, 200,   -91,  -103 }, // flower_chomper_death_0006
    { 17, 1503, 1839, 194, 201,   -90,  -109 }, // flower_chomper_death_0007
    { 19,  846, 1796, 219, 230,  -107,  -129 }, // flower_chomper_death_0008
    { 19,  276, 1800, 230, 240,  -107,  -131 }, // flower_chomper_death_0009
    { 20,    2, 1783, 247, 262,  -119,  -144 }, // flower_chomper_death_0010
    { 20,  755, 1777, 257, 265,  -123,  -143 }, // flower_chomper_death_0011
    { 21,  566, 1713, 276, 277,  -127,  -148 }, // flower_chomper_death_0012
    { 21,    2, 1725, 282, 286,  -130,  -152 }, // flower_chomper_death_0013
    { 20, 1141, 1761, 285, 284,  -130,  -147 }, // flower_chomper_death_0014
    { 12, 1907, 1912, 134, 133,   -64,   -72 }, // mini_flower_death_0003
    { 20, 1678, 1770, 244, 276,  -123,  -142 }, // mini_flower_death_0004
    { 19, 1155, 1699, 296, 321,  -139,  -178 }, // mini_flower_death_0005
    { 22,  948, 1089, 341, 370,  -171,  -195 }, // mini_flower_death_0006
    { 22,    2, 1642, 377, 397,  -188,  -205 }, // mini_flower_death_0007
    { 22,  540, 1089, 406, 418,  -202,  -213 }, // mini_flower_death_0008
    { 21,  983, 1555, 420, 435,  -215,  -219 }, // mini_flower_death_0009
    { 18,    2, 1832, 190, 201,   -92,   -96 }, // mini_flower_death_0010
    { 18,  728, 1820, 172, 197,   -88,   -93 }, // mini_flower_death_0011
    { 4, 1875, 1853, 156, 188,   -82,   -83 }, // mini_flower_death_0012
    { 5, 1016, 1875, 192, 164,   -82,   -70 }, // mini_flower_death_0013
    { 15,  540, 1873, 152, 137,   -80,   -66 }, // mini_flower_death_0014
    { 16,  801, 1859, 134, 138,   -76,   -76 }, // mini_flower_death_0015
    { 16, 1322, 1854, 125, 115,   -70,   -56 }, // mini_flower_death_0016
    { 8, 1974, 1965,  67,  71,   -35,   -35 }, // flower_mini_pink_bullet_death_0001
    { 11, 1168, 1953,  86,  89,   -42,   -45 }, // flower_mini_pink_bullet_death_0002
    { 10, 1822, 1103,  96, 101,   -47,   -51 }, // flower_mini_pink_bullet_death_0003
    { 16, 1697, 1853, 110, 107,   -53,   -55 }, // flower_mini_pink_bullet_death_0004
    { 12,  727, 1940, 106, 103,   -53,   -50 }, // flower_mini_pink_bullet_death_0005
    { 0, 1228, 1978, 115,  21,   -57,    -2 }, // flower_boomerang_shadow_0001
    { 0, 1722, 2002, 119,  26,   -59,    -5 }, // flower_boomerang_shadow_0002
    { 0, 1228, 2002, 127,  25,   -65,    -4 }, // flower_boomerang_shadow_0003
    { 5,    2, 1704, 1059,  68,  -534,   -42 }, // flower_bg_water_twinkle_0001
    { 5,    2, 1774, 1059,  68,  -534,   -42 }, // flower_bg_water_twinkle_0002
    { 5,    2, 1568, 1060,  66,  -533,   -40 }, // flower_bg_water_twinkle_0003
    { 5,    2, 1636, 1060,  66,  -533,   -40 }, // flower_bg_water_twinkle_0004
    { 5,    2,  134, 1063,  71,  -533,   -41 }, // flower_bg_water_twinkle_0005
    { 5,    2,  207, 1063,  71,  -533,   -41 }, // flower_bg_water_twinkle_0006
    { 5,    2, 1432, 1061,  66,  -533,   -40 }, // flower_bg_water_twinkle_0007
    { 5,    2, 1500, 1061,  66,  -533,   -40 }, // flower_bg_water_twinkle_0008
    { 4,    2, 1857, 1065,  64,  -533,   -38 }, // flower_bg_water_twinkle_0009
    { 4,    2, 1923, 1065,  64,  -533,   -38 }, // flower_bg_water_twinkle_0010
    { 5,    2,    2, 1064,  64,  -533,   -38 }, // flower_bg_water_twinkle_0011
    { 5,    2,   68, 1064,  64,  -533,   -38 }, // flower_bg_water_twinkle_0012
    { 4,    2, 1719, 1065,  67,  -534,   -41 }, // flower_bg_water_twinkle_0013
    { 4,    2, 1788, 1065,  67,  -534,   -41 }, // flower_bg_water_twinkle_0014
    { 5,    2,  996, 1062,  72,  -535,   -45 }, // flower_bg_water_twinkle_0015
    { 5,    2, 1070, 1062,  72,  -535,   -45 }, // flower_bg_water_twinkle_0016
    { 5,    2,  280, 1063,  70,  -536,   -43 }, // flower_bg_water_twinkle_0017
    { 5,    2,  352, 1063,  70,  -536,   -43 }, // flower_bg_water_twinkle_0018
    { 5,    2,  712, 1063,  69,  -535,   -42 }, // flower_bg_water_twinkle_0019
    { 5,    2,  783, 1063,  69,  -535,   -42 }, // flower_bg_water_twinkle_0020
    { 5,    2, 1292, 1061,  68,  -534,   -42 }, // flower_bg_water_twinkle_0021
    { 5,    2, 1362, 1061,  68,  -534,   -42 }, // flower_bg_water_twinkle_0022
    { 5,    2,  424, 1063,  70,  -535,   -44 }, // flower_bg_water_twinkle_0023
    { 5,    2,  496, 1063,  70,  -535,   -44 }, // flower_bg_water_twinkle_0024
    { 5,    2, 1144, 1062,  72,  -535,   -45 }, // flower_bg_water_twinkle_0025
    { 5,    2, 1218, 1062,  72,  -535,   -45 }, // flower_bg_water_twinkle_0026
    { 5,    2,  568, 1063,  70,  -535,   -43 }, // flower_bg_water_twinkle_0027
    { 5,    2,  640, 1063,  70,  -535,   -43 }, // flower_bg_water_twinkle_0028
    { 5,    2,  854, 1063,  69,  -535,   -42 }, // flower_bg_water_twinkle_0029
    { 5,    2,  925, 1063,  69,  -535,   -42 }, // flower_bg_water_twinkle_0030
    { 4,    2, 1309, 1072,  65,  -535,   -38 }, // flower_bg_water_twinkle_0031
    { 4,    2, 1376, 1072,  65,  -535,   -38 }, // flower_bg_water_twinkle_0032
    { 4,    2, 1443, 1069,  65,  -535,   -38 }, // flower_bg_water_twinkle_0033
    { 4,    2, 1510, 1069,  65,  -535,   -38 }, // flower_bg_water_twinkle_0034
    { 4,    2,  729, 1078,  67,  -542,   -40 }, // flower_bg_water_twinkle_0035
    { 4,    2,  798, 1078,  67,  -542,   -40 }, // flower_bg_water_twinkle_0036
    { 0,    2, 1978, 1084,  67,  -546,   -41 }, // flower_bg_water_twinkle_0037
    { 1,    2, 1928, 1084,  67,  -546,   -41 }, // flower_bg_water_twinkle_0038
    { 4,    2, 1015, 1076,  66,  -537,   -40 }, // flower_bg_water_twinkle_0039
    { 4,    2, 1083, 1076,  66,  -537,   -40 }, // flower_bg_water_twinkle_0040
    { 4,    2, 1151, 1074,  77,  -537,   -40 }, // flower_bg_water_twinkle_0041
    { 4,    2, 1230, 1074,  77,  -537,   -40 }, // flower_bg_water_twinkle_0042
    { 4,    2,  867, 1077,  72,  -539,   -40 }, // flower_bg_water_twinkle_0043
    { 4,    2,  941, 1077,  72,  -539,   -40 }, // flower_bg_water_twinkle_0044
    { 4,    2, 1577, 1065,  69,  -539,   -40 }, // flower_bg_water_twinkle_0045
    { 4,    2, 1648, 1065,  69,  -539,   -40 }, // flower_bg_water_twinkle_0046
    { 0,    2, 1495, 1414, 481,  -707,  -240 }, // flower_bg_sky
    { 10, 1373, 1971,  79,  73,   -40,   -36 }, // flower_bg_sun
    { 0,    2,    2, 1525, 350,  -762,  -175 }, // flower_bg_clouds_b
    { 1,    2,    2, 1400, 201,  -700,  -100 }, // flower_bg_clouds_a
    { 1,    2,  205, 1390, 525,  -695,  -262 }, // flower_bg_hills
    { 3,    2, 1900, 1107, 136,  -554,   -68 }, // flower_bg_sea
    { 0,    2,  668, 1448, 825,  -724,  -412 }, // flower_bg_main
    { 0,    2,  354, 1466, 312,  -733,  -156 }, // flower_bg_fg
    { 7,  402,    2, 431, 820,  -216,  -410 }, // flower_bg_fg-bush
};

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
