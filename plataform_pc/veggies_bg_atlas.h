#pragma once
#include <cstdint>

struct BgLayerSprite {
    int16_t sx, sy, sw, sh; // src rect limpio en veggies_bg_atlas.png
    float dw, dh;           // tamano en coordenadas de mundo 1280x720
    float ox, oy;           // offset desde el pivote (0,0) en pantalla Y-abajo
};

enum VeggiesBgSpriteId {
    BG_SPR_VEGGIE_BG_0001 = 0,
    BG_SPR_VEGGIE_BG_0002 = 1,
    BG_SPR_VEGGIE_BG_0003 = 2,
    BG_SPR_VEGGIE_BG_0004 = 3,
    BG_SPR_VEGGIE_BG_0005 = 4,
    BG_SPR_VEGGIE_BG_0006 = 5,
    BG_SPR_VEGGIE_BG_0007 = 6,
    BG_SPR_VEGGIE_BG_0008 = 7,
    BG_SPR_VEGGIE_BG_0009 = 8,
    BG_SPR_VEGGIE_BG_0010 = 9,
    BG_SPR_VEGGIE_BG_0011 = 10,
    BG_SPR_VEGGIE_BG_0012 = 11,
    BG_SPR_VEGGIE_BG_CLOUDS_0001 = 12,
    BG_SPR_VEGGIE_BG_CLOUDS_0002 = 13,
    BG_SPR_VEGGIE_BG_CLOUDS_0003 = 14,
    BG_SPR_VEGGIE_BG_CLOUDS_0004 = 15,
    BG_SPR_VEGGIE_BG_CLOUDS_0005 = 16,
    BG_SPR_VEGGIE_BG_CLOUDS_0006 = 17,
    BG_SPR_VEGGIE_BG_CLOUDS_0007 = 18,
    BG_SPR_VEGGIE_TIRESWING_0001 = 19,
    BG_SPR_VEGGIE_TIRESWING_0002 = 20,
    BG_SPR_VEGGIE_TIRESWING_0003 = 21,
    BG_SPR_VEGGIE_TIRESWING_0004 = 22,
    BG_SPR_VEGGIE_TIRESWING_0005 = 23,
    BG_SPR_VEGGIE_TIRESWING_0006 = 24,
    BG_SPR_VEGGIE_TIRESWING_0007 = 25,
    BG_SPR_VEGGIE_TIRESWING_0008 = 26,
    BG_SPR_VEGGIE_TIRESWING_0009 = 27,
    BG_SPR_VEGGIE_TIRESWING_0010 = 28,
    BG_SPR_VEGGIE_TIRESWING_0011 = 29,
    BG_SPR_VEGGIE_TIRESWING_0012 = 30,
    BG_SPR_VEGGIE_TIRESWING_0013 = 31,
    BG_SPR_COUNT = 32
};

static const BgLayerSprite VEGGIES_BG_SPRITES[BG_SPR_COUNT] = {
    {  933, 1236,  476,  153,  688.43f,  221.28f,     7.23f,   161.98f }, // veggie_bg_0001
    { 1012,  909,  279,  161,  403.51f,  232.85f,  -720.25f,   148.97f }, // veggie_bg_0002
    {    4,  409,  965,  313, 1395.67f,  452.69f,  -700.00f,   -15.91f }, // veggie_bg_0003
    {  952,  726,  977,  163, 1413.02f,  235.75f,  -713.02f,    -5.79f }, // veggie_bg_0004
    {    4,  909, 1004,  162, 1452.07f,  234.30f,  -727.48f,   -43.39f }, // veggie_bg_0005
    {    4, 1075,  956,  157, 1382.65f,  227.07f,  -740.50f,   -63.64f }, // veggie_bg_0006
    {    4,  726,  944,  179, 1365.30f,  258.89f,  -689.88f,  -115.70f }, // veggie_bg_0007
    {  964, 1075,  939,  153, 1358.07f,  221.28f,  -676.86f,  -117.15f }, // veggie_bg_0008
    {    4, 1535,  944,  116, 1365.30f,  167.77f,  -733.27f,   -63.64f }, // veggie_bg_0009
    { 1029,    4,  934,  350, 1350.83f,  506.20f,  -700.00f,  -426.66f }, // veggie_bg_0010
    {    4, 1236,  925,  153, 1337.82f,  221.28f,  -682.65f,  -140.29f }, // veggie_bg_0011
    {    4,    4, 1021,  401, 1476.66f,  579.96f,  -740.50f,  -416.53f }, // veggie_bg_0012
    {  973,  409,  441,  200,  637.81f,  289.26f,  -185.12f,  -444.01f }, // veggie_bg_clouds_0001
    { 1418,  409,  512,  184,  740.50f,  266.12f,     1.45f,  -151.86f }, // veggie_bg_clouds_0002
    { 1413, 1236,  360,  150,  520.66f,  216.94f,  -318.18f,  -186.57f }, // veggie_bg_clouds_0003
    {    4, 1393,  293,  138,  423.76f,  199.59f,  -731.82f,  -130.17f }, // veggie_bg_clouds_0004
    { 1302, 1535,  288,   78,  416.53f,  112.81f,   313.84f,  -221.28f }, // veggie_bg_clouds_0005
    {  952, 1535,  346,  111,  500.42f,  160.54f,   241.53f,  -428.10f }, // veggie_bg_clouds_0006
    { 1295,  909,  403,  159,  582.85f,  229.96f,  -741.95f,  -432.44f }, // veggie_bg_clouds_0007
    {  631, 1393,   74,  133,   74.00f,  133.00f,   -36.00f,     0.00f }, // veggie_tireswing_0001
    { 1002, 1393,   75,  132,   75.00f,  132.00f,   -36.00f,     0.00f }, // veggie_tireswing_0002
    { 1081, 1393,   74,  132,   74.00f,  132.00f,   -36.00f,     0.00f }, // veggie_tireswing_0003
    {  709, 1393,   74,  133,   74.00f,  133.00f,   -37.00f,     0.00f }, // veggie_tireswing_0004
    {  787, 1393,   74,  133,   74.00f,  133.00f,   -38.00f,     0.00f }, // veggie_tireswing_0005
    {  489, 1393,   72,  134,   72.00f,  134.00f,   -36.00f,     0.00f }, // veggie_tireswing_0006
    { 1159, 1393,   69,  131,   69.00f,  131.00f,   -35.00f,     0.00f }, // veggie_tireswing_0007
    {  865, 1393,   66,  133,   66.00f,  133.00f,   -32.00f,     0.00f }, // veggie_tireswing_0008
    {  935, 1393,   63,  133,   63.00f,  133.00f,   -30.00f,     0.00f }, // veggie_tireswing_0009
    {  565, 1393,   62,  134,   62.00f,  134.00f,   -30.00f,     0.00f }, // veggie_tireswing_0010
    {  301, 1393,   60,  135,   60.00f,  135.00f,   -29.00f,     0.00f }, // veggie_tireswing_0011
    {  365, 1393,   59,  135,   59.00f,  135.00f,   -28.00f,     0.00f }, // veggie_tireswing_0012
    {  428, 1393,   57,  135,   57.00f,  135.00f,   -26.00f,     0.00f }, // veggie_tireswing_0013
};
