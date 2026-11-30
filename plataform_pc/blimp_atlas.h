#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int BLIMP_ATLAS_PAGES = 36;

enum BlimpAnim {
    BL_0_INTROSTART = 0,
    BL_1_DASHSTART = 1,
    BL_2_DASHHOLD = 2,
    BL_3_DASHFINISH = 3,
    BL_4_DASHDEFLATE = 4,
    BL_5_DASHDASHING = 5,
    BL_6_SUMMONSTART = 6,
    BL_7_SUMMONFINISH = 7,
    BL_8_TORNADOSTART = 8,
    BL_9_TORNADOHOLD = 9,
    BL_10_TORNADOFINISH = 10,
    BL_11_SHOOTSTART = 11,
    BL_12_SHOOTEND = 12,
    BL_13_DEATH = 13,
    BL_14_TAURUSIDLE = 14,
    BL_15_TAURUSATTACK = 15,
    BL_16_GEMINI = 16,
    BL_17_IDLE = 17,
    BL_18_INTROCONTINUE = 18,
    BL_19_INTROEND = 19,
    BL_20_APPEAR = 20,
    BL_21_SAGITTARIUSIDLE = 21,
    BL_22_SAGITTARIUSATTACK = 22,
    BL_23_SAGITTARIUSATTACKSTART = 23,
    BL_24_SAGITTARIUSATTACKLOOP = 24,
    BL_25_GEMINIATTACK = 25,
    BL_26_GEMINICONTINUE = 26,
    BL_27_ANIMLEVELFLYINGBLIMPBLIMPDASHEFFECT = 27,
    BL_L1_0_OFF = 28,
    BL_L1_1_BIGCLOUD = 29,
    BL_L1_2_DASHSMOKE = 30,
    BL_L2_0_SAGOFF = 31,
    BL_L2_1_SAGCLOUD = 32,
    BL_L3_0_OFF = 33,
    BL_L3_1_SPHERELEAVE = 34,
    BL_L3_2_SPHEREREAPPEAR = 35,
    BL_L3_3_SPHEREIDLE = 36,
    BC_0_OFF = 37,
    BC_1_SAGITTARIUS = 38,
    BC_2_GEMINI = 39,
    BC_3_TAURUS = 40,
    BM_0_MOONMORPHSTART = 41,
    BM_1_MORPHCRAZYA = 42,
    BM_2_MORPHDARKEN = 43,
    BM_3_MORPHCRAZYB = 44,
    BM_4_MORPHEND = 45,
    BM_5_MOONIDLE = 46,
    BM_6_MOONDEATH = 47,
    BM_7_MOONANTICIPATION = 48,
    BM_8_MOONATTACK = 49,
    BM_9_MOONATTACKLOOP = 50,
    BM_10_MOONATTACKTOIDLE = 51,
    BM_L1_0_OFF = 52,
    BM_L1_1_MOONSMOKE = 53,
    BE_0_ENEMYIDLE = 54,
    BE_1_ENEMYTURN = 55,
    BE_2_ENEMYATTACK = 56,
    BE_3_ENEMYEXPLODE = 57,
    BE_4_OFF = 58,
    BB_0_BULLET1 = 59,
    BB_1_BULLET2 = 60,
    BB_2_BULLET3 = 61,
    BB_3_BULLET1DEATH = 62,
    BB_4_BULLET2DEATH = 63,
    BB_5_BULLET3DEATH = 64,
    BP_0_BULLET1 = 65,
    BP_1_BULLET2 = 66,
    BP_2_BULLET1DEATH = 67,
    BP_3_BULLET2DEATH = 68,
    BS_0_HASTART = 69,
    BS_1_HA = 70,
    BT_0_TORNADOSTART = 71,
    BT_1_TORNADOLOOP = 72,
    BGS_0_MOVE = 73,
    BGS_1_DEAD = 74,
    BAR_0_ARROW = 75,
    BAR_1_ANIMLEVELFLYINGBLIMPARROWDEATH = 76,
    BG_0_SPHEREINTRO = 77,
    BG_1_SPHEREATTACK = 78,
    BG_2_SPHERELEAVE = 79,
    BG_L1_0_OFF = 80,
    BG_L1_1_SPHERELARGEFX = 81,
    BGJ_0_ANIMLEVELFLYINGBLIMPGEMINIPROJECTILE = 82,
    BUA_0_OFF = 83,
    BUA_1_WARNING = 84,
    BUA_2_BEAMSTART = 85,
    BUA_3_BEAM = 86,
    BUA_4_BEAMEND = 87,
    BUA_L1_0_MOVE = 88,
    BUB_0_OFF = 89,
    BUB_1_BEAMSTART = 90,
    BUB_2_BEAM = 91,
    BUB_3_BEAMEND = 92,
    BUB_4_WARNING = 93,
    BUB_L1_0_MOVE = 94,
    BSA_0_ANIMLEVELFLYINGBLIMPSTARA = 95,
    BSB_0_ANIMLEVELFLYINGBLIMPSTARB = 96,
    BSC_0_ANIMLEVELFLYINGBLIMPSTARC = 97,
    BDX_0_ANIMLEVELFLYINGBLIMPDASHEXPLOSION = 98,
    BSX_0_SMALLFX = 99,
    BSX_1_OFF = 100,
    BFX_0_ANIMLEVELFLYINGBLIMPSTARFX = 101,
    BEX_0_PICK = 102,
    BEX_1_EFFECT2 = 103,
    BEX_2_EFFECT3 = 104,
    BEX_3_EFFECT1 = 105,
    BTR_0_PICK = 106,
    BTR_1_TRAIL2 = 107,
    BTR_2_TRAIL3 = 108,
    BTR_3_TRAIL1 = 109,
    PL_0_IDLE = 110,
    PL_1_UP = 111,
    PL_2_DOWN = 112,
    PL_3_UPIDLE = 113,
    PL_4_DOWNIDLE = 114,
    PL_5_UPBACK = 115,
    PL_6_DOWNBACK = 116,
    PL_7_PARRY = 117,
    PL_8_SHRINKIN = 118,
    PL_9_SHRINKOUT = 119,
    PL_10_EXUP = 120,
    PL_11_EXDOWN = 121,
    PL_12_EXEND = 122,
    PL_13_PARRYEND = 123,
    PL_14_STONEIDLE = 124,
    PL_15_STONESHAKEA = 125,
    PL_16_BREAKOUT = 126,
    PL_17_STONESHAKEB = 127,
    PL_18_STONESHAKEC = 128,
    PL_19_STONESHAKED = 129,
    PL_20_STONESHAKEE = 130,
    PL_21_INTRO = 131,
    PL_22_INTROALT = 132,
    PL_23_OFF = 133,
    PL_24_PARRYPLUS = 134,
    PL_25_PARRYATTACK = 135,
    PL_26_PARRYATTACKEND = 136,
    PL_27_INTROCHALICECUPHEAD = 137,
    PL_28_INTROCHALICECUPHEADFAIL = 138,
    PL_29_INTROCHALICEMUGMAN = 139,
    PL_30_INTROCHALICEMUGMANFAIL = 140,
    PL_31_INTROCHALICECUPHEADP2 = 141,
    PL_32_INTROCHALICEMUGMANP2 = 142,
    PL_L1_0_IDLE = 143,
    PL_L1_1_UP = 144,
    PL_L1_2_DOWN = 145,
    PL_L1_3_UPIDLE = 146,
    PL_L1_4_DOWNIDLE = 147,
    PL_L1_5_UPBACK = 148,
    PL_L1_6_DOWNBACK = 149,
    PL_L1_7_PARRY = 150,
    PL_L1_8_SHRINKIN = 151,
    PL_L1_9_SHRINKOUT = 152,
    PL_L1_10_EXUP = 153,
    PL_L1_11_EXDOWN = 154,
    PL_L1_12_EXEND = 155,
    PL_L1_13_PARRYEND = 156,
    PL_L1_14_STONEIDLE = 157,
    PL_L1_15_STONESHAKEA = 158,
    PL_L1_16_BREAKOUT = 159,
    PL_L1_17_STONESHAKEB = 160,
    PL_L1_18_STONESHAKEC = 161,
    PL_L1_19_STONESHAKED = 162,
    PL_L1_20_STONESHAKEE = 163,
    PL_L1_21_INTRO = 164,
    PL_L1_22_INTROALT = 165,
    PL_L1_23_OFF = 166,
    PL_L1_24_PARRYPLUS = 167,
    PL_L1_25_PARRYATTACK = 168,
    PL_L1_26_PARRYATTACKEND = 169,
    PL_L1_27_INTROCHALICECUPHEAD = 170,
    PL_L1_28_INTROCHALICECUPHEADFAIL = 171,
    PL_L1_29_INTROCHALICEMUGMAN = 172,
    PL_L1_30_INTROCHALICEMUGMANFAIL = 173,
    PL_L1_31_INTROCHALICECUPHEADP2 = 174,
    PL_L1_32_INTROCHALICEMUGMANP2 = 175,
    PL_L2_0_IDLE = 176,
    PL_L2_1_UP = 177,
    PL_L2_2_DOWN = 178,
    PL_L2_3_UPIDLE = 179,
    PL_L2_4_DOWNIDLE = 180,
    PL_L2_5_UPBACK = 181,
    PL_L2_6_DOWNBACK = 182,
    PL_L2_7_PARRY = 183,
    PL_L2_8_SHRINKIN = 184,
    PL_L2_9_SHRINKOUT = 185,
    PL_L2_10_EXUP = 186,
    PL_L2_11_EXDOWN = 187,
    PL_L2_12_EXEND = 188,
    PL_L2_13_PARRYEND = 189,
    PL_L2_14_STONEIDLE = 190,
    PL_L2_15_STONESHAKEA = 191,
    PL_L2_16_BREAKOUT = 192,
    PL_L2_17_STONESHAKEB = 193,
    PL_L2_18_STONESHAKEC = 194,
    PL_L2_19_STONESHAKED = 195,
    PL_L2_20_STONESHAKEE = 196,
    PL_L2_21_INTRO = 197,
    PL_L2_22_INTROALT = 198,
    PL_L2_23_OFF = 199,
    PL_L2_24_PARRYPLUS = 200,
    PL_L2_25_PARRYATTACK = 201,
    PL_L2_26_PARRYATTACKEND = 202,
    PL_L2_27_INTROCHALICECUPHEAD = 203,
    PL_L2_28_INTROCHALICECUPHEADFAIL = 204,
    PL_L2_29_INTROCHALICEMUGMAN = 205,
    PL_L2_30_INTROCHALICEMUGMANFAIL = 206,
    PL_L2_31_INTROCHALICECUPHEADP2 = 207,
    PL_L2_32_INTROCHALICEMUGMANP2 = 208,
    PD_0_START = 209,
    PD_1_PLANESTART = 210,
    PD_2_PLANEIDLE = 211,
    PD_3_PLANEREVIVEPARRY = 212,
    PD_4_PLANEREVIVESTEAL = 213,
    PD_5_PLANEIDLENOPARRY = 214,
    PW_0_ISCH = 215,
    PW_1_B = 216,
    PW_2_C = 217,
    PW_3_DIE = 218,
    PW_4_AMM = 219,
    PW_5_BMM = 220,
    PW_6_CMM = 221,
    PW_7_A = 222,
    PLS_0_IDLE = 223,
    PLS_1_UP = 224,
    PLS_2_DOWN = 225,
    PLS_3_UPIDLE = 226,
    PLS_4_DOWNIDLE = 227,
    PLS_5_UPBACK = 228,
    PLS_6_DOWNBACK = 229,
    PLS_7_PARRY = 230,
    PLS_8_SHRINKIN = 231,
    PLS_9_SHRINKOUT = 232,
    PLS_10_EXUP = 233,
    PLS_11_EXDOWN = 234,
    PLS_12_EXEND = 235,
    PLS_13_PARRYEND = 236,
    PLS_14_STONEIDLE = 237,
    PLS_15_STONESHAKEA = 238,
    PLS_16_BREAKOUT = 239,
    PLS_17_STONESHAKEB = 240,
    PLS_18_STONESHAKEC = 241,
    PLS_19_STONESHAKED = 242,
    PLS_20_STONESHAKEE = 243,
    PLS_21_INTRO = 244,
    PLS_22_INTROALT = 245,
    PLS_23_OFF = 246,
    PLS_24_PARRYPLUS = 247,
    PLS_25_PARRYATTACK = 248,
    PLS_26_PARRYATTACKEND = 249,
    PLS_27_INTROCHALICECUPHEAD = 250,
    PLS_28_INTROCHALICECUPHEADFAIL = 251,
    PLS_29_INTROCHALICEMUGMAN = 252,
    PLS_30_INTROCHALICEMUGMANFAIL = 253,
    PLS_31_INTROCHALICECUPHEADP2 = 254,
    PLS_32_INTROCHALICEMUGMANP2 = 255,
    BSZ_SMALL_CLOUD = 256,
    BSZ_STAR_PINK = 257,
    BSZ_STAR_PINK_FX = 258,
    BSZ_PEASHOT = 259,
    BSZ_MUZZLE = 260,
    BSZ_PLANE_SHRINK_A = 261,
    BBG_SKY = 262,
    BBG_SKY_NIGHT = 263,
    BBG_CLOUDS_0001 = 264,
    BBG_CLOUDS_0002 = 265,
    BBG_CLOUDS_0003 = 266,
    BBG_CLOUDS_0004 = 267,
    BBG_CLOUDS_0005 = 268,
    BBG_CLOUDS_NIGHT_0001 = 269,
    BBG_CLOUDS_NIGHT_0002 = 270,
    BBG_CLOUDS_NIGHT_0003 = 271,
    BBG_CLOUDS_NIGHT_0004 = 272,
    BBG_MIST_0001 = 273,
    BBG_MIST_0002 = 274,
    BBG_MIST_0003 = 275,
    BBG_MIST_NIGHT_0001 = 276,
    BBG_MIST_NIGHT_0002 = 277,
    BBG_MIST_NIGHT_0003 = 278,
    BBG_DARK_HILLS = 279,
    BBG_DARK_HILLS_NIGHT = 280,
    BBG_LIGHT_HILLS = 281,
    BBG_LIGHT_HILLS_NIGHT = 282,
    BBG_STARS_NIGHT_0001 = 283,
    BBG_STARS_NIGHT_0002 = 284,
    BBG_STARS_NIGHT_0003 = 285,
    BBG_TWINKLE_NIGHT_0001 = 286,
    BBG_TWINKLE_NIGHT_0002 = 287,
    BBG_TWINKLE_NIGHT_0003 = 288,
    BBG_MEDIUM_FOREST_0001 = 289,
    BBG_MEDIUM_FOREST_NIGHT_0001 = 290,
    BBG_MEDIUM_FOREST_0002 = 291,
    BBG_MEDIUM_FOREST_NIGHT_0002 = 292,
    BBG_MEDIUM_FOREST_0003 = 293,
    BBG_MEDIUM_FOREST_NIGHT_0003 = 294,
    BBG_MEDIUM_FOREST_0004 = 295,
    BBG_MEDIUM_FOREST_NIGHT_0004 = 296,
    BBG_SMALL_FOREST_A_0000 = 297,
    BBG_SMALL_FOREST_A_NIGHT_0000 = 298,
    BBG_SMALL_FOREST_A_0001 = 299,
    BBG_SMALL_FOREST_A_NIGHT_0001 = 300,
    BBG_SMALL_FOREST_A_0002 = 301,
    BBG_SMALL_FOREST_A_NIGHT_0002 = 302,
    BBG_SMALL_FOREST_A_0002B = 303,
    BBG_SMALL_FOREST_A_NIGHT_0002B = 304,
    BBG_SMALL_FOREST_A_0003 = 305,
    BBG_SMALL_FOREST_A_NIGHT_0003 = 306,
    BBG_SMALL_FOREST_A_0004 = 307,
    BBG_SMALL_FOREST_A_NIGHT_0004 = 308,
    BBG_LARGE_FOREST_0000 = 309,
    BBG_LARGE_FOREST_NIGHT_0000 = 310,
    BBG_LARGE_FOREST_0001 = 311,
    BBG_LARGE_FOREST_NIGHT_0001 = 312,
    BBG_LARGE_FOREST_0002 = 313,
    BBG_LARGE_FOREST_NIGHT_0002 = 314,
    BBG_LARGE_FOREST_0002B = 315,
    BBG_LARGE_FOREST_NIGHT_0002B = 316,
    BBG_LARGE_FOREST_0003 = 317,
    BBG_LARGE_FOREST_NIGHT_0003 = 318,
    BBG_LARGE_FOREST_0003B = 319,
    BBG_LARGE_FOREST_NIGHT_0003B = 320,
    BBG_LARGE_FOREST_0004 = 321,
    BBG_LARGE_FOREST_NIGHT_0004 = 322,
    BBG_SMALL_FOREST_B_0001 = 323,
    BBG_SMALL_FOREST_B_NIGHT_0001 = 324,
    BBG_SMALL_FOREST_B_0002 = 325,
    BBG_SMALL_FOREST_B_NIGHT_0002 = 326,
    BBG_SMALL_FOREST_B_0003 = 327,
    BBG_SMALL_FOREST_B_NIGHT_0003 = 328,
    BBG_SMALL_FOREST_B_0004 = 329,
    BBG_SMALL_FOREST_B_NIGHT_0004 = 330,
    BBG_MAIN_GROUND_0001 = 331,
    BBG_MAIN_GROUND_NIGHT_0001 = 332,
    BBG_MAIN_GROUND_0002 = 333,
    BBG_MAIN_GROUND_NIGHT_0002 = 334,
    BBG_FOREGROUND_BUNNY = 335,
    BBG_FOREGROUND_BUNNY_EARS_NIGHT = 336,
    BBG_FOREGROUND_INSTRUMENT = 337,
    BBG_FOREGROUND_INSTRUMENT_NIGHT = 338,
    BBG_FOREGROUND_MIRROR = 339,
    BBG_FOREGROUND_MIRROR_NIGHT = 340,
    BBG_FOREGROUND_RECIEVER = 341,
    BBG_FOREGROUND_RECIEVER_NIGHT = 342,
    BBG_FOREGROUND_SOCK = 343,
    BBG_FOREGROUND_SOCK_NIGHT = 344,
    BBG_FOREGROUND_TOWER = 345,
    BBG_FOREGROUND_TOWER_NIGHT = 346,
    BLIMP_ANIM_COUNT = 347
};

