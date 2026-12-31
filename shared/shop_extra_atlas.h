#pragma once
#include "atlas_types.h"
// GENERADO por tools/pack_shop_extra.py. No editar a mano. Contador de monedas y polvo de la tienda; en la PSP van dentro de
// shop_nat (platforms/psp/pack_shop.py), detras de los de SHOP_SPR_FRAMES.
enum ShopExtraId {
    SHOP_EXTRA_NUMBER = 0, // 61 cuadros: de x0 a x60
    SHOP_EXTRA_COIN = 61,
    SHOP_EXTRA_DUST = 62, // 4 cuadros, a 12 por segundo
    SHOP_EXTRA_COUNT = 66
};
#ifndef __PSP__
CH_RODATA SpriteFrame SHOP_EXTRA_FRAMES[SHOP_EXTRA_COUNT] = {
    {0,    2,  218,   34,   31,   -28,    -6}, // ch_world_map_gold_number_0000
    {0,  382,  317,   29,   30,   -28,    -6}, // ch_world_map_gold_number_0001
    {0,   38,  218,   33,   31,   -28,    -8}, // ch_world_map_gold_number_0002
    {0,   73,  218,   33,   31,   -28,    -8}, // ch_world_map_gold_number_0003
    {0,  413,  317,   35,   30,   -28,    -6}, // ch_world_map_gold_number_0004
    {0,  450,  317,   34,   30,   -28,    -6}, // ch_world_map_gold_number_0005
    {0,    2,  350,   34,   30,   -28,    -6}, // ch_world_map_gold_number_0006
    {0,   38,  350,   34,   30,   -28,    -6}, // ch_world_map_gold_number_0007
    {0,   74,  350,   33,   30,   -28,    -6}, // ch_world_map_gold_number_0008
    {0,  108,  218,   34,   31,   -28,    -8}, // ch_world_map_gold_number_0009
    {0,  144,  218,   52,   31,   -28,    -6}, // ch_world_map_gold_number_0010
    {0,  109,  350,   43,   30,   -28,    -6}, // ch_world_map_gold_number_0011
    {0,  198,  218,   49,   31,   -28,    -8}, // ch_world_map_gold_number_0012
    {0,  249,  218,   48,   31,   -28,    -8}, // ch_world_map_gold_number_0013
    {0,  154,  350,   52,   30,   -28,    -6}, // ch_world_map_gold_number_0014
    {0,  208,  350,   51,   30,   -28,    -6}, // ch_world_map_gold_number_0015
    {0,  261,  350,   51,   30,   -28,    -6}, // ch_world_map_gold_number_0016
    {0,  299,  218,   50,   31,   -28,    -8}, // ch_world_map_gold_number_0017
    {0,  314,  350,   50,   30,   -28,    -6}, // ch_world_map_gold_number_0018
    {0,  351,  218,   51,   31,   -28,    -8}, // ch_world_map_gold_number_0019
    {0,  320,  133,   54,   32,   -28,    -8}, // ch_world_map_gold_number_0020
    {0,  404,  218,   46,   31,   -28,    -8}, // ch_world_map_gold_number_0021
    {0,  452,  218,   51,   31,   -28,    -8}, // ch_world_map_gold_number_0022
    {0,  376,  133,   50,   32,   -28,    -8}, // ch_world_map_gold_number_0023
    {0,    2,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0024
    {0,   56,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0025
    {0,  110,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0026
    {0,  164,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0027
    {0,  218,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0028
    {0,  272,  251,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0029
    {0,  428,  133,   53,   32,   -28,    -8}, // ch_world_map_gold_number_0030
    {0,  326,  251,   45,   31,   -28,    -8}, // ch_world_map_gold_number_0031
    {0,  373,  251,   51,   31,   -28,    -8}, // ch_world_map_gold_number_0032
    {0,  426,  251,   50,   31,   -28,    -8}, // ch_world_map_gold_number_0033
    {0,    2,  284,   53,   31,   -28,    -8}, // ch_world_map_gold_number_0034
    {0,   57,  284,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0035
    {0,  111,  284,   53,   31,   -28,    -8}, // ch_world_map_gold_number_0036
    {0,  166,  284,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0037
    {0,  220,  284,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0038
    {0,  274,  284,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0039
    {0,  328,  284,   54,   31,   -28,    -6}, // ch_world_map_gold_number_0040
    {0,  366,  350,   45,   30,   -28,    -6}, // ch_world_map_gold_number_0041
    {0,  384,  284,   51,   31,   -28,    -8}, // ch_world_map_gold_number_0042
    {0,  437,  284,   50,   31,   -28,    -8}, // ch_world_map_gold_number_0043
    {0,    2,  317,   54,   31,   -28,    -8}, // ch_world_map_gold_number_0044
    {0,  413,  350,   53,   30,   -28,    -6}, // ch_world_map_gold_number_0045
    {0,    2,  382,   54,   30,   -28,    -6}, // ch_world_map_gold_number_0046
    {0,   58,  382,   51,   30,   -28,    -6}, // ch_world_map_gold_number_0047
    {0,  111,  382,   52,   30,   -28,    -6}, // ch_world_map_gold_number_0048
    {0,   58,  317,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0049
    {0,  112,  317,   54,   31,   -28,    -6}, // ch_world_map_gold_number_0050
    {0,  165,  382,   46,   30,   -28,    -6}, // ch_world_map_gold_number_0051
    {0,  168,  317,   51,   31,   -28,    -8}, // ch_world_map_gold_number_0052
    {0,  221,  317,   50,   31,   -28,    -8}, // ch_world_map_gold_number_0053
    {0,  213,  382,   54,   30,   -28,    -6}, // ch_world_map_gold_number_0054
    {0,  269,  382,   53,   30,   -28,    -6}, // ch_world_map_gold_number_0055
    {0,  324,  382,   53,   30,   -28,    -6}, // ch_world_map_gold_number_0056
    {0,  379,  382,   51,   30,   -28,    -6}, // ch_world_map_gold_number_0057
    {0,  432,  382,   52,   30,   -28,    -6}, // ch_world_map_gold_number_0058
    {0,  273,  317,   52,   31,   -28,    -8}, // ch_world_map_gold_number_0059
    {0,  327,  317,   53,   31,   -28,    -6}, // ch_world_map_gold_number_0060
    {0,  183,  133,   26,   44,   -12,   -14}, // world_map_gold_icon_mugman
    {0,  211,  133,  107,   35,   -58,   -14}, // cuphead_jump_dust_a_0001
    {0,    2,  133,  179,   83,   -93,   -43}, // cuphead_jump_dust_a_0003
    {0,  243,    2,  222,  119,  -111,   -60}, // cuphead_jump_dust_a_0005
    {0,    2,    2,  239,  129,  -125,   -70}, // cuphead_jump_dust_a_0007
};
#endif
