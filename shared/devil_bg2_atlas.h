#pragma once
#include "atlas_types.h"
#include "devil_bg_atlas.h"
// Auto-generado por tools/extract_devil_bg2.py (sprites originales de Cuphead_Data, resolucion completa)
// Grupo 0: fondo del infierno (fases 2-4). Grupo 1: cueva de la transicion de fase 1 a 2.

const int DEVIL_BG2_ATLAS_PAGES = 6;
CH_RODATA int DEVIL_BG2_GROUP_FIRST[2] = {0, 4};
CH_RODATA int DEVIL_BG2_GROUP_COUNT[2] = {4, 2};

enum DevilBg2SpriteId {
    DEVIL_BG2_P2_FAR_BACK = 0,
    DEVIL_BG2_P2_FANCY_GHOST = 1,
    DEVIL_BG2_P2_SMALL_WHISPS = 2,
    DEVIL_BG2_P2_BIG_WHISPS_2 = 3,
    DEVIL_BG2_P2_SKELETONS = 4,
    DEVIL_BG2_P2_GHOSTS = 5,
    DEVIL_BG2_P2_BIG_WHISPS_1 = 6,
    DEVIL_BG2_P2_SMOKE = 7,
    DEVIL_BG2_P2_MIST_1 = 8,
    DEVIL_BG2_P2_MIST_2 = 9,
    DEVIL_BG2_TR_CAVES = 10,
    DEVIL_BG2_TR_MONEY_1 = 11,
    DEVIL_BG2_TR_MONEY_2 = 12,
    DEVIL_BG2_TR_ROCK_1 = 13,
    DEVIL_BG2_TR_ROCK_2 = 14,
    DEVIL_BG2_TR_ROCK_SHELF = 15,
    DEVIL_BG2_TR_BLACK_FADE = 16,
    DEVIL_BG2_TR_TOP_HIDER = 17,
    DEVIL_BG2_SPR_COUNT = 18
};

// alto completo del rectangulo del sprite (para los bucles de ScrollingSprite)
CH_RODATA float DEVIL_BG2_RECT_H[DEVIL_BG2_SPR_COUNT] = {960.00f, 1580.00f, 1428.75f, 2102.50f, 1235.00f, 1750.00f, 2150.00f, 987.50f, 851.25f, 550.00f, 3192.00f, 759.60f, 964.80f, 468.00f, 480.00f, 658.80f, 1647.96f, 125.00f};

CH_RODATA DevilBgSprite DEVIL_BG2_SPRITES[DEVIL_BG2_SPR_COUNT] = {
    { 1,    2, 1638, 1460,  768,  1825.00f,   960.00f,  -912.50f,  -480.00f }, // P2_FAR_BACK
    { 3,    2,    2, 1360, 1264,  1700.00f,  1580.00f,  -843.03f,  -790.00f }, // P2_FANCY_GHOST
    { 2,    2,  992, 1403, 1143,  1753.75f,  1428.75f,  -874.90f,  -714.38f }, // P2_SMALL_WHISPS
    { 1,    2,    2, 1912, 1634,  2460.21f,  2102.50f, -1227.37f, -1051.25f }, // P2_BIG_WHISPS_2
    { 2,    2,    2, 1411,  988,  1763.75f,  1235.00f,  -891.22f,  -617.50f }, // P2_SKELETONS
    { 2, 1415,    2, 1121, 1400,  1401.25f,  1750.00f,  -709.33f,  -875.00f }, // P2_GHOSTS
    { 0,    2,  841, 2017, 1624,  2670.29f,  2150.00f, -1330.40f, -1075.00f }, // P2_BIG_WHISPS_1
    { 3,    2, 1268, 1359,  790,  1698.75f,   987.50f,  -849.38f,  -493.75f }, // P2_SMOKE
    { 0,    2,  423, 2047,  416,  4188.72f,   851.25f, -2093.75f,  -425.63f }, // P2_MIST_1
    { 0,    2,    2, 2048,  419,  2690.00f,   550.35f, -1345.00f,  -275.35f }, // P2_MIST_2
    { 4,    2,    2, 1152, 2048,  1795.50f,  3192.00f,  -897.60f, -1596.00f }, // TR_CAVES
    { 4, 1156,    2,  461,  633,   553.20f,   759.60f,  -276.60f,  -379.80f }, // TR_MONEY_1
    { 4, 1732,    2,  502,  804,   602.40f,   964.80f,  -301.20f,  -482.40f }, // TR_MONEY_2
    { 4, 1732,  808,  462,  390,   554.40f,   468.00f,  -277.20f,  -234.00f }, // TR_ROCK_1
    { 4, 1156,  637,  521,  400,   625.20f,   480.00f,  -312.60f,  -240.00f }, // TR_ROCK_2
    { 5,    2, 1061, 1427,  549,  1712.40f,   658.80f,  -856.20f,  -329.40f }, // TR_ROCK_SHELF
    { 5,    2,    2, 2048, 1057,  2563.20f,  1648.59f, -1281.60f,  -824.61f }, // TR_BLACK_FADE
    { 4,    2, 2052, 1728,  125,  1728.00f,   125.00f,  -864.00f,   -62.50f }, // TR_TOP_HIDER
};
