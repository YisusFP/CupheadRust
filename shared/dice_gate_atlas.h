#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_isle1_extras.py a partir de Cuphead oficial (Isla 1).

#ifdef __PSP__
#include "isle1_rooms_native_sheets.h"
const int DICE_SPR_ATLAS_PAGES = DICE_GATE_NAT_PAGES;
#else
const int DICE_SPR_ATLAS_PAGES = 3;
#endif
const int DICE_SPR_FRAME_COUNT = 82;

enum DiceSpriteId {
    DICE_SPR_DIE_HOUSE_BG = 0,
    DICE_SPR_DIE_HOUSE_CLOUDS_A = 1,
    DICE_SPR_DIE_HOUSE_CLOUDS_B = 2,
    DICE_SPR_DIE_HOUSE_CROSSED_OUT_0001 = 3,
    DICE_SPR_DIE_HOUSE_CROSSED_OUT_0002 = 4,
    DICE_SPR_DIE_HOUSE_CROSSED_OUT_0003 = 5,
    DICE_SPR_DIE_HOUSE_CROSSED_OUT_0004 = 6,
    DICE_SPR_DIE_HOUSE_CROSSED_OUT_0005 = 7,
    DICE_SPR_DIE_HOUSE_FG = 8,
    DICE_SPR_DIE_HOUSE_VIGNETTE = 9,
    DICE_SPR_DIE_HOUSE_WORLD1_BG = 10,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0001 = 11,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0002 = 12,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0003 = 13,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0004 = 14,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0005 = 15,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0006 = 16,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0007 = 17,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0008 = 18,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0009 = 19,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0010 = 20,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0011 = 21,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0012 = 22,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0013 = 23,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0014 = 24,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0015 = 25,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0016 = 26,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0017 = 27,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0018 = 28,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0019 = 29,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0020 = 30,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0021 = 31,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0022 = 32,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0023 = 33,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0024 = 34,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0025 = 35,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0026 = 36,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0027 = 37,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0028 = 38,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0029 = 39,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0030 = 40,
    DICE_SPR_KINGDICE_HOUSE_DISAPPEAR_0031 = 41,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0001 = 42,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0002 = 43,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0003 = 44,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0004 = 45,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0005 = 46,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0006 = 47,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0007 = 48,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0008 = 49,
    DICE_SPR_KINGDICE_HOUSE_IDLE_0009 = 50,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0001 = 51,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0002 = 52,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0003 = 53,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0004 = 54,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0005 = 55,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0006 = 56,
    DICE_SPR_KINGDICE_HOUSE_LEAN_0007 = 57,
    DICE_SPR_KINGDICE_HOUSE_TALK_0001 = 58,
    DICE_SPR_KINGDICE_HOUSE_TALK_0002 = 59,
    DICE_SPR_KINGDICE_HOUSE_TALK_0003 = 60,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0001 = 61,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0002 = 62,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0003 = 63,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0004 = 64,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0005 = 65,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0006 = 66,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0007 = 67,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0008 = 68,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0009 = 69,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0010 = 70,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0011 = 71,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0012 = 72,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0013 = 73,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0014 = 74,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0015 = 75,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0016 = 76,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0017 = 77,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0018 = 78,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0019 = 79,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0020 = 80,
    DICE_SPR_KINGDICE_HOUSE_TALK_MOUTH_0021 = 81,
};

