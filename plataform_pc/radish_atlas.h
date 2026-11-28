#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_shared.py

const int RADISH_ATLAS_PAGES = 1;

enum RadishAnim {
    RADISH_INTRO = 0,
    RADISH_MOVE = 1,
    RADISH_DEATH = 2,
    RADISH_POOF = 3,
    RADISH_BIT_A = 4,
    RADISH_BIT_B = 5,
    RADISH_BIT_C = 6,
    RADISH_BIT_D = 7,
    RADISH_ANIM_COUNT = 8
};

static const SpriteAnimDef RADISH_ANIMS[RADISH_ANIM_COUNT] = {
    {  0, 10, 5.2f, false }, // RADISH_INTRO
    { 10,  4, 12.0f, true  }, // RADISH_MOVE
    { 14, 12, 12.0f, true  }, // RADISH_DEATH
    { 26, 17, 24.0f, false }, // RADISH_POOF
    { 43,  8, 24.0f, true  }, // RADISH_BIT_A
    { 51,  8, 24.0f, true  }, // RADISH_BIT_B
    { 59,  8, 24.0f, true  }, // RADISH_BIT_C
    { 67,  8, 24.0f, true  }, // RADISH_BIT_D
};

static const SpriteFrame RADISH_FRAMES[75] = {
    { 0, 392, 521,  58,  54,  226,   54 }, // radish_intro_0001
    { 0, 495, 1750, 135, 239,  170, -146 }, // radish_intro_0004
    { 0,   2, 637, 187, 312,   51, -241 }, // radish_intro_0007
    { 0, 268, 1772, 225, 264,  -29, -179 }, // radish_intro_0010
    { 0, 683, 520, 207, 160,  -42,  -65 }, // radish_intro_0013
    { 0,   2, 951, 169, 282,  -53, -196 }, // radish_intro_0016
    { 0,   2,   2, 158, 316,  -47, -232 }, // radish_intro_0019
    { 0,   2, 320, 140, 315,  -42, -234 }, // radish_intro_0022
    { 0, 144, 320, 149, 288,  -60, -204 }, // radish_intro_0025
    { 0, 672, 1006, 207,  94,  -98,   -6 }, // radish_intro_0028
    { 0, 562, 244, 221, 139, -116,  -48 }, // radish_move_0001
    { 0, 452, 731, 224, 135, -109,  -48 }, // radish_move_0002
    { 0, 672, 868, 213, 136, -110,  -46 }, // radish_move_0003
    { 0, 562, 385, 219, 133, -110,  -44 }, // radish_move_0004
    { 0, 785, 214, 200, 176,  -90,  -71 }, // radish_death_0001
    { 0, 632, 1817, 198, 173,  -88,  -70 }, // radish_death_0002
    { 0, 632, 1638, 198, 177,  -87,  -70 }, // radish_death_0003
    { 0, 733, 1292, 198, 170,  -88,  -68 }, // radish_death_0004
    { 0, 532, 1292, 199, 171,  -89,  -67 }, // radish_death_0005
    { 0, 733, 1464, 196, 171,  -85,  -68 }, // radish_death_0006
    { 0, 749, 1102, 196, 181,  -85,  -77 }, // radish_death_0007
    { 0, 887, 682, 196, 174,  -86,  -70 }, // radish_death_0008
    { 0, 909,   2, 200, 170,  -88,  -67 }, // radish_death_0009
    { 0, 887, 858, 196, 171,  -86,  -67 }, // radish_death_0010
    { 0, 683, 682, 202, 172,  -91,  -67 }, // radish_death_0011
    { 0, 532, 1465, 199, 171,  -88,  -68 }, // radish_death_0012
    { 0, 1111,   2, 136, 125,  -65,  -64 }, // merdusa_pufferfish_deathpoof_0001
    { 0, 987, 174, 168, 148,  -84,  -72 }, // merdusa_pufferfish_deathpoof_0002
    { 0, 892, 392, 191, 167,  -95,  -79 }, // merdusa_pufferfish_deathpoof_0003
    { 0, 532, 1104, 215, 186, -111,  -89 }, // merdusa_pufferfish_deathpoof_0004
    { 0, 452, 521, 229, 208, -115, -102 }, // merdusa_pufferfish_deathpoof_0005
    { 0, 432, 880, 238, 222, -118, -108 }, // merdusa_pufferfish_deathpoof_0006
    { 0, 446,   2, 243, 240, -114, -117 }, // merdusa_pufferfish_deathpoof_0007
    { 0, 162,   2, 282, 250, -150, -124 }, // merdusa_pufferfish_deathpoof_0008
    { 0, 269, 1488, 261, 260, -126, -131 }, // merdusa_pufferfish_deathpoof_0009
    { 0, 267, 1227, 263, 259, -125, -133 }, // merdusa_pufferfish_deathpoof_0010
    { 0, 191, 610, 259, 268, -124, -134 }, // merdusa_pufferfish_deathpoof_0011
    { 0,   2, 1235, 263, 276, -130, -139 }, // merdusa_pufferfish_deathpoof_0012
    { 0, 295, 254, 265, 265, -131, -139 }, // merdusa_pufferfish_deathpoof_0013
    { 0, 173, 951, 257, 274, -130, -141 }, // merdusa_pufferfish_deathpoof_0014
    { 0,   2, 1772, 264, 252, -132, -145 }, // merdusa_pufferfish_deathpoof_0015
    { 0,   2, 1513, 265, 257, -134, -145 }, // merdusa_pufferfish_deathpoof_0016
    { 0, 691,   2, 216, 210,  -82, -122 }, // merdusa_pufferfish_deathpoof_0017
    { 0, 1163, 255,  73,  70,  -40,  -30 }, // a_radish_bits_0001
    { 0, 832, 1637,  70,  67,  -37,  -30 }, // a_radish_bits_0002
    { 0, 881, 1031,  73,  69,  -41,  -33 }, // a_radish_bits_0003
    { 0, 1085, 480,  72,  76,  -35,  -35 }, // a_radish_bits_0004
    { 0, 1157, 173,  76,  80,  -36,  -42 }, // a_radish_bits_0005
    { 0, 1235, 129,  67,  71,  -33,  -33 }, // a_radish_bits_0006
    { 0, 1087, 324,  74,  64,  -39,  -27 }, // a_radish_bits_0007
    { 0, 1249,   2,  71,  66,  -37,  -29 }, // a_radish_bits_0008
    { 0, 1111, 129, 111,  42,  -57,  -16 }, // b_radish_bits_0001
    { 0, 191, 880, 111,  67,  -55,  -32 }, // b_radish_bits_0002
    { 0, 532, 1638,  93, 100,  -45,  -48 }, // b_radish_bits_0003
    { 0, 926, 561,  63, 112,  -30,  -56 }, // b_radish_bits_0004
    { 0, 892, 561,  32, 119,  -18,  -60 }, // b_radish_bits_0005
    { 0, 991, 561,  65, 111,  -35,  -55 }, // b_radish_bits_0006
    { 0, 1085, 392,  94,  86,  -50,  -39 }, // b_radish_bits_0007
    { 0, 162, 254, 112,  57,  -56,  -21 }, // b_radish_bits_0008
    { 0, 727, 1992,  43,  33,  -21,  -14 }, // c_radish_bits_0001
    { 0, 691, 214,  49,  26,  -25,  -12 }, // c_radish_bits_0002
    { 0, 591, 2026,  46,  19,  -23,   -7 }, // c_radish_bits_0003
    { 0, 909, 174,  45,  36,  -23,  -19 }, // c_radish_bits_0004
    { 0, 687, 1992,  38,  46,  -18,  -22 }, // c_radish_bits_0005
    { 0, 401, 880,  29,  48,  -12,  -26 }, // c_radish_bits_0006
    { 0, 1235, 202,  26,  48,  -12,  -24 }, // c_radish_bits_0007
    { 0, 772, 1992,  37,  42,  -15,  -21 }, // c_radish_bits_0008
    { 0, 304, 880,  95,  58,  -50,  -21 }, // d_radish_bits_0001
    { 0, 591, 1992,  94,  32,  -47,   -8 }, // d_radish_bits_0002
    { 0, 495, 1992,  94,  38,  -49,  -17 }, // d_radish_bits_0003
    { 0, 987, 324,  98,  66,  -50,  -31 }, // d_radish_bits_0004
    { 0, 432, 1104,  94,  99,  -48,  -50 }, // d_radish_bits_0005
    { 0, 783, 392,  97,  96,  -50,  -48 }, // d_radish_bits_0006
    { 0, 1058, 561,  95,  92,  -48,  -45 }, // d_radish_bits_0007
    { 0, 295, 521,  95,  75,  -47,  -31 }, // d_radish_bits_0008
};
