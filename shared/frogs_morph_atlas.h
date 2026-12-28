#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int FROGS_MORPH_ATLAS_PAGES = 11;

enum FrogsMorphAnim {
    FM_OPEN = 0,
    FM_START_LOOP = 1,
    FM_IDLE = 2,
    FM_ARM_DOWN = 3,
    FM_ARM_DOWN_LOOP = 4,
    FM_ARM_UP = 5,
    FM_ATTACK_START = 6,
    FM_ATTACK_LOOP = 7,
    FM_ATTACK_END = 8,
    FM_MOUTH_SHOOT = 9,
    FM_DEATH_TRANSITION = 10,
    FM_DEATH = 11,
    FM_DUST = 12,
    SLOT_COIN = 13,
    SLOT_BISON_IDLE = 14,
    SLOT_BISON_SMALL = 15,
    SLOT_BISON_LARGE = 16,
    SLOT_BISON_LARGE_LOOP = 17,
    SLOT_TIGER_IDLE = 18,
    SLOT_SNAKE_IDLE = 19,
    SLOT_TIGER_BULLET = 20,
    SLOT_TIGER_BULLET_FX = 21,
    SLOT_TIGER_TOP = 22,
    SLOT_BISON_TOP = 23,
    FM_ATTACK_TOP = 24,
    FM_DUST_BACK = 25,
    FROGS_MORPH_ANIM_COUNT = 26
};

CH_RODATA SpriteAnimDef FROGS_MORPH_ANIMS[FROGS_MORPH_ANIM_COUNT] = {
    {   0,   5, 24.0f, true  }, // FM_OPEN
    {   5,   1, 24.0f, true  }, // FM_START_LOOP
    {   6,   3, 24.0f, true  }, // FM_IDLE
    {   9,  11, 24.0f, true  }, // FM_ARM_DOWN
    {  20,   3, 24.0f, true  }, // FM_ARM_DOWN_LOOP
    {  23,  10, 24.0f, true  }, // FM_ARM_UP
    {  33,   7, 24.0f, true  }, // FM_ATTACK_START
    {  40,   6, 24.0f, true  }, // FM_ATTACK_LOOP
    {  46,   7, 24.0f, true  }, // FM_ATTACK_END
    {  53,   6, 24.0f, true  }, // FM_MOUTH_SHOOT
    {  59,   3, 24.0f, true  }, // FM_DEATH_TRANSITION
    {  62,   5, 24.0f, true  }, // FM_DEATH
    {  67,  13, 24.0f, true  }, // FM_DUST
    {  80,   4, 24.0f, true  }, // SLOT_COIN
    {  84,  10, 24.0f, true  }, // SLOT_BISON_IDLE
    {  94,   6, 24.0f, true  }, // SLOT_BISON_SMALL
    { 100,   4, 24.0f, true  }, // SLOT_BISON_LARGE
    { 104,   6, 24.0f, true  }, // SLOT_BISON_LARGE_LOOP
    { 110,  10, 24.0f, true  }, // SLOT_TIGER_IDLE
    { 120,  10, 24.0f, true  }, // SLOT_SNAKE_IDLE
    { 130,   3, 24.0f, true  }, // SLOT_TIGER_BULLET
    { 133,   7, 24.0f, true  }, // SLOT_TIGER_BULLET_FX
    { 140,  10, 24.0f, true  }, // SLOT_TIGER_TOP
    { 150,  10, 24.0f, true  }, // SLOT_BISON_TOP
    { 160,   6, 24.0f, true  }, // FM_ATTACK_TOP
    { 166,  13, 24.0f, true  }, // FM_DUST_BACK
};

