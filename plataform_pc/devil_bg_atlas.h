#pragma once
#include <cstdint>
// Auto-generado por pack_devil_all.py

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
    DEVIL_BG_P3_FAR_BACK = 6,
    DEVIL_BG_P3_FANCY_GHOST = 7,
    DEVIL_BG_P3_SMALL_WHISPS = 8,
    DEVIL_BG_P3_BIG_WHISPS_2 = 9,
    DEVIL_BG_P3_SKELETONS = 10,
    DEVIL_BG_P3_GHOSTS = 11,
    DEVIL_BG_P3_BIG_WHISPS_1 = 12,
    DEVIL_BG_P3_SMOKE_LOOP = 13,
    DEVIL_BG_P3_MIST_1 = 14,
    DEVIL_BG_P3_MIST_2 = 15,
    DEVIL_BG_LAVA_1_01 = 16,
    DEVIL_BG_LAVA_1_03 = 17,
    DEVIL_BG_LAVA_1_05 = 18,
    DEVIL_BG_LAVA_1_07 = 19,
    DEVIL_BG_LAVA_1_09 = 20,
    DEVIL_BG_LAVA_1_11 = 21,
    DEVIL_BG_LAVA_1_13 = 22,
    DEVIL_BG_LAVA_1_15 = 23,
    DEVIL_BG_LAVA_2_01 = 24,
    DEVIL_BG_LAVA_2_03 = 25,
    DEVIL_BG_LAVA_2_05 = 26,
    DEVIL_BG_LAVA_2_07 = 27,
    DEVIL_BG_LAVA_2_09 = 28,
    DEVIL_BG_LAVA_2_11 = 29,
    DEVIL_BG_LAVA_2_13 = 30,
    DEVIL_BG_LAVA_2_15 = 31,
    DEVIL_BG_FIREWALL_A_01 = 32,
    DEVIL_BG_FIREWALL_A_03 = 33,
    DEVIL_BG_FIREWALL_A_05 = 34,
    DEVIL_BG_FIREWALL_A_07 = 35,
    DEVIL_BG_FIREWALL_A_09 = 36,
    DEVIL_BG_FIREWALL_A_11 = 37,
    DEVIL_BG_FIREWALL_A_13 = 38,
    DEVIL_BG_FIREWALL_A_15 = 39,
    DEVIL_BG_SPR_COUNT = 40
};

