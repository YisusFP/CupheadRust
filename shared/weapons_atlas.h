#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_weapons_atlas.py (proyectiles de las 5 armas + carga del Charge).

const int WEAPONS_ATLAS_PAGES = 4;

enum WeaponAnim {
    WA_SPREAD_SMALL = 0,
    WA_SPREAD_LARGE = 1,
    WA_SPREAD_EX = 2,
    WA_CHARGE_SMALL = 3,
    WA_CHARGE_FULL = 4,
    WA_CHARGE_EX = 5,
    WA_CHARGE_FX = 6,
    WA_CHARGE_FX_FULL = 7,
    WA_HOMING = 8,
    WA_HOMING_EX = 9,
    WA_BOUNCER = 10,
    WA_BOUNCER_EX = 11,
    WA_BOOMERANG = 12,
    WA_BOOMERANG_EX = 13,
    WA_BOOMERANG_EX_DIE = 14,
    WA_CHARGE_ZAPS = 15,
    WA_CHARGE_ZAPS_FULL = 16,
    WA_MUZZLE_SPREAD = 17,
    WA_MUZZLE_HOMING = 18,
    WA_MUZZLE_BOUNCER = 19,
    WA_MUZZLE_CHARGE = 20,
    WA_MUZZLE_BOOMERANG = 21,
    WA_SPREAD_HIT = 22,
    WA_SPREAD_HIT_LARGE = 23,
    WA_SPREAD_DIST = 24,
    WA_SPREAD_DIST_LARGE = 25,
    WA_SPREAD_EX_DIE = 26,
    WA_CHARGE_DIE = 27,
    WA_CHARGE_DIE_FULL = 28,
    WA_HOMING_DIE = 29,
    WA_HOMING_EX_DIE = 30,
    WA_BOUNCER_DIE = 31,
    WA_BOUNCER_EX_EXPLODE = 32,
    WA_BOOMERANG_DIE = 33,
    WA_HUD_PEASHOT = 34,
    WA_HUD_SPREAD = 35,
    WA_HUD_HOMING = 36,
    WA_HUD_BOUNCER = 37,
    WA_HUD_CHARGE = 38,
    WA_HUD_BOOMERANG = 39,
    WA_COUNT = 40
};

