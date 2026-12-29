#pragma once
#include "atlas_types.h"
// GENERADO por tools/pack_dice_horse_atlas.py
namespace dice_horse_art
{
constexpr int pages = 7;
enum Clip { Hidden, Intro, IntroBody, Idle, Attack, Death, Gift, GiftBurst, ShoeA, ShoeB, ShoePinkA, ShoePinkB, RunA, RunB, CaddyA, CaddyB, CaddyC, Cloaked, Crouch, Leap, LeapLoop, Spring, PuffA, PuffB, PuffC, ShrinkFx, Magnet, MagnetZap, MagnetPop, MagnetTrailA, MagnetTrailB, MagnetTrailC, MagnetTrailD, MagnetTrailE, MagnetTrailF, ExSpark, SmallDeathA, SmallDeathB, GrowFx, Bomb, BombBlast, BombDust, HitDust, HitSpark, ParrySpark, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 3, 12.00000f, true}, // Hidden
    {3, 28, 24.00000f, true}, // Intro
    {31, 28, 24.00000f, true}, // IntroBody
    {59, 14, 24.00000f, true}, // Idle
    {73, 41, 24.00000f, true}, // Attack
    {114, 11, 24.00000f, true}, // Death
    {125, 8, 24.00000f, true}, // Gift
    {133, 14, 24.00000f, false}, // GiftBurst
    {147, 8, 24.00000f, true}, // ShoeA
    {155, 8, 24.00000f, true}, // ShoeB
    {163, 8, 24.00000f, true}, // ShoePinkA
    {171, 8, 24.00000f, true}, // ShoePinkB
    {179, 16, 24.00000f, true}, // RunA
    {195, 16, 24.00000f, true}, // RunB
    {211, 16, 24.00000f, true}, // CaddyA
    {227, 16, 24.00000f, true}, // CaddyB
    {243, 16, 24.00000f, true}, // CaddyC
    {259, 16, 24.00000f, true}, // Cloaked
    {275, 4, 24.00000f, false}, // Crouch
    {279, 8, 24.00000f, true}, // Leap
    {287, 10, 24.00000f, true}, // LeapLoop
    {297, 8, 24.00000f, true}, // Spring
    {305, 7, 24.00000f, true}, // PuffA
    {312, 7, 24.00000f, true}, // PuffB
    {319, 7, 24.00000f, true}, // PuffC
    {326, 4, 24.00000f, true}, // ShrinkFx
    {330, 20, 24.00000f, true}, // Magnet
    {350, 20, 24.00000f, true}, // MagnetZap
    {370, 17, 24.00000f, true}, // MagnetPop
    {387, 19, 24.00000f, false}, // MagnetTrailA
    {406, 17, 24.00000f, false}, // MagnetTrailB
    {423, 19, 24.00000f, false}, // MagnetTrailC
    {442, 14, 24.00000f, false}, // MagnetTrailD
    {456, 17, 24.00000f, false}, // MagnetTrailE
    {473, 16, 24.00000f, false}, // MagnetTrailF
    {489, 15, 24.00000f, false}, // ExSpark
    {504, 4, 24.00000f, true}, // SmallDeathA
    {508, 4, 24.00000f, true}, // SmallDeathB
    {512, 4, 24.00000f, true}, // GrowFx
    {516, 7, 24.00000f, true}, // Bomb
    {523, 14, 24.00000f, true}, // BombBlast
    {537, 14, 24.00000f, true}, // BombDust
    {551, 11, 24.00000f, false}, // HitDust
    {562, 9, 24.00000f, false}, // HitSpark
    {571, 9, 24.00000f, false}, // ParrySpark
    {580, 1, 24.00000f, false}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 1, 755, 1860, 373, 128, -269, 88 }, // kd_horse_intro_boil_0001
    { 1, 379, 1860, 374, 131, -270, 86 }, // kd_horse_intro_boil_0002
    { 1, 2, 1889, 375, 131, -269, 87 }, // kd_horse_intro_boil_0003
    { 1, 1130, 1836, 264, 186, -220, -288 }, // kd_horse_intro_0001
    { 0, 2, 1583, 271, 318, -222, -302 }, // kd_horse_intro_0002
    { 1, 1706, 2, 306, 501, -219, -341 }, // kd_horse_intro_0003
    { 0, 697, 748, 321, 740, -245, -356 }, // kd_horse_intro_0004
    { 0, 2, 2, 323, 789, -228, -376 }, // kd_horse_intro_0005
    { 0, 2, 793, 309, 788, -245, -389 }, // kd_horse_intro_0006
    { 0, 313, 793, 382, 763, -285, -381 }, // kd_horse_intro_0007
    { 0, 327, 2, 409, 744, -295, -380 }, // kd_horse_intro_0008
    { 0, 738, 2, 430, 712, -287, -389 }, // kd_horse_intro_0009
    { 0, 1170, 2, 485, 674, -316, -383 }, // kd_horse_intro_0010
    { 0, 1170, 678, 504, 659, -329, -392 }, // kd_horse_intro_0011
    { 0, 1020, 1339, 501, 633, -330, -399 }, // kd_horse_intro_0012
    { 1, 740, 627, 495, 611, -326, -399 }, // kd_horse_intro_0013
    { 2, 1368, 585, 463, 581, -305, -388 }, // kd_horse_intro_0014
    { 1, 790, 2, 419, 610, -283, -390 }, // kd_horse_intro_0015
    { 1, 2, 1264, 366, 623, -275, -392 }, // kd_horse_intro_0016
    { 0, 1676, 645, 363, 640, -263, -404 }, // kd_horse_intro_0017
    { 0, 1676, 2, 358, 641, -263, -399 }, // kd_horse_intro_0018
    { 0, 1676, 1287, 358, 636, -260, -393 }, // kd_horse_intro_0019
    { 1, 2, 2, 359, 632, -268, -391 }, // kd_horse_intro_0020
    { 1, 2, 636, 366, 626, -265, -393 }, // kd_horse_intro_0021
    { 1, 370, 627, 368, 617, -267, -392 }, // kd_horse_intro_0022
    { 3, 1357, 2, 374, 539, -268, -324 }, // kd_horse_intro_0023
    { 4, 346, 1467, 372, 491, -268, -275 }, // kd_horse_intro_0024
    { 5, 1367, 311, 372, 421, -266, -205 }, // kd_horse_intro_0025
    { 5, 893, 716, 373, 410, -269, -194 }, // kd_horse_intro_0026
    { 4, 1590, 1474, 453, 381, -351, -165 }, // kd_horse_intro_0027
    { 5, 927, 2, 438, 393, -336, -178 }, // kd_horse_intro_0028
    { 1, 755, 1860, 373, 128, -269, 88 }, // kd_horse_intro_boil_0001
    { 1, 379, 1860, 374, 131, -270, 86 }, // kd_horse_intro_boil_0002
    { 1, 2, 1889, 375, 131, -269, 87 }, // kd_horse_intro_boil_0003
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 4, 2, 1467, 342, 492, -269, -211 }, // kd_horse_idle_0001
    { 4, 891, 971, 321, 494, -256, -217 }, // kd_horse_idle_0002
    { 4, 439, 993, 353, 468, -270, -206 }, // kd_horse_idle_0003
    { 4, 1214, 999, 369, 428, -253, -203 }, // kd_horse_idle_0004
    { 2, 963, 2, 403, 582, -242, -195 }, // kd_horse_idle_0005
    { 3, 461, 1690, 393, 341, -218, -179 }, // kd_horse_idle_0006
    { 2, 483, 1757, 400, 275, -222, -165 }, // kd_horse_idle_0007
    { 1, 1416, 1750, 421, 279, -245, -147 }, // kd_horse_idle_0008
    { 4, 1458, 503, 452, 494, -278, -126 }, // kd_horse_idle_0009
    { 3, 2, 1690, 457, 301, -305, -91 }, // kd_horse_idle_0010
    { 5, 2, 2, 463, 362, -325, -125 }, // kd_horse_idle_0011
    { 5, 454, 370, 437, 424, -309, -148 }, // kd_horse_idle_0012
    { 4, 1590, 999, 421, 473, -306, -182 }, // kd_horse_idle_0013
    { 3, 481, 1125, 382, 550, -288, -198 }, // kd_horse_idle_0014
    { 4, 2, 1467, 342, 492, -269, -211 }, // kd_horse_idle_0001
    { 4, 891, 971, 321, 494, -256, -217 }, // kd_horse_idle_0002
    { 4, 439, 993, 353, 468, -270, -206 }, // kd_horse_idle_0003
    { 4, 1214, 999, 369, 428, -253, -203 }, // kd_horse_idle_0004
    { 2, 963, 2, 403, 582, -242, -195 }, // kd_horse_idle_0005
    { 3, 461, 1690, 393, 341, -218, -179 }, // kd_horse_idle_0006
    { 2, 483, 1757, 400, 275, -222, -165 }, // kd_horse_idle_0007
    { 2, 1499, 1749, 419, 296, -219, -183 }, // kd_horse_attack_0001
    { 5, 1367, 2, 424, 307, -222, -188 }, // kd_horse_attack_0002
    { 2, 2, 1676, 479, 322, -265, -200 }, // kd_horse_attack_0003
    { 5, 2, 366, 450, 355, -234, -223 }, // kd_horse_attack_0004
    { 3, 1358, 1598, 466, 374, -242, -241 }, // kd_horse_attack_0005
    { 5, 2, 723, 429, 395, -186, -196 }, // kd_horse_attack_0006
    { 4, 2, 993, 435, 469, -123, -216 }, // kd_horse_attack_0007
    { 3, 915, 2, 440, 544, -85, -277 }, // kd_horse_attack_0008
    { 2, 2, 2, 466, 593, -102, -305 }, // kd_horse_attack_0009
    { 1, 1211, 2, 493, 604, -128, -308 }, // kd_horse_attack_0010
    { 1, 370, 1246, 567, 612, -200, -319 }, // kd_horse_attack_0011
    { 2, 573, 590, 545, 583, -179, -308 }, // kd_horse_attack_0012
    { 3, 2, 1125, 477, 563, -105, -295 }, // kd_horse_attack_0013
    { 3, 467, 2, 446, 565, -76, -294 }, // kd_horse_attack_0014
    { 3, 2, 2, 463, 573, -83, -298 }, // kd_horse_attack_0015
    { 1, 939, 1240, 475, 594, -94, -289 }, // kd_horse_attack_0016
    { 2, 470, 2, 491, 586, -106, -281 }, // kd_horse_attack_0017
    { 2, 590, 1175, 475, 580, -118, -281 }, // kd_horse_attack_0018
    { 2, 1067, 1175, 430, 579, -127, -287 }, // kd_horse_attack_0019
    { 1, 363, 2, 425, 623, -185, -320 }, // kd_horse_attack_0020
    { 1, 1416, 1154, 424, 594, -234, -288 }, // kd_horse_attack_0021
    { 2, 1499, 1168, 404, 579, -264, -270 }, // kd_horse_attack_0022
    { 3, 1357, 543, 472, 531, -299, -231 }, // kd_horse_attack_0023
    { 4, 1033, 2, 502, 466, -305, -187 }, // kd_horse_attack_0024
    { 3, 865, 1596, 491, 385, -295, -133 }, // kd_horse_attack_0025
    { 5, 467, 2, 458, 366, -263, -142 }, // kd_horse_attack_0026
    { 5, 893, 397, 412, 317, -222, -152 }, // kd_horse_attack_0027
    { 1, 1416, 1750, 421, 279, -245, -147 }, // kd_horse_idle_0008
    { 4, 1458, 503, 452, 494, -278, -126 }, // kd_horse_idle_0009
    { 3, 2, 1690, 457, 301, -305, -91 }, // kd_horse_idle_0010
    { 5, 2, 2, 463, 362, -325, -125 }, // kd_horse_idle_0011
    { 5, 454, 370, 437, 424, -309, -148 }, // kd_horse_idle_0012
    { 4, 1590, 999, 421, 473, -306, -182 }, // kd_horse_idle_0013
    { 3, 481, 1125, 382, 550, -288, -198 }, // kd_horse_idle_0014
    { 4, 444, 495, 445, 496, -287, -269 }, // kd_horse_death_0001
    { 4, 1033, 470, 423, 499, -276, -269 }, // kd_horse_death_0002
    { 4, 2, 488, 440, 503, -274, -271 }, // kd_horse_death_0003
    { 4, 1537, 2, 468, 499, -285, -269 }, // kd_horse_death_0004
    { 4, 524, 2, 507, 491, -313, -258 }, // kd_horse_death_0005
    { 3, 865, 1076, 528, 518, -334, -284 }, // kd_horse_death_0006
    { 3, 573, 569, 547, 495, -361, -263 }, // kd_horse_death_0007
    { 0, 313, 1558, 561, 483, -372, -253 }, // kd_horse_death_0008
    { 4, 2, 2, 520, 484, -373, -254 }, // kd_horse_death_0009
    { 4, 720, 1467, 428, 489, -269, -259 }, // kd_horse_death_0010
    { 4, 1150, 1467, 438, 485, -276, -257 }, // kd_horse_death_0011
    { 3, 1888, 1105, 154, 176, -82, -111 }, // kd_horse_gift_0001
    { 0, 876, 1490, 141, 181, -70, -106 }, // kd_horse_gift_0002
    { 5, 1843, 903, 165, 184, -81, -101 }, // kd_horse_gift_0003
    { 3, 1888, 722, 158, 198, -81, -91 }, // kd_horse_gift_0004
    { 0, 876, 1673, 133, 181, -64, -77 }, // kd_horse_gift_0005
    { 6, 2, 948, 165, 177, -80, -72 }, // kd_horse_gift_0006
    { 3, 1888, 922, 158, 181, -75, -86 }, // kd_horse_gift_0007
    { 6, 237, 699, 166, 164, -76, -84 }, // kd_horse_gift_0008
    { 2, 1120, 586, 225, 269, -129, -166 }, // kd_horse_gift_explode_0001
    { 5, 433, 796, 351, 373, -193, -195 }, // kd_horse_gift_explode_0002
    { 3, 1395, 1076, 491, 520, -266, -280 }, // kd_horse_gift_explode_0003
    { 2, 2, 597, 569, 586, -307, -295 }, // kd_horse_gift_explode_0004
    { 2, 1368, 2, 561, 581, -282, -291 }, // kd_horse_gift_explode_0005
    { 3, 2, 577, 569, 546, -280, -288 }, // kd_horse_gift_explode_0006
    { 2, 2, 1185, 586, 489, -282, -238 }, // kd_horse_gift_explode_0007
    { 1, 1237, 608, 594, 544, -287, -247 }, // kd_horse_gift_explode_0008
    { 5, 2, 1454, 368, 323, -213, -156 }, // kd_horse_gift_explode_0009
    { 5, 2, 1120, 373, 332, -214, -154 }, // kd_horse_gift_explode_0010
    { 2, 885, 1757, 343, 264, -179, -89 }, // kd_horse_gift_explode_0011
    { 3, 1733, 2, 310, 276, -163, -93 }, // kd_horse_gift_explode_0012
    { 5, 786, 1128, 270, 281, -118, -90 }, // kd_horse_gift_explode_0013
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 5, 786, 868, 89, 93, -46, -46 }, // kd_horse_horseshoe_gold_a_0001
    { 6, 466, 230, 68, 88, -36, -41 }, // kd_horse_horseshoe_gold_a_0002
    { 0, 1614, 1673, 58, 90, -30, -44 }, // kd_horse_horseshoe_gold_a_0003
    { 5, 760, 1952, 78, 92, -35, -46 }, // kd_horse_horseshoe_gold_a_0004
    { 4, 794, 993, 88, 106, -40, -47 }, // kd_horse_horseshoe_gold_a_0005
    { 4, 1971, 1857, 75, 95, -41, -44 }, // kd_horse_horseshoe_gold_a_0006
    { 3, 1831, 722, 55, 87, -24, -42 }, // kd_horse_horseshoe_gold_a_0007
    { 6, 304, 1096, 71, 92, -36, -45 }, // kd_horse_horseshoe_gold_a_0008
    { 5, 567, 1952, 97, 94, -50, -45 }, // kd_horse_horseshoe_gold_b_0001
    { 5, 1007, 1943, 93, 91, -45, -46 }, // kd_horse_horseshoe_gold_b_0002
    { 5, 666, 1952, 92, 94, -51, -49 }, // kd_horse_horseshoe_gold_b_0003
    { 6, 340, 958, 90, 89, -36, -43 }, // kd_horse_horseshoe_gold_b_0004
    { 4, 794, 1301, 95, 93, -45, -51 }, // kd_horse_horseshoe_gold_b_0005
    { 4, 1386, 1954, 96, 90, -52, -42 }, // kd_horse_horseshoe_gold_b_0006
    { 4, 794, 1203, 92, 96, -41, -46 }, // kd_horse_horseshoe_gold_b_0007
    { 6, 460, 548, 85, 88, -36, -47 }, // kd_horse_horseshoe_gold_b_0008
    { 6, 340, 865, 86, 91, -45, -44 }, // kd_horse_horseshoe_pink_a_0001
    { 6, 536, 230, 66, 86, -36, -41 }, // kd_horse_horseshoe_pink_a_0002
    { 0, 1103, 1061, 54, 88, -28, -42 }, // kd_horse_horseshoe_pink_a_0003
    { 6, 547, 548, 75, 88, -33, -44 }, // kd_horse_horseshoe_pink_a_0004
    { 5, 786, 963, 89, 93, -41, -46 }, // kd_horse_horseshoe_pink_a_0005
    { 4, 1971, 1954, 73, 92, -40, -42 }, // kd_horse_horseshoe_pink_a_0006
    { 2, 1992, 1474, 54, 85, -24, -42 }, // kd_horse_horseshoe_pink_a_0007
    { 6, 466, 320, 68, 88, -34, -43 }, // kd_horse_horseshoe_pink_a_0008
    { 5, 1287, 1916, 94, 93, -48, -44 }, // kd_horse_horseshoe_pink_b_0001
    { 6, 267, 1200, 92, 87, -44, -44 }, // kd_horse_horseshoe_pink_b_0002
    { 5, 1934, 1329, 89, 92, -50, -49 }, // kd_horse_horseshoe_pink_b_0003
    { 6, 497, 638, 88, 85, -35, -41 }, // kd_horse_horseshoe_pink_b_0004
    { 5, 1948, 1089, 94, 92, -45, -50 }, // kd_horse_horseshoe_pink_b_0005
    { 6, 173, 1200, 92, 88, -50, -41 }, // kd_horse_horseshoe_pink_b_0006
    { 5, 1553, 1192, 89, 93, -40, -44 }, // kd_horse_horseshoe_pink_b_0007
    { 6, 536, 318, 82, 85, -34, -46 }, // kd_horse_pinks_horseshoes_0008
    { 0, 2, 1903, 196, 124, -102, -54 }, // kd_horse_minihorse_one_run_0001
    { 5, 1682, 1438, 175, 116, -97, -49 }, // kd_horse_minihorse_one_run_0002
    { 5, 843, 1943, 162, 103, -92, -43 }, // kd_horse_minihorse_one_run_0003
    { 3, 1888, 1283, 154, 106, -96, -38 }, // kd_horse_minihorse_one_run_0004
    { 0, 1020, 1222, 146, 110, -95, -33 }, // kd_horse_minihorse_one_run_0005
    { 4, 891, 837, 136, 109, -94, -31 }, // kd_horse_minihorse_one_run_0006
    { 5, 1058, 1299, 132, 108, -95, -31 }, // kd_horse_minihorse_one_run_0007
    { 6, 166, 1420, 129, 102, -94, -29 }, // kd_horse_minihorse_one_run_0008
    { 0, 876, 1856, 142, 101, -95, -31 }, // kd_horse_minihorse_one_run_0009
    { 6, 150, 1905, 136, 102, -97, -33 }, // kd_horse_minihorse_one_run_0010
    { 5, 653, 1275, 131, 101, -95, -33 }, // kd_horse_minihorse_one_run_0011
    { 6, 288, 1885, 129, 105, -94, -35 }, // kd_horse_minihorse_one_run_0012
    { 6, 155, 1663, 135, 109, -95, -37 }, // kd_horse_minihorse_one_run_0013
    { 4, 891, 611, 139, 113, -93, -42 }, // kd_horse_minihorse_one_run_0014
    { 6, 2, 1663, 151, 119, -93, -47 }, // kd_horse_minihorse_one_run_0015
    { 5, 1117, 1916, 168, 122, -92, -52 }, // kd_horse_minihorse_one_run_0016
    { 2, 1833, 1040, 196, 122, -102, -53 }, // kd_horse_minihorse_two_run_0001
    { 5, 1556, 734, 175, 116, -97, -49 }, // kd_horse_minihorse_two_run_0002
    { 6, 2, 1420, 162, 103, -92, -43 }, // kd_horse_minihorse_two_run_0003
    { 3, 1888, 1391, 154, 106, -96, -38 }, // kd_horse_minihorse_two_run_0004
    { 6, 2, 1905, 146, 110, -95, -33 }, // kd_horse_minihorse_two_run_0005
    { 4, 891, 726, 137, 109, -95, -31 }, // kd_horse_minihorse_two_run_0006
    { 4, 1912, 503, 133, 108, -96, -31 }, // kd_horse_minihorse_two_run_0007
    { 6, 173, 1096, 129, 102, -94, -29 }, // kd_horse_minihorse_two_run_0008
    { 2, 1905, 1629, 141, 101, -94, -31 }, // kd_horse_minihorse_two_run_0009
    { 6, 156, 1525, 135, 102, -96, -33 }, // kd_horse_minihorse_two_run_0010
    { 5, 653, 1171, 131, 102, -95, -34 }, // kd_horse_minihorse_two_run_0011
    { 6, 170, 1297, 129, 105, -94, -35 }, // kd_horse_minihorse_two_run_0012
    { 6, 155, 1774, 135, 109, -95, -37 }, // kd_horse_minihorse_two_run_0013
    { 4, 891, 495, 139, 114, -93, -43 }, // kd_horse_minihorse_two_run_0014
    { 6, 2, 1784, 151, 119, -93, -47 }, // kd_horse_minihorse_two_run_0015
    { 6, 2, 1297, 166, 121, -91, -51 }, // kd_horse_minihorse_two_run_0016
    { 6, 428, 783, 90, 81, -52, -54 }, // kd_horse_caddy_one_0001
    { 6, 405, 699, 90, 82, -51, -56 }, // kd_horse_caddy_one_0002
    { 6, 428, 866, 90, 77, -53, -53 }, // kd_horse_caddy_one_0003
    { 6, 460, 471, 89, 75, -56, -52 }, // kd_horse_caddy_one_0004
    { 5, 1934, 1255, 93, 72, -58, -49 }, // kd_horse_caddy_one_0005
    { 6, 237, 865, 92, 72, -57, -51 }, // kd_horse_caddy_one_0006
    { 5, 1948, 1183, 94, 70, -58, -51 }, // kd_horse_caddy_one_0007
    { 5, 653, 1378, 94, 64, -59, -46 }, // kd_horse_caddy_one_0008
    { 2, 1920, 1984, 93, 60, -58, -45 }, // kd_horse_caddy_one_0009
    { 5, 653, 1378, 94, 64, -59, -46 }, // kd_horse_caddy_one_0008
    { 5, 1948, 1183, 94, 70, -58, -51 }, // kd_horse_caddy_one_0007
    { 6, 237, 865, 92, 72, -57, -51 }, // kd_horse_caddy_one_0006
    { 5, 1934, 1255, 93, 72, -58, -49 }, // kd_horse_caddy_one_0005
    { 6, 460, 471, 89, 75, -56, -52 }, // kd_horse_caddy_one_0004
    { 6, 428, 866, 90, 77, -53, -53 }, // kd_horse_caddy_one_0003
    { 6, 405, 699, 90, 82, -51, -56 }, // kd_horse_caddy_one_0002
    { 5, 786, 796, 94, 70, -52, -47 }, // kd_horse_caddy_two_0001
    { 2, 483, 1676, 98, 70, -55, -45 }, // kd_horse_caddy_two_0002
    { 3, 1358, 1974, 97, 68, -56, -43 }, // kd_horse_caddy_two_0003
    { 0, 697, 1490, 97, 66, -57, -42 }, // kd_horse_caddy_two_0004
    { 3, 1457, 1974, 97, 66, -57, -40 }, // kd_horse_caddy_two_0005
    { 4, 794, 1396, 95, 65, -57, -39 }, // kd_horse_caddy_two_0006
    { 3, 1654, 1974, 96, 64, -59, -38 }, // kd_horse_caddy_two_0007
    { 4, 1484, 1954, 95, 65, -59, -37 }, // kd_horse_caddy_two_0008
    { 3, 1556, 1974, 96, 68, -59, -37 }, // kd_horse_caddy_two_0009
    { 4, 1484, 1954, 95, 65, -59, -37 }, // kd_horse_caddy_two_0008
    { 3, 1654, 1974, 96, 64, -59, -38 }, // kd_horse_caddy_two_0007
    { 4, 794, 1396, 95, 65, -57, -39 }, // kd_horse_caddy_two_0006
    { 3, 1457, 1974, 97, 66, -57, -40 }, // kd_horse_caddy_two_0005
    { 0, 697, 1490, 97, 66, -57, -42 }, // kd_horse_caddy_two_0004
    { 3, 1358, 1974, 97, 68, -56, -43 }, // kd_horse_caddy_two_0003
    { 2, 483, 1676, 98, 70, -55, -45 }, // kd_horse_caddy_two_0002
    { 6, 604, 230, 76, 85, -53, -59 }, // kd_horse_caddy_three_0001
    { 6, 620, 317, 80, 84, -58, -58 }, // kd_horse_caddy_three_0002
    { 6, 551, 405, 81, 84, -57, -56 }, // kd_horse_caddy_three_0003
    { 6, 682, 230, 83, 83, -60, -56 }, // kd_horse_caddy_three_0004
    { 6, 694, 2, 82, 81, -59, -55 }, // kd_horse_caddy_three_0005
    { 6, 694, 85, 81, 80, -59, -53 }, // kd_horse_caddy_three_0006
    { 6, 297, 1404, 80, 79, -59, -52 }, // kd_horse_caddy_three_0007
    { 6, 292, 1629, 81, 77, -59, -51 }, // kd_horse_caddy_three_0008
    { 6, 293, 1524, 81, 76, -58, -50 }, // kd_horse_caddy_three_0009
    { 6, 292, 1629, 81, 77, -59, -51 }, // kd_horse_caddy_three_0008
    { 6, 297, 1404, 80, 79, -59, -52 }, // kd_horse_caddy_three_0007
    { 6, 694, 85, 81, 80, -59, -53 }, // kd_horse_caddy_three_0006
    { 6, 694, 2, 82, 81, -59, -55 }, // kd_horse_caddy_three_0005
    { 6, 682, 230, 83, 83, -60, -56 }, // kd_horse_caddy_three_0004
    { 6, 551, 405, 81, 84, -57, -56 }, // kd_horse_caddy_three_0003
    { 6, 620, 317, 80, 84, -58, -58 }, // kd_horse_caddy_three_0002
    { 4, 1912, 717, 133, 93, -59, -68 }, // kd_horse_cloaked_rider_0001
    { 4, 1151, 1954, 130, 92, -55, -67 }, // kd_horse_cloaked_rider_0002
    { 4, 1912, 905, 132, 91, -57, -68 }, // kd_horse_cloaked_rider_0003
    { 4, 346, 1960, 135, 86, -59, -63 }, // kd_horse_cloaked_rider_0004
    { 1, 1237, 1154, 136, 84, -58, -66 }, // kd_horse_cloaked_rider_0005
    { 4, 2, 1961, 136, 81, -60, -66 }, // kd_horse_cloaked_rider_0006
    { 0, 1523, 1832, 137, 80, -61, -64 }, // kd_horse_cloaked_rider_0007
    { 4, 140, 1961, 135, 79, -62, -61 }, // kd_horse_cloaked_rider_0008
    { 4, 751, 1958, 132, 81, -58, -65 }, // kd_horse_cloaked_rider_0009
    { 4, 1018, 1958, 131, 80, -58, -64 }, // kd_horse_cloaked_rider_0010
    { 3, 1888, 1499, 136, 82, -60, -66 }, // kd_horse_cloaked_rider_0011
    { 4, 483, 1960, 132, 84, -56, -65 }, // kd_horse_cloaked_rider_0012
    { 4, 617, 1960, 132, 84, -55, -66 }, // kd_horse_cloaked_rider_0013
    { 4, 885, 1958, 131, 86, -54, -67 }, // kd_horse_cloaked_rider_0014
    { 1, 1706, 505, 134, 87, -56, -66 }, // kd_horse_cloaked_rider_0015
    { 4, 1912, 812, 133, 91, -57, -67 }, // kd_horse_cloaked_rider_0016
    { 0, 1923, 1925, 118, 88, -39, -80 }, // kd_horse_cloaked_rider_attack_0001
    { 2, 1931, 472, 111, 85, -36, -76 }, // kd_horse_cloaked_rider_attack_0002
    { 4, 1283, 1954, 101, 85, -33, -77 }, // kd_horse_cloaked_rider_attack_0003
    { 0, 1523, 1339, 53, 245, -19, -247 }, // kd_horse_cloaked_rider_attack_0004
    { 2, 1931, 2, 100, 156, -41, -254 }, // kd_horse_cloaked_rider_attack_0005
    { 2, 1931, 160, 80, 154, -32, -254 }, // kd_horse_cloaked_rider_attack_0006
    { 2, 1920, 1474, 70, 153, -27, -256 }, // kd_horse_cloaked_rider_attack_0007
    { 0, 1578, 1508, 67, 163, -29, -256 }, // kd_horse_cloaked_rider_attack_0008
    { 0, 1578, 1339, 81, 167, -39, -256 }, // kd_horse_cloaked_rider_attack_0009
    { 0, 1020, 1061, 81, 159, -34, -256 }, // kd_horse_cloaked_rider_attack_0010
    { 2, 1920, 1164, 100, 153, -40, -254 }, // kd_horse_cloaked_rider_attack_0011
    { 2, 1931, 316, 76, 154, -28, -251 }, // kd_horse_cloaked_rider_attack_0012
    { 2, 1920, 1319, 78, 153, -24, -252 }, // kd_horse_cloaked_rider_attack_0013
    { 0, 1523, 1673, 89, 157, -28, -254 }, // kd_horse_cloaked_rider_attack_0014
    { 2, 1931, 2, 100, 156, -41, -254 }, // kd_horse_cloaked_rider_attack_0005
    { 2, 1931, 160, 80, 154, -32, -254 }, // kd_horse_cloaked_rider_attack_0006
    { 2, 1920, 1474, 70, 153, -27, -256 }, // kd_horse_cloaked_rider_attack_0007
    { 0, 1578, 1508, 67, 163, -29, -256 }, // kd_horse_cloaked_rider_attack_0008
    { 0, 1578, 1339, 81, 167, -39, -256 }, // kd_horse_cloaked_rider_attack_0009
    { 0, 1020, 1061, 81, 159, -34, -256 }, // kd_horse_cloaked_rider_attack_0010
    { 2, 1920, 1164, 100, 153, -40, -254 }, // kd_horse_cloaked_rider_attack_0011
    { 2, 1931, 316, 76, 154, -28, -251 }, // kd_horse_cloaked_rider_attack_0012
    { 2, 2000, 1319, 42, 87, -14, -91 }, // kd_horse_cloaked_rider_spring_0001
    { 0, 1103, 1151, 41, 67, -13, -72 }, // kd_horse_cloaked_rider_spring_0002
    { 2, 180, 2000, 40, 42, -15, -47 }, // kd_horse_cloaked_rider_spring_0003
    { 2, 2000, 1408, 44, 36, -16, -38 }, // kd_horse_cloaked_rider_spring_0004
    { 1, 490, 1993, 40, 52, -13, -55 }, // kd_horse_cloaked_rider_spring_0005
    { 2, 2, 2000, 40, 45, -12, -49 }, // kd_horse_cloaked_rider_spring_0006
    { 2, 390, 2000, 39, 38, -11, -41 }, // kd_horse_cloaked_rider_spring_0007
    { 2, 306, 2000, 40, 40, -13, -42 }, // kd_horse_cloaked_rider_spring_0008
    { 0, 1523, 1642, 39, 28, -17, -12 }, // schmup_puff_C_0001
    { 1, 2014, 180, 31, 27, -15, -11 }, // schmup_puff_C_0002
    { 1, 2014, 209, 31, 26, -14, -11 }, // schmup_puff_C_0003
    { 0, 999, 716, 19, 23, -10, -9 }, // schmup_puff_C_0004
    { 1, 1396, 1836, 18, 19, -12, -7 }, // schmup_puff_C_0005
    { 0, 301, 1921, 10, 10, -9, -1 }, // schmup_puff_C_0006
    { 0, 1780, 2034, 11, 12, -11, -2 }, // schmup_puff_C_0007
    { 0, 802, 716, 45, 30, -20, -15 }, // schmup_puff_B_0001
    { 0, 802, 716, 45, 30, -20, -15 }, // schmup_puff_B_0001
    { 1, 2017, 1821, 28, 27, -15, -12 }, // schmup_puff_B_0002
    { 0, 1647, 1595, 27, 26, -15, -10 }, // schmup_puff_B_0003
    { 0, 1657, 2, 17, 23, -12, -8 }, // schmup_puff_B_0004
    { 0, 301, 1903, 10, 16, -11, -4 }, // schmup_puff_B_0005
    { 0, 1588, 1914, 8, 9, -9, 1 }, // schmup_puff_B_0006
    { 1, 2019, 1337, 27, 24, -15, -12 }, // schmup_puff_A_0001
    { 1, 965, 1836, 22, 22, -14, -11 }, // schmup_puff_A_0002
    { 0, 1238, 2028, 18, 18, -14, -10 }, // schmup_puff_A_0003
    { 0, 297, 1884, 14, 17, -13, -8 }, // schmup_puff_A_0004
    { 0, 1657, 27, 17, 22, -16, -10 }, // schmup_puff_A_0005
    { 0, 1661, 1339, 13, 15, -15, -6 }, // schmup_puff_A_0006
    { 0, 1159, 893, 9, 10, -15, -3 }, // schmup_puff_A_0007
    { 0, 1589, 1925, 332, 66, -175, -38 }, // player_schmup_morph_fx_shrink_0001
    { 0, 1238, 1974, 349, 52, -183, -33 }, // player_schmup_morph_fx_shrink_0002
    { 0, 876, 1974, 360, 58, -189, -51 }, // player_schmup_morph_fx_shrink_0003
    { 0, 327, 748, 365, 25, -190, -18 }, // player_schmup_morph_fx_shrink_0004
    { 0, 796, 1490, 61, 57, -28, -30 }, // ch_shmup_ex_magnet_0001
    { 0, 1614, 1765, 60, 56, -29, -29 }, // ch_shmup_ex_magnet_0002
    { 0, 1717, 1993, 61, 53, -29, -28 }, // ch_shmup_ex_magnet_0003
    { 0, 1523, 1914, 63, 50, -28, -28 }, // ch_shmup_ex_magnet_0004
    { 0, 1780, 1993, 61, 39, -29, -22 }, // ch_shmup_ex_magnet_0005
    { 0, 738, 716, 62, 26, -28, -15 }, // ch_shmup_ex_magnet_0006
    { 0, 1843, 1993, 61, 37, -28, -19 }, // ch_shmup_ex_magnet_0007
    { 0, 1589, 1993, 62, 53, -27, -26 }, // ch_shmup_ex_magnet_0008
    { 0, 1653, 1993, 62, 53, -30, -27 }, // ch_shmup_ex_magnet_0009
    { 1, 755, 1990, 61, 56, -28, -29 }, // ch_shmup_ex_magnet_0010
    { 0, 796, 1490, 61, 57, -28, -30 }, // ch_shmup_ex_magnet_0001
    { 0, 1614, 1765, 60, 56, -29, -29 }, // ch_shmup_ex_magnet_0002
    { 0, 1717, 1993, 61, 53, -29, -28 }, // ch_shmup_ex_magnet_0003
    { 0, 1523, 1914, 63, 50, -28, -28 }, // ch_shmup_ex_magnet_0004
    { 0, 1780, 1993, 61, 39, -29, -22 }, // ch_shmup_ex_magnet_0005
    { 0, 738, 716, 62, 26, -28, -15 }, // ch_shmup_ex_magnet_0006
    { 0, 1843, 1993, 61, 37, -28, -19 }, // ch_shmup_ex_magnet_0007
    { 0, 1589, 1993, 62, 53, -27, -26 }, // ch_shmup_ex_magnet_0008
    { 0, 1653, 1993, 62, 53, -30, -27 }, // ch_shmup_ex_magnet_0009
    { 1, 755, 1990, 61, 56, -28, -29 }, // ch_shmup_ex_magnet_0010
    { 2, 431, 2000, 39, 32, -44, -19 }, // shmup_ex_magnet_down_zaps_0001
    { 0, 1906, 2015, 40, 31, -39, -16 }, // shmup_ex_magnet_down_zaps_0002
    { 0, 275, 1628, 36, 38, -32, -22 }, // shmup_ex_magnet_down_zaps_0003
    { 2, 1160, 1115, 38, 36, -27, -23 }, // shmup_ex_magnet_down_zaps_0004
    { 2, 2009, 403, 37, 36, -23, -23 }, // shmup_ex_magnet_down_zaps_0005
    { 1, 1375, 1154, 37, 45, -17, -26 }, // shmup_ex_magnet_down_zaps_0006
    { 2, 2009, 316, 37, 45, -13, -24 }, // shmup_ex_magnet_down_zaps_0007
    { 0, 927, 716, 34, 30, -6, -14 }, // shmup_ex_magnet_down_zaps_0008
    { 1, 2010, 1728, 34, 32, -2, -13 }, // shmup_ex_magnet_down_zaps_0009
    { 1, 2010, 1789, 33, 30, 5, -16 }, // shmup_ex_magnet_down_zaps_0010
    { 1, 2010, 1246, 33, 30, 8, -14 }, // shmup_ex_magnet_down_zaps_0011
    { 2, 1992, 1561, 44, 34, -50, -19 }, // shmup_ex_magnet_down_zaps_0012
    { 2, 264, 2000, 40, 41, -40, -24 }, // shmup_ex_magnet_down_zaps_0013
    { 1, 919, 1990, 48, 45, -44, -26 }, // shmup_ex_magnet_down_zaps_0014
    { 1, 969, 1990, 41, 48, -28, -26 }, // shmup_ex_magnet_down_zaps_0015
    { 1, 1056, 1990, 40, 46, -23, -27 }, // shmup_ex_magnet_down_zaps_0016
    { 2, 348, 2000, 40, 37, -16, -21 }, // shmup_ex_magnet_down_zaps_0017
    { 2, 44, 2000, 44, 33, -10, -23 }, // shmup_ex_magnet_down_zaps_0018
    { 2, 90, 2000, 43, 32, -3, -23 }, // shmup_ex_magnet_down_zaps_0019
    { 0, 1948, 2015, 34, 31, 8, -20 }, // shmup_ex_magnet_down_zaps_0020
    { 4, 794, 1101, 92, 100, -41, -57 }, // shmup_ex_magnet_explosion_0001
    { 2, 1920, 1866, 108, 116, -48, -66 }, // shmup_ex_magnet_explosion_0002
    { 2, 1920, 1732, 124, 132, -56, -74 }, // shmup_ex_magnet_explosion_0003
    { 4, 1912, 613, 133, 102, -58, -38 }, // shmup_ex_magnet_explosion_0004
    { 5, 1192, 1569, 129, 100, -58, -37 }, // shmup_ex_magnet_explosion_0005
    { 1, 1936, 2025, 21, 20, -57, -33 }, // shmup_ex_magnet_explosion_0006
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 1, 2010, 1762, 34, 25, -60, -44 }, // shmup_ex_magnet_explosion_0007
    { 0, 1647, 1508, 27, 27, -13, -12 }, // shmup_ex_magnet_puff_a_0001
    { 1, 2019, 1363, 25, 26, -12, -11 }, // shmup_ex_magnet_puff_a_0002
    { 1, 2, 2022, 25, 24, -13, -11 }, // shmup_ex_magnet_puff_a_0003
    { 1, 29, 2022, 25, 24, -12, -11 }, // shmup_ex_magnet_puff_a_0004
    { 1, 2010, 1391, 24, 23, -13, -11 }, // shmup_ex_magnet_puff_a_0005
    { 1, 939, 1836, 24, 22, -11, -10 }, // shmup_ex_magnet_puff_a_0006
    { 1, 1839, 2025, 23, 21, -12, -9 }, // shmup_ex_magnet_puff_a_0007
    { 0, 1146, 1179, 22, 23, -11, -10 }, // shmup_ex_magnet_puff_a_0008
    { 1, 1864, 2025, 22, 21, -12, -9 }, // shmup_ex_magnet_puff_a_0009
    { 1, 2002, 2025, 20, 20, -10, -8 }, // shmup_ex_magnet_puff_a_0010
    { 1, 1077, 1836, 19, 19, -11, -7 }, // shmup_ex_magnet_puff_a_0011
    { 0, 1146, 1204, 16, 16, -8, -6 }, // shmup_ex_magnet_puff_a_0012
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 892, 1959, 13, 13, -8, -6 }, // shmup_ex_magnet_puff_a_0013
    { 0, 1146, 1151, 21, 26, -11, -12 }, // shmup_ex_magnet_puff_b_0001
    { 1, 989, 1836, 22, 22, -11, -9 }, // shmup_ex_magnet_puff_b_0002
    { 1, 1034, 1836, 20, 20, -11, -9 }, // shmup_ex_magnet_puff_b_0003
    { 0, 1647, 1651, 22, 19, -11, -8 }, // shmup_ex_magnet_puff_b_0004
    { 1, 1013, 1836, 19, 22, -11, -10 }, // shmup_ex_magnet_puff_b_0005
    { 1, 1959, 2025, 21, 19, -10, -9 }, // shmup_ex_magnet_puff_b_0006
    { 1, 2024, 1850, 20, 19, -10, -9 }, // shmup_ex_magnet_puff_b_0007
    { 0, 1258, 2028, 18, 18, -9, -9 }, // shmup_ex_magnet_puff_b_0008
    { 1, 1056, 1836, 19, 20, -10, -9 }, // shmup_ex_magnet_puff_b_0009
    { 0, 1906, 1993, 15, 14, -8, -7 }, // shmup_ex_magnet_puff_b_0010
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 907, 1959, 13, 13, -8, -7 }, // shmup_ex_magnet_puff_b_0011
    { 0, 1647, 1537, 27, 27, -13, -13 }, // shmup_ex_magnet_puff_c_0001
    { 0, 1647, 1566, 27, 27, -13, -13 }, // shmup_ex_magnet_puff_c_0002
    { 0, 1647, 1623, 27, 26, -14, -13 }, // shmup_ex_magnet_puff_c_0003
    { 0, 2020, 2015, 26, 28, -12, -13 }, // shmup_ex_magnet_puff_c_0004
    { 1, 2019, 1310, 27, 25, -14, -13 }, // shmup_ex_magnet_puff_c_0005
    { 1, 56, 2022, 25, 24, -11, -11 }, // shmup_ex_magnet_puff_c_0006
    { 1, 83, 2022, 24, 24, -11, -12 }, // shmup_ex_magnet_puff_c_0007
    { 1, 109, 2022, 24, 23, -11, -12 }, // shmup_ex_magnet_puff_c_0008
    { 1, 1888, 2025, 22, 21, -11, -10 }, // shmup_ex_magnet_puff_c_0009
    { 1, 1982, 2025, 18, 21, -9, -11 }, // shmup_ex_magnet_puff_c_0010
    { 0, 2, 2029, 17, 17, -10, -8 }, // shmup_ex_magnet_puff_c_0011
    { 0, 1657, 51, 17, 19, -9, -9 }, // shmup_ex_magnet_puff_c_0012
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 876, 1959, 14, 13, -7, -8 }, // shmup_ex_magnet_puff_c_0013
    { 0, 275, 1747, 36, 33, -21, -21 }, // shmup_ex_magnet_spiral_zap_a_0001
    { 0, 275, 1817, 36, 32, -14, -20 }, // shmup_ex_magnet_spiral_zap_a_0002
    { 0, 963, 716, 34, 26, -12, -12 }, // shmup_ex_magnet_spiral_zap_a_0003
    { 0, 889, 716, 36, 28, -16, -8 }, // shmup_ex_magnet_spiral_zap_a_0004
    { 1, 2014, 76, 32, 33, -17, -14 }, // shmup_ex_magnet_spiral_zap_a_0005
    { 1, 2014, 111, 32, 33, -17, -19 }, // shmup_ex_magnet_spiral_zap_a_0006
    { 1, 2014, 237, 30, 28, -14, -15 }, // shmup_ex_magnet_spiral_zap_a_0007
    { 1, 2010, 1278, 33, 30, -16, -13 }, // shmup_ex_magnet_spiral_zap_a_0008
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 0, 275, 1708, 34, 37, -18, -20 }, // shmup_ex_magnet_spiral_zap_a_0009
    { 1, 2014, 40, 32, 34, -21, -12 }, // shmup_ex_magnet_spiral_zap_b_0001
    { 2, 135, 2000, 43, 32, -24, -10 }, // shmup_ex_magnet_spiral_zap_b_0002
    { 1, 2010, 1211, 33, 33, -12, -11 }, // shmup_ex_magnet_spiral_zap_b_0003
    { 1, 2017, 1620, 28, 36, -8, -18 }, // shmup_ex_magnet_spiral_zap_b_0004
    { 1, 2010, 1658, 35, 33, -13, -21 }, // shmup_ex_magnet_spiral_zap_b_0005
    { 0, 275, 1782, 36, 33, -17, -23 }, // shmup_ex_magnet_spiral_zap_b_0006
    { 1, 2010, 1693, 35, 33, -19, -20 }, // shmup_ex_magnet_spiral_zap_b_0007
    { 1, 2014, 146, 31, 32, -16, -16 }, // shmup_ex_magnet_spiral_zap_b_0008
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 1984, 2015, 34, 31, -18, -14 }, // shmup_ex_magnet_spiral_zap_b_0009
    { 0, 849, 716, 38, 30, -20, -23 }, // shmup_ex_magnet_spiral_zap_c_0001
    { 2, 2009, 363, 37, 38, -23, -22 }, // shmup_ex_magnet_spiral_zap_c_0002
    { 0, 275, 1583, 34, 43, -24, -20 }, // shmup_ex_magnet_spiral_zap_c_0003
    { 2, 1200, 1115, 38, 34, -20, -11 }, // shmup_ex_magnet_spiral_zap_c_0004
    { 1, 1375, 1201, 39, 34, -18, -11 }, // shmup_ex_magnet_spiral_zap_c_0005
    { 0, 275, 1668, 34, 38, -10, -19 }, // shmup_ex_magnet_spiral_zap_c_0006
    { 2, 1120, 1115, 38, 38, -14, -22 }, // shmup_ex_magnet_spiral_zap_c_0007
    { 0, 275, 1851, 36, 31, -15, -19 }, // shmup_ex_magnet_spiral_zap_c_0008
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 1, 2014, 2, 31, 36, -17, -19 }, // shmup_ex_magnet_spiral_zap_c_0009
    { 6, 169, 948, 169, 146, -85, -82 }, // shmup_ex_bullet_spark_0001
    { 4, 1783, 1857, 186, 171, -96, -96 }, // shmup_ex_bullet_spark_0002
    { 3, 1826, 1833, 216, 196, -111, -101 }, // shmup_ex_bullet_spark_0003
    { 5, 1384, 1825, 248, 205, -120, -86 }, // shmup_ex_bullet_spark_0004
    { 5, 843, 1713, 272, 228, -126, -104 }, // shmup_ex_bullet_spark_0005
    { 5, 567, 1717, 274, 233, -134, -108 }, // shmup_ex_bullet_spark_0006
    { 5, 287, 1779, 278, 249, -135, -115 }, // shmup_ex_bullet_spark_0007
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 1, 1842, 505, 194, 257, -135, -116 }, // shmup_ex_bullet_spark_0008
    { 0, 275, 1884, 20, 17, -10, -8 }, // weaponPshotADeath_0001
    { 1, 1098, 1990, 30, 32, -14, -14 }, // weaponPshotADeath_0002
    { 2, 222, 2000, 40, 42, -21, -19 }, // weaponPshotADeath_0003
    { 1, 818, 1990, 47, 50, -25, -24 }, // weaponPshotADeath_0004
    { 1, 1912, 2025, 22, 21, -13, -9 }, // weaponPshotBDeath_0001
    { 2, 1240, 1115, 37, 35, -20, -18 }, // weaponPshotBDeath_0002
    { 1, 1012, 1990, 42, 47, -22, -23 }, // weaponPshotBDeath_0003
    { 0, 1523, 1586, 49, 54, -25, -27 }, // weaponPshotBDeath_0004
    { 5, 1058, 1128, 173, 169, -94, -107 }, // player_schmup_morph_fx_grow_0001
    { 1, 1842, 1005, 201, 204, -112, -123 }, // player_schmup_morph_fx_grow_0002
    { 6, 234, 471, 224, 226, -122, -130 }, // player_schmup_morph_fx_grow_0003
    { 6, 2, 493, 230, 235, -127, -133 }, // player_schmup_morph_fx_grow_0004
    { 1, 379, 1993, 54, 34, -27, -18 }, // ch_schmup_bomb_bullet_0001
    { 1, 435, 1993, 53, 36, -27, -18 }, // ch_schmup_bomb_bullet_0002
    { 1, 585, 1993, 51, 37, -26, -19 }, // ch_schmup_bomb_bullet_0003
    { 1, 638, 1993, 51, 36, -27, -18 }, // ch_schmup_bomb_bullet_0004
    { 1, 867, 1990, 50, 36, -27, -20 }, // ch_schmup_bomb_bullet_0005
    { 1, 532, 1993, 51, 38, -26, -20 }, // ch_schmup_bomb_bullet_0006
    { 1, 691, 1993, 51, 36, -26, -19 }, // ch_schmup_bomb_bullet_0007
    { 5, 1843, 1089, 103, 100, -54, -49 }, // shmup_bomb_bullet_explode_0001
    { 6, 2, 1525, 152, 136, -75, -62 }, // shmup_bomb_bullet_explode_0002
    { 4, 1590, 1857, 191, 182, -96, -85 }, // shmup_bomb_bullet_explode_0003
    { 5, 1631, 1557, 248, 194, -135, -90 }, // shmup_bomb_bullet_explode_0004
    { 6, 2, 730, 233, 216, -115, -100 }, // shmup_bomb_bullet_explode_0005
    { 5, 1634, 1753, 247, 230, -122, -109 }, // shmup_bomb_bullet_explode_0006
    { 5, 1117, 1671, 265, 243, -131, -112 }, // shmup_bomb_bullet_explode_0007
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 6, 2, 1127, 169, 168, -88, -87 }, // shmup_bomb_bullet_dust_0001
    { 6, 237, 2, 226, 227, -115, -117 }, // shmup_bomb_bullet_dust_0002
    { 5, 1682, 1192, 250, 244, -128, -128 }, // shmup_bomb_bullet_dust_0003
    { 5, 372, 1454, 275, 261, -138, -136 }, // shmup_bomb_bullet_dust_0004
    { 5, 1268, 1023, 283, 279, -141, -143 }, // shmup_bomb_bullet_dust_0005
    { 5, 1741, 311, 301, 294, -149, -151 }, // shmup_bomb_bullet_dust_0006
    { 5, 2, 1779, 283, 266, -157, -126 }, // shmup_bomb_bullet_dust_0007
    { 5, 377, 1171, 274, 274, -145, -129 }, // shmup_bomb_bullet_dust_0008
    { 5, 1556, 903, 285, 287, -148, -135 }, // shmup_bomb_bullet_dust_0009
    { 5, 1268, 734, 286, 287, -154, -136 }, // shmup_bomb_bullet_dust_0010
    { 5, 1741, 607, 289, 294, -155, -140 }, // shmup_bomb_bullet_dust_0011
    { 5, 649, 1447, 273, 264, -135, -131 }, // shmup_bomb_bullet_dust_0012
    { 3, 1733, 280, 281, 240, -136, -120 }, // shmup_bomb_bullet_dust_0013
    { 0, 2020, 2045, 1, 1, 0, 0 }, // (vacio)
    { 4, 277, 1961, 61, 73, -39, -34 }, // plane_hit_fx_0001
    { 0, 200, 1903, 99, 135, -51, -69 }, // plane_hit_fx_0002
    { 0, 1020, 893, 134, 166, -70, -85 }, // plane_hit_fx_0003
    { 0, 1020, 716, 142, 175, -73, -91 }, // plane_hit_fx_0004
    { 5, 1883, 1637, 160, 191, -86, -99 }, // plane_hit_fx_0005
    { 1, 1842, 1211, 166, 203, -90, -103 }, // plane_hit_fx_0006
    { 1, 1842, 1416, 175, 202, -94, -101 }, // plane_hit_fx_0007
    { 1, 1839, 1823, 176, 200, -93, -101 }, // plane_hit_fx_0008
    { 1, 1842, 1620, 166, 201, -85, -101 }, // plane_hit_fx_0009
    { 3, 1831, 522, 169, 198, -87, -99 }, // plane_hit_fx_0010
    { 5, 1883, 1438, 162, 197, -84, -100 }, // plane_hit_fx_0011
    { 3, 1752, 1974, 68, 72, -32, -34 }, // plane_hit_fx_b_0001
    { 5, 1883, 1830, 162, 157, -84, -73 }, // plane_hit_fx_b_0002
    { 2, 1833, 815, 211, 223, -104, -108 }, // plane_hit_fx_b_0003
    { 3, 1122, 799, 233, 248, -119, -124 }, // plane_hit_fx_b_0004
    { 5, 1384, 1569, 245, 254, -122, -124 }, // plane_hit_fx_b_0005
    { 5, 1192, 1304, 247, 263, -121, -125 }, // plane_hit_fx_b_0006
    { 2, 1120, 857, 242, 256, -119, -124 }, // plane_hit_fx_b_0007
    { 6, 2, 250, 230, 241, -115, -115 }, // plane_hit_fx_b_0008
    { 6, 465, 2, 227, 226, -111, -117 }, // plane_hit_fx_b_0009
    { 2, 1833, 585, 210, 228, -102, -120 }, // cuphead_slap_spark_0001
    { 1, 1833, 764, 210, 239, -106, -130 }, // cuphead_slap_spark_0002
    { 3, 1826, 1598, 220, 233, -110, -120 }, // cuphead_slap_spark_0003
    { 6, 2, 2, 233, 246, -117, -126 }, // cuphead_slap_spark_0004
    { 3, 1122, 548, 232, 249, -117, -129 }, // cuphead_slap_spark_0005
    { 5, 1441, 1304, 239, 251, -122, -134 }, // cuphead_slap_spark_0006
    { 5, 924, 1411, 266, 258, -146, -135 }, // cuphead_slap_spark_0007
    { 5, 1793, 2, 251, 266, -129, -139 }, // cuphead_slap_spark_0008
    { 2, 1230, 1756, 248, 280, -135, -148 }, // cuphead_slap_spark_0009
    { 6, 234, 250, 230, 219, -121, -111 }, // death_card_mugshot_skeletonhorse
};
}
namespace dice_horse_bg
{
constexpr int pages = 8;
enum Clip { FarSky, FarBushesLoop, FarTrees03Loop, FarTrees02Loop, FarTrees01Loop, FarSmallPorch01, FarSmallPorch02, FarSmallPorch03, FarBigPorch01, FarBigPorch02, FarBigPorch03, FarBleachers01, FarBleachers02, FarBleachers03, FarGhostLoop, FarGrassLoop, FarFenceFence, MidTrackBelowLoop, FarTrackLoop, NearTrackBelowLoop, NearTrackLoop, NearLampLight02, NearLampLight01, NearGhostLoop, NearVeryCloseTrees02, NearVeryCloseTrees01, NearBleacher, NearBigPorch, NearLamp02, NearTrees03Loop, NearTrees02Loop, NearLamp01, NearGrassLoop, NearBushesLoop, NearTrees01Loop, Vignette };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 1.00000f, false}, // FarSky
    {1, 1, 1.00000f, false}, // FarBushesLoop
    {2, 1, 1.00000f, false}, // FarTrees03Loop
    {3, 2, 1.00000f, false}, // FarTrees02Loop
    {5, 1, 1.00000f, false}, // FarTrees01Loop
    {6, 1, 1.00000f, false}, // FarSmallPorch01
    {7, 1, 1.00000f, false}, // FarSmallPorch02
    {8, 1, 1.00000f, false}, // FarSmallPorch03
    {9, 1, 1.00000f, false}, // FarBigPorch01
    {10, 1, 1.00000f, false}, // FarBigPorch02
    {11, 1, 1.00000f, false}, // FarBigPorch03
    {12, 1, 1.00000f, false}, // FarBleachers01
    {13, 1, 1.00000f, false}, // FarBleachers02
    {14, 1, 1.00000f, false}, // FarBleachers03
    {15, 2, 1.00000f, false}, // FarGhostLoop
    {17, 1, 1.00000f, false}, // FarGrassLoop
    {18, 1, 1.00000f, false}, // FarFenceFence
    {19, 1, 1.00000f, false}, // MidTrackBelowLoop
    {20, 2, 1.00000f, false}, // FarTrackLoop
    {22, 1, 1.00000f, false}, // NearTrackBelowLoop
    {23, 1, 1.00000f, false}, // NearTrackLoop
    {24, 1, 1.00000f, false}, // NearLampLight02
    {25, 1, 1.00000f, false}, // NearLampLight01
    {26, 1, 1.00000f, false}, // NearGhostLoop
    {27, 2, 1.00000f, false}, // NearVeryCloseTrees02
    {29, 2, 1.00000f, false}, // NearVeryCloseTrees01
    {31, 1, 1.00000f, false}, // NearBleacher
    {32, 1, 1.00000f, false}, // NearBigPorch
    {33, 1, 1.00000f, false}, // NearLamp02
    {34, 2, 1.00000f, false}, // NearTrees03Loop
    {36, 2, 1.00000f, false}, // NearTrees02Loop
    {38, 1, 1.00000f, false}, // NearLamp01
    {39, 1, 1.00000f, false}, // NearGrassLoop
    {40, 2, 1.00000f, false}, // NearBushesLoop
    {42, 2, 1.00000f, false}, // NearTrees01Loop
    {44, 1, 1.00000f, false}, // Vignette
};
static constexpr SpriteFrame frames[] = {
    { 3, 3, 1493, 1337, 471, 0, 0 }, // kd_horse_bg_far_sky/0
    { 0, 3, 1655, 1356, 103, 0, 0 }, // kd_horse_bg_far_bushes-loop/0
    { 1, 3, 1591, 1501, 451, 0, 0 }, // kd_horse_bg_far_trees_03-loop/0
    { 6, 3, 1500, 1024, 410, 0, 0 }, // kd_horse_bg_far_trees_02-loop/0
    { 7, 3, 2, 1024, 410, 0, 0 }, // kd_horse_bg_far_trees_02-loop/1
    { 2, 3, 2, 1501, 451, 0, 0 }, // kd_horse_bg_far_trees_01-loop/0
    { 0, 1618, 998, 310, 447, 0, 0 }, // kd_horse_bg_far_small-porch_01/0
    { 0, 1618, 1447, 276, 447, 0, 0 }, // kd_horse_bg_far_small-porch_02/0
    { 0, 1691, 539, 276, 457, 0, 0 }, // kd_horse_bg_far_small-porch_03/0
    { 2, 1479, 1406, 528, 462, 0, 0 }, // kd_horse_bg_far_big-porch_01/0
    { 1, 1615, 2, 427, 446, 0, 0 }, // kd_horse_bg_far_big-porch_02/0
    { 1, 1615, 450, 426, 424, 0, 0 }, // kd_horse_bg_far_big-porch_03/0
    { 1, 1615, 1243, 381, 339, 0, 0 }, // kd_horse_bg_far_bleachers_01/0
    { 1, 1615, 876, 384, 365, 0, 0 }, // kd_horse_bg_far_bleachers_02/0
    { 1, 1508, 1591, 384, 441, 0, 0 }, // kd_horse_bg_far_bleachers_03/0
    { 4, 3, 1893, 1024, 150, 0, 0 }, // kd_horse_bg_far_ghost-loop/0
    { 7, 3, 414, 1024, 150, 0, 0 }, // kd_horse_bg_far_ghost-loop/1
    { 0, 3, 106, 2040, 66, 0, 0 }, // kd_horse_bg_far_grass-loop/0
    { 0, 3, 483, 1852, 54, 0, 0 }, // kd_horse_bg_far_fence-fence/0
    { 0, 3, 1760, 1320, 65, 0, 0 }, // kd_horse_bg_mid_track_below-loop/0
    { 0, 3, 1983, 1024, 43, 0, 0 }, // kd_horse_bg_far_track-loop/0
    { 2, 3, 1946, 1024, 43, 0, 0 }, // kd_horse_bg_far_track-loop/1
    { 0, 3, 384, 1961, 97, 0, 0 }, // kd_horse_bg_near_track_below-loop/0
    { 0, 3, 2, 2040, 102, 0, 0 }, // kd_horse_bg_near_track-loop/0
    { 2, 3, 455, 1472, 1489, 0, 0 }, // kd_horse_bg_near_lamp_light_02/0
    { 3, 3, 2, 1472, 1489, 0, 0 }, // kd_horse_bg_near_lamp_light_01/0
    { 0, 3, 174, 2034, 208, 0, 0 }, // kd_horse_bg_near_ghost-loop/0
    { 6, 3, 550, 1024, 473, 0, 0 }, // kd_horse_bg_near_very_close_trees_02/0
    { 6, 3, 1025, 1024, 473, 0, 0 }, // kd_horse_bg_near_very_close_trees_02/1
    { 5, 3, 1246, 1024, 546, 0, 0 }, // kd_horse_bg_near_very_close_trees_01/0
    { 6, 3, 2, 1024, 546, 0, 0 }, // kd_horse_bg_near_very_close_trees_01/1
    { 4, 3, 2, 1438, 1266, 0, 0 }, // kd_horse_bg_near_bleacher/0
    { 1, 3, 2, 1608, 1587, 0, 0 }, // kd_horse_bg_near_big_porch/0
    { 2, 1508, 2, 472, 1402, 0, 0 }, // kd_horse_bg_near_lamp_02/0
    { 7, 3, 566, 1023, 621, 0, 0 }, // kd_horse_bg_near_trees_03-loop/0
    { 4, 3, 1270, 1024, 621, 0, 0 }, // kd_horse_bg_near_trees_03-loop/1
    { 7, 3, 1189, 1023, 413, 0, 0 }, // kd_horse_bg_near_trees_02-loop/0
    { 7, 3, 1604, 1023, 413, 0, 0 }, // kd_horse_bg_near_trees_02-loop/1
    { 3, 1479, 2, 472, 1402, 0, 0 }, // kd_horse_bg_near_lamp_01/0
    { 0, 3, 539, 1684, 221, 0, 0 }, // kd_horse_bg_near_grass-loop/0
    { 0, 3, 1827, 1024, 154, 0, 0 }, // kd_horse_bg_near_bushes-loop/0
    { 5, 3, 1794, 1024, 154, 0, 0 }, // kd_horse_bg_near_bushes-loop/1
    { 5, 3, 2, 1024, 620, 0, 0 }, // kd_horse_bg_near_trees_01-loop/0
    { 5, 3, 624, 1024, 620, 0, 0 }, // kd_horse_bg_near_trees_01-loop/1
    { 0, 3, 762, 1611, 891, 0, 0 }, // kd_horse_bg_vignette/0
};
// `ScrollingSprite`: el objeto corre desde `start` y al recorrer `size` vuelve atras; `twice` = con una copia a cada
// lado. `x`, `y`: su padre. `left`, `top`: esquina superior izquierda desde el pivote. `unit`: unidades por texel.
struct Layer { uint8_t clip; bool front, twice; float start, x, y, left, top, unit, scale, size, speed; };
static constexpr Layer layers[] = {
    {FarSky, false, true, 5.807f, -8.239f, 257.000f, -668.500f, 235.293f, 1.000000f, 1.00000f, 1327.000f, 250.f}, // 0
    {FarBushesLoop, false, true, 8.239f, -8.239f, 64.000f, -678.000f, 51.500f, 1.000000f, 1.00000f, 1356.000f, 350.f}, // 5
    {FarTrees03Loop, false, true, -11.000f, -8.239f, 212.000f, -750.500f, 225.500f, 1.000000f, 1.00000f, 1501.000f, 305.f}, // 10
    {FarTrees02Loop, false, true, 3375.000f, -8.239f, 221.000f, -1127.000f, 225.740f, 1.100586f, 1.00000f, 4254.000f, 305.f}, // 15
    {FarTrees01Loop, false, true, 1479.000f, -8.239f, 212.000f, -750.500f, 225.500f, 1.000000f, 1.00000f, 2501.000f, 305.f}, // 20
    {FarSmallPorch01, false, true, -439.000f, -8.239f, 219.000f, -155.000f, 223.500f, 1.000000f, 1.00000f, 10310.000f, 400.f}, // 30
    {FarSmallPorch02, false, true, 299.000f, -8.239f, 201.000f, -138.000f, 223.500f, 1.000000f, 1.00000f, 10276.000f, 400.f}, // 30
    {FarSmallPorch03, false, true, 1213.000f, -8.239f, 166.000f, -138.000f, 228.500f, 1.000000f, 1.00000f, 10276.000f, 400.f}, // 30
    {FarBigPorch01, false, true, 2358.000f, -8.239f, 172.000f, -264.000f, 231.000f, 1.000000f, 1.00000f, 10528.000f, 400.f}, // 30
    {FarBigPorch02, false, true, 7401.000f, -8.239f, 191.000f, -213.500f, 223.000f, 1.000000f, 1.00000f, 10427.000f, 400.f}, // 30
    {FarBigPorch03, false, true, 3724.000f, -8.239f, 171.000f, -213.000f, 212.000f, 1.000000f, 1.00000f, 10426.000f, 400.f}, // 30
    {FarBleachers01, false, true, 4911.000f, -8.239f, 142.000f, -190.500f, 169.500f, 1.000000f, 1.00000f, 10381.000f, 400.f}, // 30
    {FarBleachers02, false, true, 8985.000f, -8.239f, 185.000f, -192.000f, 182.500f, 1.000000f, 1.00000f, 10384.000f, 400.f}, // 30
    {FarBleachers03, false, true, 5999.000f, -8.239f, 153.000f, -192.000f, 220.500f, 1.000000f, 1.00000f, 10384.000f, 400.f}, // 30
    {FarGhostLoop, false, true, -92.783f, -8.239f, 61.000f, -1246.500f, 91.593f, 1.217285f, 1.00000f, 2493.000f, 500.f}, // 35
    {FarGrassLoop, false, true, -55.812f, -8.239f, 31.000f, -2054.500f, 66.500f, 2.015151f, 1.00000f, 4109.000f, 520.f}, // 40
    {FarFenceFence, false, true, 28.858f, -8.239f, -3.000f, -926.000f, 27.000f, 1.000000f, 1.00000f, 1852.000f, 700.f}, // 45
    {MidTrackBelowLoop, false, true, 8.239f, -8.239f, -141.000f, -660.000f, 32.500f, 1.000000f, 1.65870f, 1320.000f, 700.f}, // 50
    {FarTrackLoop, false, true, 58.292f, -8.239f, -57.000f, -2075.000f, 43.634f, 2.026367f, 1.00000f, 4150.000f, 700.f}, // 55
    {NearTrackBelowLoop, false, true, 16.851f, -8.239f, -329.000f, -980.500f, 48.500f, 1.000000f, 1.00000f, 1961.000f, -800.f}, // 60
    {NearTrackLoop, false, true, 171.375f, -8.239f, -275.000f, -2050.000f, 102.500f, 2.009804f, 1.00000f, 4100.000f, -800.f}, // 65
    {NearLampLight02, true, false, 19224.000f, -607.922f, -476.075f, -736.000f, 744.500f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // -1
    {NearLampLight02, true, false, 12783.000f, -607.922f, -476.075f, -736.000f, 744.500f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // -1
    {NearLampLight01, true, false, 2883.000f, 460.432f, -382.035f, -736.000f, 744.500f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // -1
    {NearGhostLoop, true, true, 68.148f, -65.568f, -254.035f, -1440.052f, 146.248f, 1.418919f, 1.00000f, 2903.000f, -1000.f}, // 0
    {NearVeryCloseTrees02, true, true, 22742.000f, -65.568f, -31.035f, -1927.000f, 445.108f, 1.881836f, 1.00000f, 33854.000f, -3200.f}, // 0
    {NearVeryCloseTrees01, true, true, 15406.000f, -65.568f, -31.035f, -1669.000f, 445.000f, 1.630037f, 1.00000f, 33338.000f, -3200.f}, // 0
    {NearBleacher, true, true, 26186.000f, -65.568f, -52.035f, -719.000f, 924.180f, 1.000000f, 1.00000f, 31438.000f, -3200.f}, // 0
    {NearBigPorch, true, true, 6647.000f, -65.568f, -80.035f, -804.000f, 1158.510f, 1.000000f, 1.00000f, 31608.000f, -3200.f}, // 0
    {NearLamp02, true, true, 12783.000f, -65.568f, -245.035f, -236.000f, 701.000f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // 0
    {NearTrees03Loop, true, true, 9466.000f, -65.568f, 46.965f, -1929.500f, 351.300f, 1.885668f, 1.00000f, 33859.000f, -3200.f}, // 0
    {NearTrees02Loop, true, true, -9270.000f, -65.568f, 17.965f, -2900.000f, 351.300f, 2.835351f, 1.00000f, 35800.000f, -3200.f}, // 0
    {NearLamp02, true, true, 19224.000f, -65.568f, -245.035f, -236.000f, 701.000f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // 0
    {NearLamp01, true, true, 2883.000f, -65.568f, -159.035f, -236.000f, 701.000f, 1.000000f, 1.00000f, 30472.000f, -3200.f}, // 20
    {NearGrassLoop, true, true, 172.000f, -65.568f, -279.035f, -842.000f, 110.500f, 1.000000f, 1.00000f, 1669.000f, -1100.f}, // 50
    {NearBushesLoop, true, true, 81.396f, -65.568f, -374.035f, -1720.000f, 129.672f, 1.679688f, 1.00000f, 3395.000f, -1200.f}, // 100
    {NearTrees01Loop, true, true, -2622.000f, -65.568f, -48.035f, -1933.500f, 351.674f, 1.888184f, 1.00000f, 33867.000f, -3200.f}, // 200
    {Vignette, true, false, 73.418f, -65.568f, -40.807f, -805.500f, 445.500f, 1.000000f, 1.00000f, 0.000f, 0.f}, // 1000
};
}
