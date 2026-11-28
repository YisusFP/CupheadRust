#pragma once
#include "atlas_types.h"

const int TUTORIAL_ATLAS_PAGES = 1;

enum TutorialAnim {
    TUT_CUBE_1 = 0,
    TUT_CUBE_2 = 1,
    TUT_CYLINDER_1 = 2,
    TUT_CYL_PLAT = 3,
    TUT_PLINTH_BEF = 4,
    TUT_PYRAMID_TOP = 5,
    TUT_PLINTH_AFT = 6,
    TUT_SPHERE_N1 = 7,
    TUT_SPHERE_N2 = 8,
    TUT_SPHERE_P1 = 9,
    TUT_SPHERE_P2 = 10,
    TUT_DOOR = 11,
    TUT_ARR_DUCK = 12,
    TUT_ARR_JUMP = 13,
    TUT_ARR_DASH = 14,
    TUT_ARR_LOCK = 15,
    TUT_ARR_P1 = 16,
    TUT_ARR_P2 = 17,
    TUT_ARR_P3 = 18,
    TUT_ARR_PBN = 19,
    TUT_ARR_REV = 20,
    TUT_TARGET = 21,
    TUT_COIN = 22,
    TUT_GHOST_IDLE = 23,
    TUT_GHOST_REVIVE = 24,
    TUT_SIGN_TITLE = 25,
    TUT_SIGN_DUCK = 26,
    TUT_SIGN_JUMP = 27,
    TUT_SIGN_DASH = 28,
    TUT_SIGN_DESCEND = 29,
    TUT_SIGN_SHOOT = 30,
    TUT_SIGN_LOCK = 31,
    TUT_SIGN_PARRY = 32,
    TUT_SIGN_RESURRECT = 33,
    TUT_SIGN_EX = 34,
    TUT_SIGN_COIN = 35,
    TUT_PROMPT_EXIT = 36,
    TUTORIAL_ANIM_COUNT = 37
};

static const SpriteAnimDef TUTORIAL_ANIMS[TUTORIAL_ANIM_COUNT] = {
    {   0,  1, 1.0f, false }, // TUT_CUBE_1
    {   1,  1, 1.0f, false }, // TUT_CUBE_2
    {   2,  1, 1.0f, false }, // TUT_CYLINDER_1
    {   3,  1, 1.0f, false }, // TUT_CYL_PLAT
    {   4,  1, 1.0f, false }, // TUT_PLINTH_BEF
    {   5,  1, 1.0f, false }, // TUT_PYRAMID_TOP
    {   6,  1, 1.0f, false }, // TUT_PLINTH_AFT
    {   7,  1, 1.0f, false }, // TUT_SPHERE_N1
    {   8,  1, 1.0f, false }, // TUT_SPHERE_N2
    {   9,  1, 1.0f, false }, // TUT_SPHERE_P1
    {  10,  1, 1.0f, false }, // TUT_SPHERE_P2
    {  11,  1, 1.0f, false }, // TUT_DOOR
    {  12,  1, 1.0f, false }, // TUT_ARR_DUCK
    {  13,  1, 1.0f, false }, // TUT_ARR_JUMP
    {  14,  1, 1.0f, false }, // TUT_ARR_DASH
    {  15,  1, 1.0f, false }, // TUT_ARR_LOCK
    {  16,  1, 1.0f, false }, // TUT_ARR_P1
    {  17,  1, 1.0f, false }, // TUT_ARR_P2
    {  18,  1, 1.0f, false }, // TUT_ARR_P3
    {  19,  1, 1.0f, false }, // TUT_ARR_PBN
    {  20,  1, 1.0f, false }, // TUT_ARR_REV
    {  21,  3, 12.0f, true  }, // TUT_TARGET
    {  24, 16, 24.0f, true  }, // TUT_COIN
    {  40, 12, 12.0f, true  }, // TUT_GHOST_IDLE
    {  52, 13, 12.0f, false }, // TUT_GHOST_REVIVE
    {  65,  1, 1.0f, false }, // TUT_SIGN_TITLE
    {  66,  1, 1.0f, false }, // TUT_SIGN_DUCK
    {  67,  1, 1.0f, false }, // TUT_SIGN_JUMP
    {  68,  1, 1.0f, false }, // TUT_SIGN_DASH
    {  69,  1, 1.0f, false }, // TUT_SIGN_DESCEND
    {  70,  1, 1.0f, false }, // TUT_SIGN_SHOOT
    {  71,  1, 1.0f, false }, // TUT_SIGN_LOCK
    {  72,  1, 1.0f, false }, // TUT_SIGN_PARRY
    {  73,  1, 1.0f, false }, // TUT_SIGN_RESURRECT
    {  74,  1, 1.0f, false }, // TUT_SIGN_EX
    {  75,  1, 1.0f, false }, // TUT_SIGN_COIN
    {  76,  1, 1.0f, false }, // TUT_PROMPT_EXIT
};

