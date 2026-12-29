#pragma once
#include "atlas_types.h"
// tools/pack_dice_booze_atlas.py
namespace dice_booze_art {
constexpr int pages = 10;
enum Clip { DecanterIdle, DecanterAttack, DecanterDeath, MartiniIdle, MartiniAttack, MartiniDeath, TumblerIdle, TumblerStart, TumblerHold, TumblerAttack, TumblerDeath, Wave, Spray, OliveAppear, OliveFly, OliveSpit, OliveDeath, Pimento, PimentoPink, Portrait, DecanterIntro, MartiniIntro, TumblerIntro };
static constexpr SpriteAnimDef clips[] = {
    {0, 20, 24.00000f, true}, // DecanterIdle
    {20, 42, 24.00000f, false}, // DecanterAttack
    {62, 13, 24.00000f, true}, // DecanterDeath
    {75, 20, 24.00000f, true}, // MartiniIdle
    {95, 38, 24.00000f, true}, // MartiniAttack
    {133, 20, 24.00000f, true}, // MartiniDeath
    {153, 20, 24.00000f, true}, // TumblerIdle
    {173, 20, 24.00000f, true}, // TumblerStart
    {193, 2, 24.00000f, true}, // TumblerHold
    {195, 19, 24.00000f, false}, // TumblerAttack
    {214, 18, 24.00000f, true}, // TumblerDeath
    {232, 19, 24.00000f, false}, // Wave
    {251, 25, 24.00000f, false}, // Spray
    {276, 3, 24.00000f, true}, // OliveAppear
    {279, 23, 24.00000f, true}, // OliveFly
    {302, 28, 24.00000f, true}, // OliveSpit
    {330, 26, 24.00000f, false}, // OliveDeath
    {356, 8, 24.00000f, true}, // Pimento
    {364, 8, 24.00000f, true}, // PimentoPink
    {372, 1, 12.00000f, true}, // Portrait
    {373, 30, 24.00000f, true}, // DecanterIntro
    {403, 25, 24.00000f, true}, // MartiniIntro
    {428, 28, 24.00000f, false}, // TumblerIntro
};
static constexpr SpriteFrame frames[] = {
    { 3, 2, 583, 283, 574, -149, -117 }, // decanter_idle_0002
    { 3, 576, 577, 284, 572, -151, -116 }, // decanter_idle_0003
    { 3, 292, 1153, 282, 573, -155, -114 }, // decanter_idle_0004
    { 3, 1095, 1148, 282, 570, -162, -109 }, // decanter_idle_0005
    { 3, 1423, 2, 286, 568, -169, -109 }, // decanter_idle_0006
    { 3, 1435, 572, 296, 567, -175, -108 }, // decanter_idle_0007
    { 4, 2, 2, 295, 566, -177, -109 }, // decanter_idle_0008
    { 3, 1435, 1141, 295, 567, -177, -106 }, // decanter_idle_0009
    { 4, 299, 2, 301, 563, -179, -106 }, // decanter_idle_0010
    { 4, 299, 567, 301, 563, -179, -106 }, // decanter_idle_0011
    { 3, 1732, 1141, 295, 567, -177, -106 }, // decanter_idle_0012
    { 4, 2, 570, 295, 566, -177, -109 }, // decanter_idle_0013
    { 3, 1733, 572, 296, 567, -175, -108 }, // decanter_idle_0014
    { 3, 1711, 2, 286, 568, -169, -109 }, // decanter_idle_0015
    { 3, 1151, 574, 282, 570, -162, -109 }, // decanter_idle_0016
    { 3, 562, 2, 284, 573, -156, -114 }, // decanter_idle_0017
    { 3, 848, 2, 284, 572, -151, -116 }, // decanter_idle_0018
    { 3, 277, 2, 283, 574, -149, -117 }, // decanter_idle_0019
    { 3, 287, 578, 287, 573, -151, -117 }, // decanter_idle_0020
    { 3, 2, 1159, 288, 573, -152, -117 }, // decanter_idle_0001
    { 3, 806, 1151, 287, 570, -160, -111 }, // decanter_attack_0001
    { 4, 450, 1132, 283, 563, -166, -106 }, // decanter_attack_0002
    { 4, 602, 2, 297, 548, -179, -92 }, // decanter_attack_0003
    { 4, 901, 2, 316, 531, -189, -77 }, // decanter_attack_0004
    { 5, 463, 529, 314, 522, -193, -68 }, // decanter_attack_0005
    { 5, 695, 1053, 322, 517, -200, -61 }, // decanter_attack_0006
    { 5, 779, 522, 322, 517, -200, -61 }, // decanter_attack_0006a
    { 5, 1004, 2, 322, 517, -200, -61 }, // decanter_attack_0006b
    { 5, 461, 2, 312, 525, -186, -72 }, // decanter_attack_0007
    { 4, 735, 1098, 291, 541, -169, -86 }, // decanter_attack_0008
    { 4, 735, 1098, 291, 541, -169, -86 }, // decanter_attack_0008
    { 3, 2, 2, 273, 579, -152, -128 }, // decanter_attack_0009
    { 2, 318, 2, 349, 696, -191, -244 }, // decanter_attack_0010
    { 2, 2, 2, 314, 747, -175, -294 }, // decanter_attack_0011
    { 1, 301, 2, 282, 866, -155, -414 }, // decanter_attack_0012
    { 1, 289, 950, 323, 908, -173, -455 }, // decanter_attack_0013
    { 0, 1581, 951, 297, 946, -154, -492 }, // decanter_attack_0014
    { 0, 288, 2, 322, 985, -161, -530 }, // decanter_attack_0015
    { 0, 993, 976, 297, 972, -154, -518 }, // decanter_attack_0016
    { 0, 900, 2, 322, 972, -173, -519 }, // decanter_attack_0017
    { 1, 2, 2, 297, 946, -154, -492 }, // decanter_attack_0018
    { 0, 288, 2, 322, 985, -161, -530 }, // decanter_attack_0015
    { 0, 993, 976, 297, 972, -154, -518 }, // decanter_attack_0016
    { 0, 900, 2, 322, 972, -173, -519 }, // decanter_attack_0017
    { 1, 2, 2, 297, 946, -154, -492 }, // decanter_attack_0018
    { 0, 288, 2, 322, 985, -161, -530 }, // decanter_attack_0015
    { 0, 993, 976, 297, 972, -154, -518 }, // decanter_attack_0016
    { 0, 900, 2, 322, 972, -173, -519 }, // decanter_attack_0017
    { 1, 2, 2, 297, 946, -154, -492 }, // decanter_attack_0018
    { 0, 288, 2, 322, 985, -161, -530 }, // decanter_attack_0015
    { 0, 288, 2, 322, 985, -161, -530 }, // decanter_attack_0015
    { 0, 900, 2, 322, 972, -173, -519 }, // decanter_attack_0017
    { 1, 2, 2, 297, 946, -154, -492 }, // decanter_attack_0018
    { 0, 1509, 2, 277, 947, -146, -494 }, // decanter_attack_0019
    { 0, 2, 2, 284, 996, -156, -540 }, // decanter_attack_0020
    { 1, 2, 950, 285, 946, -156, -489 }, // decanter_attack_0021
    { 0, 612, 2, 286, 985, -156, -526 }, // decanter_attack_0022
    { 0, 1224, 2, 283, 957, -152, -499 }, // decanter_attack_0023
    { 0, 1292, 961, 287, 947, -155, -491 }, // decanter_attack_0024
    { 2, 2, 751, 287, 743, -160, -284 }, // decanter_attack_0025
    { 3, 862, 576, 287, 570, -160, -111 }, // decanter_attack_0026
    { 3, 1134, 2, 287, 570, -160, -111 }, // decanter_attack_0027
    { 6, 282, 966, 476, 432, -274, 29 }, // decanter_death_0001
    { 5, 1521, 426, 493, 417, -273, 43 }, // decanter_death_0002
    { 5, 1019, 1041, 500, 400, -275, 60 }, // decanter_death_0003
    { 5, 2, 1590, 521, 379, -276, 84 }, // decanter_death_0004
    { 4, 1258, 1114, 530, 366, -273, 96 }, // decanter_death_0005
    { 4, 1374, 2, 534, 371, -275, 100 }, // decanter_death_0006
    { 4, 735, 1641, 540, 370, -281, 102 }, // decanter_death_0007
    { 4, 1374, 375, 533, 367, -278, 105 }, // decanter_death_0008
    { 4, 833, 552, 539, 366, -274, 102 }, // decanter_death_0009
    { 4, 1374, 744, 532, 368, -278, 99 }, // decanter_death_0010
    { 5, 525, 1583, 510, 406, -274, 58 }, // decanter_death_0011
    { 5, 1521, 2, 495, 422, -275, 42 }, // decanter_death_0012
    { 5, 1521, 845, 490, 425, -274, 38 }, // decanter_death_0013
    { 7, 2, 449, 230, 441, -73, -100 }, // martini_idle_0001
    { 7, 297, 886, 223, 432, -73, -92 }, // martini_idle_0002
    { 7, 574, 1305, 221, 427, -73, -86 }, // martini_idle_0003
    { 7, 686, 2, 220, 431, -77, -89 }, // martini_idle_0004
    { 6, 903, 1382, 220, 448, -78, -105 }, // martini_idle_0005
    { 6, 1428, 2, 208, 469, -76, -126 }, // martini_idle_0006
    { 2, 1832, 927, 201, 480, -76, -135 }, // martini_idle_0007
    { 6, 538, 2, 198, 478, -77, -134 }, // martini_idle_0008
    { 6, 551, 482, 194, 476, -76, -133 }, // martini_idle_0009
    { 6, 738, 2, 200, 475, -80, -132 }, // martini_idle_0010
    { 6, 940, 2, 199, 473, -80, -130 }, // martini_idle_0011
    { 6, 410, 1400, 194, 473, -76, -130 }, // martini_idle_0012
    { 6, 210, 1450, 198, 477, -77, -133 }, // martini_idle_0013
    { 2, 1832, 1409, 201, 478, -76, -135 }, // martini_idle_0014
    { 6, 2, 1450, 206, 477, -74, -134 }, // martini_idle_0015
    { 6, 747, 479, 220, 473, -78, -130 }, // martini_idle_0016
    { 6, 1368, 475, 220, 451, -77, -109 }, // martini_idle_0017
    { 7, 464, 2, 220, 435, -71, -94 }, // martini_idle_0018
    { 7, 521, 439, 221, 432, -71, -92 }, // martini_idle_0019
    { 7, 232, 2, 230, 441, -73, -100 }, // martini_idle_0020
    { 7, 522, 873, 237, 430, -74, -90 }, // martini_attack_0001
    { 7, 761, 865, 241, 421, -75, -81 }, // martini_attack_0002
    { 7, 797, 1288, 258, 415, -78, -75 }, // martini_attack_0003
    { 7, 1004, 865, 260, 413, -78, -70 }, // martini_attack_0004
    { 7, 1452, 2, 260, 407, -82, -66 }, // martini_attack_0005
    { 7, 1714, 2, 260, 407, -82, -66 }, // martini_attack_0006
    { 7, 1188, 2, 262, 407, -82, -66 }, // martini_attack_0007
    { 7, 1188, 2, 262, 407, -82, -66 }, // martini_attack_0007
    { 7, 1188, 2, 262, 407, -82, -66 }, // martini_attack_0007
    { 6, 1714, 1382, 231, 446, -73, -105 }, // martini_attack_0010
    { 5, 1103, 521, 229, 495, -110, -155 }, // martini_attack_0011
    { 4, 1507, 1482, 228, 528, -110, -188 }, // martini_attack_0012
    { 5, 2, 532, 229, 527, -109, -187 }, // martini_attack_0013
    { 4, 1028, 920, 228, 531, -111, -191 }, // martini_attack_0014
    { 4, 1277, 1482, 228, 529, -108, -189 }, // martini_attack_0015
    { 4, 1277, 1482, 228, 529, -108, -189 }, // martini_attack_0015
    { 4, 1277, 1482, 228, 529, -108, -189 }, // martini_attack_0015
    { 5, 230, 2, 229, 527, -109, -187 }, // martini_attack_0016
    { 5, 2, 2, 226, 528, -109, -188 }, // martini_attack_0017
    { 5, 233, 531, 228, 526, -110, -186 }, // martini_attack_0018
    { 5, 2, 1061, 229, 527, -109, -187 }, // martini_attack_0019
    { 4, 1790, 1114, 230, 530, -111, -190 }, // martini_attack_0020
    { 4, 602, 552, 229, 544, -109, -204 }, // martini_attack_0021
    { 3, 576, 1151, 228, 571, -108, -231 }, // martini_attack_0022
    { 2, 1602, 927, 228, 601, -111, -261 }, // martini_attack_0023
    { 2, 1268, 299, 230, 610, -110, -270 }, // martini_attack_0024
    { 2, 1039, 669, 227, 642, -107, -302 }, // martini_attack_0025
    { 2, 993, 2, 228, 665, -111, -325 }, // martini_attack_0026
    { 2, 811, 690, 226, 685, -108, -345 }, // martini_attack_0027
    { 2, 582, 700, 227, 696, -107, -356 }, // martini_attack_0028
    { 4, 1277, 1482, 228, 529, -108, -189 }, // martini_attack_0015
    { 4, 1277, 1482, 228, 529, -108, -189 }, // martini_attack_0015
    { 5, 775, 2, 227, 518, -97, -179 }, // martini_attack_0029
    { 2, 1602, 1530, 221, 504, -84, -164 }, // martini_attack_0030
    { 6, 1141, 475, 225, 460, -71, -119 }, // martini_attack_0031
    { 6, 1368, 928, 232, 450, -73, -109 }, // martini_attack_0032
    { 6, 1602, 932, 229, 448, -73, -107 }, // martini_attack_0033
    { 7, 2, 2, 228, 445, -72, -105 }, // martini_attack_0034
    { 7, 290, 1333, 282, 434, -163, -84 }, // martini_death_0002
    { 7, 234, 445, 285, 439, -166, -89 }, // martini_death_0003
    { 6, 1420, 1382, 292, 446, -171, -96 }, // martini_death_0004
    { 6, 1638, 2, 296, 463, -175, -113 }, // martini_death_0005
    { 6, 606, 1400, 295, 471, -171, -120 }, // martini_death_0006
    { 6, 2, 969, 278, 479, -158, -129 }, // martini_death_0007
    { 5, 1581, 1272, 279, 482, -157, -132 }, // martini_death_0008
    { 6, 2, 486, 273, 481, -152, -132 }, // martini_death_0009
    { 5, 1037, 1443, 274, 483, -152, -133 }, // martini_death_0010
    { 5, 1313, 1443, 266, 483, -145, -133 }, // martini_death_0011
    { 6, 275, 2, 261, 481, -140, -132 }, // martini_death_0012
    { 6, 2, 2, 271, 482, -148, -132 }, // martini_death_0013
    { 6, 277, 485, 272, 479, -152, -129 }, // martini_death_0014
    { 6, 1141, 2, 285, 471, -161, -120 }, // martini_death_0015
    { 6, 1638, 467, 286, 463, -166, -113 }, // martini_death_0016
    { 6, 1125, 1380, 293, 447, -172, -97 }, // martini_death_0017
    { 7, 2, 892, 293, 439, -173, -89 }, // martini_death_0018
    { 7, 2, 1333, 286, 434, -168, -84 }, // martini_death_0019
    { 7, 908, 2, 278, 428, -159, -77 }, // martini_death_0020
    { 7, 744, 435, 279, 428, -160, -77 }, // martini_death_0001
    { 8, 1407, 1131, 277, 277, 310, -112 }, // scotch_idle_0002
    { 8, 1126, 1126, 279, 277, 307, -111 }, // scotch_idle_0003
    { 8, 711, 273, 275, 315, 311, -107 }, // scotch_idle_0004
    { 8, 2, 1052, 257, 273, 319, -106 }, // scotch_idle_0005
    { 8, 677, 590, 253, 286, 325, -122 }, // scotch_idle_0006
    { 8, 1791, 616, 253, 297, 328, -129 }, // scotch_idle_0007
    { 8, 988, 278, 249, 300, 335, -134 }, // scotch_idle_0008
    { 8, 1797, 2, 248, 305, 335, -135 }, // scotch_idle_0009
    { 7, 1802, 1551, 244, 308, 339, -138 }, // scotch_idle_0010
    { 7, 1798, 411, 244, 308, 339, -138 }, // scotch_idle_0011
    { 8, 1796, 309, 248, 305, 335, -135 }, // scotch_idle_0012
    { 8, 1239, 542, 249, 300, 335, -134 }, // scotch_idle_0013
    { 8, 1490, 832, 253, 297, 328, -129 }, // scotch_idle_0014
    { 8, 932, 590, 253, 286, 325, -122 }, // scotch_idle_0015
    { 8, 261, 1145, 257, 273, 319, -106 }, // scotch_idle_0016
    { 8, 2, 737, 275, 313, 311, -107 }, // scotch_idle_0017
    { 8, 845, 878, 279, 278, 307, -112 }, // scotch_idle_0018
    { 8, 1686, 1197, 277, 277, 310, -112 }, // scotch_idle_0019
    { 8, 279, 866, 281, 277, 308, -113 }, // scotch_idle_0020
    { 8, 562, 878, 281, 277, 307, -113 }, // scotch_idle_0001
    { 8, 562, 878, 281, 277, 307, -113 }, // scotch_idle_0001
    { 8, 1407, 1131, 277, 277, 310, -112 }, // scotch_idle_0002
    { 8, 1126, 1126, 279, 277, 307, -111 }, // scotch_idle_0003
    { 8, 711, 273, 275, 315, 311, -107 }, // scotch_idle_0004
    { 8, 2, 1052, 257, 273, 319, -106 }, // scotch_idle_0005
    { 8, 677, 590, 253, 286, 325, -122 }, // scotch_idle_0006
    { 8, 1791, 616, 253, 297, 328, -129 }, // scotch_idle_0007
    { 8, 988, 278, 249, 300, 335, -134 }, // scotch_idle_0008
    { 8, 1797, 2, 248, 305, 335, -135 }, // scotch_idle_0009
    { 7, 1802, 1551, 244, 308, 339, -138 }, // scotch_idle_0010
    { 7, 1798, 411, 244, 308, 339, -138 }, // scotch_idle_0011
    { 8, 1796, 309, 248, 305, 335, -135 }, // scotch_idle_0012
    { 8, 1239, 542, 249, 300, 335, -134 }, // scotch_idle_0013
    { 7, 1787, 792, 256, 310, 328, -142 }, // scotch_attack_0001
    { 7, 751, 1734, 260, 312, 328, -146 }, // scotch_attack_0002
    { 4, 457, 1697, 270, 323, 324, -156 }, // scotch_attack_0003
    { 4, 1737, 1646, 284, 330, 320, -164 }, // scotch_attack_0004
    { 2, 1268, 911, 325, 371, 318, -168 }, // scotch_attack_0005
    { 8, 2, 370, 357, 365, 318, -195 }, // scotch_attack_0006
    { 7, 1437, 411, 359, 379, 315, -211 }, // scotch_attack_0007
    { 7, 1645, 1173, 351, 376, 323, -207 }, // scotch_attack_0008
    { 7, 1025, 432, 410, 370, 259, -200 }, // scotch_attack_0009
    { 8, 2, 2, 343, 366, 320, -200 }, // scotch_attack_0010
    { 7, 1437, 792, 348, 379, 316, -212 }, // scotch_attack_0011
    { 7, 1057, 1551, 374, 368, 254, -205 }, // scotch_attack_0012
    { 7, 1266, 1173, 377, 345, 174, -182 }, // scotch_attack_0013
    { 4, 2, 1705, 453, 336, 84, -169 }, // scotch_attack_0014
    { 4, 2, 1705, 453, 336, 84, -169 }, // scotch_attack_0014
    { 1, 1450, 1683, 556, 306, -25, -134 }, // scotch_attack_0015
    { 2, 1223, 2, 662, 295, -130, -126 }, // scotch_attack_0016
    { 1, 1161, 1028, 766, 289, -237, -120 }, // scotch_attack_0017
    { 1, 883, 2, 829, 284, -301, -115 }, // scotch_attack_0018
    { 0, 2, 1280, 890, 282, -362, -115 }, // scotch_attack_0019
    { 0, 2, 1000, 989, 278, -459, -110 }, // scotch_attack_0020
    { 3, 2, 1734, 448, 280, 80, -113 }, // scotch_attack_0021
    { 3, 868, 1723, 404, 290, 126, -120 }, // scotch_attack_0022
    { 8, 361, 260, 348, 307, 195, -143 }, // scotch_attack_0023
    { 8, 361, 569, 314, 295, 247, -135 }, // scotch_attack_0024
    { 8, 1490, 542, 299, 288, 276, -126 }, // scotch_attack_0025
    { 8, 1745, 915, 291, 280, 289, -117 }, // scotch_attack_0026
    { 8, 1187, 844, 281, 280, 301, -120 }, // scotch_attack_0027
    { 8, 1075, 2, 360, 274, 269, -64 }, // scotch_death_0001
    { 8, 1437, 268, 357, 272, 268, -62 }, // scotch_death_0002
    { 8, 712, 2, 361, 269, 268, -60 }, // scotch_death_0003
    { 8, 1437, 2, 358, 264, 270, -55 }, // scotch_death_0004
    { 8, 347, 2, 363, 256, 268, -45 }, // scotch_death_0005
    { 7, 379, 1769, 370, 262, 271, -50 }, // scotch_death_0006
    { 5, 1581, 1756, 376, 265, 266, -54 }, // scotch_death_0007
    { 3, 452, 1728, 414, 315, 272, -104 }, // scotch_death_0008
    { 7, 1433, 1551, 367, 264, 269, -57 }, // scotch_death_0009
    { 7, 2, 1769, 375, 270, 267, -59 }, // scotch_death_0010
    { 7, 1433, 1551, 367, 264, 269, -57 }, // scotch_death_0009
    { 3, 452, 1728, 414, 315, 272, -104 }, // scotch_death_0008
    { 5, 1581, 1756, 376, 265, 266, -54 }, // scotch_death_0007
    { 7, 379, 1769, 370, 262, 271, -50 }, // scotch_death_0006
    { 8, 347, 2, 363, 256, 268, -45 }, // scotch_death_0005
    { 8, 1437, 2, 358, 264, 270, -55 }, // scotch_death_0004
    { 8, 712, 2, 361, 269, 268, -60 }, // scotch_death_0003
    { 8, 1437, 268, 357, 272, 268, -62 }, // scotch_death_0002
    { 1, 865, 491, 800, 211, -598, -45 }, // scotch_attack_spew_0001
    { 1, 614, 1695, 834, 200, -640, -39 }, // scotch_attack_spew_0002
    { 0, 2, 1770, 849, 207, -655, -42 }, // scotch_attack_spew_0003
    { 0, 2, 1564, 867, 204, -669, -40 }, // scotch_attack_spew_0004
    { 1, 883, 288, 820, 201, -671, -36 }, // scotch_attack_spew_0005
    { 1, 1161, 825, 792, 201, -690, -36 }, // scotch_attack_spew_0006
    { 1, 1161, 1319, 727, 202, -670, -34 }, // scotch_attack_spew_0007
    { 1, 1161, 1523, 702, 158, -669, 9 }, // scotch_attack_spew_0008
    { 2, 2, 1496, 687, 164, -656, 7 }, // scotch_attack_spew_0009
    { 2, 2, 1662, 682, 163, -658, 3 }, // scotch_attack_spew_0010
    { 2, 2, 1827, 681, 157, -661, 8 }, // scotch_attack_spew_0011
    { 3, 1379, 1710, 546, 180, -672, 15 }, // scotch_attack_spew_0012
    { 0, 1581, 1899, 448, 141, -654, 22 }, // scotch_attack_spew_0013
    { 1, 2, 1898, 441, 141, -650, 20 }, // scotch_attack_spew_0014
    { 1, 445, 1897, 398, 132, -653, 27 }, // scotch_attack_spew_0015
    { 3, 1274, 1892, 333, 124, -646, 36 }, // scotch_attack_spew_0016
    { 1, 1205, 704, 295, 112, -635, 45 }, // scotch_attack_spew_0017
    { 2, 1825, 1889, 221, 103, -600, 52 }, // scotch_attack_spew_0018
    { 0, 2045, 1539, 1, 1, 0, 0 }, // (vacio)
    { 0, 1788, 2, 88, 216, -58, -438 }, // decanter_drop_liquid_0001
    { 0, 894, 1280, 86, 216, -58, -403 }, // decanter_drop_liquid_0002
    { 0, 1788, 220, 88, 216, -58, -393 }, // decanter_drop_liquid_0003
    { 0, 1788, 438, 88, 216, -58, -363 }, // decanter_drop_liquid_0004
    { 0, 1788, 656, 88, 216, -58, -343 }, // decanter_drop_liquid_0005
    { 1, 1929, 1028, 101, 318, -64, -397 }, // decanter_drop_liquid_0006
    { 1, 1890, 1348, 101, 318, -64, -357 }, // decanter_drop_liquid_0007
    { 2, 691, 1398, 101, 318, -64, -307 }, // decanter_drop_liquid_0008
    { 0, 871, 1564, 98, 470, -60, -407 }, // decanter_drop_liquid_0009
    { 0, 1880, 1403, 98, 470, -60, -327 }, // decanter_drop_liquid_0010
    { 0, 1880, 715, 107, 686, -68, -440 }, // decanter_drop_liquid_0011
    { 0, 1880, 2, 107, 711, -68, -387 }, // decanter_drop_liquid_0012
    { 1, 883, 825, 276, 815, -176, -394 }, // decanter_drop_liquid_0013
    { 1, 1714, 2, 292, 821, -180, -398 }, // decanter_drop_liquid_0014
    { 1, 614, 858, 267, 835, -159, -413 }, // decanter_drop_liquid_0015
    { 1, 585, 2, 278, 854, -168, -431 }, // decanter_drop_liquid_0016
    { 2, 291, 751, 289, 717, -178, -294 }, // decanter_drop_liquid_0017
    { 2, 669, 2, 322, 686, -188, -261 }, // decanter_drop_liquid_0018
    { 2, 811, 1377, 374, 667, -216, -242 }, // decanter_drop_liquid_0019
    { 2, 1187, 1313, 413, 640, -226, -215 }, // decanter_drop_liquid_0020
    { 2, 1602, 299, 434, 626, -237, -200 }, // decanter_drop_liquid_0021
    { 4, 2, 1138, 446, 565, -244, -141 }, // decanter_drop_liquid_0022
    { 5, 233, 1059, 460, 522, -251, -97 }, // decanter_drop_liquid_0023
    { 6, 760, 954, 456, 360, -249, 62 }, // decanter_drop_liquid_0024
    { 1, 845, 1897, 394, 139, -183, 283 }, // decanter_drop_liquid_0025
    { 4, 1219, 412, 145, 128, -82, -91 }, // martini_olive_appear_0001
    { 7, 1266, 964, 157, 126, -81, -78 }, // martini_olive_appear_0002
    { 2, 1887, 165, 159, 117, -85, -64 }, // martini_olive_appear_0003
    { 4, 1219, 2, 152, 115, -77, -62 }, // martini_olive_appear_0004
    { 4, 833, 920, 192, 104, -97, -54 }, // martini_olive_appear_0005
    { 6, 1833, 932, 201, 85, -99, -29 }, // martini_olive_appear_0006
    { 4, 1028, 1453, 214, 74, -105, -27 }, // martini_olive_appear_0007
    { 4, 1028, 1453, 214, 74, -105, -27 }, // martini_olive_appear_0007
    { 1, 301, 870, 218, 72, -111, -30 }, // martini_olive_appear_0008
    { 5, 1244, 1928, 202, 113, -105, -63 }, // martini_olive_appear_0009
    { 6, 1126, 1830, 172, 99, -95, -48 }, // martini_olive_appear_0010
    { 5, 1328, 395, 189, 91, -100, -40 }, // martini_olive_appear_0011
    { 6, 199, 1929, 187, 96, -99, -41 }, // martini_olive_appear_0012
    { 6, 1126, 1931, 154, 113, -81, -59 }, // martini_olive_appear_0013
    { 6, 1126, 1931, 154, 113, -81, -59 }, // martini_olive_appear_0013
    { 5, 1862, 1453, 179, 87, -96, -38 }, // martini_olive_appear_0014
    { 6, 1833, 1213, 197, 82, -104, -30 }, // martini_olive_appear_0015
    { 6, 2, 1929, 195, 88, -99, -26 }, // martini_olive_appear_0016
    { 0, 1301, 1910, 227, 73, -114, -31 }, // martini_olive_appear_0017
    { 0, 1301, 1910, 227, 73, -114, -31 }, // martini_olive_appear_0017
    { 6, 600, 1875, 176, 97, -93, -54 }, // martini_olive_appear_0018
    { 6, 1833, 1119, 197, 92, -101, -43 }, // martini_olive_appear_0019
    { 1, 1241, 1897, 207, 90, -99, -37 }, // martini_olive_appear_0020
    { 6, 1833, 1019, 200, 98, -98, -45 }, // martini_olive_appear_0021
    { 6, 1833, 1019, 200, 98, -98, -45 }, // martini_olive_appear_0021
    { 5, 1334, 675, 177, 114, -92, -61 }, // martini_olive_appear_0022
    { 4, 1219, 2, 152, 115, -77, -62 }, // martini_olive_appear_0004
    { 4, 1028, 1529, 209, 107, -110, -76 }, // martini_olive_attack_0001
    { 2, 1187, 1955, 287, 85, -150, -57 }, // martini_olive_attack_0002
    { 4, 1028, 1529, 209, 107, -110, -76 }, // martini_olive_attack_0001
    { 2, 1187, 1955, 287, 85, -150, -57 }, // martini_olive_attack_0002
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 0, 2, 1979, 331, 56, -166, -30 }, // martini_olive_attack_0004
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 0, 2, 1979, 331, 56, -166, -30 }, // martini_olive_attack_0004
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 1, 865, 704, 338, 106, -168, -77 }, // martini_olive_attack_0005
    { 1, 865, 704, 338, 106, -168, -77 }, // martini_olive_attack_0005
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 1, 865, 704, 338, 106, -168, -77 }, // martini_olive_attack_0005
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 1, 865, 704, 338, 106, -168, -77 }, // martini_olive_attack_0005
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 1, 865, 704, 338, 106, -168, -77 }, // martini_olive_attack_0005
    { 0, 971, 1950, 328, 70, -168, -42 }, // martini_olive_attack_0003
    { 3, 1609, 1892, 307, 136, -154, -58 }, // martini_olive_attack_0006
    { 5, 1862, 1542, 164, 178, -82, -83 }, // martini_olive_attack_0007
    { 5, 1862, 1542, 164, 178, -82, -83 }, // martini_olive_attack_0007
    { 5, 1334, 791, 176, 153, -88, -72 }, // martini_olive_attack_0008
    { 6, 410, 1875, 188, 135, -93, -66 }, // martini_olive_attack_0009
    { 1, 1502, 704, 210, 106, -105, -58 }, // martini_olive_attack_0010
    { 5, 1037, 1928, 205, 102, -110, -57 }, // martini_olive_attack_0011
    { 6, 952, 1832, 172, 117, -92, -71 }, // martini_olive_attack_0012
    { 6, 969, 804, 165, 122, -85, -81 }, // martini_olive_attack_0013
    { 6, 1465, 1830, 164, 139, -83, -61 }, // martini_olive_death_0001
    { 7, 1266, 804, 159, 158, -84, -71 }, // martini_olive_death_0002
    { 6, 1631, 1830, 163, 161, -84, -75 }, // martini_olive_death_0003
    { 6, 969, 477, 169, 155, -89, -71 }, // martini_olive_death_0004
    { 6, 778, 1873, 172, 145, -92, -70 }, // martini_olive_death_0005
    { 2, 1887, 2, 159, 161, -83, -78 }, // martini_olive_death_0006
    { 6, 969, 634, 162, 168, -87, -82 }, // martini_olive_death_0007
    { 4, 1219, 119, 149, 151, -78, -73 }, // martini_olive_death_0008
    { 4, 1219, 272, 145, 138, -83, -67 }, // martini_olive_death_0009
    { 3, 1918, 1892, 128, 128, -78, -64 }, // martini_olive_death_0010
    { 4, 1910, 141, 127, 126, -76, -59 }, // martini_olive_death_0011
    { 2, 685, 1836, 115, 110, -68, -56 }, // martini_olive_death_0012
    { 2, 686, 1718, 110, 116, -66, -60 }, // martini_olive_death_0013
    { 2, 582, 1398, 105, 96, -64, -48 }, // martini_olive_death_0014
    { 4, 1258, 920, 110, 109, -63, -50 }, // martini_olive_death_0015
    { 1, 1955, 825, 86, 91, -50, -44 }, // martini_olive_death_0016
    { 1, 1955, 918, 86, 90, -50, -42 }, // martini_olive_death_0017
    { 3, 1927, 1710, 110, 112, -63, -52 }, // martini_olive_death_0018
    { 4, 1910, 2, 133, 137, -74, -66 }, // martini_olive_death_0019
    { 6, 1796, 1830, 156, 160, -89, -79 }, // martini_olive_death_0020
    { 6, 1300, 1830, 163, 166, -84, -79 }, // martini_olive_death_0021
    { 5, 1862, 1272, 177, 179, -95, -85 }, // martini_olive_death_0022
    { 5, 1334, 488, 185, 185, -99, -91 }, // martini_olive_death_0023
    { 5, 1328, 201, 191, 192, -104, -94 }, // martini_olive_death_0024
    { 5, 1328, 2, 191, 197, -101, -98 }, // martini_olive_death_0025
    { 0, 2045, 1539, 1, 1, 0, 0 }, // (vacio)
    { 0, 413, 1979, 70, 65, -33, -32 }, // martini_olive_attack_eye_0006
    { 0, 557, 1979, 69, 66, -36, -32 }, // martini_olive_attack_eye_0007
    { 0, 769, 1979, 63, 66, -33, -32 }, // martini_olive_attack_eye_0008
    { 0, 1980, 1403, 66, 66, -33, -32 }, // martini_olive_attack_eye_0001
    { 0, 699, 1979, 68, 63, -37, -32 }, // martini_olive_attack_eye_0002
    { 0, 1980, 1539, 62, 66, -31, -33 }, // martini_olive_attack_eye_0003
    { 0, 335, 1979, 76, 66, -41, -32 }, // martini_olive_attack_eye_0004
    { 1, 521, 870, 70, 68, -37, -34 }, // martini_olive_attack_eye_0005
    { 0, 894, 1498, 70, 63, -33, -32 }, // martini_olive_attack_eye_0006_pink
    { 0, 628, 1979, 69, 66, -36, -32 }, // martini_olive_attack_eye_0007_pink
    { 0, 1980, 1675, 63, 64, -33, -30 }, // martini_olive_attack_eye_0008_pink
    { 0, 1980, 1471, 66, 66, -33, -32 }, // martini_olive_attack_eye_0001_pink
    { 0, 485, 1979, 70, 63, -37, -32 }, // martini_olive_attack_eye_0002_pink
    { 0, 1980, 1607, 62, 66, -31, -33 }, // martini_olive_attack_eye_0003_pink
    { 0, 1788, 874, 76, 68, -41, -34 }, // martini_olive_attack_eye_0004_pink
    { 2, 1476, 1955, 70, 68, -37, -34 }, // martini_olive_attack_eye_0005_pink
    { 7, 1433, 1817, 241, 219, -132, -111 }, // death_card_mugshot_alcohol
    { 9, 287, 1613, 257, 432, -149, 21 }, // decanter_intro_0001
    { 9, 1040, 2, 251, 435, -146, 11 }, // decanter_intro_0002
    { 9, 1040, 2, 251, 435, -146, 11 }, // decanter_intro_0002
    { 9, 287, 1613, 257, 432, -149, 21 }, // decanter_intro_0001
    { 9, 1040, 2, 251, 435, -146, 11 }, // decanter_intro_0002
    { 9, 736, 1466, 259, 444, -151, 2 }, // decanter_intro_0003
    { 9, 1040, 2, 251, 435, -146, 11 }, // decanter_intro_0002
    { 9, 736, 1466, 259, 444, -151, 2 }, // decanter_intro_0003
    { 9, 1040, 2, 251, 435, -146, 11 }, // decanter_intro_0002
    { 9, 736, 1466, 259, 444, -151, 2 }, // decanter_intro_0003
    { 9, 779, 2, 259, 466, -146, -12 }, // decanter_intro_0004
    { 9, 736, 1466, 259, 444, -151, 2 }, // decanter_intro_0003
    { 9, 779, 2, 259, 466, -146, -12 }, // decanter_intro_0004
    { 9, 288, 2, 271, 513, -153, -52 }, // decanter_intro_0005
    { 9, 779, 2, 259, 466, -146, -12 }, // decanter_intro_0004
    { 9, 283, 572, 275, 543, -152, -87 }, // decanter_intro_0006
    { 9, 288, 2, 271, 513, -153, -52 }, // decanter_intro_0005
    { 9, 283, 572, 275, 543, -152, -87 }, // decanter_intro_0006
    { 9, 2, 1139, 283, 561, -154, -101 }, // decanter_intro_0007
    { 9, 283, 572, 275, 543, -152, -87 }, // decanter_intro_0006
    { 9, 2, 1139, 283, 561, -154, -101 }, // decanter_intro_0007
    { 9, 2, 572, 279, 565, -152, -108 }, // decanter_intro_0008
    { 9, 2, 1139, 283, 561, -154, -101 }, // decanter_intro_0007
    { 9, 2, 572, 279, 565, -152, -108 }, // decanter_intro_0008
    { 9, 2, 2, 284, 568, -151, -111 }, // decanter_intro_0009
    { 9, 2, 572, 279, 565, -152, -108 }, // decanter_intro_0008
    { 9, 2, 2, 284, 568, -151, -111 }, // decanter_intro_0009
    { 3, 2, 1159, 288, 573, -152, -117 }, // decanter_idle_0001
    { 9, 2, 2, 284, 568, -151, -111 }, // decanter_intro_0009
    { 3, 2, 1159, 288, 573, -152, -117 }, // decanter_idle_0001
    { 9, 287, 1117, 222, 494, -102, -153 }, // martini_intro_0001
    { 9, 511, 1117, 223, 491, -98, -151 }, // martini_intro_0002
    { 9, 287, 1117, 222, 494, -102, -153 }, // martini_intro_0001
    { 9, 511, 1117, 223, 491, -98, -151 }, // martini_intro_0002
    { 9, 287, 1117, 222, 494, -102, -153 }, // martini_intro_0001
    { 9, 511, 1117, 223, 491, -98, -151 }, // martini_intro_0002
    { 9, 560, 517, 220, 485, -91, -145 }, // martini_intro_0003
    { 9, 511, 1117, 223, 491, -98, -151 }, // martini_intro_0002
    { 9, 560, 517, 220, 485, -91, -145 }, // martini_intro_0003
    { 9, 561, 2, 216, 480, -80, -140 }, // martini_intro_0004
    { 9, 560, 517, 220, 485, -91, -145 }, // martini_intro_0003
    { 9, 561, 2, 216, 480, -80, -140 }, // martini_intro_0004
    { 9, 736, 1004, 215, 460, -70, -120 }, // martini_intro_0005
    { 9, 561, 2, 216, 480, -80, -140 }, // martini_intro_0004
    { 9, 736, 1004, 215, 460, -70, -120 }, // martini_intro_0005
    { 9, 1011, 470, 225, 439, -71, -100 }, // martini_intro_0006
    { 9, 782, 470, 227, 445, -71, -103 }, // martini_intro_0007
    { 9, 1011, 470, 225, 439, -71, -100 }, // martini_intro_0006
    { 9, 782, 470, 227, 445, -71, -103 }, // martini_intro_0007
    { 9, 1011, 470, 225, 439, -71, -100 }, // martini_intro_0006
    { 9, 1011, 470, 225, 439, -71, -100 }, // martini_intro_0006
    { 9, 953, 917, 226, 441, -71, -101 }, // martini_intro_0008
    { 9, 782, 470, 227, 445, -71, -103 }, // martini_intro_0007
    { 9, 953, 917, 226, 441, -71, -101 }, // martini_intro_0008
    { 9, 782, 470, 227, 445, -71, -103 }, // martini_intro_0007
    { 9, 1181, 1147, 207, 190, 390, -26 }, // scotch_intro_0001
    { 9, 1276, 1339, 199, 195, 391, -30 }, // scotch_intro_0002
    { 9, 1181, 1147, 207, 190, 390, -26 }, // scotch_intro_0001
    { 9, 1276, 1339, 199, 195, 391, -30 }, // scotch_intro_0002
    { 9, 1276, 1339, 199, 195, 391, -30 }, // scotch_intro_0002
    { 9, 1238, 653, 200, 201, 390, -37 }, // scotch_intro_0003
    { 9, 1276, 1339, 199, 195, 391, -30 }, // scotch_intro_0002
    { 9, 1238, 653, 200, 201, 390, -37 }, // scotch_intro_0003
    { 9, 1238, 439, 202, 212, 386, -46 }, // scotch_intro_0004
    { 9, 1238, 653, 200, 201, 390, -37 }, // scotch_intro_0003
    { 9, 1238, 439, 202, 212, 386, -46 }, // scotch_intro_0004
    { 9, 1181, 911, 230, 234, 362, -67 }, // scotch_intro_0005
    { 9, 1238, 439, 202, 212, 386, -46 }, // scotch_intro_0004
    { 9, 1181, 911, 230, 234, 362, -67 }, // scotch_intro_0005
    { 9, 1270, 1632, 260, 249, 329, -84 }, // scotch_intro_0006
    { 9, 1181, 911, 230, 234, 362, -67 }, // scotch_intro_0005
    { 9, 1270, 1632, 260, 249, 329, -84 }, // scotch_intro_0006
    { 9, 997, 1632, 271, 263, 313, -99 }, // scotch_intro_0007
    { 9, 1270, 1632, 260, 249, 329, -84 }, // scotch_intro_0006
    { 9, 997, 1632, 271, 263, 313, -99 }, // scotch_intro_0007
    { 9, 997, 1360, 277, 270, 308, -104 }, // scotch_intro_0008
    { 9, 997, 1632, 271, 263, 313, -99 }, // scotch_intro_0007
    { 9, 2, 1702, 279, 302, 308, -135 }, // scotch_intro_0009
    { 9, 997, 1360, 277, 270, 308, -104 }, // scotch_intro_0008
    { 9, 2, 1702, 279, 302, 308, -135 }, // scotch_intro_0009
    { 8, 562, 878, 281, 277, 307, -113 }, // scotch_idle_0001
    { 9, 2, 1702, 279, 302, 308, -135 }, // scotch_intro_0009
    { 8, 562, 878, 281, 277, 307, -113 }, // scotch_idle_0001
};
enum Group { Fight, Entrance, GROUPS };
static constexpr int group_first[] = {0, 9};
static constexpr int group_count[] = {9, 1};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1};
}

