#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "world1_native_sheets.h"
#endif
// Auto-generado por tools/pack_world1_extras.py (obstaculos Isla 1, banderas Run & Gun, humo poof).

#ifdef __PSP__
const int W1_OBS_ATLAS_PAGES = W1_NAT_OBS_PAGES;
#else
const int W1_OBS_ATLAS_PAGES = 1;
#endif
const int W1_OBS_COUNT = 8;
const int W1_OBS_FLAG_NOA_START = 20;
const int W1_OBS_FLAG_A_START = 30;
const int W1_OBS_FLAG_P_START = 40;
const int W1_OBS_POOF_START = 51;
const int W1_OBS_POOF_FRAMES = 19;
const int W1_OBS_BROKEN_MAUSOLEUM = 50;

struct W1ObstacleDef {
    uint8_t gate_bit;
    float poof_wx, poof_wy;
    int bg_spr; float bg_wx, bg_wy;
    int top0_spr; float top0_wx, top0_wy, top0_sort_y;
    int top1_spr; float top1_wx, top1_wy, top1_sort_y;
};

static const W1ObstacleDef W1_OBSTACLES[W1_OBS_COUNT] = {
    { 1u << 0,  -0.180f,  -5.370f,  0,  -0.160f,  -5.370f,  1,  -0.510f,  -5.670f,  -6.080f, -1,   0.000f,   0.000f,   0.000f }, // Stairs 3 (Veggies)
    { 1u << 1,  -1.300f,   5.040f,  2,  -1.300f,   5.040f,  3,  -1.310f,   5.420f,   5.200f, -1,   0.000f,   0.000f,   0.000f }, // Stairs 1 (Slime)
    { 1u << 2,   2.110f,   1.350f,  4,   2.040f,   1.210f,  5,   2.050f,   0.754f,   0.500f,  6,   2.030f,   1.970f,   1.750f }, // Bridge 2 (Forest)
    { 1u << 3,   5.840f,   2.250f,  7,   5.860f,   2.250f,  8,   6.202f,   1.920f,   1.500f,  9,   5.535f,   2.632f,   2.450f }, // Stairs 2 (Tree)
    { 1u << 4,   5.810f,  -4.020f, 10,   5.532f,  -3.816f, 11,   6.086f,  -4.218f,  -5.140f, 12,   5.057f,  -3.336f,  -2.850f }, // Bridge 3 (Frogs)
    { 1u << 5,  11.340f,   5.170f, 13,  11.360f,   5.170f, 14,  11.361f,   5.650f,   5.450f, -1,   0.000f,   0.000f,   0.000f }, // Stairs 5 (Blimp)
    { 1u << 6,  12.900f,  -0.540f, 15,  12.920f,  -0.540f, 16,  12.570f,  -0.840f,  -1.300f, 17,  13.287f,  -0.140f,  -0.350f }, // Stairs 4 (Flower)
    { 1u << 7,   8.180f,   6.010f, 18,   8.240f,   6.325f, 19,   8.286f,   6.840f,   6.655f, -1,   0.000f,   0.000f,   0.000f }, // Bridge 4 (Shmup Tutorial)
};

