#pragma once
#include "atlas_types.h"

const float MAP_PX_PER_UNIT = 100.0f;
const float MAP_ORG_X = -21.50f;
const float MAP_ORG_Y = 10.74f;
const int MAP_TILE_W = 2048;
const int MAP_TILE_H = 1152;
const int MAP_TILE_COUNT = 4;

enum MapCupAnim {
    MAP_IDLE_UP = 0,
    MAP_IDLE_DIAG_UP = 1,
    MAP_IDLE_SIDE = 2,
    MAP_IDLE_DIAG_DOWN = 3,
    MAP_IDLE_DOWN = 4,
    MAP_WALK_UP = 5,
    MAP_WALK_DIAG_UP = 6,
    MAP_WALK_SIDE = 7,
    MAP_WALK_DIAG_DOWN = 8,
    MAP_WALK_DOWN = 9,
    MAP_DUST = 10,
    MAP_CUP_ANIM_COUNT = 11
};

static const SpriteAnimDef MAP_CUP_ANIMS[MAP_CUP_ANIM_COUNT] = {
    {   0,  8, 16.0f, true  }, // MAP_IDLE_UP
    {   8,  8, 16.0f, true  }, // MAP_IDLE_DIAG_UP
    {  16,  8, 16.0f, true  }, // MAP_IDLE_SIDE
    {  24,  8, 16.0f, true  }, // MAP_IDLE_DIAG_DOWN
    {  32,  8, 16.0f, true  }, // MAP_IDLE_DOWN
    {  40, 16, 30.0f, true  }, // MAP_WALK_UP
    {  56, 16, 30.0f, true  }, // MAP_WALK_DIAG_UP
    {  72, 16, 30.0f, true  }, // MAP_WALK_SIDE
    {  88, 16, 30.0f, true  }, // MAP_WALK_DIAG_DOWN
    { 104, 16, 30.0f, true  }, // MAP_WALK_DOWN
    { 120, 19, 24.0f, false }, // MAP_DUST
};