static const DevilBgSprite DEVIL_BG_SPRITES[DEVIL_BG_SPR_COUNT] = {
    { 1,    2,    2, 1082,  574, 1442.00f,  766.00f,  -721.00f,  -382.50f }, // devil_bg_volcanos
    { 0,    2,  736, 1154,  681, 1442.00f,  851.01f,  -721.00f,  -425.50f }, // devil_bg_ph_1_pillars
    { 0,    2, 1419, 1154,  313, 1443.00f,  391.43f,  -722.00f,  -186.42f }, // devil_bg_ph_1_pillars_top
    { 2, 1456,    2,  441,  577,  490.00f,  641.07f,  -245.50f,  -316.05f }, // devil_bg_ph_1_chair_big
    { 0,    2,    2, 1293,  732, 1520.00f,  861.48f,  -760.00f,  -430.23f }, // devil_bg_ph_1_foreground
    { 0, 1751, 1926,  136,   45,  182.03f,   60.09f,   -91.02f,     0.95f }, // devil_bg_ph_1_pillars_hole_2
    { 1,  674, 1522,  802,  421, 1822.51f,  957.51f,  -911.25f,  -478.75f }, // devil_ph2+3_bg_devil_ph2+3_bg_far_back
    { 0, 1297,    2,  745,  694, 1693.76f, 1577.51f,  -841.88f,  -788.75f }, // _-REPLACE--devil_ph2+3_bg_fancy_ghost_merged_loop
    { 2,    2,    2,  771,  628, 1752.50f, 1426.26f,  -873.75f,  -713.13f }, // devil_ph2+3_bg_small_whisps_merged_loop
    { 1, 1086,    2,  862,  924, 1960.00f, 2099.93f,  -980.00f, -1049.97f }, // devil_ph2+3_bg_big_whisps_loop_2
    { 1,  866,  928,  845,  592, 1761.26f, 1232.51f,  -890.00f,  -616.25f }, // _-REPLACE--devil_ph2+3_bg_skeletons_merged_loop
    { 1,    2,  946,  670,  839, 1396.26f, 1747.51f,  -706.88f,  -873.75f }, // _-REPLACE--devil_ph2+3_bg_ghosts_merged_loop
    { 0, 1158,  736,  862,  945, 1960.00f, 2148.68f,  -980.00f, -1073.68f }, // devil_ph2+3_bg_big_whisps_merged_loop_1
    { 2,  775,    2,  679,  394, 1697.50f,  986.25f,  -849.38f,  -492.50f }, // devil_ph2+3_bg_smoke_loop----screen_mode
    { 1,    2,  578,  862,  366, 1960.00f,  830.93f,  -980.00f,  -407.34f }, // devil_ph2+3_bg_mist_loop_1
    { 0, 1158, 1683,  862,  241, 1960.00f,  547.74f,  -980.00f,  -273.87f }, // devil_ph2+3_bg_mist_loop_2
    { 0, 1325, 1926,  214,  107,  252.09f,  126.15f,  -133.55f,   -59.57f }, // devil_bg_lava_one_0001
    { 0,  669, 1926,  218,  109,  257.07f,  128.13f,  -137.52f,   -60.54f }, // devil_bg_lava_one_0003
    { 0,    2, 1926,  222,  114,  261.04f,  134.04f,  -140.51f,   -62.52f }, // devil_bg_lava_one_0005
    { 0,  449, 1926,  218,  111,  257.09f,  131.13f,  -138.53f,   -63.52f }, // devil_bg_lava_one_0007
    { 0,  889, 1926,  217,  111,  255.09f,  131.13f,  -139.53f,   -63.52f }, // devil_bg_lava_one_0009
    { 0,  226, 1926,  221,  114,  260.06f,  134.09f,  -140.54f,   -61.56f }, // devil_bg_lava_one_0011
    { 0, 1541, 1926,  208,  110,  245.11f,  129.09f,  -130.55f,   -62.52f }, // devil_bg_lava_one_0013
    { 0, 1108, 1926,  215,  111,  253.03f,  131.04f,  -134.51f,   -62.52f }, // devil_bg_lava_one_0015
    { 0, 1879, 1973,  123,   71,  145.12f,   83.16f,   -68.56f,   -32.53f }, // devil_bg_lava_two_0001
    { 0, 1751, 1973,  126,   68,  148.10f,   80.29f,   -68.58f,   -29.63f }, // devil_bg_lava_two_0003
    { 0,  239, 1734,  109,   67,  128.05f,   79.07f,   -55.52f,   -35.54f }, // devil_bg_lava_two_0005
    { 0,  239, 1803,  108,   66,  127.12f,   78.17f,   -57.54f,   -33.60f }, // devil_bg_lava_two_0007
    { 0,  124, 1734,  113,   67,  133.19f,   79.27f,   -61.58f,   -33.60f }, // devil_bg_lava_two_0009
    { 0,  122, 1806,  115,   71,  135.14f,   83.13f,   -62.56f,   -32.60f }, // devil_bg_lava_two_0011
    { 0,    2, 1734,  120,   70,  141.10f,   82.17f,   -64.58f,   -33.53f }, // devil_bg_lava_two_0013
    { 0,    2, 1806,  118,   68,  139.18f,   80.23f,   -65.58f,   -31.60f }, // devil_bg_lava_two_0015
    { 2, 1060,  398,  281,  481,  468.03f,  802.01f,  -257.51f,  -405.50f }, // devil_bg_fire_wall_a_0001
    { 1, 1745, 1414,  300,  483,  500.03f,  805.01f,  -257.51f,  -408.50f }, // devil_bg_fire_wall_a_0003
    { 2, 1626,  581,  265,  481,  441.02f,  802.01f,  -258.50f,  -405.50f }, // devil_bg_fire_wall_a_0005
    { 1, 1745,  928,  273,  484,  455.03f,  806.02f,  -257.51f,  -404.50f }, // devil_bg_fire_wall_a_0007
    { 2,  775,  398,  283,  482,  471.03f,  804.01f,  -257.51f,  -407.50f }, // devil_bg_fire_wall_a_0009
    { 2, 1060,  881,  268,  481,  447.03f,  802.01f,  -257.51f,  -405.50f }, // devil_bg_fire_wall_a_0011
    { 1, 1478, 1522,  265,  487,  442.03f,  812.01f,  -257.51f,  -406.50f }, // devil_bg_fire_wall_a_0013
    { 2, 1343,  581,  281,  481,  468.03f,  802.00f,  -257.51f,  -404.50f }, // devil_bg_fire_wall_a_0015
};
