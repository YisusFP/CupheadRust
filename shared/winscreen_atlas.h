#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_winscreen.py desde atlas_win_screen y atlas_win_screen_loc.

const int WINSCREEN_ATLAS_PAGES = 4;

enum WinScreenSprite {
    WIN_SPR_WINSCREEN_BOARD = 0,
    WIN_SPR_WINSCREEN_LINE = 1,
    WIN_SPR_WINSCREEN_MDHR_TITLE = 2,
    WIN_SPR_WINSCREEN_CH_TITLE = 3,
    WIN_SPR_WINSCREEN_MM_TITLE = 4,
    WIN_SPR_WINSCREEN_GREY_STAR_A = 5,
    WIN_SPR_WINSCREEN_GREY_STAR_B = 6,
    WIN_SPR_WINSCREEN_GREY_STAR_C = 7,
    WIN_SPR_WINSCREEN_MAIN_STAR_A = 8,
    WIN_SPR_WINSCREEN_MAIN_STAR_B = 9,
    WIN_SPR_WINSCREEN_MAIN_STAR_C = 10,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0001 = 11,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0002 = 12,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0003 = 13,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0004 = 14,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0005 = 15,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0006 = 16,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0007 = 17,
    WIN_SPR_WINSCREEN_STAR_APPEAR_0008 = 18,
    WIN_SPR_WINSCREEN_CIRCLE_0001 = 19,
    WIN_SPR_WINSCREEN_CIRCLE_0002 = 20,
    WIN_SPR_WINSCREEN_CIRCLE_0003 = 21,
    WIN_SPR_WINSCREEN_CIRCLE_0004 = 22,
    WIN_SPR_WINSCREEN_CIRCLE_0005 = 23,
    WIN_SPR_WINSCREEN_CIRCLE_0006 = 24,
    WIN_SPR_WINSCREEN_CIRCLE_0007 = 25,
    WIN_SPR_WINSCREEN_CIRCLE_0008 = 26,
    WIN_SPR_WINSCREEN_CIRCLE_0009 = 27,
    WIN_SPR_WINSCREEN_CIRCLE_0010 = 28,
    WIN_SPR_WINSCREEN_CIRCLE_0011 = 29,
    WIN_SPR_WINSCREEN_CIRCLE_0012 = 30,
    WIN_SPR_WINSCREEN_CH_0001 = 31,
    WIN_SPR_WINSCREEN_CH_0002 = 32,
    WIN_SPR_WINSCREEN_CH_0003 = 33,
    WIN_SPR_WINSCREEN_CH_0004 = 34,
    WIN_SPR_WINSCREEN_CH_0005 = 35,
    WIN_SPR_WINSCREEN_CH_0006 = 36,
    WIN_SPR_WINSCREEN_CH_0007 = 37,
    WIN_SPR_WINSCREEN_CH_BLINK_0004 = 38,
    WIN_SPR_WINSCREEN_CH_BLINK_0005 = 39,
    WIN_SPR_WINSCREEN_CH_BLINK_0005A = 40,
    WIN_SPR_WINSCREEN_CH_BLINK_0006 = 41,
    WIN_SPR_WINSCREEN_CH_BLINK_0006A = 42,
    WIN_SPR_WINSCREEN_CH_BLINK_0007 = 43,
    WIN_SPR_WINSCREEN_MM_0001 = 44,
    WIN_SPR_WINSCREEN_MM_0002 = 45,
    WIN_SPR_WINSCREEN_MM_0003 = 46,
    WIN_SPR_WINSCREEN_MM_0004 = 47,
    WIN_SPR_WINSCREEN_MM_0005 = 48,
    WIN_SPR_WINSCREEN_MM_0006 = 49,
    WIN_SPR_WINSCREEN_MM_0007 = 50,
    WIN_SPR_WINSCREEN_MM_BLINK_0004 = 51,
    WIN_SPR_WINSCREEN_MM_BLINK_0005 = 52,
    WIN_SPR_WINSCREEN_MM_BLINK_0005A = 53,
    WIN_SPR_WINSCREEN_MM_BLINK_0006 = 54,
    WIN_SPR_WINSCREEN_MM_BLINK_0006A = 55,
    WIN_SPR_WINSCREEN_MM_BLINK_0007 = 56,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0001 = 57,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0002 = 58,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0003 = 59,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0004 = 60,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0005 = 61,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0006 = 62,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0007 = 63,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0008 = 64,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0009 = 65,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0010 = 66,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0011 = 67,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0012 = 68,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0013 = 69,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0014 = 70,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0015 = 71,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0016 = 72,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0017 = 73,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0018 = 74,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0019 = 75,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0020 = 76,
    WIN_SPR_RESULTS_BANNER_NEW_RECORD_0021 = 77,
    WIN_SPR_RESULTS_NEW_RECORD_RED_FLASH = 78,
    WIN_SPR_RESULTS_BANNER_GOLLY_0001 = 79,
    WIN_SPR_RESULTS_BANNER_GOLLY_0002 = 80,
    WIN_SPR_RESULTS_BANNER_GOLLY_0003 = 81,
    WIN_SPR_RESULTS_BANNER_GOLLY_0004 = 82,
    WIN_SPR_RESULTS_BANNER_GOLLY_0005 = 83,
    WIN_SPR_RESULTS_BANNER_GOLLY_0006 = 84,
    WIN_SPR_RESULTS_BANNER_GOLLY_0007 = 85,
    WIN_SPR_RESULTS_BANNER_GOLLY_0008 = 86,
    WIN_SPR_RESULTS_BANNER_GOLLY_0009 = 87,
    WIN_SPR_RESULTS_BANNER_GOLLY_0010 = 88,
    WIN_SPR_RESULTS_BANNER_GOLLY_0011 = 89,
    WIN_SPR_RESULTS_BANNER_GOLLY_0012 = 90,
    WIN_SPR_RESULTS_BANNER_GOLLY_0013 = 91,
    WIN_SPR_RESULTS_BANNER_GOLLY_0014 = 92,
    WIN_SPR_RESULTS_BANNER_GOLLY_0015 = 93,
    WIN_SPR_RESULTS_BANNER_GOLLY_0016 = 94,
    WIN_SPR_RESULTS_BANNER_GOLLY_0017 = 95,
    WIN_SPR_RESULTS_BANNER_GOLLY_0018 = 96,
    WIN_SPR_RESULTS_BANNER_GOLLY_0019 = 97,
    WIN_SPR_RESULTS_BANNER_GOLLY_0020 = 98,
    WIN_SPR_RESULTS_BANNER_GOLLY_0021 = 99,
    WIN_SPR_RESULTS_GOLLY_RED_FLASH = 100,
    WIN_SPR_RESULTS_FX_PUFF_0001 = 101,
    WIN_SPR_RESULTS_FX_PUFF_0002 = 102,
    WIN_SPR_RESULTS_FX_PUFF_0003 = 103,
    WIN_SPR_RESULTS_FX_PUFF_0004 = 104,
    WIN_SPR_RESULTS_FX_PUFF_0005 = 105,
    WIN_SPR_RESULTS_FX_PUFF_0006 = 106,
    WIN_SPR_RESULTS_FX_PUFF_0007 = 107,
    WIN_SPR_RESULTS_FX_PUFF_0008 = 108,
    WIN_SPR_RESULTS_FX_PUFF_0009 = 109,
    WIN_SPR_RESULTS_FX_PUFF_0010 = 110,
    WIN_SPR_RESULTS_FX_PUFF_0011 = 111,
    WIN_SPR_RESULTS_FX_PUFF_0012 = 112,
    WIN_SPR_RESULTS_FX_PUFF_0013 = 113,
    WIN_SPR_RESULTS_FX_PUFF_0014 = 114,
    WIN_SPR_RESULTS_FX_PUFF_0015 = 115,
    WIN_SPR_RESULTS_FX_PUFF_0016 = 116,
    WIN_SPR_RESULTS_FX_STARS_0001 = 117,
    WIN_SPR_RESULTS_FX_STARS_0002 = 118,
    WIN_SPR_RESULTS_FX_STARS_0003 = 119,
    WIN_SPR_RESULTS_FX_STARS_0004 = 120,
    WIN_SPR_RESULTS_FX_STARS_0005 = 121,
    WIN_SPR_RESULTS_FX_STARS_0006 = 122,
    WIN_SPR_RESULTS_FX_STARS_0007 = 123,
    WIN_SPR_RESULTS_FX_STARS_0008 = 124,
    WIN_SPR_RESULTS_FX_STARS_0009 = 125,
    WIN_SPR_RESULTS_FX_STARS_0010 = 126,
    WIN_SPR_RESULTS_FX_STARS_0011 = 127,
    WIN_SPR_RESULTS_FX_STARS_0012 = 128,
    WIN_SPR_RESULTS_FX_STARS_0013 = 129,
    WIN_SPR_RESULTS_FX_STARS_0014 = 130,
    WIN_SPR_RESULTS_FX_STARS_0015 = 131,
    WIN_SPR_RESULTS_FX_STARS_0016 = 132,
    WIN_SPR_RESULTS_FX_STARS_0017 = 133,
    WIN_SPR_RESULTS_FX_STARS_0018 = 134,
    WIN_SPR_RESULTS_FX_STARS_0019 = 135,
    WIN_SPR_RESULTS_FX_STARS_0020 = 136,
    WIN_SPR_RESULTS_FX_STARS_0021 = 137,
    WIN_SPR_RESULTS_FX_STARS_0022 = 138,
    WIN_SPR_RESULTS_FX_STARS_0023 = 139,
    WIN_SPR_RESULTS_FX_STARS_0024 = 140,
    WIN_SPR_RESULTS_FX_STARS_0025 = 141,
    WIN_SPR_RESULTS_FX_STARS_0026 = 142,
    WIN_SPR_WINSCREEN_RESULTS_TITLE_A_0001 = 143,
    WIN_SPR_WINSCREEN_RESULTS_TITLE_A_0002 = 144,
    WIN_SPR_WINSCREEN_RESULTS_TITLE_A_0003 = 145,
    WIN_SPR_RESULTS_TRY_REGULAR_BG = 146,
    WIN_SPR_RESULTS_TRY_REGULAR_0001 = 147,
    WIN_SPR_RESULTS_TRY_REGULAR_0002 = 148,
    WIN_SPR_RESULTS_TRY_REGULAR_0003 = 149,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0001 = 150,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0002 = 151,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0003 = 152,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0004 = 153,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0005 = 154,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0006 = 155,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0007 = 156,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0008 = 157,
    WIN_SPR_RESULTS_TRY_REGULAR_SHEEN_0009 = 158,
    WIN_SPR_COUNT = 159
};

