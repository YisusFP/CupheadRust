#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_isle1_extras.py a partir de Cuphead oficial (Isla 1).

#ifdef __PSP__
#include "isle1_rooms_native_sheets.h"
const int SHOP_SPR_ATLAS_PAGES = SHOP_NAT_PAGES;
#else
const int SHOP_SPR_ATLAS_PAGES = 8;
#endif
const int SHOP_SPR_FRAME_COUNT = 231;

enum ShopSpriteId {
    SHOP_SPR_PIG_CLOCK_0001 = 0,
    SHOP_SPR_PIG_CLOCK_0002 = 1,
    SHOP_SPR_PIG_CLOCK_0003 = 2,
    SHOP_SPR_PIG_CLOCK_0004 = 3,
    SHOP_SPR_PIG_CLOCK_0005 = 4,
    SHOP_SPR_PIG_CLOCK_0006 = 5,
    SHOP_SPR_PIG_CLOCK_0007 = 6,
    SHOP_SPR_PIG_CLOCK_0008 = 7,
    SHOP_SPR_PIG_CLOCK_0009 = 8,
    SHOP_SPR_PIG_CLOCK_0010 = 9,
    SHOP_SPR_PIG_CLOCK_0011 = 10,
    SHOP_SPR_PIG_CLOCK_0012 = 11,
    SHOP_SPR_PIG_CLOCK_0013 = 12,
    SHOP_SPR_PIG_CLOCK_0014 = 13,
    SHOP_SPR_PIG_CLOCK_0015 = 14,
    SHOP_SPR_PIG_CLOCK_0016 = 15,
    SHOP_SPR_PIG_CLOCK_0017 = 16,
    SHOP_SPR_PIG_CLOCK_0018 = 17,
    SHOP_SPR_PIG_CLOCK_0019 = 18,
    SHOP_SPR_PIG_CLOCK_0020 = 19,
    SHOP_SPR_PIG_CLOCK_0021 = 20,
    SHOP_SPR_PIG_CLOCK_0022 = 21,
    SHOP_SPR_PIG_CLOCK_0023 = 22,
    SHOP_SPR_PIG_GOODBYE_0001 = 23,
    SHOP_SPR_PIG_GOODBYE_0002 = 24,
    SHOP_SPR_PIG_GOODBYE_0003 = 25,
    SHOP_SPR_PIG_GOODBYE_0004 = 26,
    SHOP_SPR_PIG_GOODBYE_0005 = 27,
    SHOP_SPR_PIG_GOODBYE_0006 = 28,
    SHOP_SPR_PIG_GOODBYE_0007 = 29,
    SHOP_SPR_PIG_GOODBYE_0008 = 30,
    SHOP_SPR_PIG_GOODBYE_0009 = 31,
    SHOP_SPR_PIG_GOODBYE_0010 = 32,
    SHOP_SPR_PIG_GOODBYE_0011 = 33,
    SHOP_SPR_PIG_GOODBYE_0012 = 34,
    SHOP_SPR_PIG_GOODBYE_0013 = 35,
    SHOP_SPR_PIG_GOODBYE_0014 = 36,
    SHOP_SPR_PIG_GOODBYE_0015 = 37,
    SHOP_SPR_PIG_GOODBYE_0016 = 38,
    SHOP_SPR_PIG_GOODBYE_0017 = 39,
    SHOP_SPR_PIG_GOODBYE_0018 = 40,
    SHOP_SPR_PIG_GOODBYE_0019 = 41,
    SHOP_SPR_PIG_GOODBYE_0020 = 42,
    SHOP_SPR_PIG_GOODBYE_0021 = 43,
    SHOP_SPR_PIG_GOODBYE_0022 = 44,
    SHOP_SPR_PIG_GOODBYE_0023 = 45,
    SHOP_SPR_PIG_GOODBYE_0024 = 46,
    SHOP_SPR_PIG_GOODBYE_0025 = 47,
    SHOP_SPR_PIG_GOODBYE_0026 = 48,
    SHOP_SPR_PIG_GOODBYE_0027 = 49,
    SHOP_SPR_PIG_GOODBYE_0028 = 50,
    SHOP_SPR_PIG_GOODBYE_0029 = 51,
    SHOP_SPR_PIG_GOODBYE_0030 = 52,
    SHOP_SPR_PIG_GOODBYE_0031 = 53,
    SHOP_SPR_PIG_GOODBYE_0032 = 54,
    SHOP_SPR_PIG_GOODBYE_0033 = 55,
    SHOP_SPR_PIG_GOODBYE_0034 = 56,
    SHOP_SPR_PIG_IDLE_0001 = 57,
    SHOP_SPR_PIG_IDLE_0002 = 58,
    SHOP_SPR_PIG_IDLE_0003 = 59,
    SHOP_SPR_PIG_IDLE_0004 = 60,
    SHOP_SPR_PIG_IDLE_0005 = 61,
    SHOP_SPR_PIG_IDLE_0006 = 62,
    SHOP_SPR_PIG_NOD_0000 = 63,
    SHOP_SPR_PIG_NOD_0001 = 64,
    SHOP_SPR_PIG_NOD_0002 = 65,
    SHOP_SPR_PIG_NOD_0003 = 66,
    SHOP_SPR_PIG_NOD_0004 = 67,
    SHOP_SPR_PIG_NOD_0005 = 68,
    SHOP_SPR_PIG_NOD_0006 = 69,
    SHOP_SPR_PIG_NOD_0007 = 70,
    SHOP_SPR_PIG_NOD_0008 = 71,
    SHOP_SPR_PIG_NOD_0009 = 72,
    SHOP_SPR_PIG_NOD_0010 = 73,
    SHOP_SPR_PIG_NOD_0011 = 74,
    SHOP_SPR_PIG_NOD_0012 = 75,
    SHOP_SPR_PIG_NOD_0013 = 76,
    SHOP_SPR_PIG_WELCOME_0001 = 77,
    SHOP_SPR_PIG_WELCOME_0002 = 78,
    SHOP_SPR_PIG_WELCOME_0003 = 79,
    SHOP_SPR_PIG_WELCOME_0004 = 80,
    SHOP_SPR_PIG_WELCOME_0005 = 81,
    SHOP_SPR_PIG_WELCOME_0006 = 82,
    SHOP_SPR_PIG_WELCOME_0007 = 83,
    SHOP_SPR_PIG_WELCOME_0008 = 84,
    SHOP_SPR_PIG_WELCOME_0009 = 85,
    SHOP_SPR_PIG_WELCOME_0010 = 86,
    SHOP_SPR_PIG_WELCOME_0011 = 87,
    SHOP_SPR_PIG_WELCOME_0012 = 88,
    SHOP_SPR_PIG_WELCOME_0013 = 89,
    SHOP_SPR_PIG_WELCOME_0014 = 90,
    SHOP_SPR_PIG_WELCOME_0015 = 91,
    SHOP_SPR_PIG_WELCOME_0016 = 92,
    SHOP_SPR_PIG_WELCOME_0017 = 93,
    SHOP_SPR_PIG_WELCOME_0018 = 94,
    SHOP_SPR_PIG_WELCOME_0019 = 95,
    SHOP_SPR_PIG_WELCOME_0020 = 96,
    SHOP_SPR_PIG_WELCOME_0021 = 97,
    SHOP_SPR_PIG_WELCOME_0022 = 98,
    SHOP_SPR_PIG_WELCOME_0023 = 99,
    SHOP_SPR_PIG_WELCOME_0024 = 100,
    SHOP_SPR_PIG_WELCOME_0025 = 101,
    SHOP_SPR_PIG_WELCOME_0026 = 102,
    SHOP_SPR_PIG_WELCOME_0027 = 103,
    SHOP_SPR_SHOP_BACKGROUND = 104,
    SHOP_SPR_SHOP_CHALK_COIN = 105,
    SHOP_SPR_SHOP_CHARM_COFFEE_0001 = 106,
    SHOP_SPR_SHOP_CHARM_COFFEE_0001_DIM = 107,
    SHOP_SPR_SHOP_CHARM_COFFEE_0001_GLOW = 108,
    SHOP_SPR_SHOP_CHARM_COFFEE_0002 = 109,
    SHOP_SPR_SHOP_CHARM_COFFEE_0002_GLOW = 110,
    SHOP_SPR_SHOP_CHARM_COFFEE_0003 = 111,
    SHOP_SPR_SHOP_CHARM_COFFEE_0003_GLOW = 112,
    SHOP_SPR_SHOP_CHARM_COFFEE_DIM = 113,
    SHOP_SPR_SHOP_CHARM_COFFEE_SOLD = 114,
    SHOP_SPR_SHOP_CHARM_HP_ONE_0001 = 115,
    SHOP_SPR_SHOP_CHARM_HP_ONE_0002 = 116,
    SHOP_SPR_SHOP_CHARM_HP_ONE_0003 = 117,
    SHOP_SPR_SHOP_CHARM_HP_ONE_DIM = 118,
    SHOP_SPR_SHOP_CHARM_HP_ONE_SOLD = 119,
    SHOP_SPR_SHOP_CHARM_SMOKE_DASH_0001 = 120,
    SHOP_SPR_SHOP_CHARM_SMOKE_DASH_0002 = 121,
    SHOP_SPR_SHOP_CHARM_SMOKE_DASH_0003 = 122,
    SHOP_SPR_SHOP_CHARM_SMOKE_DASH_DIM = 123,
    SHOP_SPR_SHOP_CHARM_SMOKE_DASH_SOLD = 124,
    SHOP_SPR_SHOP_COIN_0001 = 125,
    SHOP_SPR_SHOP_COIN_0002 = 126,
    SHOP_SPR_SHOP_COIN_0003 = 127,
    SHOP_SPR_SHOP_COIN_0007 = 128,
    SHOP_SPR_SHOP_COIN_0008 = 129,
    SHOP_SPR_SHOP_COIN_0009 = 130,
    SHOP_SPR_SHOP_COIN_0010 = 131,
    SHOP_SPR_SHOP_COIN_0011 = 132,
    SHOP_SPR_SHOP_COIN_0012 = 133,
    SHOP_SPR_SHOP_COIN_0013 = 134,
    SHOP_SPR_SHOP_COIN_0014 = 135,
    SHOP_SPR_SHOP_COIN_0015 = 136,
    SHOP_SPR_SHOP_COIN_0016 = 137,
    SHOP_SPR_SHOP_COIN_0017 = 138,
    SHOP_SPR_SHOP_COIN_0018 = 139,
    SHOP_SPR_SHOP_COIN_0019 = 140,
    SHOP_SPR_SHOP_COIN_0020 = 141,
    SHOP_SPR_SHOP_COIN_0021 = 142,
    SHOP_SPR_SHOP_COIN_0022 = 143,
    SHOP_SPR_SHOP_COIN_0023 = 144,
    SHOP_SPR_SHOP_COIN_0024 = 145,
    SHOP_SPR_SHOP_COIN_0025 = 146,
    SHOP_SPR_SHOP_COIN_0026 = 147,
    SHOP_SPR_SHOP_DRAPED_FABRIC = 148,
    SHOP_SPR_SHOP_DRAWER_LEFT = 149,
    SHOP_SPR_SHOP_DRAWER_RIGHT = 150,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0001 = 151,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0002 = 152,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0003 = 153,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0004 = 154,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0005 = 155,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0006 = 156,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0007 = 157,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0008 = 158,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0009 = 159,
    SHOP_SPR_SHOP_ITEM_COIN_PUFF_FX_0010 = 160,
    SHOP_SPR_SHOP_ITEM_HP2_0001_DIM = 161,
    SHOP_SPR_SHOP_ITEM_HP2_0001_GLOW = 162,
    SHOP_SPR_SHOP_ITEM_HP2_0002_GLOW = 163,
    SHOP_SPR_SHOP_ITEM_HP2_0003_GLOW = 164,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0001 = 165,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0002 = 166,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0003 = 167,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0004 = 168,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0005 = 169,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0006 = 170,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0007 = 171,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_A_0008 = 172,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0001 = 173,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0002 = 174,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0003 = 175,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0004 = 176,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0005 = 177,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0006 = 178,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0007 = 179,
    SHOP_SPR_SHOP_ITEM_PUFF_FX_COIN_B_0008 = 180,
    SHOP_SPR_SHOP_ITEM_SUGARCUBE_0001_DIM = 181,
    SHOP_SPR_SHOP_ITEM_SUGARCUBE_0001_GLOW = 182,
    SHOP_SPR_SHOP_ITEM_SUGARCUBE_0002_GLOW = 183,
    SHOP_SPR_SHOP_ITEM_SUGARCUBE_0003_GLOW = 184,
    SHOP_SPR_SHOP_ITEM_WHETSTONE_0001_DIM = 185,
    SHOP_SPR_SHOP_ITEM_WHETSTONE_0001_GLOW = 186,
    SHOP_SPR_SHOP_ITEM_WHETSTONE_0002_GLOW = 187,
    SHOP_SPR_SHOP_ITEM_WHETSTONE_0003_GLOW = 188,
    SHOP_SPR_SHOP_SHADOW_A_0001 = 189,
    SHOP_SPR_SHOP_SHADOW_A_0002 = 190,
    SHOP_SPR_SHOP_SHADOW_A_0003 = 191,
    SHOP_SPR_SHOP_SHADOW_B_0001 = 192,
    SHOP_SPR_SHOP_SHADOW_B_0002 = 193,
    SHOP_SPR_SHOP_SHADOW_B_0003 = 194,
    SHOP_SPR_SHOP_SHADOW_C_0001 = 195,
    SHOP_SPR_SHOP_SHADOW_C_0002 = 196,
    SHOP_SPR_SHOP_SHADOW_C_0003 = 197,
    SHOP_SPR_SHOP_TABLE = 198,
    SHOP_SPR_SHOP_TABLE_CHALKBOARD = 199,
    SHOP_SPR_SHOP_WEAPON_BOOMERANG_0001_GLOW = 200,
    SHOP_SPR_SHOP_WEAPON_BOOMERANG_0002_GLOW = 201,
    SHOP_SPR_SHOP_WEAPON_BOOMERANG_0003_GLOW = 202,
    SHOP_SPR_SHOP_WEAPON_BOOMERANG_DIM = 203,
    SHOP_SPR_SHOP_WEAPON_BOUNCE_0001_GLOW = 204,
    SHOP_SPR_SHOP_WEAPON_BOUNCE_0002_GLOW = 205,
    SHOP_SPR_SHOP_WEAPON_BOUNCE_0003_GLOW = 206,
    SHOP_SPR_SHOP_WEAPON_BOUNCE_DIM = 207,
    SHOP_SPR_SHOP_WEAPON_CHARGE_0001_GLOW = 208,
    SHOP_SPR_SHOP_WEAPON_CHARGE_0002_GLOW = 209,
    SHOP_SPR_SHOP_WEAPON_CHARGE_0003_GLOW = 210,
    SHOP_SPR_SHOP_WEAPON_CHARGE_DIM = 211,
    SHOP_SPR_SHOP_WEAPON_HOMING_0001_GLOW = 212,
    SHOP_SPR_SHOP_WEAPON_HOMING_0002_GLOW = 213,
    SHOP_SPR_SHOP_WEAPON_HOMING_0003_GLOW = 214,
    SHOP_SPR_SHOP_WEAPON_HOMING_DIM = 215,
    SHOP_SPR_SHOP_WEAPON_HOMING_SOLD = 216,
    SHOP_SPR_SHOP_WEAPON_SPREAD_0001_GLOW = 217,
    SHOP_SPR_SHOP_WEAPON_SPREAD_0002_GLOW = 218,
    SHOP_SPR_SHOP_WEAPON_SPREAD_0003_GLOW = 219,
    SHOP_SPR_SHOP_WEAPON_SPREAD_DIM = 220,
    SHOP_SPR_SHOP_WEAPON_SPREAD_SOLD = 221,
    SHOP_SPR_SHOPKEEP_NUMBERS_1 = 222,
    SHOP_SPR_SHOPKEEP_NUMBERS_2 = 223,
    SHOP_SPR_SHOPKEEP_NUMBERS_3 = 224,
    SHOP_SPR_SHOPKEEP_NUMBERS_4 = 225,
    SHOP_SPR_SHOPKEEP_NUMBERS_5 = 226,
    SHOP_SPR_SHOPKEEP_NUMBERS_6 = 227,
    SHOP_SPR_SHOPKEEP_NUMBERS_7 = 228,
    SHOP_SPR_SHOPKEEP_NUMBERS_8 = 229,
    SHOP_SPR_SHOPKEEP_NUMBERS_9 = 230,
};

