#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_cuphead_atlas.py (escala Steam 1280x720)

const int CUPHEAD_ATLAS_PAGES = 3;

enum CupheadAnim {
    ANIM_IDLE = 0,
    ANIM_RUN = 1,
    ANIM_JUMP = 2,
    ANIM_DUCK = 3,
    ANIM_DASH = 4,
    ANIM_SHOOT_STRAIGHT = 5,
    ANIM_SHOOT_UP = 6,
    ANIM_SHOOT_DIAG_UP = 7,
    ANIM_PARRY = 8,
    ANIM_HIT = 9,
    ANIM_PEASHOT = 10,
    ANIM_RUN_SHOOT = 11,
    ANIM_RUN_SHOOT_DIAG_UP = 12,
    ANIM_DUCK_SHOOT = 13,
    ANIM_SHOOT_DOWN = 14,
    ANIM_SHOOT_DIAG_DOWN = 15,
    ANIM_PARRY_FX = 16,
    ANIM_PARRY_FX_B = 17,
    ANIM_EX_FORWARD = 18,
    ANIM_EX_UP = 19,
    ANIM_EX_DIAG_UP = 20,
    ANIM_EX_DOWN = 21,
    ANIM_EX_DIAG_DOWN = 22,
    ANIM_EX_FORWARD_AIR = 23,
    ANIM_EX_UP_AIR = 24,
    ANIM_EX_DIAG_UP_AIR = 25,
    ANIM_EX_DOWN_AIR = 26,
    ANIM_EX_DIAG_DOWN_AIR = 27,
    ANIM_PEASHOT_EX_INTRO = 28,
    ANIM_PEASHOT_EX_LOOP = 29,
    ANIM_PEASHOT_EX_DIE = 30,
    ANIM_DUCK_START = 31,
    ANIM_TURN = 32,
    ANIM_TURN_SHOOT = 33,
    ANIM_SHADOW = 34,
    ANIM_GROUND_DUST = 35,
    ANIM_DASH_DUST = 36,
    ANIM_RUN_DUST = 37,
    ANIM_PEASHOT_MUZZLE = 38,
    ANIM_PEASHOT_DIE = 39,
    ANIM_COUNT = 40
};

static const SpriteAnimDef CUPHEAD_ANIMS[ANIM_COUNT] = {
    {   0,  5, 12.0f, true  }, // IDLE
    {   5, 16, 24.0f, true  }, // RUN
    {  21,  8, 24.0f, true  }, // JUMP
    {  29,  5, 12.0f, true  }, // DUCK
    {  34,  6, 24.0f, false }, // DASH
    {  40,  3, 18.0f, true  }, // SHOOT_STRAIGHT
    {  43,  3, 18.0f, true  }, // SHOOT_UP
    {  46,  3, 18.0f, true  }, // SHOOT_DIAG_UP
    {  49,  4, 20.0f, false }, // PARRY
    {  53,  6, 18.0f, false }, // HIT
    {  59,  6, 24.0f, true  }, // PEASHOT
    {  65, 16, 24.0f, true  }, // RUN_SHOOT
    {  81, 16, 24.0f, true  }, // RUN_SHOOT_DIAG_UP
    {  97,  3, 18.0f, true  }, // DUCK_SHOOT
    { 100,  3, 18.0f, true  }, // SHOOT_DOWN
    { 103,  3, 18.0f, true  }, // SHOOT_DIAG_DOWN
    { 106,  2, 24.0f, false }, // PARRY_FX
    { 108,  1, 24.0f, false }, // PARRY_FX_B
    { 109, 15, 24.0f, false }, // EX_FORWARD
    { 124, 15, 24.0f, false }, // EX_UP
    { 139, 15, 24.0f, false }, // EX_DIAG_UP
    { 154, 15, 24.0f, false }, // EX_DOWN
    { 169, 15, 24.0f, false }, // EX_DIAG_DOWN
    { 184,  6, 12.0f, false }, // EX_FORWARD_AIR
    { 190,  6, 12.0f, false }, // EX_UP_AIR
    { 196,  6, 12.0f, false }, // EX_DIAG_UP_AIR
    { 202,  6, 12.0f, false }, // EX_DOWN_AIR
    { 208,  6, 12.0f, false }, // EX_DIAG_DOWN_AIR
    { 214,  3, 24.0f, false }, // PEASHOT_EX_INTRO
    { 217,  4, 12.0f, true  }, // PEASHOT_EX_LOOP
    { 221,  5, 12.0f, false }, // PEASHOT_EX_DIE
    { 226,  4, 24.0f, false }, // DUCK_START
    { 230,  2, 24.0f, false }, // TURN
    { 232,  2, 24.0f, false }, // TURN_SHOOT
    { 234,  9, 1.0f, false }, // SHADOW
    { 243,  7, 12.0f, false }, // GROUND_DUST
    { 250,  8, 12.8f, false }, // DASH_DUST
    { 258, 10, 12.6f, false }, // RUN_DUST
    { 268,  2, 10.0f, false }, // PEASHOT_MUZZLE
    { 270,  4, 16.0f, false }, // PEASHOT_DIE
};