#ifndef __PSP__
CH_RODATA SpriteFrame FROGS_MORPH_FRAMES[179] = {
    { 7,  759,    2, 653, 760,  -504,  -723 }, // tallfrog_slotman_initial_open_0001
    { 7, 1352,  764, 653, 760,  -506,  -723 }, // tallfrog_slotman_initial_open_0002
    { 9,  657,    2, 653, 756,  -505,  -719 }, // tallfrog_slotman_initial_open_0003
    { 8,    2,    2, 653, 760,  -504,  -723 }, // tallfrog_slotman_initial_open_0004
    { 8,    2,  764, 653, 760,  -506,  -723 }, // tallfrog_slotman_initial_open_0005
    { 7,  759,    2, 653, 760,  -504,  -723 }, // tallfrog_slotman_initial_open_0001
    { 8,  657,    2, 653, 760,  -506,  -723 }, // tallfrog_slotman_idle_0001
    { 8, 1312,    2, 653, 760,  -509,  -723 }, // tallfrog_slotman_idle_0002
    { 9,  705,  760, 652, 756,  -506,  -719 }, // tallfrog_slotman_idle_0003
    { 7,  682,  764, 668, 760,  -520,  -723 }, // tallfrog_slotman_arm_move_0001
    { 7,    2,  764, 678, 760,  -532,  -723 }, // tallfrog_slotman_arm_move_0002
    { 9,    2,  764, 701, 756,  -553,  -719 }, // tallfrog_slotman_arm_move_0003
    { 7,    2,    2, 755, 760,  -606,  -723 }, // tallfrog_slotman_arm_move_0004
    { 5,    2,    2, 790, 760,  -644,  -723 }, // tallfrog_slotman_arm_move_0005
    { 3,    2,  764, 829, 756,  -681,  -719 }, // tallfrog_slotman_arm_move_0006
    { 3,  866,    2, 854, 760,  -705,  -723 }, // tallfrog_slotman_arm_move_0007
    { 3,    2,    2, 862, 760,  -716,  -723 }, // tallfrog_slotman_arm_move_0008
    { 2,  887,  764, 878, 756,  -730,  -719 }, // tallfrog_slotman_arm_move_0009
    { 2,  902,    2, 884, 760,  -735,  -723 }, // tallfrog_slotman_arm_move_0010
    { 2,    2,  764, 883, 760,  -737,  -723 }, // tallfrog_slotman_arm_move_0011
    { 0, 1099,    2, 901, 760,  -752,  -723 }, // tallfrog_slotman_arm_loop_0001
    { 2,    2,    2, 898, 760,  -752,  -723 }, // tallfrog_slotman_arm_loop_0002
    { 0, 1089,  764, 900, 756,  -752,  -719 }, // tallfrog_slotman_arm_loop_0003
    { 2,  902,    2, 884, 760,  -735,  -723 }, // tallfrog_slotman_arm_move_0010
    { 3,  866,    2, 854, 760,  -705,  -723 }, // tallfrog_slotman_arm_move_0007
    { 5,    2,    2, 790, 760,  -644,  -723 }, // tallfrog_slotman_arm_move_0005
    { 9,    2,  764, 701, 756,  -553,  -719 }, // tallfrog_slotman_arm_move_0003
    { 7,    2,  764, 678, 760,  -532,  -723 }, // tallfrog_slotman_arm_move_0002
    { 7,  682,  764, 668, 760,  -520,  -723 }, // tallfrog_slotman_arm_move_0001
    { 7,    2,  764, 678, 760,  -532,  -723 }, // tallfrog_slotman_arm_move_0002
    { 9,    2,  764, 701, 756,  -553,  -719 }, // tallfrog_slotman_arm_move_0003
    { 7,    2,  764, 678, 760,  -532,  -723 }, // tallfrog_slotman_arm_move_0002
    { 7,  682,  764, 668, 760,  -520,  -723 }, // tallfrog_slotman_arm_move_0001
    { 8,  657,  764, 653, 760,  -504,  -723 }, // tallfrog_slotman_attack_transition_0001
    { 8, 1312,  764, 653, 760,  -506,  -723 }, // tallfrog_slotman_attack_transition_0002
    { 9, 1312,    2, 653, 756,  -505,  -719 }, // tallfrog_slotman_attack_transition_0003
    { 9,    2,    2, 653, 760,  -504,  -723 }, // tallfrog_slotman_attack_transition_0004
    { 6, 1386,    2, 659, 765,  -522,  -725 }, // tallfrog_slotman_attack_transition_0005
    { 5, 1259,  783, 717, 777,  -594,  -735 }, // tallfrog_slotman_attack_transition_0006
    { 4, 1346,  804, 643, 789,  -537,  -747 }, // tallfrog_slotman_attack_transition_0007
    { 4,    2,  818, 697, 800,  -596,  -763 }, // tallfrog_slotman_attack_0001
    { 4,    2,    2, 638, 814,  -540,  -777 }, // tallfrog_slotman_attack_0002
    { 4,  642,    2, 653, 800,  -549,  -759 }, // tallfrog_slotman_attack_0003
    { 4, 1297,    2, 644, 800,  -546,  -763 }, // tallfrog_slotman_attack_0004
    { 4,  701,  804, 643, 797,  -540,  -760 }, // tallfrog_slotman_attack_0005
    { 5,    2,  764, 638, 782,  -540,  -745 }, // tallfrog_slotman_attack_0006
    { 4, 1346,  804, 643, 789,  -537,  -747 }, // tallfrog_slotman_attack_transition_0007
    { 5, 1259,  783, 717, 777,  -594,  -735 }, // tallfrog_slotman_attack_transition_0006
    { 6, 1386,    2, 659, 765,  -522,  -725 }, // tallfrog_slotman_attack_transition_0005
    { 9,    2,    2, 653, 760,  -504,  -723 }, // tallfrog_slotman_attack_transition_0004
    { 9, 1312,    2, 653, 756,  -505,  -719 }, // tallfrog_slotman_attack_transition_0003
    { 8, 1312,  764, 653, 760,  -506,  -723 }, // tallfrog_slotman_attack_transition_0002
    { 8,  657,  764, 653, 760,  -504,  -723 }, // tallfrog_slotman_attack_transition_0001
    { 2,  559, 1721, 554, 183,  -752,  -498 }, // tallfrog_slotman_spit_0001
    { 2, 1792, 1986, 105,  54,  -304,  -500 }, // tallfrog_slotman_spit_0002
    { 2,    2, 1721, 555, 194,  -752,  -498 }, // tallfrog_slotman_spit_0003
    { 1,    2, 1809, 559, 182,  -752,  -496 }, // tallfrog_slotman_spit_0004
    { 2,    2, 1526, 558, 193,  -752,  -496 }, // tallfrog_slotman_spit_0005
    { 1,    2, 1614, 567, 193,  -752,  -496 }, // tallfrog_slotman_spit_0006
    { 5,  642,  764, 615, 782,  -521,  -735 }, // tallfrog_slotman_death_transition_0001
    { 5, 1259,    2, 609, 779,  -508,  -734 }, // tallfrog_slotman_death_transition_0002
    { 6,    2,    2, 621, 776,  -507,  -727 }, // tallfrog_slotman_death_transition_0003
    { 6,    2,  780, 647, 773,  -517,  -734 }, // tallfrog_slotman_death_0001
    { 6, 1386,  769, 638, 761,  -515,  -725 }, // tallfrog_slotman_death_0002
    { 6,  625,    2, 759, 771,  -622,  -735 }, // tallfrog_slotman_death_0003
    { 3,  833,  764, 658, 826,  -509,  -787 }, // tallfrog_slotman_death_0004
    { 6,  651,  775, 666, 762,  -513,  -723 }, // tallfrog_slotman_death_0005
    { 0, 1086, 1865, 773, 178,  -472,   -10 }, // slot_machine_dust_front_0001
    { 1, 1086,  270, 847, 240,  -498,   -21 }, // slot_machine_dust_front_0002
    { 1, 1086,    2, 858, 266,  -471,   -28 }, // slot_machine_dust_front_0003
    { 1, 1063,  980, 974, 347,  -568,   -69 }, // slot_machine_dust_front_0004
    { 1, 1063,  520, 983, 458,  -560,  -138 }, // slot_machine_dust_front_0005
    { 1,    2, 1112, 968, 500,  -553,  -200 }, // slot_machine_dust_front_0006
    { 1,    2,    2, 1082, 516,  -570,  -213 }, // slot_machine_dust_front_0007
    { 1,    2,  520, 1059, 590,  -539,  -325 }, // slot_machine_dust_front_0008
    { 0,    2, 1580, 1082, 454,  -535,  -220 }, // slot_machine_dust_front_0009
    { 0,    2,    2, 1095, 514,  -538,  -292 }, // slot_machine_dust_front_0010
    { 0,    2, 1052, 1085, 526,  -527,  -308 }, // slot_machine_dust_front_0011
    { 0,    2,  518, 1085, 532,  -535,  -313 }, // slot_machine_dust_front_0012
    { 0, 1089, 1522, 891, 341,  -512,  -216 }, // slot_machine_dust_front_0013
    { 0, 1991,  849,  54,  79,   -29,   -37 }, // tallfrog_slotman_coin_0001
    { 0, 1991,  764,  50,  83,   -26,   -40 }, // tallfrog_slotman_coin_0002
    { 1,  571, 1763,  75,  44,   -39,   -19 }, // tallfrog_slotman_coin_0003
    { 1, 1573, 1965,  80,  55,   -42,   -24 }, // tallfrog_slotman_coin_0004
    { 3, 1722,  745, 244, 146,  -120,   -58 }, // tallfrog_slotman_platform_bison_0001
    { 3,  248, 1740, 243, 147,  -119,   -60 }, // tallfrog_slotman_platform_bison_0002
    { 1,  571, 1614, 247, 147,  -124,   -60 }, // tallfrog_slotman_platform_bison_0003
    { 3,    2, 1592, 244, 146,  -124,   -58 }, // tallfrog_slotman_platform_bison_0004
    { 2, 1792, 1688, 245, 147,  -123,   -60 }, // tallfrog_slotman_platform_bison_0005
    { 3, 1722,  149, 244, 147,  -120,   -60 }, // tallfrog_slotman_platform_bison_0006
    { 2,  809, 1526, 245, 146,  -121,   -58 }, // tallfrog_slotman_platform_bison_0007
    { 2, 1792,  473, 246, 146,  -124,   -59 }, // tallfrog_slotman_platform_bison_0008
    { 3, 1722,    2, 245, 145,  -124,   -58 }, // tallfrog_slotman_platform_bison_0009
    { 2, 1792,  621, 246, 146,  -122,   -58 }, // tallfrog_slotman_platform_bison_0010
    { 0, 1982, 1617,  62,  91,   -31,   -63 }, // tallfrog_slotman_platform_bison_flame_sm_0001
    { 0, 1982, 1710,  64,  90,   -29,   -62 }, // tallfrog_slotman_platform_bison_flame_sm_0002
    { 1,  890, 1614,  65,  87,   -32,   -58 }, // tallfrog_slotman_platform_bison_flame_sm_0003
    { 1,  972, 1112,  63,  84,   -30,   -57 }, // tallfrog_slotman_platform_bison_flame_sm_0004
    { 1,  911, 1703,  59,  86,   -28,   -57 }, // tallfrog_slotman_platform_bison_flame_sm_0005
    { 0, 1982, 1522,  64,  93,   -30,   -65 }, // tallfrog_slotman_platform_bison_flame_sm_0006
    { 1,  820, 1614,  68, 192,   -36,  -166 }, // tallfrog_slotman_platform_bison_flame_lg_0001
    { 2, 1792,    2,  69, 320,   -33,  -273 }, // tallfrog_slotman_platform_bison_flame_lg_0002
    { 1, 1946,    2,  75, 462,   -34,  -409 }, // tallfrog_slotman_platform_bison_flame_lg_0003
    { 1, 1573, 1329,  82, 634,   -33,  -581 }, // tallfrog_slotman_platform_bison_flame_lg_0004
    { 1,  972, 1329, 102, 709,   -52,  -656 }, // tallfrog_slotman_platform_bison_flame_lg_0005
    { 1, 1178, 1329,  97, 707,   -44,  -656 }, // tallfrog_slotman_platform_bison_flame_lg_0006
    { 1, 1277, 1329,  97, 707,   -47,  -654 }, // tallfrog_slotman_platform_bison_flame_lg_0007
    { 1, 1376, 1329,  97, 705,   -45,  -654 }, // tallfrog_slotman_platform_bison_flame_lg_0008
    { 1, 1475, 1329,  96, 705,   -46,  -653 }, // tallfrog_slotman_platform_bison_flame_lg_0009
    { 1, 1076, 1329, 100, 709,   -48,  -656 }, // tallfrog_slotman_platform_bison_flame_lg_0010
    { 3, 1722,  298, 244, 147,  -120,   -60 }, // tallfrog_slotman_platform_tiger_0001
    { 3,  248, 1889, 243, 147,  -120,   -60 }, // tallfrog_slotman_platform_tiger_0002
    { 1, 1657, 1846, 246, 147,  -124,   -60 }, // tallfrog_slotman_platform_tiger_0003
    { 3,    2, 1740, 244, 146,  -124,   -58 }, // tallfrog_slotman_platform_tiger_0004
    { 2, 1792, 1837, 245, 147,  -123,   -60 }, // tallfrog_slotman_platform_tiger_0005
    { 3, 1722,  447, 244, 147,  -120,   -60 }, // tallfrog_slotman_platform_tiger_0006
    { 2, 1792,  769, 246, 146,  -122,   -58 }, // tallfrog_slotman_platform_tiger_0007
    { 2, 1792,  917, 246, 146,  -124,   -59 }, // tallfrog_slotman_platform_tiger_0008
    { 3,  494, 1522, 244, 145,  -124,   -58 }, // tallfrog_slotman_platform_tiger_0009
    { 2, 1792, 1065, 246, 146,  -122,   -58 }, // tallfrog_slotman_platform_tiger_00010
    { 2, 1792, 1361, 245, 175,  -121,   -88 }, // tallfrog_slotman_platform_snake_0001
    { 3,  493, 1740, 243, 147,  -119,   -60 }, // tallfrog_slotman_platform_snake_0002
    { 2, 1792, 1538, 245, 148,  -124,   -60 }, // tallfrog_slotman_platform_snake_0003
    { 3,    2, 1888, 244, 146,  -124,   -58 }, // tallfrog_slotman_platform_snake_0004
    { 2,  562, 1526, 245, 147,  -122,   -60 }, // tallfrog_slotman_platform_snake_0005
    { 3, 1722,  596, 244, 147,  -120,   -60 }, // tallfrog_slotman_platform_snake_0006
    { 2, 1792,  324, 246, 147,  -122,   -60 }, // tallfrog_slotman_platform_snake_0007
    { 2, 1459, 1522, 245, 146,  -124,   -59 }, // tallfrog_slotman_platform_snake_0008
    { 3,  248, 1592, 244, 146,  -124,   -59 }, // tallfrog_slotman_platform_snake_0009
    { 2, 1792, 1213, 246, 146,  -122,   -58 }, // tallfrog_slotman_platform_snake_00010
    { 1, 1905, 1920, 107,  99,   -46,   -18 }, // tallfrog_slotman_platform_tiger_bullet_0001
    { 2,  974, 1906, 104,  99,   -44,   -19 }, // tallfrog_slotman_platform_tiger_bullet_0002
    { 3,  979, 1927, 104,  99,   -48,   -18 }, // tallfrog_slotman_platform_tiger_bullet_0003
    { 1, 1905, 1846, 127,  72,   -59,    10 }, // tallfrog_slotman_platform_tiger_bullet_fx_0001
    { 2, 1459, 1670, 146,  76,   -73,   -18 }, // tallfrog_slotman_platform_tiger_bullet_fx_0002
    { 2, 1863,  196, 157, 105,   -69,   -60 }, // tallfrog_slotman_platform_tiger_bullet_fx_0003
    { 2, 1863,   99, 168,  95,   -77,   -72 }, // tallfrog_slotman_platform_tiger_bullet_fx_0004
    { 0, 1861, 1865, 181,  99,   -90,   -80 }, // tallfrog_slotman_platform_tiger_bullet_fx_0005
    { 2, 1863,    2, 181,  95,   -90,   -83 }, // tallfrog_slotman_platform_tiger_bullet_fx_0006
    { 0, 1861, 1966, 167,  67,   -76,   -60 }, // tallfrog_slotman_platform_tiger_bullet_fx_0007
    { 3, 1463, 1851, 238, 128,  -115,   -45 }, // tallfrog_slotman_platform_tiger_top_0001
    { 3, 1704, 1720, 238, 127,  -115,   -45 }, // tallfrog_slotman_platform_tiger_top_0002
    { 3,  981, 1592, 240, 128,  -119,   -45 }, // tallfrog_slotman_platform_tiger_top_0003
    { 3, 1703, 1851, 238, 128,  -119,   -45 }, // tallfrog_slotman_platform_tiger_top_0004
    { 3,  979, 1796, 240, 129,  -118,   -45 }, // tallfrog_slotman_platform_tiger_top_0005
    { 3, 1463, 1721, 239, 128,  -115,   -45 }, // tallfrog_slotman_platform_tiger_top_0006
    { 2,  245, 1917, 241, 128,  -117,   -45 }, // tallfrog_slotman_platform_tiger_top_0007
    { 2,  731, 1906, 241, 127,  -120,   -45 }, // tallfrog_slotman_platform_tiger_top_0008
    { 3,  493, 1889, 241, 127,  -121,   -45 }, // tallfrog_slotman_platform_tiger_top_0009
    { 2,    2, 1917, 241, 129,  -117,   -45 }, // tallfrog_slotman_platform_tiger_top_0010
    { 3, 1706,  893, 238, 127,  -115,   -44 }, // tallfrog_slotman_platform_bison_top_0001
    { 3, 1706, 1151, 238, 125,  -114,   -43 }, // tallfrog_slotman_platform_bison_top_0002
    { 3,  736, 1889, 241, 126,  -119,   -42 }, // tallfrog_slotman_platform_bison_top_0003
    { 3, 1706, 1022, 238, 127,  -119,   -44 }, // tallfrog_slotman_platform_bison_top_0004
    { 3, 1221, 1722, 240, 127,  -118,   -43 }, // tallfrog_slotman_platform_bison_top_0005
    { 3, 1465, 1592, 239, 126,  -115,   -42 }, // tallfrog_slotman_platform_bison_top_0006
    { 3, 1223, 1592, 240, 127,  -116,   -44 }, // tallfrog_slotman_platform_bison_top_0007
    { 3,  738, 1669, 241, 125,  -120,   -43 }, // tallfrog_slotman_platform_bison_top_0008
    { 3, 1221, 1851, 240, 124,  -120,   -42 }, // tallfrog_slotman_platform_bison_top_0009
    { 2,  488, 1917, 241, 128,  -117,   -44 }, // tallfrog_slotman_platform_bison_top_00010
    { 1, 1657, 1602, 342, 242,  -246,  -320 }, // tallfrog_slotman_attack_top_0001
    { 1,  563, 1809, 346, 216,  -249,  -310 }, // tallfrog_slotman_attack_top_0002
    { 2, 1115, 1759, 341, 246,  -248,  -340 }, // tallfrog_slotman_attack_top_0003
    { 1, 1657, 1329, 342, 271,  -246,  -352 }, // tallfrog_slotman_attack_top_0004
    { 2, 1458, 1759, 332, 247,  -242,  -329 }, // tallfrog_slotman_attack_top_0005
    { 2, 1115, 1522, 342, 235,  -243,  -318 }, // tallfrog_slotman_attack_top_0006
    // pack_frogs_extra.py: FM_DUST_BACK
    { 10,  948,  547, 939, 437,  -447,  -333 }, // slot_machine_dust_back_0001
    { 10,  993,  297, 946, 248,  -492,  -171 }, // slot_machine_dust_back_0002
    { 10,    2,  305, 944, 272,  -467,  -196 }, // slot_machine_dust_back_0003
    { 10,  993,    2, 955, 293,  -465,  -215 }, // slot_machine_dust_back_0004
    { 10,    2,    2, 989, 301,  -467,  -226 }, // slot_machine_dust_back_0005
    { 10,    2, 1396, 315, 304,   205,  -242 }, // slot_machine_dust_back_0006
    { 10,    2,  579, 735, 261,  -374,  -259 }, // slot_machine_dust_back_0007
    { 10, 1889,  547, 134, 238,   224,  -270 }, // slot_machine_dust_back_0008
    { 10,    2,  986, 219, 408,   141,  -279 }, // slot_machine_dust_back_0009
    { 10, 2025,    2,   1,   1,     0,     0 }, // __frogs_morph_atlas_empty
    { 10, 2025,    2,   1,   1,     0,     0 }, // __frogs_morph_atlas_empty
    { 10, 2025,    2,   1,   1,     0,     0 }, // __frogs_morph_atlas_empty
    { 10, 2025,    2,   1,   1,     0,     0 }, // __frogs_morph_atlas_empty
};
#endif