static const SpriteFrame TUTORIAL_FRAMES[77] = {
    { 0,  849,  877,  280,  241,  -120,  -226 }, // TUT_CUBE_1
    { 0,  559,  877,  288,  242,  -123,  -227 }, // TUT_CUBE_2
    { 0,  847,    2,  280,  452,  -122,  -411 }, // TUT_CYLINDER_1
    { 0,    2,    2,  843,  873,  -421,  -437 }, // TUT_CYL_PLAT
    { 0,  268,  877,  289,  292,  -111,  -271 }, // TUT_PLINTH_BEF
    { 0, 1767, 1174,  227,  191,  -113,   -95 }, // TUT_PYRAMID_TOP
    { 0, 1531,    2,  289,  322,  -111,  -299 }, // TUT_PLINTH_AFT
    { 0,   55, 1802,   53,   49,   -26,   -23 }, // TUT_SPHERE_N1
    { 0,    2, 1802,   51,   52,   -27,   -26 }, // TUT_SPHERE_N2
    { 0, 1154, 1711,   85,   84,   -44,   -42 }, // TUT_SPHERE_P1
    { 0, 1065, 1711,   87,   85,   -45,   -41 }, // TUT_SPHERE_P2
    { 0, 1129,    2,  400,  343,  -199,  -342 }, // TUT_DOOR
    { 0,  652, 1174,  344,  204,  -172,  -102 }, // TUT_ARR_DUCK
    { 0,  568, 1572,  150,  104,   -75,   -52 }, // TUT_ARR_JUMP
    { 0,  110, 1802,  198,   42,   -99,   -21 }, // TUT_ARR_DASH
    { 0,    2,  877,  264,  295,  -132,  -147 }, // TUT_ARR_LOCK
    { 0,  822, 1381,   66,  165,   -33,   -92 }, // TUT_ARR_P1
    { 0,  954, 1381,   62,  154,   -31,   -87 }, // TUT_ARR_P2
    { 0,  890, 1381,   62,  157,   -31,   -89 }, // TUT_ARR_P3
    { 0, 1018, 1381,  218,  140,  -108,   -70 }, // TUT_ARR_PBN
    { 0,  844, 1711,  140,   86,   -72,   -43 }, // TUT_ARR_REV
    { 0,  986, 1711,   77,   86,   -36,   -41 }, // TUT_TARGET
    { 0,  720, 1572,   78,   92,   -38,   -45 }, // TUT_TARGET
    { 0,  764, 1711,   78,   88,   -38,   -44 }, // TUT_TARGET
    { 0,  351, 1572,   64,  137,   -34,   -66 }, // TUT_COIN
    { 0,  498, 1572,   68,  136,   -37,   -65 }, // TUT_COIN
    { 0, 1783, 1381,   72,  138,   -39,   -66 }, // TUT_COIN
    { 0,  417, 1572,   79,  136,   -41,   -65 }, // TUT_COIN
    { 0, 1613, 1381,   86,  138,   -44,   -66 }, // TUT_COIN
    { 0, 1431, 1381,   89,  138,   -46,   -66 }, // TUT_COIN
    { 0,   97, 1572,   91,  137,   -48,   -65 }, // TUT_COIN
    { 0,    2, 1572,   93,  137,   -49,   -66 }, // TUT_COIN
    { 0, 1238, 1381,   98,  138,   -51,   -66 }, // TUT_COIN
    { 0, 1931, 1381,   95,  137,   -50,   -66 }, // TUT_COIN
    { 0, 1338, 1381,   91,  138,   -47,   -66 }, // TUT_COIN
    { 0, 1522, 1381,   89,  138,   -46,   -66 }, // TUT_COIN
    { 0,  190, 1572,   88,  137,   -46,   -65 }, // TUT_COIN
    { 0, 1701, 1381,   80,  138,   -42,   -66 }, // TUT_COIN
    { 0, 1857, 1381,   72,  138,   -37,   -66 }, // TUT_COIN
    { 0,  280, 1572,   69,  137,   -36,   -65 }, // TUT_COIN
    { 0, 1689,  877,  140,  206,   -64,  -187 }, // TUT_GHOST_IDLE
    { 0,  142, 1174,  131,  205,   -56,  -188 }, // TUT_GHOST_IDLE
    { 0,  408, 1174,  128,  205,   -57,  -189 }, // TUT_GHOST_IDLE
    { 0, 1240, 1174,  134,  199,   -65,  -184 }, // TUT_GHOST_IDLE
    { 0,    2, 1174,  138,  205,   -59,  -187 }, // TUT_GHOST_IDLE
    { 0,  275, 1174,  131,  205,   -50,  -186 }, // TUT_GHOST_IDLE
    { 0,  998, 1174,  128,  204,   -44,  -187 }, // TUT_GHOST_IDLE
    { 0, 1376, 1174,  121,  198,   -43,  -185 }, // TUT_GHOST_IDLE
    { 0, 1641, 1174,  124,  193,   -41,  -183 }, // TUT_GHOST_IDLE
    { 0,  251, 1381,  139,  183,   -50,  -181 }, // TUT_GHOST_IDLE
    { 0,    2, 1381,  142,  189,   -59,  -182 }, // TUT_GHOST_IDLE
    { 0, 1499, 1174,  140,  197,   -62,  -182 }, // TUT_GHOST_IDLE
    { 0, 1831,  877,  110,  206,   -52,  -180 }, // TUT_GHOST_REVIVE
    { 0, 1128, 1174,  110,  204,   -52,  -178 }, // TUT_GHOST_REVIVE
    { 0,  538, 1174,  112,  205,   -55,  -179 }, // TUT_GHOST_REVIVE
    { 0, 1564,  877,  123,  208,   -56,  -190 }, // TUT_GHOST_REVIVE
    { 0, 1455,  877,  107,  215,   -51,  -200 }, // TUT_GHOST_REVIVE
    { 0, 1131,  877,  105,  223,   -53,  -203 }, // TUT_GHOST_REVIVE
    { 0, 1238,  877,  104,  223,   -49,  -203 }, // TUT_GHOST_REVIVE
    { 0, 1344,  877,  109,  218,   -51,  -205 }, // TUT_GHOST_REVIVE
    { 0,  146, 1381,  103,  186,   -48,  -178 }, // TUT_GHOST_REVIVE
    { 0,  392, 1381,  105,  181,   -49,  -174 }, // TUT_GHOST_REVIVE
    { 0,  606, 1381,  107,  177,   -51,  -172 }, // TUT_GHOST_REVIVE
    { 0,  499, 1381,  105,  179,   -49,  -172 }, // TUT_GHOST_REVIVE
    { 0,  715, 1381,  105,  177,   -49,  -172 }, // TUT_GHOST_REVIVE
    { 0, 1549, 1711,  309,   59,  -155,   -30 }, // TUT_SIGN_TITLE
    { 0,  800, 1572,  253,   91,  -127,   -46 }, // TUT_SIGN_DUCK
    { 0,  600, 1711,  162,   89,   -81,   -45 }, // TUT_SIGN_JUMP
    { 0,  238, 1711,  194,   89,   -97,   -45 }, // TUT_SIGN_DASH
    { 0,    2, 1711,  234,   89,  -117,   -45 }, // TUT_SIGN_DESCEND
    { 0, 1809, 1572,  204,   90,  -102,   -45 }, // TUT_SIGN_SHOOT
    { 0,  434, 1711,  164,   89,   -82,   -45 }, // TUT_SIGN_LOCK
    { 0, 1565, 1572,  242,   90,  -121,   -45 }, // TUT_SIGN_PARRY
    { 0, 1255, 1572,  308,   90,  -154,   -45 }, // TUT_SIGN_RESURRECT
    { 0, 1055, 1572,  198,   91,   -99,   -46 }, // TUT_SIGN_EX
    { 0, 1241, 1711,  306,   75,  -153,   -38 }, // TUT_SIGN_COIN
    { 0, 1860, 1711,  149,   58,   -75,   -58 }, // TUT_PROMPT_EXIT
};
