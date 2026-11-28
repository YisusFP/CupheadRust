#pragma once
#include "atlas_types.h"
// Auto-generado (escala Steam 1280x720 + PLAYER_INTRO / PLAYER_GHOST)

const int CUPHEAD_ATLAS_PAGES = 5;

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
    ANIM_PLAYER_INTRO = 40,
    ANIM_PLAYER_GHOST = 41,
    ANIM_EX_CHARGE = 42,
    ANIM_EX_DUST = 43,
    ANIM_COUNT = 44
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
    { 217,  8, 24.0f, true  }, // PEASHOT_EX_LOOP
    { 225,  9, 24.0f, false }, // PEASHOT_EX_DIE
    { 234,  4, 24.0f, false }, // DUCK_START
    { 238,  2, 24.0f, false }, // TURN
    { 240,  2, 24.0f, false }, // TURN_SHOOT
    { 242,  9, 1.0f, false }, // SHADOW
    { 251,  7, 12.0f, false }, // GROUND_DUST
    { 258,  8, 12.8f, false }, // DASH_DUST
    { 266, 10, 12.6f, false }, // RUN_DUST
    { 276,  2, 10.0f, false }, // PEASHOT_MUZZLE
    { 278,  4, 16.0f, false }, // PEASHOT_DIE
    { 282, 28, 24.0f, false }, // PLAYER_INTRO
    { 310, 24, 24.0f, true  }, // PLAYER_GHOST
    { 334,  6, 24.0f, false }, // EX_CHARGE
    { 340, 20, 24.0f, false }, // EX_DUST
};