static const SpriteFrame MAP_CUP_FRAMES[139] = {
    { 0,  401,  685,  55,  78,  -27,  -67 }, // cuphead_world_map_up_idle_0001
    { 0,  458,  685,  53,  78,  -26,  -67 }, // cuphead_world_map_up_idle_0002
    { 0,  289,  685,  54,  79,  -27,  -67 }, // cuphead_world_map_up_idle_0003
    { 0,  175,  685,  55,  79,  -27,  -66 }, // cuphead_world_map_up_idle_0004
    { 0,  117,  685,  56,  79,  -27,  -66 }, // cuphead_world_map_up_idle_0005
    { 0,  232,  685,  55,  79,  -27,  -66 }, // cuphead_world_map_up_idle_0004
    { 0,  345,  685,  54,  79,  -27,  -67 }, // cuphead_world_map_up_idle_0003
    { 0,  513,  685,  53,  78,  -26,  -67 }, // cuphead_world_map_up_idle_0002
    { 0,  381,  597,  57,  84,  -27,  -67 }, // cuphead_world_map_diag_up_idle_0001
    { 0,  736,  597,  57,  81,  -27,  -65 }, // cuphead_world_map_diag_up_idle_0002
    { 0,  616,  597,  58,  82,  -27,  -66 }, // cuphead_world_map_diag_up_idle_0003
    { 0,  795,  597,  57,  81,  -26,  -65 }, // cuphead_world_map_diag_up_idle_0004
    { 0,  854,  597,  57,  81,  -26,  -64 }, // cuphead_world_map_diag_up_idle_0005
    { 0,  913,  597,  57,  81,  -26,  -65 }, // cuphead_world_map_diag_up_idle_0004
    { 0,  676,  597,  58,  82,  -27,  -66 }, // cuphead_world_map_diag_up_idle_0003
    { 0,    2,  685,  57,  81,  -27,  -65 }, // cuphead_world_map_diag_up_idle_0002
    { 0,  899,  411,  64,  90,  -35,  -70 }, // cuphead_world_map_side_idle_0001
    { 0,    2,  505,  63,  90,  -34,  -70 }, // cuphead_world_map_side_idle_0002
    { 0,  322,  411,  63,  91,  -34,  -70 }, // cuphead_world_map_side_idle_0003
    { 0,  387,  411,  63,  91,  -34,  -70 }, // cuphead_world_map_side_idle_0004
    { 0,  390,  505,  63,  89,  -34,  -68 }, // cuphead_world_map_side_idle_0005
    { 0,  452,  411,  63,  91,  -34,  -70 }, // cuphead_world_map_side_idle_0004
    { 0,  517,  411,  63,  91,  -34,  -70 }, // cuphead_world_map_side_idle_0003
    { 0,   67,  505,  63,  90,  -34,  -70 }, // cuphead_world_map_side_idle_0002
    { 0,    2,  112,  61, 101,  -32,  -77 }, // cuphead_world_map_diag_down_idle_0001
    { 0,  664,    2,  61, 102,  -31,  -77 }, // cuphead_world_map_diag_down_idle_0002
    { 0,  727,    2,  61, 102,  -31,  -77 }, // cuphead_world_map_diag_down_idle_0002
    { 0,  853,    2,  62, 101,  -32,  -76 }, // cuphead_world_map_diag_down_idle_0004
    { 0,  600,    2,  62, 102,  -32,  -76 }, // cuphead_world_map_diag_down_idle_0005
    { 0,  917,    2,  62, 101,  -32,  -76 }, // cuphead_world_map_diag_down_idle_0004
    { 0,  240,    2,  60, 104,  -31,  -77 }, // cuphead_world_map_diag_down_idle_0003
    { 0,  790,    2,  61, 102,  -31,  -77 }, // cuphead_world_map_diag_down_idle_0002
    { 0,  179,  314,  54,  95,  -27,  -78 }, // cuphead_world_map_down_idle_0001
    { 0,  361,  314,  53,  94,  -26,  -76 }, // cuphead_world_map_down_idle_0002
    { 0,  869,  112,  54,  98,  -27,  -81 }, // cuphead_world_map_down_idle_0003
    { 0,  698,  112,  55,  98,  -27,  -80 }, // cuphead_world_map_down_idle_0004
    { 0,  247,  215,  55,  97,  -28,  -79 }, // cuphead_world_map_down_idle_0005
    { 0,  755,  112,  55,  98,  -27,  -80 }, // cuphead_world_map_down_idle_0004
    { 0,  925,  112,  54,  98,  -27,  -81 }, // cuphead_world_map_down_idle_0003
    { 0,  416,  314,  53,  94,  -26,  -76 }, // cuphead_world_map_down_idle_0002
    { 0,  125,  597,  66,  85,  -33,  -70 }, // cuphead_world_map_up_walk_0005
    { 0,  626,  505,  67,  88,  -32,  -71 }, // cuphead_world_map_up_walk_0006
    { 0,  582,  411,  63,  91,  -29,  -72 }, // cuphead_world_map_up_walk_0007
    { 0,  299,  314,  60,  94,  -28,  -71 }, // cuphead_world_map_up_walk_0008
    { 0,  941,  215,  59,  95,  -28,  -68 }, // cuphead_world_map_up_walk_0009
    { 0,  749,  215,  62,  95,  -28,  -67 }, // cuphead_world_map_up_walk_0010
    { 0,  564,  215,  61,  96,  -29,  -66 }, // cuphead_world_map_up_walk_0011
    { 0,  662,  314,  65,  92,  -30,  -68 }, // cuphead_world_map_up_walk_0012
    { 0,  547,  597,  67,  82,  -32,  -70 }, // cuphead_world_map_up_walk_0013
    { 0,  890,  505,  66,  87,  -33,  -71 }, // cuphead_world_map_up_walk_0014
    { 0,  796,  314,  63,  92,  -33,  -72 }, // cuphead_world_map_up_walk_0015
    { 0,  689,  215,  58,  96,  -32,  -70 }, // cuphead_world_map_up_walk_0016
    { 0,   65,  215,  60,  97,  -33,  -67 }, // cuphead_world_map_up_walk_0001
    { 0,  812,  112,  55,  98,  -30,  -66 }, // cuphead_world_map_up_walk_0002
    { 0,  122,  314,  55,  95,  -30,  -66 }, // cuphead_world_map_up_walk_0003
    { 0,  761,  505,  63,  88,  -33,  -67 }, // cuphead_world_map_up_walk_0004
    { 0,  235,  314,  62,  94,  -32,  -66 }, // cuphead_world_map_diag_up_walk_0001
    { 0,  436,  215,  62,  96,  -32,  -67 }, // cuphead_world_map_diag_up_walk_0002
    { 0,  516,  505,  55,  89,  -26,  -64 }, // cuphead_world_map_diag_up_walk_0003
    { 0,  440,  597,  52,  84,  -23,  -67 }, // cuphead_world_map_diag_up_walk_0004
    { 0,  494,  597,  51,  84,  -24,  -70 }, // cuphead_world_map_diag_up_walk_0005
    { 0,   69,  597,  54,  86,  -25,  -70 }, // cuphead_world_map_diag_up_walk_0006
    { 0,  534,  314,  58,  93,  -25,  -71 }, // cuphead_world_map_diag_up_walk_0007
    { 0,  925,  314,  60,  92,  -25,  -69 }, // cuphead_world_map_diag_up_walk_0008
    { 0,  729,  314,  65,  92,  -28,  -67 }, // cuphead_world_map_diag_up_walk_0009
    { 0,  776,  411,  60,  91,  -25,  -66 }, // cuphead_world_map_diag_up_walk_0010
    { 0,  455,  505,  59,  89,  -27,  -66 }, // cuphead_world_map_diag_up_walk_0011
    { 0,   61,  685,  54,  81,  -25,  -65 }, // cuphead_world_map_diag_up_walk_0012
    { 0,  193,  597,  51,  85,  -24,  -69 }, // cuphead_world_map_diag_up_walk_0013
    { 0,  573,  505,  51,  89,  -24,  -70 }, // cuphead_world_map_diag_up_walk_0014
    { 0,  127,  215,  58,  97,  -28,  -72 }, // cuphead_world_map_diag_up_walk_0015
    { 0,    2,  215,  61,  97,  -30,  -71 }, // cuphead_world_map_diag_up_walk_0016
    { 0,  124,  411,  64,  91,  -34,  -72 }, // cuphead_world_map_side_walk_0005
    { 0,  712,  411,  62,  91,  -32,  -71 }, // cuphead_world_map_side_walk_0006
    { 0,  813,  215,  62,  95,  -33,  -76 }, // cuphead_world_map_side_walk_0007
    { 0,  647,  411,  63,  91,  -33,  -75 }, // cuphead_world_map_side_walk_0008
    { 0,  594,  314,  66,  92,  -33,  -74 }, // cuphead_world_map_side_walk_0009
    { 0,  190,  411,  64,  91,  -32,  -73 }, // cuphead_world_map_side_walk_0010
    { 0,  262,  505,  62,  90,  -33,  -71 }, // cuphead_world_map_side_walk_0011
    { 0,  326,  505,  62,  90,  -33,  -71 }, // cuphead_world_map_side_walk_0012
    { 0,  132,  505,  63,  90,  -33,  -70 }, // cuphead_world_map_side_walk_0013
    { 0,  826,  505,  62,  88,  -33,  -68 }, // cuphead_world_map_side_walk_0014
    { 0,  256,  411,  64,  91,  -34,  -72 }, // cuphead_world_map_side_walk_0015
    { 0,  197,  505,  63,  90,  -34,  -70 }, // cuphead_world_map_side_walk_0016
    { 0,    2,  597,  65,  86,  -34,  -69 }, // cuphead_world_map_side_walk_0001
    { 0,  246,  597,  67,  84,  -36,  -68 }, // cuphead_world_map_side_walk_0002
    { 0,  315,  597,  64,  84,  -34,  -68 }, // cuphead_world_map_side_walk_0003
    { 0,  695,  505,  64,  88,  -34,  -70 }, // cuphead_world_map_side_walk_0004
    { 0,  861,  314,  62,  92,  -32,  -78 }, // cuphead_world_map_diag_down_walk_0005
    { 0,  304,  215,  64,  96,  -34,  -80 }, // cuphead_world_map_diag_down_walk_0006
    { 0,  307,  112,  65, 100,  -35,  -83 }, // cuphead_world_map_diag_down_walk_0007
    { 0,  179,    2,  59, 105,  -32,  -82 }, // cuphead_world_map_diag_down_walk_0008
    { 0,  302,    2,  55, 104,  -29,  -81 }, // cuphead_world_map_diag_down_walk_0009
    { 0,  421,    2,  59, 103,  -31,  -78 }, // cuphead_world_map_diag_down_walk_0010
    { 0,   65,  112,  61, 101,  -30,  -80 }, // cuphead_world_map_diag_down_walk_0011
    { 0,  504,  112,  62,  99,  -32,  -81 }, // cuphead_world_map_diag_down_walk_0012
    { 0,  439,  112,  63,  99,  -32,  -82 }, // cuphead_world_map_diag_down_walk_0013
    { 0,  187,  215,  58,  97,  -32,  -83 }, // cuphead_world_map_diag_down_walk_0014
    { 0,  568,  112,  60,  99,  -31,  -83 }, // cuphead_world_map_diag_down_walk_0015
    { 0,  627,  215,  60,  96,  -33,  -79 }, // cuphead_world_map_diag_down_walk_0016
    { 0,  630,  112,  66,  98,  -34,  -80 }, // cuphead_world_map_diag_down_walk_0001
    { 0,  877,  215,  62,  95,  -34,  -77 }, // cuphead_world_map_diag_down_walk_0002
    { 0,    2,  411,  59,  92,  -32,  -73 }, // cuphead_world_map_diag_down_walk_0003
    { 0,   63,  411,  59,  92,  -32,  -74 }, // cuphead_world_map_diag_down_walk_0004
    { 0,  370,  215,  64,  96,  -31,  -82 }, // cuphead_world_map_down_walk_0005
    { 0,  471,  314,  61,  93,  -32,  -83 }, // cuphead_world_map_down_walk_0006
    { 0,    2,  314,  58,  95,  -32,  -86 }, // cuphead_world_map_down_walk_0007
    { 0,  190,  112,  58, 101,  -34,  -84 }, // cuphead_world_map_down_walk_0008
    { 0,    2,    2,  56, 108,  -30,  -84 }, // cuphead_world_map_down_walk_0009
    { 0,   60,    2,  59, 106,  -32,  -83 }, // cuphead_world_map_down_walk_0010
    { 0,  359,    2,  60, 103,  -33,  -80 }, // cuphead_world_map_down_walk_0011
    { 0,  250,  112,  55, 101,  -30,  -81 }, // cuphead_world_map_down_walk_0012
    { 0,  500,  215,  62,  96,  -34,  -82 }, // cuphead_world_map_down_walk_0013
    { 0,  838,  411,  59,  91,  -30,  -84 }, // cuphead_world_map_down_walk_0014
    { 0,   62,  314,  58,  95,  -27,  -85 }, // cuphead_world_map_down_walk_0015
    { 0,  128,  112,  60, 101,  -28,  -85 }, // cuphead_world_map_down_walk_0016
    { 0,  121,    2,  56, 106,  -27,  -82 }, // cuphead_world_map_down_walk_0001
    { 0,  542,    2,  56, 103,  -26,  -81 }, // cuphead_world_map_down_walk_0002
    { 0,  482,    2,  58, 103,  -26,  -80 }, // cuphead_world_map_down_walk_0003
    { 0,  374,  112,  63, 100,  -29,  -81 }, // cuphead_world_map_down_walk_0004
    { 0,  323,  768,  19,  17,   -9,   22 }, // world_playerDustA_0001
    { 0,  303,  768,  18,  19,   -9,   18 }, // world_playerDustA_0002
    { 0,  278,  768,  23,  19,  -11,   17 }, // world_playerDustA_0003
    { 0,  252,  768,  24,  20,  -12,   14 }, // world_playerDustA_0004
    { 0,  223,  768,  27,  24,  -14,   10 }, // world_playerDustA_0005
    { 0,  191,  768,  30,  28,  -16,    7 }, // world_playerDustA_0006
    { 0,  157,  768,  32,  29,  -18,    4 }, // world_playerDustA_0007
    { 0,  123,  768,  32,  32,  -17,    1 }, // world_playerDustA_0008
    { 0,   86,  768,  35,  39,  -18,   -5 }, // world_playerDustA_0009
    { 0,   47,  768,  37,  40,  -20,   -6 }, // world_playerDustA_0010
    { 0,    2,  768,  43,  43,  -22,  -10 }, // world_playerDustA_0011
    { 0,  896,  685,  45,  48,  -22,  -16 }, // world_playerDustA_0012
    { 0,  731,  685,  44,  51,  -23,  -18 }, // world_playerDustA_0013
    { 0,  943,  685,  51,  47,  -25,  -19 }, // world_playerDustA_0014
    { 0,  838,  685,  56,  48,  -26,  -22 }, // world_playerDustA_0015
    { 0,  669,  685,  60,  51,  -28,  -26 }, // world_playerDustA_0016
    { 0,  777,  685,  59,  50,  -30,  -26 }, // world_playerDustA_0017
    { 0,  568,  685,  57,  52,  -30,  -28 }, // world_playerDustA_0018
    { 0,  627,  685,  40,  52,  -17,  -31 }, // world_playerDustA_0019
};


const int W1_ENT_PAGES = 2;
const int W1_WAT_PAGES = 16;

