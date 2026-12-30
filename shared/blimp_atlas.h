#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int BLIMP_ATLAS_PAGES = 42;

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
    BL_X_PIECE_A_A = 347,
    BL_X_PIECE_A_B = 348,
    BL_X_PIECE_A_C = 349,
    BL_X_PIECE_A_D = 350,
    BL_X_PIECE_A_E = 351,
    BL_X_PIECE_B_A = 352,
    BL_X_PIECE_B_B = 353,
    BL_X_PIECE_B_C = 354,
    BL_X_PIECE_B_D = 355,
    BL_X_PIECE_B_E = 356,
    BL_X_PIECE_B_F = 357,
    BL_X_ARROW_FX = 358,
    BLIMP_ANIM_COUNT = 359
};

// Grupos de carga (tools/repack_level_atlas.py): common, lady, taurus, gemini, sagittarius, moon
const int BLIMP_GROUP_COUNT_N = 7;
CH_RODATA int BLIMP_GROUP_FIRST[7] = {0, 7, 15, 18, 21, 23, 41};
CH_RODATA int BLIMP_GROUP_COUNT[7] = {7, 8, 3, 3, 2, 18, 1};
CH_RODATA uint8_t BLIMP_ANIM_GROUP[BLIMP_ANIM_COUNT] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 3, 1, 1, 1, 1, 4, 4, 4, 4, 3, 3, 1, 1, 1, 1, 4, 4, 3, 3, 3, 3, 1, 4, 3, 2, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 5, 5, 5, 5, 0, 0, 0, 5, 5, 5, 0, 5, 0, 5, 5, 5, 5, 5, 5, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4};

CH_RODATA SpriteAnimDef BLIMP_ANIMS[BLIMP_ANIM_COUNT] = {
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
    { 2046,   8, 24.0f, true  }, // BL_X_PIECE_A_A
    { 2054,   8, 24.0f, true  }, // BL_X_PIECE_A_B
    { 2062,   8, 24.0f, true  }, // BL_X_PIECE_A_C
    { 2070,   8, 24.0f, true  }, // BL_X_PIECE_A_D
    { 2078,   8, 24.0f, true  }, // BL_X_PIECE_A_E
    { 2086,   8, 24.0f, true  }, // BL_X_PIECE_B_A
    { 2094,   8, 24.0f, true  }, // BL_X_PIECE_B_B
    { 2102,   8, 24.0f, true  }, // BL_X_PIECE_B_C
    { 2110,   8, 24.0f, true  }, // BL_X_PIECE_B_D
    { 2118,   8, 24.0f, true  }, // BL_X_PIECE_B_E
    { 2126,   8, 24.0f, true  }, // BL_X_PIECE_B_F
    { 2134,   5, 24.0f, false }, // BL_X_ARROW_FX
};