static const SpriteFrame CUPHEAD_FRAMES[360] = {
    { 3, 1287,  522, 104, 167,  -54, -167 }, // cuphead_idle_0001
    { 2, 1294, 1881, 105, 165,  -55, -165 }, // cuphead_idle_0002
    { 3, 1631, 1859, 106, 162,  -55, -161 }, // cuphead_idle_0003
    { 4,    2, 1117, 106, 157,  -56, -154 }, // cuphead_idle_0004
    { 4,    2, 1733, 108, 150,  -55, -147 }, // cuphead_idle_0005
    { 3, 1335, 1553, 150, 169,  -79, -160 }, // cuphead_run_0001
    { 3, 1878,    2, 134, 162,  -67, -156 }, // cuphead_run_0002
    { 3, 1155, 1035, 124, 171,  -59, -163 }, // cuphead_run_0003
    { 3,  664,  193, 121, 176,  -61, -166 }, // cuphead_run_0004
    { 3,  596, 1374, 123, 183,  -61, -175 }, // cuphead_run_0005
    { 4,    2,  958, 125, 157,  -65, -154 }, // cuphead_run_0006
    { 4,    2,    2, 136, 158,  -75, -154 }, // cuphead_run_0007
    { 3, 1844,  982, 141, 160,  -80, -157 }, // cuphead_run_0008
    { 3, 1466,  168, 134, 164,  -70, -160 }, // cuphead_run_0009
    { 3, 1764, 1308, 127, 159,  -65, -157 }, // cuphead_run_0010
    { 3, 1631, 1695, 126, 162,  -63, -157 }, // cuphead_run_0011
    { 3, 1505,    2, 126, 164,  -60, -162 }, // cuphead_run_0012
    { 4,    2,  162, 135, 158,  -67, -153 }, // cuphead_run_0013
    { 4,  247,  797, 130, 154,  -66, -152 }, // cuphead_run_0014
    { 3, 1896, 1604, 142, 158,  -78, -155 }, // cuphead_run_0015
    { 3, 1352,    2, 151, 164,  -84, -159 }, // cuphead_run_0016
    { 2,   93, 1935,  83,  85,  -36, -115 }, // cuphead_jump_0001
    { 0, 1959, 1747,  84, 116,  -33, -142 }, // cuphead_jump_0002
    { 1, 1954,  934,  82, 114,  -42, -141 }, // cuphead_jump_0003
    { 1, 1954, 1050,  87, 110,  -43, -139 }, // cuphead_jump_0004
    { 2,    2, 1935,  89,  83,  -39, -119 }, // cuphead_jump_0005
    { 1, 1954, 1162,  81, 106,  -39, -120 }, // cuphead_jump_0006
    { 2, 1144, 1930,  94, 115,  -41, -126 }, // cuphead_jump_0007
    { 4,  507,  736,  94, 113,  -38, -122 }, // cuphead_jump_0008
    { 0, 1806, 1947, 176,  73,  -85,  -73 }, // cuphead_duck_idle_0001
    { 1, 1166, 1294, 176,  73,  -85,  -76 }, // cuphead_duck_idle_0002
    { 1,  772, 1736, 175,  80,  -85,  -81 }, // cuphead_duck_idle_0003
    { 1,  595, 1736, 175,  82,  -83,  -84 }, // cuphead_duck_idle_0004
    { 1,  695,  469, 172,  84,  -83,  -88 }, // cuphead_duck_idle_0005
    { 1, 1166, 1120, 290, 172, -176, -161 }, // cuphead_dash_0001
    { 0, 1081, 1511, 318, 165, -201, -159 }, // cuphead_dash_0002
    { 2, 1279,  865, 337, 166, -220, -159 }, // cuphead_dash_0003
    { 2, 1704,  754, 337, 167, -242, -161 }, // cuphead_dash_0004
    { 1,  943,  952, 374, 166, -258, -159 }, // cuphead_dash_0005
    { 2, 1565, 1205, 266, 172, -149, -165 }, // cuphead_dash_0006
    { 3, 1407,  337, 135, 164,  -51, -162 }, // cuphead_shoot_straight_0001
    { 3, 1081,    2, 139, 171,  -55, -169 }, // cuphead_shoot_straight_0002
    { 3, 1222,    2, 128, 167,  -54, -164 }, // cuphead_shoot_straight_0003
    { 3,  562, 1567, 117, 185,  -70, -184 }, // cuphead_shoot_up_0001
    { 3,  790, 1539, 118, 181,  -71, -178 }, // cuphead_shoot_up_0002
    { 3,  653,  972, 117, 181,  -70, -178 }, // cuphead_shoot_up_0003
    { 3, 1678,  496, 137, 161,  -59, -159 }, // cuphead_shoot_diagonal_up_0001
    { 3, 1684,  985, 135, 160,  -61, -159 }, // cuphead_shoot_diagonal_up_0002
    { 3, 1550,  982, 132, 161,  -61, -159 }, // cuphead_shoot_diagonal_up_0003
    { 3, 1482, 1895, 127, 150,  -78, -144 }, // cuphead_parry_0001
    { 4,  401,  470, 139, 136,  -70, -163 }, // cuphead_parry_0003
    { 4,    2,  640, 128, 157,  -47, -160 }, // cuphead_parry_0005
    { 4,  263, 1729, 141, 143,  -58, -126 }, // cuphead_parry_0007
    { 2, 1410, 1785, 126, 206,  -65, -210 }, // cuphead_hit_0001
    { 2, 1184, 1431, 137, 223,  -77, -227 }, // cuphead_hit_0002
    { 0, 1272,  568, 129, 242,  -66, -243 }, // cuphead_hit_0003
    { 2, 1047, 1262, 135, 233,  -73, -235 }, // cuphead_hit_0004
    { 2, 1153, 1705, 139, 223,  -79, -227 }, // cuphead_hit_0005
    { 2, 1872, 1642, 132, 209,  -69, -213 }, // cuphead_hit_0006
    { 1,  805, 1147, 154,  40,  -77,  -20 }, // weapon_peashot_main_0001
    { 1,    2, 1780, 143,  38,  -72,  -19 }, // weapon_peashot_main_0002
    { 1,  147, 1780, 140,  36,  -70,  -18 }, // weapon_peashot_main_0003
    { 1,  648, 1147, 155,  41,  -78,  -21 }, // weapon_peashot_main_0004
    { 0, 1272, 1678, 129,  37,  -65,  -19 }, // weapon_peashot_main_0005
    { 0, 1142,  568, 120,  34,  -60,  -17 }, // weapon_peashot_main_0006
    { 3, 1329, 1763, 151, 169,  -77, -160 }, // cuphead_run_shoot_0001
    { 3, 1844, 1144, 142, 159,  -69, -155 }, // cuphead_run_shoot_0002
    { 3, 1735,  166, 132, 162,  -61, -153 }, // cuphead_run_shoot_0003
    { 3, 1021, 1072, 132, 171,  -61, -160 }, // cuphead_run_shoot_0004
    { 3, 1077, 1869, 132, 176,  -59, -167 }, // cuphead_run_shoot_0005
    { 3, 1148,  527, 137, 169,  -65, -166 }, // cuphead_run_shoot_0006
    { 3, 1659, 1147, 147, 159,  -75, -155 }, // cuphead_run_shoot_0007
    { 3, 1399, 1201, 151, 163,  -80, -160 }, // cuphead_run_shoot_0008
    { 3, 1482, 1724, 147, 169,  -71, -164 }, // cuphead_run_shoot_0009
    { 3, 1844,  493, 140, 161,  -65, -159 }, // cuphead_run_shoot_0010
    { 3, 1534,  503, 133, 163,  -61, -158 }, // cuphead_run_shoot_0011
    { 1, 1319,  952, 135, 166,  -60, -164 }, // cuphead_run_shoot_0012
    { 3,  664,  371, 140, 175,  -66, -171 }, // cuphead_run_shoot_0013
    { 4,  132,  640, 137, 155,  -64, -151 }, // cuphead_run_shoot_0014
    { 3, 1844, 1793, 151, 158,  -78, -155 }, // cuphead_run_shoot_0015
    { 3, 1308,  171, 156, 164,  -83, -158 }, // cuphead_run_shoot_0016
    { 4,    2,  322, 156, 157,  -78, -148 }, // cuphead_run_shoot_diagonal_up_0001
    { 4,  271,  608, 148, 153,  -66, -150 }, // cuphead_run_shoot_diagonal_up_0002
    { 3, 1678,  333, 142, 161,  -61, -153 }, // cuphead_run_shoot_diagonal_up_0003
    { 3, 1158,  867, 143, 165,  -62, -157 }, // cuphead_run_shoot_diagonal_up_0004
    { 3,  887,  899, 138, 171,  -60, -163 }, // cuphead_run_shoot_diagonal_up_0005
    { 3, 1408,  857, 140, 163,  -63, -161 }, // cuphead_run_shoot_diagonal_up_0006
    { 4,    2, 1885, 148, 149,  -74, -144 }, // cuphead_run_shoot_diagonal_up_0007
    { 4,    2, 1429, 151, 150,  -80, -147 }, // cuphead_run_shoot_diagonal_up_0008
    { 4,  110, 1117, 149, 155,  -71, -150 }, // cuphead_run_shoot_diagonal_up_0009
    { 4,  129,  958, 149, 155,  -67, -153 }, // cuphead_run_shoot_diagonal_up_0010
    { 3, 1500, 1366, 146, 162,  -65, -157 }, // cuphead_run_shoot_diagonal_up_0011
    { 3, 1406, 1034, 142, 163,  -62, -161 }, // cuphead_run_shoot_diagonal_up_0012
    { 3, 1375,  691, 140, 164,  -63, -160 }, // cuphead_run_shoot_diagonal_up_0013
    { 4,  115, 1581, 141, 149,  -63, -147 }, // cuphead_run_shoot_diagonal_up_0014
    { 4,  112, 1733, 149, 147,  -75, -144 }, // cuphead_run_shoot_diagonal_up_0015
    { 4,    2, 1276, 155, 151,  -84, -146 }, // cuphead_run_shoot_diagonal_up_0016
    { 0, 1081, 1678, 189,  72,  -82,  -73 }, // cuphead_duck_shoot_0001
    { 0, 1081, 1947, 185,  76,  -81,  -76 }, // cuphead_duck_shoot_0002
    { 2,  920, 1957, 157,  87,  -83,  -87 }, // cuphead_duck_shoot_0003
    { 3,  681, 1559, 107, 183,  -55, -176 }, // cuphead_shoot_down_0001
    { 3, 1158,  698, 107, 167,  -53, -166 }, // cuphead_shoot_down_0002
    { 3,  139,  826, 117, 200,  -61, -170 }, // cuphead_shoot_down_0003
    { 3,  881,  724, 128, 173,  -51, -172 }, // cuphead_shoot_diagonal_down_0001
    { 3, 1027,  862, 129, 171,  -50, -169 }, // cuphead_shoot_diagonal_down_0002
    { 3, 1170,  351, 129, 169,  -53, -167 }, // cuphead_shoot_diagonal_down_0003
    { 1, 1729,    2, 311, 310, -156, -155 }, // Cuphead-ParryEffectA_0001
    { 2,  353, 1633, 299, 299, -150, -150 }, // Cuphead-ParryEffectA_0002
    { 0,    2,  814, 707, 711, -354, -356 }, // Cuphead-ParryEffectB_0001
    { 3, 1669,  659, 136, 161,  -90, -163 }, // cuphead_ex_straight_0001
    { 3, 1844,  656, 137, 161,  -90, -164 }, // cuphead_ex_straight_0002
    { 3, 1735,    2, 141, 162,  -94, -163 }, // cuphead_ex_straight_0003
    { 3, 1393,  515, 139, 164,  -90, -165 }, // cuphead_ex_straight_0004
    { 3, 1517,  681, 134, 163,  -80, -163 }, // cuphead_ex_straight_0005
    { 3,  806,    2, 133, 174,  -62, -173 }, // cuphead_ex_straight_0006
    { 2, 1538, 1785, 205, 135,  -55, -175 }, // cuphead_ex_straight_0007
    { 2,    2,    2, 463, 406, -190, -323 }, // cuphead_ex_straight_0008
    { 2,  467,    2, 457, 418, -191, -336 }, // cuphead_ex_straight_0009
    { 3,  144, 1439, 193, 140,  -58, -185 }, // cuphead_ex_straight_0010
    { 3,  269, 1225, 192, 151,  -57, -197 }, // cuphead_ex_straight_0011
    { 3,  368, 1772, 187, 151,  -57, -197 }, // cuphead_ex_straight_0012
    { 3,  721, 1373, 182, 164,  -65, -206 }, // cuphead_ex_straight_0013
    { 3,  913, 1870, 162, 176,  -60, -205 }, // cuphead_ex_straight_0014
    { 3, 1029, 1691, 149, 176,  -60, -193 }, // cuphead_ex_straight_0015
    { 4,  282,  161, 117, 155,  -66, -157 }, // cuphead_ex_up_0001
    { 4,  159, 1274, 115, 148,  -67, -149 }, // cuphead_ex_up_0002
    { 4,  276, 1264, 113, 146,  -65, -146 }, // cuphead_ex_up_0003
    { 4,    2, 1581, 111, 150,  -61, -150 }, // cuphead_ex_up_0004
    { 4,  132,  797, 113, 155,  -62, -157 }, // cuphead_ex_up_0005
    { 3, 1281, 1034, 123, 165,  -66, -165 }, // cuphead_ex_up_0006
    { 3,  787,  193, 122, 175,  -68, -207 }, // cuphead_ex_up_0007
    { 2,    2,  841, 383, 421, -197, -335 }, // cuphead_ex_up_0008
    { 2,  926,  413, 376, 430, -196, -346 }, // cuphead_ex_up_0009
    { 3,  413,  398, 113, 194,  -66, -236 }, // cuphead_ex_up_00010
    { 2, 1753, 1644, 114, 208,  -66, -252 }, // cuphead_ex_up_00011
    { 2, 1639, 1574, 112, 209,  -62, -255 }, // cuphead_ex_up_00012
    { 2, 1756, 1431, 114, 211,  -64, -258 }, // cuphead_ex_up_00013
    { 2, 1919,  923, 124, 228,  -65, -259 }, // cuphead_ex_up_00014
    { 2, 1927,    2, 114, 248,  -70, -262 }, // cuphead_ex_up_00015
    { 4,  401,  316, 117, 152,  -68, -155 }, // cuphead_ex_diagonal_up_0001
    { 4,  152, 1882, 113, 146,  -65, -148 }, // cuphead_ex_diagonal_up_0002
    { 4,  282, 1412, 114, 143,  -65, -146 }, // cuphead_ex_diagonal_up_0003
    { 4,  391, 1264, 107, 143,  -61, -146 }, // cuphead_ex_diagonal_up_0004
    { 4,  258, 1579, 118, 148,  -62, -148 }, // cuphead_ex_diagonal_up_0005
    { 4,  261, 1115, 135, 147,  -53, -150 }, // cuphead_ex_diagonal_up_0006
    { 3,  896,  546, 172, 141,  -47, -173 }, // cuphead_ex_diagonal_up_0007
    { 2,  460,  422, 427, 409, -175, -315 }, // cuphead_ex_diagonal_up_0008
    { 2,  460,  833, 416, 421, -170, -327 }, // cuphead_ex_diagonal_up_0009
    { 3,  409, 1569, 151, 187,  -38, -223 }, // cuphead_ex_diagonal_up_0010
    { 3,    2, 1643, 152, 193,  -39, -229 }, // cuphead_ex_diagonal_up_0011
    { 3,  265,  413, 146, 197,  -36, -231 }, // cuphead_ex_diagonal_up_0012
    { 3,    2,  209, 138, 204,  -36, -235 }, // cuphead_ex_diagonal_up_0013
    { 2, 1520, 1574, 117, 209,  -42, -236 }, // cuphead_ex_diagonal_up_0014
    { 2, 1294, 1656, 114, 223,  -50, -237 }, // cuphead_ex_diagonal_up_0015
    { 3,  673, 1754, 117, 185,  -64, -185 }, // cuphead_ex_down_0001
    { 3,  339, 1378, 114, 189,  -61, -189 }, // cuphead_ex_down_0002
    { 3,  520,  594, 117, 192,  -66, -192 }, // cuphead_ex_down_0003
    { 3,  122, 1838, 115, 193,  -64, -193 }, // cuphead_ex_down_0004
    { 3,  512,  808, 119, 192,  -67, -192 }, // cuphead_ex_down_0005
    { 3,  528,  398, 134, 191,  -73, -193 }, // cuphead_ex_down_0006
    { 3,  285, 1581, 122, 189,  -77, -175 }, // cuphead_ex_down_0007
    { 1, 1641, 1370, 386, 446, -208, -304 }, // cuphead_ex_down_0008
    { 2, 1373,    2, 390, 443, -210, -304 }, // cuphead_ex_down_0009
    { 3,  923,  353, 125, 172,  -78, -174 }, // cuphead_ex_down_0010
    { 3,  527,    2, 123, 195,  -76, -199 }, // cuphead_ex_down_0011
    { 3,  261,  620, 123, 199,  -76, -207 }, // cuphead_ex_down_0012
    { 3,  156, 1581, 127, 189,  -76, -202 }, // cuphead_ex_down_0013
    { 3,  520, 1002, 131, 184,  -79, -209 }, // cuphead_ex_down_0014
    { 3,  399,    2, 126, 197,  -70, -212 }, // cuphead_ex_down_0015
    { 2, 1942, 1853, 104, 177,  -59, -177 }, // cuphead_ex_diagonal_down_0001
    { 3,  520, 1188, 114, 184,  -65, -183 }, // cuphead_ex_diagonal_down_0002
    { 3,  557, 1758, 114, 186,  -69, -183 }, // cuphead_ex_diagonal_down_0003
    { 3,  758, 1155, 113, 181,  -66, -182 }, // cuphead_ex_diagonal_down_0004
    { 3,  772,  972, 113, 180,  -59, -177 }, // cuphead_ex_diagonal_down_0005
    { 3, 1211, 1763, 116, 170,  -57, -175 }, // cuphead_ex_diagonal_down_0006
    { 4,  401,  161, 147, 153,  -64, -171 }, // cuphead_ex_diagonal_down_0007
    { 2,  878,  845, 399, 415, -191, -313 }, // cuphead_ex_diagonal_down_0008
    { 2, 1304,  447, 398, 416, -191, -317 }, // cuphead_ex_diagonal_down_0009
    { 4,  140,    2, 137, 157,  -62, -186 }, // cuphead_ex_diagonal_down_0010
    { 3, 1759, 1632, 135, 159,  -62, -187 }, // cuphead_ex_diagonal_down_0011
    { 4,  417,    2, 133, 153,  -61, -186 }, // cuphead_ex_diagonal_down_0012
    { 4,    2,  481, 130, 157,  -61, -194 }, // cuphead_ex_diagonal_down_0013
    { 4,    2,  799, 128, 157,  -58, -194 }, // cuphead_ex_diagonal_down_0014
    { 3, 1173, 1208, 118, 171,  -54, -198 }, // cuphead_ex_diagonal_down_0015
    { 4,  552,    2, 136, 122,  -90, -163 }, // cuphead_ex_straight_air_0001
    { 3,  368, 1925, 134, 121,  -90, -164 }, // cuphead_ex_straight_air_0002
    { 2, 1538, 1922, 143, 123,  -94, -163 }, // cuphead_ex_straight_air_0003
    { 4,  160,  321, 155, 129,  -90, -165 }, // cuphead_ex_straight_air_0004
    { 4,  398, 1101, 142, 142,  -80, -164 }, // cuphead_ex_straight_air_0005
    { 4,  139,  162, 141, 157,  -70, -173 }, // cuphead_ex_straight_air_0006
    { 3, 1924, 1466, 119, 127,  -66, -157 }, // cuphead_ex_up_air_0001
    { 4,  392, 1874, 127, 122,  -67, -149 }, // cuphead_ex_up_air_0002
    { 4,  514, 1553, 127, 118,  -66, -147 }, // cuphead_ex_up_air_0003
    { 4,  406, 1701, 127, 122,  -60, -150 }, // cuphead_ex_up_air_0004
    { 4,  378, 1557, 134, 142,  -62, -157 }, // cuphead_ex_up_air_0005
    { 4,  280,  953, 129, 146,  -65, -164 }, // cuphead_ex_up_air_0006
    { 4,  267, 1874, 123, 127,  -69, -155 }, // cuphead_ex_diagonal_up_air_0001
    { 4,  411,  884, 125, 123,  -66, -150 }, // cuphead_ex_diagonal_up_air_0002
    { 4,  531, 1378, 126, 119,  -65, -146 }, // cuphead_ex_diagonal_up_air_0003
    { 4,  379,  763, 126, 119,  -61, -146 }, // cuphead_ex_diagonal_up_air_0004
    { 4,  500, 1245, 130, 131,  -62, -148 }, // cuphead_ex_diagonal_up_air_0005
    { 4,  550,  157, 136, 129,  -53, -150 }, // cuphead_ex_diagonal_up_air_0006
    { 4,  520,  316, 131, 136,  -64, -185 }, // cuphead_ex_down_air_0001
    { 4,  398, 1409, 131, 142,  -61, -189 }, // cuphead_ex_down_air_0002
    { 4,  134,  481, 134, 155,  -66, -192 }, // cuphead_ex_down_air_0003
    { 3,  941,    2, 138, 173,  -68, -194 }, // cuphead_ex_down_air_0004
    { 3,  905, 1333, 139, 177,  -69, -192 }, // cuphead_ex_down_air_0005
    { 3, 1844,  330, 143, 161,  -77, -193 }, // cuphead_ex_down_air_0006
    { 3, 1550,  846, 115, 134,  -60, -177 }, // cuphead_ex_diagonal_down_air_0001
    { 3,  792, 1901, 119, 143,  -64, -183 }, // cuphead_ex_diagonal_down_air_0002
    { 4,  155, 1429, 125, 148,  -70, -183 }, // cuphead_ex_diagonal_down_air_0003
    { 4,  270,  452, 129, 154,  -76, -182 }, // cuphead_ex_diagonal_down_air_0004
    { 3, 1011,  689, 135, 171,  -69, -176 }, // cuphead_ex_diagonal_down_air_0005
    { 4,  279,    2, 136, 157,  -64, -174 }, // cuphead_ex_diagonal_down_air_0006
    { 2, 1745, 1854, 195, 168,  -98,  -84 }, // weapon_peashot_EX_intro_0001
    { 2,  912, 1531, 240, 172, -120,  -86 }, // weapon_peashot_EX_intro_0002
    { 2, 1279, 1033, 284, 182, -142,  -91 }, // weapon_peashot_EX_intro_0003
    { 0,  808,  609, 462, 190, -231,  -95 }, // weapon_peashot_EX_loop_0001
    { 1, 1238, 1840, 391, 181, -196,  -91 }, // weapon_peashot_EX_loop_0002
    { 1,    2, 1840, 419, 176, -210,  -88 }, // weapon_peashot_EX_loop_0003
    { 0, 1523, 1764, 434, 181, -217,  -91 }, // weapon_peashot_EX_loop_0004
    { 1,  837, 1840, 399, 197, -200,  -99 }, // weapon_peashot_EX_loop_0005
    { 1, 1641, 1818, 405, 193, -203,  -97 }, // weapon_peashot_EX_loop_0006
    { 1,  423, 1840, 412, 178, -206,  -89 }, // weapon_peashot_EX_loop_0007
    { 0, 1081, 1764, 440, 176, -220,  -88 }, // weapon_peashot_EX_loop_0008
    { 2, 1618,  923, 299, 280, -150, -140 }, // weapon_peashot_EX_death_0001
    { 2,    2, 1613, 349, 320, -175, -160 }, // weapon_peashot_EX_death_0002
    { 2,  387, 1256, 402, 375, -201, -188 }, // weapon_peashot_EX_death_0003
    { 2,  926,    2, 445, 409, -223, -205 }, // weapon_peashot_EX_death_0004
    { 1, 1463,  934, 489, 434, -245, -217 }, // weapon_peashot_EX_death_0005
    { 1, 1217,    2, 510, 451, -255, -226 }, // weapon_peashot_EX_death_0006
    { 1,  695,    2, 520, 465, -260, -233 }, // weapon_peashot_EX_death_0007
    { 1, 1463,  455, 501, 477, -251, -239 }, // weapon_peashot_EX_death_0008
    { 1, 1166, 1370, 473, 468, -237, -234 }, // weapon_peashot_EX_death_0009
    { 3, 1763, 1470, 159, 132,  -71, -131 }, // cuphead_duck_0001
    { 0, 1628, 1947, 176,  83,  -83,  -83 }, // cuphead_duck_0004
    { 0, 1449, 1947, 177,  92,  -84,  -92 }, // cuphead_duck_0006
    { 1,  949, 1736, 174,  99,  -84,  -99 }, // cuphead_duck_0008
    { 3, 1869,  166, 130, 162,  -62, -160 }, // cuphead_run_turnaround_0001
    { 3, 1924, 1305, 122, 159,  -60, -154 }, // cuphead_run_turnaround_0002
    { 3, 1844,  819, 134, 161,  -62, -159 }, // cuphead_run_shoot_turnaround_0001
    { 3, 1261, 1381, 132, 170,  -60, -165 }, // cuphead_run_shoot_turnaround_0002
    { 0, 1081, 1754,  80,   8,  -40,    5 }, // player_jumpShadow_0001
    { 0, 1163, 1754,  72,   6,  -36,    6 }, // player_jumpShadow_0002
    { 0, 1081, 2041,  63,   5,  -32,    7 }, // player_jumpShadow_0003
    { 0, 1146, 2041,  51,   4,  -25,    8 }, // player_jumpShadow_0004
    { 0, 1199, 2042,  40,   4,  -20,    8 }, // player_jumpShadow_0005
    { 0, 1241, 2042,  31,   4,  -15,    8 }, // player_jumpShadow_0006
    { 0, 1274, 2042,  22,   4,  -10,    8 }, // player_jumpShadow_0007
    { 0, 1081, 2032,  20,   7,   -6,    8 }, // player_jumpShadow_0008
    { 0, 1142,  604,  11,   3,   -5,    8 }, // player_jumpShadow_0009
    { 0, 1272, 1717, 107,  35,  -58,  -14 }, // cuphead_jump_dust_a_0001
    { 0, 1268, 1947, 179,  83,  -93,  -43 }, // cuphead_jump_dust_a_0003
    { 2,  920, 1836, 222, 119, -111,  -60 }, // cuphead_jump_dust_a_0005
    { 2,  912, 1705, 239, 129, -125,  -70 }, // cuphead_jump_dust_a_0007
    { 2, 1765,  287, 248, 149, -126,  -75 }, // cuphead_jump_dust_a_0009
    { 2,  654, 1911, 264, 132, -134,  -64 }, // cuphead_jump_dust_a_0011
    { 1, 1729,  314, 280, 124, -141,  -63 }, // cuphead_jump_dust_a_0013
    { 4,  421,  608,  97, 126,  -27,  -44 }, // player_dashDustA_0001
    { 2, 1410, 1652, 102, 126,  -30,  -44 }, // player_dashDustA_0003
    { 3,    2, 1838, 118, 193,  -48, -112 }, // player_dashDustA_0005
    { 3,  636, 1188, 120, 183,  -64, -112 }, // player_dashDustA_0007
    { 3,  652,    2, 152, 189,  -72, -111 }, // player_dashDustA_0009
    { 3,  386,  612, 132, 194,  -81, -112 }, // player_dashDustA_0011
    { 3,    2, 1440, 140, 201,  -87, -112 }, // player_dashDustA_0013
    { 2, 1543, 1379, 211, 193, -116, -103 }, // player_dashDustA_0015
    { 0, 2017,    2,  29,  30,  -15,  -15 }, // playerDustA_0001
    { 0, 2010,  583,  33,  32,  -17,  -16 }, // playerDustA_0003
    { 0, 1984, 2000,  44,  40,  -22,  -20 }, // playerDustA_0005
    { 1,  289, 1780,  50,  48,  -25,  -24 }, // playerDustA_0007
    { 1,  961, 1120,  58,  62,  -29,  -31 }, // playerDustA_0009
    { 1, 1344, 1294,  70,  71,  -35,  -36 }, // playerDustA_0011
    { 1, 1966,  440,  78,  83,  -39,  -42 }, // playerDustA_0013
    { 1, 1954, 1270,  90,  80,  -45,  -40 }, // playerDustA_0015
    { 2,  791, 1531,  99,  83,  -50,  -42 }, // playerDustA_0017
    { 1,  869,  469,  68,  88,  -34,  -44 }, // playerDustA_0019
    { 0, 1984, 1932,  56,  66,  -28,  -33 }, // weapon_peashot_spark_0001
    { 2, 1184, 1262,  89,  84,  -45,  -42 }, // weapon_peashot_spark_0003
    { 0, 1959, 1865,  77,  65,  -39,  -33 }, // weapon_peashot_death_0001
    { 3, 1487, 1533, 162, 160,  -81,  -80 }, // weapon_peashot_death_0003
    { 2,  791, 1262, 254, 267, -127, -134 }, // weapon_peashot_death_0005
    { 2,  654, 1633, 256, 276, -128, -138 }, // weapon_peashot_death_0006
    { 3, 1602,  168, 101, 163,  -50, -163 }, // cuphead_intro_a_0001
    { 3, 1303,  867, 103, 165,  -53, -165 }, // cuphead_intro_a_0002
    { 3, 1293, 1201, 104, 164,  -54, -164 }, // cuphead_intro_a_0003
    { 3, 1684,  822, 111, 161,  -57, -162 }, // cuphead_intro_a_0004
    { 3, 1651, 1470, 110, 160,  -57, -161 }, // cuphead_intro_a_0005
    { 3, 1633,    2, 100, 163,  -52, -163 }, // cuphead_intro_a_0006
    { 3, 1395, 1367, 103, 164,  -54, -162 }, // cuphead_intro_a_0007
    { 3, 1301,  346, 104, 167,  -55, -165 }, // cuphead_intro_a_0008
    { 3, 1267,  698, 106, 167,  -57, -166 }, // cuphead_intro_a_0009
    { 3,  806,  370, 115, 174,  -61, -173 }, // cuphead_intro_a_0010
    { 3, 1188,  175, 118, 169,  -61, -169 }, // cuphead_intro_a_0011
    { 3, 1046, 1245, 125, 171,  -67, -171 }, // cuphead_intro_a_0012
    { 3, 1050,  353, 118, 172,  -62, -173 }, // cuphead_intro_a_0013
    { 3, 1140, 1418, 119, 171,  -64, -171 }, // cuphead_intro_a_0014
    { 3,  777,  548, 117, 174,  -62, -173 }, // cuphead_intro_a_0015
    { 3, 1072,  177, 114, 172,  -58, -173 }, // cuphead_intro_a_0016
    { 3,  913, 1691, 114, 177,  -58, -176 }, // cuphead_intro_a_0017
    { 3,  910, 1512, 115, 177,  -60, -177 }, // cuphead_intro_a_0018
    { 3, 1027, 1512, 111, 177,  -56, -180 }, // cuphead_intro_a_0019
    { 3,  773,  774, 106, 179,  -53, -181 }, // cuphead_intro_a_0020
    { 3,  792, 1722, 119, 177,  -51, -178 }, // cuphead_intro_a_0021
    { 3,  873, 1154, 146, 177,  -64, -177 }, // cuphead_intro_a_0022
    { 3,  911,  178, 159, 173,  -68, -175 }, // cuphead_intro_a_0023
    { 3, 1180, 1591, 153, 170,  -72, -172 }, // cuphead_intro_a_0024
    { 3, 1544,  334, 132, 163,  -64, -162 }, // cuphead_intro_a_0025
    { 3, 1648, 1308, 114, 160,  -57, -161 }, // cuphead_intro_a_0026
    { 3, 1552, 1145, 105, 161,  -53, -163 }, // cuphead_intro_a_0027
    { 3, 1739, 1859, 103, 162,  -52, -161 }, // cuphead_intro_a_0028
    { 3,  129,    2, 137, 204,  -63, -202 }, // cuphead_ghost_0001
    { 3,    2,  415, 132, 204,  -60, -202 }, // cuphead_ghost_0002
    { 3,    2, 1032, 128, 202,  -55, -203 }, // cuphead_ghost_0003
    { 3,    2,    2, 125, 205,  -55, -203 }, // cuphead_ghost_0004
    { 3,  142,  208, 125, 203,  -56, -204 }, // cuphead_ghost_0005
    { 3,  132, 1032, 125, 200,  -59, -202 }, // cuphead_ghost_0006
    { 3,  269,  206, 131, 197,  -64, -199 }, // cuphead_ghost_0007
    { 3,  258,  826, 129, 199,  -59, -200 }, // cuphead_ghost_0008
    { 3,    2,  827, 135, 203,  -58, -202 }, // cuphead_ghost_0009
    { 3,  268,    2, 129, 202,  -52, -201 }, // cuphead_ghost_0010
    { 3,  131,  621, 128, 203,  -49, -201 }, // cuphead_ghost_0011
    { 3,  136,  415, 127, 203,  -46, -200 }, // cuphead_ghost_0012
    { 3,    2, 1236, 125, 202,  -43, -202 }, // cuphead_ghost_0013
    { 3,    2,  621, 127, 204,  -45, -201 }, // cuphead_ghost_0014
    { 3,  259, 1027, 119, 196,  -42, -199 }, // cuphead_ghost_0015
    { 3,  389,  808, 121, 192,  -41, -198 }, // cuphead_ghost_0016
    { 3,  541,  199, 121, 191,  -40, -198 }, // cuphead_ghost_0017
    { 3,  239, 1772, 127, 189,  -40, -197 }, // cuphead_ghost_0018
    { 3,  639,  591, 136, 181,  -49, -196 }, // cuphead_ghost_0019
    { 3,  633,  788, 138, 182,  -54, -195 }, // cuphead_ghost_0020
    { 3,  455, 1378, 139, 187,  -58, -197 }, // cuphead_ghost_0021
    { 3,  380, 1027, 138, 192,  -59, -197 }, // cuphead_ghost_0022
    { 3,  402,  201, 137, 195,  -61, -197 }, // cuphead_ghost_0023
    { 3,  129, 1236, 138, 201,  -62, -200 }, // cuphead_ghost_0024
    { 0,    2,    2, 804, 810, -402, -405 }, // ex_charge_up_0001
    { 0,  711,  814, 691, 695, -346, -348 }, // ex_charge_up_0002
    { 0,  554, 1527, 525, 515, -263, -258 }, // ex_charge_up_0003
    { 2, 1704,  447, 341, 305, -171, -153 }, // ex_charge_up_0004
    { 2, 1833, 1205, 191, 224,  -96, -112 }, // ex_charge_up_0005
    { 2, 1323, 1431, 195, 219,  -98, -110 }, // ex_charge_up_0006
    { 2, 1279, 1217, 262, 190,  -51, -101 }, // weapon_ex_dust_a_0001
    { 2,    2, 1264, 373, 347, -129, -207 }, // weapon_ex_dust_a_0002
    { 2,    2,  410, 456, 429, -183, -227 }, // weapon_ex_dust_a_0003
    { 1,  943,  469, 518, 481, -233, -257 }, // weapon_ex_dust_a_0004
    { 0,    2, 1527, 550, 507, -257, -265 }, // weapon_ex_dust_a_0005
    { 1,  595, 1190, 569, 544, -260, -288 }, // weapon_ex_dust_a_0006
    { 1,    2, 1198, 591, 580, -278, -302 }, // weapon_ex_dust_a_0007
    { 0, 1404,  583, 604, 574, -292, -296 }, // weapon_ex_dust_a_0008
    { 0, 1404,    2, 611, 579, -296, -300 }, // weapon_ex_dust_a_0009
    { 1,    2,    2, 392, 599, -304, -307 }, // weapon_ex_dust_a_0010
    { 0, 1404, 1159, 329, 603, -314, -307 }, // weapon_ex_dust_a_0011
    { 0,  808,    2, 332, 605, -317, -310 }, // weapon_ex_dust_a_0012
    { 1,    2,  603, 330, 593, -318, -306 }, // weapon_ex_dust_a_0013
    { 1,  334,  603, 312, 585, -313, -298 }, // weapon_ex_dust_a_0014
    { 0, 1735, 1159, 302, 586, -314, -298 }, // weapon_ex_dust_a_0015
    { 1,  396,    2, 297, 580, -312, -295 }, // weapon_ex_dust_a_0016
    { 1,  648,  584, 293, 561, -310, -291 }, // weapon_ex_dust_a_0017
    { 0, 1142,    2, 240, 564, -312, -295 }, // weapon_ex_dust_a_0018
    { 2, 1765,    2, 160, 283, -312,  -36 }, // weapon_ex_dust_a_0019
    { 2, 1872, 1431, 147, 209, -310,  -37 }, // weapon_ex_dust_a_0020
};
