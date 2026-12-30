#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_shared.py

const int RADISH_ATLAS_PAGES = 2;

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

#ifndef __PSP__
static const SpriteFrame RADISH_FRAMES[122] = {
    { 0, 392, 521,  58,  54,  227,   55 }, // radish_intro_0001
    { 0, 495, 1750, 135, 239,  170, -145 }, // radish_intro_0004
    { 0,   2, 637, 187, 312,   51, -241 }, // radish_intro_0007
    { 0, 268, 1772, 225, 264,  -29, -178 }, // radish_intro_0010
    { 0, 683, 520, 207, 160,  -42,  -64 }, // radish_intro_0013
    { 0,   2, 951, 169, 282,  -53, -196 }, // radish_intro_0016
    { 0,   2,   2, 158, 316,  -47, -232 }, // radish_intro_0019
    { 0,   2, 320, 140, 315,  -42, -234 }, // radish_intro_0022
    { 0, 144, 320, 149, 288,  -59, -203 }, // radish_intro_0025
    { 0, 672, 1006, 207,  94,  -98,   -6 }, // radish_intro_0028
    { 0, 562, 244, 221, 139, -115,  -48 }, // radish_move_0001
    { 0, 452, 731, 224, 135, -109,  -48 }, // radish_move_0002
    { 0, 672, 868, 213, 136, -109,  -46 }, // radish_move_0003
    { 0, 562, 385, 219, 133, -110,  -44 }, // radish_move_0004
    { 0, 785, 214, 200, 176,  -89,  -71 }, // radish_death_0001
    { 0, 632, 1817, 198, 173,  -87,  -69 }, // radish_death_0002
    { 0, 632, 1638, 198, 177,  -87,  -69 }, // radish_death_0003
    { 0, 733, 1292, 198, 170,  -87,  -67 }, // radish_death_0004
    { 0, 532, 1292, 199, 171,  -88,  -66 }, // radish_death_0005
    { 0, 733, 1464, 196, 171,  -84,  -68 }, // radish_death_0006
    { 0, 749, 1102, 196, 181,  -84,  -76 }, // radish_death_0007
    { 0, 887, 682, 196, 174,  -85,  -69 }, // radish_death_0008
    { 0, 909,   2, 200, 170,  -87,  -66 }, // radish_death_0009
    { 0, 887, 858, 196, 171,  -85,  -66 }, // radish_death_0010
    { 0, 683, 682, 202, 172,  -90,  -66 }, // radish_death_0011
    { 0, 532, 1465, 199, 171,  -87,  -67 }, // radish_death_0012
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
    { 0, 1163, 255,  73,  70,  -40,  -29 }, // a_radish_bits_0001
    { 0, 832, 1637,  70,  67,  -37,  -29 }, // a_radish_bits_0002
    { 0, 881, 1031,  73,  69,  -41,  -32 }, // a_radish_bits_0003
    { 0, 1085, 480,  72,  76,  -35,  -35 }, // a_radish_bits_0004
    { 0, 1157, 173,  76,  80,  -36,  -41 }, // a_radish_bits_0005
    { 0, 1235, 129,  67,  71,  -34,  -33 }, // a_radish_bits_0006
    { 0, 1087, 324,  74,  64,  -39,  -26 }, // a_radish_bits_0007
    { 0, 1249,   2,  71,  66,  -37,  -29 }, // a_radish_bits_0008
    { 0, 1111, 129, 111,  42,  -57,  -16 }, // b_radish_bits_0001
    { 0, 191, 880, 111,  67,  -56,  -32 }, // b_radish_bits_0002
    { 0, 532, 1638,  93, 100,  -46,  -48 }, // b_radish_bits_0003
    { 0, 926, 561,  63, 112,  -31,  -56 }, // b_radish_bits_0004
    { 0, 892, 561,  32, 119,  -18,  -60 }, // b_radish_bits_0005
    { 0, 991, 561,  65, 111,  -35,  -55 }, // b_radish_bits_0006
    { 0, 1085, 392,  94,  86,  -50,  -39 }, // b_radish_bits_0007
    { 0, 162, 254, 112,  57,  -55,  -22 }, // b_radish_bits_0008
    { 0, 727, 1992,  43,  33,  -20,  -14 }, // c_radish_bits_0001
    { 0, 691, 214,  49,  26,  -23,  -12 }, // c_radish_bits_0002
    { 0, 591, 2026,  46,  19,  -22,   -7 }, // c_radish_bits_0003
    { 0, 909, 174,  45,  36,  -21,  -18 }, // c_radish_bits_0004
    { 0, 687, 1992,  38,  46,  -17,  -23 }, // c_radish_bits_0005
    { 0, 401, 880,  29,  48,  -12,  -26 }, // c_radish_bits_0006
    { 0, 1235, 202,  26,  48,  -11,  -24 }, // c_radish_bits_0007
    { 0, 772, 1992,  37,  42,  -14,  -21 }, // c_radish_bits_0008
    { 0, 304, 880,  95,  58,  -49,  -21 }, // d_radish_bits_0001
    { 0, 591, 1992,  94,  32,  -46,   -8 }, // d_radish_bits_0002
    { 0, 495, 1992,  94,  38,  -47,  -17 }, // d_radish_bits_0003
    { 0, 987, 324,  98,  66,  -49,  -31 }, // d_radish_bits_0004
    { 0, 432, 1104,  94,  99,  -47,  -50 }, // d_radish_bits_0005
    { 0, 783, 392,  97,  96,  -48,  -49 }, // d_radish_bits_0006
    { 0, 1058, 561,  95,  92,  -47,  -45 }, // d_radish_bits_0007
    { 0, 295, 521,  95,  75,  -46,  -32 }, // d_radish_bits_0008
    { 1, 1249,  554,  92,  98,   205,    -7 }, // radish_intro_0002
    { 1, 1938,  792,  94, 149,   198,   -65 }, // radish_intro_0003
    { 1, 1520,  663, 157, 260,   133,  -201 }, // radish_intro_0005
    { 1,    2,  438, 178, 303,    80,  -231 }, // radish_intro_0006
    { 1, 1085,  229, 192, 323,    37,  -244 }, // radish_intro_0008
    { 1, 1432,    2, 192, 332,     9,  -250 }, // radish_intro_0009
    { 1,  670,  744, 271, 173,   -71,   -80 }, // radish_intro_0011
    { 1, 1679,  870, 254, 171,   -63,   -76 }, // radish_intro_0012
    { 1, 1460, 1028, 182, 216,   -39,  -125 }, // radish_intro_0014
    { 1,    2, 1036, 167, 265,   -46,  -175 }, // radish_intro_0015
    { 1,    2,  743, 167, 291,   -55,  -205 }, // radish_intro_0017
    { 1,  182,  438, 162, 298,   -53,  -212 }, // radish_intro_0018
    { 1,  370,  239, 152, 320,   -44,  -234 }, // radish_intro_0020
    { 1, 1279,  229, 137, 316,   -38,  -233 }, // radish_intro_0021
    { 1,  524,  239, 145, 310,   -48,  -224 }, // radish_intro_0023
    { 1,  524,  551, 144, 298,   -55,  -211 }, // radish_intro_0024
    { 1,  597, 1213, 161, 195,   -71,  -102 }, // radish_intro_0026
    { 1,  171, 1037, 222,  89,  -105,     5 }, // radish_intro_0027
    { 1,  384, 1191, 211,  96,  -105,    -6 }, // radish_intro_0029
    { 1,  937, 1052, 230, 121,  -118,   -31 }, // radish_intro_0030
    { 1, 1625,  925,  50,  48,   -13,    -7 }, // radish_death_puff_0001
    { 1, 1518,  925, 105,  96,   -43,   -24 }, // radish_death_puff_0002
    { 1,  760, 1213, 168, 150,   -77,   -56 }, // radish_death_puff_0003
    { 1,  171, 1128, 211, 170,  -104,   -69 }, // radish_death_puff_0004
    { 1,  459,  989, 240, 200,  -112,   -86 }, // radish_death_puff_0005
    { 1,  937, 1175, 226, 222,   -96,   -99 }, // radish_death_puff_0006
    { 1,  701,  989, 234, 222,  -102,   -93 }, // radish_death_puff_0007
    { 1, 1206, 1028, 252, 231,  -115,  -100 }, // radish_death_puff_0008
    { 1,  943,  812, 261, 238,  -119,  -100 }, // radish_death_puff_0009
    { 1,  971,  554, 276, 256,  -130,  -109 }, // radish_death_puff_0010
    { 1, 1702,  513, 276, 277,  -136,  -129 }, // radish_death_puff_0011
    { 1, 1626,    2, 287, 262,  -144,  -110 }, // radish_death_puff_0012
    { 1,  182,  738, 275, 297,  -130,  -143 }, // radish_death_puff_0013
    { 1, 1249,  763, 267, 263,  -135,  -122 }, // radish_death_puff_0014
    { 1,  459,  919, 249,  68,  -124,   -81 }, // radish_death_leaves_0001
    { 1, 1679,  792, 257,  76,  -126,   -91 }, // radish_death_leaves_0002
    { 1, 1249,  663, 269,  98,  -128,  -116 }, // radish_death_leaves_0003
    { 1,  670,  615, 274, 127,  -132,  -120 }, // radish_death_leaves_0004
    { 1, 1418,  513, 282, 148,  -140,  -124 }, // radish_death_leaves_0005
    { 1, 1626,  266, 286, 245,  -147,  -123 }, // radish_death_leaves_0006
    { 1,  671,  442, 298, 171,  -146,  -127 }, // radish_death_leaves_0007
    { 1,    2,  247, 312, 189,  -156,  -128 }, // radish_death_leaves_0008
    { 1,  733,  231, 320, 209,  -160,  -137 }, // radish_death_leaves_0009
    { 1, 1085,    2, 345, 225,  -172,  -142 }, // radish_death_leaves_0010
    { 1,  733,    2, 350, 227,  -175,  -143 }, // radish_death_leaves_0011
    { 1,  370,    2, 361, 235,  -184,  -144 }, // radish_death_leaves_0012
    { 1,    2,    2, 366, 243,  -187,  -148 }, // radish_death_leaves_0013
};
#endif
