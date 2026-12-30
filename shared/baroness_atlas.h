#pragma once
#include "atlas_types.h"
// tools/pack_baroness_atlas.py y tools/add_baroness_art.py
namespace baroness_art {
constexpr int pages = 13;
enum Clip { GumBody0, GumLid0, GumBody1, GumLid1, GumBody2, GumLid2, GumBody3, GumLid3, GumBody4, GumLid4, GumBody5, GumLid5, GumBody6, GumLid6, GumBody7, GumLid7, GumBody8, GumLid8, GumBody9, GumLid9, GumBody10, GumLid10, GumLegs, GumShadow, GumDust, GumBroken, GumBrokenTurn, GumSpark, GumHead, WaffleFlap, WaffleTurn, WaffleTuck, WaffleTuckLoop, WaffleBurst, WaffleReturn, WaffleMouth, WafflePart0, WafflePart1, WafflePart2, WafflePart3, WafflePart4, WafflePart5, WafflePart6, WafflePart7, WaffleDead, WaffleDeadMouth, WaffleSplit, WaffleReform, CornTurnA, CornBetween, CornTurnB, CornTurnEnd, CornDeathStart, CornDeath, TinyAppear, Tiny, TinyDeath, CakeStart, CakeUp, CakeCurl, CakeFall, CakeFlat, CakeHold, CakeDeath, SplashA, SplashB, SplashC, Jaw, JawTurn, JawDeath, JawGhost, MiniBlue, MiniBlueTurn, MiniBlueDie, MiniBlueDie2, MiniRed, MiniRedTurn, MiniRedDie, MiniRedDie2, Bean, BeanDie, PinkBean, PinkBeanDie, Pop0, PopFx0, Pop1, PopFx1, Pop2, PopFx2, Ball0, BallDie0, Ball1, BallDie1, Ball2, BallDie2, Ball3, BallDie3, Ball4, BallDie4, Ball5, BallDie5, BallTrail, Head, Mint, MintShine, MintShadow, Platform, FlapL, FlapR, FlapFastL, FlapFastR, Sweat, WafflePain, WaffleTrail, WaffleTrailDie, BeanDieB, PinkBeanDieB, Poof };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 24.00000f, false}, // GumBody0
    {1, 1, 24.00000f, false}, // GumLid0
    {2, 3, 24.00000f, false}, // GumBody1
    {5, 3, 24.00000f, false}, // GumLid1
    {8, 2, 24.00000f, true}, // GumBody2
    {10, 2, 24.00000f, true}, // GumLid2
    {12, 5, 24.00000f, false}, // GumBody3
    {17, 5, 24.00000f, false}, // GumLid3
    {22, 10, 24.00000f, false}, // GumBody4
    {32, 10, 24.00000f, false}, // GumLid4
    {42, 3, 24.00000f, false}, // GumBody5
    {45, 3, 24.00000f, false}, // GumLid5
    {48, 4, 24.00000f, false}, // GumBody6
    {52, 4, 24.00000f, false}, // GumLid6
    {56, 2, 24.00000f, true}, // GumBody7
    {58, 2, 24.00000f, true}, // GumLid7
    {60, 5, 24.00000f, false}, // GumBody8
    {65, 5, 24.00000f, false}, // GumLid8
    {70, 3, 24.00000f, false}, // GumBody9
    {73, 3, 24.00000f, false}, // GumLid9
    {76, 10, 24.00000f, false}, // GumBody10
    {86, 10, 24.00000f, false}, // GumLid10
    {96, 7, 24.00000f, true}, // GumLegs
    {103, 7, 24.00000f, true}, // GumShadow
    {110, 11, 24.00000f, true}, // GumDust
    {121, 11, 24.00000f, true}, // GumBroken
    {132, 9, 24.00000f, false}, // GumBrokenTurn
    {141, 8, 24.00000f, true}, // GumSpark
    {149, 19, 24.00000f, false}, // GumHead
    {168, 9, 24.00000f, true}, // WaffleFlap
    {177, 10, 24.00000f, false}, // WaffleTurn
    {187, 9, 24.00000f, false}, // WaffleTuck
    {196, 2, 24.00000f, true}, // WaffleTuckLoop
    {198, 5, 24.00000f, false}, // WaffleBurst
    {203, 15, 24.00000f, false}, // WaffleReturn
    {218, 9, 24.00000f, true}, // WaffleMouth
    {227, 9, 24.00000f, true}, // WafflePart0
    {236, 9, 24.00000f, true}, // WafflePart1
    {245, 3, 12.00000f, true}, // WafflePart2
    {248, 3, 12.00000f, true}, // WafflePart3
    {251, 3, 12.00000f, true}, // WafflePart4
    {254, 3, 12.00000f, true}, // WafflePart5
    {257, 3, 12.00000f, true}, // WafflePart6
    {260, 3, 12.00000f, true}, // WafflePart7
    {263, 21, 24.00000f, false}, // WaffleDead
    {284, 21, 24.00000f, false}, // WaffleDeadMouth
    {305, 11, 24.00000f, false}, // WaffleSplit
    {316, 13, 24.00000f, false}, // WaffleReform
    {329, 32, 24.00000f, false}, // CornTurnA
    {361, 7, 24.00000f, false}, // CornBetween
    {368, 4, 24.00000f, false}, // CornTurnB
    {372, 7, 24.00000f, false}, // CornTurnEnd
    {379, 12, 24.00000f, false}, // CornDeathStart
    {391, 24, 24.00000f, true}, // CornDeath
    {415, 10, 24.00000f, false}, // TinyAppear
    {425, 21, 24.00000f, true}, // Tiny
    {446, 17, 24.00000f, false}, // TinyDeath
    {463, 3, 24.00000f, false}, // CakeStart
    {466, 8, 24.00000f, false}, // CakeUp
    {474, 16, 24.00000f, false}, // CakeCurl
    {490, 5, 24.00000f, false}, // CakeFall
    {495, 6, 24.00000f, false}, // CakeFlat
    {501, 2, 24.00000f, true}, // CakeHold
    {503, 45, 24.00000f, false}, // CakeDeath
    {548, 12, 24.00000f, false}, // SplashA
    {560, 11, 24.00000f, false}, // SplashB
    {571, 11, 24.00000f, false}, // SplashC
    {582, 12, 24.00000f, true}, // Jaw
    {594, 10, 24.00000f, false}, // JawTurn
    {604, 156, 24.00000f, false}, // JawDeath
    {760, 3, 24.00000f, true}, // JawGhost
    {763, 3, 12.00000f, true}, // MiniBlue
    {766, 5, 12.00000f, false}, // MiniBlueTurn
    {771, 5, 24.00000f, false}, // MiniBlueDie
    {776, 5, 12.00000f, false}, // MiniBlueDie2
    {781, 3, 12.00000f, true}, // MiniRed
    {784, 5, 12.00000f, false}, // MiniRedTurn
    {789, 5, 24.00000f, false}, // MiniRedDie
    {794, 5, 12.00000f, false}, // MiniRedDie2
    {799, 7, 24.00000f, true}, // Bean
    {806, 4, 24.00000f, false}, // BeanDie
    {810, 7, 24.00000f, true}, // PinkBean
    {817, 4, 24.00000f, false}, // PinkBeanDie
    {821, 28, 24.00000f, true}, // Pop0
    {849, 28, 24.00000f, true}, // PopFx0
    {877, 28, 24.00000f, true}, // Pop1
    {905, 28, 24.00000f, true}, // PopFx1
    {933, 28, 24.00000f, true}, // Pop2
    {961, 28, 24.00000f, true}, // PopFx2
    {989, 3, 12.00000f, true}, // Ball0
    {992, 10, 24.00000f, false}, // BallDie0
    {1002, 3, 12.00000f, true}, // Ball1
    {1005, 10, 24.00000f, false}, // BallDie1
    {1015, 3, 12.00000f, true}, // Ball2
    {1018, 8, 24.00000f, false}, // BallDie2
    {1026, 3, 12.00000f, true}, // Ball3
    {1029, 8, 24.00000f, false}, // BallDie3
    {1037, 3, 12.00000f, true}, // Ball4
    {1040, 8, 24.00000f, false}, // BallDie4
    {1048, 3, 12.00000f, true}, // Ball5
    {1051, 7, 24.00000f, false}, // BallDie5
    {1058, 7, 24.00000f, false}, // BallTrail
    {1065, 5, 24.00000f, true}, // Head
    {1070, 31, 24.00000f, true}, // Mint
    {1101, 3, 24.00000f, true}, // MintShine
    {1104, 3, 24.00000f, true}, // MintShadow
    {1107, 3, 12.00000f, true}, // Platform
    {1110, 7, 24.00000f, true}, // FlapL
    {1117, 7, 24.00000f, true}, // FlapR
    {1124, 5, 24.00000f, true}, // FlapFastL
    {1129, 5, 24.00000f, true}, // FlapFastR
    {1134, 10, 24.00000f, false}, // Sweat
    {1144, 14, 24.00000f, true}, // WafflePain
    {1158, 15, 24.00000f, true}, // WaffleTrail
    {1173, 3, 24.00000f, true}, // WaffleTrailDie
    {1176, 4, 24.00000f, false}, // BeanDieB
    {1180, 4, 24.00000f, false}, // PinkBeanDieB
    {1184, 14, 24.00000f, false}, // Poof
};
static constexpr SpriteFrame frames[] = {
    { 8, 1542, 1334, 139, 274, -66, -152 }, // gumball_body_run_0001
    { 5, 1383, 1982, 72, 57, -17, -183 }, // gumball_lid_closed_0001
    { 8, 1401, 746, 134, 277, -65, -159 }, // gumball_body_run_0002
    { 8, 1256, 2, 133, 282, -62, -162 }, // gumball_body_run_0003
    { 2, 1871, 1407, 135, 286, -63, -163 }, // gumball_body_run_0004
    { 9, 353, 1030, 69, 61, -14, -193 }, // gumball_lid_closed_0002
    { 11, 155, 1232, 65, 60, -7, -195 }, // gumball_lid_closed_0003
    { 8, 1474, 1465, 66, 61, -4, -195 }, // gumball_lid_closed_0004
    { 7, 1501, 1201, 133, 284, -61, -164 }, // gumball_body_run_0005
    { 8, 1121, 2, 133, 283, -61, -165 }, // gumball_body_run_0006
    { 11, 153, 1314, 65, 62, -6, -196 }, // gumball_lid_closed_0005
    { 10, 1505, 1985, 67, 61, -5, -197 }, // gumball_lid_closed_0006
    { 8, 1402, 285, 136, 279, -64, -160 }, // gumball_body_run_0007
    { 8, 1400, 1533, 140, 275, -68, -157 }, // gumball_body_run_0008
    { 9, 140, 822, 140, 270, -68, -154 }, // gumball_body_run_0009
    { 9, 2, 549, 140, 271, -68, -153 }, // gumball_body_run_0010
    { 9, 2, 822, 136, 271, -65, -155 }, // gumball_body_run_0011
    { 10, 1590, 1983, 65, 63, -8, -192 }, // gumball_lid_closed_0007
    { 7, 705, 1096, 71, 57, -17, -189 }, // gumball_lid_closed_0008
    { 9, 1160, 1163, 69, 61, -16, -190 }, // gumball_lid_closed_0009
    { 9, 1596, 1334, 70, 59, -14, -186 }, // gumball_lid_closed_0010
    { 5, 1309, 1982, 72, 58, -18, -186 }, // gumball_lid_closed_0011
    { 8, 1401, 1057, 135, 275, -60, -153 }, // gumball_body_turn_0001
    { 8, 1880, 1077, 138, 274, -61, -150 }, // gumball_body_turn_0002
    { 8, 1257, 1533, 141, 275, -64, -147 }, // gumball_body_turn_0003
    { 9, 2, 276, 141, 271, -60, -146 }, // gumball_body_turn_0004
    { 7, 858, 847, 141, 306, -62, -179 }, // gumball_body_turn_0005
    { 8, 1542, 1057, 140, 275, -63, -147 }, // gumball_body_turn_0006
    { 8, 1864, 2, 137, 276, -62, -150 }, // gumball_body_turn_0007
    { 8, 1252, 780, 138, 278, -64, -154 }, // gumball_body_turn_0008
    { 8, 983, 2, 136, 283, -64, -160 }, // gumball_body_turn_0009
    { 7, 1501, 1201, 133, 284, -61, -164 }, // gumball_body_run_0005
    { 7, 1523, 1990, 66, 56, -13, -193 }, // gumball_lid_turn_closed_0001
    { 6, 1978, 619, 68, 52, -24, -186 }, // gumball_lid_turn_closed_0002
    { 6, 701, 1273, 71, 52, -27, -184 }, // gumball_lid_turn_closed_0003
    { 6, 1465, 501, 71, 50, -26, -181 }, // gumball_lid_turn_closed_0004
    { 3, 593, 1995, 75, 49, -32, -180 }, // gumball_lid_turn_closed_0005
    { 6, 1954, 855, 72, 54, -34, -186 }, // gumball_lid_turn_closed_0006
    { 7, 582, 1096, 70, 55, -36, -187 }, // gumball_lid_turn_closed_0007
    { 9, 1299, 335, 70, 64, -44, -196 }, // gumball_lid_turn_closed_0008
    { 9, 1231, 1163, 68, 61, -47, -197 }, // gumball_lid_turn_closed_0009
    { 11, 153, 1314, 65, 62, -6, -196 }, // gumball_lid_closed_0005
    { 8, 1401, 746, 134, 277, -65, -159 }, // gumball_body_run_0002
    { 8, 1256, 2, 133, 282, -62, -162 }, // gumball_body_run_0003
    { 2, 1871, 1407, 135, 286, -63, -163 }, // gumball_body_run_0004
    { 6, 1124, 633, 74, 65, -14, -193 }, // gumball_lid_trans_open_0001
    { 9, 1955, 696, 91, 82, -11, -208 }, // gumball_lid_trans_open_0002
    { 8, 1980, 894, 65, 89, 19, -213 }, // gumball_lid_trans_open_0003
    { 8, 1542, 1334, 139, 274, -66, -152 }, // gumball_body_run_0001
    { 8, 1401, 746, 134, 277, -65, -159 }, // gumball_body_run_0002
    { 8, 1256, 2, 133, 282, -62, -162 }, // gumball_body_run_0003
    { 2, 1871, 1407, 135, 286, -63, -163 }, // gumball_body_run_0004
    { 10, 1543, 1562, 78, 74, 0, -190 }, // gumball_lid_open_0001
    { 11, 152, 1156, 74, 74, 6, -200 }, // gumball_lid_open_0002
    { 11, 79, 1158, 71, 75, 10, -204 }, // gumball_lid_open_0003
    { 11, 84, 1079, 70, 75, 13, -205 }, // gumball_lid_open_0004
    { 7, 1501, 1201, 133, 284, -61, -164 }, // gumball_body_run_0005
    { 8, 1121, 2, 133, 283, -61, -165 }, // gumball_body_run_0006
    { 11, 2, 1725, 69, 79, 16, -206 }, // gumball_lid_open_0005
    { 11, 156, 1079, 73, 74, 10, -207 }, // gumball_lid_open_0006
    { 8, 1402, 285, 136, 279, -64, -160 }, // gumball_body_run_0007
    { 8, 1400, 1533, 140, 275, -68, -157 }, // gumball_body_run_0008
    { 9, 140, 822, 140, 270, -68, -154 }, // gumball_body_run_0009
    { 9, 2, 549, 140, 271, -68, -153 }, // gumball_body_run_0010
    { 9, 2, 822, 136, 271, -65, -155 }, // gumball_body_run_0011
    { 11, 153, 1963, 74, 77, 5, -201 }, // gumball_lid_open_0007
    { 11, 77, 1320, 74, 75, 3, -196 }, // gumball_lid_open_0008
    { 7, 918, 1974, 79, 72, -2, -192 }, // gumball_lid_open_0009
    { 2, 1944, 1097, 98, 288, -2, -192 }, // gumball_lid_open_0010
    { 7, 1078, 1974, 75, 72, -1, -193 }, // gumball_lid_open_0011
    { 8, 1402, 285, 136, 279, -64, -160 }, // gumball_body_run_0007
    { 8, 1400, 1533, 140, 275, -68, -157 }, // gumball_body_run_0008
    { 9, 140, 822, 140, 270, -68, -154 }, // gumball_body_run_0009
    { 9, 739, 174, 77, 93, 3, -212 }, // gumball_lid_trans_close_0001
    { 10, 401, 1035, 69, 83, -8, -205 }, // gumball_lid_trans_close_0002
    { 4, 411, 1516, 75, 52, -19, -178 }, // gumball_lid_trans_close_0003
    { 8, 1401, 1057, 135, 275, -60, -153 }, // gumball_body_turn_0001
    { 8, 1880, 1077, 138, 274, -61, -150 }, // gumball_body_turn_0002
    { 8, 1257, 1533, 141, 275, -64, -147 }, // gumball_body_turn_0003
    { 9, 2, 276, 141, 271, -60, -146 }, // gumball_body_turn_0004
    { 7, 858, 847, 141, 306, -62, -179 }, // gumball_body_turn_0005
    { 8, 1542, 1057, 140, 275, -63, -147 }, // gumball_body_turn_0006
    { 8, 1864, 2, 137, 276, -62, -150 }, // gumball_body_turn_0007
    { 8, 1252, 780, 138, 278, -64, -154 }, // gumball_body_turn_0008
    { 8, 983, 2, 136, 283, -64, -160 }, // gumball_body_turn_0009
    { 2, 1871, 1407, 135, 286, -63, -163 }, // gumball_body_run_0004
    { 11, 2, 1806, 64, 79, -9, -204 }, // gumball_lid_turn_open_0001
    { 9, 282, 1030, 69, 62, -28, -200 }, // gumball_lid_turn_open_0002
    { 5, 1233, 1982, 74, 59, -35, -196 }, // gumball_lid_turn_open_0003
    { 4, 1694, 1036, 79, 59, -39, -193 }, // gumball_lid_turn_open_0004
    { 4, 1612, 1036, 80, 57, -38, -189 }, // gumball_lid_turn_open_0005
    { 8, 1401, 1465, 71, 63, -41, -198 }, // gumball_lid_turn_open_0006
    { 10, 588, 1216, 69, 68, -48, -203 }, // gumball_lid_turn_open_0007
    { 8, 578, 1651, 67, 72, -63, -209 }, // gumball_lid_turn_open_0008
    { 11, 77, 1397, 64, 73, -70, -208 }, // gumball_lid_turn_open_0009
    { 11, 84, 1079, 70, 75, 13, -205 }, // gumball_lid_open_0004
    { 3, 1786, 1931, 211, 109, -103, 93 }, // gumball_legs_0005
    { 9, 1467, 1870, 238, 164, -140, 33 }, // gumball_legs_0006
    { 8, 1529, 1903, 222, 142, -110, 64 }, // gumball_legs_0007
    { 9, 197, 1901, 173, 135, -84, 67 }, // gumball_legs_0008
    { 9, 2, 1901, 193, 134, -102, 63 }, // gumball_legs_0009
    { 8, 1753, 1902, 197, 140, -94, 60 }, // gumball_legs_0010
    { 6, 352, 1327, 163, 98, -72, 99 }, // gumball_legs_0011
    { 0, 1090, 513, 164, 17, -83, 190 }, // gumball_legs_shadow_0005
    { 0, 1589, 2012, 181, 14, -102, 192 }, // gumball_legs_shadow_0006
    { 0, 1589, 2028, 179, 18, -97, 189 }, // gumball_legs_shadow_0007
    { 0, 1090, 532, 161, 15, -89, 188 }, // gumball_legs_shadow_0008
    { 0, 1772, 2012, 157, 14, -85, 189 }, // gumball_legs_shadow_0009
    { 0, 1770, 2028, 172, 13, -93, 193 }, // gumball_legs_shadow_0010
    { 0, 1555, 513, 134, 18, -61, 192 }, // gumball_legs_shadow_0011
    { 6, 1284, 1820, 330, 173, -172, -86 }, // gumball_feet_dust_0001
    { 8, 196, 301, 296, 182, -138, -87 }, // gumball_feet_dust_0002
    { 2, 516, 1921, 316, 114, -147, -23 }, // gumball_feet_dust_0003
    { 6, 261, 1791, 344, 127, -163, -32 }, // gumball_feet_dust_0004
    { 6, 2, 1317, 348, 138, -165, -44 }, // gumball_feet_dust_0005
    { 6, 558, 226, 348, 142, -170, -54 }, // gumball_feet_dust_0006
    { 6, 201, 244, 355, 153, -172, -60 }, // gumball_feet_dust_0007
    { 6, 201, 399, 354, 156, -173, -67 }, // gumball_feet_dust_0008
    { 6, 2, 601, 355, 157, -176, -72 }, // gumball_feet_dust_0009
    { 5, 1331, 1395, 362, 155, -178, -77 }, // gumball_feet_dust_0010
    { 6, 1380, 2, 339, 161, -176, -83 }, // gumball_feet_dust_0011
    { 5, 1489, 398, 90, 191, -59, -69 }, // death_gumball_body_run_0001
    { 3, 1028, 1864, 84, 180, -58, -61 }, // death_gumball_body_run_0002
    { 5, 1331, 1552, 94, 188, -57, -68 }, // death_gumball_body_run_0003
    { 6, 1380, 165, 86, 178, -58, -57 }, // death_gumball_body_run_0004
    { 3, 1028, 1670, 83, 192, -54, -71 }, // death_gumball_body_run_0005
    { 5, 1969, 384, 77, 188, -50, -70 }, // death_gumball_body_run_0006
    { 6, 1948, 1477, 78, 175, -47, -55 }, // death_gumball_body_run_0007
    { 5, 1695, 1377, 78, 173, -49, -55 }, // death_gumball_body_run_0008
    { 6, 1948, 1654, 75, 175, -48, -59 }, // death_gumball_body_run_0009
    { 6, 1037, 1265, 78, 170, -49, -52 }, // death_gumball_body_run_0010
    { 6, 1566, 501, 79, 170, -50, -54 }, // death_gumball_body_run_0011
    { 4, 1979, 1442, 67, 177, -34, -54 }, // death_gumball_body_turn_0001
    { 4, 1979, 1621, 65, 177, -32, -52 }, // death_gumball_body_turn_0002
    { 6, 1954, 673, 78, 180, -43, -52 }, // death_gumball_body_turn_0003
    { 6, 701, 1094, 69, 177, -30, -50 }, // death_gumball_body_turn_0004
    { 2, 1871, 1097, 71, 308, -33, -180 }, // death_gumball_body_turn_0005
    { 6, 1978, 339, 68, 177, -27, -50 }, // death_gumball_body_turn_0006
    { 3, 1141, 1320, 69, 179, -24, -52 }, // death_gumball_body_turn_0007
    { 5, 1489, 787, 75, 179, -28, -54 }, // death_gumball_body_turn_0008
    { 3, 1141, 1137, 74, 181, -19, -57 }, // death_gumball_body_turn_0009
    { 4, 227, 1516, 98, 62, -62, 3 }, // gumball_head_spark_0001
    { 9, 680, 623, 119, 91, -69, -30 }, // gumball_head_spark_0002
    { 9, 823, 428, 147, 100, -79, -44 }, // gumball_head_spark_0003
    { 6, 1115, 1930, 167, 99, -90, -55 }, // gumball_head_spark_0004
    { 2, 1225, 1953, 189, 92, -98, -62 }, // gumball_head_spark_0005
    { 2, 1030, 1953, 193, 83, -97, -58 }, // gumball_head_spark_0006
    { 2, 834, 1953, 194, 77, -97, -58 }, // gumball_head_spark_0007
    { 0, 2, 1981, 189, 64, -96, -58 }, // gumball_head_spark_0008
    { 10, 661, 1102, 185, 185, -102, -81 }, // gumball_head_explode_0001
    { 8, 1540, 522, 278, 256, -134, -129 }, // gumball_head_explode_0002
    { 5, 1229, 1028, 336, 365, -165, -210 }, // gumball_head_explode_0003
    { 4, 1612, 567, 409, 467, -191, -282 }, // gumball_head_explode_0004
    { 4, 1137, 2, 503, 563, -233, -354 }, // gumball_head_explode_0005
    { 1, 1041, 633, 558, 677, -254, -439 }, // gumball_head_explode_0006
    { 1, 1060, 2, 650, 474, -283, -198 }, // gumball_head_explode_0007
    { 1, 825, 1387, 746, 561, -319, -263 }, // gumball_head_explode_0008
    { 1, 2, 1387, 821, 636, -350, -326 }, // gumball_head_explode_0009
    { 0, 1071, 1314, 950, 696, -436, -367 }, // gumball_head_explode_0010
    { 0, 1084, 561, 960, 751, -453, -402 }, // gumball_head_explode_0011
    { 2, 2, 2, 1009, 830, -482, -439 }, // gumball_head_explode_0012
    { 1, 2, 633, 1037, 752, -502, -334 }, // gumball_head_explode_0013
    { 1, 2, 2, 1056, 629, -512, -196 }, // gumball_head_explode_0014
    { 0, 2, 1116, 1067, 584, -526, -143 }, // gumball_head_explode_0015
    { 0, 2, 561, 1080, 553, -528, -119 }, // gumball_head_explode_0016
    { 0, 2, 2, 1086, 557, -532, -121 }, // gumball_head_explode_0017
    { 0, 1090, 2, 903, 509, -542, -68 }, // gumball_head_explode_0018
    { 1, 1573, 1312, 95, 551, -546, -149 }, // gumball_head_explode_0019
    { 7, 1221, 1807, 300, 231, -152, -100 }, // waffle_flap_0001
    { 7, 541, 552, 316, 239, -163, -124 }, // waffle_flap_0002
    { 6, 1620, 1571, 326, 238, -161, -133 }, // waffle_flap_0003
    { 7, 220, 815, 314, 241, -150, -140 }, // waffle_flap_0004
    { 9, 716, 1546, 245, 253, -124, -148 }, // waffle_flap_0005
    { 8, 2, 899, 296, 239, -145, -126 }, // waffle_flap_0006
    { 6, 1620, 673, 332, 237, -170, -111 }, // waffle_flap_0007
    { 7, 281, 2, 325, 243, -159, -107 }, // waffle_flap_0008
    { 8, 300, 898, 289, 234, -144, -104 }, // waffle_flap_0009
    { 7, 606, 311, 321, 239, -157, -140 }, // waffle_turn_0001
    { 6, 239, 760, 349, 234, -174, -132 }, // waffle_turn_0002
    { 5, 1595, 384, 372, 228, -181, -116 }, // waffle_turn_0003
    { 6, 359, 2, 352, 222, -164, -107 }, // waffle_turn_0004
    { 6, 1284, 1583, 334, 235, -162, -115 }, // waffle_turn_0005
    { 5, 1470, 1793, 356, 233, -170, -119 }, // waffle_turn_0006
    { 6, 2, 2, 355, 240, -163, -134 }, // waffle_turn_0007
    { 5, 1470, 1552, 357, 239, -173, -140 }, // waffle_turn_0008
    { 7, 281, 247, 323, 244, -152, -146 }, // waffle_turn_0009
    { 9, 716, 1546, 245, 253, -124, -148 }, // waffle_flap_0005
    { 8, 190, 1733, 292, 231, -132, -128 }, // waffle_tuck_0001
    { 5, 1106, 1784, 362, 196, -169, -89 }, // waffle_tuck_0002
    { 6, 801, 1437, 340, 199, -165, -89 }, // waffle_tuck_0003
    { 7, 929, 325, 319, 202, -154, -92 }, // waffle_tuck_0004
    { 7, 2, 1058, 314, 205, -160, -94 }, // waffle_tuck_0005
    { 6, 1616, 1820, 322, 205, -168, -92 }, // waffle_tuck_0006
    { 5, 1489, 614, 370, 171, -189, -71 }, // waffle_tuck_0008
    { 2, 1437, 1862, 387, 160, -198, -64 }, // waffle_tuck_0009
    { 2, 1437, 1709, 389, 151, -198, -59 }, // waffle_tuck_0010
    { 2, 1640, 946, 394, 149, -201, -57 }, // waffle_tuck_0011
    { 1, 1573, 1884, 395, 144, -199, -55 }, // waffle_tuck_0012
    { 2, 991, 1712, 444, 239, -223, -102 }, // waffle_explode_0001
    { 2, 516, 1717, 473, 202, -238, -96 }, // waffle_explode_0002
    { 2, 2, 1717, 512, 236, -256, -108 }, // waffle_explode_0003
    { 2, 2, 834, 536, 265, -267, -116 }, // waffle_explode_0004
    { 0, 2, 1702, 564, 277, -282, -118 }, // waffle_explode_0005
    { 7, 1497, 2, 319, 301, -113, -148 }, // waffle_return_0001
    { 7, 2, 2, 277, 325, -120, -164 }, // waffle_return_0002
    { 6, 780, 370, 342, 328, -170, -172 }, // waffle_return_0003
    { 6, 261, 1457, 346, 332, -153, -178 }, // waffle_return_0004
    { 6, 354, 996, 345, 329, -139, -178 }, // waffle_return_0006
    { 7, 235, 493, 304, 320, -134, -176 }, // waffle_return_0007
    { 7, 2, 1265, 307, 312, -128, -172 }, // waffle_return_0008
    { 7, 306, 1579, 310, 285, -133, -165 }, // waffle_return_0009
    { 7, 1477, 626, 313, 265, -153, -151 }, // waffle_return_0010
    { 6, 1233, 553, 331, 228, -173, -117 }, // waffle_return_0011
    { 6, 713, 2, 348, 209, -177, -100 }, // waffle_return_0012
    { 6, 2, 1113, 350, 202, -182, -93 }, // waffle_return_0013
    { 6, 1124, 345, 339, 206, -173, -107 }, // waffle_return_0014
    { 6, 1037, 1042, 338, 221, -169, -125 }, // waffle_return_0015
    { 6, 1694, 912, 328, 238, -140, -141 }, // waffle_return_0016
    { 9, 1940, 1868, 106, 85, -53, -14 }, // waffle_mouth_0001
    { 9, 1596, 1140, 105, 86, -52, -15 }, // waffle_mouth_0002
    { 10, 918, 1760, 103, 87, -51, -14 }, // waffle_mouth_0003
    { 10, 1140, 1878, 100, 83, -49, -14 }, // waffle_mouth_0004
    { 7, 897, 1155, 102, 85, -50, -14 }, // waffle_mouth_0005
    { 10, 1934, 1551, 100, 85, -49, -14 }, // waffle_mouth_0006
    { 9, 809, 891, 98, 85, -49, -14 }, // waffle_mouth_0007
    { 7, 897, 1318, 100, 86, -49, -14 }, // waffle_mouth_0008
    { 9, 1940, 1955, 106, 85, -54, -15 }, // waffle_mouth_0009
    { 11, 2, 1079, 80, 77, -125, -109 }, // waffle_eye_l_0001
    { 11, 162, 252, 79, 75, -125, -108 }, // waffle_eye_l_0002
    { 11, 236, 168, 79, 75, -126, -109 }, // waffle_eye_l_0003
    { 10, 1461, 1562, 80, 74, -126, -108 }, // waffle_eye_l_0004
    { 11, 237, 85, 79, 75, -125, -108 }, // waffle_eye_l_0005
    { 11, 305, 2, 79, 75, -125, -108 }, // waffle_eye_l_0006
    { 11, 160, 334, 79, 76, -125, -108 }, // waffle_eye_l_0007
    { 11, 160, 412, 79, 75, -125, -108 }, // waffle_eye_l_0008
    { 11, 74, 1644, 78, 76, -125, -110 }, // waffle_eye_l_0009
    { 11, 85, 503, 70, 80, 68, -108 }, // waffle_eye_r_0001
    { 11, 2, 1563, 71, 79, 68, -108 }, // waffle_eye_r_0002
    { 11, 161, 2, 70, 81, 69, -108 }, // waffle_eye_r_0003
    { 11, 2, 1967, 70, 78, 68, -107 }, // waffle_eye_r_0004
    { 11, 2, 1320, 73, 79, 68, -107 }, // waffle_eye_r_0005
    { 9, 1004, 93, 72, 79, 68, -107 }, // waffle_eye_r_0006
    { 11, 157, 503, 70, 80, 68, -107 }, // waffle_eye_r_0007
    { 11, 2, 1482, 72, 79, 68, -107 }, // waffle_eye_r_0008
    { 11, 2, 1644, 70, 79, 67, -109 }, // waffle_eye_r_0009
    { 8, 375, 1966, 83, 78, -131, 67 }, // waffle_diagleft_0001
    { 9, 631, 1547, 82, 76, -130, 69 }, // waffle_diagleft_0002
    { 9, 461, 1547, 83, 76, -132, 69 }, // waffle_diagleft_0003
    { 11, 76, 1482, 78, 75, 62, 75 }, // waffle_diagright_0001
    { 8, 935, 1936, 126, 104, 14, 74 }, // waffle_diagright_0002
    { 11, 74, 1967, 77, 75, 61, 75 }, // waffle_diagright_0003
    { 10, 1426, 1813, 84, 84, -34, -116 }, // waffle_up_0001
    { 10, 1497, 1725, 83, 84, -34, -116 }, // waffle_up_0002
    { 10, 1922, 1638, 83, 81, -34, -114 }, // waffle_up_0003
    { 11, 2, 671, 80, 79, -136, -20 }, // waffle_left_0001
    { 11, 82, 997, 77, 80, -134, -21 }, // waffle_left_0002
    { 11, 2, 997, 78, 80, -135, -21 }, // waffle_left_0003
    { 11, 75, 1563, 76, 78, 68, -13 }, // waffle_right_0001
    { 11, 83, 833, 77, 80, 67, -15 }, // waffle_right_0002
    { 11, 2, 1158, 75, 79, 68, -14 }, // waffle_right_0003
    { 10, 1623, 1562, 77, 74, -36, 77 }, // waffle_down_0001
    { 11, 82, 1886, 77, 75, -36, 76 }, // waffle_down_0002
    { 11, 161, 1882, 77, 74, -36, 77 }, // waffle_down_0003
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1995, 119, 49, 56, -24, 0 }, // waffle_death_a_0012
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 1, 1459, 478, 114, 153, -54, -55 }, // waffle_death_a_0001
    { 7, 1931, 947, 115, 144, -57, -47 }, // waffle_death_a_0002
    { 7, 1931, 1093, 114, 132, -56, -40 }, // waffle_death_a_0003
    { 6, 239, 996, 110, 104, -55, -29 }, // waffle_death_a_0004
    { 2, 400, 1955, 111, 86, -55, -16 }, // waffle_death_a_0005
    { 10, 1140, 1963, 100, 83, -48, -16 }, // waffle_death_a_0006
    { 6, 1940, 1953, 106, 90, -53, -20 }, // waffle_death_a_0007
    { 9, 546, 1547, 83, 75, -42, -10 }, // waffle_death_a_0008
    { 9, 546, 1547, 83, 75, -42, -10 }, // waffle_death_a_0008
    { 10, 1979, 1976, 66, 67, -32, -4 }, // waffle_death_a_0009
    { 7, 1992, 447, 54, 59, -27, -1 }, // waffle_death_a_0010
    { 7, 1989, 1466, 55, 56, -29, 0 }, // waffle_death_a_0011
    { 0, 1995, 119, 49, 56, -24, 0 }, // waffle_death_a_0012
    { 9, 1129, 681, 188, 246, -86, -108 }, // waffle_death_a_0013
    { 8, 1001, 797, 249, 280, -117, -118 }, // waffle_death_a_0014
    { 7, 1664, 947, 265, 304, -129, -129 }, // waffle_death_a_0015
    { 7, 933, 2, 283, 321, -142, -138 }, // waffle_death_a_0016
    { 7, 1001, 1153, 303, 257, -161, -146 }, // waffle_death_a_0017
    { 10, 760, 1407, 172, 173, -83, -54 }, // waffle_death_a_0018
    { 10, 1200, 1284, 179, 175, -84, -55 }, // waffle_death_a_0019
    { 10, 473, 936, 186, 191, -87, -61 }, // waffle_death_a_0020
    { 3, 423, 1670, 378, 323, -199, -173 }, // waffle_explodeFX_0001
    { 3, 2, 1670, 419, 359, -201, -185 }, // waffle_explodeFX_0002
    { 4, 2, 1584, 511, 436, -262, -232 }, // waffle_explodeFX_0003
    { 4, 1041, 1106, 543, 474, -279, -259 }, // waffle_explodeFX_0004
    { 4, 2, 2, 566, 499, -283, -278 }, // waffle_explodeFX_0005
    { 4, 489, 540, 560, 517, -284, -288 }, // waffle_explodeFX_0006
    { 4, 489, 1059, 550, 523, -275, -298 }, // waffle_explodeFX_0007
    { 4, 1051, 567, 559, 537, -285, -302 }, // waffle_explodeFX_0008
    { 4, 570, 2, 565, 536, -285, -303 }, // waffle_explodeFX_0009
    { 3, 573, 1137, 566, 531, -287, -306 }, // waffle_explodeFX_0010
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 4, 2, 1070, 475, 444, -235, -229 }, // waffle_explodeFX_0012
    { 3, 2, 1113, 569, 522, -288, -306 }, // waffle_explodeFX_0011
    { 3, 573, 1137, 566, 531, -287, -306 }, // waffle_explodeFX_0010
    { 4, 570, 2, 565, 536, -285, -303 }, // waffle_explodeFX_0009
    { 4, 1051, 567, 559, 537, -285, -302 }, // waffle_explodeFX_0008
    { 4, 489, 1059, 550, 523, -275, -298 }, // waffle_explodeFX_0007
    { 4, 489, 540, 560, 517, -284, -288 }, // waffle_explodeFX_0006
    { 4, 2, 2, 566, 499, -283, -278 }, // waffle_explodeFX_0005
    { 4, 1041, 1106, 543, 474, -279, -259 }, // waffle_explodeFX_0004
    { 4, 2, 1584, 511, 436, -262, -232 }, // waffle_explodeFX_0003
    { 3, 2, 1670, 419, 359, -201, -185 }, // waffle_explodeFX_0002
    { 3, 423, 1670, 378, 323, -199, -173 }, // waffle_explodeFX_0001
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 8, 1684, 1077, 194, 274, -100, -129 }, // candycorn_turn_a_0001
    { 9, 2, 2, 199, 272, -104, -129 }, // candycorn_turn_a_0002
    { 9, 2, 1635, 199, 264, -102, -125 }, // candycorn_turn_a_0003
    { 9, 701, 987, 206, 256, -106, -122 }, // candycorn_turn_a_0004
    { 9, 461, 1288, 211, 257, -108, -122 }, // candycorn_turn_a_0005
    { 9, 886, 1245, 212, 253, -106, -121 }, // candycorn_turn_a_0006
    { 9, 909, 791, 218, 251, -114, -119 }, // candycorn_turn_a_0007
    { 10, 978, 234, 220, 240, -116, -110 }, // candycorn_turn_a_0008
    { 9, 1709, 460, 218, 245, -117, -117 }, // candycorn_turn_a_0009
    { 9, 1055, 428, 214, 251, -115, -121 }, // candycorn_turn_a_0010
    { 9, 674, 1288, 210, 256, -112, -122 }, // candycorn_turn_a_0011
    { 9, 255, 1361, 204, 262, -112, -119 }, // candycorn_turn_a_0012
    { 9, 375, 270, 199, 267, -109, -126 }, // candycorn_turn_a_0013
    { 9, 2, 1095, 199, 270, -109, -126 }, // candycorn_turn_a_0014
    { 8, 1542, 1628, 195, 273, -106, -129 }, // candycorn_turn_a_0015
    { 8, 1820, 522, 189, 276, -102, -131 }, // candycorn_turn_a_0016
    { 8, 952, 289, 187, 283, -103, -134 }, // candycorn_turn_a_0017
    { 8, 723, 291, 227, 285, -101, -137 }, // candycorn_turn_a_0018
    { 8, 595, 2, 191, 287, -102, -136 }, // candycorn_turn_a_0019
    { 8, 2, 1733, 186, 294, -99, -141 }, // candycorn_turn_a_0020
    { 8, 2, 600, 188, 297, -97, -143 }, // candycorn_turn_a_0021
    { 7, 1306, 1201, 193, 302, -104, -145 }, // candycorn_turn_a_0022
    { 7, 508, 1153, 195, 307, -99, -146 }, // candycorn_turn_a_0023
    { 7, 1792, 636, 198, 309, -102, -148 }, // candycorn_turn_a_0024
    { 7, 1472, 893, 190, 306, -97, -146 }, // candycorn_turn_a_0025
    { 7, 705, 1155, 190, 303, -96, -144 }, // candycorn_turn_a_0026
    { 7, 1001, 847, 185, 298, -97, -142 }, // candycorn_turn_a_0027
    { 8, 2, 1437, 190, 294, -97, -138 }, // candycorn_turn_a_0028
    { 8, 808, 974, 191, 288, -101, -136 }, // candycorn_turn_a_0029
    { 8, 788, 2, 193, 285, -101, -135 }, // candycorn_turn_a_0030
    { 8, 1391, 2, 189, 281, -99, -132 }, // candycorn_turn_a_0031
    { 8, 1064, 1553, 191, 280, -98, -131 }, // candycorn_turn_a_0032
    { 8, 1542, 1628, 195, 273, -106, -129 }, // candycorn_turn_a_0015
    { 8, 2, 301, 192, 297, -105, -148 }, // candycorn_turn_b_0001
    { 8, 194, 1437, 189, 292, -103, -141 }, // candycorn_turn_b_0002
    { 7, 1496, 1505, 190, 300, -101, -146 }, // candycorn_turn_b_0003
    { 7, 1795, 322, 191, 312, -102, -154 }, // candycorn_turn_b_0004
    { 3, 1837, 781, 183, 319, -97, -154 }, // candycorn_turn_b_0005
    { 2, 1828, 1709, 191, 336, -100, -168 }, // candycorn_turn_b_0006
    { 3, 1595, 1653, 189, 347, -98, -175 }, // candycorn_turn_b_0007
    { 6, 2, 244, 197, 355, -101, -180 }, // candycorn_turn_b_0008
    { 5, 1781, 1152, 204, 363, -104, -178 }, // candycorn_turn_b_0009
    { 5, 1829, 1517, 195, 357, -101, -180 }, // candycorn_turn_b_0010
    { 6, 609, 1327, 190, 345, -95, -173 }, // candycorn_turn_b_0011
    { 6, 1479, 165, 189, 334, -97, -164 }, // candycorn_turn_b_0012
    { 7, 1818, 2, 189, 318, -97, -154 }, // candycorn_turn_b_0013
    { 7, 318, 1058, 188, 313, -97, -154 }, // candycorn_turn_b_0014
    { 7, 897, 1412, 193, 302, -100, -147 }, // candycorn_turn_b_0015
    { 8, 385, 1433, 191, 290, -98, -140 }, // candycorn_turn_b_0016
    { 8, 1786, 800, 192, 275, -100, -126 }, // candycorn_turn_b_0017
    { 9, 145, 276, 228, 268, -117, -80 }, // candycorn_death_0001
    { 9, 203, 1094, 233, 265, -116, -74 }, // candycorn_death_0002
    { 10, 2, 230, 243, 231, -123, -38 }, // candycorn_death_0003
    { 9, 716, 1801, 250, 227, -126, -31 }, // candycorn_death_0004
    { 9, 1709, 234, 245, 224, -123, -27 }, // candycorn_death_0005
    { 9, 1100, 1228, 247, 222, -126, -23 }, // candycorn_death_0006
    { 9, 968, 1732, 249, 215, -127, -20 }, // candycorn_death_0007
    { 9, 968, 1732, 249, 215, -127, -20 }, // candycorn_death_0007
    { 9, 968, 1732, 249, 215, -127, -20 }, // candycorn_death_0007
    { 6, 1016, 700, 215, 340, -114, -144 }, // candycorn_death_0008
    { 5, 1567, 787, 212, 364, -117, -173 }, // candycorn_death_0009
    { 5, 1595, 2, 219, 380, -125, -189 }, // candycorn_death_0010
    { 5, 1372, 2, 221, 394, -123, -203 }, // candycorn_death_0011
    { 5, 1372, 2, 221, 394, -123, -203 }, // candycorn_death_0011
    { 5, 1372, 2, 221, 394, -123, -203 }, // candycorn_death_0011
    { 3, 803, 1670, 223, 371, -124, -189 }, // candycorn_death_0012
    { 8, 192, 600, 238, 296, -130, -117 }, // candycorn_death_0013
    { 8, 1537, 780, 247, 275, -131, -103 }, // candycorn_death_0014
    { 9, 203, 1635, 251, 262, -135, -90 }, // candycorn_death_0015
    { 9, 203, 1635, 251, 262, -135, -90 }, // candycorn_death_0015
    { 9, 203, 1635, 251, 262, -135, -90 }, // candycorn_death_0015
    { 6, 1781, 1152, 234, 323, -126, -144 }, // candycorn_death_0016
    { 6, 801, 1094, 234, 341, -116, -156 }, // candycorn_death_0017
    { 6, 2, 760, 235, 351, -113, -164 }, // candycorn_death_0018
    { 5, 1781, 787, 238, 363, -115, -174 }, // candycorn_death_0019
    { 5, 1781, 787, 238, 363, -115, -174 }, // candycorn_death_0019
    { 5, 1781, 787, 238, 363, -115, -174 }, // candycorn_death_0019
    { 7, 2, 329, 231, 322, -105, -140 }, // candycorn_death_0020
    { 8, 1683, 1353, 237, 273, -110, -93 }, // candycorn_death_0021
    { 9, 809, 535, 244, 254, -112, -77 }, // candycorn_death_0022
    { 9, 1407, 462, 244, 238, -115, -61 }, // candycorn_death_0023
    { 9, 1407, 462, 244, 238, -115, -61 }, // candycorn_death_0023
    { 9, 1407, 462, 244, 238, -115, -61 }, // candycorn_death_0023
    { 7, 2, 653, 216, 317, -111, -134 }, // candycorn_death_0024
    { 5, 1106, 1413, 223, 369, -116, -182 }, // candycorn_death_0025
    { 5, 1001, 1028, 226, 383, -122, -194 }, // candycorn_death_0026
    { 0, 1982, 513, 62, 32, -41, -8 }, // candycorn_mini_chomp_appear_0001
    { 0, 1811, 513, 96, 42, -56, -17 }, // candycorn_mini_chomp_appear_0002
    { 0, 343, 1981, 127, 47, -72, -22 }, // candycorn_mini_chomp_appear_0003
    { 0, 193, 1981, 148, 57, -81, -31 }, // candycorn_mini_chomp_appear_0004
    { 6, 1781, 1477, 160, 83, -84, -45 }, // candycorn_mini_chomp_appear_0005
    { 4, 1642, 470, 165, 95, -87, -51 }, // candycorn_mini_chomp_appear_0006
    { 5, 1223, 402, 167, 106, -87, -55 }, // candycorn_mini_chomp_appear_0007
    { 6, 434, 1920, 172, 122, -87, -62 }, // candycorn_mini_chomp_appear_0008
    { 5, 1044, 402, 177, 114, -91, -56 }, // candycorn_mini_chomp_appear_0009
    { 5, 1861, 614, 180, 105, -92, -56 }, // candycorn_mini_chomp_appear_0010
    { 5, 918, 1975, 78, 70, -43, -31 }, // candycorn_mini_chomp_0001
    { 11, 233, 2, 70, 81, -39, -40 }, // candycorn_mini_chomp_0002
    { 8, 1980, 985, 66, 88, -33, -46 }, // candycorn_mini_chomp_0003
    { 1, 1601, 1219, 64, 91, -32, -49 }, // candycorn_mini_chomp_0004
    { 7, 859, 746, 65, 92, -32, -50 }, // candycorn_mini_chomp_0005
    { 7, 859, 650, 65, 94, -32, -50 }, // candycorn_mini_chomp_0006
    { 11, 227, 1799, 72, 77, -34, -34 }, // candycorn_mini_chomp_0008
    { 11, 148, 1805, 77, 75, -37, -32 }, // candycorn_mini_chomp_0009
    { 10, 1023, 1973, 75, 73, -33, -30 }, // candycorn_mini_chomp_0010
    { 11, 161, 997, 73, 74, -34, -29 }, // candycorn_mini_chomp_0011
    { 11, 78, 1239, 75, 73, -32, -30 }, // candycorn_mini_chomp_0012
    { 7, 150, 972, 68, 81, -30, -35 }, // candycorn_mini_chomp_0013
    { 8, 1980, 800, 65, 92, -31, -42 }, // candycorn_mini_chomp_0014
    { 9, 1639, 937, 68, 91, -32, -44 }, // candycorn_mini_chomp_0015
    { 7, 859, 552, 67, 96, -34, -45 }, // candycorn_mini_chomp_0016
    { 6, 517, 1327, 67, 98, -32, -47 }, // candycorn_mini_chomp_0017
    { 10, 1923, 1891, 72, 83, -30, -36 }, // candycorn_mini_chomp_0018
    { 11, 240, 1878, 76, 75, -35, -34 }, // candycorn_mini_chomp_0019
    { 11, 84, 589, 80, 75, -42, -34 }, // candycorn_mini_chomp_0020
    { 5, 833, 1975, 83, 71, -46, -32 }, // candycorn_mini_chomp_0021
    { 9, 414, 725, 82, 74, -45, -31 }, // candycorn_mini_chomp_0022
    { 8, 1401, 1334, 139, 129, -74, -60 }, // candycorn_mini_death_0001
    { 7, 311, 1373, 179, 204, -99, -98 }, // candycorn_mini_death_0002
    { 7, 1688, 1545, 299, 251, -196, -121 }, // candycorn_mini_death_0003
    { 9, 2, 1367, 251, 266, -139, -128 }, // candycorn_mini_death_0004
    { 8, 1141, 287, 259, 282, -144, -134 }, // candycorn_mini_death_0005
    { 8, 853, 1264, 265, 287, -146, -137 }, // candycorn_mini_death_0006
    { 8, 2, 1140, 275, 295, -151, -141 }, // candycorn_mini_death_0007
    { 7, 1188, 844, 282, 307, -156, -146 }, // candycorn_mini_death_0008
    { 7, 1188, 529, 287, 313, -159, -151 }, // candycorn_mini_death_0009
    { 7, 1497, 305, 296, 319, -163, -153 }, // candycorn_mini_death_0010
    { 6, 1479, 1243, 300, 326, -167, -160 }, // candycorn_mini_death_0011
    { 6, 1670, 339, 306, 332, -170, -161 }, // candycorn_mini_death_0012
    { 6, 1721, 2, 310, 335, -173, -167 }, // candycorn_mini_death_0013
    { 6, 701, 749, 313, 343, -175, -170 }, // candycorn_mini_death_0014
    { 6, 1063, 2, 315, 341, -176, -171 }, // candycorn_mini_death_0015
    { 6, 1377, 912, 315, 329, -177, -172 }, // candycorn_mini_death_0016
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 6, 946, 1638, 336, 290, -185, -276 }, // cupcake_slam_0030
    { 6, 946, 1638, 336, 290, -185, -276 }, // cupcake_slam_0030
    { 6, 609, 1674, 335, 344, -225, -332 }, // cupcake_slam_0031
    { 7, 1218, 2, 277, 320, -223, -325 }, // cupcake_slam_0032
    { 7, 1218, 2, 277, 320, -223, -325 }, // cupcake_slam_0032
    { 7, 1218, 2, 277, 320, -223, -325 }, // cupcake_slam_0032
    { 7, 929, 529, 257, 316, -230, -326 }, // cupcake_slam_0033
    { 7, 929, 529, 257, 316, -230, -326 }, // cupcake_slam_0033
    { 7, 1221, 1505, 273, 300, -237, -326 }, // cupcake_slam_0034
    { 9, 144, 549, 268, 250, -257, -325 }, // cupcake_slam_0035
    { 6, 2, 1806, 255, 214, -278, -325 }, // cupcake_slam_0036
    { 7, 918, 1716, 301, 256, -308, -358 }, // cupcake_slam_0001
    { 7, 1688, 1798, 299, 248, -312, -338 }, // cupcake_slam_0002
    { 8, 1001, 1079, 280, 178, -301, -302 }, // cupcake_slam_0003
    { 7, 306, 1866, 282, 178, -305, -313 }, // cupcake_slam_0004
    { 9, 739, 2, 263, 170, -298, -311 }, // cupcake_slam_0005
    { 8, 1257, 1810, 270, 190, -279, -322 }, // cupcake_slam_0006
    { 9, 456, 1625, 258, 206, -268, -329 }, // cupcake_slam_0007
    { 7, 1250, 324, 239, 201, -252, -331 }, // cupcake_slam_0008
    { 9, 909, 1044, 249, 182, -270, -325 }, // cupcake_slam_0009
    { 9, 456, 1833, 250, 158, -279, -299 }, // cupcake_slam_0010
    { 7, 2, 1891, 273, 149, -286, -302 }, // cupcake_slam_0011
    { 8, 1252, 571, 278, 173, -283, -310 }, // cupcake_slam_0012
    { 8, 591, 771, 289, 201, -291, -322 }, // cupcake_slam_0013
    { 8, 882, 578, 283, 217, -292, -328 }, // cupcake_slam_0014
    { 7, 618, 1462, 277, 200, -291, -314 }, // cupcake_slam_0015
    { 9, 414, 539, 264, 184, -288, -294 }, // cupcake_slam_0016
    { 9, 282, 801, 264, 227, -289, -291 }, // cupcake_slam_0017
    { 9, 438, 1030, 261, 256, -287, -286 }, // cupcake_slam_0018
    { 6, 2, 1457, 257, 347, -288, -272 }, // cupcake_slam_0019
    { 3, 1787, 1534, 235, 395, -278, -277 }, // cupcake_slam_0020
    { 3, 1787, 1116, 218, 416, -265, -286 }, // cupcake_slam_0021
    { 3, 1346, 1653, 247, 391, -273, -263 }, // cupcake_slam_0022
    { 1, 1060, 478, 397, 108, -359, 20 }, // cupcake_slam_0023
    { 0, 568, 1922, 447, 120, -384, 8 }, // cupcake_slam_0024
    { 2, 540, 834, 466, 281, -394, -151 }, // cupcake_slam_0025
    { 0, 568, 1702, 486, 116, -407, 12 }, // cupcake_slam_0026
    { 0, 568, 1820, 485, 100, -401, 26 }, // cupcake_slam_0027
    { 1, 1041, 1312, 371, 67, -331, 59 }, // cupcake_slam_0028
    { 1, 825, 1950, 363, 66, -335, 61 }, // cupcake_slam_0029
    { 8, 517, 1134, 289, 225, -170, -107 }, // cupcake_death_0001
    { 8, 1582, 279, 280, 241, -167, -115 }, // cupcake_death_0002
    { 8, 1739, 1628, 267, 272, -166, -126 }, // cupcake_death_0003
    { 8, 279, 1140, 236, 291, -150, -150 }, // cupcake_death_0004
    { 6, 557, 399, 221, 348, -141, -186 }, // cupcake_death_0005
    { 5, 1816, 2, 206, 380, -135, -209 }, // cupcake_death_0006
    { 3, 1838, 393, 203, 386, -137, -213 }, // cupcake_death_0007
    { 3, 1141, 1653, 203, 393, -138, -216 }, // cupcake_death_0008
    { 3, 1838, 2, 201, 389, -136, -208 }, // cupcake_death_0009
    { 1, 1712, 2, 303, 458, -168, -257 }, // cupcake_death_0010
    { 2, 1641, 475, 389, 469, -210, -263 }, // cupcake_death_0011
    { 2, 1641, 2, 381, 471, -209, -258 }, // cupcake_death_0012
    { 4, 515, 1584, 380, 461, -206, -250 }, // cupcake_death_0013
    { 1, 1601, 478, 422, 478, -210, -252 }, // cupcake_death_0014
    { 4, 1642, 2, 400, 466, -200, -239 }, // cupcake_death_0015
    { 1, 1670, 1424, 337, 458, -182, -233 }, // cupcake_death_0016
    { 4, 1586, 1106, 327, 432, -182, -230 }, // cupcake_death_0017
    { 4, 897, 1584, 339, 446, -196, -218 }, // cupcake_death_0018
    { 1, 1670, 958, 354, 464, -213, -218 }, // cupcake_death_0019
    { 4, 1238, 1582, 371, 437, -217, -205 }, // cupcake_death_0020
    { 5, 728, 1560, 376, 413, -207, -201 }, // cupcake_death_0021
    { 5, 343, 1589, 383, 418, -204, -202 }, // cupcake_death_0022
    { 4, 1611, 1540, 366, 424, -200, -198 }, // cupcake_death_0023
    { 5, 2, 1589, 339, 421, -181, -197 }, // cupcake_death_0024
    { 5, 1044, 2, 326, 398, -181, -195 }, // cupcake_death_0025
    { 5, 2, 2, 541, 524, -281, -262 }, // cupcake_death_0026
    { 3, 1217, 1116, 568, 535, -289, -266 }, // cupcake_death_0027
    { 3, 2, 568, 583, 543, -293, -267 }, // cupcake_death_0028
    { 3, 1230, 562, 605, 552, -310, -278 }, // cupcake_death_0029
    { 3, 1230, 2, 606, 558, -309, -280 }, // cupcake_death_0030
    { 3, 619, 2, 609, 562, -308, -281 }, // cupcake_death_0031
    { 3, 2, 2, 615, 564, -311, -282 }, // cupcake_death_0032
    { 2, 1252, 1141, 617, 566, -311, -280 }, // cupcake_death_0033
    { 2, 628, 1141, 622, 569, -314, -282 }, // cupcake_death_0034
    { 2, 2, 1141, 624, 574, -314, -285 }, // cupcake_death_0035
    { 2, 1013, 2, 626, 570, -314, -287 }, // cupcake_death_0036
    { 2, 1013, 574, 625, 565, -313, -277 }, // cupcake_death_0037
    { 3, 619, 566, 596, 569, -312, -280 }, // cupcake_death_0038
    { 4, 2, 503, 485, 565, -275, -280 }, // cupcake_death_0039
    { 5, 2, 528, 486, 534, -274, -283 }, // cupcake_death_0040
    { 5, 996, 519, 491, 507, -277, -266 }, // cupcake_death_0041
    { 5, 504, 1046, 495, 512, -285, -268 }, // cupcake_death_0042
    { 5, 490, 528, 504, 516, -290, -271 }, // cupcake_death_0043
    { 5, 545, 2, 497, 515, -287, -269 }, // cupcake_death_0044
    { 5, 2, 1064, 500, 523, -287, -272 }, // cupcake_death_0045
    { 1, 1414, 1312, 121, 52, -37, -47 }, // cupcake_splash_a_0001
    { 9, 1219, 1918, 159, 116, -85, -99 }, // cupcake_splash_a_0002
    { 10, 567, 1475, 162, 172, -87, -151 }, // cupcake_splash_a_0003
    { 10, 231, 947, 168, 190, -93, -166 }, // cupcake_splash_a_0004
    { 6, 359, 557, 180, 199, -97, -177 }, // cupcake_splash_a_0005
    { 10, 1387, 1097, 179, 203, -97, -181 }, // cupcake_splash_a_0006
    { 8, 1864, 280, 173, 207, -89, -186 }, // cupcake_splash_a_0007
    { 10, 1840, 697, 180, 205, -92, -187 }, // cupcake_splash_a_0008
    { 8, 1064, 1835, 188, 208, -96, -190 }, // cupcake_splash_a_0009
    { 8, 591, 974, 193, 158, -98, -140 }, // cupcake_splash_a_0010
    { 0, 1555, 533, 133, 19, -51, -9 }, // cupcake_splash_a_0011
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 4, 121, 1516, 104, 64, -34, -63 }, // cupcake_splash_b_0001
    { 6, 1355, 783, 166, 127, -72, -110 }, // cupcake_splash_b_0002
    { 10, 1200, 1461, 176, 153, -78, -137 }, // cupcake_splash_b_0003
    { 10, 909, 1052, 186, 170, -85, -151 }, // cupcake_splash_b_0004
    { 10, 1568, 1107, 194, 182, -88, -165 }, // cupcake_splash_b_0005
    { 10, 1811, 1073, 199, 195, -90, -176 }, // cupcake_splash_b_0006
    { 10, 1182, 896, 203, 200, -96, -183 }, // cupcake_splash_b_0007
    { 10, 1423, 686, 207, 203, -96, -188 }, // cupcake_splash_b_0008
    { 10, 1611, 902, 198, 203, -100, -191 }, // cupcake_splash_b_0009
    { 0, 1256, 513, 152, 42, -54, -30 }, // cupcake_splash_b_0010
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 4, 2, 1516, 117, 62, -46, -59 }, // cupcake_splash_c_0001
    { 4, 1809, 470, 160, 95, -69, -76 }, // cupcake_splash_c_0002
    { 6, 259, 1920, 173, 126, -76, -106 }, // cupcake_splash_c_0003
    { 10, 924, 899, 192, 151, -86, -132 }, // cupcake_splash_c_0004
    { 10, 1811, 904, 203, 167, -92, -147 }, // cupcake_splash_c_0005
    { 5, 1828, 1876, 209, 169, -97, -150 }, // cupcake_splash_c_0006
    { 8, 494, 292, 227, 174, -104, -157 }, // cupcake_splash_c_0007
    { 9, 1078, 232, 219, 174, -100, -161 }, // cupcake_splash_c_0008
    { 9, 1713, 1868, 225, 177, -102, -164 }, // cupcake_splash_c_0009
    { 8, 723, 578, 154, 175, -84, -166 }, // cupcake_splash_c_0010
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 10, 401, 1313, 164, 184, -75, -89 }, // jawbreak_0001
    { 10, 2, 1344, 165, 183, -76, -89 }, // jawbreak_0003
    { 10, 588, 1289, 170, 184, -82, -89 }, // jawbreak_0005
    { 10, 2, 1158, 182, 184, -93, -89 }, // jawbreak_0008
    { 10, 2, 1158, 182, 184, -93, -89 }, // jawbreak_0008
    { 10, 1568, 1291, 179, 185, -88, -89 }, // jawbreak_0007
    { 10, 1097, 1098, 181, 184, -90, -89 }, // jawbreak_0006
    { 10, 588, 1289, 170, 184, -82, -89 }, // jawbreak_0005
    { 10, 1034, 1284, 164, 182, -75, -89 }, // jawbreak_0004
    { 10, 2, 1344, 165, 183, -76, -89 }, // jawbreak_0003
    { 7, 1523, 1807, 162, 181, -74, -87 }, // jawbreak_0002
    { 10, 401, 1313, 164, 184, -75, -89 }, // jawbreak_0001
    { 10, 401, 1313, 164, 184, -75, -89 }, // jawbreak_0001
    { 10, 186, 1326, 182, 183, -92, -89 }, // jawbreak_turn_0001
    { 10, 1764, 1270, 185, 181, -97, -88 }, // jawbreak_turn_0002
    { 10, 401, 1129, 185, 182, -98, -91 }, // jawbreak_turn_0003
    { 10, 848, 1224, 184, 181, -98, -89 }, // jawbreak_turn_0004
    { 10, 401, 1129, 185, 182, -98, -91 }, // jawbreak_turn_0003
    { 10, 1764, 1270, 185, 181, -97, -88 }, // jawbreak_turn_0002
    { 10, 186, 1326, 182, 183, -92, -89 }, // jawbreak_turn_0001
    { 7, 1523, 1807, 162, 181, -74, -87 }, // jawbreak_0002
    { 10, 401, 1313, 164, 184, -75, -89 }, // jawbreak_0001
    { 10, 231, 1139, 168, 185, -69, -84 }, // jawbreak_death_0001
    { 10, 716, 909, 191, 191, -91, -82 }, // jawbreak_death_0002
    { 10, 716, 909, 191, 191, -91, -82 }, // jawbreak_death_0002
    { 10, 1407, 891, 202, 204, -96, -92 }, // jawbreak_death_0003
    { 10, 1407, 891, 202, 204, -96, -92 }, // jawbreak_death_0003
    { 10, 1200, 465, 221, 224, -103, -98 }, // jawbreak_death_0004
    { 10, 2, 929, 227, 227, -109, -103 }, // jawbreak_death_0005
    { 10, 736, 466, 236, 236, -111, -109 }, // jawbreak_death_0007
    { 10, 2, 929, 227, 227, -109, -103 }, // jawbreak_death_0005
    { 10, 238, 715, 233, 230, -110, -105 }, // jawbreak_death_0006
    { 10, 736, 466, 236, 236, -111, -109 }, // jawbreak_death_0007
    { 9, 576, 270, 245, 263, -120, -111 }, // jawbreak_death_0009
    { 10, 247, 241, 240, 238, -114, -110 }, // jawbreak_death_0008
    { 9, 576, 270, 245, 263, -120, -111 }, // jawbreak_death_0009
    { 9, 548, 725, 259, 260, -126, -120 }, // jawbreak_death_0011
    { 9, 823, 174, 253, 252, -122, -117 }, // jawbreak_death_0010
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 9, 548, 725, 259, 260, -126, -120 }, // jawbreak_death_0011
    { 8, 578, 1361, 273, 288, -134, -124 }, // jawbreak_death_0013
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 8, 578, 1361, 273, 288, -134, -124 }, // jawbreak_death_0013
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 8, 578, 1361, 273, 288, -134, -124 }, // jawbreak_death_0013
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 8, 578, 1361, 273, 288, -134, -124 }, // jawbreak_death_0013
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 9, 823, 174, 253, 252, -122, -117 }, // jawbreak_death_0010
    { 9, 472, 2, 265, 266, -127, -122 }, // jawbreak_death_0012
    { 10, 489, 469, 234, 232, -111, -108 }, // jawbreak_death_0014
    { 10, 489, 469, 234, 232, -111, -108 }, // jawbreak_death_0014
    { 10, 489, 469, 234, 232, -111, -108 }, // jawbreak_death_0014
    { 10, 244, 481, 234, 232, -111, -108 }, // jawbreak_death_0015
    { 10, 244, 481, 234, 232, -111, -108 }, // jawbreak_death_0015
    { 10, 244, 481, 234, 232, -111, -108 }, // jawbreak_death_0015
    { 10, 244, 481, 234, 232, -111, -108 }, // jawbreak_death_0015
    { 10, 480, 703, 234, 231, -111, -108 }, // jawbreak_death_0016
    { 10, 480, 703, 234, 231, -111, -108 }, // jawbreak_death_0016
    { 10, 480, 703, 234, 231, -111, -108 }, // jawbreak_death_0016
    { 10, 480, 703, 234, 231, -111, -108 }, // jawbreak_death_0016
    { 10, 2, 695, 234, 232, -111, -108 }, // jawbreak_death_0017
    { 10, 2, 695, 234, 232, -111, -108 }, // jawbreak_death_0017
    { 10, 2, 695, 234, 232, -111, -108 }, // jawbreak_death_0017
    { 10, 2, 695, 234, 232, -111, -108 }, // jawbreak_death_0017
    { 8, 1120, 1259, 279, 272, -139, -127 }, // jawbreak_death_0018
    { 8, 1120, 1259, 279, 272, -139, -127 }, // jawbreak_death_0018
    { 7, 1688, 1253, 299, 290, -147, -140 }, // jawbreak_death_0019
    { 7, 1688, 1253, 299, 290, -147, -140 }, // jawbreak_death_0019
    { 7, 541, 793, 315, 301, -158, -145 }, // jawbreak_death_0020
    { 7, 541, 793, 315, 301, -158, -145 }, // jawbreak_death_0020
    { 7, 608, 2, 323, 307, -160, -149 }, // jawbreak_death_0021
    { 7, 608, 2, 323, 307, -160, -149 }, // jawbreak_death_0021
    { 6, 1143, 1265, 334, 316, -166, -157 }, // jawbreak_death_0022
    { 6, 1143, 1265, 334, 316, -166, -157 }, // jawbreak_death_0022
    { 6, 1143, 1265, 334, 316, -166, -157 }, // jawbreak_death_0022
    { 10, 1199, 691, 206, 203, -100, -95 }, // jawbreak_death_0024
    { 10, 1199, 691, 206, 203, -100, -95 }, // jawbreak_death_0024
    { 10, 1199, 691, 206, 203, -100, -95 }, // jawbreak_death_0024
    { 10, 974, 694, 206, 203, -100, -95 }, // jawbreak_death_0025
    { 10, 974, 694, 206, 203, -100, -95 }, // jawbreak_death_0025
    { 10, 974, 694, 206, 203, -100, -95 }, // jawbreak_death_0025
    { 10, 716, 704, 206, 203, -100, -95 }, // jawbreak_death_0026
    { 10, 716, 704, 206, 203, -100, -95 }, // jawbreak_death_0026
    { 10, 716, 704, 206, 203, -100, -95 }, // jawbreak_death_0026
    { 10, 1632, 697, 206, 203, -100, -95 }, // jawbreak_death_0027
    { 10, 1632, 697, 206, 203, -100, -95 }, // jawbreak_death_0027
    { 10, 1632, 697, 206, 203, -100, -95 }, // jawbreak_death_0027
    { 10, 1632, 697, 206, 203, -100, -95 }, // jawbreak_death_0027
    { 10, 248, 2, 243, 237, -118, -109 }, // jawbreak_death_0028
    { 10, 248, 2, 243, 237, -118, -109 }, // jawbreak_death_0028
    { 8, 432, 485, 289, 284, -139, -136 }, // jawbreak_death_0029
    { 8, 432, 485, 289, 284, -139, -136 }, // jawbreak_death_0029
    { 8, 484, 1725, 289, 286, -139, -131 }, // jawbreak_death_0030
    { 8, 484, 1725, 289, 286, -139, -131 }, // jawbreak_death_0030
    { 8, 2, 2, 294, 297, -141, -137 }, // jawbreak_death_0031
    { 8, 2, 2, 294, 297, -141, -137 }, // jawbreak_death_0031
    { 7, 618, 1716, 298, 301, -144, -139 }, // jawbreak_death_0032
    { 7, 618, 1716, 298, 301, -144, -139 }, // jawbreak_death_0032
    { 7, 2, 1579, 302, 310, -145, -148 }, // jawbreak_death_0033
    { 7, 2, 1579, 302, 310, -145, -148 }, // jawbreak_death_0033
    { 10, 541, 1649, 161, 164, -75, -69 }, // jawbreak_death_0034
    { 10, 541, 1649, 161, 164, -75, -69 }, // jawbreak_death_0034
    { 10, 541, 1649, 161, 164, -75, -69 }, // jawbreak_death_0034
    { 10, 2, 1529, 161, 166, -75, -71 }, // jawbreak_death_0035
    { 10, 2, 1529, 161, 166, -75, -71 }, // jawbreak_death_0035
    { 10, 2, 1529, 161, 166, -75, -71 }, // jawbreak_death_0035
    { 10, 165, 1650, 161, 164, -75, -69 }, // jawbreak_death_0036
    { 10, 165, 1650, 161, 164, -75, -69 }, // jawbreak_death_0036
    { 10, 165, 1650, 161, 164, -75, -69 }, // jawbreak_death_0036
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 731, 1582, 161, 165, -75, -70 }, // jawbreak_death_0037
    { 10, 1423, 467, 218, 217, -109, -103 }, // jawbreak_death_0038
    { 10, 1423, 467, 218, 217, -109, -103 }, // jawbreak_death_0038
    { 9, 203, 2, 267, 266, -134, -129 }, // jawbreak_death_0039
    { 9, 203, 2, 267, 266, -134, -129 }, // jawbreak_death_0039
    { 8, 1582, 2, 280, 275, -140, -127 }, // jawbreak_death_0040
    { 8, 1582, 2, 280, 275, -140, -127 }, // jawbreak_death_0040
    { 8, 775, 1651, 287, 283, -146, -132 }, // jawbreak_death_0041
    { 8, 775, 1651, 287, 283, -146, -132 }, // jawbreak_death_0041
    { 8, 298, 2, 295, 288, -147, -137 }, // jawbreak_death_0042
    { 8, 298, 2, 295, 288, -147, -137 }, // jawbreak_death_0042
    { 8, 1283, 1060, 114, 118, -59, -46 }, // jawbreak_death_0043
    { 8, 1283, 1060, 114, 118, -59, -46 }, // jawbreak_death_0043
    { 8, 1283, 1060, 114, 118, -59, -46 }, // jawbreak_death_0043
    { 9, 1929, 460, 114, 117, -59, -45 }, // jawbreak_death_0044
    { 9, 1929, 460, 114, 117, -59, -45 }, // jawbreak_death_0044
    { 9, 1929, 460, 114, 117, -59, -45 }, // jawbreak_death_0044
    { 9, 1929, 579, 114, 115, -59, -45 }, // jawbreak_death_0045
    { 9, 1929, 579, 114, 115, -59, -45 }, // jawbreak_death_0045
    { 9, 1929, 579, 114, 115, -59, -45 }, // jawbreak_death_0045
    { 10, 486, 1815, 143, 142, -75, -60 }, // jawbreak_death_0047
    { 10, 486, 1815, 143, 142, -75, -60 }, // jawbreak_death_0047
    { 10, 934, 1468, 166, 168, -87, -74 }, // jawbreak_death_0048
    { 10, 934, 1468, 166, 168, -87, -74 }, // jawbreak_death_0048
    { 10, 370, 1499, 169, 170, -87, -74 }, // jawbreak_death_0049
    { 10, 370, 1499, 169, 170, -87, -74 }, // jawbreak_death_0049
    { 10, 1381, 1302, 178, 174, -91, -76 }, // jawbreak_death_0050
    { 10, 1381, 1302, 178, 174, -91, -76 }, // jawbreak_death_0050
    { 10, 1749, 1453, 183, 172, -92, -81 }, // jawbreak_death_0051
    { 10, 1749, 1453, 183, 172, -92, -81 }, // jawbreak_death_0051
    { 8, 647, 1651, 67, 70, -34, -24 }, // jawbreak_death_0052
    { 8, 647, 1651, 67, 70, -34, -24 }, // jawbreak_death_0052
    { 8, 647, 1651, 67, 70, -34, -24 }, // jawbreak_death_0052
    { 8, 647, 1651, 67, 70, -34, -24 }, // jawbreak_death_0052
    { 5, 1861, 721, 78, 58, -38, -18 }, // jawbreak_death_0053
    { 5, 1941, 721, 78, 55, -38, -17 }, // jawbreak_death_0054
    { 3, 509, 1995, 82, 51, -40, -14 }, // jawbreak_death_0055
    { 4, 327, 1516, 82, 52, -40, -15 }, // jawbreak_death_0056
    { 4, 327, 1516, 82, 52, -40, -15 }, // jawbreak_death_0056
    { 3, 423, 1995, 84, 51, -39, -14 }, // jawbreak_death_0057
    { 3, 423, 1995, 84, 51, -39, -14 }, // jawbreak_death_0057
    { 0, 472, 1981, 86, 55, -43, -17 }, // jawbreak_death_0058
    { 3, 1141, 1501, 66, 149, -32, -96 }, // jawbreak_death_0059
    { 1, 1970, 1884, 61, 158, -29, -102 }, // jawbreak_death_0060
    { 4, 1979, 1800, 63, 141, -30, -84 }, // jawbreak_death_0061
    { 5, 1001, 1413, 61, 123, -31, -71 }, // jawbreak_death_0062
    { 5, 1392, 398, 69, 108, -37, -59 }, // jawbreak_death_0063
    { 5, 1392, 398, 69, 108, -37, -59 }, // jawbreak_death_0063
    { 5, 1392, 398, 69, 108, -37, -59 }, // jawbreak_death_0063
    { 5, 1392, 398, 69, 108, -37, -59 }, // jawbreak_death_0063
    { 5, 1392, 398, 69, 108, -37, -59 }, // jawbreak_death_0063
    { 6, 1978, 518, 67, 99, -34, -51 }, // jawbreak_death_0064
    { 6, 1978, 518, 67, 99, -34, -51 }, // jawbreak_death_0064
    { 4, 1971, 470, 66, 95, -34, -50 }, // jawbreak_death_0065
    { 4, 1971, 470, 66, 95, -34, -50 }, // jawbreak_death_0065
    { 9, 1055, 681, 69, 93, -35, -49 }, // jawbreak_death_0066
    { 9, 1055, 681, 69, 93, -35, -49 }, // jawbreak_death_0066
    { 6, 1978, 518, 67, 99, -34, -51 }, // jawbreak_death_0064
    { 6, 1978, 518, 67, 99, -34, -51 }, // jawbreak_death_0064
    { 4, 1971, 470, 66, 95, -34, -50 }, // jawbreak_death_0065
    { 4, 1971, 470, 66, 95, -34, -50 }, // jawbreak_death_0065
    { 9, 1055, 681, 69, 93, -35, -49 }, // jawbreak_death_0066
    { 6, 1978, 518, 67, 99, -34, -51 }, // jawbreak_death_0064
    { 4, 1971, 470, 66, 95, -34, -50 }, // jawbreak_death_0065
    { 9, 1055, 681, 69, 93, -35, -49 }, // jawbreak_death_0066
    { 7, 778, 1096, 61, 57, -32, -28 }, // jawbreak_sm_blue_0001
    { 8, 882, 915, 61, 57, -31, -27 }, // jawbreak_sm_blue_0002
    { 7, 1244, 1412, 60, 55, -31, -28 }, // jawbreak_sm_blue_0003
    { 7, 1989, 1524, 56, 55, -28, -27 }, // jawbreak_sm_blue_turn_0001
    { 7, 1988, 508, 58, 55, -31, -28 }, // jawbreak_sm_blue_turn_0002
    { 7, 1989, 1348, 56, 57, -30, -29 }, // jawbreak_sm_blue_turn_0003
    { 7, 1988, 508, 58, 55, -31, -28 }, // jawbreak_sm_blue_turn_0002
    { 7, 1989, 1524, 56, 55, -28, -27 }, // jawbreak_sm_blue_turn_0001
    { 10, 1424, 1901, 79, 85, -41, -40 }, // jawbreak_sm_blue_death_0001
    { 10, 1424, 1901, 79, 85, -41, -40 }, // jawbreak_sm_blue_death_0001
    { 10, 1424, 1901, 79, 85, -41, -40 }, // jawbreak_sm_blue_death_0001
    { 10, 1424, 1901, 79, 85, -41, -40 }, // jawbreak_sm_blue_death_0001
    { 10, 1424, 1901, 79, 85, -41, -40 }, // jawbreak_sm_blue_death_0001
    { 10, 1159, 1638, 99, 98, -52, -47 }, // jawbreak_sm_blue_death_0002
    { 10, 1023, 1760, 118, 116, -61, -57 }, // jawbreak_sm_blue_death_0003
    { 10, 918, 1638, 119, 120, -62, -60 }, // jawbreak_sm_blue_death_0004
    { 10, 775, 1876, 122, 122, -63, -61 }, // jawbreak_sm_blue_death_0005
    { 8, 1922, 1353, 124, 121, -62, -63 }, // jawbreak_sm_blue_death_0006
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 8, 517, 1361, 59, 59, -31, -29 }, // jawbreak_sm_red_0002
    { 7, 1989, 1227, 56, 59, -29, -28 }, // jawbreak_sm_red_0003
    { 7, 1988, 386, 58, 59, -29, -29 }, // jawbreak_sm_red_turn_0001
    { 7, 1989, 1288, 56, 58, -31, -28 }, // jawbreak_sm_red_turn_0002
    { 7, 1989, 1407, 55, 57, -28, -27 }, // jawbreak_sm_red_turn_0003
    { 7, 1989, 1288, 56, 58, -31, -28 }, // jawbreak_sm_red_turn_0002
    { 7, 1988, 386, 58, 59, -29, -29 }, // jawbreak_sm_red_turn_0001
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 10, 1034, 1224, 59, 58, -32, -28 }, // jawbreak_sm_red_0001
    { 10, 1280, 1181, 101, 98, -52, -47 }, // jawbreak_sm_red_death_0002
    { 8, 882, 797, 117, 116, -61, -57 }, // jawbreak_sm_red_death_0003
    { 10, 899, 1876, 122, 120, -62, -60 }, // jawbreak_sm_red_death_0004
    { 8, 1922, 1476, 124, 119, -63, -61 }, // jawbreak_sm_red_death_0005
    { 7, 1092, 1499, 126, 121, -62, -63 }, // jawbreak_sm_red_death_0006
    { 5, 1987, 1249, 54, 90, -82, -3 }, // jellybean_run_0001
    { 10, 401, 947, 64, 86, -81, 0 }, // jellybean_run_0002
    { 10, 1643, 467, 71, 84, -86, -8 }, // jellybean_run_0003
    { 10, 1643, 553, 71, 82, -84, -14 }, // jellybean_run_0004
    { 11, 229, 1958, 68, 77, -80, -15 }, // jellybean_run_0005
    { 9, 1004, 2, 71, 89, -85, -13 }, // jellybean_run_0006
    { 5, 1987, 1152, 58, 95, -82, -11 }, // jellybean_run_0007
    { 10, 429, 1959, 115, 84, -63, -5 }, // jellybean_death_a_0001
    { 10, 1143, 1739, 100, 81, -32, -23 }, // jellybean_death_a_0002
    { 6, 1124, 553, 107, 78, -19, -36 }, // jellybean_death_a_0003
    { 4, 1945, 1966, 99, 69, -5, -46 }, // jellybean_death_a_0004
    { 5, 1987, 1341, 54, 89, -81, -3 }, // pink_jellybean_run_0001
    { 9, 1639, 1030, 66, 88, -85, -2 }, // pink_jellybean_run_0002
    { 10, 588, 1129, 71, 85, -85, -9 }, // pink_jellybean_run_0003
    { 11, 2, 338, 74, 82, -87, -14 }, // pink_jellybean_run_0004
    { 11, 153, 1559, 70, 77, -81, -15 }, // pink_jellybean_run_0005
    { 9, 1959, 966, 73, 91, -86, -13 }, // pink_jellybean_run_0006
    { 4, 1915, 1442, 60, 95, -83, -11 }, // pink_jellybean_run_0007
    { 10, 2, 1956, 115, 84, -62, -5 }, // pink_jellybean_death_a_0001
    { 10, 1280, 1098, 103, 81, -33, -23 }, // pink_jellybean_death_a_0002
    { 4, 1724, 1966, 109, 75, -20, -36 }, // pink_jellybean_death_a_0003
    { 5, 728, 1975, 103, 69, -8, -46 }, // pink_jellybean_death_a_0004
    { 9, 1959, 1059, 82, 90, -41, -114 }, // baroness_popcorn_a_0001
    { 9, 1319, 620, 86, 93, -60, -115 }, // baroness_popcorn_a_0002
    { 6, 1523, 783, 83, 97, -78, -110 }, // baroness_popcorn_a_0003
    { 8, 1952, 1902, 85, 94, -91, -98 }, // baroness_popcorn_a_0004
    { 9, 1325, 2, 77, 93, -98, -79 }, // baroness_popcorn_a_0005
    { 8, 1167, 571, 83, 94, -109, -68 }, // baroness_popcorn_a_0006
    { 10, 546, 1959, 83, 87, -112, -42 }, // baroness_popcorn_a_0007
    { 9, 1959, 780, 80, 91, -117, -30 }, // baroness_popcorn_a_0008
    { 9, 1959, 1335, 78, 90, -118, -11 }, // baroness_popcorn_a_0009
    { 9, 1959, 1151, 79, 90, -107, 8 }, // baroness_popcorn_a_0010
    { 9, 1959, 873, 80, 91, -99, 18 }, // baroness_popcorn_a_0011
    { 10, 1337, 1915, 85, 84, -94, 37 }, // baroness_popcorn_a_0012
    { 10, 1758, 1967, 82, 79, -74, 52 }, // baroness_popcorn_a_0013
    { 9, 1959, 1605, 82, 88, -57, 49 }, // baroness_popcorn_a_0014
    { 10, 1959, 462, 87, 86, -41, 49 }, // baroness_popcorn_a_0015
    { 10, 1961, 2, 80, 88, -18, 40 }, // baroness_popcorn_a_0016
    { 10, 760, 1289, 86, 86, -1, 37 }, // baroness_popcorn_a_0017
    { 10, 1959, 550, 80, 86, 12, 17 }, // baroness_popcorn_a_0018
    { 9, 1959, 1695, 81, 88, 20, 2 }, // baroness_popcorn_a_0019
    { 9, 1959, 1427, 80, 89, 25, -15 }, // baroness_popcorn_a_0020
    { 8, 1167, 667, 83, 93, 30, -26 }, // baroness_popcorn_a_0021
    { 9, 1319, 809, 81, 91, 32, -44 }, // baroness_popcorn_a_0022
    { 9, 1325, 97, 79, 92, 33, -64 }, // baroness_popcorn_a_0023
    { 8, 346, 485, 81, 93, 25, -80 }, // baroness_popcorn_a_0024
    { 9, 972, 428, 81, 92, 6, -95 }, // baroness_popcorn_a_0025
    { 9, 372, 1899, 77, 92, -4, -103 }, // baroness_popcorn_a_0026
    { 9, 1380, 1918, 84, 92, -24, -108 }, // baroness_popcorn_a_0027
    { 9, 1319, 715, 83, 92, -31, -110 }, // baroness_popcorn_a_0028
    { 10, 1842, 1976, 68, 68, 40, -73 }, // baroness_popcornFX_a_0001
    { 11, 2, 1239, 74, 79, 25, -99 }, // baroness_popcornFX_a_0002
    { 10, 1378, 1561, 81, 75, 9, -105 }, // baroness_popcornFX_a_0003
    { 10, 1245, 1738, 88, 81, -8, -125 }, // baroness_popcornFX_a_0004
    { 10, 1961, 270, 81, 86, -27, -130 }, // baroness_popcornFX_a_0005
    { 1, 2017, 181, 28, 26, -2, -88 }, // baroness_popcornFX_a_0006
    { 1, 2009, 1424, 36, 39, -36, -88 }, // baroness_popcornFX_a_0007
    { 1, 1329, 588, 39, 39, -58, -87 }, // baroness_popcornFX_a_0008
    { 3, 1999, 1931, 45, 46, -89, -72 }, // baroness_popcornFX_a_0009
    { 11, 143, 1397, 65, 63, -115, -62 }, // baroness_popcornFX_a_0010
    { 7, 1155, 1974, 61, 66, -121, -49 }, // baroness_popcornFX_a_0011
    { 10, 1838, 1712, 81, 83, -150, -27 }, // baroness_popcornFX_a_0012
    { 11, 159, 169, 75, 81, -129, -4 }, // baroness_popcornFX_a_0013
    { 8, 1283, 1180, 87, 76, -134, 16 }, // baroness_popcornFX_a_0014
    { 10, 1102, 1565, 65, 64, -102, 37 }, // baroness_popcornFX_a_0015
    { 0, 2023, 1314, 23, 24, -50, 85 }, // baroness_popcornFX_a_0016
    { 2, 2, 1101, 31, 32, -34, 82 }, // baroness_popcornFX_a_0017
    { 1, 1248, 588, 39, 42, -24, 77 }, // baroness_popcornFX_a_0018
    { 6, 910, 700, 44, 45, -5, 68 }, // baroness_popcornFX_a_0019
    { 0, 1995, 61, 51, 56, 9, 61 }, // baroness_popcornFX_a_0020
    { 7, 1992, 322, 53, 62, 21, 57 }, // baroness_popcornFX_a_0021
    { 11, 152, 1722, 77, 75, 34, 47 }, // baroness_popcornFX_a_0022
    { 11, 73, 1725, 77, 78, 46, 23 }, // baroness_popcornFX_a_0023
    { 10, 1462, 1478, 79, 82, 61, 5 }, // baroness_popcornFX_a_0024
    { 11, 2, 254, 75, 82, 59, -22 }, // baroness_popcornFX_a_0025
    { 0, 2023, 1340, 20, 24, 66, -26 }, // baroness_popcornFX_a_0026
    { 1, 2017, 148, 29, 31, 69, -19 }, // baroness_popcornFX_a_0027
    { 7, 1992, 565, 54, 57, 51, -56 }, // baroness_popcornFX_a_0028
    { 11, 2, 506, 81, 81, 36, -5 }, // baroness_popcorn_b_0001
    { 10, 1543, 1478, 79, 82, 41, -23 }, // baroness_popcorn_b_0002
    { 11, 2, 1887, 78, 78, 42, -40 }, // baroness_popcorn_b_0003
    { 11, 2, 2, 78, 82, 37, -61 }, // baroness_popcorn_b_0004
    { 11, 2, 752, 80, 79, 28, -70 }, // baroness_popcorn_b_0005
    { 11, 84, 666, 78, 79, 20, -87 }, // baroness_popcorn_b_0006
    { 11, 2, 1401, 73, 79, 10, -100 }, // baroness_popcorn_b_0007
    { 10, 1586, 1638, 81, 84, -13, -111 }, // baroness_popcorn_b_0008
    { 11, 80, 170, 77, 81, -32, -111 }, // baroness_popcorn_b_0009
    { 10, 1666, 1724, 77, 84, -49, -112 }, // baroness_popcorn_b_0010
    { 10, 1582, 1724, 82, 84, -73, -108 }, // baroness_popcorn_b_0011
    { 9, 1959, 1785, 87, 81, -97, -96 }, // baroness_popcorn_b_0012
    { 8, 289, 1966, 84, 78, -107, -75 }, // baroness_popcorn_b_0013
    { 9, 1956, 2, 90, 81, -115, -65 }, // baroness_popcorn_b_0014
    { 11, 78, 338, 80, 81, -121, -52 }, // baroness_popcorn_b_0015
    { 10, 1680, 1810, 83, 82, -128, -31 }, // baroness_popcorn_b_0016
    { 10, 1413, 1726, 82, 85, -122, -6 }, // baroness_popcorn_b_0017
    { 9, 1956, 251, 89, 88, -119, 11 }, // baroness_popcorn_b_0018
    { 10, 1745, 1723, 83, 82, -104, 31 }, // baroness_popcorn_b_0019
    { 10, 1341, 1814, 83, 85, -90, 38 }, // baroness_popcorn_b_0020
    { 9, 1956, 85, 90, 81, -72, 46 }, // baroness_popcorn_b_0021
    { 10, 1961, 358, 81, 86, -52, 50 }, // baroness_popcorn_b_0022
    { 10, 1378, 1478, 82, 81, -32, 56 }, // baroness_popcorn_b_0023
    { 10, 1501, 1638, 83, 84, -16, 50 }, // baroness_popcorn_b_0024
    { 10, 1845, 1891, 76, 83, 3, 41 }, // baroness_popcorn_b_0025
    { 11, 160, 85, 75, 81, 16, 31 }, // baroness_popcorn_b_0026
    { 11, 68, 1806, 78, 78, 25, 18 }, // baroness_popcorn_b_0027
    { 11, 83, 915, 77, 80, 31, 5 }, // baroness_popcorn_b_0028
    { 9, 1118, 1949, 97, 96, -41, 42 }, // baroness_popcornFX_b_0001
    { 1, 2017, 42, 29, 34, 23, 52 }, // baroness_popcornFX_b_0002
    { 3, 1999, 1979, 45, 46, 35, 37 }, // baroness_popcornFX_b_0003
    { 7, 1989, 1581, 55, 56, 35, 20 }, // baroness_popcornFX_b_0004
    { 10, 1118, 967, 61, 64, 36, 14 }, // baroness_popcornFX_b_0005
    { 11, 78, 421, 80, 80, 36, -10 }, // baroness_popcornFX_b_0006
    { 9, 1956, 341, 88, 86, 38, -19 }, // baroness_popcornFX_b_0007
    { 10, 1934, 1453, 100, 96, 41, -46 }, // baroness_popcornFX_b_0008
    { 6, 590, 749, 109, 98, 31, -69 }, // baroness_popcornFX_b_0009
    { 6, 1940, 1831, 104, 120, 32, -107 }, // baroness_popcornFX_b_0010
    { 6, 590, 849, 109, 96, 10, -108 }, // baroness_popcornFX_b_0011
    { 1, 1060, 588, 56, 32, 25, -51 }, // baroness_popcornFX_b_0012
    { 1, 1165, 588, 39, 43, 32, -74 }, // baroness_popcornFX_b_0013
    { 10, 704, 1749, 68, 64, -10, -97 }, // baroness_popcornFX_b_0014
    { 5, 1987, 1432, 59, 63, -52, -102 }, // baroness_popcornFX_b_0015
    { 11, 299, 1955, 73, 76, -69, -98 }, // baroness_popcornFX_b_0016
    { 10, 1951, 1270, 95, 89, -92, -97 }, // baroness_popcornFX_b_0017
    { 9, 1299, 232, 106, 101, -119, -93 }, // baroness_popcornFX_b_0018
    { 9, 1596, 1228, 103, 104, -129, -81 }, // baroness_popcornFX_b_0019
    { 0, 2023, 1390, 20, 23, -98, 26 }, // baroness_popcornFX_b_0020
    { 1, 2017, 114, 29, 32, -98, 21 }, // baroness_popcornFX_b_0021
    { 1, 1289, 588, 38, 42, -89, 33 }, // baroness_popcornFX_b_0022
    { 1, 2009, 1465, 35, 39, -73, 48 }, // baroness_popcornFX_b_0023
    { 0, 1995, 2, 51, 57, -72, 47 }, // baroness_popcornFX_b_0024
    { 10, 1118, 899, 61, 66, -75, 44 }, // baroness_popcornFX_b_0025
    { 10, 1911, 1806, 78, 83, -65, 37 }, // baroness_popcornFX_b_0026
    { 6, 1694, 1152, 83, 89, -63, 34 }, // baroness_popcornFX_b_0027
    { 10, 1242, 1915, 93, 92, -58, 39 }, // baroness_popcornFX_b_0028
    { 11, 2, 833, 79, 80, -109, 4 }, // baroness_popcorn_c_0001
    { 11, 81, 86, 77, 81, -98, 19 }, // baroness_popcorn_c_0002
    { 10, 1961, 92, 85, 87, -89, 27 }, // baroness_popcorn_c_0003
    { 10, 1765, 1882, 78, 83, -67, 38 }, // baroness_popcorn_c_0004
    { 11, 2, 915, 79, 80, -51, 47 }, // baroness_popcorn_c_0005
    { 10, 1418, 1638, 81, 85, -37, 43 }, // baroness_popcorn_c_0006
    { 10, 1260, 1638, 80, 86, -20, 41 }, // baroness_popcorn_c_0007
    { 11, 2, 170, 76, 82, 0, 36 }, // baroness_popcorn_c_0008
    { 10, 974, 476, 223, 216, -132, -98 }, // baroness_popcorn_c_0009
    { 10, 1342, 1638, 74, 86, 26, 12 }, // baroness_popcorn_c_0010
    { 11, 2, 86, 77, 82, 32, 1 }, // baroness_popcorn_c_0011
    { 10, 1590, 1897, 81, 84, 38, -17 }, // baroness_popcorn_c_0012
    { 10, 1335, 1726, 76, 86, 45, -31 }, // baroness_popcorn_c_0013
    { 11, 2, 422, 74, 82, 41, -50 }, // baroness_popcorn_c_0014
    { 11, 82, 2, 77, 81, 35, -62 }, // baroness_popcorn_c_0015
    { 10, 1961, 181, 81, 87, 21, -82 }, // baroness_popcorn_c_0016
    { 10, 1597, 1810, 81, 84, 6, -88 }, // baroness_popcorn_c_0017
    { 9, 1959, 1243, 79, 90, -6, -92 }, // baroness_popcorn_c_0018
    { 10, 1624, 1478, 79, 82, -23, -90 }, // baroness_popcorn_c_0019
    { 10, 1754, 1638, 82, 83, -45, -96 }, // baroness_popcorn_c_0020
    { 6, 1233, 783, 120, 173, -102, -92 }, // baroness_popcorn_c_0021
    { 10, 1505, 1899, 83, 84, -83, -90 }, // baroness_popcorn_c_0022
    { 10, 1838, 1627, 82, 83, -91, -77 }, // baroness_popcorn_c_0023
    { 10, 1669, 1638, 83, 83, -108, -68 }, // baroness_popcorn_c_0024
    { 11, 84, 747, 78, 79, -110, -48 }, // baroness_popcorn_c_0025
    { 10, 1830, 1797, 79, 83, -115, -40 }, // baroness_popcorn_c_0026
    { 10, 1512, 1811, 83, 84, -120, -31 }, // baroness_popcorn_c_0027
    { 10, 1921, 1721, 80, 83, -117, -15 }, // baroness_popcorn_c_0028
    { 10, 1673, 1981, 68, 64, -115, -46 }, // baroness_popcornFX_c_0001
    { 11, 154, 1638, 69, 77, -126, -32 }, // baroness_popcornFX_c_0002
    { 4, 1611, 1966, 111, 78, -161, -13 }, // baroness_popcornFX_c_0003
    { 11, 79, 254, 81, 78, -125, 3 }, // baroness_popcornFX_c_0004
    { 10, 1951, 1361, 94, 83, -129, 31 }, // baroness_popcornFX_c_0005
    { 8, 190, 1966, 97, 79, -119, 49 }, // baroness_popcornFX_c_0006
    { 4, 1915, 1036, 124, 205, -27, -102 }, // baroness_popcornFX_c_0007
    { 1, 2017, 78, 26, 34, -25, 74 }, // baroness_popcornFX_c_0008
    { 5, 1567, 1153, 182, 222, -69, -109 }, // baroness_popcornFX_c_0009
    { 1, 1206, 588, 40, 42, 2, 68 }, // baroness_popcornFX_c_0010
    { 0, 1017, 1922, 52, 60, 13, 53 }, // baroness_popcornFX_c_0011
    { 10, 1912, 1976, 65, 68, 17, 42 }, // baroness_popcornFX_c_0012
    { 11, 2, 589, 80, 80, 31, 32 }, // baroness_popcornFX_c_0013
    { 9, 1955, 1518, 88, 85, 38, 15 }, // baroness_popcornFX_c_0014
    { 4, 1915, 1243, 114, 197, 28, -110 }, // baroness_popcornFX_c_0015
    { 7, 1092, 1412, 150, 85, -57, -16 }, // baroness_popcornFX_c_0016
    { 2, 68, 1101, 30, 31, 68, -38 }, // baroness_popcornFX_c_0017
    { 1, 2017, 2, 29, 38, 55, -64 }, // baroness_popcornFX_c_0018
    { 3, 2007, 1102, 39, 45, 41, -78 }, // baroness_popcornFX_c_0019
    { 0, 1995, 346, 42, 51, 33, -87 }, // baroness_popcornFX_c_0020
    { 4, 1855, 1036, 57, 62, 8, -103 }, // baroness_popcornFX_c_0021
    { 1, 1601, 958, 63, 259, -15, -111 }, // baroness_popcornFX_c_0022
    { 10, 1673, 1896, 83, 83, -45, -124 }, // baroness_popcornFX_c_0023
    { 10, 1242, 1822, 97, 91, -77, -133 }, // baroness_popcornFX_c_0024
    { 9, 809, 791, 98, 98, -100, -136 }, // baroness_popcornFX_c_0025
    { 10, 1102, 1468, 96, 95, -113, -136 }, // baroness_popcornFX_c_0026
    { 1, 2009, 1577, 34, 32, -90, -43 }, // baroness_popcornFX_c_0027
    { 9, 1407, 937, 230, 201, -99, -53 }, // baroness_popcornFX_c_0028
    { 1, 2009, 1823, 32, 32, -16, -18 }, // gumballs_a_0001
    { 1, 2009, 1611, 32, 34, -15, -19 }, // gumballs_a_0002
    { 1, 2009, 1647, 32, 34, -16, -19 }, // gumballs_a_0003
    { 7, 897, 1242, 102, 74, -53, -69 }, // gumballs_death_a_0001
    { 10, 1039, 1638, 118, 99, -62, -91 }, // gumballs_death_a_0002
    { 9, 1271, 515, 131, 103, -72, -97 }, // gumballs_death_a_0003
    { 10, 631, 1930, 142, 111, -79, -104 }, // gumballs_death_a_0004
    { 6, 908, 213, 153, 121, -92, -113 }, // gumballs_death_a_0005
    { 10, 328, 1811, 156, 127, -94, -125 }, // gumballs_death_a_0006
    { 10, 2, 1838, 149, 116, -83, -129 }, // gumballs_death_a_0007
    { 7, 2, 972, 146, 81, -77, -101 }, // gumballs_death_a_0008
    { 0, 1410, 513, 143, 32, -76, -65 }, // gumballs_death_a_0009
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 1, 2009, 1788, 31, 33, -14, -18 }, // gumballs_b_0001
    { 1, 1370, 588, 32, 32, -14, -18 }, // gumballs_b_0002
    { 1, 2009, 1683, 34, 32, -14, -17 }, // gumballs_b_0003
    { 4, 1775, 1036, 78, 66, -37, -63 }, // gumballs_death_b_0001
    { 4, 1835, 1966, 108, 79, -46, -75 }, // gumballs_death_b_0002
    { 7, 1092, 1622, 125, 87, -53, -81 }, // gumballs_death_b_0003
    { 10, 153, 1940, 136, 94, -58, -88 }, // gumballs_death_b_0004
    { 9, 968, 1949, 148, 96, -67, -93 }, // gumballs_death_b_0005
    { 8, 853, 1553, 158, 95, -72, -94 }, // gumballs_death_b_0006
    { 7, 492, 1462, 122, 89, -57, -96 }, // gumballs_death_b_0007
    { 0, 1691, 513, 118, 27, -56, -49 }, // gumballs_death_b_0008
    { 0, 1944, 2012, 100, 26, -52, -54 }, // gumballs_death_b_0009
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 2, 834, 1921, 31, 30, -15, -16 }, // gumballs_c_0001
    { 1, 1404, 588, 32, 32, -15, -17 }, // gumballs_c_0002
    { 2, 35, 1101, 31, 32, -15, -18 }, // gumballs_c_0003
    { 9, 1956, 168, 90, 81, -37, -78 }, // gumballs_death_cd_0001
    { 10, 1023, 1878, 115, 93, -50, -89 }, // gumballs_death_cd_0002
    { 9, 1271, 408, 134, 105, -60, -101 }, // gumballs_death_cd_0003
    { 10, 631, 1815, 142, 113, -62, -110 }, // gumballs_death_cd_0004
    { 10, 162, 1816, 155, 121, -64, -121 }, // gumballs_death_cd_0005
    { 6, 946, 1930, 167, 116, -72, -123 }, // gumballs_death_cd_0006
    { 1, 1389, 1950, 171, 82, -72, -100 }, // gumballs_death_cd_0007
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 1, 1537, 1348, 34, 33, -17, -18 }, // gumballs_d_0001
    { 1, 2009, 1753, 32, 33, -15, -18 }, // gumballs_d_0002
    { 2, 2008, 1387, 32, 32, -14, -16 }, // gumballs_d_0003
    { 9, 1956, 168, 90, 81, -37, -78 }, // gumballs_death_cd_0001
    { 10, 1023, 1878, 115, 93, -50, -89 }, // gumballs_death_cd_0002
    { 9, 1271, 408, 134, 105, -60, -101 }, // gumballs_death_cd_0003
    { 10, 631, 1815, 142, 113, -62, -110 }, // gumballs_death_cd_0004
    { 10, 162, 1816, 155, 121, -64, -121 }, // gumballs_death_cd_0005
    { 6, 946, 1930, 167, 116, -72, -123 }, // gumballs_death_cd_0006
    { 1, 1389, 1950, 171, 82, -72, -100 }, // gumballs_death_cd_0007
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 1, 1537, 1312, 34, 34, -16, -19 }, // gumballs_e_0001
    { 1, 2009, 1717, 32, 34, -14, -20 }, // gumballs_e_0002
    { 1, 2009, 1506, 34, 33, -16, -19 }, // gumballs_e_0003
    { 9, 1956, 168, 90, 81, -37, -78 }, // gumballs_death_cd_0001
    { 10, 1023, 1878, 115, 93, -50, -89 }, // gumballs_death_cd_0002
    { 9, 1271, 408, 134, 105, -60, -101 }, // gumballs_death_cd_0003
    { 10, 631, 1815, 142, 113, -62, -110 }, // gumballs_death_cd_0004
    { 10, 162, 1816, 155, 121, -64, -121 }, // gumballs_death_cd_0005
    { 6, 946, 1930, 167, 116, -72, -123 }, // gumballs_death_cd_0006
    { 1, 1389, 1950, 171, 82, -72, -100 }, // gumballs_death_cd_0007
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 2, 2008, 1454, 31, 31, -14, -16 }, // gumballs_f_0001
    { 1, 2009, 1541, 33, 34, -17, -19 }, // gumballs_f_0002
    { 2, 2008, 1421, 32, 31, -16, -17 }, // gumballs_f_0003
    { 5, 998, 1975, 78, 66, -37, -63 }, // gumballs_death_f_0001
    { 6, 1233, 958, 108, 79, -46, -75 }, // gumballs_death_f_0002
    { 9, 680, 535, 125, 86, -53, -81 }, // gumballs_death_f_0003
    { 10, 291, 1940, 136, 93, -58, -88 }, // gumballs_death_f_0004
    { 8, 196, 485, 148, 97, -67, -94 }, // gumballs_death_f_0005
    { 8, 775, 1936, 158, 93, -72, -92 }, // gumballs_death_f_0006
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 0, 2023, 1366, 23, 22, -11, -10 }, // gumballs_trail_0001
    { 0, 2023, 1415, 20, 21, -10, -9 }, // gumballs_trail_0002
    { 0, 2023, 1438, 16, 18, -6, -9 }, // gumballs_trail_0003
    { 0, 1055, 1820, 14, 14, -7, -6 }, // gumballs_trail_0004
    { 0, 1931, 2012, 11, 11, -6, -5 }, // gumballs_trail_0005
    { 0, 343, 2038, 9, 7, -3, -2 }, // gumballs_trail_0006
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 10, 775, 1749, 141, 125, -71, -52 }, // baroness_head_0001
    { 8, 432, 771, 156, 124, -78, -56 }, // baroness_head_0002
    { 10, 169, 1511, 170, 137, -90, -59 }, // baroness_head_0003
    { 10, 328, 1671, 162, 138, -92, -69 }, // baroness_head_0004
    { 10, 2, 1697, 158, 139, -80, -71 }, // baroness_head_0005
    { 9, 963, 1500, 249, 230, -128, -122 }, // peppermint_0001
    { 10, 493, 2, 243, 230, -125, -122 }, // peppermint_0002
    { 9, 1214, 1452, 246, 232, -128, -124 }, // peppermint_0003
    { 9, 1713, 1639, 244, 227, -126, -120 }, // peppermint_0004
    { 9, 1219, 1686, 246, 230, -128, -123 }, // peppermint_0005
    { 9, 1407, 2, 245, 228, -127, -121 }, // peppermint_0006
    { 9, 1709, 941, 244, 231, -124, -123 }, // peppermint_0007
    { 9, 1349, 1163, 245, 231, -126, -123 }, // peppermint_0008
    { 10, 738, 2, 243, 230, -125, -121 }, // peppermint_0009
    { 9, 1462, 1396, 245, 231, -126, -123 }, // peppermint_0010
    { 9, 1160, 929, 245, 232, -126, -124 }, // peppermint_0011
    { 9, 1709, 1407, 244, 230, -125, -121 }, // peppermint_0012
    { 9, 1407, 232, 245, 228, -126, -122 }, // peppermint_0013
    { 9, 1709, 2, 245, 230, -125, -122 }, // peppermint_0014
    { 9, 1078, 2, 245, 228, -126, -120 }, // peppermint_0015
    { 10, 1228, 2, 243, 229, -125, -122 }, // peppermint_0016
    { 10, 1717, 233, 242, 227, -125, -120 }, // peppermint_0017
    { 10, 2, 2, 244, 226, -125, -120 }, // peppermint_0018
    { 10, 1716, 462, 241, 233, -124, -124 }, // peppermint_0019
    { 10, 2, 463, 240, 230, -122, -123 }, // peppermint_0020
    { 10, 1717, 2, 242, 229, -125, -121 }, // peppermint_0021
    { 10, 736, 234, 240, 230, -123, -122 }, // peppermint_0022
    { 10, 1473, 2, 242, 234, -124, -125 }, // peppermint_0023
    { 9, 1407, 702, 244, 233, -125, -125 }, // peppermint_0024
    { 9, 1709, 707, 244, 232, -126, -125 }, // peppermint_0025
    { 10, 493, 234, 241, 233, -124, -125 }, // peppermint_0026
    { 9, 1709, 1174, 244, 231, -124, -122 }, // peppermint_0027
    { 10, 1228, 233, 242, 230, -124, -122 }, // peppermint_0028
    { 9, 1467, 1639, 244, 229, -125, -122 }, // peppermint_0029
    { 10, 1472, 238, 242, 227, -123, -121 }, // peppermint_0030
    { 10, 983, 2, 243, 230, -125, -124 }, // peppermint_0031
    { 5, 1157, 1982, 74, 64, -59, -99 }, // peppermint_shine_0001
    { 5, 1078, 1982, 77, 64, -61, -100 }, // peppermint_shine_0002
    { 7, 999, 1974, 77, 66, -59, -100 }, // peppermint_shine_0003
    { 0, 1017, 2012, 191, 22, -100, 91 }, // peppermint_shadow_0001
    { 0, 1210, 2012, 188, 22, -98, 91 }, // peppermint_shadow_0002
    { 0, 1400, 2012, 187, 22, -98, 92 }, // peppermint_shadow_0003
    { 2, 201, 1955, 197, 68, -103, -39 }, // baroness_candy_platform_0001
    { 1, 1190, 1950, 197, 70, -103, -40 }, // baroness_candy_platform_0002
    { 2, 2, 1955, 197, 69, -103, -40 }, // baroness_candy_platform_0003
    { 3, 744, 1995, 57, 48, -149, -13 }, // baroness_candy_platform_left_flappers_0001
    { 6, 1211, 1583, 60, 52, -149, -48 }, // baroness_candy_platform_left_flappers_0002
    { 7, 1725, 893, 55, 52, -145, -48 }, // baroness_candy_platform_left_flappers_0003
    { 6, 848, 700, 60, 45, -150, -32 }, // baroness_candy_platform_left_flappers_0004
    { 7, 618, 1664, 60, 48, -153, -14 }, // baroness_candy_platform_left_flappers_0005
    { 0, 1995, 234, 48, 55, -142, -13 }, // baroness_candy_platform_left_flappers_0006
    { 0, 1995, 291, 48, 53, -140, -15 }, // baroness_candy_platform_left_flappers_0007
    { 0, 1909, 513, 71, 46, 84, -18 }, // baroness_candy_platform_right_flappers_0001
    { 7, 508, 1096, 72, 54, 82, -44 }, // baroness_candy_platform_right_flappers_0002
    { 7, 1664, 893, 59, 52, 86, -44 }, // baroness_candy_platform_right_flappers_0003
    { 6, 1356, 1995, 68, 48, 85, -36 }, // baroness_candy_platform_right_flappers_0004
    { 6, 780, 700, 66, 47, 87, -17 }, // baroness_candy_platform_right_flappers_0005
    { 6, 1426, 1995, 64, 49, 84, -11 }, // baroness_candy_platform_right_flappers_0006
    { 6, 590, 947, 67, 46, 82, -13 }, // baroness_candy_platform_right_flappers_0007
    { 7, 1591, 1990, 65, 54, -158, -20 }, // baroness_candy_platform_left_flappers_fast_0002
    { 0, 1995, 177, 49, 55, -143, -13 }, // baroness_candy_platform_left_flappers_fast_0006
    { 7, 1989, 1639, 56, 53, -146, -15 }, // baroness_candy_platform_left_flappers_fast_0003
    { 10, 1765, 1807, 63, 63, -155, -48 }, // baroness_candy_platform_left_flappers_fast_0004
    { 7, 541, 493, 63, 54, -153, -40 }, // baroness_candy_platform_left_flappers_fast_0005
    { 6, 1284, 1995, 70, 50, 84, -20 }, // baroness_candy_platform_right_flappers_fast_0002
    { 6, 1492, 1995, 64, 49, 84, -11 }, // baroness_candy_platform_right_flappers_fast_0006
    { 3, 670, 1995, 72, 50, 82, -17 }, // baroness_candy_platform_right_flappers_fast_0003
    { 5, 1489, 968, 73, 54, 83, -44 }, // baroness_candy_platform_right_flappers_fast_0004
    { 6, 1143, 1583, 66, 53, 85, -41 }, // baroness_candy_platform_right_flappers_fast_0005
    { 0, 1995, 491, 41, 19, 9, -3 }, // baroness_candy_platform_sweat_0001
    { 0, 1017, 1984, 44, 26, 10, -4 }, // baroness_candy_platform_sweat_0002
    { 0, 1995, 461, 48, 28, 9, -4 }, // baroness_candy_platform_sweat_0003
    { 1, 1118, 588, 45, 29, 12, -3 }, // baroness_candy_platform_sweat_0004
    { 0, 1995, 430, 49, 29, 13, -2 }, // baroness_candy_platform_sweat_0005
    { 0, 1995, 399, 50, 29, 11, 1 }, // baroness_candy_platform_sweat_0006
    { 1, 863, 2022, 33, 23, 36, 12 }, // baroness_candy_platform_sweat_0007
    { 1, 825, 2018, 36, 27, 45, 18 }, // baroness_candy_platform_sweat_0008
    { 1, 2, 2025, 38, 20, 47, 29 }, // baroness_candy_platform_sweat_0009
    { 0, 1931, 2025, 1, 1, 0, 0 }, // (vacio)
    { 12, 2, 2, 295, 305, -132, -144 }, // waffle_pain_0001
    { 12, 2, 2, 295, 305, -132, -144 }, // waffle_pain_0001
    { 12, 2, 309, 295, 302, -133, -141 }, // waffle_pain_0002
    { 12, 299, 2, 290, 292, -131, -132 }, // waffle_pain_0003
    { 12, 286, 1456, 281, 281, -131, -126 }, // waffle_pain_0004
    { 12, 288, 1180, 280, 273, -133, -118 }, // waffle_pain_0005
    { 12, 290, 906, 280, 272, -133, -116 }, // waffle_pain_0006
    { 12, 2, 613, 296, 291, -148, -132 }, // waffle_pain_0007
    { 12, 2, 613, 296, 291, -148, -132 }, // waffle_pain_0007
    { 12, 299, 296, 287, 282, -141, -126 }, // waffle_pain_0008
    { 12, 2, 1456, 282, 276, -142, -117 }, // waffle_pain_0009
    { 12, 2, 1180, 284, 274, -142, -116 }, // waffle_pain_0010
    { 12, 2, 906, 286, 272, -142, -114 }, // waffle_pain_0011
    { 12, 2, 1734, 282, 272, -140, -116 }, // waffle_pain_0012
    { 12, 807, 2, 43, 65, -20, -42 }, // waffle_trail_0001
    { 12, 750, 2, 55, 76, -27, -42 }, // waffle_trail_0002
    { 12, 750, 1949, 49, 79, -26, -42 }, // waffle_trail_0003
    { 12, 781, 1872, 44, 74, -24, -42 }, // waffle_trail_0004
    { 12, 750, 80, 59, 72, -30, -43 }, // waffle_trail_0005
    { 12, 563, 752, 45, 79, -20, -43 }, // waffle_trail_0006
    { 12, 610, 752, 54, 62, -28, -42 }, // waffle_trail_0007
    { 12, 642, 1949, 53, 80, -27, -43 }, // waffle_trail_0008
    { 12, 848, 1990, 36, 42, -18, -27 }, // waffle_trail_0009
    { 12, 781, 1794, 56, 76, -29, -42 }, // waffle_trail_0010
    { 12, 801, 1948, 45, 62, -25, -40 }, // waffle_trail_0011
    { 12, 697, 1949, 51, 80, -26, -43 }, // waffle_trail_0012
    { 12, 848, 1933, 42, 55, -19, -38 }, // waffle_trail_0013
    { 12, 569, 1632, 54, 80, -25, -43 }, // waffle_trail_0014
    { 12, 827, 1872, 46, 59, -20, -43 }, // waffle_trail_0015
    { 12, 807, 2, 43, 65, -20, -42 }, // waffle_trail_0001
    { 12, 781, 1872, 44, 74, -24, -42 }, // waffle_trail_0004
    { 12, 848, 1990, 36, 42, -18, -27 }, // waffle_trail_0009
    { 12, 504, 1949, 67, 87, -90, -1 }, // jellybean_death_b_0001
    { 12, 588, 466, 100, 98, -99, -52 }, // jellybean_death_b_0002
    { 12, 591, 171, 103, 113, -76, -72 }, // jellybean_death_b_0003
    { 12, 570, 1356, 105, 72, -48, -89 }, // jellybean_death_b_0004
    { 12, 573, 1949, 67, 85, -90, 1 }, // pink_jellybean_death_b_0001
    { 12, 404, 1921, 98, 98, -100, -52 }, // pink_jellybean_death_b_0002
    { 12, 696, 171, 102, 113, -77, -72 }, // pink_jellybean_death_b_0003
    { 12, 677, 1356, 102, 72, -47, -89 }, // pink_jellybean_death_b_0004
    { 12, 563, 833, 68, 70, -14, -45 }, // xs_explosion_light_0001
    { 12, 286, 1921, 116, 125, -40, -69 }, // xs_explosion_light_0002
    { 12, 435, 754, 126, 139, -46, -74 }, // xs_explosion_light_0003
    { 12, 300, 754, 133, 150, -46, -79 }, // xs_explosion_light_0004
    { 12, 634, 1794, 145, 153, -55, -83 }, // xs_explosion_light_0005
    { 12, 634, 1632, 149, 160, -54, -84 }, // xs_explosion_light_0006
    { 12, 588, 296, 152, 168, -58, -90 }, // xs_explosion_light_0007
    { 12, 467, 580, 161, 170, -64, -94 }, // xs_explosion_light_0008
    { 12, 591, 2, 157, 167, -59, -92 }, // xs_explosion_light_0009
    { 12, 300, 580, 165, 172, -62, -93 }, // xs_explosion_light_0010
    { 12, 570, 1180, 172, 174, -69, -98 }, // xs_explosion_light_0011
    { 12, 569, 1455, 169, 175, -66, -97 }, // xs_explosion_light_0012
    { 12, 461, 1739, 171, 179, -64, -98 }, // xs_explosion_light_0013
    { 12, 286, 1739, 173, 180, -68, -103 }, // xs_explosion_light_0014
};
static constexpr int16_t gum_body[11] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
static constexpr int16_t gum_lid[11] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21};
static constexpr int16_t waffle_part[8] = {36, 37, 38, 39, 40, 41, 42, 43};
static constexpr int16_t pop_ball[3] = {83, 85, 87};
static constexpr int16_t pop_fx[3] = {84, 86, 88};
static constexpr int16_t gum_ball[6] = {89, 91, 93, 95, 97, 99};
static constexpr int16_t gum_die[6] = {90, 92, 94, 96, 98, 100};
}