#ifndef __PSP__
static const SpriteFrame DICE_SPR_FRAMES[DICE_SPR_FRAME_COUNT] = {
    {0,    2,    2, 1634,  887,  -817,  -444}, // die_house_bg
    {2,    2, 1278, 1280,  130,  -593,  -198}, // die_house_clouds_a
    {2,    2, 1127, 1293,  149,  -476,  -239}, // die_house_clouds_b
    {2,   28, 1461,   17,    8,   -47,   -24}, // die_house_crossed_out_0001
    {2, 1964, 1410,   34,    9,   -22,   -24}, // die_house_crossed_out_0002
    {2, 1839, 1410,   34,   12,    21,   -22}, // die_house_crossed_out_0003
    {2,   47, 1461,   33,    8,   -44,    18}, // die_house_crossed_out_0004
    {2, 2000, 1410,   25,    9,     6,    18}, // die_house_crossed_out_0005
    {1,  458, 1392, 1500,  386,  -743,    58}, // die_house_fg
    {0,    2,  891, 1634,  887,  -817,  -444}, // die_house_vignette
    {1,    2,    2, 1634,  511,  -817,  -347}, // die_house_world1_bg
    {2, 1465,    2,  285,  380,  -180,  -162}, // kingdice_house_disappear_0001
    {1,  925,  967,  320,  412,  -177,  -192}, // kingdice_house_disappear_0002
    {1,    2,  515,  406,  450,  -179,  -232}, // kingdice_house_disappear_0003
    {1, 1638,    2,  332,  455,  -110,  -235}, // kingdice_house_disappear_0004
    {1, 1698,  967,  253,  392,  -129,  -174}, // kingdice_house_disappear_0005
    {2, 1164,  768,  247,  325,  -133,  -107}, // kingdice_house_disappear_0006
    {2,    2,  768,  267,  357,  -144,  -137}, // kingdice_house_disappear_0007
    {2,    2,    2,  342,  384,  -214,  -166}, // kingdice_house_disappear_0008
    {1,    2,  967,  325,  423,  -206,  -206}, // kingdice_house_disappear_0009
    {1, 1509,  515,  291,  430,  -177,  -215}, // kingdice_house_disappear_0010
    {1,  952,  515,  286,  435,  -167,  -220}, // kingdice_house_disappear_0011
    {1,  688,  515,  262,  437,  -147,  -223}, // kingdice_house_disappear_0012
    {1,  410,  515,  276,  438,  -157,  -222}, // kingdice_house_disappear_0013
    {1,  329,  967,  290,  423,  -158,  -206}, // kingdice_house_disappear_0014
    {1,  621,  967,  302,  418,  -162,  -199}, // kingdice_house_disappear_0015
    {1, 1240,  515,  267,  433,  -153,  -212}, // kingdice_house_disappear_0016
    {1, 1802,  515,  236,  429,  -139,  -201}, // kingdice_house_disappear_0017
    {2, 1022,    2,  197,  382,  -149,  -153}, // kingdice_house_disappear_0018
    {2, 1471,  388,  203,  364,  -148,  -132}, // kingdice_house_disappear_0019
    {2,  721,  768,  212,  348,  -149,  -114}, // kingdice_house_disappear_0020
    {2, 1413,  768,  208,  248,  -149,   -14}, // kingdice_house_disappear_0021
    {2, 1736,  768,  209,  171,  -150,    62}, // kingdice_house_disappear_0022
    {2, 1284, 1278,  213,  112,  -153,   121}, // kingdice_house_disappear_0023
    {2,  818, 1410,  207,   43,  -149,   191}, // kingdice_house_disappear_0024
    {2, 1349, 1410,  198,   34,  -143,   194}, // kingdice_house_disappear_0025
    {2, 1549, 1410,  175,   24,  -130,   200}, // kingdice_house_disappear_0026
    {2, 1726, 1410,  111,   15,   -96,   203}, // kingdice_house_disappear_0027
    {2, 1875, 1410,   52,   11,   -64,   206}, // kingdice_house_disappear_0028
    {2, 1929, 1410,   33,   10,   -54,   206}, // kingdice_house_disappear_0029
    {2,    2, 1461,   24,    9,   -52,   208}, // kingdice_house_disappear_0030
    {2,   82, 1461,   11,    7,   -45,   207}, // kingdice_house_disappear_0031
    {2,  935,  768,  227,  348,  -108,  -124}, // kingdice_house_idle_0001
    {2,  497,  768,  222,  349,  -109,  -127}, // kingdice_house_idle_0002
    {2,  271,  768,  224,  353,  -112,  -130}, // kingdice_house_idle_0003
    {2, 1676,  388,  224,  360,  -113,  -140}, // kingdice_house_idle_0004
    {2, 1239,  388,  230,  368,  -116,  -147}, // kingdice_house_idle_0005
    {2,  261,  388,  222,  377,  -114,  -158}, // kingdice_house_idle_0006
    {2,  346,    2,  221,  384,  -116,  -166}, // kingdice_house_idle_0007
    {1,  235, 1392,  221,  390,  -115,  -172}, // kingdice_house_idle_0008
    {1, 1475,  967,  221,  395,  -117,  -176}, // kingdice_house_idle_0009
    {1,    2, 1392,  231,  391,  -126,  -172}, // kingdice_house_lean_0001
    {1, 1247,  967,  226,  408,  -120,  -188}, // kingdice_house_lean_0002
    {2,  569,    2,  221,  383,  -118,  -164}, // kingdice_house_lean_0003
    {2,  792,    2,  228,  383,  -124,  -164}, // kingdice_house_lean_0004
    {2, 1221,    2,  242,  381,  -135,  -162}, // kingdice_house_lean_0005
    {2, 1752,    2,  249,  379,  -147,  -160}, // kingdice_house_lean_0006
    {2,    2,  388,  257,  378,  -152,  -159}, // kingdice_house_lean_0007
    {2,  986,  388,  251,  375,  -146,  -157}, // kingdice_house_talk_0001
    {2,  485,  388,  250,  377,  -145,  -157}, // kingdice_house_talk_0002
    {2,  737,  388,  247,  376,  -144,  -158}, // kingdice_house_talk_0003
    {2, 1854, 1278,   87,   58,  -111,  -110}, // kingdice_house_talk_mouth_0001
    {2,    2, 1410,   86,   49,  -112,  -108}, // kingdice_house_talk_mouth_0002
    {2, 1027, 1410,   80,   43,  -107,  -107}, // kingdice_house_talk_mouth_0003
    {2, 1109, 1410,   80,   40,  -107,  -107}, // kingdice_house_talk_mouth_0004
    {2, 1191, 1410,   78,   39,  -106,  -104}, // kingdice_house_talk_mouth_0005
    {2, 1623,  768,  111,  219,  -106,  -104}, // kingdice_house_talk_mouth_0006
    {2,   90, 1410,   78,   49,  -107,  -104}, // kingdice_house_talk_mouth_0007
    {2, 1271, 1410,   76,   38,  -106,  -103}, // kingdice_house_talk_mouth_0008
    {2,  501, 1410,   76,   45,  -106,  -105}, // kingdice_house_talk_mouth_0009
    {2,  579, 1410,   75,   45,  -106,  -105}, // kingdice_house_talk_mouth_0010
    {2,  656, 1410,   76,   45,  -106,  -105}, // kingdice_house_talk_mouth_0011
    {2,  337, 1410,   78,   46,  -106,  -106}, // kingdice_house_talk_mouth_0012
    {2,  170, 1410,   80,   47,  -108,  -107}, // kingdice_house_talk_mouth_0013
    {2,  252, 1410,   83,   47,  -109,  -107}, // kingdice_house_talk_mouth_0014
    {2,  417, 1410,   82,   46,  -109,  -106}, // kingdice_house_talk_mouth_0015
    {2,  734, 1410,   82,   45,  -109,  -107}, // kingdice_house_talk_mouth_0016
    {2, 1679, 1278,   85,   59,  -110,  -109}, // kingdice_house_talk_mouth_0017
    {2, 1499, 1278,   89,   63,  -111,  -110}, // kingdice_house_talk_mouth_0018
    {2, 1590, 1278,   87,   62,  -110,  -110}, // kingdice_house_talk_mouth_0019
    {2, 1766, 1278,   86,   59,  -110,  -111}, // kingdice_house_talk_mouth_0020
    {2, 1943, 1278,   87,   58,  -111,  -108}, // kingdice_house_talk_mouth_0021
};
#endif