static const SpriteFrame W1_ENT_FRAMES[393] = {
    {  0, 1649, 1219,  121,  189,   -53,   -96 }, // boss_flag_noA_noContract_0017
    {  0,  378, 1608,  122,  188,   -53,   -96 }, // boss_flag_noA_noContract_0018
    {  0, 1662, 1417,  124,  188,   -53,   -96 }, // boss_flag_noA_noContract_0019
    {  0, 1400, 1219,  123,  189,   -53,   -97 }, // boss_flag_noA_noContract_0020
    {  0, 1772, 1219,  121,  189,   -53,   -96 }, // boss_flag_noA_noContract_0021
    {  0, 1858, 1608,  120,  188,   -53,   -96 }, // boss_flag_noA_noContract_0022
    {  0, 1094, 1798,  118,  188,   -53,   -96 }, // boss_flag_noA_noContract_0023
    {  1, 1164,    2,  111,  188,   -53,   -96 }, // boss_flag_noA_noContract_0024
    {  1,  936,    2,  112,  188,   -55,   -96 }, // boss_flag_noA_noContract_0025
    {  1,  588,    2,  114,  188,   -54,   -96 }, // boss_flag_noA_noContract_0026
    {  0, 1574, 1798,  116,  188,   -53,   -96 }, // boss_flag_noA_noContract_0027
    {  0,    2, 1417,  118,  189,   -53,   -96 }, // boss_flag_noA_noContract_0028
    {  1,  664, 1368,   46,   23,   -37,    81 }, // boss_flag_shadow_0001
    {  1,  334, 1368,   48,   24,   -39,    81 }, // boss_flag_shadow_0002
    {  1,  384, 1368,   48,   24,   -39,    81 }, // boss_flag_shadow_0003
    {  0,  874, 1608,  121,  188,   -53,   -96 }, // boss_flag_ANY_expert_0017
    {  0,  859, 1219,  122,  190,   -53,   -96 }, // boss_flag_ANY_expert_0018
    {  0, 1788, 1417,  124,  188,   -53,   -96 }, // boss_flag_ANY_expert_0019
    {  0,  128, 1608,  123,  188,   -53,   -96 }, // boss_flag_ANY_expert_0020
    {  0,  997, 1608,  121,  188,   -53,   -96 }, // boss_flag_ANY_expert_0021
    {  0,    2, 1798,  120,  188,   -53,   -96 }, // boss_flag_ANY_expert_0022
    {  0,  122, 1417,  118,  189,   -53,   -97 }, // boss_flag_ANY_expert_0023
    {  1, 1277,    2,  111,  188,   -53,   -96 }, // boss_flag_ANY_expert_0024
    {  0,  591, 1417,  110,  189,   -53,   -96 }, // boss_flag_ANY_expert_0025
    {  0,  362, 1417,  114,  189,   -54,   -96 }, // boss_flag_ANY_expert_0026
    {  0, 1692, 1798,  116,  188,   -53,   -96 }, // boss_flag_ANY_expert_0027
    {  0,  242, 1417,  118,  189,   -53,   -96 }, // boss_flag_ANY_expert_0028
    {  0,  502, 1608,  122,  188,   -54,   -96 }, // boss_flag_S_expert_0017
    {  0, 1141, 1417,  132,  188,   -63,   -96 }, // boss_flag_S_expert_0018
    {  0, 1408, 1417,  125,  188,   -54,   -96 }, // boss_flag_S_expert_0019
    {  0,  626, 1608,  122,  188,   -52,   -96 }, // boss_flag_S_expert_0020
    {  0, 1895, 1219,  121,  189,   -53,   -96 }, // boss_flag_S_expert_0021
    {  0, 1914, 1417,  124,  188,   -57,   -96 }, // boss_flag_S_expert_0022
    {  0, 1275, 1417,  131,  188,   -66,   -96 }, // boss_flag_S_expert_0023
    {  1,  115,  192,  110,  188,   -53,   -96 }, // boss_flag_S_expert_0024
    {  0,  703, 1417,  110,  189,   -53,   -97 }, // boss_flag_S_expert_0025
    {  1,  120,    2,  115,  188,   -55,   -96 }, // boss_flag_S_expert_0026
    {  0, 1214, 1798,  118,  188,   -55,   -96 }, // boss_flag_S_expert_0027
    {  0, 1120, 1608,  121,  188,   -56,   -96 }, // boss_flag_S_expert_0028
    {  0, 1243, 1608,  121,  188,   -53,   -96 }, // boss_flag_A_contract_0017
    {  0,  750, 1608,  122,  188,   -53,   -96 }, // boss_flag_A_contract_0018
    {  0,    2, 1608,  124,  188,   -53,   -96 }, // boss_flag_A_contract_0019
    {  0, 1535, 1417,  125,  188,   -55,   -96 }, // boss_flag_A_contract_0020
    {  0, 1366, 1608,  121,  188,   -53,   -96 }, // boss_flag_A_contract_0021
    {  0, 1489, 1608,  121,  188,   -54,   -96 }, // boss_flag_A_contract_0022
    {  0, 1334, 1798,  118,  188,   -53,   -96 }, // boss_flag_A_contract_0023
    {  1, 1390,    2,  111,  188,   -54,   -96 }, // boss_flag_A_contract_0024
    {  0,  815, 1417,  110,  189,   -53,   -97 }, // boss_flag_A_contract_0025
    {  1,  704,    2,  114,  188,   -54,   -96 }, // boss_flag_A_contract_0026
    {  0, 1810, 1798,  116,  188,   -53,   -96 }, // boss_flag_A_contract_0027
    {  0,  124, 1798,  120,  188,   -55,   -96 }, // boss_flag_A_contract_0028
    {  0, 1612, 1608,  121,  188,   -53,   -96 }, // boss_flag_noA_contract_0017
    {  0, 1525, 1219,  122,  189,   -53,   -96 }, // boss_flag_noA_contract_0018
    {  0,  733, 1219,  124,  190,   -53,   -96 }, // boss_flag_noA_contract_0019
    {  0,  253, 1608,  123,  188,   -53,   -96 }, // boss_flag_noA_contract_0020
    {  0, 1735, 1608,  121,  188,   -53,   -96 }, // boss_flag_noA_contract_0021
    {  0,  246, 1798,  120,  188,   -53,   -96 }, // boss_flag_noA_contract_0022
    {  0,  368, 1798,  119,  188,   -54,   -96 }, // boss_flag_noA_contract_0023
    {  1, 1503,    2,  111,  188,   -53,   -96 }, // boss_flag_noA_contract_0024
    {  1, 1050,    2,  112,  188,   -55,   -96 }, // boss_flag_noA_contract_0025
    {  1,  820,    2,  114,  188,   -54,   -96 }, // boss_flag_noA_contract_0026
    {  0, 1928, 1798,  116,  188,   -53,   -96 }, // boss_flag_noA_contract_0027
    {  0, 1454, 1798,  118,  188,   -53,   -96 }, // boss_flag_noA_contract_0028
    {  1,  712, 1368,   43,   23,   -45,    77 }, // boss_flag_noA_noContract_0001
    {  1,  566, 1368,   47,   23,   -51,    73 }, // boss_flag_noA_noContract_0002
    {  1,  203, 1368,   45,   25,   -49,    70 }, // boss_flag_noA_noContract_0003
    {  1, 1082, 1301,   44,   49,   -46,    46 }, // boss_flag_noA_noContract_0004
    {  1, 1765, 1212,   52,   67,   -52,    26 }, // boss_flag_noA_noContract_0005
    {  1,  948,  926,   59,   96,   -55,    -3 }, // boss_flag_noA_noContract_0006
    {  1,  645,  688,   65,  116,   -58,   -23 }, // boss_flag_noA_noContract_0007
    {  1,  982,  540,   71,  141,   -60,   -48 }, // boss_flag_noA_noContract_0008
    {  1,  616,  192,   77,  167,   -64,   -73 }, // boss_flag_noA_noContract_0009
    {  0, 1603,  987,   80,  200,   -68,  -107 }, // boss_flag_noA_noContract_0010
    {  0,  178, 1219,   86,  195,   -55,  -102 }, // boss_flag_noA_noContract_0011
    {  0,  441, 1219,   96,  191,   -55,   -98 }, // boss_flag_noA_noContract_0012
    {  1,  227,  192,  105,  188,   -53,   -96 }, // boss_flag_noA_noContract_0013
    {  0,  478, 1417,  111,  189,   -53,   -96 }, // boss_flag_noA_noContract_0014
    {  0,  983, 1219,  115,  190,   -53,   -96 }, // boss_flag_noA_noContract_0015
    {  0,  489, 1798,  119,  188,   -53,   -96 }, // boss_flag_noA_noContract_0016
    {  1, 1527, 1368,   19,   12,   -36,    84 }, // boss_flag_intro_shadow_0001
    {  1, 1085, 1368,   28,   16,   -38,    82 }, // boss_flag_intro_shadow_0002
    {  1,  923, 1368,   36,   21,   -39,    81 }, // boss_flag_intro_shadow_0003
    {  1,  250, 1368,   44,   25,   -40,    80 }, // boss_flag_intro_shadow_0004
    {  1,  105, 1368,   47,   25,   -40,    80 }, // boss_flag_intro_shadow_0005
    {  1,   54, 1368,   49,   25,   -40,    80 }, // boss_flag_intro_shadow_0006
    {  1, 1949, 1301,   50,   25,   -41,    80 }, // boss_flag_intro_shadow_0007
    {  1,    2, 1368,   50,   25,   -41,    80 }, // boss_flag_intro_shadow_0008
    {  1, 1802, 1301,   49,   26,   -40,    80 }, // boss_flag_intro_shadow_0009
    {  1, 1542, 1301,   49,   27,   -40,    79 }, // boss_flag_intro_shadow_0010
    {  1,  877, 1368,   44,   21,   -46,    78 }, // boss_flag_ANY_expert_0001
    {  1,  154, 1368,   47,   25,   -51,    73 }, // boss_flag_ANY_expert_0002
    {  1, 1495, 1301,   45,   29,   -49,    68 }, // boss_flag_ANY_expert_0003
    {  1, 1175, 1301,   44,   47,   -46,    46 }, // boss_flag_ANY_expert_0004
    {  1, 1597, 1212,   54,   67,   -54,    26 }, // boss_flag_ANY_expert_0005
    {  1, 1009,  926,   59,   96,   -55,    -3 }, // boss_flag_ANY_expert_0006
    {  1,  712,  688,   65,  116,   -58,   -23 }, // boss_flag_ANY_expert_0007
    {  1, 1055,  540,   71,  141,   -60,   -48 }, // boss_flag_ANY_expert_0008
    {  1,  695,  192,   77,  167,   -64,   -74 }, // boss_flag_ANY_expert_0009
    {  0, 1685,  987,   80,  200,   -68,  -107 }, // boss_flag_ANY_expert_0010
    {  0,  266, 1219,   86,  195,   -55,  -102 }, // boss_flag_ANY_expert_0011
    {  0,  539, 1219,   95,  191,   -54,   -98 }, // boss_flag_ANY_expert_0012
    {  0,  927, 1417,  105,  189,   -53,   -96 }, // boss_flag_ANY_expert_0013
    {  1, 1616,    2,  111,  188,   -53,   -96 }, // boss_flag_ANY_expert_0014
    {  1,    2,    2,  116,  188,   -54,   -96 }, // boss_flag_ANY_expert_0015
    {  0,  610, 1798,  119,  188,   -53,   -96 }, // boss_flag_ANY_expert_0016
    {  1,  434, 1368,   45,   24,   -47,    76 }, // boss_flag_S_expert_0001
    {  1,  615, 1368,   47,   23,   -51,    73 }, // boss_flag_S_expert_0002
    {  1, 1642, 1301,   45,   27,   -49,    69 }, // boss_flag_S_expert_0003
    {  1, 1221, 1301,   44,   47,   -46,    46 }, // boss_flag_S_expert_0004
    {  1, 1653, 1212,   54,   67,   -54,    26 }, // boss_flag_S_expert_0005
    {  1, 1461,  926,   57,   95,   -54,    -2 }, // boss_flag_S_expert_0006
    {  1,  779,  688,   65,  116,   -58,   -23 }, // boss_flag_S_expert_0007
    {  1, 1128,  540,   71,  141,   -60,   -48 }, // boss_flag_S_expert_0008
    {  1,  536,  192,   78,  167,   -65,   -74 }, // boss_flag_S_expert_0009
    {  0, 1767,  987,   80,  200,   -68,  -107 }, // boss_flag_S_expert_0010
    {  0,  354, 1219,   85,  195,   -54,  -102 }, // boss_flag_S_expert_0011
    {  0, 1305, 1219,   93,  190,   -53,   -98 }, // boss_flag_S_expert_0012
    {  1,  334,  192,  105,  188,   -53,   -96 }, // boss_flag_S_expert_0013
    {  1, 1729,    2,  111,  188,   -53,   -96 }, // boss_flag_S_expert_0014
    {  1,  237,    2,  115,  188,   -53,   -96 }, // boss_flag_S_expert_0015
    {  0,  731, 1798,  119,  188,   -53,   -96 }, // boss_flag_S_expert_0016
    {  1,  481, 1368,   45,   24,   -47,    76 }, // boss_flag_A_contract_0001
    {  1, 1853, 1301,   47,   26,   -51,    72 }, // boss_flag_A_contract_0002
    {  1, 1902, 1301,   45,   26,   -49,    69 }, // boss_flag_A_contract_0003
    {  1, 1267, 1301,   44,   47,   -46,    46 }, // boss_flag_A_contract_0004
    {  1, 1709, 1212,   54,   67,   -54,    26 }, // boss_flag_A_contract_0005
    {  1, 1070,  926,   59,   96,   -55,    -3 }, // boss_flag_A_contract_0006
    {  1,  846,  688,   65,  116,   -58,   -23 }, // boss_flag_A_contract_0007
    {  1, 1201,  540,   71,  141,   -60,   -48 }, // boss_flag_A_contract_0008
    {  1,  774,  192,   77,  166,   -64,   -73 }, // boss_flag_A_contract_0009
    {  0, 1849,  987,   80,  200,   -68,  -107 }, // boss_flag_A_contract_0010
    {  0,    2, 1219,   86,  196,   -55,  -102 }, // boss_flag_A_contract_0011
    {  0, 1207, 1219,   96,  190,   -55,   -98 }, // boss_flag_A_contract_0012
    {  0, 1100, 1219,  105,  190,   -53,   -96 }, // boss_flag_A_contract_0013
    {  1, 1842,    2,  111,  188,   -53,   -96 }, // boss_flag_A_contract_0014
    {  1,  354,    2,  115,  188,   -53,   -96 }, // boss_flag_A_contract_0015
    {  0,  852, 1798,  119,  188,   -53,   -96 }, // boss_flag_A_contract_0016
    {  1,  831, 1368,   44,   22,   -46,    78 }, // boss_flag_noA_contract_0001
    {  1, 1593, 1301,   47,   27,   -51,    71 }, // boss_flag_noA_contract_0002
    {  1, 1689, 1301,   45,   27,   -49,    68 }, // boss_flag_noA_contract_0003
    {  1, 1128, 1301,   45,   47,   -47,    46 }, // boss_flag_noA_contract_0004
    {  1, 1819, 1212,   52,   67,   -52,    26 }, // boss_flag_noA_contract_0005
    {  1, 1131,  926,   59,   96,   -55,    -3 }, // boss_flag_noA_contract_0006
    {  1,  913,  688,   65,  116,   -58,   -23 }, // boss_flag_noA_contract_0007
    {  1, 1274,  540,   71,  141,   -60,   -48 }, // boss_flag_noA_contract_0008
    {  1,  853,  192,   77,  166,   -64,   -73 }, // boss_flag_noA_contract_0009
    {  0, 1931,  987,   80,  200,   -68,  -107 }, // boss_flag_noA_contract_0010
    {  0,   90, 1219,   86,  196,   -55,  -102 }, // boss_flag_noA_contract_0011
    {  0,  636, 1219,   95,  191,   -54,   -99 }, // boss_flag_noA_contract_0012
    {  0, 1034, 1417,  105,  189,   -53,   -96 }, // boss_flag_noA_contract_0013
    {  1,    2,  192,  111,  188,   -53,   -96 }, // boss_flag_noA_contract_0014
    {  1,  471,    2,  115,  188,   -53,   -96 }, // boss_flag_noA_contract_0015
    {  0,  973, 1798,  119,  188,   -53,   -96 }, // boss_flag_noA_contract_0016
    {  1, 1916,  824,   67,   98,   -33,   -40 }, // level_flag_noA_0011
    {  1,  411,  824,   70,   99,   -33,   -40 }, // level_flag_noA_0012
    {  1, 1629,  824,   71,   98,   -34,   -40 }, // level_flag_noA_0013
    {  1,  483,  824,   70,   99,   -34,   -40 }, // level_flag_noA_0014
    {  1,  555,  824,   70,   99,   -34,   -39 }, // level_flag_noA_0015
    {  1, 1894,  688,   68,  100,   -33,   -40 }, // level_flag_noA_0016
    {  1,  812,  926,   68,   96,   -33,   -38 }, // level_flag_noA_0017
    {  1,    2,  926,   66,   98,   -33,   -40 }, // level_flag_noA_0018
    {  1,  277,  824,   65,  100,   -34,   -40 }, // level_flag_noA_0019
    {  1, 1272,  824,   68,   99,   -34,   -41 }, // level_flag_noA_0020
    {  1,   72,  824,   67,  100,   -33,   -40 }, // level_flag_A_0011
    {  1,  627,  824,   70,   99,   -33,   -40 }, // level_flag_A_0012
    {  1, 1702,  824,   71,   98,   -34,   -38 }, // level_flag_A_0013
    {  1,  699,  824,   70,   99,   -34,   -40 }, // level_flag_A_0014
    {  1,  771,  824,   70,   99,   -34,   -39 }, // level_flag_A_0015
    {  1, 1846,  824,   68,   98,   -33,   -40 }, // level_flag_A_0016
    {  1, 1059,  824,   69,   99,   -34,   -39 }, // level_flag_A_0017
    {  1,  141,  824,   66,  100,   -33,   -40 }, // level_flag_A_0018
    {  1,  344,  824,   65,  100,   -34,   -40 }, // level_flag_A_0019
    {  1, 1342,  824,   68,   99,   -34,   -41 }, // level_flag_A_0020
    {  1, 1412,  824,   67,   99,   -33,   -40 }, // level_flag_P_0011
    {  1, 1824,  688,   68,  101,   -31,   -40 }, // level_flag_P_0012
    {  1,   70,  926,   71,   97,   -34,   -39 }, // level_flag_P_0013
    {  1,  843,  824,   70,   99,   -34,   -40 }, // level_flag_P_0014
    {  1,  143,  926,   70,   97,   -34,   -37 }, // level_flag_P_0015
    {  1, 1964,  688,   68,  100,   -33,   -40 }, // level_flag_P_0016
    {  1,  287,  926,   69,   97,   -34,   -37 }, // level_flag_P_0017
    {  1,  209,  824,   66,  100,   -33,   -40 }, // level_flag_P_0018
    {  1,  882,  926,   64,   96,   -33,   -38 }, // level_flag_P_0019
    {  1,    2,  824,   68,  100,   -34,   -41 }, // level_flag_P_0020
    {  1, 1163, 1368,   30,   15,   -28,    46 }, // level_flag_noA_0001
    {  1, 1025, 1368,   28,   19,   -27,    41 }, // level_flag_noA_0002
    {  1, 1525, 1212,   34,   68,   -31,    -9 }, // level_flag_noA_0003
    {  1,  980,  688,   37,  110,   -33,   -49 }, // level_flag_noA_0004
    {  1,  158,  688,   43,  124,   -33,   -61 }, // level_flag_noA_0005
    {  1,  486,  688,   51,  119,   -32,   -56 }, // level_flag_noA_0006
    {  1, 1344, 1121,   65,   88,   -37,   -28 }, // level_flag_noA_0007
    {  1,   92, 1026,   75,   93,   -35,   -31 }, // level_flag_noA_0008
    {  1,  664,  926,   72,   96,   -34,   -38 }, // level_flag_noA_0009
    {  1,  915,  824,   70,   99,   -34,   -39 }, // level_flag_noA_0010
    {  1, 1495, 1368,   30,   12,   -28,    47 }, // level_flag_A_0001
    {  1,  994, 1368,   29,   19,   -28,    41 }, // level_flag_A_0002
    {  1, 1489, 1212,   34,   70,   -31,    -9 }, // level_flag_A_0003
    {  1, 1019,  688,   37,  110,   -33,   -49 }, // level_flag_A_0004
    {  1,  441,  688,   43,  122,   -33,   -59 }, // level_flag_A_0005
    {  1,  539,  688,   51,  119,   -32,   -56 }, // level_flag_A_0006
    {  1, 1411, 1121,   65,   88,   -37,   -28 }, // level_flag_A_0007
    {  1, 1192,  926,   75,   95,   -35,   -33 }, // level_flag_A_0008
    {  1, 1481,  824,   72,   98,   -34,   -38 }, // level_flag_A_0009
    {  1,  215,  926,   70,   97,   -34,   -39 }, // level_flag_A_0010
    {  1, 1284, 1368,   28,   13,   -26,    46 }, // level_flag_P_0001
    {  1, 1055, 1368,   28,   18,   -27,    41 }, // level_flag_P_0002
    {  1, 1561, 1212,   34,   68,   -31,    -7 }, // level_flag_P_0003
    {  1, 1279,  688,   37,  108,   -33,   -49 }, // level_flag_P_0004
    {  1,  113,  688,   43,  125,   -33,   -61 }, // level_flag_P_0005
    {  1,  592,  688,   51,  118,   -32,   -56 }, // level_flag_P_0006
    {  1, 1478, 1121,   65,   88,   -37,   -28 }, // level_flag_P_0007
    {  1,  169, 1026,   75,   93,   -35,   -31 }, // level_flag_P_0008
    {  1, 1555,  824,   72,   98,   -34,   -38 }, // level_flag_P_0009
    {  1,  987,  824,   70,   99,   -34,   -39 }, // level_flag_P_0010
    {  1,  420,  926,   59,   97,   -28,   -45 }, // w1_npc_apple_traveller_idle_0001
    {  1,  481,  926,   59,   97,   -26,   -45 }, // w1_npc_apple_traveller_idle_0002
    {  1, 1269,  926,   62,   95,   -27,   -44 }, // w1_npc_apple_traveller_idle_0003
    {  1, 1617,  926,   61,   94,   -25,   -43 }, // w1_npc_apple_traveller_idle_0004
    {  1,  383, 1026,   59,   93,   -22,   -42 }, // w1_npc_apple_traveller_blink_0001
    {  1, 1680,  926,   61,   94,   -25,   -43 }, // w1_npc_apple_traveller_blink_0002
    {  1, 1333,  926,   62,   95,   -27,   -44 }, // w1_npc_apple_traveller_blink_0003
    {  1,  542,  926,   59,   97,   -26,   -45 }, // w1_npc_apple_traveller_blink_0004
    {  1,  358,  926,   60,   97,   -29,   -45 }, // w1_npc_apple_traveller_blink_0005
    {  1,  603,  926,   59,   97,   -26,   -45 }, // w1_npc_apple_traveller_blink_0006
    {  1, 1397,  926,   62,   95,   -27,   -44 }, // w1_npc_apple_traveller_blink_0007
    {  1, 1743,  926,   61,   94,   -25,   -43 }, // w1_npc_apple_traveller_blink_0008
    {  1,  928, 1301,   51,   62,   -24,   -30 }, // w1_npc_apple_traveller_hobo_stick_0001
    {  1, 1032, 1301,   48,   62,   -22,   -30 }, // w1_npc_apple_traveller_hobo_stick_0002
    {  1,  981, 1301,   49,   62,   -23,   -30 }, // w1_npc_apple_traveller_hobo_stick_0003
    {  1, 1806,  926,   60,   94,   -23,   -43 }, // w1_npc_apple_traveller_idle_0005
    {  1, 1464,  688,   70,  104,   -32,   -59 }, // w1_npc_axeman_0001
    {  1, 1391,  688,   71,  105,   -33,   -60 }, // w1_npc_axeman_0002
    {  1, 1058,  688,   72,  108,   -34,   -63 }, // w1_npc_axeman_0003
    {  1, 1206,  688,   71,  108,   -32,   -63 }, // w1_npc_axeman_0004
    {  1, 1132,  688,   72,  108,   -33,   -64 }, // w1_npc_axeman_0005
    {  1, 1318,  688,   71,  106,   -32,   -61 }, // w1_npc_axeman_0006
    {  1, 1608,  688,   69,  103,   -32,   -58 }, // w1_npc_axeman_0007
    {  1, 1130,  824,   69,   99,   -31,   -53 }, // w1_npc_axeman_0008
    {  1, 1775,  824,   69,   98,   -31,   -53 }, // w1_npc_axeman_0009
    {  1, 1201,  824,   69,   99,   -31,   -54 }, // w1_npc_axeman_0010
    {  1, 1752,  688,   70,  101,   -31,   -56 }, // w1_npc_axeman_0011
    {  1, 1679,  688,   71,  102,   -32,   -57 }, // w1_npc_axeman_0012
    {  1, 1536,  688,   70,  103,   -32,   -58 }, // w1_npc_axeman_0013
    {  1, 1736, 1301,   31,   27,   -18,   -41 }, // w1_npc_axeman_blinks_0001
    {  1, 1769, 1301,   31,   27,   -16,   -39 }, // w1_npc_axeman_blinks_0002
    {  1,  528, 1368,   36,   24,   -18,   -38 }, // w1_npc_axeman_blinks_0003
    {  1,  961, 1368,   31,   20,   -15,   -35 }, // w1_npc_axeman_blinks_0004
    {  1,  757, 1368,   35,   23,   -18,   -37 }, // w1_npc_axeman_blinks_0005
    {  1,  794, 1368,   35,   23,   -19,   -38 }, // w1_npc_axeman_blinks_0006
    {  1,  296, 1368,   36,   25,   -19,   -40 }, // w1_npc_axeman_blinks_0007
    {  0, 1083,  373,  286,  320,  -163,  -159 }, // world2_icon_baroness_0001
    {  0,  797,  373,  284,  321,  -161,  -160 }, // world2_icon_baroness_0002
    {  0,  506,  373,  289,  323,  -165,  -161 }, // world2_icon_baroness_0003
    {  0, 1735,  709,  270,  243,  -144,  -127 }, // world1_icon_blimp_0001
    {  0, 1465,  709,  268,  244,  -143,  -128 }, // world1_icon_blimp_0002
    {  0, 1192,  709,  271,  244,  -145,  -128 }, // world1_icon_blimp_0003
    {  1,    2,  540,  234,  146,  -113,   -79 }, // boatman_boat_icon_0001a
    {  1,  928,  382,  232,  147,  -113,   -79 }, // boatman_boat_icon_0001b
    {  1,  238,  540,  231,  146,  -113,   -78 }, // boatman_boat_icon_0001c
    {  1,    2, 1301,  223,   65,  -112,     1 }, // boatman_boat_ripples_0001
    {  1,  700, 1301,  226,   63,  -113,     6 }, // boatman_boat_ripples_0002
    {  1,  467, 1301,  231,   64,  -116,    10 }, // boatman_boat_ripples_0003
    {  1,  227, 1301,  238,   64,  -120,    12 }, // boatman_boat_ripples_0004
    {  1, 1255, 1212,  232,   71,  -115,     5 }, // boatman_boat_ripples_0005
    {  1,  923, 1212,  233,   80,  -115,     2 }, // boatman_boat_ripples_0006
    {  1,  317,  382,   99,  151,   -62,   -68 }, // boatman_0012a
    {  1,  217,  382,   98,  152,   -62,   -70 }, // boatman_0012b
    {  1,  519,  382,   98,  150,   -62,   -69 }, // boatman_0012c
    {  1, 1115, 1368,   22,   16,   -17,    -4 }, // boatman_blink_a_0001
    {  1, 1240, 1368,   20,   14,   -15,    -4 }, // boatman_blink_a_0002
    {  1, 1385, 1368,   20,   13,   -15,    -3 }, // boatman_blink_a_0003
    {  1, 1407, 1368,   20,   13,   -15,    -3 }, // boatman_blink_a_0004
    {  1, 1429, 1368,   20,   13,   -15,    -3 }, // boatman_blink_a_0005
    {  1, 1451, 1368,   20,   13,   -15,    -3 }, // boatman_blink_a_0006
    {  1, 1262, 1368,   20,   14,   -15,    -4 }, // boatman_blink_a_0007
    {  1,  122,  382,   93,  153,   -55,   -70 }, // boatman_0013
    {  1,  441,  192,   93,  171,   -56,   -87 }, // boatman_0014
    {  1, 1183,  192,  108,  160,   -58,   -78 }, // boatman_0015
    {  1, 1416,  192,  114,  159,   -58,   -76 }, // boatman_0016
    {  1,    2,  382,  118,  156,   -59,   -74 }, // boatman_0001
    {  1, 1892,  192,  120,  156,   -60,   -74 }, // boatman_0002
    {  1, 1650,  192,  121,  157,   -61,   -74 }, // boatman_0003
    {  1, 1059,  192,  122,  160,   -61,   -74 }, // boatman_0004
    {  1, 1293,  192,  121,  159,   -60,   -73 }, // boatman_0005
    {  1, 1195, 1368,   20,   15,   -15,    -3 }, // boatman_blink_b_0001
    {  1, 1473, 1368,   20,   13,   -15,    -3 }, // boatman_blink_b_0002
    {  1, 1314, 1368,   22,   13,   -17,    -1 }, // boatman_blink_b_0003
    {  1, 1362, 1368,   21,   13,   -17,     0 }, // boatman_blink_b_0004
    {  1, 1338, 1368,   22,   13,   -18,     2 }, // boatman_blink_b_0005
    {  1, 1217, 1368,   21,   14,   -17,     2 }, // boatman_blink_b_0006
    {  1, 1139, 1368,   22,   16,   -17,     3 }, // boatman_blink_b_0007
    {  1, 1532,  192,  116,  158,   -58,   -76 }, // boatman_0006
    {  1, 1773,  192,  117,  157,   -59,   -74 }, // boatman_0007
    {  1,  932,  192,  125,  161,   -55,   -77 }, // boatman_0008
    {  1,    2,  688,  109,  134,   -70,   -47 }, // boatman_0009
    {  1,  824,  382,  102,  148,   -63,   -63 }, // boatman_0010
    {  1,  418,  382,   99,  150,   -62,   -68 }, // boatman_0011
    {  1,   92, 1121,   87,   89,   -45,   -44 }, // w1_npc_coin_blink_0001
    {  1, 1534, 1026,   90,   89,   -47,   -44 }, // w1_npc_coin_blink_0002
    {  1, 1810, 1026,   89,   89,   -47,   -43 }, // w1_npc_coin_blink_0003
    {  1, 1626, 1026,   90,   89,   -47,   -44 }, // w1_npc_coin_blink_0004
    {  1, 1155, 1026,   87,   90,   -45,   -45 }, // w1_npc_coin_boil_a_0001
    {  1, 1718, 1026,   90,   89,   -47,   -44 }, // w1_npc_coin_boil_a_0002
    {  1,  882, 1026,   90,   90,   -47,   -44 }, // w1_npc_coin_boil_a_0003
    {  1, 1065, 1026,   88,   90,   -46,   -44 }, // w1_npc_coin_boil_b_0001
    {  1,  974, 1026,   89,   90,   -45,   -43 }, // w1_npc_coin_boil_b_0002
    {  1,    2, 1121,   88,   89,   -46,   -43 }, // w1_npc_coin_boil_b_0003
    {  1, 1767, 1121,  100,   87,   -53,   -42 }, // w1_npc_coin_trans_a_0001
    {  1, 1545, 1121,  112,   87,   -56,   -42 }, // w1_npc_coin_trans_a_0002
    {  1,  436, 1212,  116,   86,   -57,   -40 }, // w1_npc_coin_trans_a_0003
    {  1,  888, 1121,   98,   88,   -41,   -43 }, // w1_npc_coin_trans_a_0004
    {  1, 1079, 1121,   88,   88,   -36,   -43 }, // w1_npc_coin_trans_a_0005
    {  1,  270, 1121,   85,   89,   -36,   -44 }, // w1_npc_coin_hold_a_0001
    {  1,  702, 1121,   82,   89,   -34,   -44 }, // w1_npc_coin_hold_a_0002
    {  1,  444, 1121,   84,   89,   -35,   -44 }, // w1_npc_coin_hold_a_0003
    {  1,  543, 1026,   84,   91,   -35,   -46 }, // w1_npc_coin_trans_b_0001
    {  1,  530, 1121,   84,   89,   -35,   -43 }, // w1_npc_coin_trans_b_0002
    {  1,  616, 1121,   84,   89,   -35,   -44 }, // w1_npc_coin_hold_b_0001
    {  1, 1244, 1026,   84,   90,   -35,   -44 }, // w1_npc_coin_hold_b_0002
    {  1,  357, 1121,   85,   89,   -36,   -43 }, // w1_npc_coin_hold_b_0003
    {  1, 1259, 1121,   83,   88,   -34,   -43 }, // w1_npc_coin_trans_c_0001
    {  1, 1330, 1026,  105,   89,   -47,   -44 }, // w1_npc_coin_trans_c_0002
    {  1, 1659, 1121,  106,   87,   -50,   -41 }, // w1_npc_coin_trans_c_0003
    {  1,  786, 1121,  100,   88,   -49,   -42 }, // w1_npc_coin_trans_c_0004
    {  1, 1437, 1026,   95,   89,   -45,   -44 }, // w1_npc_coin_trans_d_0001
    {  1, 1158, 1212,   95,   78,   -40,   -33 }, // w1_npc_coin_trans_d_0002
    {  1,  745, 1212,   87,   86,   -34,   -40 }, // w1_npc_coin_trans_d_0003
    {  1,  184, 1212,   87,   87,   -34,   -41 }, // w1_npc_coin_trans_d_0004
    {  1,    2, 1212,   89,   87,   -37,   -40 }, // w1_npc_coin_hold_c_0001
    {  1,   93, 1212,   89,   87,   -37,   -41 }, // w1_npc_coin_hold_c_0002
    {  1,  273, 1212,   87,   87,   -36,   -41 }, // w1_npc_coin_hold_c_0003
    {  1, 1169, 1121,   88,   88,   -36,   -42 }, // w1_npc_coin_trans_e_0001
    {  1, 1869, 1121,   90,   87,   -37,   -41 }, // w1_npc_coin_hold_d_0001
    {  1,  988, 1121,   89,   88,   -37,   -41 }, // w1_npc_coin_hold_d_0002
    {  1,  834, 1212,   87,   86,   -36,   -40 }, // w1_npc_coin_hold_d_0003
    {  1,  181, 1121,   87,   89,   -35,   -43 }, // w1_npc_coin_trans_f_0001
    {  1,  654, 1212,   89,   86,   -42,   -40 }, // w1_npc_coin_trans_g_0001
    {  1, 1901, 1026,   89,   89,   -46,   -43 }, // w1_npc_coin_trans_g_0002
    {  0, 1168,    2,  274,  353,  -137,  -175 }, // world1_icon_tutorial_0001
    {  0,  891,    2,  275,  356,  -138,  -178 }, // world1_icon_tutorial_0002
    {  0, 1444,    2,  274,  353,  -138,  -175 }, // world1_icon_tutorial_0003
    {  0, 1244,  987,  179,  214,   -99,  -101 }, // world1_icon_die_house_0001
    {  0, 1063,  987,  179,  215,   -99,  -102 }, // world1_icon_die_house_0002
    {  0, 1425,  987,  176,  213,   -97,  -100 }, // world1_icon_die_house_0003
    {  1, 1375, 1301,   58,   43,   -28,   -22 }, // world_platforming_icon_0001
    {  1, 1435, 1301,   58,   42,   -29,   -22 }, // world_platforming_icon_0002
    {  1, 1313, 1301,   60,   43,   -29,   -22 }, // world_platforming_icon_0003
    {  0, 1629,  373,  258,  276,  -131,  -133 }, // world1_icon_shop_0001
    {  0,    2,  709,  256,  276,  -131,  -133 }, // world1_icon_shop_0002
    {  0, 1371,  373,  256,  277,  -130,  -134 }, // world1_icon_shop_0003
    {  1,  678,  540,   99,  146,   -60,   -73 }, // w1_npc_fish_girl_0001
    {  1,  879,  540,  101,  144,   -62,   -71 }, // w1_npc_fish_girl_0002
    {  1,  619,  382,   98,  150,   -59,   -77 }, // w1_npc_fish_girl_0003
    {  1, 1778,  382,   97,  147,   -59,   -74 }, // w1_npc_fish_girl_0004
    {  1, 1162,  382,  101,  147,   -62,   -74 }, // w1_npc_fish_girl_0005
    {  1, 1265,  382,  101,  147,   -60,   -73 }, // w1_npc_fish_girl_0006
    {  1,  779,  540,   98,  145,   -58,   -71 }, // w1_npc_fish_girl_0007
    {  1,  719,  382,  103,  148,   -59,   -74 }, // w1_npc_fish_girl_0008
    {  1, 1368,  382,  101,  147,   -61,   -72 }, // w1_npc_fish_girl_0009
    {  1, 1574,  382,  100,  147,   -61,   -74 }, // w1_npc_fish_girl_blink_0001
    {  1, 1676,  382,  100,  147,   -60,   -73 }, // w1_npc_fish_girl_blink_0002
    {  1, 1471,  382,  101,  147,   -60,   -73 }, // w1_npc_fish_girl_blink_0003
    {  1,  471,  540,  102,  146,   -59,   -72 }, // w1_npc_fish_girl_blink_0004
    {  1,  575,  540,  101,  146,   -59,   -73 }, // w1_npc_fish_girl_blink_0005
    {  1, 1347,  540,  230,  135,  -117,   -49 }, // world1_icon_flower_0001
    {  1, 1810,  540,  226,  135,  -115,   -50 }, // world1_icon_flower_0002
    {  1, 1579,  540,  229,  135,  -118,   -52 }, // world1_icon_flower_0003
    {  0,  709,  987,  352,  228,  -179,  -126 }, // world1_icon_frogs_0001
    {  0,  357,  987,  350,  230,  -177,  -127 }, // world1_icon_frogs_0002
    {  0,    2,  987,  353,  230,  -178,  -128 }, // world1_icon_frogs_0003
    {  0,  881,  709,  309,  259,  -160,  -157 }, // world1_icon_veggie_0001
    {  0,  260,  709,  309,  260,  -160,  -157 }, // world1_icon_veggie_0002
    {  0,  571,  709,  308,  260,  -160,  -157 }, // world1_icon_veggie_0003
    {  0,  595,    2,  294,  366,  -144,  -201 }, // world1_icon_mausoleum_0001
    {  0,  297,    2,  296,  367,  -145,  -201 }, // world1_icon_mausoleum_0002
    {  0,    2,    2,  293,  369,  -143,  -202 }, // world1_icon_mausoleum_0003
    {  0,  255,  373,  249,  333,  -124,  -243 }, // world1_icon_slime_0001
    {  0,    2,  373,  251,  334,  -125,  -245 }, // world1_icon_slime_0002
    {  0, 1720,    2,  251,  335,  -126,  -246 }, // world1_icon_slime_0003
    {  1,  629, 1026,   84,   91,   -41,   -44 }, // w1_npc_canteen_0001
    {  1,  554, 1212,   98,   86,   -39,   -39 }, // w1_npc_canteen_0002
    {  1,  444, 1026,   97,   92,   -42,   -45 }, // w1_npc_canteen_0003
    {  1, 1868,  926,   97,   93,   -43,   -47 }, // w1_npc_canteen_0004
    {  1, 1520,  926,   95,   94,   -44,   -48 }, // w1_npc_canteen_0005
    {  1,    2, 1026,   88,   93,   -40,   -47 }, // w1_npc_canteen_0006
    {  1,  715, 1026,   83,   91,   -41,   -44 }, // w1_npc_canteen_0007
    {  1,  362, 1212,   72,   87,   -46,   -39 }, // w1_npc_canteen_0008
    {  1,  316, 1026,   65,   93,   -48,   -47 }, // w1_npc_canteen_0009
    {  1,  246, 1026,   68,   93,   -52,   -47 }, // w1_npc_canteen_0010
    {  1,  738,  926,   72,   96,   -48,   -50 }, // w1_npc_canteen_0011
    {  1,  800, 1026,   80,   91,   -45,   -45 }, // w1_npc_canteen_0012
    {  1,  203,  688,   78,  123,   -42,   -61 }, // world1_icon_shmup_tutorial_0001
    {  1,  283,  688,   77,  122,   -41,   -60 }, // world1_icon_shmup_tutorial_0002
    {  1,  362,  688,   77,  122,   -41,   -60 }, // world1_icon_shmup_tutorial_0003
};

