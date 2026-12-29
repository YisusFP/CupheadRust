#pragma once
#include "atlas_types.h"
// GENERADO por tools/pack_dice_roulette_atlas.py

namespace dice_roulette_art
{
constexpr int pages = 7;
enum Clip { Wait, Intro, Travel, AttackStart, AttackLoop, AttackEnd, Death, AttackTop, IdleA, SheenA, TurnA, OpenA, IdleB, SheenB, TurnB, OpenB, TurnPink, Sparkles, Launch, Fall, SplashA, SplashB, SplashC, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 24.00000f, false}, // Wait
    {1, 11, 24.00000f, false}, // Intro
    {12, 22, 24.00000f, true}, // Travel
    {34, 15, 24.00000f, false}, // AttackStart
    {49, 6, 24.00000f, true}, // AttackLoop
    {55, 16, 24.00000f, false}, // AttackEnd
    {71, 35, 24.00000f, true}, // Death
    {106, 6, 24.00000f, true}, // AttackTop
    {112, 26, 24.00000f, true}, // IdleA
    {138, 26, 24.00000f, true}, // SheenA
    {164, 8, 24.00000f, false}, // TurnA
    {172, 3, 12.00000f, true}, // OpenA
    {175, 25, 24.00000f, true}, // IdleB
    {200, 25, 24.00000f, true}, // SheenB
    {225, 8, 24.00000f, false}, // TurnB
    {233, 3, 12.00000f, true}, // OpenB
    {236, 8, 24.00000f, false}, // TurnPink
    {244, 18, 24.00000f, true}, // Sparkles
    {262, 18, 24.00000f, false}, // Launch
    {280, 3, 12.00000f, false}, // Fall
    {283, 12, 24.00000f, false}, // SplashA
    {295, 10, 24.00000f, false}, // SplashB
    {305, 14, 24.00000f, false}, // SplashC
    {319, 1, 24.00000f, false}, // Portrait
};
// Lo que le falta a `ox`, `oy` de cada clip: el pivote cae a medio pixel si el lienzo es impar.
static constexpr float half[][2] = {
    {0.5f, 0.0f}, // Wait
    {0.5f, 0.0f}, // Intro
    {0.5f, 0.0f}, // Travel
    {0.5f, 0.0f}, // AttackStart
    {0.5f, 0.0f}, // AttackLoop
    {0.5f, 0.0f}, // AttackEnd
    {0.5f, 0.0f}, // Death
    {0.5f, 0.0f}, // AttackTop
    {0.0f, 0.5f}, // IdleA
    {0.0f, 0.5f}, // SheenA
    {0.0f, 0.5f}, // TurnA
    {0.0f, 0.5f}, // OpenA
    {0.0f, 0.5f}, // IdleB
    {0.0f, 0.5f}, // SheenB
    {0.0f, 0.5f}, // TurnB
    {0.0f, 0.5f}, // OpenB
    {0.0f, 0.5f}, // TurnPink
    {0.0f, 0.5f}, // Sparkles
    {0.0f, 0.0f}, // Launch
    {0.0f, 0.0f}, // Fall
    {0.0f, 0.0f}, // SplashA
    {0.0f, 0.0f}, // SplashB
    {0.0f, 0.0f}, // SplashC
    {0.0f, 0.0f}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 1, 367, 1278, 480, 622, -311, -303 }, // roulette_intro_0001
    { 1, 1050, 2, 482, 621, -297, -305 }, // roulette_intro_0002
    { 1, 1534, 2, 493, 619, -295, -301 }, // roulette_intro_0003
    { 1, 1223, 1243, 487, 615, -271, -295 }, // roulette_intro_0004
    { 1, 1060, 625, 452, 616, -206, -296 }, // roulette_intro_0005
    { 2, 2, 2, 434, 615, -152, -295 }, // roulette_intro_0006
    { 3, 389, 2, 398, 593, -108, -274 }, // roulette_intro_0007
    { 3, 1595, 2, 379, 575, -96, -258 }, // roulette_intro_0008
    { 3, 1513, 1152, 378, 561, -93, -240 }, // roulette_intro_0009
    { 4, 390, 1113, 378, 547, -92, -225 }, // roulette_intro_0010
    { 4, 749, 555, 376, 546, -89, -224 }, // roulette_intro_0011
    { 4, 770, 1103, 377, 541, -92, -219 }, // roulette_intro_0012
    { 4, 1565, 541, 378, 537, -94, -218 }, // roulette_travel_0001
    { 4, 373, 2, 380, 551, -98, -236 }, // roulette_travel_0002
    { 3, 1122, 582, 389, 576, -103, -261 }, // roulette_travel_0003
    { 3, 2, 2, 385, 597, -102, -280 }, // roulette_travel_0004
    { 2, 1090, 1218, 385, 603, -102, -287 }, // roulette_travel_0005
    { 2, 762, 612, 378, 604, -99, -292 }, // roulette_travel_0006
    { 2, 386, 619, 374, 608, -93, -294 }, // roulette_travel_0007
    { 2, 2, 619, 382, 614, -102, -297 }, // roulette_travel_0008
    { 2, 1142, 608, 374, 603, -97, -291 }, // roulette_travel_0009
    { 3, 745, 597, 375, 579, -96, -266 }, // roulette_travel_0010
    { 4, 2, 1114, 386, 553, -106, -241 }, // roulette_travel_0011
    { 4, 1565, 2, 388, 537, -109, -225 }, // roulette_travel_0012
    { 4, 1127, 546, 375, 541, -96, -230 }, // roulette_travel_0013
    { 3, 1187, 2, 406, 575, -129, -256 }, // roulette_travel_0014
    { 2, 1518, 605, 378, 600, -101, -279 }, // roulette_travel_0015
    { 2, 718, 1229, 370, 605, -93, -284 }, // roulette_travel_0016
    { 2, 2, 1235, 374, 613, -99, -291 }, // roulette_travel_0017
    { 1, 849, 1251, 372, 616, -99, -294 }, // roulette_travel_0018
    { 1, 1534, 623, 370, 618, -94, -297 }, // roulette_travel_0019
    { 3, 2, 601, 378, 596, -101, -279 }, // roulette_travel_0020
    { 3, 1513, 579, 384, 571, -103, -253 }, // roulette_travel_0021
    { 4, 371, 558, 376, 553, -96, -233 }, // roulette_travel_0022
    { 2, 1509, 2, 387, 601, -106, -288 }, // roulette_attack_0001
    { 3, 716, 1197, 385, 581, -106, -268 }, // roulette_attack_0002
    { 4, 2, 2, 369, 554, -102, -240 }, // roulette_attack_0003
    { 5, 2, 2, 417, 527, -109, -212 }, // roulette_attack_0004
    { 5, 421, 2, 430, 513, -109, -199 }, // roulette_attack_0005
    { 5, 392, 1052, 430, 505, -109, -192 }, // roulette_attack_0006
    { 5, 1291, 2, 434, 503, -110, -189 }, // roulette_attack_0007
    { 5, 1190, 507, 433, 503, -110, -188 }, // roulette_attack_0008
    { 5, 853, 2, 436, 503, -109, -189 }, // roulette_attack_0009
    { 5, 824, 1515, 436, 501, -110, -187 }, // roulette_attack_0010
    { 5, 2, 1059, 388, 521, -95, -207 }, // roulette_attack_0011
    { 4, 1202, 2, 361, 539, -82, -225 }, // roulette_attack_0012
    { 4, 2, 558, 367, 554, -84, -239 }, // roulette_attack_0013
    { 3, 1103, 1178, 372, 577, -92, -261 }, // roulette_attack_0014
    { 0, 1463, 2, 375, 644, -101, -328 }, // roulette_attack_0015
    { 0, 2, 1352, 385, 671, -106, -357 }, // roulette_attack_0016
    { 0, 385, 678, 378, 671, -99, -352 }, // roulette_attack_0017
    { 0, 389, 1351, 381, 663, -104, -347 }, // roulette_attack_0018
    { 0, 2, 678, 381, 672, -102, -357 }, // roulette_attack_0019
    { 0, 2, 2, 392, 674, -119, -358 }, // roulette_attack_0020
    { 0, 396, 2, 391, 666, -115, -352 }, // roulette_attack_0021
    { 0, 1443, 1308, 367, 644, -90, -328 }, // roulette_attack_0022
    { 2, 438, 2, 368, 608, -95, -293 }, // roulette_attack_0023
    { 3, 789, 2, 396, 578, -122, -260 }, // roulette_attack_0024
    { 4, 755, 2, 445, 542, -157, -226 }, // roulette_attack_0025
    { 5, 1190, 1012, 470, 501, -179, -182 }, // roulette_attack_0026
    { 6, 2, 2, 470, 488, -175, -173 }, // roulette_attack_0027
    { 6, 2, 492, 458, 485, -161, -168 }, // roulette_attack_0028
    { 6, 2, 979, 462, 484, -161, -169 }, // roulette_attack_0029
    { 6, 474, 2, 453, 483, -154, -166 }, // roulette_attack_0030
    { 6, 462, 492, 434, 484, -147, -169 }, // roulette_attack_0031
    { 5, 392, 1559, 414, 484, -130, -168 }, // roulette_attack_0032
    { 5, 1262, 1515, 390, 491, -109, -174 }, // roulette_attack_0033
    { 5, 805, 517, 383, 505, -103, -187 }, // roulette_attack_0034
    { 5, 383, 531, 420, 519, -97, -204 }, // roulette_attack_0035
    { 5, 2, 531, 379, 526, -98, -210 }, // roulette_attack_0036
    { 4, 1504, 1080, 378, 532, -97, -218 }, // roulette_attack_0037
    { 0, 789, 2, 338, 654, -98, -339 }, // roulette_death_0001
    { 0, 789, 2, 338, 654, -98, -339 }, // roulette_death_0001
    { 0, 789, 2, 338, 654, -98, -339 }, // roulette_death_0001
    { 0, 789, 2, 338, 654, -98, -339 }, // roulette_death_0001
    { 0, 789, 2, 338, 654, -98, -339 }, // roulette_death_0001
    { 0, 765, 670, 331, 655, -93, -338 }, // roulette_death_0002
    { 0, 1129, 2, 332, 652, -93, -335 }, // roulette_death_0003
    { 0, 772, 1327, 333, 654, -93, -336 }, // roulette_death_0004
    { 0, 1107, 1312, 334, 651, -93, -334 }, // roulette_death_0005
    { 1, 356, 648, 340, 628, -97, -312 }, // roulette_death_0006
    { 1, 698, 627, 360, 622, -119, -305 }, // roulette_death_0007
    { 1, 702, 2, 346, 622, -107, -304 }, // roulette_death_0008
    { 1, 365, 2, 335, 623, -94, -304 }, // roulette_death_0009
    { 2, 378, 1235, 338, 611, -96, -290 }, // roulette_death_0010
    { 2, 808, 2, 354, 604, -100, -284 }, // roulette_death_0011
    { 2, 1518, 1207, 361, 599, -106, -278 }, // roulette_death_0012
    { 3, 382, 601, 361, 594, -106, -273 }, // roulette_death_0013
    { 3, 348, 1199, 366, 594, -112, -272 }, // roulette_death_0014
    { 3, 348, 1199, 366, 594, -112, -272 }, // roulette_death_0014
    { 3, 348, 1199, 366, 594, -112, -272 }, // roulette_death_0014
    { 3, 348, 1199, 366, 594, -112, -272 }, // roulette_death_0014
    { 3, 348, 1199, 366, 594, -112, -272 }, // roulette_death_0014
    { 3, 2, 1199, 344, 596, -104, -276 }, // roulette_death_0015
    { 3, 2, 1199, 344, 596, -104, -276 }, // roulette_death_0015
    { 3, 2, 1199, 344, 596, -104, -276 }, // roulette_death_0015
    { 3, 2, 1199, 344, 596, -104, -276 }, // roulette_death_0015
    { 3, 2, 1199, 344, 596, -104, -276 }, // roulette_death_0015
    { 2, 1164, 2, 343, 603, -100, -284 }, // roulette_death_0016
    { 1, 2, 2, 361, 644, -118, -326 }, // roulette_death_0017
    { 1, 2, 1294, 363, 642, -123, -323 }, // roulette_death_0018
    { 1, 2, 648, 352, 644, -114, -329 }, // roulette_death_0019
    { 0, 1098, 658, 333, 652, -95, -333 }, // roulette_death_0020
    { 0, 1098, 658, 333, 652, -95, -333 }, // roulette_death_0020
    { 0, 1433, 656, 330, 650, -92, -331 }, // roulette_death_0021
    { 0, 1433, 656, 330, 650, -92, -331 }, // roulette_death_0021
    { 0, 1443, 1954, 322, 85, -86, -52 }, // roulette_attack_top_0016
    { 0, 1107, 1965, 321, 78, -84, -57 }, // roulette_attack_top_0017
    { 1, 1712, 1816, 317, 75, -85, -58 }, // roulette_attack_top_0018
    { 1, 1712, 1731, 321, 83, -86, -61 }, // roulette_attack_top_0019
    { 1, 2, 1938, 316, 87, -88, -59 }, // roulette_attack_top_0020
    { 1, 320, 1938, 316, 83, -84, -56 }, // roulette_attack_top_0021
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1035, 1983, 64, 52, -79, 23 }, // pokerchip_platform_sheen_0001
    { 4, 870, 1956, 108, 85, -83, -15 }, // pokerchip_platform_sheen_0002
    { 5, 1857, 282, 127, 115, -84, -44 }, // pokerchip_platform_sheen_0003
    { 4, 1893, 1703, 140, 128, -80, -61 }, // pokerchip_platform_sheen_0004
    { 4, 1893, 1573, 148, 128, -69, -75 }, // pokerchip_platform_sheen_0005
    { 3, 1899, 1036, 132, 112, -45, -83 }, // pokerchip_platform_sheen_0006
    { 4, 1955, 2, 88, 78, -3, -81 }, // pokerchip_platform_sheen_0007
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 4, 1722, 1763, 167, 154, -84, -76 }, // pokerchip_platform_flip_a_0001
    { 4, 1551, 1764, 169, 147, -83, -75 }, // pokerchip_platform_flip_a_0002
    { 4, 1551, 1919, 166, 127, -86, -63 }, // pokerchip_platform_flip_a_0003
    { 3, 533, 1942, 166, 103, -83, -54 }, // pokerchip_platform_flip_a_0004
    { 4, 982, 1646, 165, 79, -82, -43 }, // pokerchip_platform_flip_a_0005
    { 4, 982, 1928, 163, 68, -82, -38 }, // pokerchip_platform_flip_a_0006
    { 0, 1840, 566, 168, 68, -84, -36 }, // pokerchip_platform_flip_a_0007
    { 3, 356, 1972, 166, 59, -83, -33 }, // pokerchip_platform_flip_a_0008a
    { 3, 356, 1972, 166, 59, -83, -33 }, // pokerchip_platform_flip_a_0008a
    { 0, 772, 1983, 168, 60, -84, -34 }, // pokerchip_platform_flip_a_0008b
    { 4, 982, 1808, 165, 58, -82, -32 }, // pokerchip_platform_flip_a_0008c
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 3, 2, 1797, 184, 179, -91, -95 }, // pokerchip_platform_idle_pink_0007
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 2, 383, 1848, 186, 178, -93, -90 }, // pokerchip_platform_idle_pink_0001
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 0, 1840, 191, 191, 186, -96, -93 }, // pokerchip_platform_idle_pink_0002
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 2, 2, 1850, 189, 188, -96, -94 }, // pokerchip_platform_idle_pink_0003
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 2, 191, 187, -96, -100 }, // pokerchip_platform_idle_pink_0004
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 0, 1840, 379, 191, 185, -96, -99 }, // pokerchip_platform_idle_pink_0005
    { 1, 1223, 1860, 189, 184, -95, -98 }, // pokerchip_platform_idle_pink_0006
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1035, 1983, 64, 52, -79, 23 }, // pokerchip_platform_sheen_0001
    { 4, 870, 1956, 108, 85, -83, -15 }, // pokerchip_platform_sheen_0002
    { 5, 1857, 282, 127, 115, -84, -44 }, // pokerchip_platform_sheen_0003
    { 4, 1893, 1703, 140, 128, -80, -61 }, // pokerchip_platform_sheen_0004
    { 4, 1893, 1573, 148, 128, -69, -75 }, // pokerchip_platform_sheen_0005
    { 3, 1899, 1036, 132, 112, -45, -83 }, // pokerchip_platform_sheen_0006
    { 4, 1955, 2, 88, 78, -3, -81 }, // pokerchip_platform_sheen_0007
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 0, 1440, 1965, 1, 1, 0, 0 }, // (vacio)
    { 5, 1727, 2, 167, 154, -84, -76 }, // pokerchip_platform_flip_b_0001
    { 4, 1722, 1614, 169, 147, -83, -75 }, // pokerchip_platform_flip_b_0002
    { 4, 1719, 1919, 166, 127, -86, -63 }, // pokerchip_platform_flip_b_0003
    { 3, 188, 1938, 166, 103, -83, -54 }, // pokerchip_platform_flip_b_0004
    { 4, 982, 1727, 165, 79, -82, -43 }, // pokerchip_platform_flip_b_0005
    { 4, 705, 1956, 163, 68, -82, -38 }, // pokerchip_platform_flip_b_0006
    { 2, 1832, 1910, 168, 68, -84, -36 }, // pokerchip_platform_flip_b_0007
    { 3, 2, 1978, 166, 59, -83, -33 }, // pokerchip_platform_flip_b_0008a
    { 3, 2, 1978, 166, 59, -83, -33 }, // pokerchip_platform_flip_b_0008a
    { 2, 1832, 1980, 168, 60, -84, -34 }, // pokerchip_platform_flip_b_0008b
    { 4, 982, 1868, 165, 58, -82, -32 }, // pokerchip_platform_flip_c_0008c
    { 2, 193, 1850, 188, 187, -94, -93 }, // pokerchip_platform_flip_pink_0001
    { 1, 1414, 1860, 189, 180, -97, -91 }, // pokerchip_platform_flip_pink_0002
    { 1, 849, 1869, 187, 161, -96, -80 }, // pokerchip_platform_flip_pink_0003
    { 1, 1605, 1893, 187, 134, -93, -69 }, // pokerchip_platform_flip_pink_0004
    { 1, 1794, 1893, 187, 111, -93, -60 }, // pokerchip_platform_flip_pink_0005
    { 2, 1832, 1808, 187, 100, -97, -55 }, // pokerchip_platform_flip_pink_0006
    { 1, 638, 1902, 189, 100, -95, -52 }, // pokerchip_platform_flip_pink_0007
    { 0, 1767, 1954, 190, 92, -95, -49 }, // pokerchip_platform_flip_pink_0008
    { 0, 1430, 1965, 8, 12, -61, -58 }, // pokerchip_platform_sparkles_0001
    { 0, 2024, 583, 21, 24, -67, -64 }, // pokerchip_platform_sparkles_0002
    { 0, 389, 2016, 28, 29, -71, -68 }, // pokerchip_platform_sparkles_0003
    { 1, 1975, 1474, 52, 50, -83, -76 }, // pokerchip_platform_sparkles_0004
    { 2, 1898, 832, 128, 153, -85, -82 }, // pokerchip_platform_sparkles_0005
    { 2, 1898, 987, 125, 152, -79, -80 }, // pokerchip_platform_sparkles_0006
    { 3, 1899, 579, 122, 152, -72, -75 }, // pokerchip_platform_sparkles_0007
    { 2, 1898, 516, 123, 156, -68, -77 }, // pokerchip_platform_sparkles_0008
    { 2, 1343, 1823, 120, 164, -63, -82 }, // pokerchip_platform_sparkles_0009
    { 2, 1898, 674, 105, 156, -49, -80 }, // pokerchip_platform_sparkles_0010
    { 4, 1945, 541, 97, 148, -48, -76 }, // pokerchip_platform_sparkles_0011
    { 4, 1945, 841, 92, 144, -44, -75 }, // pokerchip_platform_sparkles_0012
    { 4, 1945, 691, 95, 148, -49, -71 }, // pokerchip_platform_sparkles_0013
    { 3, 1959, 1766, 83, 65, -47, 12 }, // pokerchip_platform_sparkles_0014
    { 0, 942, 1983, 91, 57, -56, 18 }, // pokerchip_platform_sparkles_0015
    { 1, 1975, 1526, 50, 52, -62, 37 }, // pokerchip_platform_sparkles_0016
    { 1, 1975, 1415, 56, 57, -65, 34 }, // pokerchip_platform_sparkles_0017
    { 1, 1906, 1164, 56, 58, -64, 33 }, // pokerchip_platform_sparkles_0018
    { 0, 1812, 1194, 210, 521, -106, -226 }, // kd_roulette_balls_launch_0001
    { 4, 1149, 1089, 337, 499, -111, -258 }, // kd_roulette_balls_launch_0002
    { 0, 1765, 648, 249, 544, -129, -287 }, // kd_roulette_balls_launch_0003
    { 1, 1712, 1243, 261, 486, -135, -276 }, // kd_roulette_balls_launch_0004
    { 4, 705, 1662, 275, 292, -142, -35 }, // kd_roulette_balls_launch_0005
    { 4, 2, 1669, 380, 349, -154, -85 }, // kd_roulette_balls_launch_0006
    { 4, 384, 1669, 319, 334, -154, -124 }, // kd_roulette_balls_launch_0007
    { 5, 1654, 1515, 389, 446, -163, -167 }, // kd_roulette_balls_launch_0008
    { 6, 419, 1465, 402, 437, -176, -202 }, // kd_roulette_balls_launch_0009
    { 4, 1149, 1614, 400, 416, -174, -236 }, // kd_roulette_balls_launch_0010
    { 5, 1625, 507, 406, 496, -180, -267 }, // kd_roulette_balls_launch_0011
    { 6, 2, 1465, 415, 447, -189, -291 }, // kd_roulette_balls_launch_0012
    { 3, 1143, 1757, 414, 275, -188, -243 }, // kd_roulette_balls_launch_0013
    { 3, 1559, 1715, 398, 314, -199, -269 }, // kd_roulette_balls_launch_0014
    { 3, 716, 1780, 425, 264, -199, -272 }, // kd_roulette_balls_launch_0015
    { 2, 718, 1836, 356, 205, -130, -232 }, // kd_roulette_balls_launch_0016
    { 2, 1477, 1808, 353, 235, -127, -261 }, // kd_roulette_balls_launch_0017
    { 2, 1076, 1836, 265, 200, -39, -226 }, // kd_roulette_balls_launch_0018
    { 1, 1975, 1297, 52, 116, -29, -33 }, // kd_roulette_balls_fall_boil_0001
    { 1, 1975, 1164, 53, 131, -31, -49 }, // kd_roulette_balls_fall_boil_0002
    { 1, 1983, 1893, 53, 137, -29, -51 }, // kd_roulette_balls_fall_boil_0003
    { 2, 1898, 1141, 82, 63, -47, 21 }, // kd_roulette_balls_splash_a_0001
    { 5, 824, 1024, 100, 114, -53, -24 }, // kd_roulette_balls_splash_a_0002
    { 5, 1727, 158, 128, 127, -65, -36 }, // kd_roulette_balls_splash_a_0003
    { 4, 1893, 1428, 153, 143, -82, -51 }, // kd_roulette_balls_splash_a_0004
    { 4, 1551, 1614, 169, 148, -93, -54 }, // kd_roulette_balls_splash_a_0005
    { 3, 533, 1795, 175, 145, -95, -56 }, // kd_roulette_balls_splash_a_0006
    { 1, 1038, 1869, 180, 152, -97, -64 }, // kd_roulette_balls_splash_a_0007
    { 3, 188, 1797, 180, 139, -97, -51 }, // kd_roulette_balls_splash_a_0008
    { 5, 1896, 2, 127, 139, -71, -51 }, // kd_roulette_balls_splash_a_0009
    { 4, 1891, 1833, 128, 139, -71, -53 }, // kd_roulette_balls_splash_a_0010
    { 5, 1853, 399, 112, 106, -67, -18 }, // kd_roulette_balls_splash_a_0011
    { 0, 2010, 566, 34, 15, -44, 71 }, // kd_roulette_balls_splash_a_0012
    { 0, 1959, 1943, 74, 92, -40, -7 }, // kd_roulette_balls_splash_b_0001
    { 3, 1899, 885, 105, 149, -55, -57 }, // kd_roulette_balls_splash_b_0002
    { 2, 1898, 348, 140, 166, -71, -72 }, // kd_roulette_balls_splash_b_0003
    { 3, 1893, 1505, 149, 171, -79, -77 }, // kd_roulette_balls_splash_b_0004
    { 2, 1898, 2, 148, 173, -79, -79 }, // kd_roulette_balls_splash_b_0005
    { 1, 1906, 987, 120, 175, -58, -84 }, // kd_roulette_balls_splash_b_0006
    { 1, 1906, 623, 123, 182, -64, -88 }, // kd_roulette_balls_splash_b_0007
    { 1, 1906, 807, 118, 178, -68, -84 }, // kd_roulette_balls_splash_b_0008
    { 2, 571, 1848, 99, 170, -49, -75 }, // kd_roulette_balls_splash_b_0009
    { 0, 2, 2025, 73, 17, -41, 76 }, // kd_roulette_balls_splash_b_0010
    { 3, 1959, 1678, 73, 86, -37, 0 }, // kd_roulette_balls_splash_c_0001
    { 5, 1896, 143, 100, 137, -50, -45 }, // kd_roulette_balls_splash_c_0002
    { 3, 1899, 733, 119, 150, -62, -57 }, // kd_roulette_balls_splash_c_0003
    { 2, 1898, 177, 140, 169, -69, -77 }, // kd_roulette_balls_splash_c_0004
    { 4, 1884, 1256, 150, 170, -71, -78 }, // kd_roulette_balls_splash_c_0005
    { 2, 1881, 1573, 151, 177, -72, -85 }, // kd_roulette_balls_splash_c_0006
    { 2, 1881, 1391, 156, 180, -73, -87 }, // kd_roulette_balls_splash_c_0007
    { 2, 1881, 1207, 154, 182, -69, -90 }, // kd_roulette_balls_splash_c_0008
    { 4, 1884, 1080, 156, 174, -67, -83 }, // kd_roulette_balls_splash_c_0009
    { 3, 370, 1795, 161, 175, -63, -84 }, // kd_roulette_balls_splash_c_0010
    { 3, 1893, 1152, 153, 175, -62, -83 }, // kd_roulette_balls_splash_c_0011
    { 3, 1893, 1329, 153, 174, -61, -83 }, // kd_roulette_balls_splash_c_0012
    { 5, 1727, 287, 124, 125, -29, -35 }, // kd_roulette_balls_splash_c_0013
    { 0, 1765, 1194, 43, 14, 56, 75 }, // kd_roulette_balls_splash_c_0014
    { 0, 1812, 1717, 221, 224, -112, -116 }, // death_card_mugshot_roulette
};
}