static const SpriteAnimDef BLIMP_ANIMS[BLIMP_ANIM_COUNT] = {
    {   0,  33, 24.0f, false }, // BL_0_INTROSTART
    {  33,  11, 24.0f, false }, // BL_1_DASHSTART
    {  44,   2, 24.0f, true  }, // BL_2_DASHHOLD
    {  46,   4, 24.0f, true  }, // BL_3_DASHFINISH
    {  50,   7, 24.0f, false }, // BL_4_DASHDEFLATE
    {  57,   1, 24.0f, false }, // BL_5_DASHDASHING
    {  58,  15, 24.0f, true  }, // BL_6_SUMMONSTART
    {  73,   6, 24.0f, false }, // BL_7_SUMMONFINISH
    {  79,  29, 24.0f, false }, // BL_8_TORNADOSTART
    { 108,   8, 24.0f, true  }, // BL_9_TORNADOHOLD
    { 116,   3, 24.0f, false }, // BL_10_TORNADOFINISH
    { 119,   5, 24.0f, false }, // BL_11_SHOOTSTART
    { 124,  14, 24.0f, false }, // BL_12_SHOOTEND
    { 138,  12, 24.0f, true  }, // BL_13_DEATH
    { 150,  17, 24.0f, true  }, // BL_14_TAURUSIDLE
    { 167,  21, 24.0f, false }, // BL_15_TAURUSATTACK
    { 188,  11, 24.0f, false }, // BL_16_GEMINI
    { 199,  21, 24.0f, true  }, // BL_17_IDLE
    { 220,  10, 24.0f, false }, // BL_18_INTROCONTINUE
    { 230,  28, 24.0f, false }, // BL_19_INTROEND
    { 258,  14, 24.0f, false }, // BL_20_APPEAR
    { 272,  12, 24.0f, true  }, // BL_21_SAGITTARIUSIDLE
    { 284,   9, 24.0f, false }, // BL_22_SAGITTARIUSATTACK
    { 293,   3, 24.0f, false }, // BL_23_SAGITTARIUSATTACKSTART
    { 296,   2, 24.0f, true  }, // BL_24_SAGITTARIUSATTACKLOOP
    { 298,  46, 24.0f, false }, // BL_25_GEMINIATTACK
    { 344,  21, 24.0f, false }, // BL_26_GEMINICONTINUE
    { 365,   6, 24.0f, true  }, // BL_27_ANIMLEVELFLYINGBLIMPBLIMPDASHEFFECT
    { 371,   0, 24.0f, false }, // BL_L1_0_OFF
    { 371,  19, 24.0f, false }, // BL_L1_1_BIGCLOUD
    { 390,   6, 24.0f, true  }, // BL_L1_2_DASHSMOKE
    { 396,   0, 24.0f, false }, // BL_L2_0_SAGOFF
    { 396,  12, 24.0f, true  }, // BL_L2_1_SAGCLOUD
    { 408,   0, 24.0f, false }, // BL_L3_0_OFF
    { 408,  15, 24.0f, false }, // BL_L3_1_SPHERELEAVE
    { 423,   8, 24.0f, false }, // BL_L3_2_SPHEREREAPPEAR
    { 431,  32, 24.0f, true  }, // BL_L3_3_SPHEREIDLE
    { 463,   0, 24.0f, false }, // BC_0_OFF
    { 463,   3, 12.0f, true  }, // BC_1_SAGITTARIUS
    { 466,   3, 12.0f, true  }, // BC_2_GEMINI
    { 469,   3, 12.0f, true  }, // BC_3_TAURUS
    { 472,   1, 24.0f, false }, // BM_0_MOONMORPHSTART
    { 473,   6, 24.0f, true  }, // BM_1_MORPHCRAZYA
    { 479,   8, 24.0f, false }, // BM_2_MORPHDARKEN
    { 487,  12, 24.0f, true  }, // BM_3_MORPHCRAZYB
    { 499,  35, 24.0f, false }, // BM_4_MORPHEND
    { 534,  16, 24.0f, true  }, // BM_5_MOONIDLE
    { 550,  16, 24.0f, true  }, // BM_6_MOONDEATH
    { 566,   6, 24.0f, true  }, // BM_7_MOONANTICIPATION
    { 572,   7, 24.0f, false }, // BM_8_MOONATTACK
    { 579,   8, 24.0f, true  }, // BM_9_MOONATTACKLOOP
    { 587,   6, 24.0f, false }, // BM_10_MOONATTACKTOIDLE
    { 593,   0, 24.0f, false }, // BM_L1_0_OFF
    { 593,  15, 24.0f, false }, // BM_L1_1_MOONSMOKE
    { 608,  12, 24.0f, true  }, // BE_0_ENEMYIDLE
    { 620,   8, 24.0f, false }, // BE_1_ENEMYTURN
    { 628,  17, 24.0f, false }, // BE_2_ENEMYATTACK
    { 645,  15, 24.0f, false }, // BE_3_ENEMYEXPLODE
    { 660,   0, 24.0f, false }, // BE_4_OFF
    { 660,   8, 24.0f, true  }, // BB_0_BULLET1
    { 668,   6, 24.0f, true  }, // BB_1_BULLET2
    { 674,  10, 24.0f, true  }, // BB_2_BULLET3
    { 684,   0, 24.0f, false }, // BB_3_BULLET1DEATH
    { 684,   0, 24.0f, false }, // BB_4_BULLET2DEATH
    { 684,   0, 24.0f, false }, // BB_5_BULLET3DEATH
    { 684,   6, 24.0f, true  }, // BP_0_BULLET1
    { 690,   8, 24.0f, true  }, // BP_1_BULLET2
    { 698,   0, 24.0f, false }, // BP_2_BULLET1DEATH
    { 698,   0, 24.0f, false }, // BP_3_BULLET2DEATH
    { 698,   6, 24.0f, true  }, // BS_0_HASTART
    { 704,   7, 24.0f, true  }, // BS_1_HA
    { 711,  18, 24.0f, false }, // BT_0_TORNADOSTART
    { 729,  16, 24.0f, true  }, // BT_1_TORNADOLOOP
    { 745,  13, 24.0f, true  }, // BGS_0_MOVE
    { 758,  16, 24.0f, false }, // BGS_1_DEAD
    { 774,   8, 24.0f, true  }, // BAR_0_ARROW
    { 782,   0, 24.0f, false }, // BAR_1_ANIMLEVELFLYINGBLIMPARROWDEATH
    { 782,   7, 24.0f, false }, // BG_0_SPHEREINTRO
    { 789,   4, 24.0f, true  }, // BG_1_SPHEREATTACK
    { 793,   8, 24.0f, true  }, // BG_2_SPHERELEAVE
    { 801,   0, 24.0f, false }, // BG_L1_0_OFF
    { 801,   4, 24.0f, true  }, // BG_L1_1_SPHERELARGEFX
    { 805,  10, 24.0f, false }, // BGJ_0_ANIMLEVELFLYINGBLIMPGEMINIPROJECTILE
    { 815,   0, 24.0f, false }, // BUA_0_OFF
    { 815,   9, 24.0f, false }, // BUA_1_WARNING
    { 824,   2, 24.0f, false }, // BUA_2_BEAMSTART
    { 826,   5, 24.0f, true  }, // BUA_3_BEAM
    { 831,   8, 24.0f, false }, // BUA_4_BEAMEND
    { 839,  16, 24.0f, true  }, // BUA_L1_0_MOVE
    { 855,   0, 24.0f, false }, // BUB_0_OFF
    { 855,   2, 24.0f, false }, // BUB_1_BEAMSTART
    { 857,   5, 24.0f, true  }, // BUB_2_BEAM
    { 862,   8, 24.0f, false }, // BUB_3_BEAMEND
    { 870,   9, 24.0f, false }, // BUB_4_WARNING
    { 879,  16, 24.0f, true  }, // BUB_L1_0_MOVE
    { 895,  16, 24.0f, true  }, // BSA_0_ANIMLEVELFLYINGBLIMPSTARA
    { 911,   7, 24.0f, true  }, // BSB_0_ANIMLEVELFLYINGBLIMPSTARB
    { 918,  13, 24.0f, true  }, // BSC_0_ANIMLEVELFLYINGBLIMPSTARC
    { 931,  16, 24.0f, true  }, // BDX_0_ANIMLEVELFLYINGBLIMPDASHEXPLOSION
    { 947,   8, 24.0f, false }, // BSX_0_SMALLFX
    { 955,   0, 24.0f, false }, // BSX_1_OFF
    { 955,   8, 24.0f, true  }, // BFX_0_ANIMLEVELFLYINGBLIMPSTARFX
    { 963,   0, 24.0f, false }, // BEX_0_PICK
    { 963,  15, 24.0f, true  }, // BEX_1_EFFECT2
    { 978,  12, 24.0f, true  }, // BEX_2_EFFECT3
    { 990,  13, 24.0f, true  }, // BEX_3_EFFECT1
    { 1003,   0, 24.0f, false }, // BTR_0_PICK
    { 1003,  13, 24.0f, false }, // BTR_1_TRAIL2
    { 1016,  13, 24.0f, false }, // BTR_2_TRAIL3
    { 1029,  13, 24.0f, false }, // BTR_3_TRAIL1
    { 1042,   4, 24.0f, true  }, // PL_0_IDLE
    { 1046,   9, 24.0f, true  }, // PL_1_UP
    { 1055,   9, 24.0f, true  }, // PL_2_DOWN
    { 1064,   4, 24.0f, true  }, // PL_3_UPIDLE
    { 1068,   4, 24.0f, true  }, // PL_4_DOWNIDLE
    { 1072,   4, 24.0f, true  }, // PL_5_UPBACK
    { 1076,   4, 24.0f, true  }, // PL_6_DOWNBACK
    { 1080,   9, 30.0f, true  }, // PL_7_PARRY
    { 1089,   4, 30.0f, true  }, // PL_8_SHRINKIN
    { 1093,   4, 30.0f, true  }, // PL_9_SHRINKOUT
    { 1097,  11, 24.0f, true  }, // PL_10_EXUP
    { 1108,  11, 24.0f, true  }, // PL_11_EXDOWN
    { 1119,  10, 24.0f, true  }, // PL_12_EXEND
    { 1129,  11, 30.0f, true  }, // PL_13_PARRYEND
    { 1140,   3, 12.0f, true  }, // PL_14_STONEIDLE
    { 1143,   1, 24.0f, true  }, // PL_15_STONESHAKEA
    { 1144,   2, 24.0f, true  }, // PL_16_BREAKOUT
    { 1146,   1, 24.0f, false }, // PL_17_STONESHAKEB
    { 1147,   1, 24.0f, false }, // PL_18_STONESHAKEC
    { 1148,   1, 24.0f, false }, // PL_19_STONESHAKED
    { 1149,   1, 24.0f, false }, // PL_20_STONESHAKEE
    { 1150,  43, 24.0f, true  }, // PL_21_INTRO
    { 1193,  52, 24.0f, true  }, // PL_22_INTROALT
    { 1245,   0, 24.0f, false }, // PL_23_OFF
    { 1245,   9, 30.0f, true  }, // PL_24_PARRYPLUS
    { 1254,   9, 30.0f, true  }, // PL_25_PARRYATTACK
    { 1263,  11, 30.0f, true  }, // PL_26_PARRYATTACKEND
    { 1274,   0, 24.0f, false }, // PL_27_INTROCHALICECUPHEAD
    { 1274,   0, 24.0f, false }, // PL_28_INTROCHALICECUPHEADFAIL
    { 1274,   0, 24.0f, false }, // PL_29_INTROCHALICEMUGMAN
    { 1274,   0, 24.0f, false }, // PL_30_INTROCHALICEMUGMANFAIL
    { 1274,   0, 24.0f, false }, // PL_31_INTROCHALICECUPHEADP2
    { 1274,   0, 24.0f, false }, // PL_32_INTROCHALICEMUGMANP2
    { 1274,   4, 24.0f, true  }, // PL_L1_0_IDLE
    { 1278,   9, 24.0f, true  }, // PL_L1_1_UP
    { 1287,   9, 24.0f, true  }, // PL_L1_2_DOWN
    { 1296,   4, 24.0f, true  }, // PL_L1_3_UPIDLE
    { 1300,   4, 24.0f, true  }, // PL_L1_4_DOWNIDLE
    { 1304,   4, 24.0f, true  }, // PL_L1_5_UPBACK
    { 1308,   4, 24.0f, true  }, // PL_L1_6_DOWNBACK
    { 1312,   9, 30.0f, true  }, // PL_L1_7_PARRY
    { 1321,   4, 30.0f, true  }, // PL_L1_8_SHRINKIN
    { 1325,   4, 30.0f, true  }, // PL_L1_9_SHRINKOUT
    { 1329,  11, 24.0f, true  }, // PL_L1_10_EXUP
    { 1340,  11, 24.0f, true  }, // PL_L1_11_EXDOWN
    { 1351,  10, 24.0f, true  }, // PL_L1_12_EXEND
    { 1361,  11, 30.0f, true  }, // PL_L1_13_PARRYEND
    { 1372,   3, 12.0f, true  }, // PL_L1_14_STONEIDLE
    { 1375,   1, 24.0f, true  }, // PL_L1_15_STONESHAKEA
    { 1376,   2, 24.0f, true  }, // PL_L1_16_BREAKOUT
    { 1378,   1, 24.0f, false }, // PL_L1_17_STONESHAKEB
    { 1379,   1, 24.0f, false }, // PL_L1_18_STONESHAKEC
    { 1380,   1, 24.0f, false }, // PL_L1_19_STONESHAKED
    { 1381,   1, 24.0f, false }, // PL_L1_20_STONESHAKEE
    { 1382,  43, 24.0f, true  }, // PL_L1_21_INTRO
    { 1425,  52, 24.0f, true  }, // PL_L1_22_INTROALT
    { 1477,   0, 24.0f, false }, // PL_L1_23_OFF
    { 1477,   9, 30.0f, true  }, // PL_L1_24_PARRYPLUS
    { 1486,   9, 30.0f, true  }, // PL_L1_25_PARRYATTACK
    { 1495,  11, 30.0f, true  }, // PL_L1_26_PARRYATTACKEND
    { 1506,   0, 24.0f, false }, // PL_L1_27_INTROCHALICECUPHEAD
    { 1506,   0, 24.0f, false }, // PL_L1_28_INTROCHALICECUPHEADFAIL
    { 1506,   0, 24.0f, false }, // PL_L1_29_INTROCHALICEMUGMAN
    { 1506,   0, 24.0f, false }, // PL_L1_30_INTROCHALICEMUGMANFAIL
    { 1506,   0, 24.0f, false }, // PL_L1_31_INTROCHALICECUPHEADP2
    { 1506,   0, 24.0f, false }, // PL_L1_32_INTROCHALICEMUGMANP2
    { 1506,   4, 24.0f, true  }, // PL_L2_0_IDLE
    { 1510,   9, 24.0f, true  }, // PL_L2_1_UP
    { 1519,   9, 24.0f, true  }, // PL_L2_2_DOWN
    { 1528,   4, 24.0f, true  }, // PL_L2_3_UPIDLE
    { 1532,   4, 24.0f, true  }, // PL_L2_4_DOWNIDLE
    { 1536,   4, 24.0f, true  }, // PL_L2_5_UPBACK
    { 1540,   4, 24.0f, true  }, // PL_L2_6_DOWNBACK
    { 1544,   9, 30.0f, true  }, // PL_L2_7_PARRY
    { 1553,   4, 30.0f, true  }, // PL_L2_8_SHRINKIN
    { 1557,   4, 30.0f, true  }, // PL_L2_9_SHRINKOUT
    { 1561,  11, 24.0f, true  }, // PL_L2_10_EXUP
    { 1572,  11, 24.0f, true  }, // PL_L2_11_EXDOWN
    { 1583,  10, 24.0f, true  }, // PL_L2_12_EXEND
    { 1593,  11, 30.0f, true  }, // PL_L2_13_PARRYEND
    { 1604,   3, 12.0f, true  }, // PL_L2_14_STONEIDLE
    { 1607,   1, 24.0f, true  }, // PL_L2_15_STONESHAKEA
    { 1608,   2, 24.0f, true  }, // PL_L2_16_BREAKOUT
    { 1610,   1, 24.0f, false }, // PL_L2_17_STONESHAKEB
    { 1611,   1, 24.0f, false }, // PL_L2_18_STONESHAKEC
    { 1612,   1, 24.0f, false }, // PL_L2_19_STONESHAKED
    { 1613,   1, 24.0f, false }, // PL_L2_20_STONESHAKEE
    { 1614,  43, 24.0f, true  }, // PL_L2_21_INTRO
    { 1657,  52, 24.0f, true  }, // PL_L2_22_INTROALT
    { 1709,   0, 24.0f, false }, // PL_L2_23_OFF
    { 1709,   9, 30.0f, true  }, // PL_L2_24_PARRYPLUS
    { 1718,   9, 30.0f, true  }, // PL_L2_25_PARRYATTACK
    { 1727,  11, 30.0f, true  }, // PL_L2_26_PARRYATTACKEND
    { 1738,   0, 24.0f, false }, // PL_L2_27_INTROCHALICECUPHEAD
    { 1738,   0, 24.0f, false }, // PL_L2_28_INTROCHALICECUPHEADFAIL
    { 1738,   0, 24.0f, false }, // PL_L2_29_INTROCHALICEMUGMAN
    { 1738,   0, 24.0f, false }, // PL_L2_30_INTROCHALICEMUGMANFAIL
    { 1738,   0, 24.0f, false }, // PL_L2_31_INTROCHALICECUPHEADP2
    { 1738,   0, 24.0f, false }, // PL_L2_32_INTROCHALICEMUGMANP2
    { 1738,   0, 24.0f, false }, // PD_0_START
    { 1738,   7, 24.0f, true  }, // PD_1_PLANESTART
    { 1745,  24, 24.0f, true  }, // PD_2_PLANEIDLE
    { 1769,  42, 24.0f, true  }, // PD_3_PLANEREVIVEPARRY
    { 1811,  16, 24.0f, true  }, // PD_4_PLANEREVIVESTEAL
    { 1827,  24, 24.0f, true  }, // PD_5_PLANEIDLENOPARRY
    { 1851,   0, 24.0f, false }, // PW_0_ISCH
    { 1851,   3, 24.0f, true  }, // PW_1_B
    { 1854,   3, 24.0f, true  }, // PW_2_C
    { 1857,  15, 24.0f, true  }, // PW_3_DIE
    { 1872,   3, 24.0f, true  }, // PW_4_AMM
    { 1875,   3, 24.0f, true  }, // PW_5_BMM
    { 1878,   3, 24.0f, true  }, // PW_6_CMM
    { 1881,   3, 24.0f, true  }, // PW_7_A
    { 1884,   4, 24.0f, true  }, // PLS_0_IDLE
    { 1888,   6, 24.0f, true  }, // PLS_1_UP
    { 1894,   6, 24.0f, true  }, // PLS_2_DOWN
    { 1900,   4, 24.0f, true  }, // PLS_3_UPIDLE
    { 1904,   4, 24.0f, true  }, // PLS_4_DOWNIDLE
    { 1908,   4, 24.0f, true  }, // PLS_5_UPBACK
    { 1912,   4, 24.0f, true  }, // PLS_6_DOWNBACK
    { 1916,   0, 24.0f, false }, // PLS_7_PARRY
    { 1916,   0, 24.0f, false }, // PLS_8_SHRINKIN
    { 1916,   0, 24.0f, false }, // PLS_9_SHRINKOUT
    { 1916,   0, 24.0f, false }, // PLS_10_EXUP
    { 1916,   0, 24.0f, false }, // PLS_11_EXDOWN
    { 1916,   0, 24.0f, false }, // PLS_12_EXEND
    { 1916,   1, 12.0f, true  }, // PLS_13_PARRYEND
    { 1917,   0, 24.0f, false }, // PLS_14_STONEIDLE
    { 1917,   0, 24.0f, false }, // PLS_15_STONESHAKEA
    { 1917,   0, 24.0f, false }, // PLS_16_BREAKOUT
    { 1917,   0, 24.0f, false }, // PLS_17_STONESHAKEB
    { 1917,   0, 24.0f, false }, // PLS_18_STONESHAKEC
    { 1917,   0, 24.0f, false }, // PLS_19_STONESHAKED
    { 1917,   0, 24.0f, false }, // PLS_20_STONESHAKEE
    { 1917,   0, 24.0f, false }, // PLS_21_INTRO
    { 1917,   0, 24.0f, false }, // PLS_22_INTROALT
    { 1917,   0, 24.0f, false }, // PLS_23_OFF
    { 1917,   0, 24.0f, false }, // PLS_24_PARRYPLUS
    { 1917,   0, 24.0f, false }, // PLS_25_PARRYATTACK
    { 1917,   0, 24.0f, false }, // PLS_26_PARRYATTACKEND
    { 1917,   0, 24.0f, false }, // PLS_27_INTROCHALICECUPHEAD
    { 1917,   0, 24.0f, false }, // PLS_28_INTROCHALICECUPHEADFAIL
    { 1917,   0, 24.0f, false }, // PLS_29_INTROCHALICEMUGMAN
    { 1917,   0, 24.0f, false }, // PLS_30_INTROCHALICEMUGMANFAIL
    { 1917,   0, 24.0f, false }, // PLS_31_INTROCHALICECUPHEADP2
    { 1917,   0, 24.0f, false }, // PLS_32_INTROCHALICEMUGMANP2
    { 1917,  13, 24.0f, false }, // BSZ_SMALL_CLOUD
    { 1930,  13, 24.0f, true  }, // BSZ_STAR_PINK
    { 1943,   8, 24.0f, true  }, // BSZ_STAR_PINK_FX
    { 1951,   3, 24.0f, true  }, // BSZ_PEASHOT
    { 1954,   4, 24.0f, true  }, // BSZ_MUZZLE
    { 1958,   4, 24.0f, true  }, // BSZ_PLANE_SHRINK_A
    { 1962,   1, 12.0f, false }, // BBG_SKY
    { 1963,   1, 12.0f, false }, // BBG_SKY_NIGHT
    { 1964,   1, 12.0f, false }, // BBG_CLOUDS_0001
    { 1965,   1, 12.0f, false }, // BBG_CLOUDS_0002
    { 1966,   1, 12.0f, false }, // BBG_CLOUDS_0003
    { 1967,   1, 12.0f, false }, // BBG_CLOUDS_0004
    { 1968,   1, 12.0f, false }, // BBG_CLOUDS_0005
    { 1969,   1, 12.0f, false }, // BBG_CLOUDS_NIGHT_0001
    { 1970,   1, 12.0f, false }, // BBG_CLOUDS_NIGHT_0002
    { 1971,   1, 12.0f, false }, // BBG_CLOUDS_NIGHT_0003
    { 1972,   1, 12.0f, false }, // BBG_CLOUDS_NIGHT_0004
    { 1973,   1, 12.0f, false }, // BBG_MIST_0001
    { 1974,   1, 12.0f, false }, // BBG_MIST_0002
    { 1975,   1, 12.0f, false }, // BBG_MIST_0003
    { 1976,   1, 12.0f, false }, // BBG_MIST_NIGHT_0001
    { 1977,   1, 12.0f, false }, // BBG_MIST_NIGHT_0002
    { 1978,   0, 12.0f, false }, // BBG_MIST_NIGHT_0003
    { 1978,   1, 12.0f, false }, // BBG_DARK_HILLS
    { 1979,   1, 12.0f, false }, // BBG_DARK_HILLS_NIGHT
    { 1980,   1, 12.0f, false }, // BBG_LIGHT_HILLS
    { 1981,   1, 12.0f, false }, // BBG_LIGHT_HILLS_NIGHT
    { 1982,   1, 12.0f, false }, // BBG_STARS_NIGHT_0001
    { 1983,   1, 12.0f, false }, // BBG_STARS_NIGHT_0002
    { 1984,   1, 12.0f, false }, // BBG_STARS_NIGHT_0003
    { 1985,   1, 12.0f, false }, // BBG_TWINKLE_NIGHT_0001
    { 1986,   1, 12.0f, false }, // BBG_TWINKLE_NIGHT_0002
    { 1987,   1, 12.0f, false }, // BBG_TWINKLE_NIGHT_0003
    { 1988,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_0001
    { 1989,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_NIGHT_0001
    { 1990,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_0002
    { 1991,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_NIGHT_0002
    { 1992,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_0003
    { 1993,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_NIGHT_0003
    { 1994,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_0004
    { 1995,   1, 12.0f, false }, // BBG_MEDIUM_FOREST_NIGHT_0004
    { 1996,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0000
    { 1997,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0000
    { 1998,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0001
    { 1999,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0001
    { 2000,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0002
    { 2001,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0002
    { 2002,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0002B
    { 2003,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0002B
    { 2004,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0003
    { 2005,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0003
    { 2006,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_0004
    { 2007,   1, 12.0f, false }, // BBG_SMALL_FOREST_A_NIGHT_0004
    { 2008,   1, 12.0f, false }, // BBG_LARGE_FOREST_0000
    { 2009,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0000
    { 2010,   1, 12.0f, false }, // BBG_LARGE_FOREST_0001
    { 2011,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0001
    { 2012,   1, 12.0f, false }, // BBG_LARGE_FOREST_0002
    { 2013,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0002
    { 2014,   1, 12.0f, false }, // BBG_LARGE_FOREST_0002B
    { 2015,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0002B
    { 2016,   1, 12.0f, false }, // BBG_LARGE_FOREST_0003
    { 2017,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0003
    { 2018,   1, 12.0f, false }, // BBG_LARGE_FOREST_0003B
    { 2019,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0003B
    { 2020,   1, 12.0f, false }, // BBG_LARGE_FOREST_0004
    { 2021,   1, 12.0f, false }, // BBG_LARGE_FOREST_NIGHT_0004
    { 2022,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_0001
    { 2023,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_NIGHT_0001
    { 2024,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_0002
    { 2025,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_NIGHT_0002
    { 2026,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_0003
    { 2027,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_NIGHT_0003
    { 2028,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_0004
    { 2029,   1, 12.0f, false }, // BBG_SMALL_FOREST_B_NIGHT_0004
    { 2030,   1, 12.0f, false }, // BBG_MAIN_GROUND_0001
    { 2031,   1, 12.0f, false }, // BBG_MAIN_GROUND_NIGHT_0001
    { 2032,   1, 12.0f, false }, // BBG_MAIN_GROUND_0002
    { 2033,   1, 12.0f, false }, // BBG_MAIN_GROUND_NIGHT_0002
    { 2034,   1, 12.0f, false }, // BBG_FOREGROUND_BUNNY
    { 2035,   1, 12.0f, false }, // BBG_FOREGROUND_BUNNY_EARS_NIGHT
    { 2036,   1, 12.0f, false }, // BBG_FOREGROUND_INSTRUMENT
    { 2037,   1, 12.0f, false }, // BBG_FOREGROUND_INSTRUMENT_NIGHT
    { 2038,   1, 12.0f, false }, // BBG_FOREGROUND_MIRROR
    { 2039,   1, 12.0f, false }, // BBG_FOREGROUND_MIRROR_NIGHT
    { 2040,   1, 12.0f, false }, // BBG_FOREGROUND_RECIEVER
    { 2041,   1, 12.0f, false }, // BBG_FOREGROUND_RECIEVER_NIGHT
    { 2042,   1, 12.0f, false }, // BBG_FOREGROUND_SOCK
    { 2043,   1, 12.0f, false }, // BBG_FOREGROUND_SOCK_NIGHT
    { 2044,   1, 12.0f, false }, // BBG_FOREGROUND_TOWER
    { 2045,   1, 12.0f, false }, // BBG_FOREGROUND_TOWER_NIGHT
};

static const SpriteFrame BLIMP_FRAMES[2046] = {
    { 13, 1617, 1596, 282, 450,   -73,  -193 }, // blimp_intro_0001
    { 27,  288,  773, 280, 441,   -74,  -184 }, // blimp_intro_0002
    { 27,  884,  687, 282, 435,   -78,  -179 }, // blimp_intro_0003
    { 27, 1168,  774, 289, 434,   -84,  -176 }, // blimp_intro_0004
    { 26,    2,  926, 300, 424,   -89,  -169 }, // blimp_intro_0005
    { 28,  342,  429, 293, 423,   -85,  -170 }, // blimp_intro_0006
    { 28, 1717,    2, 287, 417,   -83,  -170 }, // blimp_intro_0007
    { 26,  608,  837, 285, 428,   -83,  -175 }, // blimp_intro_0008
    { 27, 1258, 1558, 283, 436,   -80,  -181 }, // blimp_intro_0009
    { 27,    2,  449, 282, 444,   -79,  -186 }, // blimp_intro_0010
    { 26,  901,  821, 279, 447,   -76,  -190 }, // blimp_intro_0011
    { 26,  332,  904, 274, 448,   -69,  -190 }, // blimp_intro_0012
    { 13, 1617, 1596, 282, 450,   -73,  -193 }, // blimp_intro_0001
    { 27,  288,  773, 280, 441,   -74,  -184 }, // blimp_intro_0002
    { 27,  884,  687, 282, 435,   -78,  -179 }, // blimp_intro_0003
    { 27, 1168,  774, 289, 434,   -84,  -176 }, // blimp_intro_0004
    { 26,    2,  926, 300, 424,   -89,  -169 }, // blimp_intro_0005
    { 28,  342,  429, 293, 423,   -85,  -170 }, // blimp_intro_0006
    { 28, 1717,    2, 287, 417,   -83,  -170 }, // blimp_intro_0007
    { 26,  608,  837, 285, 428,   -83,  -175 }, // blimp_intro_0008
    { 27, 1258, 1558, 283, 436,   -80,  -181 }, // blimp_intro_0009
    { 27,    2,  449, 282, 444,   -79,  -186 }, // blimp_intro_0010
    { 26,  901,  821, 279, 447,   -76,  -190 }, // blimp_intro_0011
    { 26,  332,  904, 274, 448,   -69,  -190 }, // blimp_intro_0012
    { 27,    2,  895, 284, 443,   -77,  -196 }, // blimp_intro_0013
    { 27,    2,    2, 268, 445,   -71,  -205 }, // blimp_intro_0014
    { 25,  966,  486, 287, 461,   -79,  -223 }, // blimp_intro_0015
    { 26,    2,  470, 328, 454,   -96,  -219 }, // blimp_intro_0016
    { 26, 1182,  904, 347, 445,   -98,  -214 }, // blimp_intro_0017
    { 27,  885, 1558, 371, 436,  -104,  -215 }, // blimp_intro_0018
    { 27, 1600,    2, 381, 435,  -112,  -209 }, // blimp_intro_0019
    { 27, 1543,  774, 391, 432,  -114,  -207 }, // blimp_intro_0020
    { 27, 1543, 1208, 399, 430,  -118,  -201 }, // blimp_intro_0021
    { 30,    2, 1615, 369, 401,   -88,  -217 }, // blimp_dash_0001
    { 30,  801,  401, 367, 396,   -76,  -217 }, // blimp_dash_0002
    { 31, 1462,    2, 363, 393,   -65,  -215 }, // blimp_dash_0003
    { 31, 1006, 1577, 336, 389,   -28,  -217 }, // blimp_dash_0004
    { 31,  677, 1578, 327, 390,   -25,  -213 }, // blimp_dash_0005
    { 30, 1138,    2, 317, 396,   -16,  -220 }, // blimp_dash_0006
    { 31, 1046,  398, 312, 393,   -14,  -223 }, // blimp_dash_0007
    { 31, 1732,  792, 305, 380,   -10,  -226 }, // blimp_dash_0008
    { 31, 1745, 1174, 299, 374,    -7,  -230 }, // blimp_dash_0009
    { 32, 1742,  363, 288, 357,     1,  -231 }, // blimp_dash_0010
    { 33, 1744, 1068, 288, 348,     4,  -233 }, // blimp_dash_0011
    { 34,  722,  307, 294, 341,     6,  -241 }, // blimp_dash_0012
    { 33, 1744, 1068, 288, 348,     4,  -233 }, // blimp_dash_0011
    { 14,  542, 1593, 531, 332,  -191,  -214 }, // blimp_dash_0021
    { 13,  542, 1604, 537, 339,  -192,  -221 }, // blimp_dash_0022
    { 13,    2, 1604, 538, 349,  -188,  -226 }, // blimp_dash_0023
    { 12,  806, 1507, 539, 345,  -189,  -223 }, // blimp_dash_0024
    { 28, 1729,  841, 302, 413,     9,  -237 }, // blimp_dash_0013
    { 34,    2,  661, 284, 328,    13,  -230 }, // blimp_dash_0014
    { 34, 1639,  665, 306, 317,    -9,  -222 }, // blimp_dash_0015
    { 34,  722,    2, 349, 303,   -47,  -216 }, // blimp_dash_0016
    { 34,    2,  355, 337, 304,   -26,  -216 }, // blimp_dash_0017
    { 25,    2, 1384, 474, 370,   -88,  -224 }, // blimp_dash_0018
    { 6, 1162,  729, 882, 329,  -363,  -208 }, // blimp_dash_0019
    { 6, 1193,  366, 671, 340,  -253,  -220 }, // blimp_dash_0020
    { 29,  417,  418, 331, 411,   -79,  -273 }, // blimp_summon_0001
    { 29, 1525,  251, 355, 408,  -103,  -268 }, // blimp_summon_0002
    { 28, 1711, 1256, 335, 415,   -83,  -271 }, // blimp_summon_0003
    { 28,  972,  836, 337, 420,   -83,  -270 }, // blimp_summon_0004
    { 28,    2,  431, 338, 425,   -89,  -272 }, // blimp_summon_0005
    { 28,  336,    2, 331, 425,   -81,  -272 }, // blimp_summon_0006
    { 27, 1170,  334, 337, 433,   -88,  -277 }, // blimp_summon_0007
    { 28,    2,    2, 332, 427,   -81,  -273 }, // blimp_summon_0008
    { 28,    2,  858, 335, 424,   -83,  -269 }, // blimp_summon_0009
    { 28,  339,  858, 338, 423,   -83,  -272 }, // blimp_summon_0010
    { 28,  348, 1283, 339, 421,   -83,  -271 }, // blimp_summon_0011
    { 28, 1020,    2, 340, 422,   -83,  -273 }, // blimp_summon_0012
    { 28,    2, 1284, 344, 423,   -84,  -275 }, // blimp_summon_0013
    { 29,    2,  835, 333, 414,   -78,  -271 }, // blimp_summon_0014
    { 29,  750,  414, 331, 410,   -77,  -267 }, // blimp_summon_0015
    { 28, 1362,  423, 337, 419,   -85,  -280 }, // blimp_summon_0016
    { 28, 1362,    2, 353, 419,   -96,  -274 }, // blimp_summon_0017
    { 29, 1095,  825, 359, 406,  -100,  -254 }, // blimp_summon_0018
    { 33,  341, 1542, 366, 382,  -105,  -226 }, // blimp_summon_0019
    { 31,  347,  793, 389, 391,  -116,  -218 }, // blimp_summon_0020
    { 32,    2, 1172, 387, 387,  -113,  -211 }, // blimp_summon_0021
    { 31,    2, 1186, 368, 392,   -87,  -195 }, // blimp_tornado_0001
    { 31,  399,    2, 382, 394,   -95,  -194 }, // blimp_tornado_0002
    { 32, 1012, 1557, 378, 385,   -79,  -192 }, // blimp_tornado_0003
    { 32,  342,  392, 351, 387,   -46,  -196 }, // blimp_tornado_0004
    { 28,  669,    2, 349, 422,   -27,  -231 }, // blimp_tornado_0005
    { 32,  340, 1561, 331, 387,    -5,  -197 }, // blimp_tornado_0006
    { 29, 1456, 1066, 326, 405,    10,  -214 }, // blimp_tornado_0007
    { 32,  391, 1171, 328, 387,    14,  -202 }, // blimp_tornado_0008
    { 31,  341, 1580, 334, 391,    20,  -204 }, // blimp_tornado_0009
    { 32,  721, 1169, 331, 386,    28,  -205 }, // blimp_tornado_0010
    { 31, 1360,  792, 370, 392,     4,  -214 }, // blimp_tornado_0011
    { 30,  403,    2, 396, 394,   -15,  -220 }, // blimp_tornado_0012
    { 25,  484,  440, 480, 387,   -12,  -228 }, // blimp_tornado_0013
    { 24, 1013,    2, 502, 483,   -15,  -333 }, // blimp_tornado_0014
    { 24, 1488,  960, 494, 488,   -16,  -339 }, // blimp_tornado_0015
    { 25,    2,    2, 480, 483,    -7,  -334 }, // blimp_tornado_0016
    { 23, 1176,  991, 466, 507,     6,  -359 }, // blimp_tornado_0017
    { 23, 1176, 1500, 417, 507,    28,  -356 }, // blimp_tornado_0018
    { 23, 1595, 1500, 327, 500,    91,  -350 }, // blimp_tornado_0019
    { 27,  570,  773, 312, 440,   106,  -294 }, // blimp_tornado_0020
    { 30, 1170,  400, 310, 395,   106,  -248 }, // blimp_tornado_0021
    { 30, 1571, 1384, 310, 395,   106,  -247 }, // blimp_tornado_0022
    { 28,  980, 1258, 360, 417,    59,  -242 }, // blimp_tornado_0023
    { 30,  801,    2, 335, 397,    74,  -273 }, // blimp_tornado_0024
    { 26,  445,    2, 463, 397,   -68,  -208 }, // blimp_tornado_0025
    { 28,  637,  429, 422, 405,   -79,  -192 }, // blimp_tornado_0026
    { 28,  637,  429, 422, 405,   -79,  -192 }, // blimp_tornado_0026
    { 29, 1474,  661, 406, 403,   -71,  -189 }, // blimp_tornado_0027
    { 30,    2,  406, 399, 401,   -72,  -184 }, // blimp_tornado_0028
    { 30,    2,  406, 399, 401,   -72,  -184 }, // blimp_tornado_0028
    { 30,    2,    2, 399, 402,   -71,  -185 }, // blimp_tornado_0029
    { 29, 1538, 1473, 402, 401,   -74,  -184 }, // blimp_tornado_0030
    { 30, 1102, 1461, 397, 398,   -71,  -183 }, // blimp_tornado_0031
    { 30,  400,  809, 399, 398,   -70,  -185 }, // blimp_tornado_0032
    { 30,    2,  809, 396, 401,   -69,  -188 }, // blimp_tornado_0033
    { 30,  378, 1212, 399, 399,   -73,  -184 }, // blimp_tornado_0034
    { 29,  337,  835, 394, 411,   -67,  -196 }, // blimp_tornado_0035
    { 30,  373, 1615, 384, 400,   -75,  -184 }, // blimp_tornado_0036
    { 30,    2, 1212, 374, 401,   -77,  -191 }, // blimp_tornado_0037
    { 32, 1391, 1097, 368, 384,   -88,  -188 }, // blimp_tornado_0038
    { 32, 1036,    2, 352, 385,   -78,  -194 }, // blimp_shoot_0001
    { 32, 1392,  363, 348, 385,   -79,  -193 }, // blimp_shoot_0002
    { 32, 1036,  389, 346, 385,   -76,  -192 }, // blimp_shoot_0003
    { 31, 1690, 1576, 341, 388,   -79,  -191 }, // blimp_shoot_0004
    { 29,  416, 1660, 342, 386,   -77,  -189 }, // blimp_shoot_0005
    { 33,    2, 1157, 342, 383,   -79,  -186 }, // blimp_shoot_0006
    { 32,    2,    2, 339, 388,   -74,  -191 }, // blimp_shoot_0007
    { 31,  710, 1186, 338, 389,   -77,  -192 }, // blimp_shoot_0008
    { 33,    2, 1542, 337, 383,   -72,  -191 }, // blimp_shoot_0009
    { 32,    2,  782, 334, 388,   -75,  -197 }, // blimp_shoot_0010
    { 31, 1125,    2, 335, 394,   -72,  -203 }, // blimp_shoot_0011
    { 32,  694,  781, 339, 386,   -80,  -200 }, // blimp_shoot_0012
    { 31,  783,    2, 340, 394,   -78,  -204 }, // blimp_shoot_0013
    { 31,    2, 1580, 337, 392,   -77,  -199 }, // blimp_shoot_0014
    { 31, 1344, 1576, 344, 388,   -78,  -193 }, // blimp_shoot_0015
    { 31,  357,  398, 343, 393,   -78,  -197 }, // blimp_shoot_0016
    { 30,  801,  799, 349, 395,   -81,  -202 }, // blimp_shoot_0017
    { 31, 1462,  397, 349, 393,   -82,  -200 }, // blimp_shoot_0018
    { 31,    2,  299, 353, 394,   -82,  -200 }, // blimp_shoot_0019
    { 10, 1300, 1590, 625, 409,  -297,   -66 }, // blimp_morph_0009
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,    2, 1608, 648, 375,  -301,   -70 }, // blimp_morph_0010
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 8,    2, 1563, 675, 424,  -294,  -112 }, // blimp_morph_0012
    { 10,    2, 1608, 648, 375,  -301,   -70 }, // blimp_morph_0010
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 24,    2,    2, 504, 467,   -68,  -170 }, // taurus_idle_0001
    { 24,    2,    2, 504, 467,   -68,  -170 }, // taurus_idle_0001
    { 24,  594, 1450, 494, 465,   -66,  -173 }, // taurus_idle_0002
    { 24,    2,  471, 501, 469,   -67,  -176 }, // taurus_idle_0003
    { 23,  582, 1580, 507, 461,   -65,  -179 }, // taurus_idle_0004
    { 17,    2, 1545, 520, 439,   -65,  -187 }, // taurus_idle_0005
    { 16,  742, 1540, 521, 427,   -73,  -187 }, // taurus_idle_0006
    { 14,    2, 1594, 526, 408,   -80,  -192 }, // taurus_idle_0007
    { 15,  408, 1555, 526, 402,   -88,  -199 }, // taurus_idle_0008
    { 13, 1081, 1604, 534, 386,   -98,  -197 }, // taurus_idle_0009
    { 15,  936, 1555, 524, 424,   -93,  -193 }, // taurus_idle_0010
    { 22, 1384, 1613, 516, 430,   -91,  -191 }, // taurus_idle_0011
    { 23,    2, 1590, 509, 438,   -84,  -186 }, // taurus_idle_0012
    { 24,  508,    2, 503, 440,   -83,  -184 }, // taurus_idle_0013
    { 24, 1488,  503, 496, 455,   -74,  -180 }, // taurus_idle_0014
    { 24,  508,  444, 502, 461,   -73,  -177 }, // taurus_idle_0015
    { 24,    2,  942, 496, 458,   -68,  -171 }, // taurus_idle_0016
    { 28, 1311,  844, 416, 410,    11,  -143 }, // taurus_attack_0001
    { 29,  365, 1248, 396, 410,    11,  -137 }, // taurus_attack_0002
    { 29, 1083,  414, 389, 409,    19,  -133 }, // taurus_attack_0003
    { 28, 1342, 1256, 367, 415,    33,  -131 }, // taurus_attack_0004
    { 29,  733,  831, 360, 410,    38,  -126 }, // taurus_attack_0005
    { 29,  368,    2, 363, 414,    35,  -125 }, // taurus_attack_0006
    { 29,    2,    2, 364, 415,    33,  -126 }, // taurus_attack_0007
    { 29,    2, 1251, 361, 412,    37,  -123 }, // taurus_attack_0008
    { 29,    2,  419, 413, 414,   -23,  -136 }, // taurus_attack_0009
    { 29, 1143,    2, 380, 409,     4,  -142 }, // taurus_attack_0010
    { 12,    2, 1521, 542, 389,  -173,  -161 }, // taurus_attack_0011
    { 7, 1108,  897, 931, 391,  -554,  -144 }, // taurus_attack_0012
    { 7, 1108, 1290, 928, 391,  -723,  -144 }, // taurus_attack_0013
    { 7,    2, 1297, 1102, 398,  -941,  -149 }, // taurus_attack_0014
    { 6,    2, 1142, 1157, 411, -1058,  -151 }, // taurus_attack_0015
    { 6,    2,  729, 1158, 411, -1058,  -151 }, // taurus_attack_0016
    { 7,    2,  897, 1104, 398, -1023,  -149 }, // taurus_attack_0017
    { 7,    2,  478, 1117, 417,  -958,  -151 }, // taurus_attack_0018
    { 8, 1037,  651, 959, 414,  -753,  -155 }, // taurus_attack_0019
    { 8, 1051,  235, 961, 414,  -545,  -155 }, // taurus_attack_0020
    { 9,  661, 1597, 655, 446,  -225,  -162 }, // taurus_attack_0021
    { 16, 1265, 1540, 258, 505,   -61,  -273 }, // gemini_idle_0001
    { 23, 1647,    2, 261, 515,   -72,  -282 }, // gemini_idle_0002
    { 12,  546, 1521, 256, 521,   -75,  -284 }, // gemini_idle_0003
    { 23,  582, 1056, 261, 522,   -93,  -284 }, // gemini_idle_0004
    { 23,    2, 1061, 254, 527,   -91,  -290 }, // gemini_idle_0005
    { 19, 1461, 1487, 244, 531,  -102,  -293 }, // gemini_idle_0006
    { 19,  730, 1508, 249, 533,  -114,  -295 }, // gemini_idle_0007
    { 22, 1529,  552, 253, 529,  -134,  -292 }, // gemini_idle_0008
    { 22, 1263,  570, 264, 529,  -156,  -291 }, // gemini_idle_0009
    { 23,  258, 1061, 322, 524,  -225,  -290 }, // gemini_idle_0010
    { 22, 1784,  552, 247, 528,  -165,  -289 }, // gemini_idle_0011
    { 33,  370,    2, 357, 381,   -84,  -192 }, // blimp_idle_0001
    { 33,  353,  772, 353, 382,   -79,  -191 }, // blimp_idle_0002
    { 33,    2,  772, 349, 383,   -80,  -191 }, // blimp_idle_0003
    { 33,  703,  385, 346, 381,   -76,  -188 }, // blimp_idle_0004
    { 32, 1035,  776, 342, 385,   -80,  -188 }, // blimp_idle_0005
    { 33,  360,  387, 341, 382,   -76,  -185 }, // blimp_idle_0006
    { 31, 1401, 1186, 342, 388,   -79,  -191 }, // blimp_idle_0007
    { 32,  695,  391, 338, 386,   -73,  -189 }, // blimp_idle_0008
    { 32,  673, 1560, 337, 386,   -76,  -189 }, // blimp_idle_0009
    { 32,    2,  392, 338, 388,   -73,  -195 }, // blimp_idle_0010
    { 32, 1054, 1163, 335, 385,   -76,  -194 }, // blimp_idle_0011
    { 32,    2, 1561, 336, 387,   -73,  -196 }, // blimp_idle_0012
    { 31,  738,  793, 338, 389,   -79,  -203 }, // blimp_idle_0013
    { 32,  693,    2, 341, 387,   -79,  -197 }, // blimp_idle_0014
    { 31,  372, 1186, 336, 390,   -76,  -197 }, // blimp_idle_0015
    { 31,    2,  695, 343, 393,   -77,  -197 }, // blimp_idle_0016
    { 31,  702,  398, 342, 393,   -77,  -197 }, // blimp_idle_0017
    { 32,  343,    2, 348, 387,   -80,  -194 }, // blimp_idle_0018
    { 31, 1050, 1186, 349, 388,   -82,  -195 }, // blimp_idle_0019
    { 32,  338,  782, 354, 387,   -83,  -193 }, // blimp_idle_0020
    { 33,    2,  387, 356, 383,   -82,  -194 }, // blimp_idle_0021
    { 28,  679,  836, 291, 421,    -4,  -195 }, // blimp_intro_0022
    { 28,  689, 1259, 289, 421,    -4,  -196 }, // blimp_intro_0023
    { 28,  679,  836, 291, 421,    -4,  -195 }, // blimp_intro_0022
    { 28,  689, 1259, 289, 421,    -4,  -196 }, // blimp_intro_0023
    { 28,  679,  836, 291, 421,    -4,  -195 }, // blimp_intro_0022
    { 28,  689, 1259, 289, 421,    -4,  -196 }, // blimp_intro_0023
    { 28,  679,  836, 291, 421,    -4,  -195 }, // blimp_intro_0022
    { 28,  689, 1259, 289, 421,    -4,  -196 }, // blimp_intro_0023
    { 28,  679,  836, 291, 421,    -4,  -195 }, // blimp_intro_0022
    { 28,  689, 1259, 289, 421,    -4,  -196 }, // blimp_intro_0023
    { 28, 1701,  423, 342, 416,   -79,  -195 }, // blimp_intro_0024
    { 33,    2,    2, 366, 383,   -90,  -189 }, // blimp_intro_0025
    { 34, 1073,  298, 344, 329,   -91,  -143 }, // blimp_intro_0026
    { 30, 1180, 1055, 389, 397,  -133,  -223 }, // blimp_intro_0027
    { 34,  558, 1538, 300, 264,  -115,   -81 }, // blimp_intro_0028
    { 34, 1742, 1303, 283, 266,   -99,   -71 }, // blimp_intro_0029
    { 33, 1807,  706, 239, 266,   -54,   -67 }, // blimp_intro_0030
    { 31, 1813,  397, 232, 269,   -48,   -69 }, // blimp_intro_0031
    { 31, 1827,    2, 217, 271,   -33,   -71 }, // blimp_intro_0032
    { 34, 1766,    2, 270, 330,  -110,  -112 }, // blimp_intro_0033
    { 34, 1018,  629, 318, 323,  -111,  -127 }, // blimp_intro_0034
    { 34,    2,    2, 362, 351,  -154,  -128 }, // blimp_intro_0035
    { 29,  733,    2, 408, 410,  -159,  -186 }, // blimp_intro_0036
    { 25,  483,  829, 476, 422,  -148,  -200 }, // blimp_intro_0037
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 26,  445,  401, 454, 434,  -132,  -212 }, // blimp_intro_0040
    { 27,  272,    2, 443, 433,  -132,  -214 }, // blimp_intro_0041
    { 30,  403,  398, 347, 395,  -103,  -194 }, // blimp_intro_0042
    { 29,  763, 1473, 368, 404,  -115,  -211 }, // blimp_intro_0043
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 25,  951, 1253, 470, 429,  -134,  -208 }, // blimp_intro_0038
    { 25,  478, 1253, 471, 432,  -134,  -210 }, // blimp_intro_0039
    { 26,  445,  401, 454, 434,  -132,  -212 }, // blimp_intro_0040
    { 27,  272,    2, 443, 433,  -132,  -214 }, // blimp_intro_0041
    { 30,  403,  398, 347, 395,  -103,  -194 }, // blimp_intro_0042
    { 29,  763, 1473, 368, 404,  -115,  -211 }, // blimp_intro_0043
    { 26,  910,    2, 460, 360,  -142,  -212 }, // sagg_idle_0001
    { 26,  900, 1609, 445, 336,  -142,  -212 }, // sagg_idle_0002
    { 26,    2, 1681, 447, 346,  -141,  -213 }, // sagg_idle_0003
    { 27,  730,  337, 438, 348,  -131,  -209 }, // sagg_idle_0004
    { 27,    2, 1670, 440, 345,  -132,  -210 }, // sagg_idle_0005
    { 27, 1161,    2, 437, 330,  -130,  -210 }, // sagg_idle_0006
    { 26, 1347, 1684, 442, 345,  -130,  -213 }, // sagg_idle_0007
    { 27, 1543,  439, 434, 333,  -124,  -214 }, // sagg_idle_0008
    { 27,  881, 1215, 438, 341,  -124,  -217 }, // sagg_idle_0009
    { 27,    2, 1340, 441, 328,  -132,  -213 }, // sagg_idle_00010
    { 26,  451, 1681, 447, 331,  -140,  -214 }, // sagg_idle_0011
    { 27,  717,    2, 442, 333,  -137,  -212 }, // sagg_idle_0012
    { 25,  951, 1684, 462, 342,  -130,  -231 }, // sagg_attack_0006
    { 27,  444, 1670, 439, 332,  -117,  -229 }, // sagg_attack_0007
    { 30, 1571, 1055, 397, 327,  -119,  -225 }, // sagg_attack_0008
    { 32, 1379,  776, 385, 319,  -125,  -217 }, // sagg_attack_0009
    { 32, 1392, 1483, 384, 319,  -137,  -213 }, // sagg_attack_0010
    { 34,  366,    2, 354, 318,   -84,  -213 }, // sagg_attack_0011
    { 33, 1440, 1434, 363, 328,   -82,  -212 }, // sagg_attack_0012
    { 33, 1440,  743, 365, 323,   -82,  -212 }, // sagg_attack_0013
    { 33, 1092,    2, 371, 321,   -81,  -211 }, // sagg_attack_0014
    { 26, 1347, 1355, 445, 327,  -138,  -213 }, // sagg_attack_0001
    { 25,  478, 1687, 454, 334,  -132,  -220 }, // sagg_attack_0002
    { 26,    2, 1355, 448, 324,  -120,  -229 }, // sagg_attack_0003
    { 26,  608, 1270, 445, 337,  -114,  -230 }, // sagg_attack_0004
    { 27,  286,  437, 442, 334,  -112,  -227 }, // sagg_attack_0005
    { 20, 1700, 1424, 220, 562,  -191,  -326 }, // gemini_a_attack_0001
    { 20, 1700, 1424, 220, 562,  -191,  -326 }, // gemini_a_attack_0001
    { 19, 1726, 1315, 246, 567,  -214,  -319 }, // gemini_a_attack_0003
    { 14, 1670,  692, 288, 571,  -226,  -321 }, // gemini_a_attack_0004
    { 16,  408, 1454, 332, 570,  -268,  -320 }, // gemini_a_attack_0005
    { 21, 1557,  646, 440, 568,  -328,  -317 }, // gemini_a_attack_0006
    { 20,    2, 1459, 429, 572,  -322,  -315 }, // gemini_a_attack_0007
    { 17,  764, 1460, 416, 574,  -315,  -317 }, // gemini_a_attack_0008
    { 16,    2, 1454, 404, 576,  -311,  -316 }, // gemini_a_attack_0009
    { 16, 1526, 1451, 403, 575,  -310,  -318 }, // gemini_a_attack_0010
    { 15,    2, 1455, 404, 578,  -316,  -318 }, // gemini_a_attack_0011
    { 22,  609,    2, 381, 568,  -305,  -316 }, // gemini_a_attack_0012
    { 22,  992,    2, 369, 566,  -297,  -318 }, // gemini_a_attack_0013
    { 14, 1670,    2, 372, 688,  -302,  -318 }, // gemini_a_attack_0014
    { 20,  433, 1459, 402, 572,  -312,  -318 }, // gemini_a_attack_0015
    { 20,  837, 1455, 430, 570,  -330,  -314 }, // gemini_a_attack_0016
    { 22,  555,  633, 440, 568,  -330,  -314 }, // gemini_a_attack_0017
    { 21, 1557,  646, 440, 568,  -328,  -317 }, // gemini_a_attack_0006
    { 20,    2, 1459, 429, 572,  -322,  -315 }, // gemini_a_attack_0007
    { 17,  764, 1460, 416, 574,  -315,  -317 }, // gemini_a_attack_0008
    { 16,    2, 1454, 404, 576,  -311,  -316 }, // gemini_a_attack_0009
    { 16, 1526, 1451, 403, 575,  -310,  -318 }, // gemini_a_attack_0010
    { 15,    2, 1455, 404, 578,  -316,  -318 }, // gemini_a_attack_0011
    { 22,  609,    2, 381, 568,  -305,  -316 }, // gemini_a_attack_0012
    { 22,  992,    2, 369, 566,  -297,  -318 }, // gemini_a_attack_0013
    { 14, 1670,    2, 372, 688,  -302,  -318 }, // gemini_a_attack_0014
    { 20,  433, 1459, 402, 572,  -312,  -318 }, // gemini_a_attack_0015
    { 20,  837, 1455, 430, 570,  -330,  -314 }, // gemini_a_attack_0016
    { 22,  555,  633, 440, 568,  -330,  -314 }, // gemini_a_attack_0017
    { 21, 1557,  646, 440, 568,  -328,  -317 }, // gemini_a_attack_0006
    { 20,    2, 1459, 429, 572,  -322,  -315 }, // gemini_a_attack_0007
    { 17,  764, 1460, 416, 574,  -315,  -317 }, // gemini_a_attack_0008
    { 16,    2, 1454, 404, 576,  -311,  -316 }, // gemini_a_attack_0009
    { 16, 1526, 1451, 403, 575,  -310,  -318 }, // gemini_a_attack_0010
    { 15,    2, 1455, 404, 578,  -316,  -318 }, // gemini_a_attack_0011
    { 22,  609,    2, 381, 568,  -305,  -316 }, // gemini_a_attack_0012
    { 22,  992,    2, 369, 566,  -297,  -318 }, // gemini_a_attack_0013
    { 14, 1670,    2, 372, 688,  -302,  -318 }, // gemini_a_attack_0014
    { 20,  433, 1459, 402, 572,  -312,  -318 }, // gemini_a_attack_0015
    { 20,  837, 1455, 430, 570,  -330,  -314 }, // gemini_a_attack_0016
    { 22,  555,  633, 440, 568,  -330,  -314 }, // gemini_a_attack_0017
    { 16,  408, 1454, 332, 570,  -268,  -320 }, // gemini_a_attack_0005
    { 14, 1670,  692, 288, 571,  -226,  -321 }, // gemini_a_attack_0004
    { 19, 1726, 1315, 246, 567,  -214,  -319 }, // gemini_a_attack_0003
    { 19, 1726,  745, 219, 568,  -191,  -322 }, // gemini_a_attack_0002
    { 20, 1700, 1424, 220, 562,  -191,  -326 }, // gemini_a_attack_0001
    { 23,    2,  532, 266, 527,  -192,  -275 }, // gemini_idle_0012
    { 23, 1382,    2, 263, 515,  -201,  -251 }, // gemini_idle_0013
    { 18,  269, 1503, 248, 541,  -194,  -242 }, // gemini_idle_0014
    { 19,    2, 1511, 256, 535,  -194,  -238 }, // gemini_idle_0015
    { 22,  997,  570, 264, 532,  -209,  -219 }, // gemini_idle_0016
    { 19,  260, 1511, 243, 535,  -197,  -209 }, // gemini_idle_0017
    { 22,  863, 1203, 266, 540,  -192,  -197 }, // gemini_idle_0018
    { 23,  309,    2, 279, 522,  -188,  -183 }, // gemini_idle_0019
    { 23, 1080,    2, 300, 516,  -178,  -179 }, // gemini_idle_0020
    { 23,  842,  521, 307, 516,  -174,  -179 }, // gemini_idle_0021
    { 23,  270,  532, 316, 522,  -175,  -184 }, // gemini_idle_0022
    { 23,    2,    2, 305, 528,  -159,  -187 }, // gemini_idle_0023
    { 22, 1529, 1083, 314, 528,  -146,  -189 }, // gemini_idle_0024
    { 22, 1131, 1104, 251, 530,   -78,  -192 }, // gemini_idle_0025
    { 18,    2, 1503, 265, 542,   -70,  -204 }, // gemini_idle_0026
    { 22,  565, 1203, 296, 547,   -60,  -211 }, // gemini_idle_0027
    { 21,  707,  652, 264, 560,   -54,  -224 }, // gemini_idle_0028
    { 17, 1182, 1460, 207, 569,     5,  -238 }, // gemini_idle_0029
    { 14, 1105, 1437, 216, 587,   -10,  -259 }, // gemini_idle_0030
    { 19,  505, 1511, 223, 534,   -18,  -265 }, // gemini_idle_0031
    { 23,  588,  526, 252, 519,   -44,  -268 }, // gemini_idle_0032
    { 11, 1254, 1609, 564, 249,  -367,  -125 }, // blimp_dash_fx_smoke_0001
    { 9,    2, 1597, 657, 260,  -369,  -132 }, // blimp_dash_fx_smoke_0002
    { 22,  863, 1745, 502, 231,  -359,  -117 }, // blimp_dash_fx_smoke_0003
    { 11,  575, 1799, 555, 239,  -360,  -120 }, // blimp_dash_fx_smoke_0004
    { 11,    2, 1617, 571, 255,  -357,  -126 }, // blimp_dash_fx_smoke_0005
    { 3, 1440, 1465, 588, 243,  -345,  -121 }, // blimp_dash_fx_smoke_0006
    { 35,  483,    2, 231, 229,  -110,    32 }, // big_cloud_fx_0000
    { 30, 1501,    2, 383, 398,  -178,   -62 }, // big_cloud_fx_0001
    { 27,  445, 1216, 434, 440,  -213,   -83 }, // big_cloud_fx_0002
    { 25, 1423,  962, 449, 468,  -216,   -94 }, // big_cloud_fx_0003
    { 24, 1012,  487, 474, 498,  -225,  -110 }, // big_cloud_fx_0004
    { 21,    2, 1441, 525, 571,  -241,  -151 }, // big_cloud_fx_0005
    { 21, 1008,  647, 547, 637,  -262,  -214 }, // big_cloud_fx_0006
    { 21, 1523,    2, 522, 642,  -247,  -245 }, // big_cloud_fx_0007
    { 21, 1008,    2, 513, 643,  -255,  -287 }, // big_cloud_fx_0008
    { 18, 1530,  660, 515, 654,  -262,  -311 }, // big_cloud_fx_0009
    { 18, 1530,    2, 516, 656,  -270,  -332 }, // big_cloud_fx_0010
    { 16, 1526,  775, 505, 674,  -259,  -363 }, // big_cloud_fx_0011
    { 22,    2,  633, 551, 614,  -312,  -381 }, // big_cloud_fx_0012
    { 15, 1462, 1555, 521, 479,  -285,  -387 }, // big_cloud_fx_0013
    { 23, 1382,  519, 512, 470,  -270,  -406 }, // big_cloud_fx_0014
    { 24,  505,  907, 497, 468,  -259,  -419 }, // big_cloud_fx_0015
    { 24, 1458, 1450, 485, 386,  -253,  -414 }, // big_cloud_fx_0016
    { 28,    2, 1709, 421, 313,  -213,  -416 }, // big_cloud_fx_0017
    { 12,  804, 1854, 246, 191,  -148,  -416 }, // big_cloud_fx_0018
    { 11, 1254, 1609, 564, 249,  -367,  -125 }, // blimp_dash_fx_smoke_0001
    { 9,    2, 1597, 657, 260,  -369,  -132 }, // blimp_dash_fx_smoke_0002
    { 22,  863, 1745, 502, 231,  -359,  -117 }, // blimp_dash_fx_smoke_0003
    { 11,  575, 1799, 555, 239,  -360,  -120 }, // blimp_dash_fx_smoke_0004
    { 11,    2, 1617, 571, 255,  -357,  -126 }, // blimp_dash_fx_smoke_0005
    { 3, 1440, 1465, 588, 243,  -345,  -121 }, // blimp_dash_fx_smoke_0006
    { 30, 1501, 1781, 388, 253,    45,   -12 }, // sagg_cloud_0001
    { 28, 1258, 1677, 412, 245,    44,    -5 }, // sagg_cloud_0002
    { 25,  961,  962, 428, 245,    42,    -3 }, // sagg_cloud_0003
    { 25,    2, 1756, 414, 253,    47,   -10 }, // sagg_cloud_0004
    { 29, 1133, 1729, 401, 244,    50,     0 }, // sagg_cloud_0005
    { 29,    2, 1665, 412, 243,    47,    -1 }, // sagg_cloud_0006
    { 28,  842, 1682, 414, 249,    42,    -7 }, // sagg_cloud_0007
    { 29, 1525,    2, 409, 247,    43,    -6 }, // sagg_cloud_0008
    { 29, 1133, 1473, 403, 254,    45,   -14 }, // sagg_cloud_0009
    { 30,  779, 1209, 399, 250,    46,    -8 }, // sagg_cloud_0010
    { 30, 1501,  402, 398, 254,    47,   -10 }, // sagg_cloud_0011
    { 33,  709, 1522, 380, 257,    51,   -14 }, // sagg_cloud_0012
    { 35, 1377,  363, 134, 134,   -74,   -60 }, // orb_leave_0001
    { 34, 1574, 1867, 135, 132,   -73,   -47 }, // orb_leave_0002
    { 30, 1901,  284, 137, 138,   -75,   -33 }, // orb_leave_0003
    { 35, 1513,  406, 130, 134,   -71,   -21 }, // orb_leave_0004
    { 30, 1901,  144, 140, 138,   -79,   -14 }, // orb_leave_0005
    { 29,  283, 1910, 131, 136,   -70,    -8 }, // orb_leave_0006
    { 29, 1802, 1876, 128, 142,   -71,   -19 }, // orb_leave_0007
    { 22, 1902, 1760, 133, 170,   -52,   -59 }, // orb_leave_0008
    { 5, 1267,  533,  60, 206,   -36,  -163 }, // orb_leave_0009
    { 1, 1994,  956,  51, 364,   -29,  -408 }, // orb_leave_0010
    { 1, 1788, 1063,  41, 501,   -22,  -600 }, // orb_leave_0011
    { 3, 1596,  154,  54, 431,   -42,  -605 }, // orb_leave_0012
    { 1, 2010,  205,  25, 111,   -21,  -341 }, // orb_leave_0013
    { 1, 2010,  318,  25,  86,   -20,  -344 }, // orb_leave_0014
    { 2, 2016,  704,  24,  32,   -21,  -306 }, // orb_leave_0015
    { 15,  408, 1959, 137,  81,   -74,   -39 }, // orb_intro_0001
    { 22, 1384, 1503, 136,  95,   -74,   -46 }, // orb_intro_0002
    { 24,  468, 1917, 138, 127,   -77,   -64 }, // orb_intro_0003
    { 29,    2, 1910, 139, 135,   -76,   -63 }, // orb_intro_0004
    { 30, 1891, 1801, 136, 136,   -75,   -65 }, // orb_intro_0005
    { 34, 1034, 1888, 129, 136,   -70,   -65 }, // orb_intro_0006
    { 34, 1901, 1120, 133, 136,   -72,   -65 }, // orb_intro_0007
    { 34, 1165, 1888, 135, 133,   -70,   -62 }, // orb_intro_0008
    { 29,  143, 1910, 138, 133,   -77,   -65 }, // orb_loop_0001
    { 34,  764, 1888, 133, 136,   -68,   -61 }, // orb_loop_0002
    { 30,  779, 1461, 132, 141,   -65,   -59 }, // orb_loop_0003
    { 30, 1891, 1662, 132, 137,   -61,   -55 }, // orb_loop_0004
    { 34,  899, 1888, 133, 136,   -64,   -52 }, // orb_loop_0005
    { 35, 1645,  406, 128, 134,   -57,   -49 }, // orb_loop_0006
    { 35, 1277,  499, 127, 134,   -61,   -44 }, // orb_loop_0007
    { 35, 1541,  542, 131, 133,   -67,   -43 }, // orb_loop_0008
    { 30, 1900,  704, 129, 138,   -70,   -40 }, // orb_loop_0009
    { 30, 1901,  564, 130, 138,   -72,   -43 }, // orb_loop_0010
    { 30, 1901,  424, 134, 138,   -77,   -47 }, // orb_loop_0011
    { 30, 1891, 1384, 136, 137,   -79,   -51 }, // orb_loop_0012
    { 30, 1102, 1861, 136, 136,   -84,   -54 }, // orb_loop_0013
    { 35, 1911,  536, 132, 133,   -78,   -56 }, // orb_loop_0014
    { 34, 1901,  984, 136, 134,   -80,   -58 }, // orb_loop_0015
    { 30, 1891, 1523, 133, 137,   -76,   -63 }, // orb_loop_0016
    { 29,  143, 1910, 138, 133,   -77,   -65 }, // orb_loop_0001
    { 34,  764, 1888, 133, 136,   -68,   -61 }, // orb_loop_0002
    { 30,  779, 1461, 132, 141,   -65,   -59 }, // orb_loop_0003
    { 30, 1891, 1662, 132, 137,   -61,   -55 }, // orb_loop_0004
    { 34,  899, 1888, 133, 136,   -64,   -52 }, // orb_loop_0005
    { 35, 1645,  406, 128, 134,   -57,   -49 }, // orb_loop_0006
    { 35, 1277,  499, 127, 134,   -61,   -44 }, // orb_loop_0007
    { 35, 1541,  542, 131, 133,   -67,   -43 }, // orb_loop_0008
    { 30, 1900,  704, 129, 138,   -70,   -40 }, // orb_loop_0009
    { 30, 1901,  564, 130, 138,   -72,   -43 }, // orb_loop_0010
    { 30, 1901,  424, 134, 138,   -77,   -47 }, // orb_loop_0011
    { 30, 1891, 1384, 136, 137,   -79,   -51 }, // orb_loop_0012
    { 30, 1102, 1861, 136, 136,   -84,   -54 }, // orb_loop_0013
    { 35, 1911,  536, 132, 133,   -78,   -56 }, // orb_loop_0014
    { 34, 1901,  984, 136, 134,   -80,   -58 }, // orb_loop_0015
    { 30, 1891, 1523, 133, 137,   -76,   -63 }, // orb_loop_0016
    { 21, 1307, 1286, 615, 629,  -336,  -325 }, // sagg_stars_0001
    { 21,  707, 1286, 598, 630,  -328,  -323 }, // sagg_stars_0002
    { 22,    2,    2, 605, 629,  -331,  -322 }, // sagg_stars_0003
    { 18, 1301, 1383, 565, 655,  -254,  -336 }, // gemini_stars_0001
    { 20, 1446,    2, 569, 654,  -258,  -335 }, // gemini_stars_0002
    { 18,  734, 1383, 565, 657,  -256,  -336 }, // gemini_stars_0003
    { 17, 1550,    2, 464, 658,  -291,  -332 }, // taurus_stars_0001
    { 17, 1546, 1319, 461, 652,  -290,  -328 }, // taurus_stars_0002
    { 17, 1550,  662, 458, 655,  -286,  -328 }, // taurus_stars_0003
    { 30, 1501,  658, 397, 395,  -195,   -87 }, // blimp_morph_0001
    { 33, 1049,  768, 352, 379,  -155,   -70 }, // blimp_morph_0002
    { 30,  759, 1613, 341, 399,  -142,   -85 }, // blimp_morph_0003
    { 33, 1403, 1068, 339, 364,  -140,   -47 }, // blimp_morph_0004
    { 33, 1440,  374, 339, 367,  -135,   -46 }, // blimp_morph_0005
    { 33, 1465,    2, 340, 370,  -141,   -55 }, // blimp_morph_0006
    { 33, 1091, 1463, 347, 370,  -146,   -62 }, // blimp_morph_0007
    { 30, 1501,  658, 397, 395,  -195,   -87 }, // blimp_morph_0001
    { 33, 1049,  768, 352, 379,  -155,   -70 }, // blimp_morph_0002
    { 30,  759, 1613, 341, 399,  -142,   -85 }, // blimp_morph_0003
    { 33, 1403, 1068, 339, 364,  -140,   -47 }, // blimp_morph_0004
    { 33, 1440,  374, 339, 367,  -135,   -46 }, // blimp_morph_0005
    { 33, 1465,    2, 340, 370,  -141,   -55 }, // blimp_morph_0006
    { 33, 1091, 1463, 347, 370,  -146,   -62 }, // blimp_morph_0007
    { 27, 1543, 1640, 424, 390,  -227,   -80 }, // blimp_morph_0008
    { 10, 1300, 1590, 625, 409,  -297,   -66 }, // blimp_morph_0009
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,    2, 1608, 648, 375,  -301,   -70 }, // blimp_morph_0010
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 8,    2, 1563, 675, 424,  -294,  -112 }, // blimp_morph_0012
    { 10,    2, 1608, 648, 375,  -301,   -70 }, // blimp_morph_0010
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 9, 1318, 1597, 652, 411,  -280,  -110 }, // blimp_morph_0013
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 10,  652, 1608, 646, 381,  -310,  -105 }, // blimp_morph_0011
    { 25,    2,  487, 479, 419,  -249,  -116 }, // blimp_morph_0014
    { 26, 1643,  448, 372, 452,  -200,  -178 }, // blimp_morph_0015
    { 25, 1322,    2, 349, 479,  -179,  -193 }, // blimp_morph_0016
    { 24, 1090, 1480, 314, 485,  -154,  -200 }, // blimp_morph_0017
    { 23,  845, 1039, 329, 508,  -169,  -205 }, // blimp_morph_0018
    { 24, 1090,  987, 366, 491,  -210,  -206 }, // blimp_morph_0019
    { 24,    2, 1402, 294, 496,  -140,  -208 }, // blimp_morph_0020
    { 23, 1644,  991, 295, 499,  -141,  -210 }, // blimp_morph_0021
    { 24,  298, 1402, 294, 495,  -143,  -209 }, // blimp_morph_0022
    { 25, 1673,    2, 304, 466,  -165,  -207 }, // blimp_morph_0023
    { 26, 1346,  448, 295, 454,  -163,  -211 }, // blimp_morph_0024
    { 28, 1061,  426, 294, 394,  -167,  -178 }, // blimp_morph_0025
    { 34,  256, 1252, 300, 309,  -172,  -110 }, // blimp_morph_0026
    { 27, 1321, 1210, 217, 304,  -124,   -88 }, // blimp_morph_0027
    { 34,    2, 1312, 248, 237,  -133,   -22 }, // blimp_morph_0028
    { 30, 1152,  799, 280, 252,   -99,   -38 }, // blimp_morph_0029
    { 26, 1643,  902, 369, 451,  -118,  -231 }, // blimp_morph_0030
    { 25, 1423, 1432, 426, 467,  -172,  -247 }, // blimp_morph_0031
    { 25,  484,    2, 483, 436,  -217,  -209 }, // blimp_morph_0032
    { 26, 1372,    2, 458, 444,  -189,  -215 }, // blimp_morph_0033
    { 26,  910,  364, 434, 455,  -161,  -224 }, // blimp_morph_0034
    { 26,    2,    2, 441, 466,  -176,  -231 }, // blimp_morph_0035
    { 7, 1152,    2, 735, 469,  -195,  -232 }, // blimp_morph_0036
    { 25,    2,  908, 459, 474,  -197,  -233 }, // blimp_morph_0037
    { 25, 1322,  483, 466, 477,  -198,  -234 }, // blimp_morph_0038
    { 23,  590,    2, 488, 517,  -194,  -256 }, // blimp_morph_0039
    { 22, 1363,    2, 518, 548,  -197,  -275 }, // blimp_morph_0040
    { 14, 1323, 1437, 547, 578,  -202,  -287 }, // blimp_morph_0041
    { 22,    2, 1249, 561, 612,  -197,  -303 }, // blimp_morph_0042
    { 20,    2,  733, 657, 724,  -250,  -354 }, // blimp_morph_0043
    { 15, 1326,  790, 711, 763,  -279,  -385 }, // blimp_morph_0044
    { 15,  794,    2, 725, 786,  -283,  -398 }, // blimp_morph_0045
    { 8,    2,  762, 944, 799,  -407,  -405 }, // blimp_morph_0046
    { 16,    2,  678, 747, 774,  -289,  -388 }, // blimp_morph_0047
    { 18,    2,  743, 730, 758,  -267,  -378 }, // blimp_morph_0048
    { 16,  779,    2, 774, 771,  -305,  -380 }, // blimp_moon_idle_0001
    { 15,  544,  790, 780, 752,  -299,  -376 }, // blimp_moon_idle_0002
    { 12,    2,  807, 802, 712,  -306,  -359 }, // blimp_moon_idle_0003
    { 12,  706,    2, 803, 700,  -298,  -351 }, // blimp_moon_idle_0004
    { 6, 1161, 1344, 816, 639,  -302,  -335 }, // blimp_moon_idle_0005
    { 15,    2,    2, 790, 659,  -280,  -341 }, // blimp_moon_idle_0006
    { 18,  769,    2, 759, 675,  -256,  -342 }, // blimp_moon_idle_0007
    { 20,  719,    2, 725, 698,  -233,  -353 }, // blimp_moon_idle_0008
    { 21,    2,  722, 703, 717,  -211,  -360 }, // blimp_moon_idle_0009
    { 20,    2,    2, 715, 729,  -226,  -360 }, // blimp_moon_idle_0010
    { 19,  746,    2, 732, 742,  -246,  -365 }, // blimp_moon_idle_0011
    { 19,    2,    2, 742, 755,  -258,  -365 }, // blimp_moon_idle_0012
    { 17,    2,  775, 760, 768,  -278,  -368 }, // blimp_moon_idle_0013
    { 17,  776,  692, 768, 766,  -286,  -374 }, // blimp_moon_idle_0014
    { 16,  751,  775, 773, 763,  -297,  -374 }, // blimp_moon_idle_0015
    { 17,    2,    2, 772, 771,  -302,  -382 }, // blimp_moon_idle_0016
    { 14,    2,  798, 538, 794,   -82,  -389 }, // blimp_moon_death_0001
    { 15,    2,  663, 540, 790,   -85,  -383 }, // blimp_moon_death_0002
    { 13,  725,    2, 554, 797,  -105,  -383 }, // blimp_moon_death_0003
    { 14, 1105,  644, 563, 791,  -116,  -373 }, // blimp_moon_death_0004
    { 13, 1281,    2, 575, 795,  -132,  -366 }, // blimp_moon_death_0005
    { 13, 1281,  799, 566, 795,  -124,  -373 }, // blimp_moon_death_0006
    { 13,  588,  803, 580, 799,  -138,  -383 }, // blimp_moon_death_0007
    { 11, 1437,  807, 603, 800,  -158,  -385 }, // blimp_moon_death_0008
    { 5, 1348,    2, 626, 806,  -182,  -393 }, // blimp_moon_death_0009
    { 11,    2,    2, 617, 806,  -176,  -392 }, // blimp_moon_death_0010
    { 11,  621,    2, 622, 804,  -180,  -389 }, // blimp_moon_death_0011
    { 11,    2,  810, 628, 805,  -178,  -391 }, // blimp_moon_death_0012
    { 4, 1392,  859, 634, 810,  -184,  -394 }, // blimp_moon_death_0013
    { 4, 1437,    2, 603, 806,  -152,  -396 }, // blimp_moon_death_0014
    { 13,    2,  803, 584, 799,  -129,  -389 }, // blimp_moon_death_0015
    { 14,  542,  798, 561, 793,  -105,  -388 }, // blimp_moon_death_0016
    { 10,    2,  800, 728, 806,  -261,  -406 }, // blimp_moon_attack_0001
    { 12,  806,  704, 711, 801,  -237,  -403 }, // blimp_moon_attack_0002
    { 14,    2,    2, 698, 794,  -208,  -399 }, // blimp_moon_attack_0003
    { 13,    2,    2, 721, 799,  -216,  -393 }, // blimp_moon_attack_0004
    { 11, 1245,    2, 735, 803,  -219,  -390 }, // blimp_moon_attack_0005
    { 12,    2,    2, 702, 803,  -236,  -394 }, // blimp_moon_attack_0006
    { 18,  769,  679, 758, 702,  -266,  -344 }, // blimp_moon_attack_0007
    { 16,    2,    2, 775, 674,  -272,  -319 }, // blimp_moon_attack_0008
    { 14,  702,    2, 793, 640,  -279,  -307 }, // blimp_moon_attack_0009
    { 17,  776,    2, 772, 688,  -280,  -329 }, // blimp_moon_attack_0010
    { 17,  776,    2, 772, 688,  -280,  -329 }, // blimp_moon_attack_0010
    { 18,    2,    2, 765, 739,  -287,  -361 }, // blimp_moon_attack_0011
    { 11,  632,  808, 803, 778,  -338,  -387 }, // blimp_moon_attack_0012
    { 8,  948, 1067, 906, 778,  -439,  -383 }, // blimp_moon_attack_0013
    { 9,    2,  796, 901, 781,  -436,  -388 }, // blimp_moon_attack_0014
    { 9,    2,    2, 902, 792,  -435,  -394 }, // blimp_moon_attack_0015
    { 10,  903,  791, 897, 797,  -432,  -396 }, // blimp_moon_attack_0016
    { 9,  906,  790, 901, 805,  -436,  -401 }, // blimp_moon_attack_0017
    { 10,    2,    2, 899, 796,  -433,  -394 }, // blimp_moon_attack_0018
    { 9,  906,    2, 902, 786,  -434,  -391 }, // blimp_moon_attack_0019
    { 10,  903,    2, 899, 787,  -432,  -391 }, // blimp_moon_attack_0020
    { 11,  632,  808, 803, 778,  -338,  -387 }, // blimp_moon_attack_0012
    { 18,    2,    2, 765, 739,  -287,  -361 }, // blimp_moon_attack_0011
    { 17,  776,    2, 772, 688,  -280,  -329 }, // blimp_moon_attack_0010
    { 14,  702,    2, 793, 640,  -279,  -307 }, // blimp_moon_attack_0009
    { 16,    2,    2, 775, 674,  -272,  -319 }, // blimp_moon_attack_0008
    { 18,  769,  679, 758, 702,  -266,  -344 }, // blimp_moon_attack_0007
    { 19, 1140, 1487, 319, 549,   -46,  -276 }, // blimp_moon_smoke_0001
    { 21,  594,    2, 412, 648,   -78,  -313 }, // blimp_moon_smoke_0002
    { 16, 1555,    2, 448, 679,   -97,  -330 }, // blimp_moon_smoke_0003
    { 12, 1519,  728, 485, 722,  -117,  -355 }, // blimp_moon_smoke_0004
    { 12, 1519,    2, 511, 724,  -138,  -355 }, // blimp_moon_smoke_0005
    { 19, 1480,    2, 539, 741,  -161,  -364 }, // blimp_moon_smoke_0006
    { 19,  581,  759, 557, 747,  -187,  -370 }, // blimp_moon_smoke_0007
    { 19,    2,  759, 577, 750,  -212,  -375 }, // blimp_moon_smoke_0008
    { 19, 1140,  746, 584, 739,  -241,  -372 }, // blimp_moon_smoke_0009
    { 21,    2,    2, 590, 718,  -271,  -381 }, // blimp_moon_smoke_0010
    { 20, 1280,  702, 602, 720,  -310,  -389 }, // blimp_moon_smoke_0011
    { 20,  661,  733, 617, 720,  -344,  -388 }, // blimp_moon_smoke_0012
    { 15, 1521,    2, 402, 716,  -160,  -386 }, // blimp_moon_smoke_0013
    { 20, 1280, 1424, 418, 619,  -199,  -287 }, // blimp_moon_smoke_0014
    { 18,  519, 1503, 200, 503,   -10,  -285 }, // blimp_moon_smoke_0015
    { 19,  981, 1931, 153,  94,   -82,   -44 }, // b_blimp_enemy_idle_0001
    { 14,  695, 1927, 162,  95,   -83,   -45 }, // b_blimp_enemy_idle_0002
    { 13,  888, 1945, 171,  95,   -88,   -45 }, // b_blimp_enemy_idle_0003
    { 13,  542, 1945, 171,  97,   -90,   -45 }, // b_blimp_enemy_idle_0004
    { 13,  715, 1945, 171,  97,   -91,   -44 }, // b_blimp_enemy_idle_0005
    { 12,  357, 1912, 173,  95,   -92,   -43 }, // b_blimp_enemy_idle_0006
    { 4, 1859, 1900, 179,  95,   -94,   -45 }, // b_blimp_enemy_idle_0007
    { 12,  181, 1912, 174,  95,   -90,   -45 }, // b_blimp_enemy_idle_0008
    { 14, 1872, 1938, 168,  96,   -89,   -46 }, // b_blimp_enemy_idle_0009
    { 14,  530, 1927, 163,  96,   -89,   -46 }, // b_blimp_enemy_idle_0010
    { 15,  544,  663, 154,  97,   -83,   -46 }, // b_blimp_enemy_idle_0011
    { 17,  524, 1912, 154,  97,   -83,   -47 }, // b_blimp_enemy_idle_0012
    { 12,    2, 1912, 177,  96,   -81,   -46 }, // b_blimp_enemy_turn_0001
    { 21, 1731, 1947, 140,  99,   -75,   -45 }, // b_blimp_enemy_turn_0002
    { 35,  226,  580, 107, 104,   -43,   -49 }, // b_blimp_enemy_turn_0003
    { 29, 1942, 1410, 104, 106,   -46,   -51 }, // b_blimp_enemy_turn_0004
    { 31, 1953,  275,  93, 102,   -34,   -48 }, // b_blimp_enemy_turn_0005
    { 32,  673, 1948, 111,  98,   -39,   -46 }, // b_blimp_enemy_turn_0006
    { 21, 1446, 1947, 141,  95,   -47,   -44 }, // b_blimp_enemy_turn_0007
    { 19,  981, 1931, 153,  94,   -82,   -44 }, // b_blimp_enemy_idle_0001
    { 10,  732, 1511, 165,  95,   -83,   -45 }, // b_blimp_enemy_attack_0001
    { 14,  859, 1927, 157,  93,   -73,   -44 }, // b_blimp_enemy_attack_0002
    { 21, 1873, 1947, 139,  93,   -61,   -44 }, // b_blimp_enemy_attack_0003
    { 22,  997, 1104, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0004
    { 26,  900, 1947, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    { 26,  900, 1947, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    { 26, 1034, 1947, 130,  95,   -54,   -43 }, // b_blimp_enemy_attack_0006
    { 21, 1302, 1947, 142,  96,   -67,   -43 }, // b_blimp_enemy_attack_0007
    { 21, 1157, 1947, 143,  92,   -66,   -40 }, // b_blimp_enemy_attack_0008
    { 22, 1131, 1636, 136,  93,   -60,   -41 }, // b_blimp_enemy_attack_0009
    { 15,  408, 1455, 133,  94,   -57,   -43 }, // b_blimp_enemy_attack_0010
    { 26,  900, 1947, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    { 26,  900, 1947, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    { 22,  997, 1104, 132,  92,   -59,   -42 }, // b_blimp_enemy_attack_0004
    { 21, 1873, 1947, 139,  93,   -61,   -44 }, // b_blimp_enemy_attack_0003
    { 14,  859, 1927, 157,  93,   -73,   -44 }, // b_blimp_enemy_attack_0002
    { 10,  732, 1511, 165,  95,   -83,   -45 }, // b_blimp_enemy_attack_0001
    { 32, 1012, 1944, 124, 101,  -106,   -53 }, // blimp_enemy_explode_0001
    { 11,    2, 1874, 189, 167,  -139,   -85 }, // blimp_enemy_explode_0002
    { 34, 1742, 1851, 231, 193,  -162,   -96 }, // blimp_enemy_explode_0003
    { 34,    2, 1825, 258, 217,  -172,  -108 }, // blimp_enemy_explode_0004
    { 32, 1392, 1804, 262, 213,  -166,  -108 }, // blimp_enemy_explode_0005
    { 7, 1777,  656, 267, 217,  -154,  -108 }, // blimp_enemy_explode_0006
    { 29, 1110, 1233, 282, 210,  -145,  -108 }, // blimp_enemy_explode_0007
    { 8, 1740,    2, 291, 210,  -143,  -109 }, // blimp_enemy_explode_0008
    { 24, 1699, 1838, 288, 206,  -136,  -105 }, // blimp_enemy_explode_0009
    { 24, 1406, 1838, 291, 202,  -128,  -105 }, // blimp_enemy_explode_0010
    { 8, 1204, 1847, 285, 197,  -120,  -103 }, // blimp_enemy_explode_0011
    { 8,  908, 1847, 294, 195,  -118,  -101 }, // blimp_enemy_explode_0012
    { 8, 1491, 1847, 261, 193,  -105,  -101 }, // blimp_enemy_explode_0013
    { 33, 1072, 1835, 260, 199,  -100,  -108 }, // blimp_enemy_explode_0014
    { 33, 1072, 1835, 260, 199,  -100,  -108 }, // blimp_enemy_explode_0014
    { 3, 1758, 1244,  44,  32,   -21,   -13 }, // blimp_enemy_bullet_a_0001_0
    { 4,  437, 2008,  34,  34,   -16,   -15 }, // blimp_enemy_bullet_a_0002
    { 1, 2010,  718,  29,  39,   -12,   -20 }, // blimp_enemy_bullet_a_0003
    { 4,  291, 2008,  35,  34,   -13,   -18 }, // blimp_enemy_bullet_a_0004
    { 4, 1268, 1900,  40,  28,   -15,   -14 }, // blimp_enemy_bullet_a_0005
    { 4,  400, 2008,  35,  32,   -13,   -16 }, // blimp_enemy_bullet_a_0006
    { 1, 2010,  676,  32,  40,   -11,   -23 }, // blimp_enemy_bullet_a_0007
    { 4,  328, 2008,  35,  33,   -15,   -17 }, // blimp_enemy_bullet_a_0008
    { 1, 2010,  406,  35,  47,   -18,   -21 }, // blimp_enemy_bullet_b_0001
    { 4,  127, 2008,  39,  37,   -17,   -14 }, // blimp_enemy_bullet_b_0002
    { 2, 2008,  362,  38,  38,   -16,   -17 }, // blimp_enemy_bullet_b_0003
    { 1, 2010,  455,  29,  45,   -12,   -21 }, // blimp_enemy_bullet_b_0004
    { 3, 1758, 1361,  40,  40,   -21,   -18 }, // blimp_enemy_bullet_b_0005
    { 4,    2, 2008,  40,  38,   -21,   -18 }, // blimp_enemy_bullet_b_0006
    { 2, 2003, 1967,  43,  36,   -21,   -14 }, // blimp_enemy_bullet_c_0001
    { 4,   44, 2008,  40,  38,   -18,   -15 }, // blimp_enemy_bullet_c_0002
    { 2, 2008,  442,  37,  38,   -15,   -18 }, // blimp_enemy_bullet_c_0003
    { 2, 2008,  518,  37,  36,   -13,   -16 }, // blimp_enemy_bullet_c_0004
    { 2, 2008,  482,  38,  34,   -15,   -13 }, // blimp_enemy_bullet_c_0005
    { 4,  250, 2008,  39,  34,   -16,   -13 }, // blimp_enemy_bullet_c_0006
    { 4,  871, 2007,  39,  39,   -19,   -17 }, // blimp_enemy_bullet_c_0007_0
    { 1, 2010,  759,  33,  38,   -16,   -16 }, // blimp_enemy_bullet_c_0008
    { 2, 2008,  193,  38,  42,   -19,   -21 }, // blimp_enemy_bullet_c_0009
    { 2, 2008,  667,  35,  35,   -16,   -18 }, // blimp_enemy_bullet_c_0010
    { 1, 1788, 1566,  49,  61,   -25,   -29 }, // blimp_enemy_bullet_pinkA_0001_0
    { 8,  583, 1989,  57,  50,   -27,   -23 }, // blimp_enemy_bullet_pinkA_0002
    { 8,  463, 1989,  58,  56,   -25,   -28 }, // blimp_enemy_bullet_pinkA_0003
    { 1, 1788, 1629,  49,  61,   -20,   -31 }, // blimp_enemy_bullet_pinkA_0004
    { 8,  523, 1989,  58,  55,   -28,   -26 }, // blimp_enemy_bullet_pinkA_0005
    { 7, 1986,  410,  60,  54,   -31,   -28 }, // blimp_enemy_bullet_pinkA_0006
    { 8, 1901, 1997,  54,  49,   -29,   -20 }, // blimp_enemy_bullet_pinkB_0001
    { 3, 1758,  737,  50,  52,   -26,   -23 }, // blimp_enemy_bullet_pinkB_0002
    { 1, 1994, 1589,  46,  56,   -23,   -27 }, // blimp_enemy_bullet_pinkB_0003
    { 8, 1992, 1712,  53,  51,   -24,   -25 }, // blimp_enemy_bullet_pinkB_0004
    { 4, 1867,  810,  58,  46,   -26,   -20 }, // blimp_enemy_bullet_pinkB_0005
    { 8, 1957, 1997,  53,  49,   -25,   -23 }, // blimp_enemy_bullet_pinkB_0006
    { 1, 1994, 1530,  46,  57,   -20,   -30 }, // blimp_enemy_bullet_pinkB_0007
    { 3, 1757,  791,  52,  50,   -26,   -23 }, // blimp_enemy_bullet_pinkB_0008
    { 1, 1574, 2028,  36,  15,   -28,    10 }, // blimp_ha_0001
    { 3, 1624, 1424,  72,  30,   -49,    -1 }, // blimp_ha_0002
    { 1, 1954, 1989,  84,  35,   -48,    -7 }, // blimp_ha_0003
    { 3, 1914, 1994, 114,  47,   -57,   -16 }, // blimp_ha_0004
    { 2,  999, 1985, 140,  58,   -70,   -23 }, // blimp_ha_0005
    { 3,  533, 1979, 152,  62,   -75,   -29 }, // blimp_ha_0006
    { 13,  349, 1955, 164,  68,   -77,   -34 }, // blimp_ha_0007
    { 3,  372, 1979, 159,  66,   -79,   -39 }, // blimp_ha_0008
    { 3,  208, 1979, 162,  67,   -80,   -46 }, // blimp_ha_0009
    { 10,  732, 1438, 169,  71,   -81,   -39 }, // blimp_ha_0010
    { 11, 1759, 1976, 172,  69,   -83,   -29 }, // blimp_ha_0011
    { 13,    2, 1955, 172,  72,   -83,   -25 }, // blimp_ha_0012
    { 13,  176, 1955, 171,  70,   -82,   -29 }, // blimp_ha_0013
    { 6, 1979, 1344,  59, 435,   -30,  -265 }, // tornado_intro_0001
    { 2, 1854, 1477,  66, 438,   -29,  -267 }, // tornado_intro_0002
    { 10, 1928,  654, 110, 521,   -93,  -271 }, // tornado_intro_0003
    { 13, 1858,  554, 157, 542,  -130,  -262 }, // tornado_intro_0004
    { 13, 1858,    2, 188, 550,  -100,  -264 }, // tornado_intro_0005
    { 10, 1804,  654, 122, 597,   -34,  -291 }, // tornado_intro_0006
    { 9, 1810,    2, 210, 682,  -120,  -331 }, // tornado_intro_0007
    { 3, 1544,  737, 211, 685,  -153,  -342 }, // tornado_intro_0008
    { 9, 1810,  686, 215, 669,  -150,  -349 }, // tornado_intro_0009
    { 8, 1856, 1067, 171, 643,   -96,  -326 }, // tornado_intro_0010
    { 10,  732,  800, 114, 636,   -29,  -319 }, // tornado_intro_0011
    { 10, 1804,    2, 202, 650,  -137,  -329 }, // tornado_intro_0012
    { 12, 1782, 1452, 242, 591,  -133,  -292 }, // tornado_intro_0013
    { 12, 1519, 1452, 261, 592,  -132,  -296 }, // tornado_intro_0014
    { 24, 1517,    2, 275, 499,  -126,  -290 }, // tornado_intro_0015
    { 24, 1794,    2, 249, 493,  -124,  -368 }, // tornado_intro_0016
    { 8,  679, 1563, 227, 451,  -105,  -326 }, // tornado_intro_0017
    { 33, 1805, 1418, 241, 330,  -106,  -205 }, // tornado_intro_0018
    { 32, 1778, 1401, 259, 334,  -123,  -204 }, // tornado_attack_0001
    { 34, 1766,  334, 247, 329,  -112,  -205 }, // tornado_attack_0002
    { 34,    2,  991, 252, 319,  -110,  -202 }, // tornado_attack_0003
    { 34, 1639,  984, 260, 317,  -108,  -194 }, // tornado_attack_0004
    { 34,  628,  650, 274, 321,  -108,  -194 }, // tornado_attack_0005
    { 34, 1419,  337, 266, 326,  -102,  -199 }, // tornado_attack_0006
    { 26, 1791, 1694, 244, 334,   -99,  -201 }, // tornado_attack_0007
    { 32, 1778,  722, 257, 338,  -114,  -205 }, // tornado_attack_0008
    { 32, 1766, 1062, 280, 337,  -145,  -208 }, // tornado_attack_0009
    { 26, 1794, 1355, 246, 337,  -110,  -211 }, // tornado_attack_0010
    { 33, 1781,  374, 260, 330,  -104,  -212 }, // tornado_attack_0011
    { 34, 1420,    2, 344, 333,  -182,  -211 }, // tornado_attack_0012
    { 31, 1078,  793, 270, 346,   -92,  -221 }, // tornado_attack_0013
    { 29, 1784, 1066, 261, 342,   -93,  -223 }, // tornado_attack_0014
    { 32, 1779,    2, 259, 342,  -101,  -218 }, // tornado_attack_0015
    { 25, 1790,  470, 251, 337,  -106,  -211 }, // tornado_attack_0016
    { 24, 1004, 1161,  84,  84,   -42,   -42 }, // sagg_star_0001
    { 14, 1960, 1175,  84,  86,   -41,   -41 }, // sagg_star_0002
    { 24, 1004, 1247,  84,  84,   -43,   -42 }, // sagg_star_0003
    { 24, 1004, 1333,  83,  84,   -43,   -41 }, // sagg_star_0004
    { 23, 1091, 1883,  83,  86,   -42,   -42 }, // sagg_star_0005
    { 24, 1004, 1074,  78,  85,   -39,   -43 }, // sagg_star_0006
    { 24, 1004,  987,  81,  85,   -40,   -43 }, // sagg_star_0007
    { 25, 1790,  809,  82,  84,   -40,   -42 }, // sagg_star_0008
    { 18, 1868, 1961,  87,  84,   -46,   -41 }, // sagg_star_0009
    { 18, 1957, 1961,  85,  84,   -44,   -42 }, // sagg_star_0010
    { 27,  730,  687,  84,  82,   -42,   -40 }, // sagg_star_0011
    { 27,  987, 1124,  83,  82,   -39,   -40 }, // sagg_star_0012
    { 27, 1459,  769,  81,  83,   -39,   -41 }, // sagg_star_0013
    { 25, 1851, 1858, 151, 167,   -75,   -84 }, // sagg_star_death_0001
    { 35, 1169,    2, 224, 215,  -109,  -118 }, // sagg_star_death_0002
    { 34,  262, 1811, 240, 231,  -119,  -125 }, // sagg_star_death_0003
    { 34,  516, 1804, 246, 238,  -120,  -128 }, // sagg_star_death_0004
    { 34,  260, 1563, 254, 246,  -123,  -133 }, // sagg_star_death_0005
    { 11, 1227, 1860, 174, 185,   -84,   -89 }, // sagg_star_death_0006
    { 35, 1802,  201, 184, 199,   -92,   -94 }, // sagg_star_death_0007
    { 35, 1613,    2, 187, 201,   -92,   -94 }, // sagg_star_death_0008
    { 35,  947,  230, 192, 206,   -91,   -97 }, // sagg_star_death_0009
    { 25, 1851, 1650, 194, 206,   -93,   -96 }, // sagg_star_death_0010
    { 35,  749,  359, 125, 125,   -56,   -61 }, // sagg_star_death_0011
    { 35,  749,  233, 126, 124,   -56,   -59 }, // sagg_star_death_0012
    { 35,  618,  233, 129, 125,   -54,   -61 }, // sagg_star_death_0013
    { 35,    2,  249, 129, 128,   -55,   -63 }, // sagg_star_death_0014
    { 35, 1406,  542, 133, 132,   -55,   -65 }, // sagg_star_death_0015
    { 35, 1406,  542, 133, 132,   -55,   -65 }, // sagg_star_death_0015
    { 0, 1293, 1968, 408,  31,  -205,   -13 }, // sagg_arrow_0001
    { 0,  877, 1968, 414,  30,  -208,   -11 }, // sagg_arrow_0002
    { 2,  424, 1955, 401,  31,  -205,   -11 }, // sagg_arrow_0003
    { 2,  832, 1925, 390,  58,  -205,   -33 }, // sagg_arrow_0004
    { 2,    2, 1925, 420,  70,  -207,   -30 }, // sagg_arrow_0005
    { 2,    2, 1997, 419,  36,  -208,   -17 }, // sagg_arrow_0006
    { 2,  424, 1925, 406,  28,  -204,   -13 }, // sagg_arrow_0007
    { 2,  423, 1997, 418,  39,  -208,   -17 }, // sagg_arrow_0008
    { 1, 2019, 1865,  26, 122,   -24,  -605 }, // orb_attack_intro_0001
    { 2, 2008,    2,  38, 189,   -31,  -466 }, // orb_attack_intro_0002
    { 6, 1979, 1781,  67, 184,   -39,  -246 }, // orb_attack_intro_0003
    { 15, 1925,  472, 106, 153,   -62,  -110 }, // orb_attack_intro_0004
    { 35, 1674,  661, 133, 129,   -73,   -59 }, // orb_attack_intro_0005
    { 25, 1874, 1299, 135, 131,   -73,   -63 }, // orb_attack_intro_0006
    { 30, 1900,  844, 124, 138,   -68,   -79 }, // orb_attack_intro_0007
    { 33, 1807,  245, 134, 125,   -72,   -74 }, // orb_attack_loop_0001
    { 30, 1240, 1861, 136, 136,   -74,   -77 }, // orb_attack_loop_0002
    { 35, 1377,  226, 122, 135,   -66,   -80 }, // orb_attack_loop_0003
    { 34, 1302, 1888, 133, 135,   -73,   -80 }, // orb_attack_loop_0004
    { 15,  700,  663,  91, 104,   -42,   -66 }, // orb_attack_leave_0001
    { 34,  341,  612, 285, 330,  -135,  -188 }, // orb_attack_leave_0002
    { 35,  947,    2, 220, 226,  -109,  -122 }, // orb_attack_leave_0003
    { 34, 1506, 1303, 234, 235,  -120,  -128 }, // orb_attack_leave_0004
    { 35, 1395,    2, 216, 222,  -105,  -126 }, // orb_attack_leave_0005
    { 35, 1169,  219, 206, 205,  -103,  -115 }, // orb_attack_leave_0006
    { 35, 1802,    2, 199, 197,   -97,  -107 }, // orb_attack_leave_0007
    { 35, 1802,    2, 199, 197,   -97,  -107 }, // orb_attack_leave_0007
    { 11, 1403, 1860, 173, 180,   -86,   -88 }, // orb_large_fx_0001
    { 25, 1851, 1432, 195, 216,   -97,  -115 }, // orb_large_fx_0002
    { 35,  716,    2, 229, 229,  -113,  -113 }, // orb_large_fx_0003
    { 33, 1807,    2, 238, 241,  -119,  -116 }, // orb_large_fx_0004
    { 2, 1726, 1985,  46,  28,   -10,   -11 }, // orb_bullet_stream_0001
    { 2, 1141, 2002, 107,  32,    17,   -10 }, // orb_bullet_stream_0002
    { 2,  843, 2002, 154,  37,   153,   -14 }, // orb_bullet_stream_0003
    { 1, 1425, 1990, 527,  36,     5,   -15 }, // orb_bullet_stream_0004
    { 1,    2, 1990, 725,  40,    68,   -17 }, // orb_bullet_stream_0005
    { 0,  850, 2005, 842,  39,   198,   -16 }, // orb_bullet_stream_0006
    { 0,    2, 1968, 873,  35,   230,   -15 }, // orb_bullet_stream_0007
    { 1,  729, 1990, 694,  36,   255,   -16 }, // orb_bullet_stream_0008
    { 0,    2, 2005, 846,  33,   270,   -16 }, // orb_bullet_stream_0009
    { 0,    2, 2005, 846,  33,   270,   -16 }, // orb_bullet_stream_0009
    { 11, 1982,    2,  63,  62,   -32,  -358 }, // blimp_moon_ufo_beam_0001
    { 2, 1726, 1925,  58,  58,   -29,  -356 }, // blimp_moon_ufo_beam_0002
    { 1, 1994, 1647,  52,  53,   -27,  -353 }, // blimp_moon_ufo_beam_0003
    { 13, 1974, 1098,  65, 116,   -34,  -360 }, // blimp_moon_ufo_beam_0004
    { 5, 1959, 1802,  66, 194,   -33,  -356 }, // blimp_moon_ufo_beam_0005
    { 10, 1927, 1585,  74, 346,   -34,  -352 }, // blimp_moon_ufo_beam_0006
    { 9, 1972, 1357,  74, 597,   -34,  -360 }, // blimp_moon_ufo_beam_0007
    { 3, 1951,    2,  82, 715,   -36,  -355 }, // blimp_moon_ufo_beam_0008
    { 2, 1941,    2,  65, 723,   -29,  -350 }, // blimp_moon_ufo_beam_0009
    { 3, 1811,  736, 111, 727,   -52,  -361 }, // blimp_moon_ufo_beam_0010
    { 3, 1811,    2, 138, 732,   -69,  -364 }, // blimp_moon_ufo_beam_0011
    { 1, 1840,  956, 152, 744,   -76,  -372 }, // blimp_moon_ufo_beam_0012
    { 3, 1656,    2, 153, 733,   -77,  -362 }, // blimp_moon_ufo_beam_0013
    { 1, 1855,  205, 153, 749,   -77,  -377 }, // blimp_moon_ufo_beam_0014
    { 2, 1788,  740, 153, 735,   -79,  -358 }, // blimp_moon_ufo_beam_0015
    { 2, 1788,    2, 151, 736,   -76,  -368 }, // blimp_moon_ufo_beam_0016
    { 3, 1924,  736, 112, 723,   -59,  -351 }, // blimp_moon_ufo_beam_0017
    { 2, 1943,  727,  71, 722,   -35,  -348 }, // blimp_moon_ufo_beam_0018
    { 5, 1976,    2,  63, 667,   -31,  -300 }, // blimp_moon_ufo_beam_0019
    { 5, 1984,  671,  60, 622,   -32,  -288 }, // blimp_moon_ufo_beam_0020
    { 2, 1943, 1451,  58, 593,   -32,  -282 }, // blimp_moon_ufo_beam_0021
    { 2, 1787, 1477,  65, 540,   -30,  -244 }, // blimp_moon_ufo_beam_0022
    { 1, 1994, 1322,  52, 206,   -29,    84 }, // blimp_moon_ufo_beam_0023
    { 3, 1758,  894,  48,  48,   -28,   240 }, // blimp_moon_ufo_beam_0024
    { 3,    2, 1979, 204,  67,  -105,   -33 }, // blimp_moon_ufo_0001
    { 7, 1435, 1884, 202,  69,  -104,   -35 }, // blimp_moon_ufo_0002
    { 4, 1241, 1932, 204,  71,  -106,   -35 }, // blimp_moon_ufo_0003
    { 4,  209, 1932, 205,  71,  -106,   -36 }, // blimp_moon_ufo_0004
    { 7, 1639, 1884, 201,  73,  -103,   -37 }, // blimp_moon_ufo_0005
    { 7,  412, 1932, 203,  70,  -106,   -36 }, // blimp_moon_ufo_0006
    { 4,  829, 1932, 204,  73,  -106,   -37 }, // blimp_moon_ufo_0007
    { 4, 1447, 1900, 204,  71,  -106,   -36 }, // blimp_moon_ufo_0008
    { 3, 1648, 1710, 206,  70,  -105,   -35 }, // blimp_moon_ufo_0009
    { 4,  416, 1932, 205,  70,  -107,   -36 }, // blimp_moon_ufo_0010
    { 7,  617, 1932, 203,  70,  -105,   -35 }, // blimp_moon_ufo_0011
    { 7,  822, 1932, 203,  70,  -104,   -35 }, // blimp_moon_ufo_0012
    { 4, 1653, 1973, 203,  72,  -106,   -37 }, // blimp_moon_ufo_0013
    { 7, 1842, 1884, 201,  72,  -105,   -37 }, // blimp_moon_ufo_0014
    { 4, 1035, 1932, 204,  72,  -106,   -38 }, // blimp_moon_ufo_0015
    { 9,  225, 1859, 201,  69,  -102,   -36 }, // blimp_moon_ufo_0016
    { 3, 1811,  736, 111, 727,   -52,  -361 }, // blimp_moon_ufo_beam_0010
    { 3, 1811,    2, 138, 732,   -69,  -364 }, // blimp_moon_ufo_beam_0011
    { 1, 1840,  956, 152, 744,   -76,  -372 }, // blimp_moon_ufo_beam_0012
    { 3, 1656,    2, 153, 733,   -77,  -362 }, // blimp_moon_ufo_beam_0013
    { 1, 1855,  205, 153, 749,   -77,  -377 }, // blimp_moon_ufo_beam_0014
    { 2, 1788,  740, 153, 735,   -79,  -358 }, // blimp_moon_ufo_beam_0015
    { 2, 1788,    2, 151, 736,   -76,  -368 }, // blimp_moon_ufo_beam_0016
    { 3, 1924,  736, 112, 723,   -59,  -351 }, // blimp_moon_ufo_beam_0017
    { 2, 1943,  727,  71, 722,   -35,  -348 }, // blimp_moon_ufo_beam_0018
    { 5, 1976,    2,  63, 667,   -31,  -300 }, // blimp_moon_ufo_beam_0019
    { 5, 1984,  671,  60, 622,   -32,  -288 }, // blimp_moon_ufo_beam_0020
    { 2, 1943, 1451,  58, 593,   -32,  -282 }, // blimp_moon_ufo_beam_0021
    { 2, 1787, 1477,  65, 540,   -30,  -244 }, // blimp_moon_ufo_beam_0022
    { 1, 1994, 1322,  52, 206,   -29,    84 }, // blimp_moon_ufo_beam_0023
    { 3, 1758,  894,  48,  48,   -28,   240 }, // blimp_moon_ufo_beam_0024
    { 11, 1982,    2,  63,  62,   -32,  -358 }, // blimp_moon_ufo_beam_0001
    { 2, 1726, 1925,  58,  58,   -29,  -356 }, // blimp_moon_ufo_beam_0002
    { 1, 1994, 1647,  52,  53,   -27,  -353 }, // blimp_moon_ufo_beam_0003
    { 13, 1974, 1098,  65, 116,   -34,  -360 }, // blimp_moon_ufo_beam_0004
    { 5, 1959, 1802,  66, 194,   -33,  -356 }, // blimp_moon_ufo_beam_0005
    { 10, 1927, 1585,  74, 346,   -34,  -352 }, // blimp_moon_ufo_beam_0006
    { 9, 1972, 1357,  74, 597,   -34,  -360 }, // blimp_moon_ufo_beam_0007
    { 3, 1951,    2,  82, 715,   -36,  -355 }, // blimp_moon_ufo_beam_0008
    { 2, 1941,    2,  65, 723,   -29,  -350 }, // blimp_moon_ufo_beam_0009
    { 7, 1435, 1955, 202,  68,  -103,   -33 }, // bronze_blimp_moon_ufo_0001
    { 7, 1639, 1959, 201,  70,  -103,   -35 }, // bronze_blimp_moon_ufo_0002
    { 7, 1231, 1884, 202,  72,  -104,   -35 }, // bronze_blimp_moon_ufo_0003
    { 4,    2, 1932, 205,  72,  -105,   -36 }, // bronze_blimp_moon_ufo_0004
    { 9,  428, 1859, 200,  73,  -102,   -37 }, // bronze_blimp_moon_ufo_0005
    { 7, 1842, 1958, 201,  71,  -104,   -36 }, // bronze_blimp_moon_ufo_0006
    { 4,  623, 1932, 204,  74,  -105,   -37 }, // bronze_blimp_moon_ufo_0007
    { 7, 1231, 1958, 202,  71,  -104,   -36 }, // bronze_blimp_moon_ufo_0008
    { 3, 1440, 1710, 206,  71,  -103,   -35 }, // bronze_blimp_moon_ufo_0009
    { 4, 1447, 1973, 204,  71,  -105,   -36 }, // bronze_blimp_moon_ufo_0010
    { 7,  207, 1932, 203,  71,  -103,   -35 }, // bronze_blimp_moon_ufo_0011
    { 4, 1653, 1900, 204,  71,  -104,   -35 }, // bronze_blimp_moon_ufo_0012
    { 7,    2, 1932, 203,  75,  -104,   -37 }, // bronze_blimp_moon_ufo_0013
    { 9,  225, 1930, 200,  73,  -103,   -37 }, // bronze_blimp_moon_ufo_0014
    { 7, 1027, 1932, 202,  73,  -104,   -38 }, // bronze_blimp_moon_ufo_0015
    { 9,  427, 1934, 200,  70,  -101,   -36 }, // bronze_blimp_moon_ufo_0016
    { 35, 1674,  542,  97, 100,   -93,   -53 }, // blimp_star_a_0001
    { 34, 1947,  769,  89, 101,   -90,   -54 }, // blimp_star_a_0002
    { 13, 1974, 1322,  72, 102,   -84,   -54 }, // blimp_star_a_0003
    { 35,  385,  236,  85, 101,   -89,   -53 }, // blimp_star_a_0004
    { 35,  216,  992,  97,  98,   -92,   -53 }, // blimp_star_a_0005
    { 23, 1091, 1678,  83, 101,   -88,   -53 }, // blimp_star_a_0006
    { 14, 1018, 1927,  73, 106,   -81,   -55 }, // blimp_star_a_0007
    { 27, 1509,  334,  88, 103,   -90,   -54 }, // blimp_star_a_0008
    { 24, 1945, 1733,  98, 103,   -93,   -55 }, // blimp_star_a_0009
    { 12,  706,  704,  90, 101,   -89,   -54 }, // blimp_star_a_0010
    { 13, 1974, 1426,  72, 102,   -84,   -54 }, // blimp_star_a_0011
    { 34, 1947,  665,  85, 102,   -88,   -55 }, // blimp_star_a_0012
    { 35,  545,  873,  96, 100,   -92,   -54 }, // blimp_star_a_0013
    { 23, 1091, 1781,  79, 100,   -85,   -52 }, // blimp_star_a_0014
    { 13, 1974, 1216,  71, 104,   -80,   -55 }, // blimp_star_a_0015
    { 34, 1947,  872,  89, 101,   -90,   -54 }, // blimp_star_a_0016
    { 29, 1936,  114, 110, 108,  -100,   -58 }, // blimp_star_b_0001
    { 35,    2,  379, 113, 113,  -103,   -58 }, // blimp_star_b_0002
    { 34,  904,  764, 111, 112,  -103,   -54 }, // blimp_star_b_0003
    { 29, 1936,    2, 110, 110,   -98,   -60 }, // blimp_star_b_0004
    { 27, 1936,  890, 110, 111,  -101,   -57 }, // blimp_star_b_0005
    { 27, 1936,  774, 110, 114,  -102,   -54 }, // blimp_star_b_0006
    { 34,  904,  650, 112, 112,  -101,   -56 }, // blimp_star_b_0007
    { 35,  671,  757, 107, 107,   -99,   -53 }, // blimp_star_c_0001
    { 35,  561,  557, 108, 105,  -100,   -49 }, // blimp_star_c_0002
    { 35,  671,  592, 105, 108,   -97,   -54 }, // blimp_star_c_0003
    { 35,  995,  758, 106, 107,  -100,   -54 }, // blimp_star_c_0004
    { 35, 1501,  226, 110, 106,  -101,   -52 }, // blimp_star_c_0005
    { 35,  439,  867, 104,  99,   -93,   -48 }, // blimp_star_c_0006
    { 35,  987,  438, 109, 103,   -98,   -50 }, // blimp_star_c_0007
    { 35,  223,  686, 106, 103,   -97,   -48 }, // blimp_star_c_0008
    { 31, 1939,  668, 107, 108,   -98,   -54 }, // blimp_star_c_0009
    { 35, 1651,  792, 106, 108,   -98,   -56 }, // blimp_star_c_0010
    { 27, 1944, 1228, 102, 109,   -98,   -53 }, // blimp_star_c_0011
    { 33,  604, 1926, 103, 105,   -97,   -46 }, // blimp_star_c_0012
    { 33, 1334, 1835, 104, 104,   -97,   -49 }, // blimp_star_c_0013
    { 35,  108, 1077,  93,  97,   -40,   -52 }, // blimp_dash_fx_explode_0001
    { 26,  452, 1510, 143, 153,   -65,   -83 }, // blimp_dash_fx_explode_0002
    { 26, 1832,  219, 205, 207,   -98,  -107 }, // blimp_dash_fx_explode_0003
    { 35,  251,    2, 230, 232,  -109,  -121 }, // blimp_dash_fx_explode_0004
    { 34,    2, 1563, 256, 260,  -122,  -133 }, // blimp_dash_fx_explode_0005
    { 32, 1778, 1737, 266, 268,  -125,  -138 }, // blimp_dash_fx_explode_0006
    { 34, 1742, 1571, 275, 278,  -129,  -142 }, // blimp_dash_fx_explode_0007
    { 33, 1110, 1149, 284, 288,  -133,  -147 }, // blimp_dash_fx_explode_0008
    { 34,  609,  973, 292, 304,  -136,  -156 }, // blimp_dash_fx_explode_0009
    { 34, 1338,  665, 299, 319,  -140,  -163 }, // blimp_dash_fx_explode_0010
    { 34, 1222,  986, 311, 307,  -145,  -146 }, // blimp_dash_fx_explode_0011
    { 34,  904,  954, 316, 308,  -148,  -146 }, // blimp_dash_fx_explode_0012
    { 33, 1440, 1764, 337, 269,  -151,  -129 }, // blimp_dash_fx_explode_0013
    { 34,  366,  322, 339, 288,  -153,  -138 }, // blimp_dash_fx_explode_0014
    { 34, 1073,    2, 345, 294,  -154,  -140 }, // blimp_dash_fx_explode_0015
    { 34, 1073,    2, 345, 294,  -154,  -140 }, // blimp_dash_fx_explode_0015
    { 1,    2, 2032,  14,  14,    -7,    -6 }, // orb_small_fx_0001
    { 1, 1978, 2026,  20,  19,   -10,    -8 }, // orb_small_fx_0002
    { 2, 2016,  890,  26,  28,   -14,   -14 }, // orb_small_fx_0003
    { 4,  581, 2008,  32,  34,   -17,   -15 }, // orb_small_fx_0004
    { 1, 2010,  799,  33,  38,   -17,   -20 }, // orb_small_fx_0005
    { 1, 2010,  592,  34,  40,   -17,   -20 }, // orb_small_fx_0006
    { 1, 2010,  634,  34,  40,   -17,   -20 }, // orb_small_fx_0007
    { 1, 2010,  502,  31,  44,   -14,   -23 }, // orb_small_fx_0008
    { 8, 1838, 1997,  61,  49,   -22,   -26 }, // blimp_star_fx_0001
    { 4, 1858, 1997,  70,  49,   -19,   -24 }, // blimp_star_fx_0002
    { 4, 1930, 1997,  67,  49,   -10,   -24 }, // blimp_star_fx_0003
    { 4, 1739,  810,  63,  46,     4,   -25 }, // blimp_star_fx_0004
    { 3,  984, 1979,  60,  44,    14,   -24 }, // blimp_star_fx_0005
    { 2, 1250, 2002, 103,  39,   -23,   -21 }, // blimp_star_fx_0006
    { 3, 1758, 1169,  46,  36,   -24,   -18 }, // blimp_star_fx_0007
    { 3, 1698, 1424,  58,  39,   -25,   -18 }, // blimp_star_fx_0008
    { 2, 2016,  800,  28,  28,   -12,   -13 }, // blimp_enemy_bullet_fx_b_0001
    { 4, 1310, 1900,  33,  29,   -15,   -14 }, // blimp_enemy_bullet_fx_b_0002
    { 2, 2008,  632,  36,  33,   -18,   -17 }, // blimp_enemy_bullet_fx_b_0003
    { 4,   86, 2008,  39,  38,   -19,   -20 }, // blimp_enemy_bullet_fx_b_0004
    { 4, 1077, 2006,  39,  40,   -19,   -20 }, // blimp_enemy_bullet_fx_b_0005
    { 3, 1139, 1979,  41,  42,   -20,   -21 }, // blimp_enemy_bullet_fx_b_0006
    { 3, 1758, 1033,  45,  46,   -23,   -24 }, // blimp_enemy_bullet_fx_b_0007
    { 3, 1758, 1081,  44,  46,   -22,   -23 }, // blimp_enemy_bullet_fx_b_0008
    { 2, 2003, 1839,  43,  41,   -21,   -20 }, // blimp_enemy_bullet_fx_b_0009
    { 3, 1046, 1979,  45,  44,   -23,   -22 }, // blimp_enemy_bullet_fx_b_0010
    { 3, 1758, 1129,  46,  38,   -24,   -23 }, // blimp_enemy_bullet_fx_b_0011
    { 3, 1758,  993,  47,  38,   -25,   -23 }, // blimp_enemy_bullet_fx_b_0012
    { 2, 1456, 2002,  47,  40,   -24,   -24 }, // blimp_enemy_bullet_fx_b_0013
    { 3, 1758, 1403,  40,  40,   -16,   -24 }, // blimp_enemy_bullet_fx_b_0014
    { 3, 1758, 1403,  40,  40,   -16,   -24 }, // blimp_enemy_bullet_fx_b_0014
    { 2, 2016,  920,  27,  25,   -15,   -17 }, // blimp_enemy_bullet_fx_c_0001
    { 2, 2016,  738,  30,  29,   -17,   -18 }, // blimp_enemy_bullet_fx_c_0002
    { 4,  649, 2008,  32,  31,   -19,   -20 }, // blimp_enemy_bullet_fx_c_0003
    { 2, 2008,  594,  34,  36,   -17,   -22 }, // blimp_enemy_bullet_fx_c_0004
    { 4, 1118, 2006,  39,  40,   -22,   -23 }, // blimp_enemy_bullet_fx_c_0005
    { 2, 2003, 1703,  40,  45,   -23,   -28 }, // blimp_enemy_bullet_fx_c_0006
    { 2, 2003, 1655,  42,  46,   -24,   -26 }, // blimp_enemy_bullet_fx_c_0007
    { 3, 1544,  534,  50,  48,   -28,   -28 }, // blimp_enemy_bullet_fx_c_0008
    { 3, 1758,  944,  45,  47,   -27,   -27 }, // blimp_enemy_bullet_fx_c_0009
    { 2, 2003, 1606,  40,  47,   -26,   -26 }, // blimp_enemy_bullet_fx_c_0010
    { 1, 2010,  548,  31,  42,   -24,   -22 }, // blimp_enemy_bullet_fx_c_0011
    { 1, 2010,  548,  31,  42,   -24,   -22 }, // blimp_enemy_bullet_fx_c_0011
    { 2, 2016,  830,  28,  28,   -15,   -13 }, // blimp_enemy_bullet_fx_a_0001
    { 4, 1345, 1900,  31,  30,   -16,   -14 }, // blimp_enemy_bullet_fx_a_0002
    { 4,  509, 2008,  34,  33,   -19,   -15 }, // blimp_enemy_bullet_fx_a_0003
    { 2, 2008,  556,  37,  36,   -21,   -18 }, // blimp_enemy_bullet_fx_a_0004
    { 3, 1758, 1278,  42,  38,   -22,   -19 }, // blimp_enemy_bullet_fx_a_0005
    { 2, 2003, 1925,  43,  40,   -23,   -19 }, // blimp_enemy_bullet_fx_a_0006
    { 2, 2003, 1750,  42,  43,   -23,   -23 }, // blimp_enemy_bullet_fx_a_0007
    { 2, 2003, 1557,  41,  47,   -21,   -25 }, // blimp_enemy_bullet_fx_a_0008
    { 2, 2003, 1451,  42,  52,   -22,   -28 }, // blimp_enemy_bullet_fx_a_0009
    { 2, 2003, 1505,  43,  50,   -23,   -25 }, // blimp_enemy_bullet_fx_a_0010
    { 3, 1758,  843,  44,  49,   -24,   -23 }, // blimp_enemy_bullet_fx_a_0011
    { 3, 1758, 1207,  45,  35,   -24,   -21 }, // blimp_enemy_bullet_fx_a_0012
    { 3, 1758, 1207,  45,  35,   -24,   -21 }, // blimp_enemy_bullet_fx_a_0012
    { 4, 1159, 2006,  39,  40,   -20,   -21 }, // b_sagg_star_trail_0001
    { 2, 2003, 1882,  43,  41,   -21,   -21 }, // b_sagg_star_trail_0002
    { 2, 2003, 1795,  43,  42,   -21,   -22 }, // b_sagg_star_trail_0003
    { 3, 1182, 1979,  41,  42,   -22,   -22 }, // b_sagg_star_trail_0004
    { 4,  168, 2008,  39,  37,   -20,   -19 }, // b_sagg_star_trail_0005
    { 4, 1200, 2006,  39,  40,   -20,   -21 }, // b_sagg_star_trail_0006
    { 4,  473, 2008,  34,  34,   -19,   -18 }, // b_sagg_star_trail_0007
    { 4,  365, 2008,  33,  35,   -18,   -19 }, // b_sagg_star_trail_0008
    { 3, 1225, 1979,  31,  32,   -16,   -18 }, // b_sagg_star_trail_0009
    { 2, 2016,  860,  27,  28,   -14,   -15 }, // b_sagg_star_trail_0010
    { 2, 2016,  947,  26,  26,   -13,   -14 }, // b_sagg_star_trail_0011
    { 1, 2024, 1835,  22,  21,   -11,   -11 }, // b_sagg_star_trail_0012
    { 1, 2024, 1835,  22,  21,   -11,   -11 }, // b_sagg_star_trail_0012
    { 4,  545, 2008,  34,  33,   -17,   -17 }, // c_sagg_star_trail_0001
    { 2, 2008,  237,  37,  40,   -19,   -21 }, // c_sagg_star_trail_0002
    { 2, 2008,  237,  37,  40,   -19,   -21 }, // c_sagg_star_trail_0002
    { 4,  829, 2007,  40,  39,   -20,   -20 }, // c_sagg_star_trail_0004
    { 2, 2008,  321,  38,  39,   -19,   -20 }, // c_sagg_star_trail_0005
    { 2, 2008,  279,  37,  40,   -18,   -20 }, // c_sagg_star_trail_0006
    { 1, 2010,  878,  35,  37,   -18,   -20 }, // c_sagg_star_trail_0007
    { 3, 1758, 1318,  39,  41,   -19,   -21 }, // c_sagg_star_trail_0008
    { 1, 2010,  839,  36,  37,   -18,   -18 }, // c_sagg_star_trail_0009
    { 3, 1225, 2013,  31,  31,   -17,   -16 }, // c_sagg_star_trail_0010
    { 2, 2016,  975,  25,  26,   -12,   -14 }, // c_sagg_star_trail_0011
    { 1, 2023, 1809,  23,  24,   -11,   -14 }, // c_sagg_star_trail_0012
    { 1, 2023, 1809,  23,  24,   -11,   -14 }, // c_sagg_star_trail_0012
    { 2, 2008,  402,  38,  38,   -19,   -20 }, // a_sagg_star_trail_0001
    { 4, 1035, 2006,  40,  40,   -21,   -20 }, // a_sagg_star_trail_0002
    { 3, 1603, 1783,  42,  42,   -21,   -21 }, // a_sagg_star_trail_0003
    { 2, 2003, 2005,  42,  40,   -22,   -20 }, // a_sagg_star_trail_0004
    { 4,  209, 2008,  39,  37,   -21,   -19 }, // a_sagg_star_trail_0005
    { 1, 2010,  917,  35,  37,   -17,   -19 }, // a_sagg_star_trail_0006
    { 4,  615, 2008,  32,  33,   -17,   -17 }, // a_sagg_star_trail_0007
    { 2, 2016,  769,  28,  29,   -14,   -15 }, // a_sagg_star_trail_0008
    { 1, 1993, 1809,  28,  27,   -14,   -13 }, // a_sagg_star_trail_0009
    { 2, 2016, 1003,  25,  25,   -13,   -13 }, // a_sagg_star_trail_0010
    { 2, 2016, 1030,  21,  22,   -12,   -12 }, // a_sagg_star_trail_0011
    { 1, 1954, 2026,  22,  20,   -10,   -10 }, // a_sagg_star_trail_0012
    { 1, 1954, 2026,  22,  20,   -10,   -10 }, // a_sagg_star_trail_0012
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,  509,  360, 110,  97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    { 35,  341,  483, 110,  95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    { 35,  995,  660, 108,  96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35,  229,  476, 110, 102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  844,  545, 109, 100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 35,  509,  459, 110,  96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 35, 1542,  677, 109,  92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    { 16, 1555,  683, 112,  90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 35,  885,  748, 108,  94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 35,    2,  903, 106,  91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35,  110,  884, 106,  94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35, 1098,  561, 109,  97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    { 35,  885,  648, 108,  98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    { 32, 1252, 1944, 111,  91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    { 16, 1669,  683, 111,  90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    { 33, 1919,  974, 110,  91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    { 31,    2, 1090, 112,  91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    { 35,    2,  800, 106, 101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    { 35,  114,  675, 107, 102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    { 35,  444,  764, 106, 101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    { 35,  331,  776, 106, 101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 30, 1891, 1939, 125, 102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    { 29, 1666, 1876, 134, 143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    { 23, 1910,    2, 132, 165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    { 22, 1384, 1302, 137, 199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    { 17, 1391, 1460, 142, 215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    { 18, 1868, 1316, 156, 215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    { 18, 1868, 1747, 159, 212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    { 21,  529, 1441, 164, 207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    { 14, 1872, 1495, 163, 224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    { 20, 1884,  658, 162, 207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    { 18, 1868, 1533, 160, 212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    { 34, 1437, 1888, 135, 133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    { 20, 1884, 1281, 151, 140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    { 14, 1872, 1265, 151, 228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    { 14, 1872, 1721, 159, 215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    { 19,  981, 1508, 154, 212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    { 20, 1884,  867, 154, 206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    { 19,  981, 1722, 155, 207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    { 20, 1884, 1075, 151, 204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    { 17, 1391, 1677, 147, 208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    { 21,  529, 1650, 143, 204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    { 22, 1384, 1101, 142, 199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    { 26, 1832,    2, 198, 215,   -98,  -122 }, // cuphead_plane_ex_0012
    { 29,  763, 1243, 345, 218,  -112,  -125 }, // cuphead_plane_ex_0013
    { 33,  709, 1781, 361, 263,  -108,  -141 }, // cuphead_plane_ex_0014
    { 33,  730, 1150, 378, 311,  -110,  -161 }, // cuphead_plane_ex_0015
    { 28,  425, 1706, 415, 338,  -107,  -176 }, // cuphead_plane_ex_0016
    { 31,    2,    2, 395, 295,  -108,  -159 }, // cuphead_plane_ex_0017
    { 33, 1051,  384, 377, 360,   -58,  -186 }, // cuphead_plane_ex_0018
    { 28, 1672, 1673, 374, 357,   -60,  -185 }, // cuphead_plane_ex_0019
    { 33,  346, 1157, 382, 363,   -65,  -188 }, // cuphead_plane_ex_0020
    { 32, 1392,    2, 385, 359,   -66,  -183 }, // cuphead_plane_ex_0021
    { 22,    2, 1863, 174, 164,  -111,  -115 }, // cuphead_plane_parry_0010
    { 21,  529, 1856, 174, 167,  -109,  -116 }, // cuphead_plane_parry_0011
    { 14, 1670, 1265, 178, 158,  -110,  -114 }, // cuphead_plane_parry_0012
    { 11,  377, 1874, 180, 165,  -112,  -116 }, // cuphead_plane_parry_0013
    { 22,  336, 1863, 146, 171,   -72,  -115 }, // cuphead_plane_parry_0014
    { 29,  905, 1879, 144, 149,   -68,  -115 }, // cuphead_plane_parry_0015
    { 29, 1942, 1626, 102, 106,   -77,   -71 }, // cuphead_plane_parry_0016
    { 35,  659,  866, 100,  97,   -77,   -64 }, // cuphead_plane_parry_0017
    { 27,  884, 1124, 101,  89,   -71,   -62 }, // cuphead_plane_parry_0018
    { 15,  547, 1959, 108,  87,   -66,   -65 }, // cuphead_plane_parry_0019
    { 35, 1320,  676, 109,  94,   -69,   -67 }, // cuphead_plane_parry_0020
    { 35,  133,  249, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    { 35,  133,  357, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    { 33,  487, 1926, 115, 105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    { 35,  733,  486, 109, 104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    { 31, 1827,  275, 124, 108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    { 28,  975, 1933, 128, 109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 35,    2,  494, 110, 103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 15,  767, 1959, 105,  84,  -253,  -146 }, // cuphead_plane_intro_0001
    { 34, 1535,  986, 102,  96,  -232,  -149 }, // cuphead_plane_intro_0002
    { 34, 1535, 1181, 102,  92,  -212,  -141 }, // cuphead_plane_intro_0003
    { 32,  577, 1950,  94,  90,  -197,  -125 }, // cuphead_plane_intro_0004
    { 35, 1944,  871,  89,  90,  -179,  -113 }, // cuphead_plane_intro_0005
    { 35,    2, 1090,  88,  97,  -161,  -107 }, // cuphead_plane_intro_0006
    { 31, 1360,  611,  92, 102,  -143,  -100 }, // cuphead_plane_intro_0007
    { 35,  110,  980, 104,  95,  -128,   -86 }, // cuphead_plane_intro_0008
    { 35,  219,  791, 106, 101,  -104,   -82 }, // cuphead_plane_intro_0009
    { 35,    2,  599, 110,  98,   -83,   -84 }, // cuphead_plane_intro_0010
    { 32,    2, 1950, 116,  96,   -67,   -91 }, // cuphead_plane_intro_0011
    { 31, 1813,  668, 124, 105,   -45,  -107 }, // cuphead_plane_intro_0012
    { 28,  842, 1933, 131, 106,   -33,  -122 }, // cuphead_plane_intro_0013
    { 24,  885, 1917, 135, 103,   -14,  -137 }, // cuphead_plane_intro_0014
    { 28, 1518, 1924, 126, 103,     1,  -158 }, // cuphead_plane_intro_0015
    { 21, 1589, 1917, 140, 109,    20,  -178 }, // cuphead_plane_intro_0016
    { 21,  705, 1918, 150, 119,    12,  -212 }, // cuphead_plane_intro_0017
    { 35, 1775,  536, 134, 123,     9,  -227 }, // cuphead_plane_intro_0018
    { 27,  288, 1216, 131, 121,    -8,  -234 }, // cuphead_plane_intro_0019
    { 24,  608, 1917, 137, 125,   -30,  -246 }, // cuphead_plane_intro_0020
    { 23, 1896,  853, 149, 131,   -57,  -254 }, // cuphead_plane_intro_0021
    { 14,  877,  644, 172, 135,   -91,  -258 }, // cuphead_plane_intro_0022
    { 19, 1879, 1884, 167, 143,  -110,  -263 }, // cuphead_plane_intro_0023
    { 24,    2, 1900, 170, 146,  -126,  -265 }, // cuphead_plane_intro_0024
    { 29, 1882,  412, 155, 151,  -147,  -257 }, // cuphead_plane_intro_0025
    { 29, 1882,  565, 142, 146,  -182,  -244 }, // cuphead_plane_intro_0026
    { 29, 1882,  861, 143, 139,  -200,  -214 }, // cuphead_plane_intro_0027
    { 21, 1008, 1918, 147, 128,  -217,  -188 }, // cuphead_plane_intro_0028
    { 35, 1798,  402, 134, 132,  -221,  -176 }, // cuphead_plane_intro_0029
    { 35, 1809,  671, 133, 128,  -224,  -145 }, // cuphead_plane_intro_0030
    { 35,  385,  358, 122, 123,  -207,  -130 }, // cuphead_plane_intro_0031
    { 35, 1934,  402, 112, 106,  -187,  -108 }, // cuphead_plane_intro_0032
    { 31, 1360,  398,  96, 105,  -155,   -96 }, // cuphead_plane_intro_0033
    { 27, 1944, 1116, 100, 110,  -133,   -89 }, // cuphead_plane_intro_0034
    { 29, 1942, 1734,  98, 106,  -117,   -84 }, // cuphead_plane_intro_0035
    { 35,  888,  844, 105, 101,  -108,   -75 }, // cuphead_plane_intro_0036
    { 32,  120, 1950, 115,  95,   -98,   -74 }, // cuphead_plane_intro_0037
    { 26, 1166, 1947, 117,  94,   -86,   -76 }, // cuphead_plane_intro_0038
    { 35,  335,  580, 107,  99,   -75,   -73 }, // cuphead_plane_intro_0039
    { 35,  621,  360, 110,  97,   -73,   -71 }, // cuphead_plane_intro_0040
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 35, 1944,  770, 100,  99,  -230,  -148 }, // mugman_plane_intro_0002
    { 34, 1535, 1084, 102,  95,  -211,  -140 }, // mugman_plane_intro_0003
    { 35, 1759,  801,  93,  91,  -196,  -122 }, // mugman_plane_intro_0004
    { 35, 1854,  801,  88,  91,  -178,  -110 }, // mugman_plane_intro_0005
    { 35,  433,  968,  87, 100,  -160,  -106 }, // mugman_plane_intro_0006
    { 35,  324,  980,  92,  99,  -142,   -93 }, // mugman_plane_intro_0007
    { 35,    2,  996, 104,  92,  -127,   -81 }, // mugman_plane_intro_0008
    { 35,  552,  771, 105, 100,  -103,   -77 }, // mugman_plane_intro_0009
    { 35,  876,  438, 109, 105,   -82,   -87 }, // mugman_plane_intro_0010
    { 32,  786, 1948, 111,  98,   -62,   -89 }, // mugman_plane_intro_0011
    { 32, 1656, 1909, 116, 103,   -37,  -101 }, // mugman_plane_intro_0012
    { 33,    2, 1927, 124, 103,   -26,  -115 }, // mugman_plane_intro_0013
    { 28, 1105, 1933, 128, 101,    -7,  -131 }, // mugman_plane_intro_0014
    { 33,  128, 1927, 123, 106,     4,  -157 }, // mugman_plane_intro_0015
    { 22, 1902, 1932, 139, 109,    21,  -174 }, // mugman_plane_intro_0016
    { 21,  857, 1918, 149, 120,    13,  -209 }, // mugman_plane_intro_0017
    { 35,  483,  233, 133, 123,    10,  -224 }, // mugman_plane_intro_0018
    { 28, 1258, 1924, 128, 122,    -7,  -231 }, // mugman_plane_intro_0019
    { 24,  747, 1917, 136, 124,   -29,  -243 }, // mugman_plane_intro_0020
    { 22, 1883,  408, 149, 134,   -57,  -253 }, // mugman_plane_intro_0021
    { 14,  702,  644, 173, 136,   -90,  -255 }, // mugman_plane_intro_0022
    { 25, 1415, 1901, 166, 144,  -109,  -260 }, // mugman_plane_intro_0023
    { 24,  298, 1899, 168, 147,  -125,  -262 }, // mugman_plane_intro_0024
    { 26,  452, 1354, 154, 154,  -146,  -256 }, // mugman_plane_intro_0025
    { 29, 1882,  713, 141, 146,  -181,  -241 }, // mugman_plane_intro_0026
    { 30, 1901,    2, 141, 140,  -199,  -211 }, // mugman_plane_intro_0027
    { 23, 1151,  856, 146, 131,  -216,  -187 }, // mugman_plane_intro_0028
    { 35, 1141,  426, 134, 133,  -221,  -173 }, // mugman_plane_intro_0029
    { 35,  251,  236, 132, 129,  -223,  -142 }, // mugman_plane_intro_0030
    { 30, 1378, 1861, 121, 124,  -206,  -127 }, // mugman_plane_intro_0031
    { 35,  249,  367, 111, 107,  -186,  -105 }, // mugman_plane_intro_0032
    { 31, 1360,  505,  96, 104,  -154,   -91 }, // mugman_plane_intro_0033
    { 19, 1947, 1189,  99, 111,  -132,   -86 }, // mugman_plane_intro_0034
    { 27, 1944, 1450,  97, 107,  -116,   -81 }, // mugman_plane_intro_0035
    { 35,  218,  894, 104,  96,  -107,   -66 }, // mugman_plane_intro_0036
    { 10, 1927, 1933, 118, 106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    { 29, 1932, 1876, 114, 107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    { 33,  253, 1927, 115, 113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    { 33,  370, 1926, 115, 108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    { 32, 1656, 1804, 117, 103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    { 22, 1269, 1636, 113,  92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    { 35,  621,  459, 110,  96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    { 31,  116, 1090, 111,  94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    { 31,  229, 1090, 111,  94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    { 35,  444,  667, 107,  95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 15, 1925,  317, 109, 153,   -68,  -113 }, // plane_ch_charm_attack_0001
    { 12, 1214, 1854, 130, 161,   -59,  -113 }, // plane_ch_charm_attack_0002
    { 23, 1896,  691, 141, 160,   -48,  -111 }, // plane_ch_charm_attack_0003
    { 25, 1874,  809, 154, 169,   -54,  -106 }, // plane_ch_charm_attack_0004
    { 12, 1052, 1854, 160, 189,   -63,  -101 }, // plane_ch_charm_attack_0005
    { 29, 1882,  251, 161, 159,   -68,   -71 }, // plane_ch_charm_attack_0006
    { 19, 1707, 1884, 170, 157,   -95,   -68 }, // plane_ch_charm_attack_0007
    { 25, 1874,  980, 168, 151,   -97,   -78 }, // plane_ch_charm_attack_0008
    { 22, 1902, 1587, 135, 171,   -94,  -109 }, // plane_ch_charm_attack_0009
    { 23, 1910,  169, 136, 162,   -93,  -102 }, // plane_ch_charm_attack_0010
    { 17, 1391, 1887, 153, 156,   -93,   -98 }, // plane_ch_charm_attack_0011
    { 30,  913, 1461, 130, 141,   -68,   -98 }, // plane_ch_charm_attack_0012
    { 25, 1583, 1901, 143, 140,   -91,   -92 }, // plane_ch_charm_attack_0013
    { 29, 1536, 1876, 128, 146,   -73,   -91 }, // plane_ch_charm_attack_0014
    { 28, 1388, 1924, 128, 114,   -69,   -81 }, // plane_ch_charm_attack_0015
    { 33, 1334, 1941, 104, 103,   -78,   -69 }, // plane_ch_charm_attack_0016
    { 35, 1944,  671, 101,  97,   -78,   -65 }, // plane_ch_charm_attack_0017
    { 16, 1888,  683, 103,  88,   -74,   -62 }, // plane_ch_charm_attack_0018
    { 15,  657, 1959, 108,  86,   -67,   -65 }, // plane_ch_charm_attack_0019
    { 32,  464, 1950, 111,  93,   -70,   -67 }, // plane_ch_charm_attack_0020
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,  509,  360, 110,  97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    { 35,  341,  483, 110,  95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    { 35,  995,  660, 108,  96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35,  229,  476, 110, 102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  844,  545, 109, 100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 35,  509,  459, 110,  96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 35, 1542,  677, 109,  92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    { 16, 1555,  683, 112,  90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 35,  885,  748, 108,  94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 35,    2,  903, 106,  91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35,  110,  884, 106,  94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35, 1098,  561, 109,  97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    { 35,  885,  648, 108,  98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    { 32, 1252, 1944, 111,  91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    { 16, 1669,  683, 111,  90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    { 33, 1919,  974, 110,  91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    { 31,    2, 1090, 112,  91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    { 35,    2,  800, 106, 101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    { 35,  114,  675, 107, 102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    { 35,  444,  764, 106, 101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    { 35,  331,  776, 106, 101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 30, 1891, 1939, 125, 102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    { 29, 1666, 1876, 134, 143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    { 23, 1910,    2, 132, 165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    { 22, 1384, 1302, 137, 199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    { 17, 1391, 1460, 142, 215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    { 18, 1868, 1316, 156, 215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    { 18, 1868, 1747, 159, 212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    { 21,  529, 1441, 164, 207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    { 14, 1872, 1495, 163, 224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    { 20, 1884,  658, 162, 207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    { 18, 1868, 1533, 160, 212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    { 34, 1437, 1888, 135, 133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    { 20, 1884, 1281, 151, 140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    { 14, 1872, 1265, 151, 228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    { 14, 1872, 1721, 159, 215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    { 19,  981, 1508, 154, 212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    { 20, 1884,  867, 154, 206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    { 19,  981, 1722, 155, 207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    { 20, 1884, 1075, 151, 204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    { 17, 1391, 1677, 147, 208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    { 21,  529, 1650, 143, 204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    { 22, 1384, 1101, 142, 199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    { 26, 1832,    2, 198, 215,   -98,  -122 }, // cuphead_plane_ex_0012
    { 29,  763, 1243, 345, 218,  -112,  -125 }, // cuphead_plane_ex_0013
    { 33,  709, 1781, 361, 263,  -108,  -141 }, // cuphead_plane_ex_0014
    { 33,  730, 1150, 378, 311,  -110,  -161 }, // cuphead_plane_ex_0015
    { 28,  425, 1706, 415, 338,  -107,  -176 }, // cuphead_plane_ex_0016
    { 31,    2,    2, 395, 295,  -108,  -159 }, // cuphead_plane_ex_0017
    { 33, 1051,  384, 377, 360,   -58,  -186 }, // cuphead_plane_ex_0018
    { 28, 1672, 1673, 374, 357,   -60,  -185 }, // cuphead_plane_ex_0019
    { 33,  346, 1157, 382, 363,   -65,  -188 }, // cuphead_plane_ex_0020
    { 32, 1392,    2, 385, 359,   -66,  -183 }, // cuphead_plane_ex_0021
    { 22,    2, 1863, 174, 164,  -111,  -115 }, // cuphead_plane_parry_0010
    { 21,  529, 1856, 174, 167,  -109,  -116 }, // cuphead_plane_parry_0011
    { 14, 1670, 1265, 178, 158,  -110,  -114 }, // cuphead_plane_parry_0012
    { 11,  377, 1874, 180, 165,  -112,  -116 }, // cuphead_plane_parry_0013
    { 22,  336, 1863, 146, 171,   -72,  -115 }, // cuphead_plane_parry_0014
    { 29,  905, 1879, 144, 149,   -68,  -115 }, // cuphead_plane_parry_0015
    { 29, 1942, 1626, 102, 106,   -77,   -71 }, // cuphead_plane_parry_0016
    { 35,  659,  866, 100,  97,   -77,   -64 }, // cuphead_plane_parry_0017
    { 27,  884, 1124, 101,  89,   -71,   -62 }, // cuphead_plane_parry_0018
    { 15,  547, 1959, 108,  87,   -66,   -65 }, // cuphead_plane_parry_0019
    { 35, 1320,  676, 109,  94,   -69,   -67 }, // cuphead_plane_parry_0020
    { 35,  133,  249, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    { 35,  133,  357, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    { 33,  487, 1926, 115, 105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    { 35,  733,  486, 109, 104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    { 31, 1827,  275, 124, 108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    { 28,  975, 1933, 128, 109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 35,    2,  494, 110, 103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 15,  767, 1959, 105,  84,  -253,  -146 }, // cuphead_plane_intro_0001
    { 34, 1535,  986, 102,  96,  -232,  -149 }, // cuphead_plane_intro_0002
    { 34, 1535, 1181, 102,  92,  -212,  -141 }, // cuphead_plane_intro_0003
    { 32,  577, 1950,  94,  90,  -197,  -125 }, // cuphead_plane_intro_0004
    { 35, 1944,  871,  89,  90,  -179,  -113 }, // cuphead_plane_intro_0005
    { 35,    2, 1090,  88,  97,  -161,  -107 }, // cuphead_plane_intro_0006
    { 31, 1360,  611,  92, 102,  -143,  -100 }, // cuphead_plane_intro_0007
    { 35,  110,  980, 104,  95,  -128,   -86 }, // cuphead_plane_intro_0008
    { 35,  219,  791, 106, 101,  -104,   -82 }, // cuphead_plane_intro_0009
    { 35,    2,  599, 110,  98,   -83,   -84 }, // cuphead_plane_intro_0010
    { 32,    2, 1950, 116,  96,   -67,   -91 }, // cuphead_plane_intro_0011
    { 31, 1813,  668, 124, 105,   -45,  -107 }, // cuphead_plane_intro_0012
    { 28,  842, 1933, 131, 106,   -33,  -122 }, // cuphead_plane_intro_0013
    { 24,  885, 1917, 135, 103,   -14,  -137 }, // cuphead_plane_intro_0014
    { 28, 1518, 1924, 126, 103,     1,  -158 }, // cuphead_plane_intro_0015
    { 21, 1589, 1917, 140, 109,    20,  -178 }, // cuphead_plane_intro_0016
    { 21,  705, 1918, 150, 119,    12,  -212 }, // cuphead_plane_intro_0017
    { 35, 1775,  536, 134, 123,     9,  -227 }, // cuphead_plane_intro_0018
    { 27,  288, 1216, 131, 121,    -8,  -234 }, // cuphead_plane_intro_0019
    { 24,  608, 1917, 137, 125,   -30,  -246 }, // cuphead_plane_intro_0020
    { 23, 1896,  853, 149, 131,   -57,  -254 }, // cuphead_plane_intro_0021
    { 14,  877,  644, 172, 135,   -91,  -258 }, // cuphead_plane_intro_0022
    { 19, 1879, 1884, 167, 143,  -110,  -263 }, // cuphead_plane_intro_0023
    { 24,    2, 1900, 170, 146,  -126,  -265 }, // cuphead_plane_intro_0024
    { 29, 1882,  412, 155, 151,  -147,  -257 }, // cuphead_plane_intro_0025
    { 29, 1882,  565, 142, 146,  -182,  -244 }, // cuphead_plane_intro_0026
    { 29, 1882,  861, 143, 139,  -200,  -214 }, // cuphead_plane_intro_0027
    { 21, 1008, 1918, 147, 128,  -217,  -188 }, // cuphead_plane_intro_0028
    { 35, 1798,  402, 134, 132,  -221,  -176 }, // cuphead_plane_intro_0029
    { 35, 1809,  671, 133, 128,  -224,  -145 }, // cuphead_plane_intro_0030
    { 35,  385,  358, 122, 123,  -207,  -130 }, // cuphead_plane_intro_0031
    { 35, 1934,  402, 112, 106,  -187,  -108 }, // cuphead_plane_intro_0032
    { 31, 1360,  398,  96, 105,  -155,   -96 }, // cuphead_plane_intro_0033
    { 27, 1944, 1116, 100, 110,  -133,   -89 }, // cuphead_plane_intro_0034
    { 29, 1942, 1734,  98, 106,  -117,   -84 }, // cuphead_plane_intro_0035
    { 35,  888,  844, 105, 101,  -108,   -75 }, // cuphead_plane_intro_0036
    { 32,  120, 1950, 115,  95,   -98,   -74 }, // cuphead_plane_intro_0037
    { 26, 1166, 1947, 117,  94,   -86,   -76 }, // cuphead_plane_intro_0038
    { 35,  335,  580, 107,  99,   -75,   -73 }, // cuphead_plane_intro_0039
    { 35,  621,  360, 110,  97,   -73,   -71 }, // cuphead_plane_intro_0040
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 35, 1944,  770, 100,  99,  -230,  -148 }, // mugman_plane_intro_0002
    { 34, 1535, 1084, 102,  95,  -211,  -140 }, // mugman_plane_intro_0003
    { 35, 1759,  801,  93,  91,  -196,  -122 }, // mugman_plane_intro_0004
    { 35, 1854,  801,  88,  91,  -178,  -110 }, // mugman_plane_intro_0005
    { 35,  433,  968,  87, 100,  -160,  -106 }, // mugman_plane_intro_0006
    { 35,  324,  980,  92,  99,  -142,   -93 }, // mugman_plane_intro_0007
    { 35,    2,  996, 104,  92,  -127,   -81 }, // mugman_plane_intro_0008
    { 35,  552,  771, 105, 100,  -103,   -77 }, // mugman_plane_intro_0009
    { 35,  876,  438, 109, 105,   -82,   -87 }, // mugman_plane_intro_0010
    { 32,  786, 1948, 111,  98,   -62,   -89 }, // mugman_plane_intro_0011
    { 32, 1656, 1909, 116, 103,   -37,  -101 }, // mugman_plane_intro_0012
    { 33,    2, 1927, 124, 103,   -26,  -115 }, // mugman_plane_intro_0013
    { 28, 1105, 1933, 128, 101,    -7,  -131 }, // mugman_plane_intro_0014
    { 33,  128, 1927, 123, 106,     4,  -157 }, // mugman_plane_intro_0015
    { 22, 1902, 1932, 139, 109,    21,  -174 }, // mugman_plane_intro_0016
    { 21,  857, 1918, 149, 120,    13,  -209 }, // mugman_plane_intro_0017
    { 35,  483,  233, 133, 123,    10,  -224 }, // mugman_plane_intro_0018
    { 28, 1258, 1924, 128, 122,    -7,  -231 }, // mugman_plane_intro_0019
    { 24,  747, 1917, 136, 124,   -29,  -243 }, // mugman_plane_intro_0020
    { 22, 1883,  408, 149, 134,   -57,  -253 }, // mugman_plane_intro_0021
    { 14,  702,  644, 173, 136,   -90,  -255 }, // mugman_plane_intro_0022
    { 25, 1415, 1901, 166, 144,  -109,  -260 }, // mugman_plane_intro_0023
    { 24,  298, 1899, 168, 147,  -125,  -262 }, // mugman_plane_intro_0024
    { 26,  452, 1354, 154, 154,  -146,  -256 }, // mugman_plane_intro_0025
    { 29, 1882,  713, 141, 146,  -181,  -241 }, // mugman_plane_intro_0026
    { 30, 1901,    2, 141, 140,  -199,  -211 }, // mugman_plane_intro_0027
    { 23, 1151,  856, 146, 131,  -216,  -187 }, // mugman_plane_intro_0028
    { 35, 1141,  426, 134, 133,  -221,  -173 }, // mugman_plane_intro_0029
    { 35,  251,  236, 132, 129,  -223,  -142 }, // mugman_plane_intro_0030
    { 30, 1378, 1861, 121, 124,  -206,  -127 }, // mugman_plane_intro_0031
    { 35,  249,  367, 111, 107,  -186,  -105 }, // mugman_plane_intro_0032
    { 31, 1360,  505,  96, 104,  -154,   -91 }, // mugman_plane_intro_0033
    { 19, 1947, 1189,  99, 111,  -132,   -86 }, // mugman_plane_intro_0034
    { 27, 1944, 1450,  97, 107,  -116,   -81 }, // mugman_plane_intro_0035
    { 35,  218,  894, 104,  96,  -107,   -66 }, // mugman_plane_intro_0036
    { 10, 1927, 1933, 118, 106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    { 29, 1932, 1876, 114, 107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    { 33,  253, 1927, 115, 113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    { 33,  370, 1926, 115, 108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    { 32, 1656, 1804, 117, 103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    { 22, 1269, 1636, 113,  92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    { 35,  621,  459, 110,  96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    { 31,  116, 1090, 111,  94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    { 31,  229, 1090, 111,  94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    { 35,  444,  667, 107,  95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 15, 1925,  317, 109, 153,   -68,  -113 }, // plane_ch_charm_attack_0001
    { 12, 1214, 1854, 130, 161,   -59,  -113 }, // plane_ch_charm_attack_0002
    { 23, 1896,  691, 141, 160,   -48,  -111 }, // plane_ch_charm_attack_0003
    { 25, 1874,  809, 154, 169,   -54,  -106 }, // plane_ch_charm_attack_0004
    { 12, 1052, 1854, 160, 189,   -63,  -101 }, // plane_ch_charm_attack_0005
    { 29, 1882,  251, 161, 159,   -68,   -71 }, // plane_ch_charm_attack_0006
    { 19, 1707, 1884, 170, 157,   -95,   -68 }, // plane_ch_charm_attack_0007
    { 25, 1874,  980, 168, 151,   -97,   -78 }, // plane_ch_charm_attack_0008
    { 22, 1902, 1587, 135, 171,   -94,  -109 }, // plane_ch_charm_attack_0009
    { 23, 1910,  169, 136, 162,   -93,  -102 }, // plane_ch_charm_attack_0010
    { 17, 1391, 1887, 153, 156,   -93,   -98 }, // plane_ch_charm_attack_0011
    { 30,  913, 1461, 130, 141,   -68,   -98 }, // plane_ch_charm_attack_0012
    { 25, 1583, 1901, 143, 140,   -91,   -92 }, // plane_ch_charm_attack_0013
    { 29, 1536, 1876, 128, 146,   -73,   -91 }, // plane_ch_charm_attack_0014
    { 28, 1388, 1924, 128, 114,   -69,   -81 }, // plane_ch_charm_attack_0015
    { 33, 1334, 1941, 104, 103,   -78,   -69 }, // plane_ch_charm_attack_0016
    { 35, 1944,  671, 101,  97,   -78,   -65 }, // plane_ch_charm_attack_0017
    { 16, 1888,  683, 103,  88,   -74,   -62 }, // plane_ch_charm_attack_0018
    { 15,  657, 1959, 108,  86,   -67,   -65 }, // plane_ch_charm_attack_0019
    { 32,  464, 1950, 111,  93,   -70,   -67 }, // plane_ch_charm_attack_0020
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,  509,  360, 110,  97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    { 35,  341,  483, 110,  95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    { 35,  995,  660, 108,  96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35,  229,  476, 110, 102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  844,  545, 109, 100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 35,  509,  459, 110,  96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 35, 1542,  677, 109,  92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    { 16, 1555,  683, 112,  90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 35,  885,  748, 108,  94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 35,    2,  903, 106,  91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35,  110,  884, 106,  94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35, 1098,  561, 109,  97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    { 35,  885,  648, 108,  98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    { 32, 1252, 1944, 111,  91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    { 16, 1669,  683, 111,  90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    { 33, 1919,  974, 110,  91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    { 31,    2, 1090, 112,  91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    { 35,    2,  800, 106, 101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    { 35,  114,  675, 107, 102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    { 35,  444,  764, 106, 101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    { 35,  331,  776, 106, 101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    { 32,  351, 1950, 111,  95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    { 32,  899, 1948, 111,  96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    { 32, 1138, 1944, 112,  99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    { 35,  114,  573, 110, 100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    { 35, 1209,  635, 109,  94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    { 35,  335,  681, 107,  93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    { 35, 1431,  677, 109,  93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    { 33, 1807,  974, 110,  92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 2, 1224, 1925, 282,  75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    { 1, 1788, 1702, 237, 105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    { 9, 1809, 1357, 144, 233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    { 3, 1914, 1710, 124, 282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    { 30, 1891, 1939, 125, 102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    { 29, 1666, 1876, 134, 143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    { 23, 1910,    2, 132, 165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    { 22, 1384, 1302, 137, 199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    { 17, 1391, 1460, 142, 215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    { 18, 1868, 1316, 156, 215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    { 18, 1868, 1747, 159, 212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    { 21,  529, 1441, 164, 207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    { 14, 1872, 1495, 163, 224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    { 20, 1884,  658, 162, 207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    { 18, 1868, 1533, 160, 212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    { 34, 1437, 1888, 135, 133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    { 20, 1884, 1281, 151, 140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    { 14, 1872, 1265, 151, 228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    { 14, 1872, 1721, 159, 215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    { 19,  981, 1508, 154, 212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    { 20, 1884,  867, 154, 206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    { 19,  981, 1722, 155, 207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    { 20, 1884, 1075, 151, 204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    { 17, 1391, 1677, 147, 208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    { 21,  529, 1650, 143, 204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    { 22, 1384, 1101, 142, 199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    { 26, 1832,    2, 198, 215,   -98,  -122 }, // cuphead_plane_ex_0012
    { 29,  763, 1243, 345, 218,  -112,  -125 }, // cuphead_plane_ex_0013
    { 33,  709, 1781, 361, 263,  -108,  -141 }, // cuphead_plane_ex_0014
    { 33,  730, 1150, 378, 311,  -110,  -161 }, // cuphead_plane_ex_0015
    { 28,  425, 1706, 415, 338,  -107,  -176 }, // cuphead_plane_ex_0016
    { 31,    2,    2, 395, 295,  -108,  -159 }, // cuphead_plane_ex_0017
    { 33, 1051,  384, 377, 360,   -58,  -186 }, // cuphead_plane_ex_0018
    { 28, 1672, 1673, 374, 357,   -60,  -185 }, // cuphead_plane_ex_0019
    { 33,  346, 1157, 382, 363,   -65,  -188 }, // cuphead_plane_ex_0020
    { 32, 1392,    2, 385, 359,   -66,  -183 }, // cuphead_plane_ex_0021
    { 22,    2, 1863, 174, 164,  -111,  -115 }, // cuphead_plane_parry_0010
    { 21,  529, 1856, 174, 167,  -109,  -116 }, // cuphead_plane_parry_0011
    { 14, 1670, 1265, 178, 158,  -110,  -114 }, // cuphead_plane_parry_0012
    { 11,  377, 1874, 180, 165,  -112,  -116 }, // cuphead_plane_parry_0013
    { 22,  336, 1863, 146, 171,   -72,  -115 }, // cuphead_plane_parry_0014
    { 29,  905, 1879, 144, 149,   -68,  -115 }, // cuphead_plane_parry_0015
    { 29, 1942, 1626, 102, 106,   -77,   -71 }, // cuphead_plane_parry_0016
    { 35,  659,  866, 100,  97,   -77,   -64 }, // cuphead_plane_parry_0017
    { 27,  884, 1124, 101,  89,   -71,   -62 }, // cuphead_plane_parry_0018
    { 15,  547, 1959, 108,  87,   -66,   -65 }, // cuphead_plane_parry_0019
    { 35, 1320,  676, 109,  94,   -69,   -67 }, // cuphead_plane_parry_0020
    { 35,  133,  249, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    { 35,  133,  357, 114, 106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    { 33,  487, 1926, 115, 105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    { 35,  733,  486, 109, 104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    { 31, 1827,  275, 124, 108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    { 28,  975, 1933, 128, 109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 35,    2,  494, 110, 103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 33, 1943,  245, 103, 103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    { 15,  767, 1959, 105,  84,  -253,  -146 }, // cuphead_plane_intro_0001
    { 34, 1535,  986, 102,  96,  -232,  -149 }, // cuphead_plane_intro_0002
    { 34, 1535, 1181, 102,  92,  -212,  -141 }, // cuphead_plane_intro_0003
    { 32,  577, 1950,  94,  90,  -197,  -125 }, // cuphead_plane_intro_0004
    { 35, 1944,  871,  89,  90,  -179,  -113 }, // cuphead_plane_intro_0005
    { 35,    2, 1090,  88,  97,  -161,  -107 }, // cuphead_plane_intro_0006
    { 31, 1360,  611,  92, 102,  -143,  -100 }, // cuphead_plane_intro_0007
    { 35,  110,  980, 104,  95,  -128,   -86 }, // cuphead_plane_intro_0008
    { 35,  219,  791, 106, 101,  -104,   -82 }, // cuphead_plane_intro_0009
    { 35,    2,  599, 110,  98,   -83,   -84 }, // cuphead_plane_intro_0010
    { 32,    2, 1950, 116,  96,   -67,   -91 }, // cuphead_plane_intro_0011
    { 31, 1813,  668, 124, 105,   -45,  -107 }, // cuphead_plane_intro_0012
    { 28,  842, 1933, 131, 106,   -33,  -122 }, // cuphead_plane_intro_0013
    { 24,  885, 1917, 135, 103,   -14,  -137 }, // cuphead_plane_intro_0014
    { 28, 1518, 1924, 126, 103,     1,  -158 }, // cuphead_plane_intro_0015
    { 21, 1589, 1917, 140, 109,    20,  -178 }, // cuphead_plane_intro_0016
    { 21,  705, 1918, 150, 119,    12,  -212 }, // cuphead_plane_intro_0017
    { 35, 1775,  536, 134, 123,     9,  -227 }, // cuphead_plane_intro_0018
    { 27,  288, 1216, 131, 121,    -8,  -234 }, // cuphead_plane_intro_0019
    { 24,  608, 1917, 137, 125,   -30,  -246 }, // cuphead_plane_intro_0020
    { 23, 1896,  853, 149, 131,   -57,  -254 }, // cuphead_plane_intro_0021
    { 14,  877,  644, 172, 135,   -91,  -258 }, // cuphead_plane_intro_0022
    { 19, 1879, 1884, 167, 143,  -110,  -263 }, // cuphead_plane_intro_0023
    { 24,    2, 1900, 170, 146,  -126,  -265 }, // cuphead_plane_intro_0024
    { 29, 1882,  412, 155, 151,  -147,  -257 }, // cuphead_plane_intro_0025
    { 29, 1882,  565, 142, 146,  -182,  -244 }, // cuphead_plane_intro_0026
    { 29, 1882,  861, 143, 139,  -200,  -214 }, // cuphead_plane_intro_0027
    { 21, 1008, 1918, 147, 128,  -217,  -188 }, // cuphead_plane_intro_0028
    { 35, 1798,  402, 134, 132,  -221,  -176 }, // cuphead_plane_intro_0029
    { 35, 1809,  671, 133, 128,  -224,  -145 }, // cuphead_plane_intro_0030
    { 35,  385,  358, 122, 123,  -207,  -130 }, // cuphead_plane_intro_0031
    { 35, 1934,  402, 112, 106,  -187,  -108 }, // cuphead_plane_intro_0032
    { 31, 1360,  398,  96, 105,  -155,   -96 }, // cuphead_plane_intro_0033
    { 27, 1944, 1116, 100, 110,  -133,   -89 }, // cuphead_plane_intro_0034
    { 29, 1942, 1734,  98, 106,  -117,   -84 }, // cuphead_plane_intro_0035
    { 35,  888,  844, 105, 101,  -108,   -75 }, // cuphead_plane_intro_0036
    { 32,  120, 1950, 115,  95,   -98,   -74 }, // cuphead_plane_intro_0037
    { 26, 1166, 1947, 117,  94,   -86,   -76 }, // cuphead_plane_intro_0038
    { 35,  335,  580, 107,  99,   -75,   -73 }, // cuphead_plane_intro_0039
    { 35,  621,  360, 110,  97,   -73,   -71 }, // cuphead_plane_intro_0040
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 32,  237, 1950, 112,  95,   -69,   -69 }, // cuphead_plane_intro_0041
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 16, 1782,  683, 104,  85,  -252,  -143 }, // mugman_plane_intro_0001
    { 35, 1944,  770, 100,  99,  -230,  -148 }, // mugman_plane_intro_0002
    { 34, 1535, 1084, 102,  95,  -211,  -140 }, // mugman_plane_intro_0003
    { 35, 1759,  801,  93,  91,  -196,  -122 }, // mugman_plane_intro_0004
    { 35, 1854,  801,  88,  91,  -178,  -110 }, // mugman_plane_intro_0005
    { 35,  433,  968,  87, 100,  -160,  -106 }, // mugman_plane_intro_0006
    { 35,  324,  980,  92,  99,  -142,   -93 }, // mugman_plane_intro_0007
    { 35,    2,  996, 104,  92,  -127,   -81 }, // mugman_plane_intro_0008
    { 35,  552,  771, 105, 100,  -103,   -77 }, // mugman_plane_intro_0009
    { 35,  876,  438, 109, 105,   -82,   -87 }, // mugman_plane_intro_0010
    { 32,  786, 1948, 111,  98,   -62,   -89 }, // mugman_plane_intro_0011
    { 32, 1656, 1909, 116, 103,   -37,  -101 }, // mugman_plane_intro_0012
    { 33,    2, 1927, 124, 103,   -26,  -115 }, // mugman_plane_intro_0013
    { 28, 1105, 1933, 128, 101,    -7,  -131 }, // mugman_plane_intro_0014
    { 33,  128, 1927, 123, 106,     4,  -157 }, // mugman_plane_intro_0015
    { 22, 1902, 1932, 139, 109,    21,  -174 }, // mugman_plane_intro_0016
    { 21,  857, 1918, 149, 120,    13,  -209 }, // mugman_plane_intro_0017
    { 35,  483,  233, 133, 123,    10,  -224 }, // mugman_plane_intro_0018
    { 28, 1258, 1924, 128, 122,    -7,  -231 }, // mugman_plane_intro_0019
    { 24,  747, 1917, 136, 124,   -29,  -243 }, // mugman_plane_intro_0020
    { 22, 1883,  408, 149, 134,   -57,  -253 }, // mugman_plane_intro_0021
    { 14,  702,  644, 173, 136,   -90,  -255 }, // mugman_plane_intro_0022
    { 25, 1415, 1901, 166, 144,  -109,  -260 }, // mugman_plane_intro_0023
    { 24,  298, 1899, 168, 147,  -125,  -262 }, // mugman_plane_intro_0024
    { 26,  452, 1354, 154, 154,  -146,  -256 }, // mugman_plane_intro_0025
    { 29, 1882,  713, 141, 146,  -181,  -241 }, // mugman_plane_intro_0026
    { 30, 1901,    2, 141, 140,  -199,  -211 }, // mugman_plane_intro_0027
    { 23, 1151,  856, 146, 131,  -216,  -187 }, // mugman_plane_intro_0028
    { 35, 1141,  426, 134, 133,  -221,  -173 }, // mugman_plane_intro_0029
    { 35,  251,  236, 132, 129,  -223,  -142 }, // mugman_plane_intro_0030
    { 30, 1378, 1861, 121, 124,  -206,  -127 }, // mugman_plane_intro_0031
    { 35,  249,  367, 111, 107,  -186,  -105 }, // mugman_plane_intro_0032
    { 31, 1360,  505,  96, 104,  -154,   -91 }, // mugman_plane_intro_0033
    { 19, 1947, 1189,  99, 111,  -132,   -86 }, // mugman_plane_intro_0034
    { 27, 1944, 1450,  97, 107,  -116,   -81 }, // mugman_plane_intro_0035
    { 35,  218,  894, 104,  96,  -107,   -66 }, // mugman_plane_intro_0036
    { 10, 1927, 1933, 118, 106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    { 29, 1932, 1876, 114, 107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    { 33,  253, 1927, 115, 113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    { 33,  370, 1926, 115, 108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    { 32, 1656, 1804, 117, 103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    { 22, 1269, 1636, 113,  92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    { 35,  621,  459, 110,  96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    { 31,  116, 1090, 111,  94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    { 31,  229, 1090, 111,  94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    { 35,  444,  667, 107,  95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    { 29,  760, 1879, 143, 151,  -101,  -110 }, // cuphead_plane_parry_0001
    { 13, 1901, 1870, 144, 171,   -96,  -122 }, // cuphead_plane_parry_0002
    { 23, 1896,  519, 150, 170,   -68,  -120 }, // cuphead_plane_parry_0003
    { 25, 1874, 1133, 159, 164,   -62,  -119 }, // cuphead_plane_parry_0004
    { 22,  178, 1863, 156, 173,   -62,  -115 }, // cuphead_plane_parry_0005
    { 22, 1883,    2, 160, 202,   -67,  -114 }, // cuphead_plane_parry_0006
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 11,  193, 1874, 182, 148,  -110,   -63 }, // cuphead_plane_parry_0008
    { 11, 1578, 1860, 179, 174,  -111,  -111 }, // cuphead_plane_parry_0009
    { 15, 1925,  317, 109, 153,   -68,  -113 }, // plane_ch_charm_attack_0001
    { 12, 1214, 1854, 130, 161,   -59,  -113 }, // plane_ch_charm_attack_0002
    { 23, 1896,  691, 141, 160,   -48,  -111 }, // plane_ch_charm_attack_0003
    { 25, 1874,  809, 154, 169,   -54,  -106 }, // plane_ch_charm_attack_0004
    { 12, 1052, 1854, 160, 189,   -63,  -101 }, // plane_ch_charm_attack_0005
    { 29, 1882,  251, 161, 159,   -68,   -71 }, // plane_ch_charm_attack_0006
    { 19, 1707, 1884, 170, 157,   -95,   -68 }, // plane_ch_charm_attack_0007
    { 25, 1874,  980, 168, 151,   -97,   -78 }, // plane_ch_charm_attack_0008
    { 22, 1902, 1587, 135, 171,   -94,  -109 }, // plane_ch_charm_attack_0009
    { 23, 1910,  169, 136, 162,   -93,  -102 }, // plane_ch_charm_attack_0010
    { 17, 1391, 1887, 153, 156,   -93,   -98 }, // plane_ch_charm_attack_0011
    { 30,  913, 1461, 130, 141,   -68,   -98 }, // plane_ch_charm_attack_0012
    { 25, 1583, 1901, 143, 140,   -91,   -92 }, // plane_ch_charm_attack_0013
    { 29, 1536, 1876, 128, 146,   -73,   -91 }, // plane_ch_charm_attack_0014
    { 28, 1388, 1924, 128, 114,   -69,   -81 }, // plane_ch_charm_attack_0015
    { 33, 1334, 1941, 104, 103,   -78,   -69 }, // plane_ch_charm_attack_0016
    { 35, 1944,  671, 101,  97,   -78,   -65 }, // plane_ch_charm_attack_0017
    { 16, 1888,  683, 103,  88,   -74,   -62 }, // plane_ch_charm_attack_0018
    { 15,  657, 1959, 108,  86,   -67,   -65 }, // plane_ch_charm_attack_0019
    { 32,  464, 1950, 111,  93,   -70,   -67 }, // plane_ch_charm_attack_0020
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 35,    2,  699, 107,  99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    { 20, 1922, 1719, 100, 145,   -45,   -83 }, // cuphead_plane_ghost_0001
    { 21, 1924, 1509,  96, 144,   -43,   -83 }, // cuphead_plane_ghost_0002
    { 21, 1924, 1801,  94, 144,   -40,   -84 }, // cuphead_plane_ghost_0003
    { 19, 1947,  745,  92, 146,   -40,   -85 }, // cuphead_plane_ghost_0004
    { 23, 1924, 1568,  92, 143,   -41,   -84 }, // cuphead_plane_ghost_0005
    { 23, 1924, 1858,  92, 142,   -43,   -83 }, // cuphead_plane_ghost_0006
    { 24, 1945, 1450,  96, 140,   -46,   -81 }, // cuphead_plane_ghost_0007
    { 16, 1931, 1905,  96, 141,   -43,   -82 }, // cuphead_plane_ghost_0008
    { 21, 1924, 1363,  99, 144,   -42,   -83 }, // cuphead_plane_ghost_0009
    { 21, 1924, 1655,  96, 144,   -39,   -83 }, // cuphead_plane_ghost_0010
    { 23, 1941, 1423,  94, 143,   -36,   -82 }, // cuphead_plane_ghost_0011
    { 20, 1922, 1866,  93, 145,   -34,   -82 }, // cuphead_plane_ghost_0012
    { 23, 1941,  986,  94, 144,   -33,   -83 }, // cuphead_plane_ghost_0013
    { 23, 1941, 1132,  94, 144,   -33,   -82 }, // cuphead_plane_ghost_0014
    { 24,  174, 1900,  89, 139,   -32,   -82 }, // cuphead_plane_ghost_0015
    { 26, 1531,  904,  90, 136,   -31,   -80 }, // cuphead_plane_ghost_0016
    { 26, 1531, 1042,  90, 136,   -30,   -80 }, // cuphead_plane_ghost_0017
    { 26,  332,  470,  94, 133,   -31,   -80 }, // cuphead_plane_ghost_0018
    { 26,  332,  605, 100, 129,   -36,   -79 }, // cuphead_plane_ghost_0019
    { 26,  332,  736, 100, 129,   -39,   -78 }, // cuphead_plane_ghost_0020
    { 26, 1531, 1180, 102, 133,   -43,   -80 }, // cuphead_plane_ghost_0021
    { 25, 1728, 1901, 101, 137,   -43,   -80 }, // cuphead_plane_ghost_0022
    { 24, 1945, 1592, 101, 139,   -45,   -80 }, // cuphead_plane_ghost_0023
    { 23, 1941, 1278, 102, 143,   -45,   -82 }, // cuphead_plane_ghost_0024
    { 19, 1947, 1041,  82, 146,   -39,   -79 }, // plane_cuphead_revive_0001
    { 19, 1947, 1041,  82, 146,   -39,   -79 }, // plane_cuphead_revive_0001
    { 20, 1922, 1423,  81, 146,   -38,   -78 }, // plane_cuphead_revive_0002
    { 20, 1922, 1423,  81, 146,   -38,   -78 }, // plane_cuphead_revive_0002
    { 20, 1922, 1571,  81, 146,   -38,   -79 }, // plane_cuphead_revive_0003
    { 20, 1922, 1571,  81, 146,   -38,   -79 }, // plane_cuphead_revive_0003
    { 21, 1924, 1216,  83, 145,   -40,   -79 }, // plane_cuphead_revive_0004
    { 19, 1947,  893,  83, 146,   -40,   -79 }, // plane_cuphead_revive_0005
    { 23, 1924, 1713,  84, 143,   -40,   -79 }, // plane_cuphead_revive_0006
    { 3, 1544,  587,  90, 148,   -42,   -86 }, // plane_cuphead_revive_0007
    { 16, 1931, 1756,  82, 147,   -38,   -90 }, // plane_cuphead_revive_0008
    { 16, 1931, 1451,  80, 153,   -38,   -93 }, // plane_cuphead_revive_0009
    { 14, 1960, 1015,  79, 158,   -40,   -94 }, // plane_cuphead_revive_0010
    { 14, 1960,  854,  79, 159,   -39,   -95 }, // plane_cuphead_revive_0011
    { 14, 1960,  692,  80, 160,   -39,   -94 }, // plane_cuphead_revive_0012
    { 15, 1925,    2,  78, 157,   -37,   -94 }, // plane_cuphead_revive_0013
    { 15, 1925,  161,  82, 154,   -37,   -94 }, // plane_cuphead_revive_0014
    { 15, 1925,  627,  81, 153,   -38,   -95 }, // plane_cuphead_revive_0015
    { 16, 1931, 1606,  79, 148,   -34,   -91 }, // plane_cuphead_revive_0016
    { 8,  948,  929,  77, 133,   -36,   -78 }, // plane_cuphead_revive_0017
    { 22,  484, 1863,  77, 130,   -36,   -76 }, // plane_cuphead_revive_0018
    { 17,  680, 1912,  78, 130,   -36,   -76 }, // plane_cuphead_revive_0019
    { 2, 1854, 1917,  78, 129,   -36,   -75 }, // plane_cuphead_revive_0020
    { 23, 1299,  856,  80, 128,   -38,   -75 }, // plane_cuphead_revive_0021
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 23, 1091, 1549,  79, 127,   -37,   -74 }, // plane_cuphead_revive_0022
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 33,  729,    2, 361, 380,  -232,  -245 }, // plane_cuphead_revive_finale_0002
    { 33,  708,  768, 339, 380,  -196,  -203 }, // plane_cuphead_revive_finale_0003
    { 23, 1151,  520, 206, 334,  -126,  -182 }, // plane_cuphead_revive_finale_0004
    { 22, 1883,  206, 146, 200,  -110,  -143 }, // plane_cuphead_revive_finale_0005
    { 27, 1936, 1003, 110, 111,   -73,  -106 }, // plane_cuphead_revive_finale_0006
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 25,  969,    2, 351, 482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    { 33,  729,    2, 361, 380,  -232,  -245 }, // plane_cuphead_revive_finale_0002
    { 33,  708,  768, 339, 380,  -196,  -203 }, // plane_cuphead_revive_finale_0003
    { 23, 1151,  520, 206, 334,  -126,  -182 }, // plane_cuphead_revive_finale_0004
    { 22, 1883,  206, 146, 200,  -110,  -143 }, // plane_cuphead_revive_finale_0005
    { 27, 1936, 1003, 110, 111,   -73,  -106 }, // plane_cuphead_revive_finale_0006
    { 20, 1922, 1719, 100, 145,   -45,   -83 }, // cuphead_plane_ghost_0001
    { 21, 1924, 1509,  96, 144,   -43,   -83 }, // cuphead_plane_ghost_0002
    { 21, 1924, 1801,  94, 144,   -40,   -84 }, // cuphead_plane_ghost_0003
    { 19, 1947,  745,  92, 146,   -40,   -85 }, // cuphead_plane_ghost_0004
    { 23, 1924, 1568,  92, 143,   -41,   -84 }, // cuphead_plane_ghost_0005
    { 23, 1924, 1858,  92, 142,   -43,   -83 }, // cuphead_plane_ghost_0006
    { 24, 1945, 1450,  96, 140,   -46,   -81 }, // cuphead_plane_ghost_0007
    { 16, 1931, 1905,  96, 141,   -43,   -82 }, // cuphead_plane_ghost_0008
    { 21, 1924, 1363,  99, 144,   -42,   -83 }, // cuphead_plane_ghost_0009
    { 21, 1924, 1655,  96, 144,   -39,   -83 }, // cuphead_plane_ghost_0010
    { 23, 1941, 1423,  94, 143,   -36,   -82 }, // cuphead_plane_ghost_0011
    { 20, 1922, 1866,  93, 145,   -34,   -82 }, // cuphead_plane_ghost_0012
    { 23, 1941,  986,  94, 144,   -33,   -83 }, // cuphead_plane_ghost_0013
    { 23, 1941, 1132,  94, 144,   -33,   -82 }, // cuphead_plane_ghost_0014
    { 24,  174, 1900,  89, 139,   -32,   -82 }, // cuphead_plane_ghost_0015
    { 26, 1531,  904,  90, 136,   -31,   -80 }, // cuphead_plane_ghost_0016
    { 26, 1531, 1042,  90, 136,   -30,   -80 }, // cuphead_plane_ghost_0017
    { 26,  332,  470,  94, 133,   -31,   -80 }, // cuphead_plane_ghost_0018
    { 26,  332,  605, 100, 129,   -36,   -79 }, // cuphead_plane_ghost_0019
    { 26,  332,  736, 100, 129,   -39,   -78 }, // cuphead_plane_ghost_0020
    { 26, 1531, 1180, 102, 133,   -43,   -80 }, // cuphead_plane_ghost_0021
    { 25, 1728, 1901, 101, 137,   -43,   -80 }, // cuphead_plane_ghost_0022
    { 24, 1945, 1592, 101, 139,   -45,   -80 }, // cuphead_plane_ghost_0023
    { 23, 1941, 1278, 102, 143,   -45,   -82 }, // cuphead_plane_ghost_0024
    { 1, 1131, 2028,  98,  16,   -50,   -10 }, // schmup_peashot_bullet_B_0001
    { 2, 1355, 2023,  98,  19,   -50,   -10 }, // schmup_peashot_bullet_B_0002
    { 3, 1025, 2025,  97,  19,   -50,   -10 }, // schmup_peashot_bullet_B_0003
    { 1, 1329, 2028,  93,  18,   -50,   -10 }, // schmup_peashot_bullet_C_0001
    { 3,  825, 2025,  98,  19,   -50,   -10 }, // schmup_peashot_bullet_C_0002
    { 1, 1891, 1809, 100,  19,   -50,   -10 }, // schmup_peashot_bullet_C_0003
    { 2, 1828, 2019,  23,  24,   -13,    -9 }, // schmup_peashot_hit_spark_0001
    { 3, 1093, 1979,  44,  44,   -22,   -22 }, // schmup_peashot_hit_spark_0002
    { 3, 1856, 1710,  56,  51,   -30,   -28 }, // schmup_peashot_hit_spark_0003
    { 10,  143, 1985,  63,  59,   -33,   -32 }, // schmup_peashot_hit_spark_0004
    { 15, 1592,  720,  66,  67,   -35,   -35 }, // schmup_peashot_hit_spark_0005
    { 16,  742, 1969,  70,  71,   -38,   -38 }, // schmup_peashot_hit_spark_0006
    { 16,  814, 1969,  70,  70,   -38,   -37 }, // schmup_peashot_hit_spark_0007
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 15, 1521,  720,  69,  66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    { 1, 1031, 2028,  98,  17,   -50,   -10 }, // mm_schmup_peashot_bullet_A_0001
    { 2, 1355, 2002,  99,  19,   -50,   -10 }, // mm_schmup_peashot_bullet_A_0002
    { 1, 1499, 2028,  73,  16,   -26,   -10 }, // mm_schmup_peashot_bullet_A_0003
    { 1, 1231, 2028,  96,  15,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0001
    { 1,  931, 2028,  98,  18,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0002
    { 3, 1124, 2025,  96,  19,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0003
    { 1, 1424, 2028,  73,  17,   -32,   -10 }, // mm_schmup_peashot_bullet_C_0001
    { 3,  925, 2025,  98,  19,   -50,   -10 }, // mm_schmup_peashot_bullet_C_0002
    { 2, 1726, 2019, 100,  19,   -50,   -10 }, // mm_schmup_peashot_bullet_C_0003
    { 1,  729, 2028,  99,  18,   -50,   -10 }, // schmup_peashot_bullet_A_0001
    { 1, 1788, 1809, 101,  19,   -50,   -10 }, // schmup_peashot_bullet_A_0002
    { 1,  830, 2028,  99,  17,   -50,   -10 }, // schmup_peashot_bullet_A_0003
    { 3,  905, 1979,  77,  44,   -50,   -31 }, // cuphead_schmup_shrink_idle_straight_0001
    { 3, 1730, 1782,  78,  43,   -49,   -31 }, // cuphead_schmup_shrink_idle_straight_0002
    { 3, 1648, 1782,  80,  43,   -50,   -31 }, // cuphead_schmup_shrink_idle_straight_0003
    { 3, 1810, 1782,  78,  43,   -49,   -31 }, // cuphead_schmup_shrink_idle_straight_0004
    { 3,  825, 1979,  78,  41,   -49,   -32 }, // cuphead_schmup_shrink_trans_up_0006
    { 3, 1522, 1783,  79,  41,   -50,   -32 }, // cuphead_schmup_shrink_trans_up_0007
    { 4, 1501,  810,  79,  46,   -50,   -33 }, // cuphead_schmup_shrink_trans_up_0008
    { 4, 1419,  810,  80,  46,   -51,   -31 }, // cuphead_schmup_shrink_trans_up_0009
    { 6, 1406, 1985,  80,  50,   -51,   -33 }, // cuphead_schmup_shrink_trans_up_0010
    { 6, 1569, 1985,  79,  53,   -51,   -34 }, // cuphead_schmup_shrink_trans_up_0011
    { 4, 1661,  810,  76,  47,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0005
    { 8,  311, 1989,  75,  51,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0007
    { 8,  388, 1989,  73,  52,   -45,   -29 }, // cuphead_schmup_shrink_trans_down_0008
    { 8,  234, 1989,  75,  52,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0009
    { 8,    2, 1989,  76,  54,   -48,   -30 }, // cuphead_schmup_shrink_trans_down_0010
    { 8,  157, 1989,  75,  56,   -47,   -31 }, // cuphead_schmup_shrink_trans_down_0011
    { 6, 1965, 1985,  76,  56,   -48,   -36 }, // cuphead_schmup_shrink_idle_up_0001
    { 5, 1267,  741,  79,  54,   -50,   -35 }, // cuphead_schmup_shrink_idle_up_0002
    { 6, 1488, 1985,  79,  54,   -50,   -35 }, // cuphead_schmup_shrink_idle_up_0003
    { 6, 1324, 1985,  80,  54,   -51,   -35 }, // cuphead_schmup_shrink_idle_up_0004
    { 8,   80, 1989,  75,  57,   -48,   -31 }, // cuphead_schmup_shrink_idle_down_0001
    { 6, 1887, 1985,  76,  57,   -49,   -31 }, // cuphead_schmup_shrink_idle_down_0002
    { 6, 1650, 1985,  77,  56,   -49,   -31 }, // cuphead_schmup_shrink_idle_down_0003
    { 6, 1729, 1985,  77,  54,   -49,   -30 }, // cuphead_schmup_shrink_idle_down_0004
    { 4, 1419,  810,  80,  46,   -51,   -31 }, // cuphead_schmup_shrink_trans_up_0009
    { 3, 1522, 1783,  79,  41,   -50,   -32 }, // cuphead_schmup_shrink_trans_up_0007
    { 3, 1440, 1783,  80,  40,   -51,   -30 }, // cuphead_schmup_shrink_trans_up_0005
    { 3, 1544, 1424,  78,  39,   -49,   -30 }, // cuphead_schmup_shrink_trans_up_0003
    { 8,  234, 1989,  75,  52,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0009
    { 8,  311, 1989,  75,  51,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0007
    { 4, 1661,  810,  76,  47,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0005
    { 4, 1582,  810,  77,  45,   -49,   -30 }, // cuphead_schmup_shrink_trans_down_0003
    { 35, 1613,  205, 183, 199,   -89,  -113 }, // cuphead_plane_parry_0007
    { 13, 1170, 1522,  76,  80,   -31,   -29 }, // small_cloud_fx_0001
    { 23, 1910,  333, 133, 150,   -57,   -66 }, // small_cloud_fx_0002
    { 35,    2,    2, 247, 245,  -109,  -113 }, // small_cloud_fx_0003
    { 34, 1457, 1595, 283, 270,  -128,  -133 }, // small_cloud_fx_0004
    { 34, 1158, 1595, 297, 291,  -135,  -146 }, // small_cloud_fx_0005
    { 34,  903, 1264, 303, 302,  -140,  -154 }, // small_cloud_fx_0006
    { 34,  288,  944, 319, 306,  -145,  -152 }, // small_cloud_fx_0007
    { 34,  558, 1279, 303, 257,  -143,  -129 }, // small_cloud_fx_0008
    { 22,  565, 1752, 294, 238,  -139,  -120 }, // small_cloud_fx_0009
    { 26, 1055, 1351, 285, 227,  -134,  -115 }, // small_cloud_fx_0010
    { 33, 1779, 1764, 262, 213,  -126,  -115 }, // small_cloud_fx_0011
    { 9,    2, 1859, 221, 185,   -97,  -117 }, // small_cloud_fx_0012
    { 2, 1508, 1925, 216, 105,   -93,   -68 }, // small_cloud_fx_0013
    { 35, 1105,  731, 107, 107,   -99,   -53 }, // pink_blimp_star_c_0001
    { 35,  561,  664, 108, 105,  -100,   -49 }, // pink_blimp_star_c_0002
    { 35,  778,  647, 105, 108,   -97,   -54 }, // pink_blimp_star_c_0003
    { 35,  780,  844, 106, 107,  -100,   -54 }, // pink_blimp_star_c_0004
    { 35,  117,  465, 110, 106,  -101,   -52 }, // pink_blimp_star_c_0005
    { 35,  327,  879, 104,  99,   -93,   -48 }, // pink_blimp_star_c_0006
    { 35,  987,  543, 109, 103,   -98,   -50 }, // pink_blimp_star_c_0007
    { 35,  111,  779, 106, 103,   -97,   -48 }, // pink_blimp_star_c_0008
    { 35, 1542,  771, 107, 108,   -98,   -54 }, // pink_blimp_star_c_0009
    { 35,  453,  557, 106, 108,   -98,   -56 }, // pink_blimp_star_c_0010
    { 27, 1944, 1339, 102, 109,   -98,   -53 }, // pink_blimp_star_c_0011
    { 29, 1942, 1518, 103, 106,   -97,   -46 }, // pink_blimp_star_c_0012
    { 35, 1214,  731, 104, 103,   -97,   -49 }, // pink_blimp_star_c_0013
    { 11, 1933, 1976,  82,  66,   -30,   -34 }, // pink_blimp_star_fx_0001
    { 7, 1889,  410,  95,  65,   -27,   -32 }, // pink_blimp_star_fx_0002
    { 10, 1802, 1521,  89,  67,   -14,   -32 }, // pink_blimp_star_fx_0003
    { 6, 1156, 1985,  84,  59,     5,   -31 }, // pink_blimp_star_fx_0004
    { 6, 1242, 1985,  80,  59,    18,   -31 }, // pink_blimp_star_fx_0005
    { 3,  687, 1979, 136,  52,   -30,   -27 }, // pink_blimp_star_fx_0006
    { 5, 1959, 1998,  62,  48,   -32,   -24 }, // pink_blimp_star_fx_0007
    { 6, 1808, 1985,  77,  52,   -33,   -24 }, // pink_blimp_star_fx_0008
    { 1,  729, 2028,  99,  18,   -50,   -10 }, // schmup_peashot_bullet_A_0001
    { 1, 1788, 1809, 101,  19,   -50,   -10 }, // schmup_peashot_bullet_A_0002
    { 1,  830, 2028,  99,  17,   -50,   -10 }, // schmup_peashot_bullet_A_0003
    { 10,   73, 1985,  68,  59,   -16,   -31 }, // plane_shoot_spark_0001
    { 10,    2, 1985,  69,  60,   -15,   -35 }, // plane_shoot_spark_0002
    { 9, 1972, 1956,  72,  58,   -16,   -35 }, // plane_shoot_spark_0003
    { 4, 1804,  810,  61,  47,   -15,   -26 }, // plane_shoot_spark_0004
    { 0, 1703, 1968, 332,  66,  -175,   -37 }, // player_schmup_morph_fx_shrink_0001
    { 1, 1657, 1925, 349,  52,  -183,   -32 }, // player_schmup_morph_fx_shrink_0002
    { 1, 1657, 1865, 360,  58,  -189,   -50 }, // player_schmup_morph_fx_shrink_0003
    { 1, 1657, 1838, 365,  25,  -190,   -17 }, // player_schmup_morph_fx_shrink_0004
    { 3,    2,  534, 1540, 900,  -770,  -450 }, // blimp_sky
    { 2,    2, 1025, 1783, 898,  -892,  -449 }, // blimp_sky_night
    { 3,    2,  154, 1592, 378,  -798,  -189 }, // blimp_clouds_0001
    { 8,    2,  235, 1047, 241,  -524,  -122 }, // blimp_clouds_0002
    { 1,    2,  205, 1851, 301,  -926,  -150 }, // blimp_clouds_0003
    { 1,    2,  685, 1836, 376,  -918,  -188 }, // blimp_clouds_0004
    { 0,    2,    2, 2044, 322, -1020,  -161 }, // blimp_clouds_0005
    { 4,    2,  859, 1388, 289,  -694,  -144 }, // blimp_clouds_night_0001
    { 6, 1162, 1060, 856, 282,  -428,  -141 }, // blimp_clouds_night_0002
    { 6, 1194,    2, 826, 362,  -413,  -181 }, // blimp_clouds_night_0003
    { 8,    2,  478, 1033, 282,  -516,  -141 }, // blimp_clouds_night_0004
    { 3,    2,    2, 1652, 150,  -826,   -77 }, // blimp_mist_0001
    { 1,    2, 1838, 1653, 150,  -826,   -77 }, // blimp_mist_0002
    { 3,    2, 1827, 1254, 150,  -627,   -75 }, // blimp_mist_0003
    { 0,    2, 1687, 2043, 157, -1021,   -78 }, // blimp_mist_night_0001
    { 1,    2,  508, 1838, 175,  -919,   -88 }, // blimp_mist_night_0002
    { 0,    2,  326, 2043, 265, -1022,  -265 }, // blimp_dark_hills
    { 0,    2,  593, 2043, 255, -1022,  -132 }, // blimp_dark_hills_night
    { 0,    2, 1846, 2043, 120, -1022,  -120 }, // blimp_light_hills
    { 0,    2, 1286, 2043, 199, -1022,   -99 }, // blimp_light_hills_night
    { 2,    2,    2, 1784, 531,  -892,  -450 }, // blimp_stars_night_0001
    { 1,    2, 1063, 1784, 773,  -892,  -450 }, // blimp_stars_night_0002
    { 2,    2,  535, 1784, 488,  -892,  -450 }, // blimp_stars_night_0003
    { 4,    2,    2, 1433, 285,  -828,  -442 }, // blimp_twinkle_night_0001
    { 5,    2,    2, 1344, 529,  -652,  -444 }, // blimp_twinkle_night_0002
    { 3,    2, 1436, 1436, 389,  -751,  -432 }, // blimp_twinkle_night_0003
    { 5,    2, 1304, 1205, 285,  -602,  -285 }, // blimp_medium_forest_0001
    { 5,    2, 1591, 1204, 285,  -602,  -285 }, // blimp_medium_forest_night_0001
    { 5,    2,  533, 1263, 273,  -630,  -273 }, // blimp_medium_forest_0002
    { 4,    2, 1668, 1264, 262,  -631,  -262 }, // blimp_medium_forest_night_0002
    { 4, 1268, 1671, 752, 227,  -376,  -227 }, // blimp_medium_forest_0003
    { 5, 1208, 1802, 749, 227,  -376,  -227 }, // blimp_medium_forest_night_0003
    { 6,    2, 1799, 1152, 242,  -574,  -242 }, // blimp_medium_forest_0004
    { 6,    2, 1555, 1153, 242,  -575,  -242 }, // blimp_medium_forest_night_0004
    { 34, 1208, 1295, 296, 298,  -148,  -298 }, // blimp_small_forest_A_0000
    { 34,  860, 1568, 296, 298,  -148,  -298 }, // blimp_small_forest_A_night_0000
    { 7,    2,    2, 1148, 236,  -574,  -236 }, // blimp_small_forest_A_0001
    { 7,    2,  240, 1148, 236,  -574,  -236 }, // blimp_small_forest_A_night_0001
    { 8, 1101,    2, 637, 208,  -317,  -208 }, // blimp_small_forest_A_0002
    { 11,  632, 1588, 620, 209,  -315,  -209 }, // blimp_small_forest_A_night_0002
    { 11, 1132, 1799,  93, 219,   -46,  -219 }, // blimp_small_forest_A_0002b
    { 13, 1170, 1303,  91, 217,   -44,  -217 }, // blimp_small_forest_A_night_0002b
    { 5, 1241, 1057, 739, 245,  -368,  -245 }, // blimp_small_forest_A_0003
    { 5, 1241,  810, 741, 245,  -368,  -245 }, // blimp_small_forest_A_night_0003
    { 5,    2, 1878, 1180, 164,  -587,  -164 }, // blimp_small_forest_A_0004
    { 6,    2,  583, 1161, 144,  -577,  -144 }, // blimp_small_forest_A_night_0004
    { 6, 1866,  366, 146, 358,   -73,  -358 }, // blimp_large_forest_0000
    { 14, 1497,    2, 146, 358,   -73,  -358 }, // blimp_large_forest_night_0000
    { 6,    2,  292, 1189, 289,  -596,  -289 }, // blimp_large_forest_0001
    { 6,    2,    2, 1190, 288,  -594,  -288 }, // blimp_large_forest_night_0001
    { 7,    2, 1697, 1097, 233,  -547,  -233 }, // blimp_large_forest_0002
    { 8,    2,    2, 1097, 231,  -547,  -231 }, // blimp_large_forest_night_0002
    { 14, 1497,  362, 112, 263,   -56,  -263 }, // blimp_large_forest_0002b
    { 10, 1802, 1253, 112, 266,   -56,  -266 }, // blimp_large_forest_night_0002b
    { 4,    2,  289, 1421, 283,  -711,  -283 }, // blimp_large_forest_0003
    { 4,    2,  574, 1415, 283,  -709,  -283 }, // blimp_large_forest_night_0003
    { 8, 1754, 1847,  82, 162,   -41,  -162 }, // blimp_large_forest_0003b
    { 8,  948,  762,  80, 165,   -39,  -165 }, // blimp_large_forest_night_0003b
    { 4,    2, 1150, 1378, 257,  -689,  -257 }, // blimp_large_forest_0004
    { 4,    2, 1409, 1378, 257,  -691,  -257 }, // blimp_large_forest_night_0004
    { 5, 1209, 1304, 835, 247,  -418,  -247 }, // blimp_small_forest_B_0001
    { 5, 1209, 1553, 835, 247,  -418,  -247 }, // blimp_small_forest_B_night_0001
    { 3, 1258, 1827, 654, 196,  -327,  -196 }, // blimp_small_forest_B_0002
    { 7, 1121,  656, 654, 196,  -327,  -196 }, // blimp_small_forest_B_night_0002
    { 7, 1106, 1683, 928, 199,  -466,  -199 }, // blimp_small_forest_B_0003
    { 7, 1121,  478, 906, 176,  -452,  -176 }, // blimp_small_forest_B_night_0003
    { 5,    2,  808, 1237, 246,  -620,  -246 }, // blimp_small_forest_B_0004
    { 5,    2, 1056, 1237, 246,  -620,  -246 }, // blimp_small_forest_B_night_0004
    { 0,    2,  850, 2043, 226, -1022,  -226 }, // blimp_main_ground_0001
    { 1,    2,    2, 2025, 201, -1006,  -201 }, // blimp_main_ground_night_0001
    { 0,    2, 1078, 2043, 206, -1021,  -206 }, // blimp_main_ground_0002
    { 0,    2, 1487, 2043, 198, -1021,  -198 }, // blimp_main_ground_night_0002
    { 7, 1889,    2, 115, 406,   -58,  -406 }, // blimp_foreground_bunny
    { 10, 1928, 1177, 115, 406,   -58,  -406 }, // blimp_foreground_bunny_ears_night
    { 22, 1845, 1335, 201, 250,  -100,  -250 }, // blimp_foreground_instrument
    { 22, 1845, 1082, 200, 251,  -100,  -251 }, // blimp_foreground_instrument_night
    { 12, 1347, 1507, 123, 485,   -62,  -485 }, // blimp_foreground_mirror
    { 13, 1849, 1098, 123, 485,   -62,  -485 }, // blimp_foreground_mirror_night
    { 13, 1170,  801, 106, 249,   -53,  -249 }, // blimp_foreground_reciever
    { 13, 1170, 1052, 106, 249,   -53,  -249 }, // blimp_foreground_reciever_night
    { 11, 1820, 1609, 178, 365,   -89,  -365 }, // blimp_foreground_sock
    { 17,  524, 1545, 178, 365,   -89,  -365 }, // blimp_foreground_sock_night
    { 8, 1856, 1712, 134, 283,   -67,  -283 }, // blimp_foreground_tower
    { 13, 1901, 1585, 134, 283,   -67,  -283 }, // blimp_foreground_tower_night
};

// base de cada grupo/capa (suma el indice de estado del core)
const int BL_BASE_BL = 0;
const int BL_BASE_BL_L1 = 28;
const int BL_BASE_BL_L2 = 31;
const int BL_BASE_BL_L3 = 33;
const int BL_BASE_BC = 37;
const int BL_BASE_BM = 41;
const int BL_BASE_BM_L1 = 52;
const int BL_BASE_BE = 54;
const int BL_BASE_BB = 59;
const int BL_BASE_BP = 65;
const int BL_BASE_BS = 69;
const int BL_BASE_BT = 71;
const int BL_BASE_BGS = 73;
const int BL_BASE_BAR = 75;
const int BL_BASE_BG = 77;
const int BL_BASE_BG_L1 = 80;
const int BL_BASE_BGJ = 82;
const int BL_BASE_BUA = 83;
const int BL_BASE_BUA_L1 = 88;
const int BL_BASE_BUB = 89;
const int BL_BASE_BUB_L1 = 94;
const int BL_BASE_BSA = 95;
const int BL_BASE_BSB = 96;
const int BL_BASE_BSC = 97;
const int BL_BASE_BDX = 98;
const int BL_BASE_BSX = 99;
const int BL_BASE_BFX = 101;
const int BL_BASE_BEX = 102;
const int BL_BASE_BTR = 106;
const int BL_BASE_PL = 110;
const int BL_BASE_PL_L1 = 143;
const int BL_BASE_PL_L2 = 176;
const int BL_BASE_PD = 209;
const int BL_BASE_PW = 215;
const int BL_BASE_PLS = 223;
const int BL_BASE_BSZ = 0;