static const SpriteFrame CUPHEAD_FRAMES[274] = {
    { 1, 111, 1359, 104, 167, -54, -167 }, // cuphead_idle_0001
    { 1,   2, 1474, 105, 165, -55, -165 }, // cuphead_idle_0002
    { 1, 1132, 1832, 106, 162, -55, -161 }, // cuphead_idle_0003
    { 1, 1939, 1654, 106, 157, -56, -154 }, // cuphead_idle_0004
    { 2, 424, 476, 108, 150, -55, -147 }, // cuphead_idle_0005
    { 1, 1224, 1335, 150, 169, -79, -160 }, // cuphead_run_0001
    { 1, 730, 1808, 134, 162, -67, -156 }, // cuphead_run_0002
    { 1, 1782, 1155, 124, 171, -59, -163 }, // cuphead_run_0003
    { 1, 117, 1181, 121, 176, -61, -166 }, // cuphead_run_0004
    { 1, 118, 996, 123, 183, -61, -175 }, // cuphead_run_0005
    { 2,   2, 1281, 125, 157, -65, -154 }, // cuphead_run_0006
    { 2, 131, 163, 136, 158, -75, -154 }, // cuphead_run_0007
    { 1, 1666, 1838, 141, 160, -80, -157 }, // cuphead_run_0008
    { 1, 313, 1731, 134, 164, -70, -160 }, // cuphead_run_0009
    { 2,   2, 163, 127, 159, -65, -157 }, // cuphead_run_0010
    { 1, 1132, 1668, 126, 162, -63, -157 }, // cuphead_run_0011
    { 1, 449, 1788, 126, 164, -60, -162 }, // cuphead_run_0012
    { 2, 139,   2, 135, 158, -67, -153 }, // cuphead_run_0013
    { 2, 247, 1120, 130, 154, -66, -152 }, // cuphead_run_0014
    { 2, 126, 324, 142, 158, -78, -155 }, // cuphead_run_0015
    { 1, 160, 1648, 151, 164, -84, -159 }, // cuphead_run_0016
    { 1, 1697, 1175, 83, 85, -36, -115 }, // cuphead_jump_0001
    { 1, 358, 1126, 84, 116, -33, -142 }, // cuphead_jump_0002
    { 1, 1964, 1493, 82, 114, -42, -141 }, // cuphead_jump_0003
    { 1, 109, 1528, 87, 110, -43, -139 }, // cuphead_jump_0004
    { 1, 1953, 1899, 89, 83, -39, -119 }, // cuphead_jump_0005
    { 1, 1123, 756, 81, 106, -39, -120 }, // cuphead_jump_0006
    { 2, 419, 1465, 94, 115, -41, -126 }, // cuphead_jump_0007
    { 2, 510, 1582, 94, 113, -38, -122 }, // cuphead_jump_0008
    { 1, 1833, 828, 176, 73, -85, -73 }, // cuphead_duck_idle_0001
    { 1, 1833, 903, 176, 73, -85, -76 }, // cuphead_duck_idle_0002
    { 1, 1441, 1000, 175, 80, -85, -81 }, // cuphead_duck_idle_0003
    { 1, 1264, 977, 175, 82, -83, -84 }, // cuphead_duck_idle_0004
    { 1, 358, 1307, 172, 84, -83, -88 }, // cuphead_duck_idle_0005
    { 0, 1724, 169, 290, 172, -176, -161 }, // cuphead_dash_0001
    { 0, 1724,   2, 318, 165, -201, -159 }, // cuphead_dash_0002
    { 0, 1708, 607, 337, 166, -220, -159 }, // cuphead_dash_0003
    { 0, 1708, 438, 337, 167, -242, -161 }, // cuphead_dash_0004
    { 0, 1186, 1749, 374, 166, -258, -159 }, // cuphead_dash_0005
    { 1, 1008, 186, 266, 172, -149, -165 }, // cuphead_dash_0006
    { 1, 479, 1622, 135, 164, -51, -162 }, // cuphead_shoot_straight_0001
    { 1, 1422, 1082, 139, 171, -55, -169 }, // cuphead_shoot_straight_0002
    { 1, 489, 1453, 128, 167, -54, -164 }, // cuphead_shoot_straight_0003
    { 1, 828, 945, 117, 185, -70, -184 }, // cuphead_shoot_up_0001
    { 1, 1683, 438, 118, 181, -71, -178 }, // cuphead_shoot_up_0002
    { 1, 448, 1124, 117, 181, -70, -178 }, // cuphead_shoot_up_0003
    { 1, 1404, 1591, 137, 161, -59, -159 }, // cuphead_shoot_diagonal_up_0001
    { 1, 1802, 1656, 135, 160, -61, -159 }, // cuphead_shoot_diagonal_up_0002
    { 1, 1681, 1493, 132, 161, -61, -159 }, // cuphead_shoot_diagonal_up_0003
    { 2, 276, 632, 127, 150, -78, -144 }, // cuphead_parry_0001
    { 2, 369, 1582, 139, 136, -70, -163 }, // cuphead_parry_0003
    { 2,   2, 963, 128, 157, -47, -160 }, // cuphead_parry_0005
    { 2, 133, 1742, 141, 143, -58, -126 }, // cuphead_parry_0007
    { 1, 1917, 620, 126, 206, -65, -210 }, // cuphead_hit_0001
    { 1, 1691,   2, 137, 223, -77, -227 }, // cuphead_hit_0002
    { 1, 522, 303, 129, 242, -66, -243 }, // cuphead_hit_0003
    { 1, 244, 379, 135, 233, -73, -235 }, // cuphead_hit_0004
    { 1, 1550,   2, 139, 223, -79, -227 }, // cuphead_hit_0005
    { 1, 1550, 227, 132, 209, -69, -213 }, // cuphead_hit_0006
    { 0, 1865, 864, 154, 40, -77, -20 }, // weapon_peashot_main_0001
    { 0,   2, 1978, 143, 38, -72, -19 }, // weapon_peashot_main_0002
    { 0, 147, 1978, 140, 36, -70, -18 }, // weapon_peashot_main_0003
    { 0, 1708, 864, 155, 41, -78, -21 }, // weapon_peashot_main_0004
    { 0, 1915, 343, 129, 37, -65, -19 }, // weapon_peashot_main_0005
    { 0, 1915, 382, 120, 34, -60, -17 }, // weapon_peashot_main_0006
    { 1, 1386, 1255, 151, 169, -77, -160 }, // cuphead_run_shoot_0001
    { 1, 1809, 1818, 142, 159, -69, -155 }, // cuphead_run_shoot_0002
    { 1, 866, 1808, 132, 162, -61, -153 }, // cuphead_run_shoot_0003
    { 1, 882, 1300, 132, 171, -61, -160 }, // cuphead_run_shoot_0004
    { 1, 1524, 822, 132, 176, -59, -167 }, // cuphead_run_shoot_0005
    { 1, 825, 1473, 137, 169, -65, -166 }, // cuphead_run_shoot_0006
    { 1, 1815, 1493, 147, 159, -75, -155 }, // cuphead_run_shoot_0007
    { 1, 577, 1788, 151, 163, -80, -160 }, // cuphead_run_shoot_0008
    { 1, 1016, 1394, 147, 169, -71, -164 }, // cuphead_run_shoot_0009
    { 1, 1385, 1831, 140, 161, -65, -159 }, // cuphead_run_shoot_0010
    { 1, 1841, 1328, 133, 163, -61, -158 }, // cuphead_run_shoot_0011
    { 1, 217, 1480, 135, 166, -60, -164 }, // cuphead_run_shoot_0012
    { 1, 1833, 978, 140, 175, -66, -171 }, // cuphead_run_shoot_0013
    { 2, 134, 804, 137, 155, -64, -151 }, // cuphead_run_shoot_0014
    { 2,   2, 485, 151, 158, -78, -155 }, // cuphead_run_shoot_0015
    { 1,   2, 1641, 156, 164, -83, -158 }, // cuphead_run_shoot_0016
    { 2, 269, 162, 156, 157, -78, -148 }, // cuphead_run_shoot_diagonal_up_0001
    { 2, 274, 477, 148, 153, -66, -150 }, // cuphead_run_shoot_diagonal_up_0002
    { 1, 1260, 1668, 142, 161, -61, -153 }, // cuphead_run_shoot_diagonal_up_0003
    { 1, 619, 1480, 143, 165, -62, -157 }, // cuphead_run_shoot_diagonal_up_0004
    { 1, 1246, 1162, 138, 171, -60, -163 }, // cuphead_run_shoot_diagonal_up_0005
    { 1, 1539, 1347, 140, 163, -63, -161 }, // cuphead_run_shoot_diagonal_up_0006
    { 2, 283, 933, 148, 149, -74, -144 }, // cuphead_run_shoot_diagonal_up_0007
    { 2, 558,   2, 151, 150, -80, -147 }, // cuphead_run_shoot_diagonal_up_0008
    { 2, 129, 1281, 149, 155, -71, -150 }, // cuphead_run_shoot_diagonal_up_0009
    { 2, 132, 963, 149, 155, -67, -153 }, // cuphead_run_shoot_diagonal_up_0010
    { 1, 964, 1565, 146, 162, -65, -157 }, // cuphead_run_shoot_diagonal_up_0011
    { 1, 1697, 1328, 142, 163, -62, -161 }, // cuphead_run_shoot_diagonal_up_0012
    { 1,   2, 1807, 140, 164, -63, -160 }, // cuphead_run_shoot_diagonal_up_0013
    { 2, 518, 628, 141, 149, -63, -147 }, // cuphead_run_shoot_diagonal_up_0014
    { 2, 430, 784, 149, 147, -75, -144 }, // cuphead_run_shoot_diagonal_up_0015
    { 2,   2, 1440, 155, 151, -84, -146 }, // cuphead_run_shoot_diagonal_up_0016
    { 0, 1724, 343, 189, 72, -82, -73 }, // cuphead_duck_shoot_0001
    { 0, 1483, 1947, 185, 76, -81, -76 }, // cuphead_duck_shoot_0002
    { 0, 1886, 775, 157, 87, -83, -87 }, // cuphead_duck_shoot_0003
    { 1, 1573, 637, 107, 183, -55, -176 }, // cuphead_shoot_down_0001
    { 1,   2, 1305, 107, 167, -53, -166 }, // cuphead_shoot_down_0002
    { 1, 1416, 271, 117, 200, -61, -170 }, // cuphead_shoot_down_0003
    { 1, 752, 1132, 128, 173, -51, -172 }, // cuphead_shoot_diagonal_down_0001
    { 1, 694, 1307, 129, 171, -50, -169 }, // cuphead_shoot_diagonal_down_0002
    { 1, 358, 1393, 129, 169, -53, -167 }, // cuphead_shoot_diagonal_down_0003
    { 0, 423, 1729, 311, 310, -156, -155 }, // Cuphead-ParryEffectA_0001
    { 1, 406,   2, 299, 299, -150, -150 }, // Cuphead-ParryEffectA_0002
    { 0,   2,   2, 707, 711, -354, -356 }, // Cuphead-ParryEffectB_0001
    { 1, 1543, 1512, 136, 161, -90, -163 }, // cuphead_ex_straight_0001
    { 1, 1527, 1754, 137, 161, -90, -164 }, // cuphead_ex_straight_0002
    { 1, 764, 1644, 141, 162, -94, -163 }, // cuphead_ex_straight_0003
    { 1, 144, 1814, 139, 164, -90, -165 }, // cuphead_ex_straight_0004
    { 1, 1376, 1426, 134, 163, -80, -163 }, // cuphead_ex_straight_0005
    { 1, 1111, 1045, 133, 174, -62, -173 }, // cuphead_ex_straight_0006
    { 0, 466, 715, 205, 135, -55, -175 }, // cuphead_ex_straight_0007
    { 0, 711, 469, 463, 406, -190, -323 }, // cuphead_ex_straight_0008
    { 0, 466, 877, 457, 418, -191, -336 }, // cuphead_ex_straight_0009
    { 1, 1378, 669, 193, 140, -58, -185 }, // cuphead_ex_straight_0010
    { 1,   2, 783, 192, 151, -57, -197 }, // cuphead_ex_straight_0011
    { 1, 639, 798, 187, 151, -57, -197 }, // cuphead_ex_straight_0012
    { 1, 1340, 811, 182, 164, -65, -206 }, // cuphead_ex_straight_0013
    { 1, 947, 947, 162, 176, -60, -205 }, // cuphead_ex_straight_0014
    { 1, 1682, 820, 149, 176, -60, -193 }, // cuphead_ex_straight_0015
    { 2, 155, 484, 117, 155, -66, -157 }, // cuphead_ex_up_0001
    { 2, 562, 154, 115, 148, -67, -149 }, // cuphead_ex_up_0002
    { 2,   2, 1890, 113, 146, -65, -146 }, // cuphead_ex_up_0003
    { 2, 405, 632, 111, 150, -61, -150 }, // cuphead_ex_up_0004
    { 2, 132, 1120, 113, 155, -62, -157 }, // cuphead_ex_up_0005
    { 1, 354, 1564, 123, 165, -66, -165 }, // cuphead_ex_up_0006
    { 1, 1658, 998, 122, 175, -68, -207 }, // cuphead_ex_up_0007
    { 0, 1619, 908, 383, 421, -197, -335 }, // cuphead_ex_up_0008
    { 0, 394, 1297, 376, 430, -196, -346 }, // cuphead_ex_up_0009
    { 1, 1416, 473, 113, 194, -66, -236 }, // cuphead_ex_up_00010
    { 1, 1917, 410, 114, 208, -66, -252 }, // cuphead_ex_up_00011
    { 1, 1803, 410, 112, 209, -62, -255 }, // cuphead_ex_up_00012
    { 1, 1830, 197, 114, 211, -64, -258 }, // cuphead_ex_up_00013
    { 1,   2, 553, 124, 228, -65, -259 }, // cuphead_ex_up_00014
    { 1, 406, 303, 114, 248, -70, -262 }, // cuphead_ex_up_00015
    { 1, 1000, 1893, 117, 152, -68, -155 }, // cuphead_ex_diagonal_up_0001
    { 2, 117, 1890, 113, 146, -65, -148 }, // cuphead_ex_diagonal_up_0002
    { 2, 159, 1438, 114, 143, -65, -146 }, // cuphead_ex_diagonal_up_0003
    { 2, 260, 1583, 107, 143, -61, -146 }, // cuphead_ex_diagonal_up_0004
    { 2, 550, 316, 118, 148, -62, -148 }, // cuphead_ex_diagonal_up_0005
    { 2,   2, 1593, 135, 147, -53, -150 }, // cuphead_ex_diagonal_up_0006
    { 1, 567, 1136, 172, 141, -47, -173 }, // cuphead_ex_diagonal_up_0007
    { 0, 772, 1297, 427, 409, -175, -315 }, // cuphead_ex_diagonal_up_0008
    { 0, 1201, 908, 416, 421, -170, -327 }, // cuphead_ex_diagonal_up_0009
    { 1, 477, 935, 151, 187, -38, -223 }, // cuphead_ex_diagonal_up_0010
    { 1, 1224, 477, 152, 193, -39, -229 }, // cuphead_ex_diagonal_up_0011
    { 1, 1535, 438, 146, 197, -36, -231 }, // cuphead_ex_diagonal_up_0012
    { 1, 1276, 271, 138, 204, -36, -235 }, // cuphead_ex_diagonal_up_0013
    { 1, 1684, 227, 117, 209, -42, -236 }, // cuphead_ex_diagonal_up_0014
    { 1, 128, 553, 114, 223, -50, -237 }, // cuphead_ex_diagonal_up_0015
    { 1, 196, 809, 117, 185, -64, -185 }, // cuphead_ex_down_0001
    { 1, 361, 749, 114, 189, -61, -189 }, // cuphead_ex_down_0002
    { 1, 850, 563, 117, 192, -66, -192 }, // cuphead_ex_down_0003
    { 1, 244, 614, 115, 193, -64, -193 }, // cuphead_ex_down_0004
    { 1, 1219, 672, 119, 192, -67, -192 }, // cuphead_ex_down_0005
    { 1, 647, 605, 134, 191, -73, -193 }, // cuphead_ex_down_0006
    { 1, 515, 744, 122, 189, -77, -175 }, // cuphead_ex_down_0007
    { 0,   2, 907, 386, 446, -208, -304 }, // cuphead_ex_down_0008
    { 0,   2, 1355, 390, 443, -210, -304 }, // cuphead_ex_down_0009
    { 1, 567, 1279, 125, 172, -78, -174 }, // cuphead_ex_down_0010
    { 1, 522, 547, 123, 195, -76, -199 }, // cuphead_ex_down_0011
    { 1, 1099, 360, 123, 199, -76, -207 }, // cuphead_ex_down_0012
    { 1, 969, 563, 127, 189, -76, -202 }, // cuphead_ex_down_0013
    { 1, 315, 940, 131, 184, -79, -209 }, // cuphead_ex_down_0014
    { 1, 1683, 621, 126, 197, -70, -212 }, // cuphead_ex_down_0015
    { 1, 1811, 621, 104, 177, -59, -177 }, // cuphead_ex_diagonal_down_0001
    { 1,   2, 936, 114, 184, -65, -183 }, // cuphead_ex_diagonal_down_0002
    { 1, 828, 757, 114, 186, -69, -183 }, // cuphead_ex_diagonal_down_0003
    { 1,   2, 1122, 113, 181, -66, -182 }, // cuphead_ex_diagonal_down_0004
    { 1, 243, 1126, 113, 180, -59, -177 }, // cuphead_ex_diagonal_down_0005
    { 1, 240, 1308, 116, 170, -57, -175 }, // cuphead_ex_diagonal_down_0006
    { 2, 401, 321, 147, 153, -64, -171 }, // cuphead_ex_diagonal_down_0007
    { 0, 1601, 1331, 399, 415, -191, -313 }, // cuphead_ex_diagonal_down_0008
    { 0, 1201, 1331, 398, 416, -191, -317 }, // cuphead_ex_diagonal_down_0009
    { 2, 419,   2, 137, 157, -62, -186 }, // cuphead_ex_diagonal_down_0010
    { 2,   2,   2, 135, 159, -62, -187 }, // cuphead_ex_diagonal_down_0011
    { 2, 427, 161, 133, 153, -61, -186 }, // cuphead_ex_diagonal_down_0012
    { 2,   2, 804, 130, 157, -61, -194 }, // cuphead_ex_diagonal_down_0013
    { 2,   2, 1122, 128, 157, -58, -194 }, // cuphead_ex_diagonal_down_0014
    { 1, 1908, 1155, 118, 171, -54, -198 }, // cuphead_ex_diagonal_down_0015
    { 2, 368, 1872, 136, 122, -90, -163 }, // cuphead_ex_straight_air_0001
    { 2, 409, 1720, 134, 121, -90, -164 }, // cuphead_ex_straight_air_0002
    { 1, 616, 1647, 143, 123, -94, -163 }, // cuphead_ex_straight_air_0003
    { 2, 273, 802, 155, 129, -90, -165 }, // cuphead_ex_straight_air_0004
    { 2, 275, 1438, 142, 142, -80, -164 }, // cuphead_ex_straight_air_0005
    { 2, 276,   2, 141, 157, -70, -173 }, // cuphead_ex_straight_air_0006
    { 2, 565, 933, 119, 127, -66, -157 }, // cuphead_ex_up_air_0001
    { 2, 413, 1220, 127, 122, -67, -149 }, // cuphead_ex_up_air_0002
    { 2, 581, 779, 127, 118, -66, -147 }, // cuphead_ex_up_air_0003
    { 2, 496, 1066, 127, 122, -60, -150 }, // cuphead_ex_up_air_0004
    { 2, 232, 1887, 134, 142, -62, -157 }, // cuphead_ex_up_air_0005
    { 2,   2, 1742, 129, 146, -65, -164 }, // cuphead_ex_up_air_0006
    { 2, 506, 1843, 123, 127, -69, -155 }, // cuphead_ex_diagonal_up_air_0001
    { 2, 625, 1062, 125, 123, -66, -150 }, // cuphead_ex_diagonal_up_air_0002
    { 2, 419, 1344, 126, 119, -65, -146 }, // cuphead_ex_diagonal_up_air_0003
    { 2, 542, 1190, 126, 119, -61, -146 }, // cuphead_ex_diagonal_up_air_0004
    { 2, 433, 933, 130, 131, -62, -148 }, // cuphead_ex_diagonal_up_air_0005
    { 1, 1527, 1917, 136, 129, -53, -150 }, // cuphead_ex_diagonal_up_air_0006
    { 2, 280, 1276, 131, 136, -64, -185 }, // cuphead_ex_down_air_0001
    { 2, 276, 1728, 131, 142, -61, -189 }, // cuphead_ex_down_air_0002
    { 2, 140, 645, 134, 155, -66, -192 }, // cuphead_ex_down_air_0003
    { 1, 947, 1125, 138, 173, -68, -194 }, // cuphead_ex_down_air_0004
    { 1, 1123, 866, 139, 177, -69, -192 }, // cuphead_ex_down_air_0005
    { 1, 1240, 1832, 143, 161, -77, -193 }, // cuphead_ex_down_air_0006
    { 2, 379, 1084, 115, 134, -60, -177 }, // cuphead_ex_diagonal_down_air_0001
    { 2, 139, 1593, 119, 143, -64, -183 }, // cuphead_ex_diagonal_down_air_0002
    { 2, 534, 476, 125, 148, -70, -183 }, // cuphead_ex_diagonal_down_air_0003
    { 2, 270, 321, 129, 154, -76, -182 }, // cuphead_ex_diagonal_down_air_0004
    { 1, 1087, 1221, 135, 171, -69, -176 }, // cuphead_ex_diagonal_down_air_0005
    { 2,   2, 645, 136, 157, -64, -174 }, // cuphead_ex_diagonal_down_air_0006
    { 1, 653, 435, 195, 168, -98, -84 }, // weapon_peashot_EX_intro_0001
    { 1,   2, 379, 240, 172, -120, -86 }, // weapon_peashot_EX_intro_0002
    { 1, 1008,   2, 284, 182, -142, -91 }, // weapon_peashot_EX_intro_0003
    { 0,   2, 715, 462, 190, -231, -95 }, // weapon_peashot_EX_loop_0001
    { 0,   2, 1800, 419, 176, -210, -88 }, // weapon_peashot_EX_loop_0003
    { 0, 1601, 1748, 399, 197, -200, -99 }, // weapon_peashot_EX_loop_0005
    { 0, 772, 1708, 412, 178, -206, -89 }, // weapon_peashot_EX_loop_0007
    { 1, 707,   2, 299, 280, -150, -140 }, // weapon_peashot_ex_death_0001
    { 1,   2,   2, 402, 375, -201, -188 }, // weapon_peashot_ex_death_0003
    { 0, 1233,   2, 489, 434, -245, -217 }, // weapon_peashot_ex_death_0005
    { 0, 711,   2, 520, 465, -260, -233 }, // weapon_peashot_EX_death_0007
    { 0, 1233, 438, 473, 468, -237, -234 }, // weapon_peashot_EX_death_0009
    { 1, 285, 1897, 159, 132, -71, -131 }, // cuphead_duck_0001
    { 0, 1708, 775, 176, 83, -83, -83 }, // cuphead_duck_0004
    { 0, 1851, 1947, 177, 92, -84, -92 }, // cuphead_duck_0006
    { 1, 1246, 1061, 174, 99, -84, -99 }, // cuphead_duck_0008
    { 1, 1000, 1729, 130, 162, -62, -160 }, // cuphead_run_turnaround_0001
    { 2,   2, 324, 122, 159, -60, -154 }, // cuphead_run_turnaround_0002
    { 1, 1666, 1675, 134, 161, -62, -159 }, // cuphead_run_shoot_turnaround_0001
    { 1, 1563, 1175, 132, 170, -60, -165 }, // cuphead_run_shoot_turnaround_0002
    { 0, 1259, 2038, 80,  8, -40,   5 }, // player_jumpShadow_0001
    { 0, 925, 1289, 72,  6, -36,   6 }, // player_jumpShadow_0002
    { 0, 1341, 2041, 63,  5, -32,   7 }, // player_jumpShadow_0003
    { 0, 1406, 2041, 51,  4, -25,   8 }, // player_jumpShadow_0004
    { 0, 1459, 2041, 40,  4, -20,   8 }, // player_jumpShadow_0005
    { 0, 1501, 2041, 31,  4, -15,   8 }, // player_jumpShadow_0006
    { 0, 398, 1978, 22,  4, -10,   8 }, // player_jumpShadow_0007
    { 0, 1483, 2032, 20,  7,  -6,   8 }, // player_jumpShadow_0008
    { 0, 178, 2043, 11,  3,  -5,   8 }, // player_jumpShadow_0009
    { 0, 289, 1978, 107, 35, -58, -14 }, // cuphead_jump_dust_a_0001
    { 0, 1670, 1947, 179, 83, -93, -43 }, // cuphead_jump_dust_a_0003
    { 0, 1259, 1917, 222, 119, -111, -60 }, // cuphead_jump_dust_a_0005
    { 0, 1018, 1917, 239, 129, -125, -70 }, // cuphead_jump_dust_a_0007
    { 1, 707, 284, 248, 149, -126, -75 }, // cuphead_jump_dust_a_0009
    { 0, 925, 1155, 264, 132, -134, -64 }, // cuphead_jump_dust_a_0011
    { 0, 736, 1917, 280, 124, -141, -63 }, // cuphead_jump_dust_a_0013
    { 1, 1946, 197, 97, 126, -27, -44 }, // player_dashDustA_0001
    { 1, 850, 435, 102, 126, -30, -44 }, // player_dashDustA_0003
    { 1, 1099, 561, 118, 193, -48, -112 }, // player_dashDustA_0005
    { 1, 630, 951, 120, 183, -64, -112 }, // player_dashDustA_0007
    { 1, 969, 756, 152, 189, -72, -111 }, // player_dashDustA_0009
    { 1, 381, 553, 132, 194, -81, -112 }, // player_dashDustA_0011
    { 1, 957, 360, 140, 201, -87, -112 }, // player_dashDustA_0013
    { 1, 1830,   2, 211, 193, -116, -103 }, // player_dashDustA_0015
    { 0, 147, 2016, 29, 30, -15, -15 }, // playerDustA_0001
    { 0, 736, 1729, 33, 32, -17, -16 }, // playerDustA_0003
    { 0, 2002, 1331, 44, 40, -22, -20 }, // playerDustA_0005
    { 0, 1176, 469, 50, 48, -25, -24 }, // playerDustA_0007
    { 0, 390, 1138, 58, 62, -29, -31 }, // playerDustA_0009
    { 0, 390, 997, 70, 71, -35, -36 }, // playerDustA_0011
    { 1, 446, 1954, 78, 83, -39, -42 }, // playerDustA_0013
    { 1, 1563, 1082, 90, 80, -45, -40 }, // playerDustA_0015
    { 1, 1946, 325, 99, 83, -50, -42 }, // playerDustA_0017
    { 0, 390, 907, 68, 88, -34, -44 }, // playerDustA_0019
    { 0, 390, 1070, 56, 66, -28, -33 }, // weapon_peashot_spark_0001
    { 1, 1953, 1813, 89, 84, -45, -42 }, // weapon_peashot_spark_0003
    { 1,   2, 1980, 77, 65, -39, -33 }, // weapon_peashot_death_0001
    { 1, 1165, 1506, 162, 160, -81, -80 }, // weapon_peashot_death_0003
    { 1, 1294,   2, 254, 267, -127, -134 }, // weapon_peashot_death_0005
    { 0, 925, 877, 256, 276, -128, -138 }, // weapon_peashot_death_0006
};