#ifndef __PSP__
static const SpriteFrame W1_OBS_FRAMES[70] = {
    { 0,    2,  931,  159,  167,   -80,   -84 }, // world1_stairs_veggie
    { 0, 1179, 1100,   69,   93,   -34,   -46 }, // world1_stairs_veggie_front_top
    { 0,  524,  931,  146,  117,   -73,   -58 }, // world1_stairs_slime
    { 0,  340, 1200,  126,   41,   -63,   -20 }, // world1_stairs_slime_top
    { 0,  702,  693,  236,  213,  -118,  -106 }, // world1_bridge_level_1-1
    { 0, 1624, 1100,  223,   56,  -112,   -28 }, // world1_bridge_level_1-1_front_top
    { 0, 1407, 1100,  215,   64,  -108,   -32 }, // world1_bridge_level_1-1_back_top
    { 0, 1887,  693,  155,  169,   -78,   -84 }, // world1_stairs_level_1-2
    { 0, 1332, 1100,   73,   89,   -36,   -44 }, // world1_stairs_level_1-2_front_top
    { 0, 1250, 1100,   80,   91,   -39,   -46 }, // world1_stairs_level_1-2_back_top
    { 0,  823,  371,  280,  285,  -140,  -142 }, // world1_bridge_frogs
    { 0, 1382,  693,  155,  193,   -78,   -96 }, // world1_bridge_frogs_front_top
    { 0, 1539,  693,  176,  187,   -88,   -94 }, // world1_bridge_frogs_back_top
    { 0,  378,  931,  144,  140,   -72,   -70 }, // world1_stairs_blimp
    { 0,  209, 1200,  129,   43,   -64,   -22 }, // world1_stairs_blimp_top
    { 0, 1717,  693,  168,  187,   -84,   -94 }, // world1_stairs_king_dice
    { 0,  790,  931,   87,  109,   -44,   -54 }, // world1_stairs_king_dice_front_top
    { 0,  879,  931,   84,  108,   -42,   -54 }, // world1_stairs_king_dice_back_top
    { 0,    2,    2,  232,  367,  -116,  -184 }, // world1_bridge_plane_tutorial
    { 0,    2, 1200,  205,   56,  -102,   -28 }, // world1_bridge_plane_tutorial_front_top
    { 0,  426, 1100,   66,   97,   -32,   -39 }, // level_flag_noA_0011
    { 0, 1714,  931,   69,   98,   -32,   -39 }, // level_flag_noA_0012
    { 0,  494, 1100,   70,   97,   -33,   -39 }, // level_flag_noA_0013
    { 0, 1785,  931,   69,   98,   -33,   -39 }, // level_flag_noA_0014
    { 0, 1856,  931,   69,   98,   -33,   -38 }, // level_flag_noA_0015
    { 0, 1105,  931,   67,   99,   -32,   -39 }, // level_flag_noA_0016
    { 0, 1039, 1100,   67,   96,   -32,   -38 }, // level_flag_noA_0017
    { 0,  566, 1100,   65,   97,   -32,   -39 }, // level_flag_noA_0018
    { 0, 1174,  931,   64,   99,   -33,   -39 }, // level_flag_noA_0019
    { 0, 1927,  931,   67,   98,   -33,   -40 }, // level_flag_noA_0020
    { 0, 1240,  931,   66,   99,   -32,   -39 }, // level_flag_A_0011
    { 0,    2, 1100,   69,   98,   -32,   -39 }, // level_flag_A_0012
    { 0,  633, 1100,   70,   97,   -33,   -37 }, // level_flag_A_0013
    { 0,   73, 1100,   69,   98,   -33,   -39 }, // level_flag_A_0014
    { 0,  144, 1100,   69,   98,   -33,   -38 }, // level_flag_A_0015
    { 0,  705, 1100,   67,   97,   -32,   -39 }, // level_flag_A_0016
    { 0,  215, 1100,   68,   98,   -33,   -38 }, // level_flag_A_0017
    { 0, 1308,  931,   65,   99,   -32,   -39 }, // level_flag_A_0018
    { 0, 1375,  931,   64,   99,   -33,   -39 }, // level_flag_A_0019
    { 0,  965,  931,   67,  100,   -33,   -40 }, // level_flag_A_0020
    { 0, 1441,  931,   66,   99,   -32,   -39 }, // level_flag_P_0011
    { 0, 1034,  931,   69,  100,   -32,   -39 }, // level_flag_P_0012
    { 0,  774, 1100,   70,   97,   -33,   -39 }, // level_flag_P_0013
    { 0,  285, 1100,   69,   98,   -33,   -39 }, // level_flag_P_0014
    { 0, 1108, 1100,   69,   96,   -33,   -36 }, // level_flag_P_0015
    { 0, 1509,  931,   67,   99,   -32,   -39 }, // level_flag_P_0016
    { 0,  356, 1100,   68,   98,   -33,   -38 }, // level_flag_P_0017
    { 0, 1578,  931,   65,   99,   -32,   -39 }, // level_flag_P_0018
    { 0,  846, 1100,   63,   97,   -32,   -39 }, // level_flag_P_0019
    { 0, 1645,  931,   67,   99,   -33,   -40 }, // level_flag_P_0020
    { 0,  492,    2,  307,  338,  -153,  -169 }, // world1_icon_broken_mausoleum
    { 0,  672,  931,  116,  116,   -55,    16 }, // big_cloud_fx_0000
    { 0,  940,  693,  192,  201,   -89,   -31 }, // big_cloud_fx_0001
    { 0,  482,  693,  218,  221,  -107,   -42 }, // big_cloud_fx_0002
    { 0,    2,  693,  226,  236,  -108,   -47 }, // big_cloud_fx_0003
    { 0, 1105,  371,  238,  250,  -113,   -55 }, // big_cloud_fx_0004
    { 0,  557,  371,  264,  288,  -121,   -76 }, // big_cloud_fx_0005
    { 0,    2,  371,  274,  320,  -131,  -107 }, // big_cloud_fx_0006
    { 0, 1322,    2,  262,  324,  -124,  -123 }, // big_cloud_fx_0007
    { 0, 1586,    2,  258,  324,  -128,  -144 }, // big_cloud_fx_0008
    { 0,  801,    2,  258,  330,  -131,  -156 }, // big_cloud_fx_0009
    { 0, 1061,    2,  259,  330,  -135,  -166 }, // big_cloud_fx_0010
    { 0,  236,    2,  254,  340,  -130,  -182 }, // big_cloud_fx_0011
    { 0,  278,  371,  277,  308,  -156,  -191 }, // big_cloud_fx_0012
    { 0, 1345,  371,  262,  242,  -143,  -194 }, // big_cloud_fx_0013
    { 0, 1609,  371,  257,  238,  -135,  -203 }, // big_cloud_fx_0014
    { 0,  230,  693,  250,  236,  -131,  -210 }, // big_cloud_fx_0015
    { 0, 1134,  693,  246,  196,  -128,  -208 }, // big_cloud_fx_0016
    { 0,  163,  931,  213,  159,  -107,  -208 }, // big_cloud_fx_0017
    { 0,  911, 1100,  126,   97,   -76,  -208 }, // big_cloud_fx_0018
};
#endif