namespace dice_booze_bg {
constexpr int pages = 2;
enum Clip { Backdrop, DemonPair, Table4, Spotlight4, Table3, TiredDemon, CigarAshtray, Spotlight3, LeftPlant, PottedPlant, Ghost, Table2, MobCouple, Drinks2, HorseSkeleton, Spotlight2, FloatingDemon, Table1, BeastLady, DemonLord, Drinks1, Spotlight1, FurStoleWoman, DemonLordArm, FancyCouple, Ground, Front };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Backdrop
    {1, 1, 12.00000f, true}, // DemonPair
    {2, 1, 12.00000f, true}, // Table4
    {3, 1, 12.00000f, true}, // Spotlight4
    {4, 1, 12.00000f, true}, // Table3
    {5, 1, 12.00000f, true}, // TiredDemon
    {6, 1, 12.00000f, true}, // CigarAshtray
    {7, 1, 12.00000f, true}, // Spotlight3
    {8, 1, 12.00000f, true}, // LeftPlant
    {9, 1, 12.00000f, true}, // PottedPlant
    {10, 1, 12.00000f, true}, // Ghost
    {11, 1, 12.00000f, true}, // Table2
    {12, 1, 12.00000f, true}, // MobCouple
    {13, 1, 12.00000f, true}, // Drinks2
    {14, 1, 12.00000f, true}, // HorseSkeleton
    {15, 1, 12.00000f, true}, // Spotlight2
    {16, 1, 12.00000f, true}, // FloatingDemon
    {17, 1, 12.00000f, true}, // Table1
    {18, 1, 12.00000f, true}, // BeastLady
    {19, 1, 12.00000f, true}, // DemonLord
    {20, 1, 12.00000f, true}, // Drinks1
    {21, 1, 12.00000f, true}, // Spotlight1
    {22, 1, 12.00000f, true}, // FurStoleWoman
    {23, 1, 12.00000f, true}, // DemonLordArm
    {24, 1, 12.00000f, true}, // FancyCouple
    {25, 1, 12.00000f, true}, // Ground
    {26, 1, 12.00000f, true}, // Front
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 420, 1438, 683, -719, -341 }, // kingdice_alcohol_bg_backdrop
    { 1, 210, 425, 192, 256, -97, -127 }, // kingdice_alcohol_bg_demon-pair
    { 0, 1844, 1869, 200, 154, -100, -75 }, // kingdice_alcohol_bg_table4
    { 1, 210, 683, 196, 217, -98, 0 }, // kingdice_alcohol_bg_spotlight-table4
    { 0, 1437, 1223, 293, 208, -146, -103 }, // kingdice_alcohol_bg_table3
    { 0, 1637, 1869, 205, 175, -104, -87 }, // kingdice_alcohol_bg_tired-demon
    { 0, 1959, 1404, 80, 33, -40, -16 }, // kingdice_alcohol_bg_cigar+ashtray
    { 0, 1758, 1089, 281, 313, -140, 0 }, // kingdice_alcohol_bg_spotlight-table3
    { 1, 1056, 2, 272, 439, -137, -221 }, // kingdice_alcohol_bg_left-plant
    { 1, 570, 353, 300, 367, -150, -183 }, // kingdice_alcohol_bg_potted-plant
    { 1, 872, 353, 169, 367, -84, -183 }, // kingdice_alcohol_bg_Ghost
    { 1, 570, 2, 484, 349, -242, -175 }, // kingdice_alcohol_bg_table2
    { 0, 1293, 1748, 342, 294, -173, -147 }, // kingdice_alcohol_bg_mob-couple
    { 1, 2, 696, 183, 88, -91, -44 }, // kingdice_alcohol_bg_drinks-table2
    { 1, 2, 425, 206, 269, -106, -134 }, // kingdice_alcohol_bg_horse-skeleton
    { 1, 2, 2, 566, 421, -282, 0 }, // kingdice_alcohol_bg_spotlight-table2
    { 0, 1805, 2, 203, 420, -101, -211 }, // kingdice_alcohol_bg_floating-demon
    { 0, 1293, 1454, 613, 292, -306, -146 }, // kingdice_alcohol_bg_table1
    { 0, 1758, 641, 279, 446, -139, -223 }, // kingdice_alcohol_bg_beastlady
    { 0, 1442, 641, 314, 580, -157, -289 }, // kingdice_alcohol_bg_demon-lord
    { 0, 1637, 1748, 320, 119, -160, -59 }, // kingdice_alcohol_bg_drinks-table1
    { 0, 666, 1454, 625, 565, -312, 0 }, // kingdice_alcohol_bg_spotlight-table1
    { 0, 2, 1454, 662, 526, -334, -253 }, // kingdice_alcohol_bg_fur-stole-woman
    { 0, 1805, 424, 205, 136, -53, 49 }, // kingdice_alcohol_bg_demon-lord-front-arm
    { 0, 1455, 2, 348, 637, -173, -319 }, // kingdice_alcohol_bg_fancy-couple
    { 0, 2, 1105, 1433, 347, -716, -173 }, // kingdice_alcohol_bg_Ground_(Table)
    { 0, 2, 2, 1451, 416, -726, -207 }, // kingdice_alcohol_bg_Foreground
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {2};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
}