static const uint16_t W1_ENT_SEQ[87] = {
    252, 253, 254, 375, 376, 377, 337, 338, 339, 343, 344, 345, 363, 364, 365, 343,
    344, 345, 213, 214, 215, 216, 228, 216, 215, 214, 225, 226, 227, 229, 230, 231,
    232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 346, 347, 348, 340, 341, 342,
    300, 301, 302, 369, 370, 371, 372, 373, 374, 349, 350, 351, 352, 353, 354, 355,
    356, 357, 366, 367, 368, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388,
    389, 390, 391, 392, 249, 250, 251,
};

static const SpriteAnimDef W1_ENT_ANIMS[19] = {
    {   0,  3, 12.0f, true }, // anim_map_blimp_idle
    {   3,  3, 12.0f, true }, // anim_map_slime_idle
    {   6,  3, 12.0f, true }, // anim_map_cup_house_idle
    {   9,  3, 12.0f, true }, // anim_map_entity_platforming
    {  12,  3, 12.0f, true }, // anim_map_flower_idle
    {  15,  3, 12.0f, true }, // anim_map_entity_platforming
    {  18,  8, 12.0f, true }, // anim_map_appletraveller_idle
    {  26,  3, 12.0f, true }, // anim_map_appletraveller_hobostick
    {  29, 13, 12.0f, true }, // anim_map_axeman
    {  42,  3, 12.0f, true }, // anim_map_entity_shop_idle
    {  45,  3, 12.0f, true }, // anim_map_die_gate
    {  48,  3, 12.0f, true }, // anim_map_coinmoneyman_boil_a
    {  51,  3, 12.0f, true }, // anim_map_garden_idle
    {  54,  3, 12.0f, true }, // anim_map_mausoleum_idle
    {  57,  9, 12.0f, true }, // anim_map_fishgirl
    {  66,  3, 12.0f, true }, // anim_map_frog
    {  69, 12, 12.0f, true }, // anim_map_w1_canteen
    {  81,  3, 12.0f, true }, // anim_map_w1_plane_tutorial
    {  84,  3, 12.0f, true }, // anim_map_baroness_idle
};