#ifndef __PSP__
CH_RODATA SpriteFrame BLIMP_FRAMES[2139] = {
    {  9, 1732,  808,  282,  450,   -73,  -193 }, // blimp_intro_0001
    { 10,    2,  447,  280,  441,   -74,  -184 }, // blimp_intro_0002
    { 10,  438,  889,  282,  435,   -78,  -179 }, // blimp_intro_0003
    { 10,  598,  440,  289,  434,   -84,  -176 }, // blimp_intro_0004
    { 10, 1334,    2,  300,  424,   -89,  -169 }, // blimp_intro_0005
    { 10, 1513,  852,  293,  423,   -85,  -170 }, // blimp_intro_0006
    { 11,  632, 1271,  287,  417,   -83,  -170 }, // blimp_intro_0007
    { 10,  889,  437,  285,  428,   -83,  -175 }, // blimp_intro_0008
    { 10,    2, 1332,  283,  436,   -80,  -181 }, // blimp_intro_0009
    {  9,  621, 1413,  282,  444,   -79,  -186 }, // blimp_intro_0010
    {  9, 1391, 1271,  279,  447,   -76,  -190 }, // blimp_intro_0011
    {  9, 1732, 1260,  274,  448,   -69,  -190 }, // blimp_intro_0012
    {  9, 1732,  808,  282,  450,   -73,  -193 }, // blimp_intro_0001
    { 10,    2,  447,  280,  441,   -74,  -184 }, // blimp_intro_0002
    { 10,  438,  889,  282,  435,   -78,  -179 }, // blimp_intro_0003
    { 10,  598,  440,  289,  434,   -84,  -176 }, // blimp_intro_0004
    { 10, 1334,    2,  300,  424,   -89,  -169 }, // blimp_intro_0005
    { 10, 1513,  852,  293,  423,   -85,  -170 }, // blimp_intro_0006
    { 11,  632, 1271,  287,  417,   -83,  -170 }, // blimp_intro_0007
    { 10,  889,  437,  285,  428,   -83,  -175 }, // blimp_intro_0008
    { 10,    2, 1332,  283,  436,   -80,  -181 }, // blimp_intro_0009
    {  9,  621, 1413,  282,  444,   -79,  -186 }, // blimp_intro_0010
    {  9, 1391, 1271,  279,  447,   -76,  -190 }, // blimp_intro_0011
    {  9, 1732, 1260,  274,  448,   -69,  -190 }, // blimp_intro_0012
    { 10,    2,    2,  284,  443,   -77,  -196 }, // blimp_intro_0013
    {  9,  351, 1413,  268,  445,   -71,  -205 }, // blimp_intro_0014
    {  9, 1443,  808,  287,  461,   -79,  -223 }, // blimp_intro_0015
    {  9,  467,  957,  328,  454,   -96,  -219 }, // blimp_intro_0016
    {  9,    2, 1178,  347,  445,   -98,  -214 }, // blimp_intro_0017
    { 10,  288,    2,  371,  436,  -104,  -215 }, // blimp_intro_0018
    { 10,  287, 1332,  381,  435,  -112,  -209 }, // blimp_intro_0019
    { 10,  670, 1326,  391,  432,  -114,  -207 }, // blimp_intro_0020
    { 10,  722,  876,  399,  430,  -118,  -201 }, // blimp_intro_0021
    { 12,    2, 1615,  369,  401,   -88,  -217 }, // blimp_dash_0001
    { 12,  403,    2,  367,  396,   -76,  -217 }, // blimp_dash_0002
    { 12, 1497,  797,  363,  393,   -65,  -215 }, // blimp_dash_0003
    { 13,  686,  788,  336,  389,   -28,  -217 }, // blimp_dash_0004
    { 13,    2, 1581,  327,  390,   -25,  -213 }, // blimp_dash_0005
    { 11, 1718, 1231,  317,  396,   -16,  -220 }, // blimp_dash_0006
    { 13,    2,  792,  312,  393,   -14,  -223 }, // blimp_dash_0007
    { 13, 1393, 1173,  305,  380,   -10,  -226 }, // blimp_dash_0008
    { 13, 1728,  391,  299,  374,    -7,  -230 }, // blimp_dash_0009
    { 11,  921, 1680,  288,  357,     1,  -231 }, // blimp_dash_0010
    { 11,    2, 1696,  288,  348,     4,  -233 }, // blimp_dash_0011
    { 11,  292, 1696,  294,  341,     6,  -241 }, // blimp_dash_0012
    { 11,    2, 1696,  288,  348,     4,  -233 }, // blimp_dash_0011
    {  8,    2,  947,  531,  332,  -191,  -214 }, // blimp_dash_0021
    {  8,    2,  606,  537,  339,  -192,  -221 }, // blimp_dash_0022
    {  8, 1070,  494,  538,  349,  -188,  -226 }, // blimp_dash_0023
    {  8,  529,  259,  539,  345,  -189,  -223 }, // blimp_dash_0024
    { 11,  921, 1265,  302,  413,     9,  -237 }, // blimp_dash_0013
    { 11,  632, 1690,  284,  328,    13,  -230 }, // blimp_dash_0014
    { 14, 1718,  327,  306,  317,    -9,  -222 }, // blimp_dash_0015
    {  9,  905, 1728,  349,  303,   -47,  -216 }, // blimp_dash_0016
    {  9, 1256, 1728,  337,  304,   -26,  -216 }, // blimp_dash_0017
    {  9, 1449,    2,  474,  370,   -88,  -224 }, // blimp_dash_0018
    {  7,    2,    2,  882,  329,  -363,  -208 }, // blimp_dash_0019
    {  7,    2,  333,  671,  340,  -253,  -220 }, // blimp_dash_0020
    { 11, 1020,  418,  331,  411,   -79,  -273 }, // blimp_summon_0001
    { 11, 1460,    2,  355,  408,  -103,  -268 }, // blimp_summon_0002
    { 11,  683,  421,  335,  415,   -83,  -271 }, // blimp_summon_0003
    { 11,  293, 1273,  337,  420,   -83,  -270 }, // blimp_summon_0004
    { 10, 1063, 1308,  338,  425,   -89,  -272 }, // blimp_summon_0005
    { 10, 1123,  867,  331,  425,   -81,  -272 }, // blimp_summon_0006
    { 10,  661,    2,  337,  433,   -88,  -277 }, // blimp_summon_0007
    { 10, 1000,    2,  332,  427,   -81,  -273 }, // blimp_summon_0008
    { 10, 1176,  431,  335,  424,   -83,  -269 }, // blimp_summon_0009
    { 10, 1636,  427,  338,  423,   -83,  -272 }, // blimp_summon_0010
    {  9,    2, 1625,  339,  421,   -83,  -271 }, // blimp_summon_0011
    { 11,    2,  426,  340,  422,   -83,  -273 }, // blimp_summon_0012
    { 10, 1636,    2,  344,  423,   -84,  -275 }, // blimp_summon_0013
    { 11,  715,    2,  333,  414,   -78,  -271 }, // blimp_summon_0014
    { 11, 1353,  414,  331,  410,   -77,  -267 }, // blimp_summon_0015
    { 11,  344,  426,  337,  419,   -85,  -280 }, // blimp_summon_0016
    { 11,  295,  850,  353,  419,   -96,  -274 }, // blimp_summon_0017
    { 11, 1686,  412,  359,  406,  -100,  -254 }, // blimp_summon_0018
    { 14,  715, 1552,  366,  382,  -105,  -226 }, // blimp_summon_0019
    { 13,  347,    2,  389,  391,  -116,  -218 }, // blimp_summon_0020
    { 13, 1365,  784,  387,  387,  -113,  -211 }, // blimp_summon_0021
    { 13,  316,  792,  368,  392,   -87,  -195 }, // blimp_tornado_0001
    { 12, 1113,  796,  382,  394,   -95,  -194 }, // blimp_tornado_0002
    { 14,  335, 1556,  378,  385,   -79,  -192 }, // blimp_tornado_0003
    { 13, 1422,    2,  351,  387,   -46,  -196 }, // blimp_tornado_0004
    { 11,    2,    2,  349,  422,   -27,  -231 }, // blimp_tornado_0005
    { 14,    2,    2,  331,  387,    -5,  -197 }, // blimp_tornado_0006
    { 11, 1390, 1231,  326,  405,    10,  -214 }, // blimp_tornado_0007
    { 14,    2,  391,  328,  387,    14,  -202 }, // blimp_tornado_0008
    { 13,  685,  395,  334,  391,    20,  -204 }, // blimp_tornado_0009
    { 14,    2, 1556,  331,  386,    28,  -205 }, // blimp_tornado_0010
    { 13,    2, 1187,  370,  392,     4,  -214 }, // blimp_tornado_0011
    { 12,  403,  401,  396,  394,   -15,  -220 }, // blimp_tornado_0012
    {  9,    2,  390,  480,  387,   -12,  -228 }, // blimp_tornado_0013
    {  8,  984, 1087,  502,  483,   -15,  -333 }, // blimp_tornado_0014
    {  8, 1488, 1345,  494,  488,   -16,  -339 }, // blimp_tornado_0015
    {  9,  489,    2,  480,  483,    -7,  -334 }, // blimp_tornado_0016
    {  8,  516, 1281,  466,  507,     6,  -359 }, // blimp_tornado_0017
    {  7, 1590, 1316,  417,  507,    28,  -356 }, // blimp_tornado_0018
    {  8, 1668,    2,  327,  500,    91,  -350 }, // blimp_tornado_0019
    { 10,  284,  447,  312,  440,   106,  -294 }, // blimp_tornado_0020
    { 12, 1164,  399,  310,  395,   106,  -248 }, // blimp_tornado_0021
    { 12,  801,  796,  310,  395,   106,  -247 }, // blimp_tornado_0022
    { 11,  353,    2,  360,  417,    59,  -242 }, // blimp_tornado_0023
    { 12, 1549,    2,  335,  397,    74,  -273 }, // blimp_tornado_0024
    {  9,    2,  779,  463,  397,   -68,  -208 }, // blimp_tornado_0025
    { 10, 1456, 1277,  422,  405,   -79,  -192 }, // blimp_tornado_0026
    { 10, 1456, 1277,  422,  405,   -79,  -192 }, // blimp_tornado_0026
    { 11, 1390,  826,  406,  403,   -71,  -189 }, // blimp_tornado_0027
    { 12,    2,  406,  399,  401,   -72,  -184 }, // blimp_tornado_0028
    { 12,    2,  406,  399,  401,   -72,  -184 }, // blimp_tornado_0028
    { 12,    2,    2,  399,  402,   -71,  -185 }, // blimp_tornado_0029
    { 11, 1595, 1638,  402,  401,   -74,  -184 }, // blimp_tornado_0030
    { 12,  759, 1613,  397,  398,   -71,  -183 }, // blimp_tornado_0031
    { 12,  400,  809,  399,  398,   -70,  -185 }, // blimp_tornado_0032
    { 12,    2,  809,  396,  401,   -69,  -188 }, // blimp_tornado_0033
    { 12,  378, 1212,  399,  399,   -73,  -184 }, // blimp_tornado_0034
    { 11,  994,  838,  394,  411,   -67,  -196 }, // blimp_tornado_0035
    { 12,  373, 1615,  384,  400,   -75,  -184 }, // blimp_tornado_0036
    { 12,    2, 1212,  374,  401,   -77,  -191 }, // blimp_tornado_0037
    { 14,  695, 1166,  368,  384,   -88,  -188 }, // blimp_tornado_0038
    { 14,  341, 1168,  352,  385,   -78,  -194 }, // blimp_shoot_0001
    { 14,  346,  779,  348,  385,   -79,  -193 }, // blimp_shoot_0002
    { 14,  673,  390,  346,  385,   -76,  -192 }, // blimp_shoot_0003
    { 13,  714, 1179,  341,  388,   -79,  -191 }, // blimp_shoot_0004
    { 14,    2,  780,  342,  386,   -77,  -189 }, // blimp_shoot_0005
    { 14, 1064,  774,  342,  383,   -79,  -186 }, // blimp_shoot_0006
    { 13, 1024,  784,  339,  388,   -74,  -191 }, // blimp_shoot_0007
    { 13,  331, 1581,  338,  389,   -77,  -192 }, // blimp_shoot_0008
    { 14, 1379,  387,  337,  383,   -72,  -191 }, // blimp_shoot_0009
    { 13, 1057, 1174,  334,  388,   -75,  -197 }, // blimp_shoot_0010
    { 12, 1549,  401,  335,  394,   -72,  -203 }, // blimp_shoot_0011
    { 14,  332,  391,  339,  386,   -80,  -200 }, // blimp_shoot_0012
    { 12, 1164, 1192,  340,  394,   -78,  -204 }, // blimp_shoot_0013
    { 13,  346,  397,  337,  392,   -77,  -199 }, // blimp_shoot_0014
    { 13, 1076,    2,  344,  388,   -78,  -193 }, // blimp_shoot_0015
    { 12, 1549, 1587,  343,  393,   -78,  -197 }, // blimp_shoot_0016
    { 12,  772,    2,  349,  395,   -81,  -202 }, // blimp_shoot_0017
    { 12, 1506, 1192,  349,  393,   -82,  -200 }, // blimp_shoot_0018
    { 12,  801,  399,  353,  394,   -82,  -200 }, // blimp_shoot_0019
    {  3,    2,  857,  625,  409,  -297,   -66 }, // blimp_morph_0009
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,    2,  480,  648,  375,  -301,   -70 }, // blimp_morph_0010
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  2, 1209,  926,  675,  424,  -294,  -112 }, // blimp_morph_0012
    {  3,    2,  480,  648,  375,  -301,   -70 }, // blimp_morph_0010
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    { 17,    2,  442,  504,  467,   -68,  -170 }, // taurus_idle_0001
    { 17,    2,  442,  504,  467,   -68,  -170 }, // taurus_idle_0001
    { 17, 1525,  465,  494,  465,   -66,  -173 }, // taurus_idle_0002
    { 17, 1022,  444,  501,  469,   -67,  -176 }, // taurus_idle_0003
    { 17,  513,    2,  507,  461,   -65,  -179 }, // taurus_idle_0004
    { 16, 1448,  418,  520,  439,   -65,  -187 }, // taurus_idle_0005
    { 16,  925,  418,  521,  427,   -73,  -187 }, // taurus_idle_0006
    { 16,  538, 1523,  526,  408,   -80,  -192 }, // taurus_idle_0007
    { 16,  659, 1072,  526,  402,   -88,  -199 }, // taurus_idle_0008
    { 16,    2, 1523,  534,  386,   -98,  -197 }, // taurus_idle_0009
    { 16, 1066, 1476,  524,  424,   -93,  -193 }, // taurus_idle_0010
    { 16, 1187,  859,  516,  430,   -91,  -191 }, // taurus_idle_0011
    { 17,    2,    2,  509,  438,   -84,  -186 }, // taurus_idle_0012
    { 17, 1022,    2,  503,  440,   -83,  -184 }, // taurus_idle_0013
    { 17,    2,  911,  496,  455,   -74,  -180 }, // taurus_idle_0014
    { 17, 1527,    2,  502,  461,   -73,  -177 }, // taurus_idle_0015
    { 17,  508,  465,  496,  458,   -68,  -171 }, // taurus_idle_0016
    { 15, 1627,  393,  416,  410,    11,  -143 }, // taurus_attack_0001
    { 17,  865, 1331,  396,  410,    11,  -137 }, // taurus_attack_0002
    { 17,    2, 1368,  389,  409,    19,  -133 }, // taurus_attack_0003
    { 15, 1627,  805,  367,  415,    33,  -131 }, // taurus_attack_0004
    { 17,  500, 1341,  360,  410,    38,  -126 }, // taurus_attack_0005
    { 17,  500,  925,  363,  414,    35,  -125 }, // taurus_attack_0006
    { 16, 1592, 1291,  364,  415,    33,  -126 }, // taurus_attack_0007
    { 17, 1421,  932,  361,  412,    37,  -123 }, // taurus_attack_0008
    { 17, 1006,  915,  413,  414,   -23,  -136 }, // taurus_attack_0009
    { 17, 1263, 1346,  380,  409,     4,  -142 }, // taurus_attack_0010
    { 15, 1162,    2,  542,  389,  -173,  -161 }, // taurus_attack_0011
    { 15, 1108, 1247,  931,  391,  -554,  -144 }, // taurus_attack_0012
    { 15, 1106, 1647,  928,  391,  -723,  -144 }, // taurus_attack_0013
    { 15,    2, 1647, 1102,  398,  -941,  -149 }, // taurus_attack_0014
    { 15,    2,  415, 1157,  411, -1058,  -151 }, // taurus_attack_0015
    { 15,    2,    2, 1158,  411, -1058,  -151 }, // taurus_attack_0016
    { 15,    2, 1247, 1104,  398, -1023,  -149 }, // taurus_attack_0017
    { 15,    2,  828, 1117,  417,  -958,  -151 }, // taurus_attack_0018
    { 16,  965,    2,  959,  414,  -753,  -155 }, // taurus_attack_0019
    { 16,    2,    2,  961,  414,  -545,  -155 }, // taurus_attack_0020
    { 16,    2, 1075,  655,  446,  -225,  -162 }, // taurus_attack_0021
    { 20, 1118, 1049,  258,  505,   -61,  -273 }, // gemini_idle_0001
    { 20, 1622,  520,  261,  515,   -72,  -282 }, // gemini_idle_0002
    { 20,  888,  526,  256,  521,   -75,  -284 }, // gemini_idle_0003
    { 20,  855, 1057,  261,  522,   -93,  -284 }, // gemini_idle_0004
    { 20,  318, 1063,  254,  527,   -91,  -290 }, // gemini_idle_0005
    { 19, 1381, 1073,  244,  531,  -102,  -293 }, // gemini_idle_0006
    { 19, 1770,  538,  249,  533,  -114,  -295 }, // gemini_idle_0007
    { 20,    2,  533,  253,  529,  -134,  -292 }, // gemini_idle_0008
    { 20,    2,    2,  264,  529,  -156,  -291 }, // gemini_idle_0009
    { 20,  564,  531,  322,  524,  -225,  -290 }, // gemini_idle_0010
    { 20,  268,    2,  247,  528,  -165,  -289 }, // gemini_idle_0011
    { 14, 1083, 1543,  357,  381,   -84,  -192 }, // blimp_idle_0001
    { 14, 1065, 1159,  353,  382,   -79,  -191 }, // blimp_idle_0002
    { 14, 1356,    2,  349,  383,   -80,  -191 }, // blimp_idle_0003
    { 14, 1420, 1156,  346,  381,   -76,  -188 }, // blimp_idle_0004
    { 14,  675,    2,  342,  385,   -80,  -188 }, // blimp_idle_0005
    { 14, 1408,  772,  341,  382,   -76,  -185 }, // blimp_idle_0006
    { 13,  671, 1577,  342,  388,   -79,  -191 }, // blimp_idle_0007
    { 14,  335,    2,  338,  386,   -73,  -189 }, // blimp_idle_0008
    { 14,    2, 1168,  337,  386,   -76,  -189 }, // blimp_idle_0009
    { 13, 1015, 1569,  338,  388,   -73,  -195 }, // blimp_idle_0010
    { 14, 1019,    2,  335,  385,   -76,  -194 }, // blimp_idle_0011
    { 13, 1705, 1562,  336,  387,   -73,  -196 }, // blimp_idle_0012
    { 13,  374, 1186,  338,  389,   -79,  -203 }, // blimp_idle_0013
    { 13, 1705, 1173,  341,  387,   -79,  -197 }, // blimp_idle_0014
    { 13,  738,    2,  336,  390,   -76,  -197 }, // blimp_idle_0015
    { 13,    2,    2,  343,  393,   -77,  -197 }, // blimp_idle_0016
    { 13,    2,  397,  342,  393,   -77,  -197 }, // blimp_idle_0017
    { 13, 1355, 1564,  348,  387,   -80,  -194 }, // blimp_idle_0018
    { 13, 1021,  394,  349,  388,   -82,  -195 }, // blimp_idle_0019
    { 13, 1372,  392,  354,  387,   -83,  -193 }, // blimp_idle_0020
    { 14, 1021,  389,  356,  383,   -82,  -194 }, // blimp_idle_0021
    { 11,    2,  850,  291,  421,    -4,  -195 }, // blimp_intro_0022
    { 11,    2, 1273,  289,  421,    -4,  -196 }, // blimp_intro_0023
    { 11,    2,  850,  291,  421,    -4,  -195 }, // blimp_intro_0022
    { 11,    2, 1273,  289,  421,    -4,  -196 }, // blimp_intro_0023
    { 11,    2,  850,  291,  421,    -4,  -195 }, // blimp_intro_0022
    { 11,    2, 1273,  289,  421,    -4,  -196 }, // blimp_intro_0023
    { 11,    2,  850,  291,  421,    -4,  -195 }, // blimp_intro_0022
    { 11,    2, 1273,  289,  421,    -4,  -196 }, // blimp_intro_0023
    { 11,    2,  850,  291,  421,    -4,  -195 }, // blimp_intro_0022
    { 11,    2, 1273,  289,  421,    -4,  -196 }, // blimp_intro_0023
    { 11,  650,  847,  342,  416,   -79,  -195 }, // blimp_intro_0024
    { 14,  696,  777,  366,  383,   -90,  -189 }, // blimp_intro_0025
    {  9, 1672, 1710,  344,  329,   -91,  -143 }, // blimp_intro_0026
    { 12, 1158, 1609,  389,  397,  -133,  -223 }, // blimp_intro_0027
    {  8,    2, 1753,  300,  264,  -115,   -81 }, // blimp_intro_0028
    { 10,    2, 1770,  283,  266,   -99,   -71 }, // blimp_intro_0029
    { 10,  506, 1769,  239,  266,   -54,   -67 }, // blimp_intro_0030
    { 10, 1808,  852,  232,  269,   -48,   -69 }, // blimp_intro_0031
    { 10,  287, 1769,  217,  271,   -33,   -71 }, // blimp_intro_0032
    { 10, 1767, 1684,  270,  330,  -110,  -112 }, // blimp_intro_0033
    { 14, 1718,    2,  318,  323,  -111,  -127 }, // blimp_intro_0034
    { 10, 1403, 1684,  362,  351,  -154,  -128 }, // blimp_intro_0035
    { 11, 1050,    2,  408,  410,  -159,  -186 }, // blimp_intro_0036
    {  9,  971,    2,  476,  422,  -148,  -200 }, // blimp_intro_0037
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  935,  857,  454,  434,  -132,  -212 }, // blimp_intro_0040
    {  9,  905, 1293,  443,  433,  -132,  -214 }, // blimp_intro_0041
    { 12, 1164,    2,  347,  395,  -103,  -194 }, // blimp_intro_0042
    { 11, 1225, 1638,  368,  404,  -115,  -211 }, // blimp_intro_0043
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  971,  426,  470,  429,  -134,  -208 }, // blimp_intro_0038
    {  9, 1449,  374,  471,  432,  -134,  -210 }, // blimp_intro_0039
    {  9,  935,  857,  454,  434,  -132,  -212 }, // blimp_intro_0040
    {  9,  905, 1293,  443,  433,  -132,  -214 }, // blimp_intro_0041
    { 12, 1164,    2,  347,  395,  -103,  -194 }, // blimp_intro_0042
    { 11, 1225, 1638,  368,  404,  -115,  -211 }, // blimp_intro_0043
    { 21, 1209,  346,  460,  360,  -142,  -212 }, // sagg_idle_0001
    { 21,  900, 1308,  445,  336,  -142,  -212 }, // sagg_idle_0002
    { 21,    2, 1591,  447,  346,  -141,  -213 }, // sagg_idle_0003
    { 22,  885,    2,  438,  348,  -131,  -209 }, // sagg_idle_0004
    { 22,    2,    2,  440,  345,  -132,  -210 }, // sagg_idle_0005
    { 22,    2,  349,  437,  330,  -130,  -210 }, // sagg_idle_0006
    { 21,  900, 1646,  442,  345,  -130,  -213 }, // sagg_idle_0007
    { 22, 1325,    2,  434,  333,  -124,  -214 }, // sagg_idle_0008
    { 22,  444,  336,  438,  341,  -124,  -217 }, // sagg_idle_0009
    { 21, 1513,  708,  441,  328,  -132,  -213 }, // sagg_idle_00010
    { 21,  451, 1591,  447,  331,  -140,  -214 }, // sagg_idle_0011
    { 21, 1347, 1298,  442,  333,  -137,  -212 }, // sagg_idle_0012
    { 21, 1209,    2,  462,  342,  -130,  -231 }, // sagg_attack_0006
    { 22,  444,    2,  439,  332,  -117,  -229 }, // sagg_attack_0007
    { 22,  846,  848,  397,  327,  -119,  -225 }, // sagg_attack_0008
    { 22,    2, 1179,  385,  319,  -125,  -217 }, // sagg_attack_0009
    { 22,    2, 1500,  384,  319,  -137,  -213 }, // sagg_attack_0010
    { 22, 1610, 1089,  354,  318,   -84,  -213 }, // sagg_attack_0011
    { 22, 1245, 1089,  363,  328,   -82,  -212 }, // sagg_attack_0012
    { 21, 1673,  325,  365,  323,   -82,  -212 }, // sagg_attack_0013
    { 21, 1673,    2,  371,  321,   -81,  -211 }, // sagg_attack_0014
    { 21, 1066,  969,  445,  327,  -138,  -213 }, // sagg_attack_0001
    { 21,  619,  633,  454,  334,  -132,  -220 }, // sagg_attack_0002
    { 21,    2, 1265,  448,  324,  -120,  -229 }, // sagg_attack_0003
    { 21,  619,  969,  445,  337,  -114,  -230 }, // sagg_attack_0004
    { 21, 1344, 1646,  442,  334,  -112,  -227 }, // sagg_attack_0005
    { 19,  778,    2,  220,  562,  -191,  -326 }, // gemini_a_attack_0001
    { 19,  778,    2,  220,  562,  -191,  -326 }, // gemini_a_attack_0001
    { 19,  385, 1144,  246,  567,  -214,  -319 }, // gemini_a_attack_0003
    { 18, 1707,  768,  288,  571,  -226,  -321 }, // gemini_a_attack_0004
    { 19,    2,    2,  332,  570,  -268,  -320 }, // gemini_a_attack_0005
    { 19,    2,  574,  440,  568,  -328,  -317 }, // gemini_a_attack_0006
    { 18,    2,  773,  429,  572,  -322,  -315 }, // gemini_a_attack_0007
    { 18, 1219, 1424,  416,  574,  -315,  -317 }, // gemini_a_attack_0008
    { 18,  408, 1424,  404,  576,  -311,  -316 }, // gemini_a_attack_0009
    { 18,  814, 1424,  403,  575,  -310,  -318 }, // gemini_a_attack_0010
    { 18,    2, 1424,  404,  578,  -316,  -318 }, // gemini_a_attack_0011
    { 19,    2, 1144,  381,  568,  -305,  -316 }, // gemini_a_attack_0012
    { 19,  444,  572,  369,  566,  -297,  -318 }, // gemini_a_attack_0013
    { 18, 1425,   78,  372,  688,  -302,  -318 }, // gemini_a_attack_0014
    { 18, 1637, 1424,  402,  572,  -312,  -318 }, // gemini_a_attack_0015
    { 18,  433,  773,  430,  570,  -330,  -314 }, // gemini_a_attack_0016
    { 19,  336,    2,  440,  568,  -330,  -314 }, // gemini_a_attack_0017
    { 19,    2,  574,  440,  568,  -328,  -317 }, // gemini_a_attack_0006
    { 18,    2,  773,  429,  572,  -322,  -315 }, // gemini_a_attack_0007
    { 18, 1219, 1424,  416,  574,  -315,  -317 }, // gemini_a_attack_0008
    { 18,  408, 1424,  404,  576,  -311,  -316 }, // gemini_a_attack_0009
    { 18,  814, 1424,  403,  575,  -310,  -318 }, // gemini_a_attack_0010
    { 18,    2, 1424,  404,  578,  -316,  -318 }, // gemini_a_attack_0011
    { 19,    2, 1144,  381,  568,  -305,  -316 }, // gemini_a_attack_0012
    { 19,  444,  572,  369,  566,  -297,  -318 }, // gemini_a_attack_0013
    { 18, 1425,   78,  372,  688,  -302,  -318 }, // gemini_a_attack_0014
    { 18, 1637, 1424,  402,  572,  -312,  -318 }, // gemini_a_attack_0015
    { 18,  433,  773,  430,  570,  -330,  -314 }, // gemini_a_attack_0016
    { 19,  336,    2,  440,  568,  -330,  -314 }, // gemini_a_attack_0017
    { 19,    2,  574,  440,  568,  -328,  -317 }, // gemini_a_attack_0006
    { 18,    2,  773,  429,  572,  -322,  -315 }, // gemini_a_attack_0007
    { 18, 1219, 1424,  416,  574,  -315,  -317 }, // gemini_a_attack_0008
    { 18,  408, 1424,  404,  576,  -311,  -316 }, // gemini_a_attack_0009
    { 18,  814, 1424,  403,  575,  -310,  -318 }, // gemini_a_attack_0010
    { 18,    2, 1424,  404,  578,  -316,  -318 }, // gemini_a_attack_0011
    { 19,    2, 1144,  381,  568,  -305,  -316 }, // gemini_a_attack_0012
    { 19,  444,  572,  369,  566,  -297,  -318 }, // gemini_a_attack_0013
    { 18, 1425,   78,  372,  688,  -302,  -318 }, // gemini_a_attack_0014
    { 18, 1637, 1424,  402,  572,  -312,  -318 }, // gemini_a_attack_0015
    { 18,  433,  773,  430,  570,  -330,  -314 }, // gemini_a_attack_0016
    { 19,  336,    2,  440,  568,  -330,  -314 }, // gemini_a_attack_0017
    { 19,    2,    2,  332,  570,  -268,  -320 }, // gemini_a_attack_0005
    { 18, 1707,  768,  288,  571,  -226,  -321 }, // gemini_a_attack_0004
    { 19,  385, 1144,  246,  567,  -214,  -319 }, // gemini_a_attack_0003
    { 18, 1136,  116,  219,  568,  -191,  -322 }, // gemini_a_attack_0002
    { 19,  778,    2,  220,  562,  -191,  -326 }, // gemini_a_attack_0001
    { 20,  517,    2,  266,  527,  -192,  -275 }, // gemini_idle_0012
    { 20, 1357,  520,  263,  515,  -201,  -251 }, // gemini_idle_0013
    { 19,  899, 1115,  248,  541,  -194,  -242 }, // gemini_idle_0014
    { 19, 1267,    2,  256,  535,  -194,  -238 }, // gemini_idle_0015
    { 19, 1381,  539,  264,  532,  -209,  -219 }, // gemini_idle_0016
    { 19, 1525,    2,  243,  535,  -197,  -209 }, // gemini_idle_0017
    { 19, 1113,  546,  266,  540,  -192,  -197 }, // gemini_idle_0018
    { 20,  574, 1057,  279,  522,  -188,  -183 }, // gemini_idle_0019
    { 20, 1666,    2,  300,  516,  -178,  -179 }, // gemini_idle_0020
    { 20, 1357,    2,  307,  516,  -174,  -179 }, // gemini_idle_0021
    { 20,  785,    2,  316,  522,  -175,  -184 }, // gemini_idle_0022
    { 20,  257,  533,  305,  528,  -159,  -187 }, // gemini_idle_0023
    { 20,    2, 1064,  314,  528,  -146,  -189 }, // gemini_idle_0024
    { 19, 1627, 1073,  251,  530,   -78,  -192 }, // gemini_idle_0025
    { 19, 1000,    2,  265,  542,   -70,  -204 }, // gemini_idle_0026
    { 19,  815,  566,  296,  547,   -60,  -211 }, // gemini_idle_0027
    { 19,  633, 1140,  264,  560,   -54,  -224 }, // gemini_idle_0028
    { 18,  865,  773,  207,  569,     5,  -238 }, // gemini_idle_0029
    { 18, 1799,    2,  216,  587,   -10,  -259 }, // gemini_idle_0030
    { 19, 1770,    2,  223,  534,   -18,  -265 }, // gemini_idle_0031
    { 20, 1103,    2,  252,  519,   -44,  -268 }, // gemini_idle_0032
    {  8, 1102,    2,  564,  249,  -367,  -125 }, // blimp_dash_fx_smoke_0001
    {  7,    2,  675,  657,  260,  -369,  -132 }, // blimp_dash_fx_smoke_0002
    {  8, 1064,  845,  502,  231,  -359,  -117 }, // blimp_dash_fx_smoke_0003
    {  8, 1102,  253,  555,  239,  -360,  -120 }, // blimp_dash_fx_smoke_0004
    {  8,  529,    2,  571,  255,  -357,  -126 }, // blimp_dash_fx_smoke_0005
    {  7,    2,  937,  588,  243,  -345,  -121 }, // blimp_dash_fx_smoke_0006
    {  8,  304, 1790,  231,  229,  -110,    32 }, // big_cloud_fx_0000
    { 12,  779, 1209,  383,  398,  -178,   -62 }, // big_cloud_fx_0001
    { 10,    2,  890,  434,  440,  -213,   -83 }, // big_cloud_fx_0002
    {  9,  484,  487,  449,  468,  -216,   -94 }, // big_cloud_fx_0003
    {  8, 1568,  845,  474,  498,  -225,  -110 }, // big_cloud_fx_0004
    {  8,    2,    2,  525,  571,  -241,  -151 }, // big_cloud_fx_0005
    {  7, 1041, 1316,  547,  637,  -262,  -214 }, // big_cloud_fx_0006
    {  7,  517, 1316,  522,  642,  -247,  -245 }, // big_cloud_fx_0007
    {  7,    2, 1316,  513,  643,  -255,  -287 }, // big_cloud_fx_0008
    {  7, 1393,  660,  515,  654,  -262,  -311 }, // big_cloud_fx_0009
    {  7, 1393,    2,  516,  656,  -270,  -332 }, // big_cloud_fx_0010
    {  7,  886,    2,  505,  674,  -259,  -363 }, // big_cloud_fx_0011
    {  7,  661,  678,  551,  614,  -312,  -381 }, // big_cloud_fx_0012
    {  8,  541,  606,  521,  479,  -285,  -387 }, // big_cloud_fx_0013
    {  8,    2, 1281,  512,  470,  -270,  -406 }, // big_cloud_fx_0014
    {  8,  984, 1572,  497,  468,  -259,  -419 }, // big_cloud_fx_0015
    {  9,    2,    2,  485,  386,  -253,  -414 }, // big_cloud_fx_0016
    {  8, 1610,  504,  421,  313,  -213,  -416 }, // big_cloud_fx_0017
    {  7, 1590, 1825,  246,  191,  -148,  -416 }, // big_cloud_fx_0018
    {  8, 1102,    2,  564,  249,  -367,  -125 }, // blimp_dash_fx_smoke_0001
    {  7,    2,  675,  657,  260,  -369,  -132 }, // blimp_dash_fx_smoke_0002
    {  8, 1064,  845,  502,  231,  -359,  -117 }, // blimp_dash_fx_smoke_0003
    {  8, 1102,  253,  555,  239,  -360,  -120 }, // blimp_dash_fx_smoke_0004
    {  8,  529,    2,  571,  255,  -357,  -126 }, // blimp_dash_fx_smoke_0005
    {  7,    2,  937,  588,  243,  -345,  -121 }, // blimp_dash_fx_smoke_0006
    { 22,  403,  935,  388,  253,    45,   -12 }, // sagg_cloud_0001
    { 22,  884,  352,  412,  245,    44,    -5 }, // sagg_cloud_0002
    { 21, 1075,  708,  428,  245,    42,    -3 }, // sagg_cloud_0003
    { 21, 1513, 1038,  414,  253,    47,   -10 }, // sagg_cloud_0004
    { 22,    2,  681,  401,  244,    50,     0 }, // sagg_cloud_0005
    { 22, 1298,  588,  412,  243,    47,    -1 }, // sagg_cloud_0006
    { 22, 1325,  337,  414,  249,    42,    -7 }, // sagg_cloud_0007
    { 22,  884,  599,  409,  247,    43,    -6 }, // sagg_cloud_0008
    { 22,  441,  679,  403,  254,    45,   -14 }, // sagg_cloud_0009
    { 22,    2,  927,  399,  250,    46,    -8 }, // sagg_cloud_0010
    { 22, 1295,  833,  398,  254,    47,   -10 }, // sagg_cloud_0011
    { 22,  388, 1500,  380,  257,    51,   -14 }, // sagg_cloud_0012
    { 20,  318, 1592,  134,  134,   -74,   -60 }, // orb_leave_0001
    { 20,  135, 1594,  135,  132,   -73,   -47 }, // orb_leave_0002
    { 19, 1880, 1210,  137,  138,   -75,   -33 }, // orb_leave_0003
    { 20,  276, 1865,  130,  134,   -71,   -21 }, // orb_leave_0004
    { 19, 1475, 1606,  140,  138,   -79,   -14 }, // orb_leave_0005
    { 20,    2, 1594,  131,  136,   -70,    -8 }, // orb_leave_0006
    { 19,  765, 1702,  128,  142,   -71,   -19 }, // orb_leave_0007
    { 18, 1799,  591,  133,  170,   -52,   -59 }, // orb_leave_0008
    { 18, 1074, 1206,   60,  206,   -36,  -163 }, // orb_leave_0009
    { 18, 1357,  116,   51,  364,   -29,  -408 }, // orb_leave_0010
    { 18, 1997,  591,   41,  501,   -22,  -600 }, // orb_leave_0011
    { 18, 1074,  773,   54,  431,   -42,  -605 }, // orb_leave_0012
    { 18, 2017,  126,   25,  111,   -21,  -341 }, // orb_leave_0013
    { 18, 2017,  239,   25,   86,   -20,  -344 }, // orb_leave_0014
    { 18,  729,   39,   24,   32,   -21,  -306 }, // orb_leave_0015
    { 18, 1707, 1341,  137,   81,   -74,   -39 }, // orb_intro_0001
    { 19,  529, 1950,  136,   95,   -74,   -46 }, // orb_intro_0002
    { 19, 1802, 1765,  138,  127,   -77,   -64 }, // orb_intro_0003
    { 19, 1880, 1073,  139,  135,   -76,   -63 }, // orb_intro_0004
    { 20, 1885,  520,  136,  136,   -75,   -65 }, // orb_intro_0005
    { 20,    2, 1732,  129,  136,   -70,   -65 }, // orb_intro_0006
    { 20, 1146,  523,  133,  136,   -72,   -65 }, // orb_intro_0007
    { 20,    2, 1870,  135,  133,   -70,   -62 }, // orb_intro_0008
    { 19, 1880, 1350,  138,  133,   -77,   -65 }, // orb_loop_0001
    { 20, 1146,  661,  133,  136,   -68,   -61 }, // orb_loop_0002
    { 19,  765, 1846,  132,  141,   -65,   -59 }, // orb_loop_0003
    { 19, 1904, 1894,  132,  137,   -61,   -55 }, // orb_loop_0004
    { 20, 1146,  799,  133,  136,   -64,   -52 }, // orb_loop_0005
    { 20,  392, 1728,  128,  134,   -57,   -49 }, // orb_loop_0006
    { 20,  454, 1592,  127,  134,   -61,   -44 }, // orb_loop_0007
    { 20,  583, 1581,  131,  133,   -67,   -43 }, // orb_loop_0008
    { 19, 1802, 1625,  129,  138,   -70,   -40 }, // orb_loop_0009
    { 19, 1880, 1485,  130,  138,   -72,   -43 }, // orb_loop_0010
    { 19,  899, 1876,  134,  138,   -77,   -47 }, // orb_loop_0011
    { 19, 1631, 1894,  136,  137,   -79,   -51 }, // orb_loop_0012
    { 20, 1885,  658,  136,  136,   -84,   -54 }, // orb_loop_0013
    { 20,  522, 1728,  132,  133,   -78,   -56 }, // orb_loop_0014
    { 20, 1885,  934,  136,  134,   -80,   -58 }, // orb_loop_0015
    { 19, 1769, 1894,  133,  137,   -76,   -63 }, // orb_loop_0016
    { 19, 1880, 1350,  138,  133,   -77,   -65 }, // orb_loop_0001
    { 20, 1146,  661,  133,  136,   -68,   -61 }, // orb_loop_0002
    { 19,  765, 1846,  132,  141,   -65,   -59 }, // orb_loop_0003
    { 19, 1904, 1894,  132,  137,   -61,   -55 }, // orb_loop_0004
    { 20, 1146,  799,  133,  136,   -64,   -52 }, // orb_loop_0005
    { 20,  392, 1728,  128,  134,   -57,   -49 }, // orb_loop_0006
    { 20,  454, 1592,  127,  134,   -61,   -44 }, // orb_loop_0007
    { 20,  583, 1581,  131,  133,   -67,   -43 }, // orb_loop_0008
    { 19, 1802, 1625,  129,  138,   -70,   -40 }, // orb_loop_0009
    { 19, 1880, 1485,  130,  138,   -72,   -43 }, // orb_loop_0010
    { 19,  899, 1876,  134,  138,   -77,   -47 }, // orb_loop_0011
    { 19, 1631, 1894,  136,  137,   -79,   -51 }, // orb_loop_0012
    { 20, 1885,  658,  136,  136,   -84,   -54 }, // orb_loop_0013
    { 20,  522, 1728,  132,  133,   -78,   -56 }, // orb_loop_0014
    { 20, 1885,  934,  136,  134,   -80,   -58 }, // orb_loop_0015
    { 19, 1769, 1894,  133,  137,   -76,   -63 }, // orb_loop_0016
    { 21,    2,  634,  615,  629,  -336,  -325 }, // sagg_stars_0001
    { 21,    2,    2,  598,  630,  -328,  -323 }, // sagg_stars_0002
    { 21,  602,    2,  605,  629,  -331,  -322 }, // sagg_stars_0003
    { 18,  569,  116,  565,  655,  -254,  -336 }, // gemini_stars_0001
    { 18, 1136,  768,  569,  654,  -258,  -335 }, // gemini_stars_0002
    { 18,    2,   81,  565,  657,  -256,  -336 }, // gemini_stars_0003
    { 15, 1161,  415,  464,  658,  -291,  -332 }, // taurus_stars_0001
    { 16,  462,  418,  461,  652,  -290,  -328 }, // taurus_stars_0002
    { 16,    2,  418,  458,  655,  -286,  -328 }, // taurus_stars_0003
    { 30, 1389, 1609,  397,  395,  -195,   -87 }, // blimp_morph_0001
    { 32,  298, 1604,  352,  379,  -155,   -70 }, // blimp_morph_0002
    { 30,    2, 1617,  341,  399,  -142,   -85 }, // blimp_morph_0003
    { 32, 1684, 1596,  339,  364,  -140,   -47 }, // blimp_morph_0004
    { 32, 1343, 1596,  339,  367,  -135,   -46 }, // blimp_morph_0005
    { 32, 1001, 1604,  340,  370,  -141,   -55 }, // blimp_morph_0006
    { 32,  652, 1604,  347,  370,  -146,   -62 }, // blimp_morph_0007
    { 30, 1389, 1609,  397,  395,  -195,   -87 }, // blimp_morph_0001
    { 32,  298, 1604,  352,  379,  -155,   -70 }, // blimp_morph_0002
    { 30,    2, 1617,  341,  399,  -142,   -85 }, // blimp_morph_0003
    { 32, 1684, 1596,  339,  364,  -140,   -47 }, // blimp_morph_0004
    { 32, 1343, 1596,  339,  367,  -135,   -46 }, // blimp_morph_0005
    { 32, 1001, 1604,  340,  370,  -141,   -55 }, // blimp_morph_0006
    { 32,  652, 1604,  347,  370,  -146,   -62 }, // blimp_morph_0007
    { 29,    2, 1609,  424,  390,  -227,   -80 }, // blimp_morph_0008
    {  3,    2,  857,  625,  409,  -297,   -66 }, // blimp_morph_0009
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,    2,  480,  648,  375,  -301,   -70 }, // blimp_morph_0010
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  2, 1209,  926,  675,  424,  -294,  -112 }, // blimp_morph_0012
    {  3,    2,  480,  648,  375,  -301,   -70 }, // blimp_morph_0010
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3, 1101,  203,  652,  411,  -280,  -110 }, // blimp_morph_0013
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    {  3,  652,  616,  646,  381,  -310,  -105 }, // blimp_morph_0011
    { 28, 1315, 1583,  479,  419,  -249,  -116 }, // blimp_morph_0014
    { 33,    2, 1594,  372,  452,  -200,  -178 }, // blimp_morph_0015
    { 34,  318, 1555,  349,  479,  -179,  -193 }, // blimp_morph_0016
    { 34,    2, 1555,  314,  485,  -154,  -200 }, // blimp_morph_0017
    { 31,  492, 1521,  329,  508,  -169,  -205 }, // blimp_morph_0018
    { 33, 1670, 1120,  366,  491,  -210,  -206 }, // blimp_morph_0019
    { 31, 1120, 1507,  294,  496,  -140,  -208 }, // blimp_morph_0020
    { 31,  823, 1507,  295,  499,  -141,  -210 }, // blimp_morph_0021
    { 33, 1670,  623,  294,  495,  -143,  -209 }, // blimp_morph_0022
    { 35,  445, 1454,  304,  466,  -165,  -207 }, // blimp_morph_0023
    { 30, 1092, 1588,  295,  454,  -163,  -211 }, // blimp_morph_0024
    { 32,    2, 1604,  294,  394,  -167,  -178 }, // blimp_morph_0025
    { 35, 1500, 1540,  300,  309,  -172,  -110 }, // blimp_morph_0026
    { 29,  630,  801,  217,  304,  -124,   -88 }, // blimp_morph_0027
    { 30, 1788, 1609,  248,  237,  -133,   -22 }, // blimp_morph_0028
    { 27, 1023,  803,  280,  252,   -99,   -38 }, // blimp_morph_0029
    { 33,  376, 1594,  369,  451,  -118,  -231 }, // blimp_morph_0030
    { 34, 1598, 1555,  426,  467,  -172,  -247 }, // blimp_morph_0031
    { 28,  830, 1598,  483,  436,  -217,  -209 }, // blimp_morph_0032
    { 30,  632, 1588,  458,  444,  -189,  -215 }, // blimp_morph_0033
    { 35,  751, 1540,  434,  455,  -161,  -224 }, // blimp_morph_0034
    { 35,    2, 1540,  441,  466,  -176,  -231 }, // blimp_morph_0035
    { 29,  630, 1451,  735,  469,  -195,  -232 }, // blimp_morph_0036
    { 34, 1137, 1555,  459,  474,  -197,  -233 }, // blimp_morph_0037
    { 34,  669, 1555,  466,  477,  -198,  -234 }, // blimp_morph_0038
    { 31,    2, 1521,  488,  517,  -194,  -256 }, // blimp_morph_0039
    { 33, 1105, 1437,  518,  548,  -197,  -275 }, // blimp_morph_0040
    { 29, 1367, 1451,  547,  578,  -202,  -287 }, // blimp_morph_0041
    { 37,  734, 1383,  561,  612,  -197,  -303 }, // blimp_morph_0042
    { 39,    2,  733,  657,  724,  -250,  -354 }, // blimp_morph_0043
    { 34, 1326,  790,  711,  763,  -279,  -385 }, // blimp_morph_0044
    { 34,  794,    2,  725,  786,  -283,  -398 }, // blimp_morph_0045
    { 27, 1037,    2,  944,  799,  -407,  -405 }, // blimp_morph_0046
    { 35,    2,  678,  747,  774,  -289,  -388 }, // blimp_morph_0047
    { 37,    2,  743,  730,  758,  -267,  -378 }, // blimp_morph_0048
    { 35,  779,    2,  774,  771,  -305,  -380 }, // blimp_moon_idle_0001
    { 34,  544,  790,  780,  752,  -299,  -376 }, // blimp_moon_idle_0002
    { 31,    2,  807,  802,  712,  -306,  -359 }, // blimp_moon_idle_0003
    { 31,  706,    2,  803,  700,  -298,  -351 }, // blimp_moon_idle_0004
    { 29,  901,    2,  816,  639,  -302,  -335 }, // blimp_moon_idle_0005
    { 34,    2,    2,  790,  659,  -280,  -341 }, // blimp_moon_idle_0006
    { 37,  769,    2,  759,  675,  -256,  -342 }, // blimp_moon_idle_0007
    { 39,  719,    2,  725,  698,  -233,  -353 }, // blimp_moon_idle_0008
    { 40,    2,  722,  703,  717,  -211,  -360 }, // blimp_moon_idle_0009
    { 39,    2,    2,  715,  729,  -226,  -360 }, // blimp_moon_idle_0010
    { 38,  746,    2,  732,  742,  -246,  -365 }, // blimp_moon_idle_0011
    { 38,    2,    2,  742,  755,  -258,  -365 }, // blimp_moon_idle_0012
    { 36,    2,  775,  760,  768,  -278,  -368 }, // blimp_moon_idle_0013
    { 36,  776,  692,  768,  766,  -286,  -374 }, // blimp_moon_idle_0014
    { 35,  751,  775,  773,  763,  -297,  -374 }, // blimp_moon_idle_0015
    { 36,    2,    2,  772,  771,  -302,  -382 }, // blimp_moon_idle_0016
    { 33,    2,  798,  538,  794,   -82,  -389 }, // blimp_moon_death_0001
    { 34,    2,  663,  540,  790,   -85,  -383 }, // blimp_moon_death_0002
    { 32,  725,    2,  554,  797,  -105,  -383 }, // blimp_moon_death_0003
    { 33, 1105,  644,  563,  791,  -116,  -373 }, // blimp_moon_death_0004
    { 32, 1281,    2,  575,  795,  -132,  -366 }, // blimp_moon_death_0005
    { 32, 1281,  799,  566,  795,  -124,  -373 }, // blimp_moon_death_0006
    { 32,  588,  803,  580,  799,  -138,  -383 }, // blimp_moon_death_0007
    { 30, 1437,  807,  603,  800,  -158,  -385 }, // blimp_moon_death_0008
    { 29,    2,  801,  626,  806,  -182,  -393 }, // blimp_moon_death_0009
    { 30,    2,    2,  617,  806,  -176,  -392 }, // blimp_moon_death_0010
    { 30,  621,    2,  622,  804,  -180,  -389 }, // blimp_moon_death_0011
    { 30,    2,  810,  628,  805,  -178,  -391 }, // blimp_moon_death_0012
    { 25, 1392,  965,  634,  810,  -184,  -394 }, // blimp_moon_death_0013
    { 25, 1440,    2,  603,  806,  -152,  -396 }, // blimp_moon_death_0014
    { 32,    2,  803,  584,  799,  -129,  -389 }, // blimp_moon_death_0015
    { 33,  542,  798,  561,  793,  -105,  -388 }, // blimp_moon_death_0016
    { 29,  901,  643,  728,  806,  -261,  -406 }, // blimp_moon_attack_0001
    { 31,  806,  704,  711,  801,  -237,  -403 }, // blimp_moon_attack_0002
    { 33,    2,    2,  698,  794,  -208,  -399 }, // blimp_moon_attack_0003
    { 32,    2,    2,  721,  799,  -216,  -393 }, // blimp_moon_attack_0004
    { 30, 1245,    2,  735,  803,  -219,  -390 }, // blimp_moon_attack_0005
    { 31,    2,    2,  702,  803,  -236,  -394 }, // blimp_moon_attack_0006
    { 37,  769,  679,  758,  702,  -266,  -344 }, // blimp_moon_attack_0007
    { 35,    2,    2,  775,  674,  -272,  -319 }, // blimp_moon_attack_0008
    { 33,  702,    2,  793,  640,  -279,  -307 }, // blimp_moon_attack_0009
    { 36,  776,    2,  772,  688,  -280,  -329 }, // blimp_moon_attack_0010
    { 36,  776,    2,  772,  688,  -280,  -329 }, // blimp_moon_attack_0010
    { 37,    2,    2,  765,  739,  -287,  -361 }, // blimp_moon_attack_0011
    { 30,  632,  808,  803,  778,  -338,  -387 }, // blimp_moon_attack_0012
    { 27,    2,  286,  906,  778,  -439,  -383 }, // blimp_moon_attack_0013
    { 28,  905,    2,  901,  781,  -436,  -388 }, // blimp_moon_attack_0014
    { 27,    2, 1066,  902,  792,  -435,  -394 }, // blimp_moon_attack_0015
    { 29,    2,    2,  897,  797,  -432,  -396 }, // blimp_moon_attack_0016
    { 28,    2,    2,  901,  805,  -436,  -401 }, // blimp_moon_attack_0017
    { 28,  905,  785,  899,  796,  -433,  -394 }, // blimp_moon_attack_0018
    { 27,  906, 1066,  902,  786,  -434,  -391 }, // blimp_moon_attack_0019
    { 28,    2,  809,  899,  787,  -432,  -391 }, // blimp_moon_attack_0020
    { 30,  632,  808,  803,  778,  -338,  -387 }, // blimp_moon_attack_0012
    { 37,    2,    2,  765,  739,  -287,  -361 }, // blimp_moon_attack_0011
    { 36,  776,    2,  772,  688,  -280,  -329 }, // blimp_moon_attack_0010
    { 33,  702,    2,  793,  640,  -279,  -307 }, // blimp_moon_attack_0009
    { 35,    2,    2,  775,  674,  -272,  -319 }, // blimp_moon_attack_0008
    { 37,  769,  679,  758,  702,  -266,  -344 }, // blimp_moon_attack_0007
    { 31, 1519, 1452,  319,  549,   -46,  -276 }, // blimp_moon_smoke_0001
    { 35, 1555,    2,  412,  648,   -78,  -313 }, // blimp_moon_smoke_0002
    { 34, 1521,    2,  448,  679,   -97,  -330 }, // blimp_moon_smoke_0003
    { 31, 1519,  728,  485,  722,  -117,  -355 }, // blimp_moon_smoke_0004
    { 31, 1519,    2,  511,  724,  -138,  -355 }, // blimp_moon_smoke_0005
    { 38, 1480,    2,  539,  741,  -161,  -364 }, // blimp_moon_smoke_0006
    { 38,  581,  759,  557,  747,  -187,  -370 }, // blimp_moon_smoke_0007
    { 38,    2,  759,  577,  750,  -212,  -375 }, // blimp_moon_smoke_0008
    { 38, 1140,  746,  584,  739,  -241,  -372 }, // blimp_moon_smoke_0009
    { 40,    2,    2,  590,  718,  -271,  -381 }, // blimp_moon_smoke_0010
    { 39, 1280,  702,  602,  720,  -310,  -389 }, // blimp_moon_smoke_0011
    { 39,  661,  733,  617,  720,  -344,  -388 }, // blimp_moon_smoke_0012
    { 29, 1631,  727,  402,  716,  -160,  -386 }, // blimp_moon_smoke_0013
    { 33, 1497,    2,  418,  619,  -199,  -287 }, // blimp_moon_smoke_0014
    { 28, 1806, 1471,  200,  503,   -10,  -285 }, // blimp_moon_smoke_0015
    {  5,  432, 1902,  153,   94,   -82,   -44 }, // b_blimp_enemy_idle_0001
    {  5,    2, 1607,  162,   95,   -83,   -45 }, // b_blimp_enemy_idle_0002
    {  3,  825,  480,  171,   95,   -88,   -45 }, // b_blimp_enemy_idle_0003
    {  2,  924, 1903,  171,   97,   -90,   -45 }, // b_blimp_enemy_idle_0004
    {  3,  652,  480,  171,   97,   -91,   -44 }, // b_blimp_enemy_idle_0005
    {  2,  401, 1903,  173,   95,   -92,   -43 }, // b_blimp_enemy_idle_0006
    {  2,  220, 1904,  179,   95,   -94,   -45 }, // b_blimp_enemy_idle_0007
    {  2, 1687, 1904,  174,   95,   -90,   -45 }, // b_blimp_enemy_idle_0008
    {  5,  302,  734,  168,   96,   -89,   -46 }, // b_blimp_enemy_idle_0009
    {  5,  766,    2,  163,   96,   -89,   -46 }, // b_blimp_enemy_idle_0010
    {  5,  328, 1548,  154,   97,   -83,   -46 }, // b_blimp_enemy_idle_0011
    {  5,  328, 1647,  154,   97,   -83,   -47 }, // b_blimp_enemy_idle_0012
    {  2, 1332, 1904,  177,   96,   -81,   -46 }, // b_blimp_enemy_turn_0001
    {  5,  965, 1338,  140,   99,   -75,   -45 }, // b_blimp_enemy_turn_0002
    {  5, 1758, 1306,  107,  104,   -43,   -49 }, // b_blimp_enemy_turn_0003
    {  5, 1537, 1520,  104,  106,   -46,   -51 }, // b_blimp_enemy_turn_0004
    {  5, 1617, 1916,   93,  102,   -34,   -48 }, // b_blimp_enemy_turn_0005
    {  5, 1736,  525,  111,   98,   -39,   -46 }, // b_blimp_enemy_turn_0006
    {  5,  885, 1241,  141,   95,   -47,   -44 }, // b_blimp_enemy_turn_0007
    {  5,  432, 1902,  153,   94,   -82,   -44 }, // b_blimp_enemy_idle_0001
    {  5,  472,  734,  165,   95,   -83,   -45 }, // b_blimp_enemy_attack_0001
    {  5,  165, 1704,  157,   93,   -73,   -44 }, // b_blimp_enemy_attack_0002
    {  5, 1074,  297,  139,   93,   -61,   -44 }, // b_blimp_enemy_attack_0003
    {  5, 1215,  268,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0004
    {  5,  962, 1078,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    {  5,  962, 1078,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    {  5, 1160, 1403,  130,   95,   -54,   -43 }, // b_blimp_enemy_attack_0006
    {  5,  732, 1913,  142,   96,   -67,   -43 }, // b_blimp_enemy_attack_0007
    {  5,  587, 1935,  143,   92,   -66,   -40 }, // b_blimp_enemy_attack_0008
    {  5,  759,  376,  136,   93,   -60,   -41 }, // b_blimp_enemy_attack_0009
    {  5, 1212,  392,  133,   94,   -57,   -43 }, // b_blimp_enemy_attack_0010
    {  5,  962, 1078,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    {  5,  962, 1078,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0005
    {  5, 1215,  268,  132,   92,   -59,   -42 }, // b_blimp_enemy_attack_0004
    {  5, 1074,  297,  139,   93,   -61,   -44 }, // b_blimp_enemy_attack_0003
    {  5,  165, 1704,  157,   93,   -73,   -44 }, // b_blimp_enemy_attack_0002
    {  5,  472,  734,  165,   95,   -83,   -45 }, // b_blimp_enemy_attack_0001
    {  5, 1370,  127,  124,  101,  -106,   -53 }, // blimp_enemy_explode_0001
    {  2, 1267,  249,  189,  167,  -139,   -85 }, // blimp_enemy_explode_0002
    {  4, 1424, 1548,  231,  193,  -162,   -96 }, // blimp_enemy_explode_0003
    {  4, 1164, 1553,  258,  217,  -172,  -108 }, // blimp_enemy_explode_0004
    {  4, 1616,  866,  262,  213,  -166,  -108 }, // blimp_enemy_explode_0005
    {  4, 1550,  647,  267,  217,  -154,  -108 }, // blimp_enemy_explode_0006
    {  4, 1332,  874,  282,  210,  -145,  -108 }, // blimp_enemy_explode_0007
    {  4, 1618,    2,  291,  210,  -143,  -109 }, // blimp_enemy_explode_0008
    {  4, 1443,  418,  288,  206,  -136,  -105 }, // blimp_enemy_explode_0009
    {  4, 1618,  214,  291,  202,  -128,  -105 }, // blimp_enemy_explode_0010
    {  4,  877, 1638,  285,  197,  -120,  -103 }, // blimp_enemy_explode_0011
    {  3, 1245, 1117,  294,  195,  -118,  -101 }, // blimp_enemy_explode_0012
    {  4, 1332, 1086,  261,  193,  -105,  -101 }, // blimp_enemy_explode_0013
    {  4,  877, 1837,  260,  199,  -100,  -108 }, // blimp_enemy_explode_0014
    {  4,  877, 1837,  260,  199,  -100,  -108 }, // blimp_enemy_explode_0014
    {  2, 1156, 1631,   44,   32,   -21,   -13 }, // blimp_enemy_bullet_a_0001_0
    {  2, 1995,  529,   34,   34,   -16,   -15 }, // blimp_enemy_bullet_a_0002
    {  2, 2008,  171,   29,   39,   -12,   -20 }, // blimp_enemy_bullet_a_0003
    {  2,  165, 2011,   35,   34,   -13,   -18 }, // blimp_enemy_bullet_a_0004
    {  2, 1458,  399,   40,   28,   -15,   -14 }, // blimp_enemy_bullet_a_0005
    {  2, 1202, 1631,   35,   32,   -13,   -16 }, // blimp_enemy_bullet_a_0006
    {  2,  538, 2000,   32,   40,   -11,   -23 }, // blimp_enemy_bullet_a_0007
    {  2, 1998, 1815,   35,   33,   -15,   -17 }, // blimp_enemy_bullet_a_0008
    {  1, 1382, 1819,   35,   47,   -18,   -21 }, // blimp_enemy_bullet_b_0001
    {  2,  343, 2001,   39,   37,   -17,   -14 }, // blimp_enemy_bullet_b_0002
    {  2, 1998, 1424,   38,   38,   -16,   -17 }, // blimp_enemy_bullet_b_0003
    {  2, 1766, 2001,   29,   45,   -12,   -21 }, // blimp_enemy_bullet_b_0004
    {  2, 2005,  336,   40,   40,   -21,   -18 }, // blimp_enemy_bullet_b_0005
    {  2, 1418, 1863,   40,   38,   -21,   -18 }, // blimp_enemy_bullet_b_0006
    {  2, 2003, 1204,   43,   36,   -21,   -14 }, // blimp_enemy_bullet_c_0001
    {  2, 1460, 1863,   40,   38,   -18,   -15 }, // blimp_enemy_bullet_c_0002
    {  2, 1998, 1504,   37,   38,   -15,   -18 }, // blimp_enemy_bullet_c_0003
    {  2, 1998, 1584,   37,   36,   -13,   -16 }, // blimp_enemy_bullet_c_0004
    {  2, 2008,  212,   38,   34,   -15,   -13 }, // blimp_enemy_bullet_c_0005
    {  2,   49, 2011,   39,   34,   -16,   -13 }, // blimp_enemy_bullet_c_0006
    {  2,  261, 2001,   39,   39,   -19,   -17 }, // blimp_enemy_bullet_c_0007_0
    {  2, 1998, 1544,   33,   38,   -16,   -16 }, // blimp_enemy_bullet_c_0008
    {  2, 2008,    2,   38,   42,   -19,   -21 }, // blimp_enemy_bullet_c_0009
    {  2,  128, 2011,   35,   35,   -16,   -18 }, // blimp_enemy_bullet_c_0010
    {  0, 1991, 1859,   49,   61,   -25,   -29 }, // blimp_enemy_bullet_pinkA_0001_0
    {  1, 1596,  317,   57,   50,   -27,   -23 }, // blimp_enemy_bullet_pinkA_0002
    {  1, 1596,  154,   58,   56,   -25,   -28 }, // blimp_enemy_bullet_pinkA_0003
    {  1, 1492, 1959,   49,   61,   -20,   -31 }, // blimp_enemy_bullet_pinkA_0004
    {  1, 1596,  212,   58,   55,   -28,   -26 }, // blimp_enemy_bullet_pinkA_0005
    {  1, 1985,  488,   60,   54,   -31,   -28 }, // blimp_enemy_bullet_pinkA_0006
    {  1, 1596,  480,   54,   49,   -29,   -20 }, // blimp_enemy_bullet_pinkB_0001
    {  2, 1995,  425,   50,   52,   -26,   -23 }, // blimp_enemy_bullet_pinkB_0002
    {  1, 1596,  422,   46,   56,   -23,   -27 }, // blimp_enemy_bullet_pinkB_0003
    {  1, 1985,  544,   53,   51,   -24,   -25 }, // blimp_enemy_bullet_pinkB_0004
    {  1, 1596,  269,   58,   46,   -26,   -20 }, // blimp_enemy_bullet_pinkB_0005
    {  2, 1097, 1903,   53,   49,   -25,   -23 }, // blimp_enemy_bullet_pinkB_0006
    {  1, 2000, 1940,   46,   57,   -20,   -30 }, // blimp_enemy_bullet_pinkB_0007
    {  2, 1754, 1352,   52,   50,   -26,   -23 }, // blimp_enemy_bullet_pinkB_0008
    {  1,  508, 2028,   36,   15,   -28,    10 }, // blimp_ha_0001
    {  1, 1960, 1305,   72,   30,   -49,    -1 }, // blimp_ha_0002
    {  1, 1869,  640,   84,   35,   -48,    -7 }, // blimp_ha_0003
    {  0, 1149, 1984,  114,   47,   -57,   -16 }, // blimp_ha_0004
    {  0,  869, 1984,  140,   58,   -70,   -23 }, // blimp_ha_0005
    {  0,  715, 1984,  152,   62,   -75,   -29 }, // blimp_ha_0006
    {  5,  648,  173,  164,   68,   -77,   -34 }, // blimp_ha_0007
    {  1,    2, 1980,  159,   66,   -79,   -39 }, // blimp_ha_0008
    {  2, 1184, 1352,  162,   67,   -80,   -46 }, // blimp_ha_0009
    {  4, 1443,  333,  169,   71,   -81,   -39 }, // blimp_ha_0010
    {  2,  750, 1977,  172,   69,   -83,   -29 }, // blimp_ha_0011
    {  2,  750, 1903,  172,   72,   -83,   -25 }, // blimp_ha_0012
    {  4, 1443,  261,  171,   70,   -82,   -29 }, // blimp_ha_0013
    {  1, 1985,    2,   59,  435,   -30,  -265 }, // tornado_intro_0001
    {  1, 1960,  640,   66,  438,   -29,  -267 }, // tornado_intro_0002
    {  1, 1425, 1436,  110,  521,   -93,  -271 }, // tornado_intro_0003
    {  1, 1885, 1341,  157,  542,  -130,  -262 }, // tornado_intro_0004
    {  2, 1808, 1352,  188,  550,  -100,  -264 }, // tornado_intro_0005
    {  1, 1761, 1341,  122,  597,   -34,  -291 }, // tornado_intro_0006
    {  1, 1544,  689,  210,  682,  -120,  -331 }, // tornado_intro_0007
    {  1, 1656,    2,  211,  685,  -153,  -342 }, // tornado_intro_0008
    {  1, 1544, 1373,  215,  669,  -150,  -349 }, // tornado_intro_0009
    {  0, 1855, 1151,  171,  643,   -96,  -326 }, // tornado_intro_0010
    {  1, 1869,    2,  114,  636,   -29,  -319 }, // tornado_intro_0011
    {  1, 1756,  689,  202,  650,  -137,  -329 }, // tornado_intro_0012
    {  3,    2, 1268,  242,  591,  -133,  -292 }, // tornado_intro_0013
    {  3, 1755,  203,  261,  592,  -132,  -296 }, // tornado_intro_0014
    {  3, 1300,  616,  275,  499,  -126,  -290 }, // tornado_intro_0015
    {  3, 1577,  797,  249,  493,  -124,  -368 }, // tornado_intro_0016
    {  3,  599, 1292,  227,  451,  -105,  -326 }, // tornado_intro_0017
    {  4,  749,  685,  241,  330,  -106,  -205 }, // tornado_intro_0018
    {  4,  784,    2,  259,  334,  -123,  -204 }, // tornado_attack_0001
    {  4,  889,  338,  247,  329,  -112,  -205 }, // tornado_attack_0002
    {  4,  779, 1017,  252,  319,  -110,  -202 }, // tornado_attack_0003
    {  4,  992,  669,  260,  317,  -108,  -194 }, // tornado_attack_0004
    {  4,  556, 1388,  274,  321,  -108,  -194 }, // tornado_attack_0005
    {  4, 1045,    2,  266,  326,  -102,  -199 }, // tornado_attack_0006
    {  4,  533, 1052,  244,  334,   -99,  -201 }, // tornado_attack_0007
    {  4,  274, 1343,  257,  338,  -114,  -205 }, // tornado_attack_0008
    {  4,  274, 1683,  280,  337,  -145,  -208 }, // tornado_attack_0009
    {  4,  641,  346,  246,  337,  -110,  -211 }, // tornado_attack_0010
    {  4,    2, 1716,  260,  330,  -104,  -212 }, // tornado_attack_0011
    {  4,  150, 1008,  344,  333,  -182,  -211 }, // tornado_attack_0012
    {  4,    2, 1368,  270,  346,   -92,  -221 }, // tornado_attack_0013
    {  4,  378,  369,  261,  342,   -93,  -223 }, // tornado_attack_0014
    {  4,  523,    2,  259,  342,  -101,  -218 }, // tornado_attack_0015
    {  4,  496,  713,  251,  337,  -106,  -211 }, // tornado_attack_0016
    { 21, 1929, 1172,   84,   84,   -42,   -42 }, // sagg_star_0001
    { 21, 1956,  736,   84,   86,   -41,   -41 }, // sagg_star_0002
    { 22, 1937,  561,   84,   84,   -43,   -42 }, // sagg_star_0003
    { 22, 1937,  647,   83,   84,   -43,   -41 }, // sagg_star_0004
    { 21, 1956,  824,   83,   86,   -42,   -42 }, // sagg_star_0005
    { 21, 1929, 1085,   78,   85,   -39,   -43 }, // sagg_star_0006
    { 21, 1956,  998,   81,   85,   -40,   -43 }, // sagg_star_0007
    { 22, 1888,  733,   82,   84,   -40,   -42 }, // sagg_star_0008
    { 21, 1956,  650,   87,   84,   -46,   -41 }, // sagg_star_0009
    { 21, 1956,  912,   85,   84,   -44,   -42 }, // sagg_star_0010
    { 22, 1937,  819,   84,   82,   -42,   -40 }, // sagg_star_0011
    { 22, 1937,  903,   83,   82,   -39,   -40 }, // sagg_star_0012
    { 22, 1937,  987,   81,   83,   -39,   -41 }, // sagg_star_0013
    { 22, 1888,    2,  151,  167,   -75,   -84 }, // sagg_star_death_0001
    { 22,    2, 1821,  224,  215,  -109,  -118 }, // sagg_star_death_0002
    { 22, 1695,  833,  240,  231,  -119,  -125 }, // sagg_star_death_0003
    { 21, 1791, 1541,  246,  238,  -120,  -128 }, // sagg_star_death_0004
    { 21, 1791, 1293,  254,  246,  -123,  -133 }, // sagg_star_death_0005
    { 22, 1712,  588,  174,  185,   -84,   -89 }, // sagg_star_death_0006
    { 21, 1788, 1781,  184,  199,   -92,   -94 }, // sagg_star_death_0007
    { 22,  228, 1821,  187,  201,   -92,   -94 }, // sagg_star_death_0008
    { 21,  648, 1380,  192,  206,   -91,   -97 }, // sagg_star_death_0009
    { 21,  452, 1380,  194,  206,   -93,   -96 }, // sagg_star_death_0010
    { 22, 1761,    2,  125,  125,   -56,   -61 }, // sagg_star_death_0011
    { 22, 1872,  435,  126,  124,   -56,   -59 }, // sagg_star_death_0012
    { 22, 1741,  337,  129,  125,   -54,   -61 }, // sagg_star_death_0013
    { 22, 1888,  305,  129,  128,   -55,   -63 }, // sagg_star_death_0014
    { 22, 1888,  171,  133,  132,   -55,   -65 }, // sagg_star_death_0015
    { 22, 1888,  171,  133,  132,   -55,   -65 }, // sagg_star_death_0015
    { 21,  423, 1993,  408,   31,  -205,   -13 }, // sagg_arrow_0001
    { 21,  422, 1939,  414,   30,  -208,   -11 }, // sagg_arrow_0002
    { 21, 1241, 1993,  401,   31,  -205,   -11 }, // sagg_arrow_0003
    { 21, 1644, 1982,  390,   58,  -205,   -33 }, // sagg_arrow_0004
    { 21,  452, 1308,  420,   70,  -207,   -30 }, // sagg_arrow_0005
    { 21,    2, 1993,  419,   36,  -208,   -17 }, // sagg_arrow_0006
    { 21,  833, 1993,  406,   28,  -204,   -13 }, // sagg_arrow_0007
    { 21,    2, 1939,  418,   39,  -208,   -17 }, // sagg_arrow_0008
    { 18, 2017,    2,   26,  122,   -24,  -605 }, // orb_attack_intro_0001
    { 18, 1997, 1094,   38,  189,   -31,  -466 }, // orb_attack_intro_0002
    { 19, 1647,  539,   67,  184,   -39,  -246 }, // orb_attack_intro_0003
    { 19, 1367, 1606,  106,  153,   -62,  -110 }, // orb_attack_intro_0004
    { 20,  544, 1863,  133,  129,   -73,   -59 }, // orb_attack_intro_0005
    { 20,  139, 1869,  135,  131,   -73,   -63 }, // orb_attack_intro_0006
    { 19, 1505, 1894,  124,  138,   -68,   -79 }, // orb_attack_intro_0007
    { 20,  408, 1864,  134,  125,   -72,   -74 }, // orb_attack_loop_0001
    { 20, 1885,  796,  136,  136,   -74,   -77 }, // orb_attack_loop_0002
    { 20,  268, 1728,  122,  135,   -66,   -80 }, // orb_attack_loop_0003
    { 20,  133, 1732,  133,  135,   -73,   -80 }, // orb_attack_loop_0004
    { 19, 1505, 1787,   91,  104,   -42,   -66 }, // orb_attack_leave_0001
    { 19,    2, 1714,  285,  330,  -135,  -188 }, // orb_attack_leave_0002
    { 19, 1149, 1319,  220,  226,  -109,  -122 }, // orb_attack_leave_0003
    { 19,  529, 1713,  234,  235,  -120,  -128 }, // orb_attack_leave_0004
    { 19, 1149, 1547,  216,  222,  -105,  -126 }, // orb_attack_leave_0005
    { 19, 1096, 1771,  206,  205,  -103,  -115 }, // orb_attack_leave_0006
    { 19, 1304, 1771,  199,  197,   -97,  -107 }, // orb_attack_leave_0007
    { 19, 1304, 1771,  199,  197,   -97,  -107 }, // orb_attack_leave_0007
    { 19, 1627, 1605,  173,  180,   -86,   -88 }, // orb_large_fx_0001
    { 19,  899, 1658,  195,  216,   -97,  -115 }, // orb_large_fx_0002
    { 19, 1149, 1088,  229,  229,  -113,  -113 }, // orb_large_fx_0003
    { 19,  289, 1714,  238,  241,  -119,  -116 }, // orb_large_fx_0004
    { 18,  678,   81,   46,   28,   -10,   -11 }, // orb_bullet_stream_0001
    { 18,  569,   81,  107,   32,    17,   -10 }, // orb_bullet_stream_0002
    { 18,  531, 2002,  154,   37,   153,   -14 }, // orb_bullet_stream_0003
    { 18,    2, 2004,  527,   36,     5,   -15 }, // orb_bullet_stream_0004
    { 18,    2,   39,  725,   40,    68,   -17 }, // orb_bullet_stream_0005
    { 18,  877,   37,  842,   39,   198,   -16 }, // orb_bullet_stream_0006
    { 18,    2,    2,  873,   35,   230,   -15 }, // orb_bullet_stream_0007
    { 18,  729,   78,  694,   36,   255,   -16 }, // orb_bullet_stream_0008
    { 18,  877,    2,  846,   33,   270,   -16 }, // orb_bullet_stream_0009
    { 18,  877,    2,  846,   33,   270,   -16 }, // orb_bullet_stream_0009
    { 25, 1963, 1975,   63,   62,   -32,  -358 }, // blimp_moon_ufo_beam_0001
    { 26, 1984,   53,   58,   58,   -29,  -356 }, // blimp_moon_ufo_beam_0002
    { 23, 1788, 1407,   52,   53,   -27,  -353 }, // blimp_moon_ufo_beam_0003
    { 24, 1647, 1925,   65,  116,   -34,  -360 }, // blimp_moon_ufo_beam_0004
    { 24, 1854, 1834,   66,  194,   -33,  -356 }, // blimp_moon_ufo_beam_0005
    { 24, 1854, 1486,   74,  346,   -34,  -352 }, // blimp_moon_ufo_beam_0006
    { 27, 1965, 1295,   74,  597,   -34,  -360 }, // blimp_moon_ufo_beam_0007
    { 28, 1963,    2,   82,  715,   -36,  -355 }, // blimp_moon_ufo_beam_0008
    { 24, 1942,    2,   65,  723,   -29,  -350 }, // blimp_moon_ufo_beam_0009
    { 27,  910,  286,  111,  727,   -52,  -361 }, // blimp_moon_ufo_beam_0010
    { 28, 1808,  737,  138,  732,   -69,  -364 }, // blimp_moon_ufo_beam_0011
    { 24, 1788,    2,  152,  744,   -76,  -372 }, // blimp_moon_ufo_beam_0012
    { 28, 1808,    2,  153,  733,   -77,  -362 }, // blimp_moon_ufo_beam_0013
    { 23, 1842, 1022,  153,  749,   -77,  -377 }, // blimp_moon_ufo_beam_0014
    { 27, 1810,  803,  153,  735,   -79,  -358 }, // blimp_moon_ufo_beam_0015
    { 24, 1788,  748,  151,  736,   -76,  -368 }, // blimp_moon_ufo_beam_0016
    { 29, 1719,    2,  112,  723,   -59,  -351 }, // blimp_moon_ufo_beam_0017
    { 24, 1942,  727,   71,  722,   -35,  -348 }, // blimp_moon_ufo_beam_0018
    { 27, 1983,    2,   63,  667,   -31,  -300 }, // blimp_moon_ufo_beam_0019
    { 27, 1983,  671,   60,  622,   -32,  -288 }, // blimp_moon_ufo_beam_0020
    { 24, 1941, 1451,   58,  593,   -32,  -282 }, // blimp_moon_ufo_beam_0021
    { 24, 1787, 1486,   65,  540,   -30,  -244 }, // blimp_moon_ufo_beam_0022
    { 23, 1788, 1199,   52,  206,   -29,    84 }, // blimp_moon_ufo_beam_0023
    { 23, 1997, 1022,   48,   48,   -28,   240 }, // blimp_moon_ufo_beam_0024
    { 24,  826, 1925,  204,   67,  -105,   -33 }, // blimp_moon_ufo_0001
    { 25, 1623,  883,  202,   69,  -104,   -35 }, // blimp_moon_ufo_0002
    { 23, 1245, 1974,  204,   71,  -106,   -35 }, // blimp_moon_ufo_0003
    { 23,  625, 1974,  205,   71,  -106,   -36 }, // blimp_moon_ufo_0004
    { 25, 1827,  880,  201,   73,  -103,   -37 }, // blimp_moon_ufo_0005
    { 25, 1348, 1975,  203,   70,  -106,   -36 }, // blimp_moon_ufo_0006
    { 24,  208, 1925,  204,   73,  -106,   -37 }, // blimp_moon_ufo_0007
    { 23, 1451, 1974,  204,   71,  -106,   -36 }, // blimp_moon_ufo_0008
    { 23,  210, 1974,  206,   70,  -105,   -35 }, // blimp_moon_ufo_0009
    { 23,  832, 1974,  205,   70,  -107,   -36 }, // blimp_moon_ufo_0010
    { 25, 1553, 1975,  203,   70,  -105,   -35 }, // blimp_moon_ufo_0011
    { 25, 1758, 1975,  203,   70,  -104,   -35 }, // blimp_moon_ufo_0012
    { 24, 1237, 1925,  203,   72,  -106,   -37 }, // blimp_moon_ufo_0013
    { 26,    2, 1952,  201,   72,  -105,   -37 }, // blimp_moon_ufo_0014
    { 23, 1039, 1974,  204,   72,  -106,   -38 }, // blimp_moon_ufo_0015
    { 26,  611, 1952,  201,   69,  -102,   -36 }, // blimp_moon_ufo_0016
    { 27,  910,  286,  111,  727,   -52,  -361 }, // blimp_moon_ufo_beam_0010
    { 28, 1808,  737,  138,  732,   -69,  -364 }, // blimp_moon_ufo_beam_0011
    { 24, 1788,    2,  152,  744,   -76,  -372 }, // blimp_moon_ufo_beam_0012
    { 28, 1808,    2,  153,  733,   -77,  -362 }, // blimp_moon_ufo_beam_0013
    { 23, 1842, 1022,  153,  749,   -77,  -377 }, // blimp_moon_ufo_beam_0014
    { 27, 1810,  803,  153,  735,   -79,  -358 }, // blimp_moon_ufo_beam_0015
    { 24, 1788,  748,  151,  736,   -76,  -368 }, // blimp_moon_ufo_beam_0016
    { 29, 1719,    2,  112,  723,   -59,  -351 }, // blimp_moon_ufo_beam_0017
    { 24, 1942,  727,   71,  722,   -35,  -348 }, // blimp_moon_ufo_beam_0018
    { 27, 1983,    2,   63,  667,   -31,  -300 }, // blimp_moon_ufo_beam_0019
    { 27, 1983,  671,   60,  622,   -32,  -288 }, // blimp_moon_ufo_beam_0020
    { 24, 1941, 1451,   58,  593,   -32,  -282 }, // blimp_moon_ufo_beam_0021
    { 24, 1787, 1486,   65,  540,   -30,  -244 }, // blimp_moon_ufo_beam_0022
    { 23, 1788, 1199,   52,  206,   -29,    84 }, // blimp_moon_ufo_beam_0023
    { 23, 1997, 1022,   48,   48,   -28,   240 }, // blimp_moon_ufo_beam_0024
    { 25, 1963, 1975,   63,   62,   -32,  -358 }, // blimp_moon_ufo_beam_0001
    { 26, 1984,   53,   58,   58,   -29,  -356 }, // blimp_moon_ufo_beam_0002
    { 23, 1788, 1407,   52,   53,   -27,  -353 }, // blimp_moon_ufo_beam_0003
    { 24, 1647, 1925,   65,  116,   -34,  -360 }, // blimp_moon_ufo_beam_0004
    { 24, 1854, 1834,   66,  194,   -33,  -356 }, // blimp_moon_ufo_beam_0005
    { 24, 1854, 1486,   74,  346,   -34,  -352 }, // blimp_moon_ufo_beam_0006
    { 27, 1965, 1295,   74,  597,   -34,  -360 }, // blimp_moon_ufo_beam_0007
    { 28, 1963,    2,   82,  715,   -36,  -355 }, // blimp_moon_ufo_beam_0008
    { 24, 1942,    2,   65,  723,   -29,  -350 }, // blimp_moon_ufo_beam_0009
    { 25, 1827,  810,  202,   68,  -103,   -33 }, // bronze_blimp_moon_ufo_0001
    { 26,  408, 1952,  201,   70,  -103,   -35 }, // bronze_blimp_moon_ufo_0002
    { 25, 1419,  885,  202,   72,  -104,   -35 }, // bronze_blimp_moon_ufo_0003
    { 23,  418, 1974,  205,   72,  -105,   -36 }, // bronze_blimp_moon_ufo_0004
    { 26,  814, 1952,  200,   73,  -102,   -37 }, // bronze_blimp_moon_ufo_0005
    { 26,  205, 1952,  201,   71,  -104,   -36 }, // bronze_blimp_moon_ufo_0006
    { 24,    2, 1925,  204,   74,  -105,   -37 }, // bronze_blimp_moon_ufo_0007
    { 25, 1623,  810,  202,   71,  -104,   -36 }, // bronze_blimp_moon_ufo_0008
    { 23,    2, 1974,  206,   71,  -103,   -35 }, // bronze_blimp_moon_ufo_0009
    { 24,  414, 1925,  204,   71,  -105,   -36 }, // bronze_blimp_moon_ufo_0010
    { 24, 1442, 1925,  203,   71,  -103,   -35 }, // bronze_blimp_moon_ufo_0011
    { 24,  620, 1925,  204,   71,  -104,   -35 }, // bronze_blimp_moon_ufo_0012
    { 24, 1032, 1925,  203,   75,  -104,   -37 }, // bronze_blimp_moon_ufo_0013
    { 26, 1016, 1952,  200,   73,  -103,   -37 }, // bronze_blimp_moon_ufo_0014
    { 25, 1419,  810,  202,   73,  -104,   -38 }, // bronze_blimp_moon_ufo_0015
    { 26, 1157, 1375,  200,   70,  -101,   -36 }, // bronze_blimp_moon_ufo_0016
    { 27, 1708, 1854,   97,  100,   -93,   -53 }, // blimp_star_a_0001
    { 27, 1354, 1854,   89,  101,   -90,   -54 }, // blimp_star_a_0002
    { 27, 1114, 1854,   72,  102,   -84,   -54 }, // blimp_star_a_0003
    { 27, 1536, 1854,   85,  101,   -89,   -53 }, // blimp_star_a_0004
    { 28, 1948,  941,   97,   98,   -92,   -53 }, // blimp_star_a_0005
    { 27, 1623, 1854,   83,  101,   -88,   -53 }, // blimp_star_a_0006
    { 27,  757, 1860,   73,  106,   -81,   -55 }, // blimp_star_a_0007
    { 27,  937, 1854,   88,  103,   -90,   -54 }, // blimp_star_a_0008
    { 26, 1790, 1375,   98,  103,   -93,   -55 }, // blimp_star_a_0009
    { 27, 1262, 1854,   90,  101,   -89,   -54 }, // blimp_star_a_0010
    { 27, 1188, 1854,   72,  102,   -84,   -54 }, // blimp_star_a_0011
    { 27, 1027, 1854,   85,  102,   -88,   -55 }, // blimp_star_a_0012
    { 28, 1948,  737,   96,  100,   -92,   -54 }, // blimp_star_a_0013
    { 28, 1948,  839,   79,  100,   -85,   -52 }, // blimp_star_a_0014
    { 24, 1714, 1925,   71,  104,   -80,   -55 }, // blimp_star_a_0015
    { 27, 1445, 1854,   89,  101,   -90,   -54 }, // blimp_star_a_0016
    { 26, 1896, 1897,  110,  108,  -100,   -58 }, // blimp_star_b_0001
    { 26, 1330, 1897,  113,  113,  -103,   -58 }, // blimp_star_b_0002
    { 26, 1559, 1897,  111,  112,  -103,   -54 }, // blimp_star_b_0003
    { 26, 1784, 1897,  110,  110,   -98,   -60 }, // blimp_star_b_0004
    { 26, 1672, 1897,  110,  111,  -101,   -57 }, // blimp_star_b_0005
    { 26, 1218, 1897,  110,  114,  -102,   -54 }, // blimp_star_b_0006
    { 26, 1445, 1897,  112,  112,  -101,   -56 }, // blimp_star_b_0007
    { 27,  540, 1860,  107,  107,   -99,   -53 }, // blimp_star_c_0001
    { 27,  323, 1860,  108,  105,  -100,   -49 }, // blimp_star_c_0002
    { 27,  433, 1860,  105,  108,   -97,   -54 }, // blimp_star_c_0003
    { 27,  649, 1860,  106,  107,  -100,   -54 }, // blimp_star_c_0004
    { 27, 1935, 1894,  110,  106,  -101,   -52 }, // blimp_star_c_0005
    { 26, 1684, 1375,  104,   99,   -93,   -48 }, // blimp_star_c_0006
    { 26, 1359, 1375,  109,  103,   -98,   -50 }, // blimp_star_c_0007
    { 26, 1470, 1375,  106,  103,   -97,   -48 }, // blimp_star_c_0008
    { 27,  106, 1860,  107,  108,   -98,   -54 }, // blimp_star_c_0009
    { 27,  215, 1860,  106,  108,   -98,   -56 }, // blimp_star_c_0010
    { 27,    2, 1860,  102,  109,   -98,   -53 }, // blimp_star_c_0011
    { 27,  832, 1860,  103,  105,   -97,   -46 }, // blimp_star_c_0012
    { 26, 1578, 1375,  104,  104,   -97,   -49 }, // blimp_star_c_0013
    { 28, 1948, 1041,   93,   97,   -40,   -52 }, // blimp_dash_fx_explode_0001
    { 26, 1896,  930,  143,  153,   -65,   -83 }, // blimp_dash_fx_explode_0002
    { 29, 1833,  362,  205,  207,   -98,  -107 }, // blimp_dash_fx_explode_0003
    { 35, 1802, 1268,  230,  232,  -109,  -121 }, // blimp_dash_fx_explode_0004
    { 27, 1305,  803,  256,  260,  -122,  -133 }, // blimp_dash_fx_explode_0005
    { 29,  630, 1107,  266,  268,  -125,  -138 }, // blimp_dash_fx_explode_0006
    { 36, 1550,  302,  275,  278,  -129,  -142 }, // blimp_dash_fx_explode_0007
    { 30,  345, 1617,  284,  288,  -133,  -147 }, // blimp_dash_fx_explode_0008
    { 35, 1526,  962,  292,  304,  -136,  -156 }, // blimp_dash_fx_explode_0009
    { 33, 1625, 1613,  299,  319,  -140,  -163 }, // blimp_dash_fx_explode_0010
    { 35, 1187, 1540,  311,  307,  -145,  -146 }, // blimp_dash_fx_explode_0011
    { 35, 1555,  652,  316,  308,  -148,  -146 }, // blimp_dash_fx_explode_0012
    { 33,  747, 1593,  337,  269,  -151,  -129 }, // blimp_dash_fx_explode_0013
    { 26, 1555,  763,  339,  288,  -153,  -138 }, // blimp_dash_fx_explode_0014
    { 26, 1208,  763,  345,  294,  -154,  -140 }, // blimp_dash_fx_explode_0015
    { 26, 1208,  763,  345,  294,  -154,  -140 }, // blimp_dash_fx_explode_0015
    { 23, 2029,  819,   14,   14,    -7,    -6 }, // orb_small_fx_0001
    { 23, 1902, 2024,   20,   19,   -10,    -8 }, // orb_small_fx_0002
    { 23, 1657, 2015,   26,   28,   -14,   -14 }, // orb_small_fx_0003
    { 23, 2010, 1280,   32,   34,   -17,   -15 }, // orb_small_fx_0004
    { 23, 2010, 1240,   33,   38,   -17,   -20 }, // orb_small_fx_0005
    { 23, 2010, 1156,   34,   40,   -17,   -20 }, // orb_small_fx_0006
    { 23, 2010, 1198,   34,   40,   -17,   -20 }, // orb_small_fx_0007
    { 23, 2010, 1110,   31,   44,   -14,   -23 }, // orb_small_fx_0008
    { 26, 1984,    2,   61,   49,   -22,   -26 }, // blimp_star_fx_0001
    { 24,  826, 1994,   70,   49,   -19,   -24 }, // blimp_star_fx_0002
    { 24,  898, 1994,   67,   49,   -10,   -24 }, // blimp_star_fx_0003
    { 24,  967, 1994,   63,   46,     4,   -25 }, // blimp_star_fx_0004
    { 24, 1032, 2002,   60,   44,    14,   -24 }, // blimp_star_fx_0005
    { 23, 1657, 1974,  103,   39,   -23,   -21 }, // blimp_star_fx_0006
    { 23, 1997, 1072,   46,   36,   -24,   -18 }, // blimp_star_fx_0007
    { 24, 1094, 2002,   58,   39,   -25,   -18 }, // blimp_star_fx_0008
    {  2, 1500,  399,   28,   28,   -12,   -13 }, // blimp_enemy_bullet_fx_b_0001
    {  2, 1239, 1631,   33,   29,   -15,   -14 }, // blimp_enemy_bullet_fx_b_0002
    {  2,   90, 2011,   36,   33,   -18,   -17 }, // blimp_enemy_bullet_fx_b_0003
    {  2,  302, 2001,   39,   38,   -19,   -20 }, // blimp_enemy_bullet_fx_b_0004
    {  2, 1043, 2002,   39,   40,   -19,   -20 }, // blimp_enemy_bullet_fx_b_0005
    {  1, 1382, 1915,   41,   42,   -20,   -21 }, // blimp_enemy_bullet_fx_b_0006
    {  2,  401, 2000,   45,   46,   -23,   -24 }, // blimp_enemy_bullet_fx_b_0007
    {  2,  448, 2000,   44,   46,   -22,   -23 }, // blimp_enemy_bullet_fx_b_0008
    {  2, 2003, 1076,   43,   41,   -21,   -20 }, // blimp_enemy_bullet_fx_b_0009
    {  2, 1411, 2002,   45,   44,   -23,   -22 }, // blimp_enemy_bullet_fx_b_0010
    {  2, 1736, 1863,   46,   38,   -24,   -23 }, // blimp_enemy_bullet_fx_b_0011
    {  2, 1687, 1863,   47,   38,   -25,   -23 }, // blimp_enemy_bullet_fx_b_0012
    {  1, 1985,  597,   47,   40,   -24,   -24 }, // blimp_enemy_bullet_fx_b_0013
    {  2, 2005,  378,   40,   40,   -16,   -24 }, // blimp_enemy_bullet_fx_b_0014
    {  2, 2005,  378,   40,   40,   -16,   -24 }, // blimp_enemy_bullet_fx_b_0014
    {  1, 1236, 2021,   27,   25,   -15,   -17 }, // blimp_enemy_bullet_fx_c_0001
    {  2, 1407, 1631,   30,   29,   -17,   -18 }, // blimp_enemy_bullet_fx_c_0002
    {  2, 1274, 1631,   32,   31,   -19,   -20 }, // blimp_enemy_bullet_fx_c_0003
    {  2, 1998, 1777,   34,   36,   -17,   -22 }, // blimp_enemy_bullet_fx_c_0004
    {  2, 1084, 2002,   39,   40,   -22,   -23 }, // blimp_enemy_bullet_fx_c_0005
    {  1, 1382, 1868,   40,   45,   -23,   -28 }, // blimp_enemy_bullet_fx_c_0006
    {  2,  494, 2000,   42,   46,   -24,   -26 }, // blimp_enemy_bullet_fx_c_0007
    {  2, 1995,  479,   50,   48,   -28,   -28 }, // blimp_enemy_bullet_fx_c_0008
    {  1, 2000, 1999,   45,   47,   -27,   -27 }, // blimp_enemy_bullet_fx_c_0009
    {  1, 1382, 1770,   40,   47,   -26,   -26 }, // blimp_enemy_bullet_fx_c_0010
    {  2,  968, 2002,   31,   42,   -24,   -22 }, // blimp_enemy_bullet_fx_c_0011
    {  2,  968, 2002,   31,   42,   -24,   -22 }, // blimp_enemy_bullet_fx_c_0011
    {  2, 1530,  399,   28,   28,   -15,   -13 }, // blimp_enemy_bullet_fx_a_0001
    {  2, 1374, 1631,   31,   30,   -16,   -14 }, // blimp_enemy_bullet_fx_a_0002
    {  2, 1995,  601,   34,   33,   -19,   -15 }, // blimp_enemy_bullet_fx_a_0003
    {  2, 1998, 1622,   37,   36,   -21,   -18 }, // blimp_enemy_bullet_fx_a_0004
    {  2, 1332, 1863,   42,   38,   -22,   -19 }, // blimp_enemy_bullet_fx_a_0005
    {  2, 2003, 1162,   43,   40,   -23,   -19 }, // blimp_enemy_bullet_fx_a_0006
    {  2,  924, 2002,   42,   43,   -23,   -23 }, // blimp_enemy_bullet_fx_a_0007
    {  1, 1382, 1721,   41,   47,   -21,   -25 }, // blimp_enemy_bullet_fx_a_0008
    {  2, 2003,  926,   42,   52,   -22,   -28 }, // blimp_enemy_bullet_fx_a_0009
    {  2, 2003,  980,   43,   50,   -23,   -25 }, // blimp_enemy_bullet_fx_a_0010
    {  2, 1998, 1334,   44,   49,   -24,   -23 }, // blimp_enemy_bullet_fx_a_0011
    {  2,    2, 2011,   45,   35,   -24,   -21 }, // blimp_enemy_bullet_fx_a_0012
    {  2,    2, 2011,   45,   35,   -24,   -21 }, // blimp_enemy_bullet_fx_a_0012
    {  2, 1797, 2001,   39,   40,   -20,   -21 }, // b_sagg_star_trail_0001
    {  2, 2003, 1119,   43,   41,   -21,   -21 }, // b_sagg_star_trail_0002
    {  2, 2003, 1032,   43,   42,   -21,   -22 }, // b_sagg_star_trail_0003
    {  2, 2005,  249,   41,   42,   -22,   -22 }, // b_sagg_star_trail_0004
    {  2, 1097, 1954,   39,   37,   -20,   -19 }, // b_sagg_star_trail_0005
    {  2,  220, 2001,   39,   40,   -20,   -21 }, // b_sagg_star_trail_0006
    {  2, 1995,  565,   34,   34,   -19,   -18 }, // b_sagg_star_trail_0007
    {  2, 1998, 1850,   33,   35,   -18,   -19 }, // b_sagg_star_trail_0008
    {  2, 1308, 1631,   31,   32,   -16,   -18 }, // b_sagg_star_trail_0009
    {  2, 1560,  399,   27,   28,   -14,   -15 }, // b_sagg_star_trail_0010
    {  2, 1469, 1631,   26,   26,   -13,   -14 }, // b_sagg_star_trail_0011
    {  0, 2024, 1817,   22,   21,   -11,   -11 }, // b_sagg_star_trail_0012
    {  0, 2024, 1817,   22,   21,   -11,   -11 }, // b_sagg_star_trail_0012
    {  2, 1995,  636,   34,   33,   -17,   -17 }, // c_sagg_star_trail_0001
    {  2, 2008,   46,   37,   40,   -19,   -21 }, // c_sagg_star_trail_0002
    {  2, 2008,   46,   37,   40,   -19,   -21 }, // c_sagg_star_trail_0002
    {  2, 1376, 1863,   40,   39,   -20,   -20 }, // c_sagg_star_trail_0004
    {  2, 2008,  130,   38,   39,   -19,   -20 }, // c_sagg_star_trail_0005
    {  2, 2008,   88,   37,   40,   -18,   -20 }, // c_sagg_star_trail_0006
    {  2, 1998, 1699,   35,   37,   -18,   -20 }, // c_sagg_star_trail_0007
    {  2, 2005,  293,   39,   41,   -19,   -21 }, // c_sagg_star_trail_0008
    {  2, 1998, 1660,   36,   37,   -18,   -18 }, // c_sagg_star_trail_0009
    {  2, 1341, 1631,   31,   31,   -17,   -16 }, // c_sagg_star_trail_0010
    {  2, 1125, 1993,   25,   26,   -12,   -14 }, // c_sagg_star_trail_0011
    {  1, 1492, 2022,   23,   24,   -11,   -14 }, // c_sagg_star_trail_0012
    {  1, 1492, 2022,   23,   24,   -11,   -14 }, // c_sagg_star_trail_0012
    {  2, 1998, 1464,   38,   38,   -19,   -20 }, // a_sagg_star_trail_0001
    {  2, 1001, 2002,   40,   40,   -21,   -20 }, // a_sagg_star_trail_0002
    {  2, 2003, 1242,   42,   42,   -21,   -21 }, // a_sagg_star_trail_0003
    {  2, 2003, 1286,   42,   40,   -22,   -20 }, // a_sagg_star_trail_0004
    {  2, 1998, 1385,   39,   37,   -21,   -19 }, // a_sagg_star_trail_0005
    {  2, 1998, 1738,   35,   37,   -17,   -19 }, // a_sagg_star_trail_0006
    {  3, 1541, 1117,   32,   33,   -17,   -17 }, // a_sagg_star_trail_0007
    {  2, 1439, 1631,   28,   29,   -14,   -15 }, // a_sagg_star_trail_0008
    {  2, 1589,  399,   28,   27,   -14,   -13 }, // a_sagg_star_trail_0009
    {  1, 1265, 2021,   25,   25,   -13,   -13 }, // a_sagg_star_trail_0010
    {  1, 1292, 2021,   21,   22,   -12,   -12 }, // a_sagg_star_trail_0011
    {  1,  590, 2025,   22,   20,   -10,   -10 }, // a_sagg_star_trail_0012
    {  1,  590, 2025,   22,   20,   -10,   -10 }, // a_sagg_star_trail_0012
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1792,  813,  110,   97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    {  5, 1543,  932,  110,   95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    {  5, 1648, 1306,  108,   96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1680,  813,  110,  102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1414, 1104,  109,  100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1792,  912,  110,   96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1741, 1212,  109,   92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    {  5, 1712,  410,  112,   90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5, 1538, 1323,  108,   94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1856, 1624,  106,   91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1748, 1614,  106,   94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1902, 1112,  109,   97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    {  5, 1428, 1316,  108,   98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    {  5, 1870,  720,  111,   91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    {  5, 1757,  721,  111,   90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    {  5, 1904,  912,  110,   91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    {  5, 1845,  319,  112,   91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    {  5, 1278, 1535,  106,  101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    {  5, 1648, 1404,  107,  102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    {  5, 1504, 1628,  106,  101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    {  5, 1386, 1633,  106,  101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  5, 1378,  467,  125,  102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    {  5,  826,  906,  134,  143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    {  5,  474,  522,  132,  165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    {  5,  159,  421,  137,  199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    {  4, 1521, 1743,  142,  215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    {  4, 1657, 1513,  156,  215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    {  4, 1665, 1769,  159,  212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    {  5,    2,  212,  164,  207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    {  4, 1880, 1112,  163,  224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    {  5,  151,    2,  162,  207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    {  4, 1815, 1555,  160,  212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    {  5, 1061, 1580,  135,  133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    {  5,  417, 1184,  151,  140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    {  4, 1880,  882,  151,  228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    {  4, 1857, 1338,  159,  215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    {  4, 1826, 1769,  154,  212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    {  5,    2,  630,  154,  206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    {  5,    2,  421,  155,  207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    {  5,    2,  838,  151,  204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    {  5,    2,    2,  147,  208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    {  5,    2, 1044,  143,  204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    {  5,  158,  630,  142,  199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    {  4, 1657, 1296,  198,  215,   -98,  -122 }, // cuphead_plane_ex_0012
    {  3,  246, 1776,  345,  218,  -112,  -125 }, // cuphead_plane_ex_0013
    {  4,    2,  743,  361,  263,  -108,  -141 }, // cuphead_plane_ex_0014
    {  3,  996, 1704,  378,  311,  -110,  -161 }, // cuphead_plane_ex_0015
    {  3,  828,  999,  415,  338,  -107,  -176 }, // cuphead_plane_ex_0016
    {  3,  599, 1745,  395,  295,  -108,  -159 }, // cuphead_plane_ex_0017
    {  3, 1599, 1674,  377,  360,   -58,  -186 }, // cuphead_plane_ex_0018
    {  4,    2,  384,  374,  357,   -60,  -185 }, // cuphead_plane_ex_0019
    {  3, 1215, 1339,  382,  363,   -65,  -188 }, // cuphead_plane_ex_0020
    {  3,  828, 1339,  385,  359,   -66,  -183 }, // cuphead_plane_ex_0021
    {  3, 1577,  616,  174,  164,  -111,  -115 }, // cuphead_plane_parry_0010
    {  2, 1511, 1863,  174,  167,  -109,  -116 }, // cuphead_plane_parry_0011
    {  2, 1152, 1863,  178,  158,  -110,  -114 }, // cuphead_plane_parry_0012
    {  2, 1642,  249,  180,  165,  -112,  -116 }, // cuphead_plane_parry_0013
    {  5,  298,  402,  146,  171,   -72,  -115 }, // cuphead_plane_parry_0014
    {  5,  639,  653,  144,  149,   -68,  -115 }, // cuphead_plane_parry_0015
    {  5, 1400, 1525,  102,  106,   -77,   -71 }, // cuphead_plane_parry_0016
    {  6,  104,    2,  100,   97,   -77,   -64 }, // cuphead_plane_parry_0017
    {  5, 1910, 1917,  101,   89,   -71,   -62 }, // cuphead_plane_parry_0018
    {  1, 1382, 1959,  108,   87,   -66,   -65 }, // cuphead_plane_parry_0019
    {  5, 1630, 1120,  109,   94,   -69,   -67 }, // cuphead_plane_parry_0020
    {  5, 1894,    2,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    {  5, 1894,  110,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    {  5, 1595,  338,  115,  105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    {  5, 1791, 1010,  109,  104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    {  5, 1305,  895,  124,  108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    {  5, 1199,  784,  128,  109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1455,  805,  110,  103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5,  277, 1957,  105,   84,  -253,  -146 }, // cuphead_plane_intro_0001
    {  5, 1617, 1818,  102,   96,  -232,  -149 }, // cuphead_plane_intro_0002
    {  5, 1712, 1916,  102,   92,  -212,  -141 }, // cuphead_plane_intro_0003
    {  5, 1202, 1952,   94,   90,  -197,  -125 }, // cuphead_plane_intro_0004
    {  5,  965, 1439,   89,   90,  -179,  -113 }, // cuphead_plane_intro_0005
    {  6,   96,  203,   88,   97,  -161,  -107 }, // cuphead_plane_intro_0006
    {  5, 1816, 1910,   92,  102,  -143,  -100 }, // cuphead_plane_intro_0007
    {  5, 1300, 1944,  104,   95,  -128,   -86 }, // cuphead_plane_intro_0008
    {  5, 1202, 1638,  106,  101,  -104,   -82 }, // cuphead_plane_intro_0009
    {  5, 1431,  910,  110,   98,   -83,   -84 }, // cuphead_plane_intro_0010
    {  5, 1505,  446,  116,   96,   -67,   -91 }, // cuphead_plane_intro_0011
    {  5, 1329,  722,  124,  105,   -45,  -107 }, // cuphead_plane_intro_0012
    {  5, 1107, 1295,  131,  106,   -33,  -122 }, // cuphead_plane_intro_0013
    {  4, 1911,  286,  135,  103,   -14,  -137 }, // cuphead_plane_intro_0014
    {  5, 1347,  362,  126,  103,     1,  -158 }, // cuphead_plane_intro_0015
    {  5,  915, 1531,  140,  109,    20,  -178 }, // cuphead_plane_intro_0016
    {  5,  508,  831,  150,  119,    12,  -212 }, // cuphead_plane_intro_0017
    {  5, 1283,    2,  134,  123,     9,  -227 }, // cuphead_plane_intro_0018
    {  5, 1028, 1172,  131,  121,    -8,  -234 }, // cuphead_plane_intro_0019
    {  5, 1144,    2,  137,  125,   -30,  -246 }, // cuphead_plane_intro_0020
    {  5,  759,  243,  149,  131,   -57,  -254 }, // cuphead_plane_intro_0021
    {  2,  576, 1903,  172,  135,   -91,  -258 }, // cuphead_plane_intro_0022
    {  5,  295, 1039,  167,  143,  -110,  -263 }, // cuphead_plane_intro_0023
    {  5,  476,  175,  170,  146,  -126,  -265 }, // cuphead_plane_intro_0024
    {  5,  172, 1395,  155,  151,  -147,  -257 }, // cuphead_plane_intro_0025
    {  5,  660,  804,  142,  146,  -182,  -244 }, // cuphead_plane_intro_0026
    {  5,  817, 1100,  143,  139,  -200,  -214 }, // cuphead_plane_intro_0027
    {  5,  570, 1130,  147,  128,  -217,  -188 }, // cuphead_plane_intro_0028
    {  5, 1066, 1850,  134,  132,  -221,  -176 }, // cuphead_plane_intro_0029
    {  5,  962,  817,  133,  128,  -224,  -145 }, // cuphead_plane_intro_0030
    {  5, 1419,    2,  122,  123,  -207,  -130 }, // cuphead_plane_intro_0031
    {  5, 1732,  205,  112,  106,  -187,  -108 }, // cuphead_plane_intro_0032
    {  5, 1494, 1731,   96,  105,  -155,   -96 }, // cuphead_plane_intro_0033
    {  5, 1938,  412,  100,  110,  -133,   -89 }, // cuphead_plane_intro_0034
    {  5, 1863, 1516,   98,  106,  -117,   -84 }, // cuphead_plane_intro_0035
    {  5, 1748, 1710,  105,  101,  -108,   -75 }, // cuphead_plane_intro_0036
    {  5, 1661,    2,  115,   95,   -98,   -74 }, // cuphead_plane_intro_0037
    {  5, 1496,  127,  117,   94,   -86,   -76 }, // cuphead_plane_intro_0038
    {  5, 1867, 1306,  107,   99,   -75,   -73 }, // cuphead_plane_intro_0039
    {  5, 1904,  813,  110,   97,   -73,   -71 }, // cuphead_plane_intro_0040
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  6,    2,    2,  100,   99,  -230,  -148 }, // mugman_plane_intro_0002
    {  5, 1721, 1813,  102,   95,  -211,  -140 }, // mugman_plane_intro_0003
    {  6,    2,  302,   93,   91,  -196,  -122 }, // mugman_plane_intro_0004
    {  6,    2,  204,   88,   91,  -178,  -110 }, // mugman_plane_intro_0005
    {  6,  104,  101,   87,  100,  -160,  -106 }, // mugman_plane_intro_0006
    {  6,    2,  103,   92,   99,  -142,   -93 }, // mugman_plane_intro_0007
    {  5, 1406, 1841,  104,   92,  -127,   -81 }, // mugman_plane_intro_0008
    {  5, 1612, 1711,  105,  100,  -103,   -77 }, // mugman_plane_intro_0009
    {  5, 1904, 1005,  109,  105,   -82,   -87 }, // mugman_plane_intro_0010
    {  5, 1849,  525,  111,   98,   -62,   -89 }, // mugman_plane_intro_0011
    {  5, 1543,    2,  116,  103,   -37,  -101 }, // mugman_plane_intro_0012
    {  5, 1405,  571,  124,  103,   -26,  -115 }, // mugman_plane_intro_0013
    {  5, 1275,  619,  128,  101,    -7,  -131 }, // mugman_plane_intro_0014
    {  5, 1370,  230,  123,  106,     4,  -157 }, // mugman_plane_intro_0015
    {  5,  920, 1642,  139,  109,    21,  -174 }, // mugman_plane_intro_0016
    {  5,  814,  100,  149,  120,    13,  -209 }, // mugman_plane_intro_0017
    {  5, 1038,  663,  133,  123,    10,  -224 }, // mugman_plane_intro_0018
    {  5, 1161, 1079,  128,  122,    -7,  -231 }, // mugman_plane_intro_0019
    {  5, 1074,  392,  136,  124,   -29,  -243 }, // mugman_plane_intro_0020
    {  5,  746,  489,  149,  134,   -57,  -253 }, // mugman_plane_intro_0021
    {  2, 1863, 1904,  173,  136,   -90,  -255 }, // mugman_plane_intro_0022
    {  5,  340,  832,  166,  144,  -109,  -260 }, // mugman_plane_intro_0023
    {  5,  164, 1246,  168,  147,  -125,  -262 }, // mugman_plane_intro_0024
    {  5,  172, 1548,  154,  154,  -146,  -256 }, // mugman_plane_intro_0025
    {  5,  683,  952,  141,  146,  -181,  -241 }, // mugman_plane_intro_0026
    {  5,  777, 1697,  141,  140,  -199,  -211 }, // mugman_plane_intro_0027
    {  5,  785,  625,  146,  131,  -216,  -187 }, // mugman_plane_intro_0028
    {  5, 1066, 1715,  134,  133,  -221,  -173 }, // mugman_plane_intro_0029
    {  5,  962,  947,  132,  129,  -223,  -142 }, // mugman_plane_intro_0030
    {  5, 1291, 1035,  121,  124,  -206,  -127 }, // mugman_plane_intro_0031
    {  5, 1623,  502,  111,  107,  -186,  -105 }, // mugman_plane_intro_0032
    {  5, 1202, 1846,   96,  104,  -154,   -91 }, // mugman_plane_intro_0033
    {  0, 1941, 1927,   99,  111,  -132,   -86 }, // mugman_plane_intro_0034
    {  5, 1867, 1407,   97,  107,  -116,   -81 }, // mugman_plane_intro_0035
    {  5, 1300, 1846,  104,   96,  -107,   -66 }, // mugman_plane_intro_0036
    {  5, 1475,  338,  118,  106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    {  5, 1778,    2,  114,  107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    {  5, 1614,  223,  115,  113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    {  5, 1615,  107,  115,  108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    {  5, 1495,  230,  117,  103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    {  5, 1732,  111,  113,   92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    {  5, 1679,  917,  110,   96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    {  5, 1455,  709,  111,   94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    {  5, 1757,  625,  111,   94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    {  5, 1757, 1412,  107,   95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  1, 1544,  534,  109,  153,   -68,  -113 }, // plane_ch_charm_attack_0001
    {  5,    2, 1865,  130,  161,   -59,  -113 }, // plane_ch_charm_attack_0002
    {  5,  134, 1865,  141,  160,   -48,  -111 }, // plane_ch_charm_attack_0003
    {  5,  610,    2,  154,  169,   -54,  -106 }, // plane_ch_charm_attack_0004
    {  5,  168,  211,  160,  189,   -63,  -101 }, // plane_ch_charm_attack_0005
    {  5,    2, 1704,  161,  159,   -68,   -71 }, // plane_ch_charm_attack_0006
    {  5,  302,  575,  170,  157,   -95,   -68 }, // plane_ch_charm_attack_0007
    {  5,    2, 1454,  168,  151,   -97,   -78 }, // plane_ch_charm_attack_0008
    {  5,  473,    2,  135,  171,   -94,  -109 }, // plane_ch_charm_attack_0009
    {  5,  608,  489,  136,  162,   -93,  -102 }, // plane_ch_charm_attack_0010
    {  5,  277, 1799,  153,  156,   -93,   -98 }, // plane_ch_charm_attack_0011
    {  5,  783, 1532,  130,  141,   -68,   -98 }, // plane_ch_charm_attack_0012
    {  5,  740, 1246,  143,  140,   -91,   -92 }, // plane_ch_charm_attack_0013
    {  5,  804,  758,  128,  146,   -73,   -91 }, // plane_ch_charm_attack_0014
    {  5, 1175,  919,  128,  114,   -69,   -81 }, // plane_ch_charm_attack_0015
    {  5, 1310, 1736,  104,  103,   -78,   -69 }, // plane_ch_charm_attack_0016
    {  5, 1910, 1818,  101,   97,   -78,   -65 }, // plane_ch_charm_attack_0017
    {  5, 1512, 1943,  103,   88,   -74,   -62 }, // plane_ch_charm_attack_0018
    {  4, 1521, 1960,  108,   86,   -67,   -65 }, // plane_ch_charm_attack_0019
    {  5, 1870,  625,  111,   93,   -70,   -67 }, // plane_ch_charm_attack_0020
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1792,  813,  110,   97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    {  5, 1543,  932,  110,   95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    {  5, 1648, 1306,  108,   96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1680,  813,  110,  102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1414, 1104,  109,  100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1792,  912,  110,   96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1741, 1212,  109,   92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    {  5, 1712,  410,  112,   90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5, 1538, 1323,  108,   94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1856, 1624,  106,   91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1748, 1614,  106,   94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1902, 1112,  109,   97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    {  5, 1428, 1316,  108,   98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    {  5, 1870,  720,  111,   91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    {  5, 1757,  721,  111,   90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    {  5, 1904,  912,  110,   91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    {  5, 1845,  319,  112,   91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    {  5, 1278, 1535,  106,  101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    {  5, 1648, 1404,  107,  102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    {  5, 1504, 1628,  106,  101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    {  5, 1386, 1633,  106,  101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  5, 1378,  467,  125,  102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    {  5,  826,  906,  134,  143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    {  5,  474,  522,  132,  165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    {  5,  159,  421,  137,  199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    {  4, 1521, 1743,  142,  215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    {  4, 1657, 1513,  156,  215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    {  4, 1665, 1769,  159,  212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    {  5,    2,  212,  164,  207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    {  4, 1880, 1112,  163,  224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    {  5,  151,    2,  162,  207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    {  4, 1815, 1555,  160,  212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    {  5, 1061, 1580,  135,  133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    {  5,  417, 1184,  151,  140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    {  4, 1880,  882,  151,  228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    {  4, 1857, 1338,  159,  215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    {  4, 1826, 1769,  154,  212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    {  5,    2,  630,  154,  206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    {  5,    2,  421,  155,  207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    {  5,    2,  838,  151,  204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    {  5,    2,    2,  147,  208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    {  5,    2, 1044,  143,  204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    {  5,  158,  630,  142,  199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    {  4, 1657, 1296,  198,  215,   -98,  -122 }, // cuphead_plane_ex_0012
    {  3,  246, 1776,  345,  218,  -112,  -125 }, // cuphead_plane_ex_0013
    {  4,    2,  743,  361,  263,  -108,  -141 }, // cuphead_plane_ex_0014
    {  3,  996, 1704,  378,  311,  -110,  -161 }, // cuphead_plane_ex_0015
    {  3,  828,  999,  415,  338,  -107,  -176 }, // cuphead_plane_ex_0016
    {  3,  599, 1745,  395,  295,  -108,  -159 }, // cuphead_plane_ex_0017
    {  3, 1599, 1674,  377,  360,   -58,  -186 }, // cuphead_plane_ex_0018
    {  4,    2,  384,  374,  357,   -60,  -185 }, // cuphead_plane_ex_0019
    {  3, 1215, 1339,  382,  363,   -65,  -188 }, // cuphead_plane_ex_0020
    {  3,  828, 1339,  385,  359,   -66,  -183 }, // cuphead_plane_ex_0021
    {  3, 1577,  616,  174,  164,  -111,  -115 }, // cuphead_plane_parry_0010
    {  2, 1511, 1863,  174,  167,  -109,  -116 }, // cuphead_plane_parry_0011
    {  2, 1152, 1863,  178,  158,  -110,  -114 }, // cuphead_plane_parry_0012
    {  2, 1642,  249,  180,  165,  -112,  -116 }, // cuphead_plane_parry_0013
    {  5,  298,  402,  146,  171,   -72,  -115 }, // cuphead_plane_parry_0014
    {  5,  639,  653,  144,  149,   -68,  -115 }, // cuphead_plane_parry_0015
    {  5, 1400, 1525,  102,  106,   -77,   -71 }, // cuphead_plane_parry_0016
    {  6,  104,    2,  100,   97,   -77,   -64 }, // cuphead_plane_parry_0017
    {  5, 1910, 1917,  101,   89,   -71,   -62 }, // cuphead_plane_parry_0018
    {  1, 1382, 1959,  108,   87,   -66,   -65 }, // cuphead_plane_parry_0019
    {  5, 1630, 1120,  109,   94,   -69,   -67 }, // cuphead_plane_parry_0020
    {  5, 1894,    2,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    {  5, 1894,  110,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    {  5, 1595,  338,  115,  105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    {  5, 1791, 1010,  109,  104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    {  5, 1305,  895,  124,  108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    {  5, 1199,  784,  128,  109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1455,  805,  110,  103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5,  277, 1957,  105,   84,  -253,  -146 }, // cuphead_plane_intro_0001
    {  5, 1617, 1818,  102,   96,  -232,  -149 }, // cuphead_plane_intro_0002
    {  5, 1712, 1916,  102,   92,  -212,  -141 }, // cuphead_plane_intro_0003
    {  5, 1202, 1952,   94,   90,  -197,  -125 }, // cuphead_plane_intro_0004
    {  5,  965, 1439,   89,   90,  -179,  -113 }, // cuphead_plane_intro_0005
    {  6,   96,  203,   88,   97,  -161,  -107 }, // cuphead_plane_intro_0006
    {  5, 1816, 1910,   92,  102,  -143,  -100 }, // cuphead_plane_intro_0007
    {  5, 1300, 1944,  104,   95,  -128,   -86 }, // cuphead_plane_intro_0008
    {  5, 1202, 1638,  106,  101,  -104,   -82 }, // cuphead_plane_intro_0009
    {  5, 1431,  910,  110,   98,   -83,   -84 }, // cuphead_plane_intro_0010
    {  5, 1505,  446,  116,   96,   -67,   -91 }, // cuphead_plane_intro_0011
    {  5, 1329,  722,  124,  105,   -45,  -107 }, // cuphead_plane_intro_0012
    {  5, 1107, 1295,  131,  106,   -33,  -122 }, // cuphead_plane_intro_0013
    {  4, 1911,  286,  135,  103,   -14,  -137 }, // cuphead_plane_intro_0014
    {  5, 1347,  362,  126,  103,     1,  -158 }, // cuphead_plane_intro_0015
    {  5,  915, 1531,  140,  109,    20,  -178 }, // cuphead_plane_intro_0016
    {  5,  508,  831,  150,  119,    12,  -212 }, // cuphead_plane_intro_0017
    {  5, 1283,    2,  134,  123,     9,  -227 }, // cuphead_plane_intro_0018
    {  5, 1028, 1172,  131,  121,    -8,  -234 }, // cuphead_plane_intro_0019
    {  5, 1144,    2,  137,  125,   -30,  -246 }, // cuphead_plane_intro_0020
    {  5,  759,  243,  149,  131,   -57,  -254 }, // cuphead_plane_intro_0021
    {  2,  576, 1903,  172,  135,   -91,  -258 }, // cuphead_plane_intro_0022
    {  5,  295, 1039,  167,  143,  -110,  -263 }, // cuphead_plane_intro_0023
    {  5,  476,  175,  170,  146,  -126,  -265 }, // cuphead_plane_intro_0024
    {  5,  172, 1395,  155,  151,  -147,  -257 }, // cuphead_plane_intro_0025
    {  5,  660,  804,  142,  146,  -182,  -244 }, // cuphead_plane_intro_0026
    {  5,  817, 1100,  143,  139,  -200,  -214 }, // cuphead_plane_intro_0027
    {  5,  570, 1130,  147,  128,  -217,  -188 }, // cuphead_plane_intro_0028
    {  5, 1066, 1850,  134,  132,  -221,  -176 }, // cuphead_plane_intro_0029
    {  5,  962,  817,  133,  128,  -224,  -145 }, // cuphead_plane_intro_0030
    {  5, 1419,    2,  122,  123,  -207,  -130 }, // cuphead_plane_intro_0031
    {  5, 1732,  205,  112,  106,  -187,  -108 }, // cuphead_plane_intro_0032
    {  5, 1494, 1731,   96,  105,  -155,   -96 }, // cuphead_plane_intro_0033
    {  5, 1938,  412,  100,  110,  -133,   -89 }, // cuphead_plane_intro_0034
    {  5, 1863, 1516,   98,  106,  -117,   -84 }, // cuphead_plane_intro_0035
    {  5, 1748, 1710,  105,  101,  -108,   -75 }, // cuphead_plane_intro_0036
    {  5, 1661,    2,  115,   95,   -98,   -74 }, // cuphead_plane_intro_0037
    {  5, 1496,  127,  117,   94,   -86,   -76 }, // cuphead_plane_intro_0038
    {  5, 1867, 1306,  107,   99,   -75,   -73 }, // cuphead_plane_intro_0039
    {  5, 1904,  813,  110,   97,   -73,   -71 }, // cuphead_plane_intro_0040
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  6,    2,    2,  100,   99,  -230,  -148 }, // mugman_plane_intro_0002
    {  5, 1721, 1813,  102,   95,  -211,  -140 }, // mugman_plane_intro_0003
    {  6,    2,  302,   93,   91,  -196,  -122 }, // mugman_plane_intro_0004
    {  6,    2,  204,   88,   91,  -178,  -110 }, // mugman_plane_intro_0005
    {  6,  104,  101,   87,  100,  -160,  -106 }, // mugman_plane_intro_0006
    {  6,    2,  103,   92,   99,  -142,   -93 }, // mugman_plane_intro_0007
    {  5, 1406, 1841,  104,   92,  -127,   -81 }, // mugman_plane_intro_0008
    {  5, 1612, 1711,  105,  100,  -103,   -77 }, // mugman_plane_intro_0009
    {  5, 1904, 1005,  109,  105,   -82,   -87 }, // mugman_plane_intro_0010
    {  5, 1849,  525,  111,   98,   -62,   -89 }, // mugman_plane_intro_0011
    {  5, 1543,    2,  116,  103,   -37,  -101 }, // mugman_plane_intro_0012
    {  5, 1405,  571,  124,  103,   -26,  -115 }, // mugman_plane_intro_0013
    {  5, 1275,  619,  128,  101,    -7,  -131 }, // mugman_plane_intro_0014
    {  5, 1370,  230,  123,  106,     4,  -157 }, // mugman_plane_intro_0015
    {  5,  920, 1642,  139,  109,    21,  -174 }, // mugman_plane_intro_0016
    {  5,  814,  100,  149,  120,    13,  -209 }, // mugman_plane_intro_0017
    {  5, 1038,  663,  133,  123,    10,  -224 }, // mugman_plane_intro_0018
    {  5, 1161, 1079,  128,  122,    -7,  -231 }, // mugman_plane_intro_0019
    {  5, 1074,  392,  136,  124,   -29,  -243 }, // mugman_plane_intro_0020
    {  5,  746,  489,  149,  134,   -57,  -253 }, // mugman_plane_intro_0021
    {  2, 1863, 1904,  173,  136,   -90,  -255 }, // mugman_plane_intro_0022
    {  5,  340,  832,  166,  144,  -109,  -260 }, // mugman_plane_intro_0023
    {  5,  164, 1246,  168,  147,  -125,  -262 }, // mugman_plane_intro_0024
    {  5,  172, 1548,  154,  154,  -146,  -256 }, // mugman_plane_intro_0025
    {  5,  683,  952,  141,  146,  -181,  -241 }, // mugman_plane_intro_0026
    {  5,  777, 1697,  141,  140,  -199,  -211 }, // mugman_plane_intro_0027
    {  5,  785,  625,  146,  131,  -216,  -187 }, // mugman_plane_intro_0028
    {  5, 1066, 1715,  134,  133,  -221,  -173 }, // mugman_plane_intro_0029
    {  5,  962,  947,  132,  129,  -223,  -142 }, // mugman_plane_intro_0030
    {  5, 1291, 1035,  121,  124,  -206,  -127 }, // mugman_plane_intro_0031
    {  5, 1623,  502,  111,  107,  -186,  -105 }, // mugman_plane_intro_0032
    {  5, 1202, 1846,   96,  104,  -154,   -91 }, // mugman_plane_intro_0033
    {  0, 1941, 1927,   99,  111,  -132,   -86 }, // mugman_plane_intro_0034
    {  5, 1867, 1407,   97,  107,  -116,   -81 }, // mugman_plane_intro_0035
    {  5, 1300, 1846,  104,   96,  -107,   -66 }, // mugman_plane_intro_0036
    {  5, 1475,  338,  118,  106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    {  5, 1778,    2,  114,  107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    {  5, 1614,  223,  115,  113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    {  5, 1615,  107,  115,  108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    {  5, 1495,  230,  117,  103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    {  5, 1732,  111,  113,   92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    {  5, 1679,  917,  110,   96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    {  5, 1455,  709,  111,   94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    {  5, 1757,  625,  111,   94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    {  5, 1757, 1412,  107,   95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  1, 1544,  534,  109,  153,   -68,  -113 }, // plane_ch_charm_attack_0001
    {  5,    2, 1865,  130,  161,   -59,  -113 }, // plane_ch_charm_attack_0002
    {  5,  134, 1865,  141,  160,   -48,  -111 }, // plane_ch_charm_attack_0003
    {  5,  610,    2,  154,  169,   -54,  -106 }, // plane_ch_charm_attack_0004
    {  5,  168,  211,  160,  189,   -63,  -101 }, // plane_ch_charm_attack_0005
    {  5,    2, 1704,  161,  159,   -68,   -71 }, // plane_ch_charm_attack_0006
    {  5,  302,  575,  170,  157,   -95,   -68 }, // plane_ch_charm_attack_0007
    {  5,    2, 1454,  168,  151,   -97,   -78 }, // plane_ch_charm_attack_0008
    {  5,  473,    2,  135,  171,   -94,  -109 }, // plane_ch_charm_attack_0009
    {  5,  608,  489,  136,  162,   -93,  -102 }, // plane_ch_charm_attack_0010
    {  5,  277, 1799,  153,  156,   -93,   -98 }, // plane_ch_charm_attack_0011
    {  5,  783, 1532,  130,  141,   -68,   -98 }, // plane_ch_charm_attack_0012
    {  5,  740, 1246,  143,  140,   -91,   -92 }, // plane_ch_charm_attack_0013
    {  5,  804,  758,  128,  146,   -73,   -91 }, // plane_ch_charm_attack_0014
    {  5, 1175,  919,  128,  114,   -69,   -81 }, // plane_ch_charm_attack_0015
    {  5, 1310, 1736,  104,  103,   -78,   -69 }, // plane_ch_charm_attack_0016
    {  5, 1910, 1818,  101,   97,   -78,   -65 }, // plane_ch_charm_attack_0017
    {  5, 1512, 1943,  103,   88,   -74,   -62 }, // plane_ch_charm_attack_0018
    {  4, 1521, 1960,  108,   86,   -67,   -65 }, // plane_ch_charm_attack_0019
    {  5, 1870,  625,  111,   93,   -70,   -67 }, // plane_ch_charm_attack_0020
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1792,  813,  110,   97,   -71,   -69 }, // cuphead_plane_idle_straight_0002
    {  5, 1543,  932,  110,   95,   -69,   -67 }, // cuphead_plane_idle_straight_0003
    {  5, 1648, 1306,  108,   96,   -69,   -69 }, // cuphead_plane_idle_straight_0004
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1680,  813,  110,  102,   -71,   -73 }, // cuphead_plane_trans_up_0004
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1414, 1104,  109,  100,   -70,   -71 }, // cuphead_plane_trans_up_0006
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1792,  912,  110,   96,   -70,   -70 }, // cuphead_plane_trans_up_0008
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1741, 1212,  109,   92,   -70,   -66 }, // cuphead_plane_trans_up_0010
    {  5, 1712,  410,  112,   90,   -72,   -64 }, // cuphead_plane_trans_up_0011
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5, 1538, 1323,  108,   94,   -68,   -64 }, // cuphead_plane_trans_down_0004
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1856, 1624,  106,   91,   -68,   -56 }, // cuphead_plane_trans_down_0006
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1748, 1614,  106,   94,   -67,   -53 }, // cuphead_plane_trans_down_0008
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1902, 1112,  109,   97,   -68,   -52 }, // cuphead_plane_trans_down_0010
    {  5, 1428, 1316,  108,   98,   -69,   -52 }, // cuphead_plane_trans_down_0011
    {  5, 1870,  720,  111,   91,   -71,   -64 }, // cuphead_plane_idle_up_0001
    {  5, 1757,  721,  111,   90,   -71,   -64 }, // cuphead_plane_idle_up_0002
    {  5, 1904,  912,  110,   91,   -70,   -64 }, // cuphead_plane_idle_up_0003
    {  5, 1845,  319,  112,   91,   -72,   -64 }, // cuphead_plane_idle_up_0004
    {  5, 1278, 1535,  106,  101,   -67,   -55 }, // cuphead_plane_idle_down_0001
    {  5, 1648, 1404,  107,  102,   -69,   -55 }, // cuphead_plane_idle_down_0002
    {  5, 1504, 1628,  106,  101,   -68,   -56 }, // cuphead_plane_idle_down_0003
    {  5, 1386, 1633,  106,  101,   -67,   -54 }, // cuphead_plane_idle_down_0004
    {  5, 1644,  625,  111,   95,   -72,   -69 }, // cuphead_plane_trans_up_0009
    {  5, 1531,  611,  111,   96,   -72,   -68 }, // cuphead_plane_trans_up_0007
    {  5, 1846,  218,  112,   99,   -70,   -71 }, // cuphead_plane_trans_up_0005
    {  5, 1567,  830,  110,  100,   -70,   -72 }, // cuphead_plane_trans_up_0003
    {  5, 1766, 1116,  109,   94,   -70,   -52 }, // cuphead_plane_trans_down_0009
    {  5, 1646, 1508,  107,   93,   -68,   -55 }, // cuphead_plane_trans_down_0007
    {  5, 1877, 1211,  109,   93,   -69,   -60 }, // cuphead_plane_trans_down_0005
    {  5, 1414, 1010,  110,   92,   -69,   -63 }, // cuphead_plane_trans_down_0003
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  0, 1657, 1927,  282,   75,  -152,   -43 }, // cuphead_schmup_shrink_morph_0004
    {  1, 1761, 1940,  237,  105,  -131,   -66 }, // cuphead_schmup_shrink_morph_0003
    {  4, 1880,  647,  144,  233,   -88,  -129 }, // cuphead_schmup_shrink_morph_0002
    {  4, 1911,    2,  124,  282,   -76,  -155 }, // cuphead_schmup_shrink_morph_0001
    {  5, 1378,  467,  125,  102,   -78,   -70 }, // cuphead_plane_ex_up_0001
    {  5,  826,  906,  134,  143,   -82,   -95 }, // cuphead_plane_ex_up_0002
    {  5,  474,  522,  132,  165,   -82,  -115 }, // cuphead_plane_ex_up_0003
    {  5,  159,  421,  137,  199,   -80,  -120 }, // cuphead_plane_ex_up_0004
    {  4, 1521, 1743,  142,  215,   -87,  -120 }, // cuphead_plane_ex_up_0005
    {  4, 1657, 1513,  156,  215,   -88,  -115 }, // cuphead_plane_ex_up_0006
    {  4, 1665, 1769,  159,  212,  -104,  -113 }, // cuphead_plane_ex_up_0007
    {  5,    2,  212,  164,  207,  -101,  -107 }, // cuphead_plane_ex_up_0008
    {  4, 1880, 1112,  163,  224,  -101,  -129 }, // cuphead_plane_ex_up_0009
    {  5,  151,    2,  162,  207,  -100,  -122 }, // cuphead_plane_ex_up_0010
    {  4, 1815, 1555,  160,  212,   -99,  -124 }, // cuphead_plane_ex_up_0011
    {  5, 1061, 1580,  135,  133,   -87,   -71 }, // cuphead_plane_ex_down_0001
    {  5,  417, 1184,  151,  140,  -108,   -74 }, // cuphead_plane_ex_down_0002
    {  4, 1880,  882,  151,  228,  -106,  -131 }, // cuphead_plane_ex_down_0003
    {  4, 1857, 1338,  159,  215,  -103,  -124 }, // cuphead_plane_ex_down_0004
    {  4, 1826, 1769,  154,  212,  -102,  -121 }, // cuphead_plane_ex_down_0005
    {  5,    2,  630,  154,  206,  -102,  -120 }, // cuphead_plane_ex_down_0006
    {  5,    2,  421,  155,  207,  -100,  -114 }, // cuphead_plane_ex_down_0007
    {  5,    2,  838,  151,  204,   -93,  -113 }, // cuphead_plane_ex_down_0008
    {  5,    2,    2,  147,  208,   -91,  -119 }, // cuphead_plane_ex_down_0009
    {  5,    2, 1044,  143,  204,   -89,  -116 }, // cuphead_plane_ex_down_0010
    {  5,  158,  630,  142,  199,   -88,  -113 }, // cuphead_plane_ex_down_0011
    {  4, 1657, 1296,  198,  215,   -98,  -122 }, // cuphead_plane_ex_0012
    {  3,  246, 1776,  345,  218,  -112,  -125 }, // cuphead_plane_ex_0013
    {  4,    2,  743,  361,  263,  -108,  -141 }, // cuphead_plane_ex_0014
    {  3,  996, 1704,  378,  311,  -110,  -161 }, // cuphead_plane_ex_0015
    {  3,  828,  999,  415,  338,  -107,  -176 }, // cuphead_plane_ex_0016
    {  3,  599, 1745,  395,  295,  -108,  -159 }, // cuphead_plane_ex_0017
    {  3, 1599, 1674,  377,  360,   -58,  -186 }, // cuphead_plane_ex_0018
    {  4,    2,  384,  374,  357,   -60,  -185 }, // cuphead_plane_ex_0019
    {  3, 1215, 1339,  382,  363,   -65,  -188 }, // cuphead_plane_ex_0020
    {  3,  828, 1339,  385,  359,   -66,  -183 }, // cuphead_plane_ex_0021
    {  3, 1577,  616,  174,  164,  -111,  -115 }, // cuphead_plane_parry_0010
    {  2, 1511, 1863,  174,  167,  -109,  -116 }, // cuphead_plane_parry_0011
    {  2, 1152, 1863,  178,  158,  -110,  -114 }, // cuphead_plane_parry_0012
    {  2, 1642,  249,  180,  165,  -112,  -116 }, // cuphead_plane_parry_0013
    {  5,  298,  402,  146,  171,   -72,  -115 }, // cuphead_plane_parry_0014
    {  5,  639,  653,  144,  149,   -68,  -115 }, // cuphead_plane_parry_0015
    {  5, 1400, 1525,  102,  106,   -77,   -71 }, // cuphead_plane_parry_0016
    {  6,  104,    2,  100,   97,   -77,   -64 }, // cuphead_plane_parry_0017
    {  5, 1910, 1917,  101,   89,   -71,   -62 }, // cuphead_plane_parry_0018
    {  1, 1382, 1959,  108,   87,   -66,   -65 }, // cuphead_plane_parry_0019
    {  5, 1630, 1120,  109,   94,   -69,   -67 }, // cuphead_plane_parry_0020
    {  5, 1894,    2,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0001
    {  5, 1894,  110,  114,  106,   -75,   -76 }, // player_ch_stone_plane_boil_0002
    {  5, 1595,  338,  115,  105,   -75,   -75 }, // player_ch_stone_plane_boil_0003
    {  5, 1791, 1010,  109,  104,   -73,   -76 }, // player_ch_stone_plane_shake_0001
    {  5, 1305,  895,  124,  108,   -76,   -78 }, // player_ch_stone_plane_breakout_0001
    {  5, 1199,  784,  128,  109,   -77,   -76 }, // player_ch_stone_plane_breakout_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1455,  805,  110,  103,   -74,   -73 }, // player_ch_stone_plane_shake_0003
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5, 1512, 1838,  103,  103,   -71,   -73 }, // player_ch_stone_plane_shake_0002
    {  5,  277, 1957,  105,   84,  -253,  -146 }, // cuphead_plane_intro_0001
    {  5, 1617, 1818,  102,   96,  -232,  -149 }, // cuphead_plane_intro_0002
    {  5, 1712, 1916,  102,   92,  -212,  -141 }, // cuphead_plane_intro_0003
    {  5, 1202, 1952,   94,   90,  -197,  -125 }, // cuphead_plane_intro_0004
    {  5,  965, 1439,   89,   90,  -179,  -113 }, // cuphead_plane_intro_0005
    {  6,   96,  203,   88,   97,  -161,  -107 }, // cuphead_plane_intro_0006
    {  5, 1816, 1910,   92,  102,  -143,  -100 }, // cuphead_plane_intro_0007
    {  5, 1300, 1944,  104,   95,  -128,   -86 }, // cuphead_plane_intro_0008
    {  5, 1202, 1638,  106,  101,  -104,   -82 }, // cuphead_plane_intro_0009
    {  5, 1431,  910,  110,   98,   -83,   -84 }, // cuphead_plane_intro_0010
    {  5, 1505,  446,  116,   96,   -67,   -91 }, // cuphead_plane_intro_0011
    {  5, 1329,  722,  124,  105,   -45,  -107 }, // cuphead_plane_intro_0012
    {  5, 1107, 1295,  131,  106,   -33,  -122 }, // cuphead_plane_intro_0013
    {  4, 1911,  286,  135,  103,   -14,  -137 }, // cuphead_plane_intro_0014
    {  5, 1347,  362,  126,  103,     1,  -158 }, // cuphead_plane_intro_0015
    {  5,  915, 1531,  140,  109,    20,  -178 }, // cuphead_plane_intro_0016
    {  5,  508,  831,  150,  119,    12,  -212 }, // cuphead_plane_intro_0017
    {  5, 1283,    2,  134,  123,     9,  -227 }, // cuphead_plane_intro_0018
    {  5, 1028, 1172,  131,  121,    -8,  -234 }, // cuphead_plane_intro_0019
    {  5, 1144,    2,  137,  125,   -30,  -246 }, // cuphead_plane_intro_0020
    {  5,  759,  243,  149,  131,   -57,  -254 }, // cuphead_plane_intro_0021
    {  2,  576, 1903,  172,  135,   -91,  -258 }, // cuphead_plane_intro_0022
    {  5,  295, 1039,  167,  143,  -110,  -263 }, // cuphead_plane_intro_0023
    {  5,  476,  175,  170,  146,  -126,  -265 }, // cuphead_plane_intro_0024
    {  5,  172, 1395,  155,  151,  -147,  -257 }, // cuphead_plane_intro_0025
    {  5,  660,  804,  142,  146,  -182,  -244 }, // cuphead_plane_intro_0026
    {  5,  817, 1100,  143,  139,  -200,  -214 }, // cuphead_plane_intro_0027
    {  5,  570, 1130,  147,  128,  -217,  -188 }, // cuphead_plane_intro_0028
    {  5, 1066, 1850,  134,  132,  -221,  -176 }, // cuphead_plane_intro_0029
    {  5,  962,  817,  133,  128,  -224,  -145 }, // cuphead_plane_intro_0030
    {  5, 1419,    2,  122,  123,  -207,  -130 }, // cuphead_plane_intro_0031
    {  5, 1732,  205,  112,  106,  -187,  -108 }, // cuphead_plane_intro_0032
    {  5, 1494, 1731,   96,  105,  -155,   -96 }, // cuphead_plane_intro_0033
    {  5, 1938,  412,  100,  110,  -133,   -89 }, // cuphead_plane_intro_0034
    {  5, 1863, 1516,   98,  106,  -117,   -84 }, // cuphead_plane_intro_0035
    {  5, 1748, 1710,  105,  101,  -108,   -75 }, // cuphead_plane_intro_0036
    {  5, 1661,    2,  115,   95,   -98,   -74 }, // cuphead_plane_intro_0037
    {  5, 1496,  127,  117,   94,   -86,   -76 }, // cuphead_plane_intro_0038
    {  5, 1867, 1306,  107,   99,   -75,   -73 }, // cuphead_plane_intro_0039
    {  5, 1904,  813,  110,   97,   -73,   -71 }, // cuphead_plane_intro_0040
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1731,  313,  112,   95,   -69,   -69 }, // cuphead_plane_intro_0041
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  5, 1406, 1935,  104,   85,  -252,  -143 }, // mugman_plane_intro_0001
    {  6,    2,    2,  100,   99,  -230,  -148 }, // mugman_plane_intro_0002
    {  5, 1721, 1813,  102,   95,  -211,  -140 }, // mugman_plane_intro_0003
    {  6,    2,  302,   93,   91,  -196,  -122 }, // mugman_plane_intro_0004
    {  6,    2,  204,   88,   91,  -178,  -110 }, // mugman_plane_intro_0005
    {  6,  104,  101,   87,  100,  -160,  -106 }, // mugman_plane_intro_0006
    {  6,    2,  103,   92,   99,  -142,   -93 }, // mugman_plane_intro_0007
    {  5, 1406, 1841,  104,   92,  -127,   -81 }, // mugman_plane_intro_0008
    {  5, 1612, 1711,  105,  100,  -103,   -77 }, // mugman_plane_intro_0009
    {  5, 1904, 1005,  109,  105,   -82,   -87 }, // mugman_plane_intro_0010
    {  5, 1849,  525,  111,   98,   -62,   -89 }, // mugman_plane_intro_0011
    {  5, 1543,    2,  116,  103,   -37,  -101 }, // mugman_plane_intro_0012
    {  5, 1405,  571,  124,  103,   -26,  -115 }, // mugman_plane_intro_0013
    {  5, 1275,  619,  128,  101,    -7,  -131 }, // mugman_plane_intro_0014
    {  5, 1370,  230,  123,  106,     4,  -157 }, // mugman_plane_intro_0015
    {  5,  920, 1642,  139,  109,    21,  -174 }, // mugman_plane_intro_0016
    {  5,  814,  100,  149,  120,    13,  -209 }, // mugman_plane_intro_0017
    {  5, 1038,  663,  133,  123,    10,  -224 }, // mugman_plane_intro_0018
    {  5, 1161, 1079,  128,  122,    -7,  -231 }, // mugman_plane_intro_0019
    {  5, 1074,  392,  136,  124,   -29,  -243 }, // mugman_plane_intro_0020
    {  5,  746,  489,  149,  134,   -57,  -253 }, // mugman_plane_intro_0021
    {  2, 1863, 1904,  173,  136,   -90,  -255 }, // mugman_plane_intro_0022
    {  5,  340,  832,  166,  144,  -109,  -260 }, // mugman_plane_intro_0023
    {  5,  164, 1246,  168,  147,  -125,  -262 }, // mugman_plane_intro_0024
    {  5,  172, 1548,  154,  154,  -146,  -256 }, // mugman_plane_intro_0025
    {  5,  683,  952,  141,  146,  -181,  -241 }, // mugman_plane_intro_0026
    {  5,  777, 1697,  141,  140,  -199,  -211 }, // mugman_plane_intro_0027
    {  5,  785,  625,  146,  131,  -216,  -187 }, // mugman_plane_intro_0028
    {  5, 1066, 1715,  134,  133,  -221,  -173 }, // mugman_plane_intro_0029
    {  5,  962,  947,  132,  129,  -223,  -142 }, // mugman_plane_intro_0030
    {  5, 1291, 1035,  121,  124,  -206,  -127 }, // mugman_plane_intro_0031
    {  5, 1623,  502,  111,  107,  -186,  -105 }, // mugman_plane_intro_0032
    {  5, 1202, 1846,   96,  104,  -154,   -91 }, // mugman_plane_intro_0033
    {  0, 1941, 1927,   99,  111,  -132,   -86 }, // mugman_plane_intro_0034
    {  5, 1867, 1407,   97,  107,  -116,   -81 }, // mugman_plane_intro_0035
    {  5, 1300, 1846,  104,   96,  -107,   -66 }, // mugman_plane_intro_0036
    {  5, 1475,  338,  118,  106,   -99,   -63 }, // mugman_plane_intro_alt_0001
    {  5, 1778,    2,  114,  107,   -77,   -63 }, // mugman_plane_intro_alt_0002
    {  5, 1614,  223,  115,  113,   -68,   -72 }, // mugman_plane_intro_alt_0003
    {  5, 1615,  107,  115,  108,   -56,   -84 }, // mugman_plane_intro_alt_0004
    {  5, 1495,  230,  117,  103,   -53,   -73 }, // mugman_plane_intro_alt_0005
    {  5, 1732,  111,  113,   92,   -37,   -63 }, // mugman_plane_intro_alt_0006
    {  5, 1679,  917,  110,   96,   -28,   -64 }, // mugman_plane_intro_alt_0007
    {  5, 1455,  709,  111,   94,   -24,   -63 }, // mugman_plane_intro_alt_0008
    {  5, 1757,  625,  111,   94,   -20,   -65 }, // mugman_plane_intro_alt_0009
    {  5, 1757, 1412,  107,   95,   -69,   -68 }, // mugman_plane_idle_straight_0001
    {  5,  416, 1339,  143,  151,  -101,  -110 }, // cuphead_plane_parry_0001
    {  5,  330,  177,  144,  171,   -96,  -122 }, // cuphead_plane_parry_0002
    {  5,  446,  350,  150,  170,   -68,  -120 }, // cuphead_plane_parry_0003
    {  5,  598,  323,  159,  164,   -62,  -119 }, // cuphead_plane_parry_0004
    {  5,  315,    2,  156,  173,   -62,  -115 }, // cuphead_plane_parry_0005
    {  5,    2, 1250,  160,  202,   -67,  -114 }, // cuphead_plane_parry_0006
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  2, 1458,  249,  182,  148,  -110,   -63 }, // cuphead_plane_parry_0008
    {  2, 1824,  249,  179,  174,  -111,  -111 }, // cuphead_plane_parry_0009
    {  1, 1544,  534,  109,  153,   -68,  -113 }, // plane_ch_charm_attack_0001
    {  5,    2, 1865,  130,  161,   -59,  -113 }, // plane_ch_charm_attack_0002
    {  5,  134, 1865,  141,  160,   -48,  -111 }, // plane_ch_charm_attack_0003
    {  5,  610,    2,  154,  169,   -54,  -106 }, // plane_ch_charm_attack_0004
    {  5,  168,  211,  160,  189,   -63,  -101 }, // plane_ch_charm_attack_0005
    {  5,    2, 1704,  161,  159,   -68,   -71 }, // plane_ch_charm_attack_0006
    {  5,  302,  575,  170,  157,   -95,   -68 }, // plane_ch_charm_attack_0007
    {  5,    2, 1454,  168,  151,   -97,   -78 }, // plane_ch_charm_attack_0008
    {  5,  473,    2,  135,  171,   -94,  -109 }, // plane_ch_charm_attack_0009
    {  5,  608,  489,  136,  162,   -93,  -102 }, // plane_ch_charm_attack_0010
    {  5,  277, 1799,  153,  156,   -93,   -98 }, // plane_ch_charm_attack_0011
    {  5,  783, 1532,  130,  141,   -68,   -98 }, // plane_ch_charm_attack_0012
    {  5,  740, 1246,  143,  140,   -91,   -92 }, // plane_ch_charm_attack_0013
    {  5,  804,  758,  128,  146,   -73,   -91 }, // plane_ch_charm_attack_0014
    {  5, 1175,  919,  128,  114,   -69,   -81 }, // plane_ch_charm_attack_0015
    {  5, 1310, 1736,  104,  103,   -78,   -69 }, // plane_ch_charm_attack_0016
    {  5, 1910, 1818,  101,   97,   -78,   -65 }, // plane_ch_charm_attack_0017
    {  5, 1512, 1943,  103,   88,   -74,   -62 }, // plane_ch_charm_attack_0018
    {  4, 1521, 1960,  108,   86,   -67,   -65 }, // plane_ch_charm_attack_0019
    {  5, 1870,  625,  111,   93,   -70,   -67 }, // plane_ch_charm_attack_0020
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5, 1537, 1419,  107,   99,   -69,   -71 }, // cuphead_plane_idle_straight_0001
    {  5,  995,  150,  100,  145,   -45,   -83 }, // cuphead_plane_ghost_0001
    {  5,  642, 1260,   96,  144,   -43,   -83 }, // cuphead_plane_ghost_0002
    {  5,  587, 1789,   94,  144,   -40,   -84 }, // cuphead_plane_ghost_0003
    {  5,  897,  376,   92,  146,   -40,   -85 }, // cuphead_plane_ghost_0004
    {  5,  683, 1768,   92,  143,   -41,   -84 }, // cuphead_plane_ghost_0005
    {  5,  773, 1388,   92,  142,   -43,   -83 }, // cuphead_plane_ghost_0006
    {  5,  876, 1839,   96,  140,   -46,   -81 }, // cuphead_plane_ghost_0007
    {  5,  867, 1388,   96,  141,   -43,   -82 }, // cuphead_plane_ghost_0008
    {  5,  576, 1476,   99,  144,   -42,   -83 }, // cuphead_plane_ghost_0009
    {  5,  719, 1100,   96,  144,   -39,   -83 }, // cuphead_plane_ghost_0010
    {  5, 1016,  518,   94,  143,   -36,   -82 }, // cuphead_plane_ghost_0011
    {  5, 1049,    2,   93,  145,   -34,   -82 }, // cuphead_plane_ghost_0012
    {  5,  601, 1622,   94,  144,   -33,   -83 }, // cuphead_plane_ghost_0013
    {  5,  677, 1406,   94,  144,   -33,   -82 }, // cuphead_plane_ghost_0014
    {  5, 1097,  149,   89,  139,   -32,   -82 }, // cuphead_plane_ghost_0015
    {  5,  974, 1753,   90,  136,   -31,   -80 }, // cuphead_plane_ghost_0016
    {  5,  974, 1891,   90,  136,   -30,   -80 }, // cuphead_plane_ghost_0017
    {  3,  998,  480,   94,  133,   -31,   -80 }, // cuphead_plane_ghost_0018
    {  5, 1097,  788,  100,  129,   -36,   -79 }, // cuphead_plane_ghost_0019
    {  5, 1173,  653,  100,  129,   -39,   -78 }, // cuphead_plane_ghost_0020
    {  5, 1112,  518,  102,  133,   -43,   -80 }, // cuphead_plane_ghost_0021
    {  5, 1188,  129,  101,  137,   -43,   -80 }, // cuphead_plane_ghost_0022
    {  5, 1057, 1439,  101,  139,   -45,   -80 }, // cuphead_plane_ghost_0023
    {  5,  934,  672,  102,  143,   -45,   -82 }, // cuphead_plane_ghost_0024
    {  5,  965,    2,   82,  146,   -39,   -79 }, // plane_cuphead_revive_0001
    {  5,  965,    2,   82,  146,   -39,   -79 }, // plane_cuphead_revive_0001
    {  5,  933,  524,   81,  146,   -38,   -78 }, // plane_cuphead_revive_0002
    {  5,  933,  524,   81,  146,   -38,   -78 }, // plane_cuphead_revive_0002
    {  5,  991,  370,   81,  146,   -38,   -79 }, // plane_cuphead_revive_0003
    {  5,  991,  370,   81,  146,   -38,   -79 }, // plane_cuphead_revive_0003
    {  5,  516, 1642,   83,  145,   -40,   -79 }, // plane_cuphead_revive_0004
    {  5,  910,  222,   83,  146,   -40,   -79 }, // plane_cuphead_revive_0005
    {  5,  697, 1552,   84,  143,   -40,   -79 }, // plane_cuphead_revive_0006
    {  5,  484, 1492,   90,  148,   -42,   -86 }, // plane_cuphead_revive_0007
    {  5,  599,  952,   82,  147,   -38,   -90 }, // plane_cuphead_revive_0008
    {  5,  334, 1339,   80,  153,   -38,   -93 }, // plane_cuphead_revive_0009
    {  3, 1962, 1341,   79,  158,   -40,   -94 }, // plane_cuphead_revive_0010
    {  3, 1962, 1180,   79,  159,   -39,   -95 }, // plane_cuphead_revive_0011
    {  3, 1962, 1018,   80,  160,   -39,   -94 }, // plane_cuphead_revive_0012
    {  3, 1962, 1501,   78,  157,   -37,   -94 }, // plane_cuphead_revive_0013
    {  5,  432, 1746,   82,  154,   -37,   -94 }, // plane_cuphead_revive_0014
    {  5,  334, 1184,   81,  153,   -38,   -95 }, // plane_cuphead_revive_0015
    {  5,  561, 1326,   79,  148,   -34,   -91 }, // plane_cuphead_revive_0016
    {  5, 1291,  127,   77,  133,   -36,   -78 }, // plane_cuphead_revive_0017
    {  5, 1096,  947,   77,  130,   -36,   -76 }, // plane_cuphead_revive_0018
    {  5, 1198, 1500,   78,  130,   -36,   -76 }, // plane_cuphead_revive_0019
    {  5, 1216,  488,   78,  129,   -36,   -75 }, // plane_cuphead_revive_0020
    {  5, 1296,  488,   80,  128,   -38,   -75 }, // plane_cuphead_revive_0021
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  5, 1240, 1203,   79,  127,   -37,   -74 }, // plane_cuphead_revive_0022
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3, 1599, 1292,  361,  380,  -232,  -245 }, // plane_cuphead_revive_finale_0002
    {  4,    2,    2,  339,  380,  -196,  -203 }, // plane_cuphead_revive_finale_0003
    {  3, 1376, 1704,  206,  334,  -126,  -182 }, // plane_cuphead_revive_finale_0004
    {  5,  147, 1044,  146,  200,  -110,  -143 }, // plane_cuphead_revive_finale_0005
    {  5, 1826,  412,  110,  111,   -73,  -106 }, // plane_cuphead_revive_finale_0006
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3,  246, 1292,  351,  482,  -172,  -285 }, // plane_cuphead_revive_finale_0001
    {  3, 1599, 1292,  361,  380,  -232,  -245 }, // plane_cuphead_revive_finale_0002
    {  4,    2,    2,  339,  380,  -196,  -203 }, // plane_cuphead_revive_finale_0003
    {  3, 1376, 1704,  206,  334,  -126,  -182 }, // plane_cuphead_revive_finale_0004
    {  5,  147, 1044,  146,  200,  -110,  -143 }, // plane_cuphead_revive_finale_0005
    {  5, 1826,  412,  110,  111,   -73,  -106 }, // plane_cuphead_revive_finale_0006
    {  5,  995,  150,  100,  145,   -45,   -83 }, // cuphead_plane_ghost_0001
    {  5,  642, 1260,   96,  144,   -43,   -83 }, // cuphead_plane_ghost_0002
    {  5,  587, 1789,   94,  144,   -40,   -84 }, // cuphead_plane_ghost_0003
    {  5,  897,  376,   92,  146,   -40,   -85 }, // cuphead_plane_ghost_0004
    {  5,  683, 1768,   92,  143,   -41,   -84 }, // cuphead_plane_ghost_0005
    {  5,  773, 1388,   92,  142,   -43,   -83 }, // cuphead_plane_ghost_0006
    {  5,  876, 1839,   96,  140,   -46,   -81 }, // cuphead_plane_ghost_0007
    {  5,  867, 1388,   96,  141,   -43,   -82 }, // cuphead_plane_ghost_0008
    {  5,  576, 1476,   99,  144,   -42,   -83 }, // cuphead_plane_ghost_0009
    {  5,  719, 1100,   96,  144,   -39,   -83 }, // cuphead_plane_ghost_0010
    {  5, 1016,  518,   94,  143,   -36,   -82 }, // cuphead_plane_ghost_0011
    {  5, 1049,    2,   93,  145,   -34,   -82 }, // cuphead_plane_ghost_0012
    {  5,  601, 1622,   94,  144,   -33,   -83 }, // cuphead_plane_ghost_0013
    {  5,  677, 1406,   94,  144,   -33,   -82 }, // cuphead_plane_ghost_0014
    {  5, 1097,  149,   89,  139,   -32,   -82 }, // cuphead_plane_ghost_0015
    {  5,  974, 1753,   90,  136,   -31,   -80 }, // cuphead_plane_ghost_0016
    {  5,  974, 1891,   90,  136,   -30,   -80 }, // cuphead_plane_ghost_0017
    {  3,  998,  480,   94,  133,   -31,   -80 }, // cuphead_plane_ghost_0018
    {  5, 1097,  788,  100,  129,   -36,   -79 }, // cuphead_plane_ghost_0019
    {  5, 1173,  653,  100,  129,   -39,   -78 }, // cuphead_plane_ghost_0020
    {  5, 1112,  518,  102,  133,   -43,   -80 }, // cuphead_plane_ghost_0021
    {  5, 1188,  129,  101,  137,   -43,   -80 }, // cuphead_plane_ghost_0022
    {  5, 1057, 1439,  101,  139,   -45,   -80 }, // cuphead_plane_ghost_0023
    {  5,  934,  672,  102,  143,   -45,   -82 }, // cuphead_plane_ghost_0024
    {  0, 1566, 2024,   98,   16,   -50,   -10 }, // schmup_peashot_bullet_B_0001
    {  0, 1366, 2025,   98,   19,   -50,   -10 }, // schmup_peashot_bullet_B_0002
    {  0, 1666, 2004,   97,   19,   -50,   -10 }, // schmup_peashot_bullet_B_0003
    {  0, 1764, 2025,   93,   18,   -50,   -10 }, // schmup_peashot_bullet_C_0001
    {  0, 1367, 2004,   98,   19,   -50,   -10 }, // schmup_peashot_bullet_C_0002
    {  0, 1943, 1796,  100,   19,   -50,   -10 }, // schmup_peashot_bullet_C_0003
    {  1, 1517, 2022,   23,   24,   -13,    -9 }, // schmup_peashot_hit_spark_0001
    {  2, 1458, 2002,   44,   44,   -22,   -22 }, // schmup_peashot_hit_spark_0002
    {  1, 1596,  369,   56,   51,   -30,   -28 }, // schmup_peashot_hit_spark_0003
    {  1, 1316, 1980,   63,   59,   -33,   -32 }, // schmup_peashot_hit_spark_0004
    {  3, 1978, 1721,   66,   67,   -35,   -35 }, // schmup_peashot_hit_spark_0005
    {  5,  995,  297,   70,   71,   -38,   -38 }, // schmup_peashot_hit_spark_0006
    {  5, 1976, 1306,   70,   70,   -38,   -37 }, // schmup_peashot_hit_spark_0007
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  4, 1977, 1555,   69,   66,   -35,   -35 }, // schmup_peashot_hit_spark_0008
    {  0, 1467, 1984,   98,   17,   -50,   -10 }, // mm_schmup_peashot_bullet_A_0001
    {  0, 1265, 2025,   99,   19,   -50,   -10 }, // mm_schmup_peashot_bullet_A_0002
    {  0, 1765, 2004,   73,   16,   -26,   -10 }, // mm_schmup_peashot_bullet_A_0003
    {  0, 1567, 2004,   96,   15,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0001
    {  0, 1467, 2004,   98,   18,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0002
    {  0, 1666, 2025,   96,   19,   -50,   -10 }, // mm_schmup_peashot_bullet_B_0003
    {  0, 1567, 1984,   73,   17,   -32,   -10 }, // mm_schmup_peashot_bullet_C_0001
    {  0, 1466, 2025,   98,   19,   -50,   -10 }, // mm_schmup_peashot_bullet_C_0002
    {  0, 1265, 2004,  100,   19,   -50,   -10 }, // mm_schmup_peashot_bullet_C_0003
    {  0, 1265, 1984,   99,   18,   -50,   -10 }, // schmup_peashot_bullet_A_0001
    {  0, 1840, 1796,  101,   19,   -50,   -10 }, // schmup_peashot_bullet_A_0002
    {  0, 1366, 1984,   99,   17,   -50,   -10 }, // schmup_peashot_bullet_A_0003
    {  2, 1332, 2002,   77,   44,   -50,   -31 }, // cuphead_schmup_shrink_idle_straight_0001
    {  1,  996, 1980,   78,   43,   -49,   -31 }, // cuphead_schmup_shrink_idle_straight_0002
    {  1,  590, 1980,   80,   43,   -50,   -31 }, // cuphead_schmup_shrink_idle_straight_0003
    {  1, 1076, 1980,   78,   43,   -49,   -31 }, // cuphead_schmup_shrink_idle_straight_0004
    {  1, 1156, 1980,   78,   41,   -49,   -32 }, // cuphead_schmup_shrink_trans_up_0006
    {  1,  915, 1980,   79,   41,   -50,   -32 }, // cuphead_schmup_shrink_trans_up_0007
    {  1,  834, 1980,   79,   46,   -50,   -33 }, // cuphead_schmup_shrink_trans_up_0008
    {  1,  508, 1980,   80,   46,   -51,   -31 }, // cuphead_schmup_shrink_trans_up_0009
    {  1, 1885, 1885,   80,   50,   -51,   -33 }, // cuphead_schmup_shrink_trans_up_0010
    {  1, 1967, 1885,   79,   53,   -51,   -34 }, // cuphead_schmup_shrink_trans_up_0011
    {  3,  225, 1996,   76,   47,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0005
    {  4, 1940, 1983,   75,   51,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0007
    {  4, 1313,  261,   73,   52,   -45,   -29 }, // cuphead_schmup_shrink_trans_down_0008
    {  4, 1863, 1983,   75,   52,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0009
    {  4, 1033, 1281,   76,   54,   -48,   -30 }, // cuphead_schmup_shrink_trans_down_0010
    {  4, 1786, 1983,   75,   56,   -47,   -31 }, // cuphead_schmup_shrink_trans_down_0011
    {  4, 1631, 1983,   76,   56,   -48,   -36 }, // cuphead_schmup_shrink_idle_up_0001
    {  1,  672, 1980,   79,   54,   -50,   -35 }, // cuphead_schmup_shrink_idle_up_0002
    {  1,  753, 1980,   79,   54,   -50,   -35 }, // cuphead_schmup_shrink_idle_up_0003
    {  1,  426, 1980,   80,   54,   -51,   -35 }, // cuphead_schmup_shrink_idle_up_0004
    {  4, 1709, 1983,   75,   57,   -48,   -31 }, // cuphead_schmup_shrink_idle_down_0001
    {  2, 1676, 1352,   76,   57,   -49,   -31 }, // cuphead_schmup_shrink_idle_down_0002
    {  2, 1439, 1352,   77,   56,   -49,   -31 }, // cuphead_schmup_shrink_idle_down_0003
    {  2, 1518, 1352,   77,   54,   -49,   -30 }, // cuphead_schmup_shrink_idle_down_0004
    {  1,  508, 1980,   80,   46,   -51,   -31 }, // cuphead_schmup_shrink_trans_up_0009
    {  1,  915, 1980,   79,   41,   -50,   -32 }, // cuphead_schmup_shrink_trans_up_0007
    {  0, 1859, 2004,   80,   40,   -51,   -30 }, // cuphead_schmup_shrink_trans_up_0005
    {  1, 1236, 1980,   78,   39,   -49,   -30 }, // cuphead_schmup_shrink_trans_up_0003
    {  4, 1863, 1983,   75,   52,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0009
    {  4, 1940, 1983,   75,   51,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0007
    {  3,  225, 1996,   76,   47,   -48,   -29 }, // cuphead_schmup_shrink_trans_down_0005
    {  2, 1687, 2001,   77,   45,   -49,   -30 }, // cuphead_schmup_shrink_trans_down_0003
    {  5,  155,  838,  183,  199,   -89,  -113 }, // cuphead_plane_parry_0007
    {  4, 1254,  874,   76,   80,   -31,   -29 }, // small_cloud_fx_0001
    {  5,  464,  978,  133,  150,   -57,   -66 }, // small_cloud_fx_0002
    {  4, 1272, 1772,  247,  245,  -109,  -113 }, // small_cloud_fx_0003
    {  4, 1130, 1281,  283,  270,  -128,  -133 }, // small_cloud_fx_0004
    {  4, 1033,  988,  297,  291,  -135,  -146 }, // small_cloud_fx_0005
    {  4, 1138,  330,  303,  302,  -140,  -154 }, // small_cloud_fx_0006
    {  4,  556, 1711,  319,  306,  -145,  -152 }, // small_cloud_fx_0007
    {  4, 1313,    2,  303,  257,  -143,  -129 }, // small_cloud_fx_0008
    {  4, 1254,  634,  294,  238,  -139,  -120 }, // small_cloud_fx_0009
    {  4, 1733,  418,  285,  227,  -134,  -115 }, // small_cloud_fx_0010
    {  4, 1616, 1081,  262,  213,  -126,  -115 }, // small_cloud_fx_0011
    {  3,    2, 1861,  221,  185,   -97,  -117 }, // small_cloud_fx_0012
    {  2,    2, 1904,  216,  105,   -93,   -68 }, // small_cloud_fx_0013
    {  5, 1428, 1416,  107,  107,   -99,   -53 }, // pink_blimp_star_c_0001
    {  5, 1538, 1216,  108,  105,  -100,   -49 }, // pink_blimp_star_c_0002
    {  5, 1321, 1316,  105,  108,   -97,   -54 }, // pink_blimp_star_c_0003
    {  5, 1292, 1426,  106,  107,  -100,   -54 }, // pink_blimp_star_c_0004
    {  5, 1568,  722,  110,  106,  -101,   -52 }, // pink_blimp_star_c_0005
    {  5, 1855, 1717,  104,   99,   -93,   -48 }, // pink_blimp_star_c_0006
    {  5, 1655, 1015,  109,  103,   -98,   -50 }, // pink_blimp_star_c_0007
    {  5, 1755, 1509,  106,  103,   -97,   -48 }, // pink_blimp_star_c_0008
    {  5, 1321, 1206,  107,  108,   -98,   -54 }, // pink_blimp_star_c_0009
    {  5, 1430, 1206,  106,  108,   -98,   -56 }, // pink_blimp_star_c_0010
    {  5, 1526, 1029,  102,  109,   -98,   -53 }, // pink_blimp_star_c_0011
    {  5, 1643, 1603,  103,  106,   -97,   -46 }, // pink_blimp_star_c_0012
    {  5, 1202, 1741,  104,  103,   -97,   -49 }, // pink_blimp_star_c_0013
    {  1,  260, 1980,   82,   66,   -30,   -34 }, // pink_blimp_star_fx_0001
    {  1,  163, 1980,   95,   65,   -27,   -32 }, // pink_blimp_star_fx_0002
    {  2, 1348, 1352,   89,   67,   -14,   -32 }, // pink_blimp_star_fx_0003
    {  1, 1960, 1244,   84,   59,     5,   -31 }, // pink_blimp_star_fx_0004
    {  1,  344, 1980,   80,   59,    18,   -31 }, // pink_blimp_star_fx_0005
    {  0, 1011, 1984,  136,   52,   -30,   -27 }, // pink_blimp_star_fx_0006
    {  3,  303, 1996,   62,   48,   -32,   -24 }, // pink_blimp_star_fx_0007
    {  2, 1597, 1352,   77,   52,   -33,   -24 }, // pink_blimp_star_fx_0008
    {  0, 1265, 1984,   99,   18,   -50,   -10 }, // schmup_peashot_bullet_A_0001
    {  0, 1840, 1796,  101,   19,   -50,   -10 }, // schmup_peashot_bullet_A_0002
    {  0, 1366, 1984,   99,   17,   -50,   -10 }, // schmup_peashot_bullet_A_0003
    {  3, 1978, 1660,   68,   59,   -16,   -31 }, // plane_shoot_spark_0001
    {  4, 1977, 1623,   69,   60,   -15,   -35 }, // plane_shoot_spark_0002
    {  5,  340,  978,   72,   58,   -16,   -35 }, // plane_shoot_spark_0003
    {  1, 1985,  439,   61,   47,   -15,   -26 }, // plane_shoot_spark_0004
    {  0, 1657, 1859,  332,   66,  -175,   -37 }, // player_schmup_morph_fx_shrink_0001
    {  0,  364, 1984,  349,   52,  -183,   -32 }, // player_schmup_morph_fx_shrink_0002
    {  0,    2, 1984,  360,   58,  -189,   -50 }, // player_schmup_morph_fx_shrink_0003
    {  0, 1657, 1832,  365,   25,  -190,   -17 }, // player_schmup_morph_fx_shrink_0004
    {  1,    2,  534, 1540,  900,  -770,  -450 }, // blimp_sky
    { 24,    2, 1025, 1783,  898,  -892,  -449 }, // blimp_sky_night
    {  1,    2,  154, 1592,  378,  -798,  -189 }, // blimp_clouds_0001
    {  3,    2,  237, 1047,  241,  -524,  -122 }, // blimp_clouds_0002
    {  0,    2, 1151, 1851,  301,  -926,  -150 }, // blimp_clouds_0003
    {  0,    2, 1454, 1836,  376,  -918,  -188 }, // blimp_clouds_0004
    {  0,    2,    2, 2044,  322, -1020,  -161 }, // blimp_clouds_0005
    { 25,    2,  965, 1388,  289,  -694,  -144 }, // blimp_clouds_night_0001
    { 26, 1165, 1091,  856,  282,  -428,  -141 }, // blimp_clouds_night_0002
    { 28,    2, 1598,  826,  362,  -413,  -181 }, // blimp_clouds_night_0003
    { 27,    2,    2, 1033,  282,  -516,  -141 }, // blimp_clouds_night_0004
    {  1,    2,    2, 1652,  150,  -826,   -77 }, // blimp_mist_0001
    {  0,    2, 1832, 1653,  150,  -826,   -77 }, // blimp_mist_0002
    {  2,    2,  277, 1254,  150,  -627,   -75 }, // blimp_mist_0003
    { 23,    2,  660, 2043,  157, -1021,   -78 }, // blimp_mist_night_0001
    { 23,    2, 1022, 1838,  175,  -919,   -88 }, // blimp_mist_night_0002
    {  0,    2,  326, 2043,  265, -1022,  -265 }, // blimp_dark_hills
    { 23,    2,    2, 2043,  255, -1022,  -132 }, // blimp_dark_hills_night
    {  0,    2, 1029, 2043,  120, -1022,  -120 }, // blimp_light_hills
    { 23,    2,  259, 2043,  199, -1022,   -99 }, // blimp_light_hills_night
    { 24,    2,    2, 1784,  531,  -892,  -450 }, // blimp_stars_night_0001
    { 23,    2, 1199, 1784,  773,  -892,  -450 }, // blimp_stars_night_0002
    { 24,    2,  535, 1784,  488,  -892,  -450 }, // blimp_stars_night_0003
    { 25,    2,  393, 1433,  285,  -828,  -442 }, // blimp_twinkle_night_0001
    { 25,    2, 1515, 1344,  529,  -652,  -444 }, // blimp_twinkle_night_0002
    { 25,    2,    2, 1436,  389,  -751,  -432 }, // blimp_twinkle_night_0003
    {  2,    2,  677, 1205,  285,  -602,  -285 }, // blimp_medium_forest_0001
    { 26,    2,  514, 1204,  285,  -602,  -285 }, // blimp_medium_forest_night_0001
    {  2,    2,    2, 1263,  273,  -630,  -273 }, // blimp_medium_forest_0002
    { 26,    2,    2, 1264,  262,  -631,  -262 }, // blimp_medium_forest_night_0002
    {  2, 1241,  429,  752,  227,  -376,  -227 }, // blimp_medium_forest_0003
    { 26, 1152, 1481,  749,  227,  -376,  -227 }, // blimp_medium_forest_night_0003
    {  2,    2, 1421, 1152,  242,  -574,  -242 }, // blimp_medium_forest_0004
    { 26,    2, 1237, 1153,  242,  -575,  -242 }, // blimp_medium_forest_night_0004
    {  4,  832, 1338,  296,  298,  -148,  -298 }, // blimp_small_forest_A_0000
    { 36, 1550,    2,  296,  298,  -148,  -298 }, // blimp_small_forest_A_night_0000
    {  2,    2, 1665, 1148,  236,  -574,  -236 }, // blimp_small_forest_A_0001
    { 26,    2, 1481, 1148,  236,  -574,  -236 }, // blimp_small_forest_A_night_0001
    {  2, 1156, 1421,  637,  208,  -317,  -208 }, // blimp_small_forest_A_0002
    { 26, 1268,    2,  620,  209,  -315,  -209 }, // blimp_small_forest_A_night_0002
    {  3, 1953,  797,   93,  219,   -46,  -219 }, // blimp_small_forest_A_0002b
    { 26, 1890,    2,   91,  217,   -44,  -217 }, // blimp_small_forest_A_night_0002b
    {  2, 1267,    2,  739,  245,  -368,  -245 }, // blimp_small_forest_A_0003
    { 26, 1241,  266,  741,  245,  -368,  -245 }, // blimp_small_forest_A_night_0003
    {  2,    2, 1255, 1180,  164,  -587,  -164 }, // blimp_small_forest_A_0004
    { 26,    2, 1091, 1161,  144,  -577,  -144 }, // blimp_small_forest_A_night_0004
    {  4,    2, 1008,  146,  358,   -73,  -358 }, // blimp_large_forest_0000
    { 29, 1833,    2,  146,  358,   -73,  -358 }, // blimp_large_forest_night_0000
    {  2,    2,  964, 1189,  289,  -596,  -289 }, // blimp_large_forest_0001
    { 26,    2,  801, 1190,  288,  -594,  -288 }, // blimp_large_forest_night_0001
    {  3,    2,    2, 1097,  233,  -547,  -233 }, // blimp_large_forest_0002
    { 26,    2, 1719, 1097,  231,  -547,  -231 }, // blimp_large_forest_night_0002
    {  4,  365,  743,  112,  263,   -56,  -263 }, // blimp_large_forest_0002b
    { 23, 1788, 1773,  112,  266,   -56,  -266 }, // blimp_large_forest_night_0002b
    {  1,    2, 1436, 1421,  283,  -711,  -283 }, // blimp_large_forest_0003
    { 25,    2,  680, 1415,  283,  -709,  -283 }, // blimp_large_forest_night_0003
    {  1, 1960, 1080,   82,  162,   -41,  -162 }, // blimp_large_forest_0003b
    { 26, 1896,  763,   80,  165,   -39,  -165 }, // blimp_large_forest_night_0003b
    {  1,    2, 1721, 1378,  257,  -689,  -257 }, // blimp_large_forest_0004
    { 25,    2, 1256, 1378,  257,  -691,  -257 }, // blimp_large_forest_night_0004
    {  2, 1209,  677,  835,  247,  -418,  -247 }, // blimp_small_forest_B_0001
    { 26, 1208,  514,  835,  247,  -418,  -247 }, // blimp_small_forest_B_night_0001
    {  2, 1152, 1665,  654,  196,  -327,  -196 }, // blimp_small_forest_B_0002
    { 25, 1348, 1777,  654,  196,  -327,  -196 }, // blimp_small_forest_B_night_0002
    {  3, 1101,    2,  928,  199,  -466,  -199 }, // blimp_small_forest_B_0003
    { 26, 1101, 1719,  906,  176,  -452,  -176 }, // blimp_small_forest_B_night_0003
    {  2,    2,  429, 1237,  246,  -620,  -246 }, // blimp_small_forest_B_0004
    { 26,    2,  266, 1237,  246,  -620,  -246 }, // blimp_small_forest_B_night_0004
    {  0,    2,  593, 2043,  226, -1022,  -226 }, // blimp_main_ground_0001
    { 23,    2,  819, 2025,  201, -1006,  -201 }, // blimp_main_ground_night_0001
    {  0,    2,  821, 2043,  206, -1021,  -206 }, // blimp_main_ground_0002
    { 23,    2,  460, 2043,  198, -1021,  -198 }, // blimp_main_ground_night_0002
    {  2, 1886,  926,  115,  406,   -58,  -406 }, // blimp_foreground_bunny
    { 29, 1916, 1445,  115,  406,   -58,  -406 }, // blimp_foreground_bunny_ears_night
    {  4, 1415, 1296,  201,  250,  -100,  -250 }, // blimp_foreground_instrument
    { 27, 1563,  803,  200,  251,  -100,  -251 }, // blimp_foreground_instrument_night
    {  3, 1828,  797,  123,  485,   -62,  -485 }, // blimp_foreground_mirror
    { 27, 1810, 1540,  123,  485,   -62,  -485 }, // blimp_foreground_mirror_night
    {  4, 1164, 1772,  106,  249,   -53,  -249 }, // blimp_foreground_reciever
    { 23, 1902, 1773,  106,  249,   -53,  -249 }, // blimp_foreground_reciever_night
    {  4,  343,    2,  178,  365,   -89,  -365 }, // blimp_foreground_sock
    { 29,  428, 1609,  178,  365,   -89,  -365 }, // blimp_foreground_sock_night
    {  3,  629,  999,  134,  283,   -67,  -283 }, // blimp_foreground_tower
    { 26, 1903, 1375,  134,  283,   -67,  -283 }, // blimp_foreground_tower_night
    { 41,  409,  239,  47,  50,   -21,   -27 }, // a_blimp_enemy_piece_A_0001
    { 41,  884,    2,  66,  23,   -24,   -11 }, // a_blimp_enemy_piece_A_0002
    { 41,  645,  386,  48,  48,   -20,   -19 }, // a_blimp_enemy_piece_A_0003
    { 41,  911,   77,  26,  62,   -12,   -25 }, // a_blimp_enemy_piece_A_0004
    { 41,  671,  439,  46,  46,   -22,   -19 }, // a_blimp_enemy_piece_A_0005
    { 41,  597,  169,  59,  41,   -36,   -22 }, // a_blimp_enemy_piece_A_0006
    { 41,  927,  260,  41,  56,   -22,   -33 }, // a_blimp_enemy_piece_A_0007
    { 41,  949,   28,  26,  63,   -14,   -37 }, // a_blimp_enemy_piece_A_0008
    { 41,  834,  344,  42,  53,   -29,   -28 }, // a_blimp_enemy_piece_B_0001
    { 41,  770,  361,  52,  47,   -25,   -30 }, // a_blimp_enemy_piece_B_0002
    { 41,  884,   27,  63,  48,   -33,   -24 }, // a_blimp_enemy_piece_B_0003
    { 41,  560,  296,  51,  53,   -25,   -21 }, // a_blimp_enemy_piece_B_0004
    { 41,  658,  169,  38,  59,   -20,   -29 }, // a_blimp_enemy_piece_B_0005
    { 41,  463,  193,  55,  42,   -32,   -21 }, // a_blimp_enemy_piece_B_0006
    { 41,  805,  260,  56,  43,   -33,   -19 }, // a_blimp_enemy_piece_B_0007
    { 41,  628,  281,  54,  43,   -34,   -26 }, // a_blimp_enemy_piece_B_0008
    { 41,  719,  459,  46,  45,   -28,   -25 }, // a_blimp_enemy_piece_C_0001
    { 41,  309,  198,  51,  46,   -28,   -21 }, // a_blimp_enemy_piece_C_0002
    { 41,  972,  519,  42,  43,   -23,   -19 }, // a_blimp_enemy_piece_C_0003
    { 41,  695,  389,  36,  48,   -23,   -23 }, // a_blimp_enemy_piece_C_0004
    { 41,  309,  246,  38,  51,   -19,   -21 }, // a_blimp_enemy_piece_C_0005
    { 41,  907,  468,  30,  46,   -20,   -21 }, // a_blimp_enemy_piece_C_0006
    { 41,  811,  494,  40,  46,   -22,   -19 }, // a_blimp_enemy_piece_C_0007
    { 41,  580,  432,  42,  48,   -26,   -21 }, // a_blimp_enemy_piece_C_0008
    { 41,  698,  229,  47,  56,   -27,   -25 }, // a_blimp_enemy_piece_D_0001
    { 41,  409,  291,  41,  50,   -24,   -24 }, // a_blimp_enemy_piece_D_0002
    { 41,  211,  198,  47,  51,   -23,   -25 }, // a_blimp_enemy_piece_D_0003
    { 41,  684,  287,  54,  42,   -29,   -19 }, // a_blimp_enemy_piece_D_0004
    { 41,  970,  260,  45,  55,   -23,   -25 }, // a_blimp_enemy_piece_D_0005
    { 41,  972,  374,  39,  52,   -23,   -24 }, // a_blimp_enemy_piece_D_0006
    { 41,  634,  230,  54,  49,   -29,   -23 }, // a_blimp_enemy_piece_D_0007
    { 41,  753,  197,  58,  48,   -30,   -25 }, // a_blimp_enemy_piece_D_0008
    { 41,  918,  364,  52,  48,   -24,   -24 }, // a_blimp_enemy_piece_E_0001
    { 41,  520,  193,  55,  35,   -26,   -15 }, // a_blimp_enemy_piece_E_0002
    { 41,  545,  351,  48,  49,   -21,   -25 }, // a_blimp_enemy_piece_E_0003
    { 41,  613,  326,  49,  53,   -25,   -29 }, // a_blimp_enemy_piece_E_0004
    { 41,  824,  399,  52,  45,   -29,   -21 }, // a_blimp_enemy_piece_E_0005
    { 41,  972,  478,  44,  39,   -23,   -18 }, // a_blimp_enemy_piece_E_0006
    { 41,  767,  459,  42,  46,   -25,   -21 }, // a_blimp_enemy_piece_E_0007
    { 41,  878,  344,  38,  53,   -16,   -21 }, // a_blimp_enemy_piece_E_0008
    { 41,  362,  239,  45,  51,   -18,   -27 }, // b_blimp_enemy_piece_A_0001
    { 41,  952,    2,  65,  24,   -23,   -11 }, // b_blimp_enemy_piece_A_0002
    { 41,  493,  379,  48,  49,   -18,   -19 }, // b_blimp_enemy_piece_A_0003
    { 41,  884,   77,  25,  63,   -11,   -25 }, // b_blimp_enemy_piece_A_0004
    { 41,  624,  436,  45,  47,   -21,   -19 }, // b_blimp_enemy_piece_A_0005
    { 41,  910,  142,  58,  42,   -35,   -22 }, // b_blimp_enemy_piece_A_0006
    { 41,  970,  142,  40,  58,   -21,   -34 }, // b_blimp_enemy_piece_A_0007
    { 41,  977,   28,  26,  63,   -13,   -36 }, // b_blimp_enemy_piece_A_0008
    { 41,  519,  286,  39,  54,   -26,   -28 }, // b_blimp_enemy_piece_B_0001
    { 41,  715,  339,  53,  48,   -24,   -30 }, // b_blimp_enemy_piece_B_0002
    { 41,  939,   93,  61,  47,   -30,   -24 }, // b_blimp_enemy_piece_B_0003
    { 41,  520,  230,  50,  54,   -24,   -21 }, // b_blimp_enemy_piece_B_0004
    { 41,  815,  135,  37,  60,   -19,   -29 }, // b_blimp_enemy_piece_B_0005
    { 41,  572,  249,  54,  45,   -31,   -23 }, // b_blimp_enemy_piece_B_0006
    { 41,  920,  318,  55,  44,   -32,   -19 }, // b_blimp_enemy_piece_B_0007
    { 41,  406,  193,  55,  44,   -33,   -26 }, // b_blimp_enemy_piece_B_0008
    { 41,  815,  446,  46,  46,   -27,   -25 }, // b_blimp_enemy_piece_C_0001
    { 41,  458,  289,  50,  47,   -27,   -21 }, // b_blimp_enemy_piece_C_0002
    { 41,  853,  516,  41,  43,   -22,   -18 }, // b_blimp_enemy_piece_C_0003
    { 41,  543,  402,  35,  49,   -22,   -23 }, // b_blimp_enemy_piece_C_0004
    { 41,  878,  414,  39,  52,   -18,   -21 }, // b_blimp_enemy_piece_C_0005
    { 41,  939,  478,  31,  45,   -19,   -19 }, // b_blimp_enemy_piece_C_0006
    { 41,  733,  410,  39,  47,   -21,   -19 }, // b_blimp_enemy_piece_C_0007
    { 41,  774,  410,  39,  47,   -23,   -21 }, // b_blimp_enemy_piece_C_0008
    { 41,  969,  202,  46,  56,   -26,   -26 }, // b_blimp_enemy_piece_D_0001
    { 41,  452,  338,  39,  50,   -22,   -25 }, // b_blimp_enemy_piece_D_0002
    { 41,  260,  198,  47,  51,   -25,   -26 }, // b_blimp_enemy_piece_D_0003
    { 41,  740,  295,  54,  42,   -29,   -20 }, // b_blimp_enemy_piece_D_0004
    { 41,  977,  317,  43,  55,   -23,   -26 }, // b_blimp_enemy_piece_D_0005
    { 41,  919,  414,  39,  52,   -23,   -25 }, // b_blimp_enemy_piece_D_0006
    { 41,  463,  237,  54,  50,   -29,   -25 }, // b_blimp_enemy_piece_D_0007
    { 41,  869,  238,  56,  48,   -30,   -26 }, // b_blimp_enemy_piece_D_0008
    { 41,  960,  428,  51,  48,   -24,   -25 }, // b_blimp_enemy_piece_E_0001
    { 41,  577,  212,  55,  35,   -26,   -16 }, // b_blimp_enemy_piece_E_0002
    { 41,  595,  381,  48,  49,   -21,   -26 }, // b_blimp_enemy_piece_E_0003
    { 41,  664,  331,  49,  53,   -25,   -30 }, // b_blimp_enemy_piece_E_0004
    { 41,  349,  292,  50,  44,   -29,   -22 }, // b_blimp_enemy_piece_E_0005
    { 41,  896,  525,  43,  39,   -23,   -19 }, // b_blimp_enemy_piece_E_0006
    { 41,  863,  468,  42,  46,   -25,   -22 }, // b_blimp_enemy_piece_E_0007
    { 41,  796,  305,  36,  54,   -16,   -23 }, // b_blimp_enemy_piece_E_0008
    { 41,  910,  186,  57,  50,   -33,   -22 }, // b_blimp_enemy_piece_F_0001
    { 41,  753,  135,  60,  60,   -32,   -31 }, // b_blimp_enemy_piece_F_0002
    { 41,  698,  169,  53,  58,   -27,   -27 }, // b_blimp_enemy_piece_F_0003
    { 41,  863,  288,  55,  54,   -34,   -21 }, // b_blimp_enemy_piece_F_0004
    { 41,  747,  247,  56,  46,   -32,   -17 }, // b_blimp_enemy_piece_F_0005
    { 41,  813,  202,  54,  56,   -32,   -26 }, // b_blimp_enemy_piece_F_0006
    { 41,  854,  142,  54,  58,   -29,   -27 }, // b_blimp_enemy_piece_F_0007
    { 41,  493,  342,  50,  35,   -24,   -11 }, // b_blimp_enemy_piece_F_0008
    { 41,  753,    2, 129, 131,   -69,   -67 }, // sagg_arrow_fx_0001
    { 41,  597,    2, 154, 165,   -87,   -93 }, // sagg_arrow_fx_0002
    { 41,  406,    2, 189, 189,  -108,  -106 }, // sagg_arrow_fx_0003
    { 41,  211,    2, 193, 194,  -108,  -107 }, // sagg_arrow_fx_0004
    { 41,    2,    2, 207, 203,  -113,  -112 }, // sagg_arrow_fx_0005
};
#endif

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
