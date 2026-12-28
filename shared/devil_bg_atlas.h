#pragma once
#include "atlas_types.h"
#include <cstdint>
// Auto-generado por pack_devil_all.py; sin capas del infierno (tools/repack_devil_bg.py, ver devil_bg2_atlas.h)

const int DEVIL_BG_ATLAS_PAGES = 3;

struct DevilBgSprite {
    uint8_t page;
    int16_t sx, sy, sw, sh;
    float dw, dh;
    float ox, oy;
};

enum DevilBgSpriteId {
    DEVIL_BG_VOLCANOS = 0,
    DEVIL_BG_PILLARS = 1,
    DEVIL_BG_PILLARS_TOP = 2,
    DEVIL_BG_CHAIR = 3,
    DEVIL_BG_FOREGROUND = 4,
    DEVIL_BG_HOLE_MASK = 5,
    DEVIL_BG_LAVA_1_01 = 6,
    DEVIL_BG_LAVA_1_03 = 7,
    DEVIL_BG_LAVA_1_05 = 8,
    DEVIL_BG_LAVA_1_07 = 9,
    DEVIL_BG_LAVA_1_09 = 10,
    DEVIL_BG_LAVA_1_11 = 11,
    DEVIL_BG_LAVA_1_13 = 12,
    DEVIL_BG_LAVA_1_15 = 13,
    DEVIL_BG_LAVA_2_01 = 14,
    DEVIL_BG_LAVA_2_03 = 15,
    DEVIL_BG_LAVA_2_05 = 16,
    DEVIL_BG_LAVA_2_07 = 17,
    DEVIL_BG_LAVA_2_09 = 18,
    DEVIL_BG_LAVA_2_11 = 19,
    DEVIL_BG_LAVA_2_13 = 20,
    DEVIL_BG_LAVA_2_15 = 21,
    DEVIL_BG_FIREWALL_A_01 = 22,
    DEVIL_BG_FIREWALL_A_03 = 23,
    DEVIL_BG_FIREWALL_A_05 = 24,
    DEVIL_BG_FIREWALL_A_07 = 25,
    DEVIL_BG_FIREWALL_A_09 = 26,
    DEVIL_BG_FIREWALL_A_11 = 27,
    DEVIL_BG_FIREWALL_A_13 = 28,
    DEVIL_BG_FIREWALL_A_15 = 29,
    DEVIL_BG_SPR_COUNT = 30
};

CH_RODATA DevilBgSprite DEVIL_BG_SPRITES[DEVIL_BG_SPR_COUNT] = {
    { 1,    2,  317, 1082,  574,  1442.00f,   766.00f,   -721.00f,   -382.50f }, // devil_bg_volcanos
    { 0,    2,  736, 1154,  681,  1442.00f,   851.01f,   -721.00f,   -425.50f }, // devil_bg_ph_1_pillars
    { 1,    2,    2, 1154,  313,  1443.00f,   391.43f,   -722.00f,   -186.42f }, // devil_bg_ph_1_pillars_top
    { 1, 1086,  317,  441,  577,   490.00f,   641.07f,   -245.50f,   -316.05f }, // devil_bg_ph_1_chair_big
    { 0,    2,    2, 1293,  732,  1520.00f,   861.48f,   -760.00f,   -430.23f }, // devil_bg_ph_1_foreground
    { 0, 1158, 1225,  136,   45,   182.03f,    60.09f,    -91.02f,      0.95f }, // devil_bg_ph_1_pillars_hole_2
    { 0, 1297,    2,  214,  107,   252.09f,   126.15f,   -133.55f,    -59.57f }, // devil_bg_lava_one_0001
    { 0,  669, 1419,  218,  109,   257.07f,   128.13f,   -137.52f,    -60.54f }, // devil_bg_lava_one_0003
    { 0,    2, 1419,  222,  114,   261.04f,   134.04f,   -140.51f,    -62.52f }, // devil_bg_lava_one_0005
    { 0,  449, 1419,  218,  111,   257.09f,   131.13f,   -138.53f,    -63.52f }, // devil_bg_lava_one_0007
    { 0,  889, 1419,  217,  111,   255.09f,   131.13f,   -139.53f,    -63.52f }, // devil_bg_lava_one_0009
    { 0,  226, 1419,  221,  114,   260.06f,   134.09f,   -140.54f,    -61.56f }, // devil_bg_lava_one_0011
    { 0, 1325, 1225,  208,  110,   245.11f,   129.09f,   -130.55f,    -62.52f }, // devil_bg_lava_one_0013
    { 0, 1108, 1419,  215,  111,   253.03f,   131.04f,   -134.51f,    -62.52f }, // devil_bg_lava_one_0015
    { 0, 1286, 1337,  123,   71,   145.12f,    83.16f,    -68.56f,    -32.53f }, // devil_bg_lava_two_0001
    { 0, 1158, 1337,  126,   68,   148.10f,    80.29f,    -68.58f,    -29.63f }, // devil_bg_lava_two_0003
    { 0, 1425,  180,  109,   67,   128.05f,    79.07f,    -55.52f,    -35.54f }, // devil_bg_lava_two_0005
    { 0, 1425,  249,  108,   66,   127.12f,    78.17f,    -57.54f,    -33.60f }, // devil_bg_lava_two_0007
    { 0, 1414,  111,  113,   67,   133.19f,    79.27f,    -61.58f,    -33.60f }, // devil_bg_lava_two_0009
    { 0, 1297,  111,  115,   71,   135.14f,    83.13f,    -62.56f,    -32.60f }, // devil_bg_lava_two_0011
    { 0, 1411, 1337,  120,   70,   141.10f,    82.17f,    -64.58f,    -33.53f }, // devil_bg_lava_two_0013
    { 0, 1411, 1409,  118,   68,   139.18f,    80.23f,    -65.58f,    -31.60f }, // devil_bg_lava_two_0015
    { 1,  864,  896,  281,  481,   468.03f,   802.01f,   -257.51f,   -405.50f }, // devil_bg_fire_wall_a_0001
    { 1,  277,  896,  300,  483,   500.03f,   805.01f,   -257.51f,   -408.50f }, // devil_bg_fire_wall_a_0003
    { 2,    2,  485,  265,  481,   441.02f,   802.01f,   -258.50f,   -405.50f }, // devil_bg_fire_wall_a_0005
    { 1,    2,  896,  273,  484,   455.03f,   806.02f,   -257.51f,   -404.50f }, // devil_bg_fire_wall_a_0007
    { 1,  579,  896,  283,  482,   471.03f,   804.01f,   -257.51f,   -407.50f }, // devil_bg_fire_wall_a_0009
    { 2,    2,    2,  268,  481,   447.03f,   802.01f,   -257.51f,   -405.50f }, // devil_bg_fire_wall_a_0011
    { 0, 1158,  736,  265,  487,   442.03f,   812.01f,   -257.51f,   -406.50f }, // devil_bg_fire_wall_a_0013
    { 1, 1147,  896,  281,  481,   468.03f,   802.00f,   -257.51f,   -404.50f }, // devil_bg_fire_wall_a_0015
};