namespace dice_roulette_bg
{
constexpr int pages = 2;
enum Clip { Back, Ground, Curtains, Hand1, Hand2, Hand3, Hand4, Hand5, Chips, StripA, StripB };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 24.00000f, false}, // Back
    {1, 1, 24.00000f, false}, // Ground
    {2, 1, 24.00000f, false}, // Curtains
    {3, 1, 24.00000f, false}, // Hand1
    {4, 1, 24.00000f, false}, // Hand2
    {5, 1, 24.00000f, false}, // Hand3
    {6, 1, 24.00000f, false}, // Hand4
    {7, 1, 24.00000f, false}, // Hand5
    {8, 1, 24.00000f, false}, // Chips
    {9, 1, 24.00000f, false}, // StripA
    {10, 1, 24.00000f, false}, // StripB
};
// Lo que le falta a `ox`, `oy` de cada clip: el pivote cae a medio pixel si el lienzo es impar.
static constexpr float half[][2] = {
    {0.5f, 0.5f}, // Back
    {0.0f, 0.0f}, // Ground
    {0.5f, 0.0f}, // Curtains
    {0.0f, 0.0f}, // Hand1
    {0.0f, 0.0f}, // Hand2
    {0.0f, 0.5f}, // Hand3
    {0.0f, 0.5f}, // Hand4
    {0.5f, 0.0f}, // Hand5
    {0.0f, 0.5f}, // Chips
    {0.5f, 0.0f}, // StripA
    {0.0f, 0.0f}, // StripB
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 2, 1481, 919, -741, -460 }, // roulette_bg_background
    { 0, 2, 923, 1478, 461, -739, -230 }, // roulette_bg_main_ground
    { 1, 2, 2, 1445, 681, -723, -341 }, // roulette_bg_curtains
    { 0, 1485, 449, 368, 255, -184, -128 }, // roulette_bg_hand_0001
    { 0, 2, 1514, 275, 281, -138, -141 }, // roulette_bg_hand_0002
    { 0, 279, 1514, 250, 261, -125, -132 }, // roulette_bg_hand_0003
    { 0, 2, 1797, 232, 208, -116, -105 }, // roulette_bg_hand_0004
    { 0, 236, 1797, 220, 193, -111, -97 }, // roulette_bg_hand_0005
    { 0, 2, 1386, 630, 126, -315, -63 }, // roulette_fg_chips
    { 0, 1485, 306, 429, 141, -220, -71 }, // roulette_fg_strip_a
    { 0, 1485, 2, 460, 302, -230, -151 }, // roulette_fg_strip_b
};
// Vaiven de los adornos (mundo): claves de Hermite con segundo, valor y las dos tangentes.
struct Key { float t, v, into, out; };
static constexpr Key keys[] = {
    {0.f, 29.3104f, 0.f, 0.f},
    {5.005f, 29.3104f, 0.f, 0.f},
    {10.f, 29.3104f, 0.f, 0.f},
    {0.f, 25.71045f, 0.f, -2.5974f},
    {5.005f, 12.71045f, 0.0026f, 0.0026f},
    {10.f, 25.71045f, 2.6026f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, -0.008f},
    {5.f, 0.96f, 0.f, 0.f},
    {10.f, 1.f, 0.008f, 0.f},
    {0.f, -262.241f, 0.f, 12.f},
    {1.f, -250.241f, 6.f, 6.f},
    {2.f, -250.241f, -5.f, -5.f},
    {3.f, -260.241f, -6.f, -6.f},
    {4.f, -262.241f, -2.f, 0.f},
    {0.f, 115.7104f, 0.f, 0.f},
    {1.f, 115.7104f, -7.f, -7.f},
    {2.f, 101.7104f, -7.f, -7.f},
    {3.f, 101.7104f, 7.f, 7.f},
    {4.f, 115.7104f, 14.f, 0.f},
    {0.f, 0.f, 0.f, 1.81104f},
    {2.f, 3.62209f, -0.f, 0.f},
    {4.f, 0.f, -1.81104f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 114.759f, 0.f, -9.5f},
    {2.f, 95.759f, -9.75f, -9.75f},
    {4.f, 75.759f, 4.75f, 4.75f},
    {6.f, 114.759f, 19.5f, 0.f},
    {0.f, 127.7104f, 0.f, -7.f},
    {2.f, 113.7104f, 1.5f, 1.5f},
    {4.f, 133.7105f, 3.5f, 3.5f},
    {6.f, 127.7104f, -3.f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 260.759f, 0.f, -16.33333f},
    {3.f, 211.759f, -4.55023f, -4.55023f},
    {6.04167f, 233.759f, 8.17982f, 8.17982f},
    {9.f, 260.759f, 9.12676f, 0.f},
    {0.f, 11.71045f, 0.f, -5.33333f},
    {3.f, -4.28955f, -3.65297f, -3.65297f},
    {6.04167f, -10.28955f, 2.73201f, 2.73201f},
    {9.f, 11.71045f, 7.43662f, 0.f},
    {0.f, 0.f, 0.f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, 433.759f, 0.f, 0.33333f},
    {3.f, 434.759f, 0.f, 0.f},
    {6.f, 433.759f, -0.33333f, 0.f},
    {0.f, 8.71045f, 0.f, 3.66667f},
    {3.f, 19.71045f, 0.f, 0.f},
    {6.f, 8.71045f, -3.66667f, 0.f},
    {0.f, 0.f, 0.f, 2.55013f},
    {3.f, 7.65039f, 0.f, 0.f},
    {6.f, 0.f, -2.55013f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
    {0.f, -554.241f, 0.f, 10.5f},
    {2.f, -533.241f, 5.25001f, 5.25001f},
    {4.f, -533.241f, -4.5f, -4.5f},
    {6.f, -551.241f, -5.25001f, -5.25001f},
    {8.f, -554.241f, -1.5f, 0.f},
    {0.f, 68.71045f, 0.f, 0.f},
    {2.f, 68.71045f, 5.5f, 5.5f},
    {4.f, 90.71045f, 5.5f, 5.5f},
    {6.f, 90.71045f, -5.5f, -5.5f},
    {8.f, 68.71045f, -11.f, 0.f},
    {0.f, 0.f, 0.f, 3.75f},
    {4.f, 15.f, 0.f, 0.f},
    {8.f, 0.f, -3.75f, 0.f},
    {0.f, 1.f, 0.f, 0.f},
};
// Curvas de x, y, giro y escala: primera clave y cuantas.
struct Sway { float len; uint8_t curve[4][2]; };
enum SwayId { SwayBack, SwayHand1, SwayHand2, SwayHand3, SwayHand4, SwayHand5 };
static constexpr Sway sways[] = {
    {10.f, {{0, 3}, {3, 3}, {6, 1}, {7, 3}}}, // SwayBack
    {4.f, {{10, 5}, {15, 5}, {20, 3}, {23, 1}}}, // SwayHand1
    {6.f, {{24, 4}, {28, 4}, {32, 1}, {33, 1}}}, // SwayHand2
    {9.f, {{34, 4}, {38, 4}, {42, 1}, {43, 1}}}, // SwayHand3
    {6.f, {{44, 3}, {47, 3}, {50, 3}, {53, 1}}}, // SwayHand4
    {8.f, {{54, 5}, {59, 5}, {64, 3}, {67, 1}}}, // SwayHand5
};
}