struct W1EntityInstance { int anim_id; float wx, wy, sort_y, scale; bool ground_decal; };
const int W1_ENTITY_COUNT = 19;
static const W1EntityInstance W1_ENTITIES[19] = {
    {  0,   11.84f,    7.84f,    7.84f, 1.00f, 0 }, // anim_map_blimp_idle
    {  1,    0.57f,    3.60f,    3.60f, 1.00f, 0 }, // anim_map_slime_idle
    {  2,  -13.95f,    3.17f,    3.17f, 1.00f, 0 }, // anim_map_cup_house_idle
    {  3,    6.77f,    2.88f,    2.88f, 1.00f, 1 }, // anim_map_entity_platforming
    {  4,   15.01f,    2.06f,    2.06f, 1.00f, 0 }, // anim_map_flower_idle
    {  5,   -0.85f,    1.35f,    1.35f, 1.00f, 1 }, // anim_map_entity_platforming
    {  6,   -3.83f,    0.53f,   -0.02f, 1.00f, 0 }, // anim_map_appletraveller_idle
    {  7,   -3.28f,    0.41f,    0.09f, 1.00f, 0 }, // anim_map_appletraveller_hobostick
    {  8,   10.60f,    0.77f,    0.77f, 1.00f, 0 }, // anim_map_axeman
    {  9,    1.21f,   -0.75f,   -0.75f, 1.00f, 0 }, // anim_map_entity_shop_idle
    { 10,   17.35f,   -2.21f,   -2.21f, 1.00f, 0 }, // anim_map_die_gate
    { 11,    1.67f,   -4.47f,   -4.47f, 1.00f, 0 }, // anim_map_coinmoneyman_boil_a
    { 12,   -3.48f,   -4.95f,   -4.95f, 1.00f, 0 }, // anim_map_garden_idle
    { 13,   11.17f,   -5.72f,   -5.72f, 1.00f, 0 }, // anim_map_mausoleum_idle
    { 14,    6.99f,   -7.89f,   -7.89f, 1.00f, 0 }, // anim_map_fishgirl
    { 15,    0.38f,   -8.94f,   -8.94f, 1.00f, 0 }, // anim_map_frog
    { 16,    4.66f,    8.02f,    7.58f, 1.00f, 0 }, // anim_map_w1_canteen
    { 17,    6.77f,    8.35f,    7.65f, 1.15f, 0 }, // anim_map_w1_plane_tutorial
    { 18,   19.09f,    4.81f,    4.81f, 1.00f, 0 }, // anim_map_baroness_idle
};