static const SpriteFrame WINSCREEN_FRAMES[159] = {
    { 0,    2,    2,  566,  458,  -282,  -229 }, // winscreen_board
    { 3,    2,  199,  362,    4,  -181,    -2 }, // winscreen_line
    { 3, 1353,  137,  397,   12,  -198,    -6 }, // winscreen_mdhr_title
    { 3,  731,  137,  140,   32,   -70,   -16 }, // winscreen_ch_title
    { 3,  943,  137,  139,   29,   -70,   -15 }, // winscreen_mm_title
    { 3, 1147,  137,   28,   28,   -14,   -14 }, // winscreen_grey_star_a
    { 3, 1177,  137,   28,   28,   -14,   -14 }, // winscreen_grey_star_b
    { 3, 1207,  137,   28,   28,   -14,   -14 }, // winscreen_grey_star_c
    { 3, 1237,  137,   28,   28,   -14,   -14 }, // winscreen_main_star_a
    { 3, 1084,  137,   27,   29,   -14,   -14 }, // winscreen_main_star_b
    { 3, 1267,  137,   28,   28,   -14,   -14 }, // winscreen_main_star_c
    { 3, 1331,  137,   20,   18,   -10,    -6 }, // winscreen_star_appear_0001
    { 3,  873,  137,   34,   30,   -16,   -14 }, // winscreen_star_appear_0002
    { 3,  568,  137,   45,   44,   -22,   -22 }, // winscreen_star_appear_0003
    { 3,  615,  137,   38,   39,   -20,   -19 }, // winscreen_star_appear_0004
    { 3,  655,  137,   34,   36,   -15,   -17 }, // winscreen_star_appear_0005
    { 3,  909,  137,   32,   30,   -15,   -14 }, // winscreen_star_appear_0006
    { 3, 1297,  137,   32,   28,   -15,   -14 }, // winscreen_star_appear_0007
    { 3, 1113,  137,   32,   29,   -15,   -14 }, // winscreen_star_appear_0008
    { 3, 1752,  137,   23,   11,     5,   -29 }, // winscreen_circle_0001
    { 3,  691,  137,   38,   36,     3,   -29 }, // winscreen_circle_0002
    { 3,  530,  137,   36,   56,     5,   -27 }, // winscreen_circle_0003
    { 3, 1083,    2,   44,   65,    -3,   -28 }, // winscreen_circle_0004
    { 3,  728,   70,   66,   64,   -25,   -28 }, // winscreen_circle_0005
    { 3, 1129,    2,   80,   65,   -39,   -28 }, // winscreen_circle_0006
    { 3, 1211,    2,   82,   65,   -41,   -28 }, // winscreen_circle_0007
    { 2, 1443, 1864,   81,   73,   -40,   -36 }, // winscreen_circle_0008
    { 2, 1526, 1864,   82,   73,   -41,   -36 }, // winscreen_circle_0009
    { 2, 1694, 1864,   82,   72,   -41,   -36 }, // winscreen_circle_0010
    { 2, 1778, 1864,   82,   72,   -41,   -36 }, // winscreen_circle_0011
    { 2, 1610, 1864,   82,   73,   -41,   -36 }, // winscreen_circle_0012
    { 0,  865,    2,  299,  431,  -155,  -214 }, // winscreen_ch_0001
    { 0,  570,    2,  293,  433,  -147,  -218 }, // winscreen_ch_0002
    { 0, 1166,    2,  290,  431,  -146,  -214 }, // winscreen_ch_0003
    { 0, 1458,    2,  286,  428,  -141,  -212 }, // winscreen_ch_0004
    { 0,  362,  462,  286,  425,  -141,  -208 }, // winscreen_ch_0005
    { 0, 1358,  462,  286,  420,  -141,  -203 }, // winscreen_ch_0006
    { 0, 1646,  462,  286,  417,  -141,  -200 }, // winscreen_ch_0007
    { 3,  796,   70,  122,   64,   -20,  -127 }, // winscreen_ch_blink_0004
    { 3,  400,  137,  128,   57,   -18,  -118 }, // winscreen_ch_blink_0005
    { 3, 1049,   70,  121,   61,   -21,  -122 }, // winscreen_ch_blink_0005a
    { 3,  920,   70,  127,   62,   -19,  -116 }, // winscreen_ch_blink_0006
    { 3, 1172,   70,  127,   60,   -19,  -116 }, // winscreen_ch_blink_0006a
    { 3, 1301,   70,  127,   60,   -25,  -112 }, // winscreen_ch_blink_0007
    { 0,  650,  462,  350,  425,  -165,  -211 }, // winscreen_mm_0001
    { 0, 1002,  462,  354,  425,  -173,  -210 }, // winscreen_mm_0002
    { 0,    2,  462,  358,  427,  -177,  -208 }, // winscreen_mm_0003
    { 0,    2,  891,  368,  416,  -185,  -200 }, // winscreen_mm_0004
    { 0,  372,  891,  361,  409,  -182,  -193 }, // winscreen_mm_0005
    { 0,  735,  891,  359,  404,  -181,  -189 }, // winscreen_mm_0006
    { 0, 1096,  891,  367,  401,  -186,  -185 }, // winscreen_mm_0007
    { 2,  994, 1864,  113,   76,   -16,  -134 }, // winscreen_mm_blink_0004
    { 2, 1220, 1864,  111,   74,   -18,  -124 }, // winscreen_mm_blink_0005
    { 2,  886, 1864,  106,   79,   -13,  -129 }, // winscreen_mm_blink_0005a
    { 2, 1109, 1864,  109,   75,   -19,  -120 }, // winscreen_mm_blink_0006
    { 2, 1333, 1864,  108,   74,   -17,  -120 }, // winscreen_mm_blink_0006a
    { 2, 1862, 1864,  115,   70,   -21,  -114 }, // winscreen_mm_blink_0007
    { 2,  813, 1864,   71,   84,   -40,   -49 }, // results_banner_new_record_0001
    { 2, 1825, 1636,   88,  106,   -48,   -69 }, // results_banner_new_record_0002
    { 2,  636, 1756,  101,  104,   -52,   -69 }, // results_banner_new_record_0003
    { 2,  140, 1864,  136,   88,   -68,   -52 }, // results_banner_new_record_0004
    { 2,    2, 1756,  168,  106,   -88,   -69 }, // results_banner_new_record_0005
    { 2, 1770, 1756,  202,   90,  -106,   -53 }, // results_banner_new_record_0006
    { 2,  278, 1864,  229,   86,  -120,   -49 }, // results_banner_new_record_0007
    { 2, 1223, 1636,  299,  110,  -156,   -69 }, // results_banner_new_record_0008
    { 2,  509, 1636,  355,  116,  -184,   -69 }, // results_banner_new_record_0009
    { 2, 1491, 1268,  401,  120,  -204,   -69 }, // results_banner_new_record_0010
    { 2, 1212,  871,  450,  124,  -228,   -69 }, // results_banner_new_record_0011
    { 2, 1306, 1756,  462,  103,  -230,   -46 }, // results_banner_new_record_0012
    { 2,    2, 1016,  489,  124,  -244,   -69 }, // results_banner_new_record_0013
    { 2,  503, 1268,  492,  121,  -246,   -69 }, // results_banner_new_record_0014
    { 2,  502, 1142,  503,  123,  -248,   -69 }, // results_banner_new_record_0015
    { 2, 1512, 1142,  499,  122,  -250,   -69 }, // results_banner_new_record_0016
    { 2,  493, 1016,  498,  124,  -250,   -69 }, // results_banner_new_record_0017
    { 2, 1521, 1514,  505,  118,  -252,   -69 }, // results_banner_new_record_0018
    { 2,    2, 1392,  505,  120,  -254,   -69 }, // results_banner_new_record_0019
    { 2,  509, 1392,  505,  120,  -254,   -69 }, // results_banner_new_record_0020
    { 2, 1016, 1392,  503,  120,  -252,   -69 }, // results_banner_new_record_0021
    { 3, 1430,   70,  372,   60,  -184,   -37 }, // results_new_record_red_flash
    { 2,  740, 1864,   71,   85,   -40,   -50 }, // results_banner_golly_0001
    { 2,  172, 1756,   88,  106,   -48,   -69 }, // results_banner_golly_0002
    { 2,  739, 1756,  101,  104,   -52,   -69 }, // results_banner_golly_0003
    { 2,    2, 1864,  136,   89,   -68,   -53 }, // results_banner_golly_0004
    { 2,  466, 1756,  168,  105,   -88,   -68 }, // results_banner_golly_0005
    { 2,  262, 1756,  202,  106,  -106,   -69 }, // results_banner_golly_0006
    { 2,  509, 1864,  229,   86,  -120,   -49 }, // results_banner_golly_0007
    { 2, 1524, 1636,  299,  110,  -156,   -69 }, // results_banner_golly_0008
    { 2,  866, 1636,  355,  116,  -184,   -69 }, // results_banner_golly_0009
    { 2, 1521, 1392,  401,  120,  -204,   -69 }, // results_banner_golly_0010
    { 2,  993, 1016,  450,  124,  -228,   -69 }, // results_banner_golly_0011
    { 2,  842, 1756,  462,  104,  -230,   -47 }, // results_banner_golly_0012
    { 2, 1445, 1016,  489,  124,  -244,   -69 }, // results_banner_golly_0013
    { 2,  997, 1268,  492,  121,  -246,   -69 }, // results_banner_golly_0014
    { 2, 1007, 1142,  503,  123,  -248,   -69 }, // results_banner_golly_0015
    { 2,    2, 1268,  499,  122,  -250,   -69 }, // results_banner_golly_0016
    { 2,    2, 1142,  498,  124,  -250,   -69 }, // results_banner_golly_0017
    { 2,    2, 1636,  505,  118,  -252,   -69 }, // results_banner_golly_0018
    { 2,    2, 1514,  505,  120,  -254,   -69 }, // results_banner_golly_0019
    { 2,  509, 1514,  505,  120,  -254,   -69 }, // results_banner_golly_0020
    { 2, 1016, 1514,  503,  120,  -252,   -69 }, // results_banner_golly_0021
    { 3,    2,  137,  396,   60,  -200,   -33 }, // results_golly_red_flash
    { 0, 1465,  891,  276,  359,  -242,  -180 }, // results_fx_puff_0001
    { 0,    2, 1309,  334,  359,  -242,  -180 }, // results_fx_puff_0002
    { 0,  338, 1309,  359,  359,  -242,  -180 }, // results_fx_puff_0003
    { 0,  699, 1309,  416,  359,  -242,  -180 }, // results_fx_puff_0004
    { 0, 1117, 1309,  425,  359,  -242,  -180 }, // results_fx_puff_0005
    { 0, 1544, 1309,  424,  359,  -242,  -180 }, // results_fx_puff_0006
    { 0,    2, 1670,  448,  359,  -242,  -180 }, // results_fx_puff_0007
    { 0,  452, 1670,  449,  359,  -242,  -180 }, // results_fx_puff_0008
    { 0,  903, 1670,  433,  359,  -242,  -180 }, // results_fx_puff_0009
    { 0, 1338, 1670,  397,  359,  -242,  -180 }, // results_fx_puff_0010
    { 1,    2,    2,  402,  359,  -242,  -180 }, // results_fx_puff_0011
    { 1,  406,    2,  416,  359,  -242,  -180 }, // results_fx_puff_0012
    { 1,  824,    2,  422,  359,  -242,  -180 }, // results_fx_puff_0013
    { 1, 1248,    2,  423,  359,  -242,  -180 }, // results_fx_puff_0014
    { 1,    2,  363,  409,  359,  -242,  -180 }, // results_fx_puff_0015
    { 1,  413,  363,  383,  359,  -242,  -180 }, // results_fx_puff_0016
    { 2, 1074,  363,  485,  339,  -242,  -180 }, // results_fx_stars_0001
    { 1,  798,  363,  303,  359,   -60,  -180 }, // results_fx_stars_0002
    { 1, 1103,  363,  313,  359,   -70,  -180 }, // results_fx_stars_0003
    { 2, 1676,  363,  324,  237,   -82,   -58 }, // results_fx_stars_0004
    { 1, 1418,  363,  334,  359,   -92,  -180 }, // results_fx_stars_0005
    { 1,    2,  724,  344,  359,  -102,  -180 }, // results_fx_stars_0006
    { 1,  348,  724,  357,  359,  -114,  -180 }, // results_fx_stars_0007
    { 1,  707,  724,  368,  359,  -126,  -180 }, // results_fx_stars_0008
    { 1, 1077,  724,  378,  359,  -136,  -180 }, // results_fx_stars_0009
    { 1, 1457,  724,  389,  359,  -146,  -180 }, // results_fx_stars_0010
    { 1,    2, 1085,  402,  359,  -160,  -180 }, // results_fx_stars_0011
    { 1,  406, 1085,  410,  359,  -168,  -180 }, // results_fx_stars_0012
    { 1,  818, 1085,  419,  359,  -176,  -180 }, // results_fx_stars_0013
    { 1, 1239, 1085,  432,  359,  -190,  -180 }, // results_fx_stars_0014
    { 1,    2, 1446,  442,  359,  -200,  -180 }, // results_fx_stars_0015
    { 1,  446, 1446,  459,  359,  -216,  -180 }, // results_fx_stars_0016
    { 1,  907, 1446,  462,  359,  -220,  -180 }, // results_fx_stars_0017
    { 1, 1371, 1446,  465,  359,  -222,  -180 }, // results_fx_stars_0018
    { 2,    2,    2,  470,  359,  -228,  -180 }, // results_fx_stars_0019
    { 2,  474,    2,  474,  359,  -232,  -180 }, // results_fx_stars_0020
    { 2,  950,    2,  476,  359,  -234,  -180 }, // results_fx_stars_0021
    { 2, 1428,    2,  474,  359,  -232,  -180 }, // results_fx_stars_0022
    { 2,    2,  363,  478,  359,  -236,  -180 }, // results_fx_stars_0023
    { 2,  482,  363,  478,  359,  -236,  -180 }, // results_fx_stars_0024
    { 2, 1561,  363,  113,  274,   130,  -180 }, // results_fx_stars_0025
    { 2,  962,  363,  110,  359,   132,  -180 }, // results_fx_stars_0026
    { 2,    2,  724,  788,  145,  -391,   -71 }, // winscreen_results_title_a_0001
    { 2,  792,  724,  788,  143,  -391,   -70 }, // winscreen_results_title_a_0002
    { 2,    2,  871,  788,  143,  -392,   -70 }, // winscreen_results_title_a_0003
    { 2,  792,  871,  418,  125,  -211,   -55 }, // results_try_regular_bg
    { 2,  726, 1955,  359,   66,  -182,   -26 }, // results_try_regular_0001
    { 3, 1295,    2,  360,   65,  -182,   -25 }, // results_try_regular_0002
    { 2, 1087, 1955,  360,   66,  -182,   -26 }, // results_try_regular_0003
    { 2, 1449, 1955,  359,   66,  -182,   -26 }, // results_try_regular_sheen_0001
    { 3,    2,    2,  359,   66,  -182,   -26 }, // results_try_regular_sheen_0002
    { 3, 1657,    2,  360,   65,  -182,   -25 }, // results_try_regular_sheen_0003
    { 3,    2,   70,  360,   65,  -182,   -25 }, // results_try_regular_sheen_0004
    { 2,    2, 1955,  360,   68,  -182,   -26 }, // results_try_regular_sheen_0005
    { 2,  364, 1955,  360,   68,  -182,   -26 }, // results_try_regular_sheen_0006
    { 3,  363,    2,  358,   66,  -181,   -26 }, // results_try_regular_sheen_0007
    { 3,  723,    2,  358,   66,  -181,   -26 }, // results_try_regular_sheen_0008
    { 3,  364,   70,  362,   65,  -182,   -25 }, // results_try_regular_sheen_0009
};