#ifndef __PSP__
static const SpriteFrame SHOP_SPR_FRAMES[SHOP_SPR_FRAME_COUNT] = {
    {0, 1337, 1430,  432,  426,  -212,  -346}, // pig_clock_0001
    {4,    2, 1204,  472,  393,  -206,  -348}, // pig_clock_0002
    {5, 1299,  394,  438,  388,  -217,  -347}, // pig_clock_0003
    {4, 1355, 1204,  426,  392,  -206,  -347}, // pig_clock_0004
    {5,    2,  785,  437,  388,  -209,  -344}, // pig_clock_0005
    {5, 1320,    2,  451,  389,  -208,  -344}, // pig_clock_0006
    {5,  441,  785,  456,  388,  -209,  -345}, // pig_clock_0007
    {4,  900,  806,  467,  394,  -205,  -351}, // pig_clock_0008
    {4,  432,    2,  477,  401,  -208,  -358}, // pig_clock_0009
    {3,  935, 1240,  476,  405,  -206,  -362}, // pig_clock_0010
    {3, 1409,  415,  520,  410,  -208,  -365}, // pig_clock_0011
    {2,  973, 1250,  540,  411,  -205,  -367}, // pig_clock_0012
    {3,  447,  828,  538,  408,  -206,  -365}, // pig_clock_0013
    {3,    2,    2,  534,  411,  -205,  -368}, // pig_clock_0014
    {1,  950, 1276,  535,  415,  -207,  -370}, // pig_clock_0015
    {3,  538,    2,  524,  411,  -209,  -367}, // pig_clock_0016
    {1, 1487, 1276,  516,  415,  -217,  -371}, // pig_clock_0017
    {3,  987,  828,  473,  408,  -208,  -364}, // pig_clock_0018
    {4,    2,  406,  463,  398,  -209,  -352}, // pig_clock_0019
    {4,    2,  806,  439,  396,  -207,  -350}, // pig_clock_0020
    {4,    2, 1599,  438,  392,  -209,  -348}, // pig_clock_0021
    {4, 1328, 1599,  432,  390,  -206,  -348}, // pig_clock_0022
    {4,  476, 1204,  432,  393,  -208,  -348}, // pig_clock_0023
    {0,  454, 1430,  426,  427,  -211,  -340}, // pig_goodbye_0001
    {6,  866,    2,  426,  379,  -208,  -334}, // pig_goodbye_0002
    {6, 1294,    2,  429,  379,  -211,  -331}, // pig_goodbye_0003
    {6, 1307,  768,  426,  372,  -207,  -328}, // pig_goodbye_0004
    {6,    2, 1145,  432,  372,  -211,  -327}, // pig_goodbye_0005
    {6,  436, 1145,  428,  369,  -207,  -321}, // pig_goodbye_0006
    {0,  459,  995,  429,  431,  -208,  -334}, // pig_goodbye_0007
    {5,  899,  785,  424,  388,  -206,  -343}, // pig_goodbye_0008
    {5,    2,  394,  425,  389,  -210,  -347}, // pig_goodbye_0009
    {4,    2,    2,  428,  402,  -216,  -357}, // pig_goodbye_0010
    {1,    2, 1276,  436,  417,  -231,  -375}, // pig_goodbye_0011
    {1,  452,  429,  475,  422,  -270,  -378}, // pig_goodbye_0012
    {1,  929,  429,  500,  422,  -299,  -382}, // pig_goodbye_0013
    {1,    2,    2,  514,  425,  -313,  -381}, // pig_goodbye_0014
    {1,  518,    2,  500,  425,  -300,  -382}, // pig_goodbye_0015
    {1,  453,  854,  485,  419,  -286,  -379}, // pig_goodbye_0016
    {1, 1372,  854,  474,  418,  -274,  -375}, // pig_goodbye_0017
    {1,  440, 1276,  508,  417,  -268,  -372}, // pig_goodbye_0018
    {2, 1428,  835,  461,  412,  -263,  -368}, // pig_goodbye_0019
    {3, 1064,    2,  466,  411,  -267,  -368}, // pig_goodbye_0020
    {2,    2, 1250,  460,  412,  -261,  -370}, // pig_goodbye_0021
    {2, 1330,  419,  470,  413,  -273,  -369}, // pig_goodbye_0022
    {2,    2,  835,  462,  413,  -261,  -370}, // pig_goodbye_0023
    {2,    2,    2,  487,  415,  -289,  -372}, // pig_goodbye_0024
    {2,  464, 1250,  507,  412,  -307,  -370}, // pig_goodbye_0025
    {2,  466,  835,  509,  413,  -309,  -372}, // pig_goodbye_0026
    {2,  491,    2,  508,  414,  -310,  -371}, // pig_goodbye_0027
    {3, 1462,  828,  493,  407,  -293,  -367}, // pig_goodbye_0028
    {3,  460, 1240,  473,  406,  -272,  -366}, // pig_goodbye_0029
    {1,  940,  854,  430,  419,  -224,  -374}, // pig_goodbye_0030
    {0,    2,  554,  423,  439,  -213,  -359}, // pig_goodbye_0031
    {5,  429, 1564,  418,  383,  -206,  -339}, // pig_goodbye_0032
    {5,  849, 1564,  421,  383,  -213,  -339}, // pig_goodbye_0033
    {5, 1272, 1564,  423,  383,  -211,  -337}, // pig_goodbye_0034
    {5,  429,  394,  430,  389,  -214,  -347}, // pig_idle_0001
    {6,    2,    2,  430,  383,  -211,  -342}, // pig_idle_0002
    {6,    2,  387,  432,  379,  -219,  -337}, // pig_idle_0003
    {6,  434,    2,  430,  380,  -216,  -335}, // pig_idle_0004
    {6, 1297,  387,  433,  375,  -219,  -331}, // pig_idle_0005
    {6,    2,  768,  433,  375,  -220,  -327}, // pig_idle_0006
    {5, 1325,  785,  433,  388,  -214,  -347}, // pig_nod_0000
    {4,  895, 1599,  431,  391,  -216,  -349}, // pig_nod_0001
    {5,    2,    2,  450,  390,  -220,  -344}, // pig_nod_0002
    {4,  443,  806,  455,  396,  -218,  -354}, // pig_nod_0003
    {4,  911,    2,  460,  401,  -219,  -358}, // pig_nod_0004
    {3,    2, 1240,  456,  407,  -217,  -365}, // pig_nod_0005
    {3, 1413, 1240,  459,  404,  -219,  -362}, // pig_nod_0006
    {4, 1373,    2,  447,  399,  -221,  -357}, // pig_nod_0007
    {4,  910, 1204,  443,  393,  -225,  -349}, // pig_nod_0008
    {5,  861,  394,  436,  389,  -224,  -346}, // pig_nod_0009
    {5,  454,    2,  434,  390,  -226,  -344}, // pig_nod_0010
    {4, 1369,  806,  433,  394,  -224,  -351}, // pig_nod_0011
    {5,  428, 1175,  434,  386,  -217,  -343}, // pig_nod_0012
    {5,  890,    2,  428,  390,  -212,  -344}, // pig_nod_0013
    {6,  436,  387,  427,  379,  -218,  -332}, // pig_welcome_0001
    {6,  437,  768,  429,  374,  -218,  -327}, // pig_welcome_0002
    {6,  865,  387,  430,  376,  -222,  -331}, // pig_welcome_0003
    {6,  866, 1145,  426,  365,  -216,  -320}, // pig_welcome_0004
    {6, 1294, 1145,  430,  364,  -223,  -317}, // pig_welcome_0005
    {6,  868,  768,  437,  374,  -213,  -327}, // pig_welcome_0006
    {4,  442, 1599,  451,  392,  -213,  -345}, // pig_welcome_0007
    {0, 1429,    2,  472,  473,  -204,  -369}, // pig_welcome_0008
    {0, 1343,  995,  454,  430,  -205,  -385}, // pig_welcome_0009
    {0,  883,  554,  454,  434,  -205,  -391}, // pig_welcome_0010
    {0,  427,  554,  454,  435,  -205,  -392}, // pig_welcome_0011
    {0, 1339,  554,  451,  434,  -202,  -390}, // pig_welcome_0012
    {0,    2,  995,  455,  433,  -207,  -389}, // pig_welcome_0013
    {0,  890,  995,  451,  431,  -204,  -385}, // pig_welcome_0014
    {1, 1476,    2,  453,  423,  -205,  -378}, // pig_welcome_0015
    {2,  977,  835,  449,  413,  -198,  -369}, // pig_welcome_0016
    {1, 1020,    2,  454,  424,  -203,  -378}, // pig_welcome_0017
    {1, 1431,  429,  452,  422,  -201,  -377}, // pig_welcome_0018
    {1,    2,  429,  448,  423,  -200,  -376}, // pig_welcome_0019
    {0,    2, 1430,  450,  428,  -200,  -381}, // pig_welcome_0020
    {0,  882, 1430,  453,  427,  -202,  -382}, // pig_welcome_0021
    {1,    2,  854,  449,  420,  -203,  -376}, // pig_welcome_0022
    {3,    2,  828,  443,  410,  -206,  -368}, // pig_welcome_0023
    {5,  864, 1175,  435,  386,  -206,  -339}, // pig_welcome_0024
    {5, 1301, 1175,  429,  386,  -206,  -339}, // pig_welcome_0025
    {5,    2, 1564,  425,  386,  -207,  -340}, // pig_welcome_0026
    {5,    2, 1175,  424,  387,  -205,  -342}, // pig_welcome_0027
    {0,    2,    2, 1425,  550,  -726,  -469}, // shop-background
    {7, 1250, 1157,   20,   28,   -11,   -14}, // shop_chalk_coin
    {7, 1417,  784,  132,  165,   -66,   -15}, // shop_charm_coffee_0001
    {7, 1045,  991,  108,  140,   -53,   -65}, // shop_charm_coffee_0001_dim
    {7, 1685,  784,  132,  164,   -65,   -77}, // shop_charm_coffee_0001_glow
    {7, 1551,  784,  132,  165,   -66,   -15}, // shop_charm_coffee_0002
    {7, 1819,  784,  132,  164,   -65,   -77}, // shop_charm_coffee_0002_glow
    {7,    2,  991,  132,  164,   -66,   -14}, // shop_charm_coffee_0003
    {7,  136,  991,  132,  164,   -65,   -76}, // shop_charm_coffee_0003_glow
    {7,  934,  991,  109,  141,   -54,    -3}, // shop_charm_coffee_dim
    {7, 1155,  991,  104,  136,   -52,     0}, // shop_charm_coffee_sold
    {7, 1863,  297,  119,  229,   -59,   -79}, // shop_charm_hp-one_0001
    {7,    2,  553,  119,  229,   -59,   -78}, // shop_charm_hp-one_0002
    {7,  229,  553,  118,  228,   -58,   -78}, // shop_charm_hp-one_0003
    {7,    2,  784,   95,  205,   -46,   -67}, // shop_charm_hp-one_dim
    {7,  213,  784,   90,  201,   -44,   -64}, // shop_charm_hp-one_sold
    {7,  382,  991,  111,  151,   -51,    -1}, // shop_charm_smoke-dash_0001
    {7,  270,  991,  110,  153,   -50,    -2}, // shop_charm_smoke-dash_0002
    {7,  495,  991,  111,  150,   -51,    -1}, // shop_charm_smoke-dash_0003
    {7, 1261,  991,   87,  130,   -38,     9}, // shop_charm_smoke-dash_dim
    {7, 1350,  991,   82,  121,   -36,    14}, // shop_charm_smoke-dash_sold
    {7,  437, 1249,    1,    1,     0,     0}, // shop_coin_0001
    {7,  440, 1249,    1,    1,     0,     0}, // shop_coin_0002
    {7,  443, 1249,    1,    1,     0,     0}, // shop_coin_0003
    {7,  446, 1249,    1,    1,     0,     0}, // shop_coin_0007
    {7,  449, 1249,    1,    1,     0,     0}, // shop_coin_0008
    {7,  452, 1249,    1,    1,     0,     0}, // shop_coin_0009
    {7,  455, 1249,    1,    1,     0,     0}, // shop_coin_0010
    {7,  458, 1249,    1,    1,     0,     0}, // shop_coin_0011
    {7,  461, 1249,    1,    1,     0,     0}, // shop_coin_0012
    {7,  464, 1249,    1,    1,     0,     0}, // shop_coin_0013
    {7,  467, 1249,    1,    1,     0,     0}, // shop_coin_0014
    {7,  470, 1249,    1,    1,     0,     0}, // shop_coin_0015
    {7,  473, 1249,    1,    1,     0,     0}, // shop_coin_0016
    {7,  476, 1249,    1,    1,     0,     0}, // shop_coin_0017
    {7,  479, 1249,    1,    1,     0,     0}, // shop_coin_0018
    {7,  482, 1249,    1,    1,     0,     0}, // shop_coin_0019
    {7,  485, 1249,    1,    1,     0,     0}, // shop_coin_0020
    {7,  488, 1249,    1,    1,     0,     0}, // shop_coin_0021
    {7,  491, 1249,    1,    1,     0,     0}, // shop_coin_0022
    {7,  494, 1249,    1,    1,     0,     0}, // shop_coin_0023
    {7,  497, 1249,    1,    1,     0,     0}, // shop_coin_0024
    {7,  500, 1249,    1,    1,     0,     0}, // shop_coin_0025
    {7,  503, 1249,    1,    1,     0,     0}, // shop_coin_0026
    {4,  467,  406, 1407,  398,  -693,  -417}, // shop_draped_fabric
    {7,  507,  553,  585,  227,  -622,   108}, // shop_drawer_left
    {7,  846,  297,  598,  233,    18,   104}, // shop_drawer_right
    {7,  765,  991,  167,  144,   -82,   -73}, // shop_item_coin_puff_fx_0001
    {7, 1765,  553,  236,  209,  -119,  -110}, // shop_item_coin_puff_fx_0002
    {7,  735,    2,  312,  271,  -164,  -148}, // shop_item_coin_puff_fx_0003
    {7,    2,    2,  339,  293,  -172,  -156}, // shop_item_coin_puff_fx_0004
    {6, 1578, 1519,  355,  313,  -184,  -166}, // shop_item_coin_puff_fx_0005
    {6, 1203, 1519,  373,  327,  -194,  -173}, // shop_item_coin_puff_fx_0006
    {6,  811, 1519,  390,  334,  -196,  -174}, // shop_item_coin_puff_fx_0007
    {6,  414, 1519,  395,  345,  -203,  -180}, // shop_item_coin_puff_fx_0008
    {6,    2, 1519,  410,  359,  -207,  -186}, // shop_item_coin_puff_fx_0009
    {7,  305,  784,  417,  196,  -210,  -172}, // shop_item_coin_puff_fx_0010
    {7,   99,  784,  112,  205,   -58,  -108}, // shop_item_hp2_0001_dim
    {7, 1585,  297,  136,  230,   -70,  -120}, // shop_item_hp2_0001_glow
    {7, 1446,  297,  137,  231,   -70,  -120}, // shop_item_hp2_0002_glow
    {7, 1723,  297,  138,  230,   -70,  -119}, // shop_item_hp2_0003_glow
    {7,  149, 1157,   54,   82,   -26,   -40}, // shop_item_puff_fx_coin_a_0001
    {7,  478, 1157,   52,   79,   -23,   -41}, // shop_item_puff_fx_coin_a_0002
    {7,  345, 1157,   44,   80,   -22,   -42}, // shop_item_puff_fx_coin_a_0003
    {7,  391, 1157,   39,   80,   -20,   -43}, // shop_item_puff_fx_coin_a_0004
    {7,  205, 1157,   30,   82,   -17,   -42}, // shop_item_puff_fx_coin_a_0005
    {7,  590, 1157,   40,   78,   -19,   -41}, // shop_item_puff_fx_coin_a_0006
    {7,  432, 1157,   44,   80,   -24,   -44}, // shop_item_puff_fx_coin_a_0007
    {7,  632, 1157,   50,   78,   -26,   -42}, // shop_item_puff_fx_coin_a_0008
    {7,  237, 1157,   48,   82,   -23,   -42}, // shop_item_puff_fx_coin_b_0001
    {7,  532, 1157,   56,   79,   -29,   -42}, // shop_item_puff_fx_coin_b_0002
    {7,  684, 1157,   65,   68,   -35,   -34}, // shop_item_puff_fx_coin_b_0003
    {7,  857, 1157,   75,   48,   -40,   -24}, // shop_item_puff_fx_coin_b_0004
    {7,  357, 1249,   78,   24,   -41,   -13}, // shop_item_puff_fx_coin_b_0005
    {7,  934, 1157,   76,   48,   -40,   -25}, // shop_item_puff_fx_coin_b_0006
    {7,  751, 1157,   69,   68,   -36,   -34}, // shop_item_puff_fx_coin_b_0007
    {7,  287, 1157,   56,   81,   -29,   -41}, // shop_item_puff_fx_coin_b_0008
    {7,  608,  991,  155,  146,   -81,   -73}, // shop_item_sugarcube_0001_dim
    {7,  875,  784,  179,  168,   -92,   -85}, // shop_item_sugarcube_0001_glow
    {7, 1056,  784,  178,  168,   -91,   -85}, // shop_item_sugarcube_0002_glow
    {7, 1236,  784,  179,  168,   -92,   -85}, // shop_item_sugarcube_0003_glow
    {7,    2, 1157,  145,   90,   -75,   -42}, // shop_item_whetstone_0001_dim
    {7, 1777,  991,  169,  114,   -87,   -54}, // shop_item_whetstone_0001_glow
    {7, 1605,  991,  170,  115,   -88,   -55}, // shop_item_whetstone_0002_glow
    {7, 1434,  991,  169,  116,   -88,   -55}, // shop_item_whetstone_0003_glow
    {7, 1272, 1157,  115,   28,   -59,   -14}, // shop_shadow_a_0001
    {7, 1860, 1157,  112,   26,   -56,   -13}, // shop_shadow_a_0002
    {7, 1389, 1157,  115,   27,   -59,   -15}, // shop_shadow_a_0003
    {7,    2, 1249,  116,   26,   -57,   -14}, // shop_shadow_b_0001
    {7, 1506, 1157,  115,   27,   -57,   -14}, // shop_shadow_b_0002
    {7, 1623, 1157,  117,   27,   -58,   -15}, // shop_shadow_b_0003
    {7, 1742, 1157,  116,   27,   -57,   -14}, // shop_shadow_c_0001
    {7,  239, 1249,  116,   25,   -58,   -13}, // shop_shadow_c_0002
    {7,  120, 1249,  117,   26,   -59,   -14}, // shop_shadow_c_0003
    {3,    2,  415, 1405,  411,  -708,    -1}, // shop_table
    {2,    2,  419, 1326,  414,  -675,    55}, // shop_table_chalkboard
    {7, 1049,    2,  166,  269,   -81,  -128}, // shop_weapon_boomerang_0001_glow
    {7, 1217,    2,  164,  269,   -79,  -129}, // shop_weapon_boomerang_0002_glow
    {7, 1490,    2,  165,  267,   -80,  -129}, // shop_weapon_boomerang_0003_glow
    {7,  702,  297,  142,  244,   -68,  -117}, // shop_weapon_boomerang_dim
    {7, 1246,  553,  172,  221,   -83,   -78}, // shop_weapon_bounce_0001_glow
    {7, 1420,  553,  169,  221,   -82,   -78}, // shop_weapon_bounce_0002_glow
    {7, 1591,  553,  172,  221,   -83,   -78}, // shop_weapon_bounce_0003_glow
    {7,  724,  784,  149,  195,   -73,   -64}, // shop_weapon_bounce_dim
    {7, 1759,    2,  123,  255,   -64,  -113}, // shop_weapon_charge_0001_glow
    {7, 1884,    2,  124,  254,   -64,  -112}, // shop_weapon_charge_0002_glow
    {7,    2,  297,  154,  254,   -65,  -114}, // shop_weapon_charge_0003_glow
    {7,  123,  553,  104,  229,   -53,   -99}, // shop_weapon_charge_dim
    {7,  343,    2,  128,  293,   -57,  -149}, // shop_weapon_homing_0001_glow
    {7,  473,    2,  130,  293,   -60,  -149}, // shop_weapon_homing_0002_glow
    {7,  605,    2,  128,  293,   -58,  -149}, // shop_weapon_homing_0003_glow
    {7, 1383,    2,  105,  269,   -46,  -137}, // shop_weapon_homing_dim
    {7, 1657,    2,  100,  267,   -50,  -137}, // shop_weapon_homing_sold
    {7,  340,  297,  179,  250,   -89,  -101}, // shop_weapon_spread_0001_glow
    {7,  158,  297,  180,  251,   -90,  -101}, // shop_weapon_spread_0002_glow
    {7,  521,  297,  179,  250,   -89,  -101}, // shop_weapon_spread_0003_glow
    {7,  349,  553,  156,  228,   -78,   -91}, // shop_weapon_spread_dim
    {7, 1094,  553,  150,  223,   -75,   -87}, // shop_weapon_spread_sold
    {7, 1012, 1157,   20,   48,   -33,   -26}, // shopkeep_numbers_1
    {7, 1034, 1157,   28,   48,   -39,   -26}, // shopkeep_numbers_2
    {7, 1064, 1157,   26,   48,   -37,   -24}, // shopkeep_numbers_3
    {7, 1156, 1157,   32,   45,   -41,   -24}, // shopkeep_numbers_4
    {7, 1190, 1157,   28,   45,   -37,   -24}, // shopkeep_numbers_5
    {7, 1220, 1157,   28,   44,   -38,   -22}, // shopkeep_numbers_6
    {7, 1092, 1157,   32,   48,   -37,   -24}, // shopkeep_numbers_7
    {7, 1126, 1157,   28,   48,   -39,   -26}, // shopkeep_numbers_8
    {7,  822, 1157,   33,   53,   -44,   -24}, // shopkeep_numbers_9
};
#endif