static const SpriteFrame WEAPONS_FRAMES[253] = {
    { 1,  779, 2020,  55,  26,  -23,  -11 }, // spread_small_idle_0001
    { 1,  836, 2020,  54,  26,  -23,  -11 }, // spread_small_idle_0002
    { 1,  948, 2020,  54,  25,  -23,  -11 }, // spread_small_idle_0003
    { 1,  892, 2020,  54,  26,  -23,  -11 }, // spread_small_idle_0004
    { 3,  327,  987,  63,  59,  -20,  -28 }, // spread_large_idle_0001
    { 3,  375,  725,  61,  54,  -21,  -27 }, // spread_large_idle_0002
    { 3,  321, 1143,  64,  51,  -19,  -25 }, // spread_large_idle_0003
    { 3,  372,  812,  62,  53,  -21,  -26 }, // spread_large_idle_0004
    { 1,    2, 1503, 154, 127,  -50,  -60 }, // spread_ex_idle_0001
    { 1, 1136, 1512, 154, 115,  -52,  -58 }, // spread_ex_idle_0002
    { 1,  158, 1503, 153, 105,  -49,  -55 }, // spread_ex_idle_0003
    { 2, 1824,  906, 151, 108,  -50,  -50 }, // spread_ex_idle_0004
    { 0, 1923, 1271, 114,  61,  -71,  -29 }, // weapon_charge_loop_0001
    { 2, 1149, 1984, 129,  62,  -84,  -30 }, // weapon_charge_loop_0002
    { 2,  399, 1648, 126,  59,  -84,  -32 }, // weapon_charge_loop_0003
    { 2,  268, 1648, 129,  59,  -82,  -29 }, // weapon_charge_loop_0004
    { 2,    2, 1986, 126,  59,  -84,  -29 }, // weapon_charge_loop_0005
    { 0, 1923, 1212, 115,  57,  -70,  -28 }, // weapon_charge_loop_0006
    { 2,  246, 1986, 112,  58,  -67,  -29 }, // weapon_charge_loop_0007
    { 2,  130, 1986, 114,  57,  -69,  -29 }, // weapon_charge_loop_0008
    { 2,  627, 1214, 279, 141, -143,  -71 }, // weapon_charge_large_loop_0001
    { 2, 1112, 1037, 295, 140, -162,  -72 }, // weapon_charge_large_loop_0002
    { 2,  617, 1357, 265, 146, -128,  -78 }, // weapon_charge_large_loop_0003
    { 2, 1409, 1174, 292, 144, -156,  -74 }, // weapon_charge_large_loop_0004
    { 2,  339, 1085, 286, 140, -147,  -67 }, // weapon_charge_large_loop_0005
    { 2, 1551, 1449, 263, 134, -129,  -68 }, // weapon_charge_large_loop_0006
    { 2,  713, 1071, 289, 141, -153,  -70 }, // weapon_charge_large_loop_0007
    { 2, 1418, 1032, 296, 140, -160,  -70 }, // weapon_charge_large_loop_0008
    { 2, 1284, 1320, 265, 139, -132,  -70 }, // weapon_charge_large_loop_0009
    { 2, 1703, 1303, 289, 144, -152,  -71 }, // weapon_charge_large_loop_0010
    { 0, 1495, 1893, 315, 139, -177,  -70 }, // weapon_charge_large_loop_0011
    { 2,  268, 1507, 252, 139, -116,  -71 }, // weapon_charge_large_loop_0012
    { 1,  389,  653, 298, 321, -159, -174 }, // weapons_charge_EX_0001
    { 1, 1380, 1190, 438, 442, -234, -226 }, // weapons_charge_EX_0002
    { 0, 1531,  497, 466, 471, -241, -240 }, // weapons_charge_EX_0003
    { 0, 1531,    2, 488, 493, -247, -255 }, // weapons_charge_EX_0004
    { 0, 1495, 1354, 524, 537, -271, -278 }, // weapons_charge_EX_0005
    { 1, 1410,  607, 578, 581, -297, -299 }, // weapons_charge_EX_0006
    { 1, 1410,    2, 610, 603, -306, -310 }, // weapons_charge_EX_0007
    { 1,  712,  650, 666, 622, -336, -320 }, // weapons_charge_EX_0008
    { 1,    2,    2, 708, 649, -359, -331 }, // weapons_charge_EX_0009
    { 0,    2,  689, 734, 654, -367, -335 }, // weapons_charge_EX_0010
    { 0,  771,    2, 758, 669, -378, -338 }, // weapons_charge_EX_0011
    { 0,  751, 1354, 742, 676, -376, -341 }, // weapons_charge_EX_0012
    { 0,  771,  673, 754, 679, -382, -342 }, // weapons_charge_EX_0013
    { 0,    2, 1354, 747, 684, -376, -343 }, // weapons_charge_EX_0014
    { 0,    2,    2, 767, 685, -387, -342 }, // weapons_charge_EX_0015
    { 1,  712,    2, 696, 646, -381, -314 }, // weapons_charge_EX_0016
    { 3,  279, 1456,  68,  72,  -36,  -38 }, // weapon_charge_level1_0001
    { 1, 1990,  894,  56,  59,  -28,  -30 }, // weapon_charge_level1_0002
    { 1, 1990, 1010,  50,  52,  -25,  -26 }, // weapon_charge_level1_0003
    { 1, 1990,  955,  54,  53,  -27,  -27 }, // weapon_charge_level1_0004
    { 1, 1990, 1064,  48,  48,  -22,  -23 }, // weapon_charge_level1_0005
    { 0, 1999,  853,  45,  43,  -22,  -22 }, // weapon_charge_level1_0006
    { 2,  627, 1085,  81,  85,  -42,  -44 }, // weapon_charge_level2_0001
    { 3,  284,  812,  86,  82,  -46,  -42 }, // weapon_charge_level2_0002
    { 2,  908, 1214,  92,  90,  -49,  -46 }, // weapon_charge_level2_0003
    { 3,    2, 1923, 103, 101,  -55,  -51 }, // weapon_charge_level2_0004
    { 3,    2, 1387, 111, 107,  -56,  -54 }, // weapon_charge_level2_0005
    { 2,  884, 1357, 114, 111,  -57,  -58 }, // weapon_charge_level2_0006
    { 1,  313, 1584,  49,  47,  -25,  -24 }, // weapon_homing_0001
    { 0, 1999,  497,  44,  51,  -23,  -25 }, // weapon_homing_0002
    { 0, 1999,  602,  41,  50,  -21,  -26 }, // weapon_homing_0003
    { 0, 1999,  755,  42,  47,  -23,  -24 }, // weapon_homing_0004
    { 0, 1999,  706,  45,  47,  -23,  -23 }, // weapon_homing_0005
    { 0, 1999,  804,  40,  47,  -22,  -23 }, // weapon_homing_0006
    { 0, 1999,  654,  36,  50,  -19,  -24 }, // weapon_homing_0007
    { 0, 1999,  550,  42,  50,  -24,  -26 }, // weapon_homing_0008
    { 2, 1418,  913,  77,  80,  -39,  -41 }, // weapon_homing_ex_0001
    { 1,  313, 1503,  60,  79,  -32,  -39 }, // weapon_homing_ex_0002
    { 0, 1977, 1975,  57,  70,  -30,  -35 }, // weapon_homing_ex_0003
    { 0, 1977, 1893,  68,  80,  -34,  -41 }, // weapon_homing_ex_0004
    { 2, 1418,  830,  74,  81,  -38,  -41 }, // weapon_homing_ex_0005
    { 2, 1217, 1463,  59,  79,  -32,  -41 }, // weapon_homing_ex_0006
    { 1, 1990,  607,  54,  78,  -29,  -38 }, // weapon_homing_ex_0007
    { 3,  217, 1456,  60,  74,  -29,  -37 }, // weapon_homing_ex_0008
    { 1, 1990,  757,  56,  67,  -29,  -32 }, // weapon_lobber_loop_0000
    { 3,  321, 1077,  58,  64,  -31,  -31 }, // weapon_lobber_loop_0001
    { 3,  376, 1196,  63,  61,  -33,  -30 }, // weapon_lobber_loop_0002
    { 3,  350, 1598,  66,  57,  -35,  -27 }, // weapon_lobber_loop_0003
    { 3,  280, 1600,  68,  56,  -35,  -27 }, // weapon_lobber_loop_0004
    { 3,  291, 1658,  66,  62,  -34,  -30 }, // weapon_lobber_loop_0005
    { 3,  349, 1414,  59,  66,  -30,  -32 }, // weapon_lobber_loop_0006
    { 3,  315, 1207,  59,  65,  -30,  -31 }, // weapon_lobber_loop_0007
    { 3,  315, 1274,  64,  62,  -33,  -30 }, // weapon_lobber_loop_0008
    { 3,  313, 1354,  69,  58,  -35,  -28 }, // weapon_lobber_loop_0009
    { 2, 1747, 1585,  67,  58,  -35,  -28 }, // weapon_lobber_loop_0010
    { 1, 1941, 1591, 101, 111,  -53,  -58 }, // weapon_lobber_EX_loop_0001
    { 1, 1941, 1704, 103, 110,  -55,  -58 }, // weapon_lobber_EX_loop_0002
    { 3,    2, 1601, 109, 107,  -59,  -56 }, // weapon_lobber_EX_loop_0003
    { 2, 1922, 1792, 112, 102,  -60,  -54 }, // weapon_lobber_EX_loop_0004
    { 2, 1762, 1945, 114,  99,  -60,  -52 }, // weapon_lobber_EX_loop_0005
    { 2, 1284, 1179, 112, 104,  -60,  -56 }, // weapon_lobber_EX_loop_0006
    { 3,    2, 1276, 111, 109,  -59,  -58 }, // weapon_lobber_EX_loop_0007
    { 1, 1941, 1816, 104, 109,  -56,  -58 }, // weapon_lobber_EX_loop_0008
    { 2, 1875,  658, 109,  61,  -52,  -30 }, // roundabout_loopA_0001
    { 3,  113, 1601, 101,  59,  -53,  -28 }, // roundabout_loopA_0002
    { 3,  114, 1496, 101,  58,  -48,  -29 }, // roundabout_loopA_0003
    { 2,  629, 1962, 103,  54,  -51,  -24 }, // roundabout_loopA_0004
    { 2,  522, 1962, 105,  84,  -50,  -53 }, // roundabout_loopA_0005
    { 3,  135, 1050,  99,  61,  -48,  -30 }, // roundabout_loopA_0006
    { 2,  360, 1970, 103,  58,  -53,  -26 }, // roundabout_loopA_0007
    { 2,  881, 1986, 110,  54,  -59,  -21 }, // roundabout_loopA_0008
    { 2,  826, 1687, 104,  53,  -52,  -25 }, // roundabout_loopA_0009
    { 2,  993, 1986, 107,  57,  -56,  -27 }, // roundabout_loopA_0010
    { 3,    2,  906, 149, 142,  -78,  -70 }, // weapon_roundabout_EX_loop_0001
    { 3,    2,  315, 155, 151,  -83,  -77 }, // weapon_roundabout_EX_loop_0002
    { 3,    2,  157, 149, 156,  -79,  -75 }, // weapon_roundabout_EX_loop_0003
    { 2, 1149, 1822, 147, 160,  -76,  -80 }, // weapon_roundabout_EX_loop_0004
    { 3,  161,    2, 150, 152,  -80,  -77 }, // weapon_roundabout_EX_loop_0005
    { 2, 1877,    2, 151, 187,  -81, -112 }, // weapon_roundabout_EX_loop_0006
    { 2, 1747, 1651, 159, 145,  -81,  -72 }, // weapon_roundabout_EX_loop_0007
    { 2, 1762, 1798, 158, 145,  -85,  -74 }, // weapon_roundabout_EX_loop_0008
    { 2, 1875,  513, 162, 143,  -89,  -72 }, // weapon_roundabout_EX_loop_0009
    { 0, 1812, 1893, 163, 135,  -85,  -68 }, // weapon_roundabout_EX_loop_0010
    { 2, 1440, 1858, 160, 138,  -87,  -70 }, // weapon_roundabout_EX_loop_0011
    { 3,  153,  157, 154, 145,  -82,  -72 }, // weapon_roundabout_EX_loop_0012
    { 2,  769, 1760, 197, 195,  -98,  -97 }, // weapon_roundabout_EX_death_0001
    { 1, 1820, 1190, 216, 215, -106, -105 }, // weapon_roundabout_EX_death_0002
    { 1, 1136, 1274, 231, 236, -113, -116 }, // weapon_roundabout_EX_death_0003
    { 2,  522, 1710, 245, 250, -122, -121 }, // weapon_roundabout_EX_death_0004
    { 2,  264, 1710, 256, 258, -127, -124 }, // weapon_roundabout_EX_death_0005
    { 2,    2, 1402, 264, 266, -129, -128 }, // weapon_roundabout_EX_death_0006
    { 2,  339, 1227, 276, 278, -136, -133 }, // weapon_roundabout_EX_death_0007
    { 2, 1004, 1179, 278, 282, -136, -136 }, // weapon_roundabout_EX_death_0008
    { 2, 1922, 1896, 111, 111,  -53,  -53 }, // weapon_charge_level1_zaps_0001
    { 3,    2, 1710, 107, 106,  -52,  -51 }, // weapon_charge_level1_zaps_0002
    { 3,  107, 1917, 100, 100,  -49,  -48 }, // weapon_charge_level1_zaps_0003
    { 2,  522, 1507,  91,  93,  -45,  -44 }, // weapon_charge_level1_zaps_0004
    { 3,  214, 1662,  75,  73,  -37,  -36 }, // weapon_charge_level1_zaps_0005
    { 3,  137,  754, 145, 145,  -70,  -69 }, // weapon_charge_level2_zaps_0001
    { 3,  156,  468, 139, 137,  -68,  -66 }, // weapon_charge_level2_zaps_0002
    { 3,  313,    2, 131, 131,  -65,  -63 }, // weapon_charge_level2_zaps_0003
    { 0, 1923,  970, 122, 118,  -59,  -58 }, // weapon_charge_level2_zaps_0004
    { 3,  115, 1276, 100,  94,  -50,  -46 }, // weapon_charge_level2_zaps_0005
    { 3,  214, 1737,  57,  70,  -32,  -28 }, // weapon_spread_spark_0001
    { 2, 1217, 1544,  64,  77,  -35,  -39 }, // weapon_spread_spark_0002
    { 3,  236,  987,  89,  88,  -55,  -40 }, // weapon_spread_spark_0003
    { 2, 1602, 1949, 102,  97,  -48,  -49 }, // weapon_spread_spark_0004
    { 2,  268, 1402,  69,  77,  -39,  -32 }, // weapon_homing_spark_0001
    { 2, 1418,  742,  76,  86,  -40,  -41 }, // weapon_homing_spark_0002
    { 3,  217, 1258,  96,  94,  -54,  -42 }, // weapon_homing_spark_0003
    { 3,    2, 1496, 110, 103,  -53,  -52 }, // weapon_homing_spark_0004
    { 1, 1990,  687,  56,  68,  -32,  -29 }, // weapon_lobber_spark_0001
    { 2, 1217, 1623,  62,  75,  -33,  -37 }, // weapon_lobber_spark_0002
    { 3,  153,  901,  92,  84,  -55,  -38 }, // weapon_lobber_spark_0003
    { 3,  129, 1161,  99,  95,  -47,  -49 }, // weapon_lobber_spark_0004
    { 3,  280, 1530,  57,  68,  -33,  -29 }, // weapon_charge_spark_0001
    { 2, 1977,  906,  62,  75,  -33,  -36 }, // weapon_charge_spark_0002
    { 3,  247,  901,  89,  84,  -55,  -38 }, // weapon_charge_spark_0003
    { 3,  106, 1818, 101,  97,  -48,  -49 }, // weapon_charge_spark_0004
    { 1, 1990,  826,  56,  66,  -32,  -27 }, // weapon_roundabout_spark_0001
    { 3,  216, 1556,  62,  75,  -33,  -37 }, // weapon_roundabout_spark_0002
    { 2,  527, 1602,  88,  84,  -55,  -38 }, // weapon_roundabout_spark_0003
    { 3,  111, 1710, 101,  97,  -47,  -49 }, // weapon_roundabout_spark_0004
    { 3,  209, 1809,  77,  63,  -28,  -32 }, // spread_small_hit_0001
    { 3,  284,  729,  89,  81,  -33,  -44 }, // spread_small_hit_0002
    { 2, 1986,  658,  57,  55,  -16,  -27 }, // spread_small_hit_0003
    { 3,  338,  896,  62,  60,  -19,  -29 }, // spread_small_hit_0004
    { 3,  339, 1530,  66,  66,  -21,  -33 }, // spread_small_hit_0005
    { 3,  273, 1737,  69,  68,  -23,  -34 }, // spread_small_hit_0006
    { 3,    2, 1818, 102, 103,  -46,  -49 }, // spread_large_hit_0001
    { 3,    2, 1050, 131, 109,  -61,  -51 }, // spread_large_hit_0002
    { 2, 1551, 1320, 145, 125,  -69,  -58 }, // spread_large_hit_0003
    { 3,  159,  304, 139, 131,  -65,  -61 }, // spread_large_hit_0004
    { 3,  230, 1113,  89,  92,  -36,  -46 }, // spread_large_hit_0005
    { 3,  115, 1372,  97,  95,  -40,  -47 }, // spread_large_hit_0006
    { 1, 1820, 1591,  57,  41,  -22,  -20 }, // spread_small_death_0001
    { 3,  153,  987,  70,  60,  -25,  -30 }, // spread_small_death_0002
    { 2,  932, 1687,  77,  70,  -29,  -36 }, // spread_small_death_0003
    { 3,  299,  645,  81,  78,  -31,  -40 }, // spread_small_death_0004
    { 3,  299,  570,  83,  73,  -38,  -37 }, // spread_large_death_0001
    { 3,  214, 1372,  97,  82,  -46,  -42 }, // spread_large_death_0002
    { 2, 1460, 1760, 106,  87,  -50,  -45 }, // spread_large_death_0003
    { 2,  769, 1957, 110,  89,  -53,  -46 }, // spread_large_death_0004
    { 3,  300,  304, 134, 131,  -30,  -64 }, // spread_ex_death_0001
    { 2, 1816, 1449, 196, 200,  -47,  -98 }, // spread_ex_death_0002
    { 2, 1284, 1461, 261, 247,  -85, -112 }, // spread_ex_death_0003
    { 1,  389,  976, 314, 293, -113, -137 }, // spread_ex_death_0004
    { 2,    2,  756, 336, 318, -124, -151 }, // spread_ex_death_0005
    { 2,  762,  738, 348, 331, -129, -156 }, // spread_ex_death_0006
    { 3,    2,    2, 157, 153,  -37,  -71 }, // spread_ex_death_0007
    { 0, 1923, 1090, 119, 120,  -55,  -65 }, // weapon_charge_death_0001
    { 3,  297,  437, 135, 131,  -63,  -73 }, // weapon_charge_death_0002
    { 2, 1602, 1798, 158, 149,  -77,  -78 }, // weapon_charge_death_0003
    { 2, 1877,  191, 168, 163,  -83,  -81 }, // weapon_charge_death_0004
    { 2, 1023, 1637, 186, 183,  -95,  -90 }, // weapon_charge_death_0005
    { 2,  826, 1505, 195, 180, -105,  -80 }, // weapon_charge_death_0006
    { 2,    2, 1710, 260, 240, -133, -119 }, // weapon_charge_large_death_0001
    { 2, 1716, 1032, 292, 269, -148, -134 }, // weapon_charge_large_death_0002
    { 2, 1499,  723, 323, 307, -163, -155 }, // weapon_charge_large_death_0003
    { 2,  372,  752, 339, 331, -172, -169 }, // weapon_charge_large_death_0004
    { 2, 1145,  378, 352, 362, -179, -177 }, // weapon_charge_large_death_0005
    { 2, 1145,    2, 361, 374, -183, -181 }, // weapon_charge_large_death_0006
    { 1,    2, 1634, 377, 402, -199, -194 }, // weapon_charge_large_death_0007
    { 1,    2, 1082, 377, 419, -193, -203 }, // weapon_charge_large_death_0008
    { 1,    2,  653, 385, 427, -203, -207 }, // weapon_charge_large_death_0009
    { 2,    2,  380, 368, 374, -191, -187 }, // weapon_charge_large_death_0010
    { 2,  384,  373, 376, 377, -199, -188 }, // weapon_charge_large_death_0011
    { 1,  760, 1274, 374, 338, -194, -188 }, // weapon_charge_large_death_0012
    { 1,  381, 1274, 377, 339, -196, -189 }, // weapon_charge_large_death_0013
    { 3,  407, 1482,  63,  65,  -32,  -29 }, // weapon_homing_death_0001
    { 2, 1211, 1710,  85,  93,  -42,  -47 }, // weapon_homing_death_0002
    { 1, 1292, 1512,  85,  98,  -43,  -47 }, // weapon_homing_death_0003
    { 1, 1941, 1927,  89, 107,  -45,  -54 }, // weapon_homing_death_0004
    { 2, 1004, 1071,  95, 106,  -48,  -48 }, // weapon_homing_ex_death_0001
    { 2, 1908, 1651, 127, 139,  -62,  -64 }, // weapon_homing_ex_death_0002
    { 3,    2,  754, 133, 150,  -69,  -76 }, // weapon_homing_ex_death_0003
    { 2, 1298, 1858, 140, 160,  -72,  -78 }, // weapon_homing_ex_death_0004
    { 3,  155,  611, 142, 116,  -82,  -57 }, // weapon_lobber_death_0001
    { 2,  968, 1822, 179, 162,  -98,  -80 }, // weapon_lobber_death_0002
    { 2, 1023, 1463, 192, 172, -100,  -90 }, // weapon_lobber_death_0003
    { 2, 1824,  723, 205, 181, -111,  -91 }, // weapon_lobber_death_0004
    { 1, 1820, 1407, 216, 182, -117,  -94 }, // weapon_lobber_death_0005
    { 2, 1547, 1585, 198, 173, -114,  -90 }, // weapon_lobber_death_0006
    { 2,  617, 1505, 207, 202, -110, -106 }, // weapon_lobber_EX_death_0001
    { 2, 1112,  742, 304, 293, -152, -153 }, // weapon_lobber_EX_death_0002
    { 2,    2, 1076, 335, 324, -171, -168 }, // weapon_lobber_EX_death_0003
    { 2,  762,  383, 357, 353, -181, -182 }, // weapon_lobber_EX_death_0004
    { 2, 1508,  366, 365, 355, -185, -184 }, // weapon_lobber_EX_death_0005
    { 2, 1508,    2, 367, 362, -184, -188 }, // weapon_lobber_EX_death_0006
    { 2,  384,    2, 380, 369, -193, -193 }, // weapon_lobber_EX_death_0007
    { 1, 1556, 1634, 383, 374, -193, -193 }, // weapon_lobber_EX_death_0008
    { 2,    2,    2, 380, 376, -197, -195 }, // weapon_lobber_EX_death_0009
    { 2,  766,    2, 377, 379, -197, -195 }, // weapon_lobber_EX_death_0010
    { 1,  779, 1634, 388, 384, -202, -197 }, // weapon_lobber_EX_death_0011
    { 1, 1169, 1634, 385, 387, -199, -201 }, // weapon_lobber_EX_death_0012
    { 1,  381, 1634, 396, 387, -208, -199 }, // weapon_lobber_EX_death_0013
    { 0, 1527,  970, 394, 377, -205, -201 }, // weapon_lobber_EX_death_0014
    { 3,    2, 1161, 125, 113,  -65,  -57 }, // roundabout_death_0001
    { 3,  309,  156, 134, 131,  -68,  -65 }, // roundabout_death_0002
    { 3,    2,  468, 152, 141,  -81,  -70 }, // roundabout_death_0003
    { 3,    2,  611, 151, 141,  -76,  -66 }, // roundabout_death_0004
    { 2, 1298, 1710, 160, 146,  -83,  -72 }, // roundabout_death_0005
    { 2, 1877,  356, 165, 155,  -83,  -80 }, // roundabout_death_0006
    { 0, 2045,    2,   1,   1,    0,    0 }, // equip_icon_weapon_peashot_0001
    { 0, 2045,    5,   1,   1,    0,    0 }, // equip_icon_weapon_peashot_0002
    { 0, 2045,    8,   1,   1,    0,    0 }, // equip_icon_weapon_peashot_0003
    { 0, 2045,   11,   1,   1,    0,    0 }, // equip_icon_weapon_spread_0001
    { 0, 2045,   14,   1,   1,    0,    0 }, // equip_icon_weapon_spread_0002
    { 0, 2045,   17,   1,   1,    0,    0 }, // equip_icon_weapon_spread_0003
    { 0, 2045,   20,   1,   1,    0,    0 }, // equip_icon_weapon_homing_0001
    { 0, 2045,   23,   1,   1,    0,    0 }, // equip_icon_weapon_homing_0002
    { 0, 2045,   26,   1,   1,    0,    0 }, // equip_icon_weapon_homing_0003
    { 0, 2045,   29,   1,   1,    0,    0 }, // equip_icon_weapon_bouncer_0001
    { 0, 2045,   32,   1,   1,    0,    0 }, // equip_icon_weapon_bouncer_0002
    { 0, 2045,   35,   1,   1,    0,    0 }, // equip_icon_weapon_bouncer_0003
    { 0, 2045,   38,   1,   1,    0,    0 }, // equip_icon_weapon_charge_0001
    { 0, 2045,   41,   1,   1,    0,    0 }, // equip_icon_weapon_charge_0002
    { 0, 2045,   44,   1,   1,    0,    0 }, // equip_icon_weapon_charge_0003
    { 0, 2045,   47,   1,   1,    0,    0 }, // equip_icon_weapon_boomerang_0001
    { 0, 2045,   50,   1,   1,    0,    0 }, // equip_icon_weapon_boomerang_0002
    { 0, 2045,   53,   1,   1,    0,    0 }, // equip_icon_weapon_boomerang_0003
};