struct W1WatFrame { int16_t page, x, y, w, h, ox, oy; float inv_scale; };
static const W1WatFrame W1_WAT_FRAMES[57] = {
    { 15,  217, 1141,   68,   97,   -31,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0006
    { 15,  287, 1141,   66,   97,   -32,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0007
    { 15,  617, 1141,   71,   96,   -37,   -44, 1.0000f }, // w1_npc_apple_traveller_wave_0008
    { 15,    2, 1141,   68,   99,   -37,   -47, 1.0000f }, // w1_npc_apple_traveller_wave_0009
    { 15,   72, 1141,   71,   97,   -36,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0010
    { 15,  145, 1141,   70,   97,   -35,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0011
    { 15,  690, 1141,   70,   96,   -34,   -44, 1.0000f }, // w1_npc_apple_traveller_wave_0012
    { 15,  902, 1141,   66,   95,   -29,   -43, 1.0000f }, // w1_npc_apple_traveller_wave_0013
    { 15,  762, 1141,   68,   96,   -33,   -44, 1.0000f }, // w1_npc_apple_traveller_wave_0003
    { 15,  355, 1141,   61,   97,   -27,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0002
    { 15,  480, 1141,   59,   97,   -26,   -45, 1.0000f }, // w1_npc_apple_traveller_idle_0002
    { 15,  418, 1141,   60,   97,   -28,   -45, 1.0000f }, // w1_npc_apple_traveller_wave_0001
    { 15,  541, 1141,   74,   96,   -37,   -44, 1.0000f }, // w1_npc_apple_traveller_wave_0004
    { 15,  832, 1141,   68,   96,   -31,   -44, 1.0000f }, // w1_npc_apple_traveller_wave_0005
    { 15,  277, 1242,  303,   59,  -157,    53, 1.0000f }, // world1_icon_frogs_ripple_0001
    { 15,    2, 1242,  273,   60,  -163,    56, 1.0000f }, // world1_icon_frogs_ripple_0002
    { 15,  582, 1242,  275,   59,  -164,    62, 1.0000f }, // world1_icon_frogs_ripple_0003
    { 15,  859, 1242,  278,   56,  -169,    70, 1.0000f }, // world1_icon_frogs_ripple_0004
    { 15, 1499, 1141,  277,   68,  -168,    61, 1.0000f }, // world1_icon_frogs_ripple_0005
    { 15, 1235, 1141,  262,   70,  -156,    61, 1.0000f }, // world1_icon_frogs_ripple_0006
    { 15,  970, 1141,  263,   72,  -157,    61, 1.0000f }, // world1_icon_frogs_ripple_0007
    { 11,    2,    2, 1642,  920,  -808,  -486, 1.0000f }, // world1_water_ripples_section1_0001
    { 10,    2,  930, 1638,  923,  -809,  -487, 1.0000f }, // world1_water_ripples_section1_0002
    { 10,    2,    2, 1633,  926,  -810,  -488, 1.0000f }, // world1_water_ripples_section1_0003
    {  9,    2,  938, 1631,  930,  -812,  -489, 1.0000f }, // world1_water_ripples_section1_0004
    {  9,    2,    2, 1626,  934,  -810,  -491, 1.0000f }, // world1_water_ripples_section1_0005
    { 11,    2,  924, 1641,  920,  -812,  -475, 1.0000f }, // world1_water_ripples_section1_0006
    {  2,    2,    2, 1639, 1154,  -817,  -581, 1.0000f }, // world1_water_ripples_section2_0001
    {  1,    2,    2, 1635, 1156,  -812,  -581, 1.0000f }, // world1_water_ripples_section2_0002
    {  0,    2,    2, 1633, 1161,  -808,  -585, 1.0000f }, // world1_water_ripples_section2_0003
    {  3,    2,    2, 1631, 1154,  -805,  -584, 1.0000f }, // world1_water_ripples_section2_0004
    {  4,    2,    2, 1630, 1154,  -803,  -582, 1.0000f }, // world1_water_ripples_section2_0005
    {  5,    2,    2, 1648, 1147,  -819,  -584, 1.0000f }, // world1_water_ripples_section2_0006
    { 14,    2,    2, 1008,  553,  -452,  -279, 1.0000f }, // world1_water_ripples_section3a_0001
    { 13, 1018, 1466, 1011,  553,  -455,  -278, 1.0000f }, // world1_water_ripples_section3a_0002
    { 13, 1019,  909, 1012,  554,  -456,  -278, 1.0000f }, // world1_water_ripples_section3a_0003
    { 13,    2, 1466, 1014,  553,  -458,  -276, 1.0000f }, // world1_water_ripples_section3a_0004
    { 13,    2,  909, 1015,  555,  -459,  -276, 1.0000f }, // world1_water_ripples_section3a_0005
    { 14, 1012,    2, 1016,  551,  -460,  -276, 1.0000f }, // world1_water_ripples_section3a_0006
    { 15, 1012,    2, 1007,  384,  -541,  -293, 1.0000f }, // world1_water_ripples_section3b_0001
    { 15,    2,    2, 1008,  384,  -541,  -292, 1.0000f }, // world1_water_ripples_section3b_0002
    { 14,  987, 1105, 1008,  447,  -541,  -289, 1.0000f }, // world1_water_ripples_section3b_0003
    { 15,    2,  388, 1009,  381,  -541,  -285, 1.0000f }, // world1_water_ripples_section3b_0004
    { 14,    2, 1650, 1009,  388,  -541,  -291, 1.0000f }, // world1_water_ripples_section3b_0005
    { 14, 1013, 1650, 1005,  388,  -541,  -292, 1.0000f }, // world1_water_ripples_section3b_0006
    { 12,    2,  912, 1639,  907,  -797,  -481, 1.0000f }, // world1_landbase_waterline_section1_0001
    { 12,    2,    2, 1639,  908,  -797,  -483, 1.0000f }, // world1_landbase_waterline_section1_0002
    { 13,    2,    2, 1636,  905,  -795,  -480, 1.0000f }, // world1_landbase_waterline_section1_0003
    {  7,    2,    2, 1641, 1140,  -826,  -580, 1.0000f }, // world1_landbase_waterline_section2_0001
    {  6,    2,    2, 1641, 1141,  -826,  -581, 1.0000f }, // world1_landbase_waterline_section2_0002
    {  8,    2,    2, 1640, 1140,  -825,  -579, 1.0000f }, // world1_landbase_waterline_section2_0003
    { 14,  990,  557,  984,  545,  -436,  -280, 1.0000f }, // world1_landbase_waterline_section3a_0001
    { 14,    2,  557,  986,  546,  -438,  -280, 1.0000f }, // world1_landbase_waterline_section3a_0002
    { 14,    2, 1105,  983,  543,  -435,  -278, 1.0000f }, // world1_landbase_waterline_section3a_0003
    { 15,    2,  771, 1012,  368,  -548,  -291, 1.0000f }, // world1_landbase_waterline_section3b_0001
    { 15, 1016,  771, 1012,  368,  -548,  -291, 1.0000f }, // world1_landbase_waterline_section3b_0002
    { 15, 1013,  388, 1012,  369,  -548,  -293, 1.0000f }, // world1_landbase_waterline_section3b_0003
};

static const uint16_t W1_WAT_SEQ[43] = {
    45, 46, 47, 21, 22, 23, 24, 25, 26, 48, 49, 50, 27, 28, 29, 30,
    31, 32, 51, 52, 53, 33, 34, 35, 36, 37, 38, 54, 55, 56, 39, 40,
    41, 42, 43, 44, 14, 15, 16, 17, 18, 19, 20,
};

static const SpriteAnimDef W1_WAT_ANIMS[9] = {
    {   0,  3, 12.0f, true }, // anim_map_world_1_waterline_section1
    {   3,  6, 12.0f, true }, // anim_map_world_1_ripple_section1
    {   9,  3, 12.0f, true }, // anim_map_world_1_waterline_section2
    {  12,  6, 12.0f, true }, // anim_map_world_1_ripple_section2
    {  18,  3, 12.0f, true }, // anim_map_world_1_waterline_section3a
    {  21,  6, 12.0f, true }, // anim_map_world_1_ripple_section3a
    {  27,  3, 12.0f, true }, // anim_map_world_1_waterline_section3b
    {  30,  6, 12.0f, true }, // anim_map_world_1_ripple_section3b
    {  36,  7, 12.0f, true }, // anim_map_frog_ripple
};

struct W1WaterInstance { int anim_id; float wx, wy; };
const int W1_WATER_COUNT = 9;
static const W1WaterInstance W1_WATERS[9] = {
    {  0,  -12.73f,   -1.01f }, // anim_map_world_1_waterline_section1
    {  1,  -12.76f,   -1.02f }, // anim_map_world_1_ripple_section1
    {  2,   10.13f,   -0.63f }, // anim_map_world_1_waterline_section2
    {  3,   10.11f,   -0.62f }, // anim_map_world_1_ripple_section2
    {  4,   -1.03f,   -8.84f }, // anim_map_world_1_waterline_section3a
    {  5,   -0.94f,   -8.82f }, // anim_map_world_1_ripple_section3a
    {  6,    9.92f,   -8.84f }, // anim_map_world_1_waterline_section3b
    {  7,   10.01f,   -8.82f }, // anim_map_world_1_ripple_section3b
    {  8,    0.38f,   -8.92f }, // anim_map_frog_ripple
};