static const SpriteAnimDef WEAPONS_ANIMS[WA_COUNT] = {
    { 0, 4, 24.0f, true }, // SPREAD_SMALL
    { 4, 4, 24.0f, true }, // SPREAD_LARGE
    { 8, 4, 24.0f, true }, // SPREAD_EX
    { 12, 8, 24.0f, true }, // CHARGE_SMALL
    { 20, 12, 24.0f, true }, // CHARGE_FULL
    { 32, 16, 24.0f, false }, // CHARGE_EX
    { 48, 6, 24.0f, true }, // CHARGE_FX
    { 54, 6, 24.0f, true }, // CHARGE_FX_FULL
    { 60, 8, 24.0f, true }, // HOMING
    { 68, 8, 24.0f, true }, // HOMING_EX
    { 76, 11, 24.0f, true }, // BOUNCER
    { 87, 8, 24.0f, true }, // BOUNCER_EX
    { 95, 10, 24.0f, true }, // BOOMERANG
    { 105, 12, 24.0f, true }, // BOOMERANG_EX
    { 117, 8, 24.0f, false }, // BOOMERANG_EX_DIE
    { 125, 5, 24.0f, true }, // CHARGE_ZAPS
    { 130, 5, 24.0f, true }, // CHARGE_ZAPS_FULL
    { 135, 4, 20.0f, false }, // MUZZLE_SPREAD
    { 139, 4, 10.7f, false }, // MUZZLE_HOMING
    { 143, 4, 8.9f, false }, // MUZZLE_BOUNCER
    { 147, 4, 20.0f, false }, // MUZZLE_CHARGE
    { 151, 4, 20.0f, false }, // MUZZLE_BOOMERANG
    { 155, 6, 24.0f, false }, // SPREAD_HIT
    { 161, 6, 24.0f, false }, // SPREAD_HIT_LARGE
    { 167, 4, 8.7f, false }, // SPREAD_DIST
    { 171, 4, 8.7f, false }, // SPREAD_DIST_LARGE
    { 175, 7, 24.0f, false }, // SPREAD_EX_DIE
    { 182, 6, 20.5f, false }, // CHARGE_DIE
    { 188, 13, 22.3f, false }, // CHARGE_DIE_FULL
    { 201, 4, 12.0f, false }, // HOMING_DIE
    { 205, 4, 10.7f, false }, // HOMING_EX_DIE
    { 209, 6, 14.4f, false }, // BOUNCER_DIE
    { 215, 14, 17.7f, false }, // BOUNCER_EX_EXPLODE
    { 229, 6, 20.5f, false }, // BOOMERANG_DIE
    { 235, 3, 12.0f, true }, // HUD_PEASHOT
    { 238, 3, 12.0f, true }, // HUD_SPREAD
    { 241, 3, 12.0f, true }, // HUD_HOMING
    { 244, 3, 12.0f, true }, // HUD_BOUNCER
    { 247, 3, 12.0f, true }, // HUD_CHARGE
    { 250, 3, 12.0f, true }, // HUD_BOOMERANG
};
