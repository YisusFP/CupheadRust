#pragma once
#include "atlas_types.h"
// tools/pack_baroness_atlas.py
namespace baroness_bg {
constexpr int pages = 15;
enum Clip { Sky, Far, Near, Fence, Floor, HillsA, HillsB, Blink, ChaseWall, Toss, TossHat, TeethOpen, TeethClose, Ruins, Defeat, RuinsWall, DeadFront, DeadBack, EasyDead, EasyWall, Return, Idle, Grab, Pull, Break, Cane, Tower4, Lady4, Tower5, Lady5, Wall5, Tower6, Lady6, Cover6, Wall6, Tower7, Lady7, Wall7, Tower8, Lady8, Wall8, Tower9, Lady9, Wall9, Tower10, Back10, Front10, Lady10, Cover10, Wall10, Tower11, Back11, Front11, Lady11, Cover11, SplashB, SplashC, BrokenGum, BrokenTurn, Shine, MintShadow, Split, Reform, JawTurn, Closed, Lift, Lower, Shadow, WaffleDead, WaffleMouth, LeftFast, RightFast, Sweat, green_jump, green_jump_up_loop, green_jump_land, green_jump_antic, green_death_a, pink_jump, pink_jump_up_loop, pink_jump_land, pink_jump_antic, pink_death_a, Cloud1, Cloud2, Cloud3, Cloud4, Cloud5, Low, Mid, Candy1, Candy2, Candy3, Candy4, Lantern, Ground, FloorFix, FloorEnd, Border, FenceEnd, WallFix, Wing1, Wing2 };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Sky
    {1, 1, 12.00000f, true}, // Far
    {2, 1, 12.00000f, true}, // Near
    {3, 1, 12.00000f, true}, // Fence
    {4, 1, 12.00000f, true}, // Floor
    {5, 1, 12.00000f, true}, // HillsA
    {6, 1, 12.00000f, true}, // HillsB
    {7, 21, 24.00000f, true}, // Blink
    {28, 21, 24.00000f, true}, // ChaseWall
    {49, 42, 24.00000f, true}, // Toss
    {91, 42, 24.00000f, true}, // TossHat
    {133, 6, 24.00000f, false}, // TeethOpen
    {139, 5, 24.00000f, false}, // TeethClose
    {144, 24, 24.00000f, true}, // Ruins
    {168, 24, 24.00000f, true}, // Defeat
    {192, 24, 24.00000f, true}, // RuinsWall
    {216, 20, 24.00000f, true}, // DeadFront
    {236, 20, 24.00000f, true}, // DeadBack
    {256, 3, 12.00000f, true}, // EasyDead
    {259, 3, 12.00000f, true}, // EasyWall
    {262, 14, 24.00000f, false}, // Return
    {276, 6, 12.00000f, true}, // Idle
    {282, 6, 24.00000f, false}, // Grab
    {288, 3, 12.00000f, true}, // Pull
    {291, 8, 24.00000f, false}, // Break
    {299, 8, 24.00000f, false}, // Cane
    {307, 1, 24.00000f, false}, // Tower4
    {308, 1, 24.00000f, false}, // Lady4
    {309, 1, 24.00000f, false}, // Tower5
    {310, 1, 24.00000f, false}, // Lady5
    {311, 1, 24.00000f, false}, // Wall5
    {312, 6, 24.00000f, true}, // Tower6
    {318, 6, 24.00000f, true}, // Lady6
    {324, 6, 24.00000f, true}, // Cover6
    {330, 6, 24.00000f, true}, // Wall6
    {336, 1, 24.00000f, false}, // Tower7
    {337, 1, 24.00000f, false}, // Lady7
    {338, 1, 24.00000f, false}, // Wall7
    {339, 13, 24.00000f, false}, // Tower8
    {352, 13, 24.00000f, false}, // Lady8
    {365, 13, 24.00000f, false}, // Wall8
    {378, 1, 24.00000f, false}, // Tower9
    {379, 1, 24.00000f, false}, // Lady9
    {380, 1, 24.00000f, false}, // Wall9
    {381, 21, 24.00000f, false}, // Tower10
    {402, 21, 24.00000f, false}, // Back10
    {423, 21, 24.00000f, false}, // Front10
    {444, 21, 24.00000f, false}, // Lady10
    {465, 21, 24.00000f, false}, // Cover10
    {486, 21, 24.00000f, false}, // Wall10
    {507, 5, 24.00000f, false}, // Tower11
    {512, 5, 24.00000f, false}, // Back11
    {517, 5, 24.00000f, false}, // Front11
    {522, 5, 24.00000f, false}, // Lady11
    {527, 5, 24.00000f, false}, // Cover11
    {532, 11, 24.00000f, true}, // SplashB
    {543, 11, 24.00000f, true}, // SplashC
    {554, 11, 24.00000f, true}, // BrokenGum
    {565, 9, 24.00000f, true}, // BrokenTurn
    {574, 3, 24.00000f, true}, // Shine
    {577, 3, 24.00000f, true}, // MintShadow
    {580, 11, 24.00000f, true}, // Split
    {591, 13, 24.00000f, true}, // Reform
    {604, 10, 24.00000f, false}, // JawTurn
    {614, 2, 24.00000f, false}, // Closed
    {616, 3, 24.00000f, false}, // Lift
    {619, 3, 24.00000f, false}, // Lower
    {622, 7, 24.00000f, false}, // Shadow
    {629, 21, 24.00000f, false}, // WaffleDead
    {650, 21, 24.00000f, false}, // WaffleMouth
    {671, 5, 24.00000f, true}, // LeftFast
    {676, 5, 24.00000f, true}, // RightFast
    {681, 10, 24.00000f, true}, // Sweat
    {691, 6, 24.00000f, false}, // green_jump
    {697, 8, 24.00000f, true}, // green_jump_up_loop
    {705, 4, 24.00000f, false}, // green_jump_land
    {709, 6, 24.00000f, false}, // green_jump_antic
    {715, 4, 24.00000f, false}, // green_death_a
    {719, 6, 24.00000f, false}, // pink_jump
    {725, 8, 24.00000f, true}, // pink_jump_up_loop
    {733, 4, 24.00000f, false}, // pink_jump_land
    {737, 7, 24.00000f, false}, // pink_jump_antic
    {744, 4, 24.00000f, true}, // pink_death_a
    {748, 1, 12.00000f, true}, // Cloud1
    {749, 1, 12.00000f, true}, // Cloud2
    {750, 1, 12.00000f, true}, // Cloud3
    {751, 1, 12.00000f, true}, // Cloud4
    {752, 1, 12.00000f, true}, // Cloud5
    {753, 1, 12.00000f, true}, // Low
    {754, 1, 12.00000f, true}, // Mid
    {755, 1, 12.00000f, true}, // Candy1
    {756, 1, 12.00000f, true}, // Candy2
    {757, 1, 12.00000f, true}, // Candy3
    {758, 1, 12.00000f, true}, // Candy4
    {759, 1, 12.00000f, true}, // Lantern
    {760, 1, 12.00000f, true}, // Ground
    {761, 1, 12.00000f, true}, // FloorFix
    {762, 1, 12.00000f, true}, // FloorEnd
    {763, 1, 12.00000f, true}, // Border
    {764, 1, 12.00000f, true}, // FenceEnd
    {765, 1, 12.00000f, true}, // WallFix
    {766, 1, 12.00000f, true}, // Wing1
    {767, 1, 12.00000f, true}, // Wing2
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 1489, 1067, 529, -534, -264 }, // baroness_sky_loop
    { 0, 1071, 1489, 915, 102, -458, -51 }, // baroness_far_hills_loop
    { 0, 2, 533, 1168, 294, -584, -147 }, // baroness_near_hills_loop
    { 0, 2, 436, 1287, 95, -644, -48 }, // baroness_fence_loop
    { 0, 2, 2, 1335, 215, -668, -108 }, // baroness_ground_loop
    { 1, 2, 2, 1139, 658, -1140, -329 }, // HillsA
    { 0, 2, 829, 1140, 658, -1, -329 }, // HillsB
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1526, 1946, 446, 49, -6, -58 }, // baroness_castle_idle_blink_0001
    { 8, 1576, 916, 461, 123, -14, -55 }, // baroness_castle_idle_blink_0002
    { 8, 1056, 1105, 484, 121, -24, -57 }, // baroness_castle_idle_blink_0003
    { 9, 2, 208, 479, 127, -25, -53 }, // baroness_castle_idle_blink_0004
    { 5, 2, 1908, 495, 129, -30, -52 }, // baroness_castle_idle_blink_0005
    { 5, 2, 1908, 495, 129, -30, -52 }, // baroness_castle_idle_blink_0005
    { 7, 552, 1921, 485, 118, -27, -54 }, // baroness_castle_idle_blink_0007
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 10, 330, 892, 441, 216, 78, -146 }, // castle_chase_wall_0001
    { 9, 2, 783, 453, 224, 68, -142 }, // castle_chase_wall_0002
    { 8, 1550, 1494, 495, 194, 38, -140 }, // castle_chase_wall_0003
    { 9, 1541, 2, 498, 214, 37, -133 }, // castle_chase_wall_0004
    { 8, 1550, 1303, 496, 189, 39, -128 }, // castle_chase_wall_0005
    { 8, 520, 1598, 514, 203, 21, -126 }, // castle_chase_wall_0006
    { 9, 1028, 198, 510, 198, 18, -126 }, // castle_chase_wall_0007
    { 8, 520, 1803, 513, 216, 22, -125 }, // castle_chase_wall_0008
    { 8, 1056, 916, 518, 187, 13, -124 }, // castle_chase_wall_0009
    { 8, 2, 956, 523, 198, 12, -135 }, // castle_chase_wall_0010
    { 8, 2, 768, 527, 186, -1, -146 }, // castle_chase_wall_0011
    { 9, 2, 2, 511, 204, 18, -158 }, // castle_chase_wall_0012
    { 2, 685, 1603, 531, 173, 3, -163 }, // castle_chase_wall_0013
    { 5, 551, 1824, 549, 207, -14, -167 }, // castle_chase_wall_0014
    { 0, 1144, 1245, 687, 215, -158, -168 }, // castle_chase_wall_0015
    { 9, 515, 2, 511, 202, 20, -171 }, // castle_chase_wall_0016
    { 8, 2, 1156, 521, 197, 12, -160 }, // castle_chase_wall_0017
    { 8, 1035, 1803, 513, 191, 16, -153 }, // castle_chase_wall_0018
    { 9, 515, 206, 509, 185, 23, -150 }, // castle_chase_wall_0019
    { 9, 1540, 218, 498, 198, 35, -149 }, // castle_chase_wall_0020
    { 4, 618, 1765, 578, 269, -54, -217 }, // castle_chase_wall_0021
    { 12, 904, 1047, 309, 388, 101, -296 }, // baroness_chase_0001
    { 12, 616, 409, 303, 392, 102, -293 }, // baroness_chase_0002
    { 12, 318, 305, 296, 403, 106, -295 }, // baroness_chase_0003
    { 13, 642, 2, 302, 375, 93, -296 }, // baroness_chase_0004
    { 12, 1715, 2, 291, 396, 97, -297 }, // baroness_chase_0005
    { 11, 1412, 1621, 287, 406, 93, -291 }, // baroness_chase_0006
    { 11, 1193, 1206, 284, 413, 97, -291 }, // baroness_chase_0007
    { 11, 883, 1621, 278, 413, 96, -288 }, // baroness_chase_0008
    { 9, 952, 598, 289, 454, 99, -291 }, // baroness_head_toss_0001
    { 10, 1444, 891, 304, 441, 96, -285 }, // baroness_head_toss_0002
    { 11, 1125, 2, 311, 424, 91, -286 }, // baroness_head_toss_0003
    { 12, 2, 2, 314, 405, 91, -278 }, // baroness_head_toss_0004
    { 12, 1371, 405, 298, 393, 103, -271 }, // baroness_head_toss_0005
    { 12, 2, 812, 278, 386, 111, -278 }, // baroness_head_toss_0006
    { 11, 288, 1276, 280, 430, 109, -337 }, // baroness_head_toss_0007
    { 9, 854, 1054, 284, 446, 94, -361 }, // baroness_head_toss_0008
    { 10, 2, 192, 302, 444, 75, -363 }, // baroness_head_toss_0009
    { 11, 769, 432, 325, 427, 46, -351 }, // baroness_head_toss_0010
    { 12, 1671, 797, 374, 389, -6, -305 }, // baroness_head_toss_0011
    { 13, 318, 569, 350, 367, 17, -279 }, // baroness_head_toss_0012
    { 13, 296, 1513, 349, 369, 23, -279 }, // baroness_head_toss_0013
    { 13, 301, 2, 339, 375, 47, -286 }, // baroness_head_toss_0014
    { 12, 2, 1578, 321, 383, 80, -282 }, // baroness_head_toss_0015
    { 12, 1215, 1190, 338, 386, 71, -277 }, // baroness_head_toss_0016
    { 12, 1380, 2, 333, 401, 78, -284 }, // baroness_head_toss_0017
    { 11, 570, 1272, 311, 428, 84, -296 }, // baroness_head_toss_0018
    { 9, 1364, 1502, 306, 445, 84, -295 }, // baroness_head_toss_0019
    { 9, 2, 1463, 292, 452, 91, -297 }, // baroness_head_toss_0020
    { 11, 883, 1621, 278, 413, 96, -288 }, // baroness_chase_0008
    { 11, 1096, 431, 284, 421, 98, -289 }, // baroness_chase_0009
    { 12, 2, 409, 293, 401, 91, -281 }, // baroness_chase_0010
    { 12, 1715, 400, 298, 395, 91, -278 }, // baroness_chase_0011
    { 13, 2, 2, 297, 377, 89, -270 }, // baroness_chase_0012
    { 13, 312, 1138, 292, 368, 90, -267 }, // baroness_chase_0013
    { 13, 901, 1186, 300, 346, 86, -253 }, // baroness_chase_0014
    { 11, 883, 1265, 290, 350, 85, -286 }, // baroness_chase_0015
    { 12, 595, 1194, 285, 380, 91, -302 }, // baroness_chase_0016
    { 13, 2, 1513, 292, 370, 102, -315 }, // baroness_chase_0017
    { 13, 2, 1138, 308, 373, 100, -315 }, // baroness_chase_0018
    { 11, 1701, 1667, 317, 377, 100, -312 }, // baroness_chase_0019
    { 13, 2, 760, 314, 376, 100, -307 }, // baroness_chase_0020
    { 12, 282, 1194, 311, 382, 101, -302 }, // baroness_chase_0021
    { 14, 1456, 2, 293, 258, 101, -296 }, // top_baroness_chase_0001
    { 12, 297, 710, 291, 392, 102, -293 }, // top_baroness_chase_0002
    { 14, 2, 307, 297, 266, 106, -294 }, // top_baroness_chase_0003
    { 14, 304, 2, 303, 279, 93, -296 }, // top_baroness_chase_0004
    { 14, 1751, 2, 292, 285, 97, -297 }, // top_baroness_chase_0005
    { 14, 1456, 565, 288, 288, 93, -291 }, // top_baroness_chase_0006
    { 14, 609, 530, 286, 290, 96, -291 }, // top_baroness_chase_0007
    { 14, 1175, 299, 279, 290, 96, -288 }, // top_baroness_chase_0008
    { 14, 1175, 2, 279, 295, 99, -291 }, // top_baroness_head_toss_0001
    { 14, 897, 530, 263, 279, 96, -285 }, // top_baroness_head_toss_0002
    { 12, 705, 1775, 260, 270, 91, -286 }, // top_baroness_head_toss_0003
    { 14, 2, 1537, 244, 234, 91, -278 }, // top_baroness_head_toss_0004
    { 14, 491, 1568, 231, 231, 103, -271 }, // top_baroness_head_toss_0005
    { 5, 1858, 1775, 166, 231, 111, -278 }, // top_baroness_head_toss_0006
    { 12, 1357, 1578, 191, 288, 109, -337 }, // top_baroness_head_toss_0007
    { 3, 1856, 2, 181, 317, 92, -361 }, // top_baroness_head_toss_0008
    { 9, 749, 625, 200, 317, 76, -361 }, // top_baroness_head_toss_0009
    { 13, 1520, 1287, 231, 308, 46, -351 }, // top_baroness_head_toss_0010
    { 14, 1746, 758, 279, 264, -6, -303 }, // top_baroness_head_toss_0011
    { 12, 325, 1578, 259, 181, 17, -216 }, // top_baroness_head_toss_0012
    { 14, 854, 1080, 255, 188, 23, -218 }, // top_baroness_head_toss_0013
    { 14, 464, 1349, 233, 217, 47, -243 }, // top_baroness_head_toss_0014
    { 14, 248, 1817, 197, 225, 80, -246 }, // top_baroness_head_toss_0015
    { 14, 1150, 867, 211, 261, 71, -275 }, // top_baroness_head_toss_0016
    { 13, 1183, 2, 329, 277, 80, -282 }, // top_baroness_head_toss_0017
    { 13, 1271, 701, 312, 300, 84, -296 }, // top_baroness_head_toss_0018
    { 13, 1592, 1597, 304, 293, 84, -295 }, // top_baroness_head_toss_0019
    { 14, 882, 2, 291, 295, 91, -295 }, // top_baroness_head_toss_0020
    { 14, 1175, 299, 279, 290, 96, -288 }, // top_baroness_chase_0008
    { 14, 301, 542, 277, 290, 98, -289 }, // top_baroness_chase_0009
    { 14, 1429, 855, 268, 273, 92, -282 }, // top_baroness_chase_0010
    { 13, 1142, 362, 260, 337, 92, -278 }, // top_baroness_chase_0011
    { 14, 210, 1096, 249, 233, 89, -270 }, // top_baroness_chase_0012
    { 14, 2, 1773, 244, 223, 90, -267 }, // top_baroness_chase_0013
    { 14, 2, 1331, 249, 204, 86, -251 }, // top_baroness_chase_0014
    { 14, 248, 1578, 241, 237, 85, -286 }, // top_baroness_chase_0015
    { 14, 495, 1093, 253, 254, 91, -302 }, // top_baroness_chase_0016
    { 14, 897, 811, 251, 267, 102, -315 }, // top_baroness_chase_0017
    { 14, 1162, 591, 265, 274, 100, -315 }, // top_baroness_chase_0018
    { 14, 1687, 289, 291, 274, 100, -312 }, // top_baroness_chase_0019
    { 14, 580, 822, 272, 269, 100, -307 }, // top_baroness_chase_0020
    { 14, 1699, 1024, 273, 265, 101, -302 }, // top_baroness_chase_0021
    { 3, 1105, 1648, 141, 235, 102, 12 }, // castle_teeth_open_0001
    { 3, 1916, 569, 130, 241, 111, 4 }, // castle_teeth_open_0002
    { 2, 1866, 333, 126, 244, 118, 3 }, // castle_teeth_open_0003
    { 2, 1917, 1584, 123, 247, 116, 2 }, // castle_teeth_open_0004
    { 0, 1172, 533, 130, 249, 117, -1 }, // castle_teeth_open_0005
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 3, 1105, 1408, 132, 238, 118, 13 }, // castle_teeth_close_0001
    { 7, 1864, 232, 144, 228, 105, 23 }, // castle_teeth_close_0002
    { 9, 1890, 418, 154, 227, 96, 27 }, // castle_teeth_close_0003
    { 9, 1243, 598, 163, 225, 88, 30 }, // castle_teeth_close_0004
    { 7, 1864, 2, 170, 228, 85, 30 }, // castle_teeth_close_0005
    { 6, 2, 2, 661, 581, -141, -265 }, // castle_death_0013
    { 6, 2, 585, 653, 590, -141, -272 }, // castle_death_0014
    { 5, 647, 1234, 661, 588, -139, -271 }, // castle_death_0015
    { 6, 657, 1125, 648, 588, -136, -271 }, // castle_death_0016
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 6, 665, 531, 659, 592, -138, -276 }, // castle_death_0001
    { 5, 2, 2, 670, 579, -143, -262 }, // castle_death_0002
    { 5, 674, 2, 666, 563, -143, -245 }, // castle_death_0003
    { 4, 638, 2, 682, 550, -149, -234 }, // castle_death_0004
    { 4, 638, 2, 682, 550, -149, -234 }, // castle_death_0004
    { 4, 638, 554, 675, 546, -151, -226 }, // castle_death_0005
    { 4, 1322, 2, 677, 537, -149, -217 }, // castle_death_0006
    { 4, 2, 1120, 673, 536, -149, -216 }, // castle_death_0007
    { 5, 1342, 2, 666, 532, -150, -212 }, // castle_death_0008
    { 6, 665, 2, 661, 527, -151, -208 }, // castle_death_0009
    { 6, 665, 2, 661, 527, -151, -208 }, // castle_death_0009
    { 6, 665, 2, 661, 527, -151, -208 }, // castle_death_0009
    { 3, 1275, 1401, 695, 545, -180, -224 }, // castle_death_0010
    { 4, 1322, 541, 676, 577, -150, -236 }, // castle_death_0011
    { 5, 1327, 1203, 664, 570, -146, -252 }, // castle_death_0012
    { 12, 725, 2, 248, 405, -135, -224 }, // baroness_death_0001
    { 11, 1701, 1259, 242, 406, -116, -222 }, // baroness_death_0013
    { 11, 1163, 1621, 247, 409, -125, -222 }, // baroness_death_0014
    { 11, 1701, 1259, 242, 406, -116, -222 }, // baroness_death_0013
    { 12, 725, 2, 248, 405, -135, -224 }, // baroness_death_0001
    { 11, 1701, 1259, 242, 406, -116, -222 }, // baroness_death_0013
    { 11, 1163, 1621, 247, 409, -125, -222 }, // baroness_death_0014
    { 11, 1701, 1259, 242, 406, -116, -222 }, // baroness_death_0013
    { 12, 725, 2, 248, 405, -135, -224 }, // baroness_death_0001
    { 11, 1382, 789, 250, 415, -142, -221 }, // baroness_death_0002
    { 7, 1824, 610, 222, 401, -116, -206 }, // baroness_death_0003
    { 10, 773, 892, 221, 398, -110, -183 }, // baroness_death_0004
    { 11, 541, 432, 217, 389, -103, -168 }, // baroness_death_0005
    { 11, 541, 432, 217, 389, -103, -168 }, // baroness_death_0005
    { 12, 2, 1200, 222, 368, -99, -142 }, // baroness_death_0006
    { 9, 325, 1080, 218, 380, -98, -140 }, // baroness_death_0007
    { 11, 1479, 1259, 215, 357, -96, -140 }, // baroness_death_0008
    { 13, 946, 2, 235, 358, -112, -143 }, // baroness_death_0009
    { 13, 946, 2, 235, 358, -112, -143 }, // baroness_death_0009
    { 13, 946, 2, 235, 358, -112, -143 }, // baroness_death_0009
    { 13, 946, 2, 235, 358, -112, -143 }, // baroness_death_0009
    { 11, 1701, 1259, 242, 406, -116, -222 }, // baroness_death_0013
    { 11, 1163, 1621, 247, 409, -125, -222 }, // baroness_death_0014
    { 11, 1163, 1621, 247, 409, -125, -222 }, // baroness_death_0014
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 14, 1746, 565, 288, 191, 74, -143 }, // baroness_castle_idle_wall_0005
    { 14, 2, 755, 289, 211, 81, -148 }, // baroness_castle_idle_wall_0006
    { 13, 1514, 2, 321, 193, 64, -153 }, // baroness_castle_idle_wall_0007
    { 13, 1520, 1074, 309, 211, 77, -156 }, // baroness_castle_idle_wall_0008
    { 13, 1284, 1597, 306, 212, 58, -157 }, // baroness_castle_idle_wall_0009
    { 13, 1284, 1597, 306, 212, 58, -157 }, // baroness_castle_idle_wall_0009
    { 13, 1284, 1597, 306, 212, 58, -157 }, // baroness_castle_idle_wall_0009
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 14, 2, 575, 290, 178, 71, -139 }, // baroness_castle_idle_wall_0004
    { 12, 595, 1576, 380, 197, 139, 174 }, // castle_death_arm_fr_0001
    { 12, 595, 1576, 380, 197, 139, 174 }, // castle_death_arm_fr_0001
    { 12, 325, 1775, 378, 168, 144, 184 }, // castle_death_arm_fr_0002
    { 2, 1669, 767, 376, 193, 142, 157 }, // castle_death_arm_fr_0003
    { 7, 2, 1658, 548, 366, -22, -28 }, // castle_death_arm_fr_0004
    { 13, 970, 742, 299, 342, 242, -5 }, // castle_death_arm_fr_0005
    { 13, 647, 1186, 252, 356, 284, -17 }, // castle_death_arm_fr_0006
    { 8, 1643, 2, 342, 461, 188, -124 }, // castle_death_arm_fr_0007
    { 8, 1643, 2, 342, 461, 188, -124 }, // castle_death_arm_fr_0007
    { 0, 1807, 1593, 202, 350, 325, -12 }, // castle_death_arm_fr_0008
    { 10, 1832, 1586, 204, 343, 327, -5 }, // castle_death_arm_fr_0009
    { 1, 1794, 1160, 189, 333, 326, 4 }, // castle_death_arm_fr_0010
    { 1, 1794, 1160, 189, 333, 326, 4 }, // castle_death_arm_fr_0010
    { 11, 769, 861, 422, 402, 99, -46 }, // castle_death_arm_fr_0011
    { 3, 1105, 1948, 427, 95, 101, 261 }, // castle_death_arm_fr_0012
    { 11, 417, 1708, 409, 140, 113, 217 }, // castle_death_arm_fr_0013
    { 12, 975, 143, 398, 160, 130, 194 }, // castle_death_arm_fr_0014
    { 12, 975, 305, 394, 172, 136, 180 }, // castle_death_arm_fr_0015
    { 12, 921, 479, 391, 175, 140, 178 }, // castle_death_arm_fr_0016
    { 12, 1555, 1353, 383, 178, 142, 175 }, // castle_death_arm_fr_0017
    { 13, 1585, 763, 292, 309, -228, -54 }, // castle_death_arm_bk_0001
    { 13, 1585, 763, 292, 309, -228, -54 }, // castle_death_arm_bk_0001
    { 12, 318, 2, 405, 301, -348, -48 }, // castle_death_arm_bk_0002
    { 0, 1071, 1946, 453, 93, -333, 160 }, // castle_death_arm_bk_0003
    { 9, 2, 1917, 445, 116, -320, 139 }, // castle_death_arm_bk_0004
    { 9, 952, 398, 471, 198, -314, 56 }, // castle_death_arm_bk_0005
    { 11, 415, 1895, 410, 130, -312, 124 }, // castle_death_arm_bk_0006
    { 9, 1243, 843, 449, 137, -314, 119 }, // castle_death_arm_bk_0007
    { 9, 1243, 843, 449, 137, -314, 119 }, // castle_death_arm_bk_0007
    { 10, 1185, 447, 443, 138, -314, 121 }, // castle_death_arm_bk_0008
    { 10, 2, 1904, 436, 135, -314, 120 }, // castle_death_arm_bk_0009
    { 10, 864, 1904, 413, 140, -314, 118 }, // castle_death_arm_bk_0010
    { 10, 864, 1904, 413, 140, -314, 118 }, // castle_death_arm_bk_0010
    { 12, 975, 2, 403, 139, -309, 113 }, // castle_death_arm_bk_0011
    { 12, 1579, 1188, 387, 163, -314, 90 }, // castle_death_arm_bk_0012
    { 9, 1672, 1737, 364, 226, -314, 31 }, // castle_death_arm_bk_0013
    { 13, 647, 1544, 350, 279, -286, -25 }, // castle_death_arm_bk_0014
    { 14, 2, 2, 300, 303, -256, -46 }, // castle_death_arm_bk_0015
    { 14, 609, 2, 271, 303, -239, -51 }, // castle_death_arm_bk_0016
    { 13, 1585, 452, 307, 309, -234, -52 }, // castle_death_arm_bk_0017
    { 7, 1253, 2, 609, 606, -107, -253 }, // baroness_castle_easy_death_0001
    { 7, 638, 2, 613, 614, -109, -256 }, // baroness_castle_easy_death_0002
    { 6, 1326, 646, 623, 648, -108, -256 }, // baroness_castle_easy_death_0003
    { 14, 882, 299, 291, 229, 76, -170 }, // baroness_castle_easy_death_back_0001
    { 13, 988, 1857, 290, 184, 62, -149 }, // baroness_castle_easy_death_back_0002
    { 10, 2, 638, 294, 186, 70, -151 }, // baroness_castle_easy_death_back_0003
    { 13, 670, 379, 234, 361, 132, -128 }, // baroness_idle_0000
    { 13, 906, 379, 234, 361, 132, -254 }, // baroness_idle_0001
    { 13, 2, 381, 273, 377, 107, -334 }, // baroness_idle_0002
    { 9, 2, 1009, 321, 452, 75, -371 }, // baroness_idle_0003
    { 9, 1688, 1291, 322, 444, 88, -364 }, // baroness_idle_0004
    { 10, 1591, 2, 329, 443, 89, -363 }, // baroness_idle_0005
    { 10, 2, 837, 326, 442, 91, -361 }, // baroness_idle_0006
    { 10, 1284, 1464, 312, 437, 73, -353 }, // baroness_idle_0007
    { 11, 1730, 2, 285, 419, 89, -343 }, // baroness_idle_0008
    { 10, 757, 1334, 292, 438, 94, -356 }, // baroness_idle_0009
    { 9, 296, 1463, 275, 451, 108, -361 }, // baroness_idle_0010
    { 8, 1643, 465, 272, 449, 98, -359 }, // baroness_idle_0011
    { 10, 2, 1334, 285, 439, 94, -349 }, // baroness_idle_0012
    { 11, 2, 407, 291, 434, 88, -343 }, // baroness_idle_0013
    { 11, 832, 2, 291, 427, 89, -335 }, // baroness_idle_0014
    { 11, 1438, 2, 290, 424, 87, -334 }, // baroness_idle_0015
    { 11, 240, 843, 287, 431, 90, -339 }, // baroness_idle_0016
    { 11, 2, 1279, 284, 432, 92, -338 }, // baroness_idle_0017
    { 11, 240, 843, 287, 431, 90, -339 }, // baroness_idle_0016
    { 11, 1438, 2, 290, 424, 87, -334 }, // baroness_idle_0015
    { 10, 1750, 891, 276, 441, 109, -345 }, // baroness_phase2_0001
    { 9, 573, 1080, 279, 450, 108, -353 }, // baroness_phase2_0002
    { 9, 479, 625, 268, 453, 103, -353 }, // baroness_phase2_0003
    { 9, 1096, 1502, 266, 446, 104, -350 }, // baroness_phase2_0004
    { 9, 573, 1532, 266, 448, 100, -350 }, // baroness_phase2_0005
    { 9, 1694, 843, 267, 446, 101, -348 }, // baroness_phase2_0006
    { 9, 1140, 1054, 265, 446, 100, -349 }, // baroness_phase2_0007
    { 7, 1768, 1134, 264, 486, 102, -387 }, // baroness_phase2_0008
    { 10, 306, 391, 262, 444, 103, -348 }, // baroness_phase2_0009
    { 9, 841, 1532, 253, 447, 117, -349 }, // baroness_phase2_0010
    { 10, 895, 2, 288, 444, 86, -349 }, // baroness_phase2_0011
    { 10, 1185, 2, 404, 443, -5, -346 }, // baroness_phase2_0012
    { 10, 570, 448, 429, 442, -19, -347 }, // baroness_phase2_0013
    { 10, 1001, 587, 441, 435, -29, -341 }, // baroness_phase2_0014
    { 9, 1425, 418, 463, 423, -39, -329 }, // baroness_phase2_0015
    { 9, 1425, 418, 463, 423, -39, -329 }, // baroness_phase2_0015
    { 9, 1425, 418, 463, 423, -39, -329 }, // baroness_phase2_0015
    { 5, 1102, 1824, 181, 214, 99, -344 }, // baroness_phase2_cane_death_0010
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 3, 2, 1408, 719, 616, -199, -254 }, // baroness_castle_phase2_0001
    { 10, 1630, 447, 403, 442, -11, -349 }, // baroness_phase2_0016
    { 2, 2, 962, 1019, 639, -495, -234 }, // baroness_castle_phase2_0002
    { 9, 1407, 982, 279, 445, 67, -349 }, // baroness_phase2_0017
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 2, 1023, 962, 969, 620, -444, -239 }, // baroness_castle_phase2_0003
    { 2, 1023, 962, 969, 620, -444, -239 }, // baroness_castle_phase2_0003
    { 7, 2, 2, 634, 615, -97, -237 }, // baroness_castle_phase2_0004
    { 6, 1307, 1296, 623, 639, -95, -233 }, // baroness_castle_phase2_0005
    { 6, 1307, 1296, 623, 639, -95, -233 }, // baroness_castle_phase2_0005
    { 7, 2, 2, 634, 615, -97, -237 }, // baroness_castle_phase2_0004
    { 1, 1794, 718, 226, 440, 108, -342 }, // baroness_phase2_0018
    { 1, 1794, 718, 226, 440, 108, -342 }, // baroness_phase2_0018
    { 10, 1598, 1586, 232, 436, 104, -338 }, // baroness_phase2_0019
    { 10, 1051, 1024, 238, 438, 104, -340 }, // baroness_phase2_0020
    { 10, 1051, 1024, 238, 438, 104, -340 }, // baroness_phase2_0020
    { 10, 1598, 1586, 232, 436, 104, -338 }, // baroness_phase2_0019
    { 14, 2, 968, 206, 257, 121, -342 }, // top_baroness_phase2_0018
    { 14, 2, 968, 206, 257, 121, -342 }, // top_baroness_phase2_0018
    { 14, 293, 834, 200, 260, 114, -337 }, // top_baroness_phase2_0019
    { 14, 253, 1331, 209, 245, 107, -340 }, // top_baroness_phase2_0020
    { 14, 253, 1331, 209, 245, 107, -340 }, // top_baroness_phase2_0020
    { 14, 293, 834, 200, 260, 114, -337 }, // top_baroness_phase2_0019
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 6, 2, 1177, 640, 634, -99, -236 }, // baroness_castle_phase2_0006
    { 11, 295, 407, 244, 431, 98, -332 }, // baroness_phase2_0021
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 4, 2, 2, 634, 694, -97, -283 }, // baroness_castle_phase2_0007
    { 2, 1130, 2, 734, 763, -196, -353 }, // baroness_castle_phase2_0008
    { 4, 2, 2, 634, 694, -97, -283 }, // baroness_castle_phase2_0007
    { 2, 1130, 2, 734, 763, -196, -353 }, // baroness_castle_phase2_0008
    { 3, 1275, 670, 639, 729, -100, -323 }, // baroness_castle_phase2_0009
    { 2, 1130, 2, 734, 763, -196, -353 }, // baroness_castle_phase2_0008
    { 3, 1275, 670, 639, 729, -100, -323 }, // baroness_castle_phase2_0009
    { 3, 2, 638, 635, 748, -99, -322 }, // baroness_castle_phase2_0010
    { 3, 639, 670, 634, 736, -100, -326 }, // baroness_castle_phase2_0011
    { 3, 2, 638, 635, 748, -99, -322 }, // baroness_castle_phase2_0010
    { 3, 639, 670, 634, 736, -100, -326 }, // baroness_castle_phase2_0011
    { 3, 2, 638, 635, 748, -99, -322 }, // baroness_castle_phase2_0010
    { 3, 2, 638, 635, 748, -99, -322 }, // baroness_castle_phase2_0010
    { 11, 1803, 423, 243, 418, 105, -320 }, // baroness_phase2_0022
    { 7, 1768, 1622, 248, 424, 106, -328 }, // baroness_phase2_0023
    { 11, 529, 840, 238, 430, 115, -333 }, // baroness_phase2_0024
    { 11, 2, 843, 236, 434, 114, -341 }, // baroness_phase2_0025
    { 10, 1051, 1464, 231, 438, 121, -343 }, // baroness_phase2_0026
    { 10, 1051, 1464, 231, 438, 121, -343 }, // baroness_phase2_0026
    { 10, 289, 1334, 232, 439, 119, -343 }, // baroness_phase2_0027
    { 10, 289, 1334, 232, 439, 119, -343 }, // baroness_phase2_0027
    { 10, 523, 1334, 232, 439, 120, -344 }, // baroness_phase2_0028
    { 10, 523, 1334, 232, 439, 120, -344 }, // baroness_phase2_0028
    { 10, 1051, 1464, 231, 438, 121, -343 }, // baroness_phase2_0026
    { 10, 1051, 1464, 231, 438, 121, -343 }, // baroness_phase2_0026
    { 10, 289, 1334, 232, 439, 119, -343 }, // baroness_phase2_0027
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 1, 1143, 2, 787, 714, -250, -327 }, // baroness_castle_phase2_0012
    { 11, 541, 2, 289, 428, 99, -339 }, // baroness_phase2_0029
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 3, 639, 670, 634, 736, -100, -326 }, // baroness_castle_phase2_0011
    { 1, 1143, 2, 787, 714, -250, -327 }, // baroness_castle_phase2_0012
    { 3, 639, 670, 634, 736, -100, -326 }, // baroness_castle_phase2_0011
    { 1, 1131, 718, 661, 777, -127, -372 }, // baroness_castle_phase2_0013
    { 4, 677, 1120, 672, 637, -144, -320 }, // baroness_castle_phase2_0014
    { 3, 2, 2, 928, 634, -396, -319 }, // baroness_castle_phase2_0015
    { 4, 1351, 1120, 671, 643, -140, -320 }, // baroness_castle_phase2_0016
    { 6, 1328, 2, 660, 642, -135, -325 }, // baroness_castle_phase2_0017
    { 0, 1339, 2, 687, 804, -130, -344 }, // baroness_castle_phase2_0018
    { 5, 674, 567, 651, 665, -131, -352 }, // baroness_castle_phase2_0019
    { 5, 1342, 536, 664, 665, -127, -348 }, // baroness_castle_phase2_0020
    { 3, 932, 2, 922, 666, -392, -349 }, // baroness_castle_phase2_0021
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 14, 1456, 262, 229, 292, -232, -46 }, // castle_phase2_arm_bk_0014
    { 10, 440, 1775, 422, 265, -332, 3 }, // castle_phase2_arm_bk_0015
    { 1, 730, 1622, 702, 398, -425, -120 }, // castle_phase2_arm_bk_0016
    { 1, 2, 1622, 726, 362, -484, -58 }, // castle_phase2_arm_bk_0017
    { 4, 1198, 1765, 563, 261, -502, 51 }, // castle_phase2_arm_bk_0018
    { 2, 1283, 1584, 632, 241, -556, 74 }, // castle_phase2_arm_bk_0019
    { 5, 2, 1250, 547, 656, -483, -342 }, // castle_phase2_arm_bk_0020
    { 8, 1099, 2, 542, 485, -480, -186 }, // castle_phase2_arm_bk_0021
    { 2, 1130, 767, 537, 167, -478, 131 }, // castle_phase2_arm_bk_0022
    { 7, 552, 1690, 532, 229, -471, 68 }, // castle_phase2_arm_bk_0023
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 2, 1866, 2, 164, 329, 376, -26 }, // castle_phase2_arm_fr_0014
    { 12, 1555, 1533, 380, 346, 160, -10 }, // castle_phase2_arm_fr_0015
    { 8, 1550, 1690, 491, 335, 57, 20 }, // castle_phase2_arm_fr_0016
    { 1, 1434, 1699, 597, 329, -51, 50 }, // castle_phase2_arm_fr_0017
    { 4, 2, 1658, 614, 340, -69, 67 }, // castle_phase2_arm_fr_0018
    { 4, 2, 698, 629, 312, -91, 87 }, // castle_phase2_arm_fr_0019
    { 2, 2, 1803, 641, 231, -100, 152 }, // castle_phase2_arm_fr_0021
    { 2, 645, 1803, 636, 194, -100, 193 }, // castle_phase2_arm_fr_0022
    { 2, 1283, 1827, 631, 194, -94, 192 }, // castle_phase2_arm_fr_0023
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 11, 1634, 843, 361, 414, 37, -329 }, // baroness_phase2_0030
    { 11, 2, 2, 435, 403, -32, -320 }, // baroness_phase2_0031
    { 8, 2, 1598, 516, 400, -112, -316 }, // baroness_phase2_0032
    { 8, 2, 1598, 516, 400, -112, -316 }, // baroness_phase2_0032
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 8, 554, 478, 527, 393, -123, -310 }, // baroness_phase2_0034
    { 8, 554, 478, 527, 393, -123, -310 }, // baroness_phase2_0034
    { 8, 531, 873, 523, 392, -121, -311 }, // baroness_phase2_0035
    { 8, 531, 873, 523, 392, -121, -311 }, // baroness_phase2_0035
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 8, 554, 478, 527, 393, -123, -310 }, // baroness_phase2_0034
    { 8, 554, 478, 527, 393, -123, -310 }, // baroness_phase2_0034
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 7, 1130, 1653, 538, 393, -135, -311 }, // baroness_phase2_0033
    { 13, 606, 938, 362, 246, 37, -329 }, // top_baroness_phase2_0030
    { 10, 1598, 1334, 437, 250, -33, -320 }, // top_baroness_phase2_0031
    { 8, 2, 1355, 517, 241, -112, -316 }, // top_baroness_phase2_0032
    { 8, 2, 1355, 517, 241, -112, -316 }, // top_baroness_phase2_0032
    { 6, 644, 1715, 538, 251, -134, -311 }, // top_baroness_phase2_0033
    { 6, 644, 1715, 538, 251, -134, -311 }, // top_baroness_phase2_0033
    { 8, 2, 527, 527, 239, -123, -310 }, // top_baroness_phase2_0034
    { 8, 2, 527, 527, 239, -123, -310 }, // top_baroness_phase2_0034
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 6, 644, 1715, 538, 251, -134, -311 }, // top_baroness_phase2_0033
    { 6, 644, 1715, 538, 251, -134, -311 }, // top_baroness_phase2_0033
    { 8, 2, 527, 527, 239, -123, -310 }, // top_baroness_phase2_0034
    { 8, 2, 527, 527, 239, -123, -310 }, // top_baroness_phase2_0034
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 8, 1083, 489, 525, 224, -121, -311 }, // top_baroness_phase2_0035
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 1284, 1811, 303, 164, 64, -140 }, // baroness_castle_idle_wall_0003
    { 13, 1203, 1340, 306, 191, 68, -137 }, // baroness_castle_idle_wall_0001
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 13, 318, 938, 285, 164, 72, -138 }, // baroness_castle_idle_wall_0002
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 5, 2, 583, 643, 665, -128, -348 }, // baroness_castle_phase2_0022
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 11, 2, 1895, 411, 139, -352, 129 }, // castle_phase2_arm_bk_0024
    { 12, 1357, 1881, 348, 163, -274, 86 }, // castle_phase2_arm_bk_0025
    { 13, 670, 742, 291, 191, -219, 52 }, // castle_phase2_arm_bk_0026
    { 14, 609, 307, 265, 210, -190, 34 }, // castle_phase2_arm_bk_0027
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1083, 715, 525, 199, 12, 191 }, // castle_phase2_arm_fr_0024
    { 8, 1550, 1105, 496, 196, 21, 179 }, // castle_phase2_arm_fr_0025
    { 9, 1028, 2, 511, 194, 20, 181 }, // castle_phase2_arm_fr_0026
    { 8, 521, 1355, 514, 194, 21, 180 }, // castle_phase2_arm_fr_0027
    { 2, 2, 2, 1126, 958, -563, -479 }, // baroness_phase2_0036
    { 10, 449, 2, 444, 387, -47, -303 }, // baroness_phase2_0037
    { 12, 1238, 800, 339, 388, 56, -299 }, // baroness_phase2_0038
    { 12, 921, 656, 315, 389, 88, -299 }, // baroness_phase2_0039
    { 12, 590, 803, 312, 389, 101, -298 }, // baroness_phase2_0040
    { 1, 2, 662, 1127, 958, -563, -479 }, // top_baroness_phase2_0036
    { 10, 2, 2, 445, 188, -48, -303 }, // top_baroness_phase2_0037
    { 12, 1707, 1881, 339, 162, 56, -299 }, // top_baroness_phase2_0038
    { 13, 1203, 1086, 315, 252, 88, -299 }, // top_baroness_phase2_0039
    { 13, 1585, 197, 312, 253, 101, -298 }, // top_baroness_phase2_0040
    { 3, 842, 1975, 104, 64, -34, -63 }, // cupcake_splash_b_0001
    { 10, 239, 1775, 166, 127, -72, -110 }, // cupcake_splash_b_0002
    { 11, 1193, 1047, 176, 153, -78, -137 }, // cupcake_splash_b_0003
    { 14, 1095, 1662, 186, 170, -85, -151 }, // cupcake_splash_b_0004
    { 14, 1334, 1130, 194, 182, -88, -165 }, // cupcake_splash_b_0005
    { 14, 1133, 1291, 199, 195, -90, -176 }, // cupcake_splash_b_0006
    { 14, 928, 1291, 203, 200, -96, -183 }, // cupcake_splash_b_0007
    { 13, 1831, 1074, 207, 203, -96, -188 }, // cupcake_splash_b_0008
    { 14, 895, 1704, 198, 203, -100, -191 }, // cupcake_splash_b_0009
    { 0, 1526, 1997, 152, 42, -54, -30 }, // cupcake_splash_b_0010
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 3, 723, 1975, 117, 62, -46, -59 }, // cupcake_splash_c_0001
    { 3, 1534, 1948, 160, 95, -69, -76 }, // cupcake_splash_c_0002
    { 7, 1864, 462, 173, 126, -76, -106 }, // cupcake_splash_c_0003
    { 13, 1836, 1892, 192, 151, -86, -132 }, // cupcake_splash_c_0004
    { 14, 943, 1493, 203, 167, -92, -147 }, // cupcake_splash_c_0005
    { 13, 1837, 2, 209, 169, -97, -150 }, // cupcake_splash_c_0006
    { 14, 699, 1349, 227, 174, -104, -157 }, // cupcake_splash_c_0007
    { 14, 674, 1801, 219, 174, -100, -161 }, // cupcake_splash_c_0008
    { 14, 447, 1817, 225, 177, -102, -164 }, // cupcake_splash_c_0009
    { 9, 1890, 647, 154, 175, -84, -166 }, // cupcake_splash_c_0010
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 1, 1932, 506, 90, 191, -59, -69 }, // death_gumball_body_run_0001
    { 3, 1916, 1185, 84, 180, -58, -61 }, // death_gumball_body_run_0002
    { 2, 1916, 1833, 94, 188, -57, -68 }, // death_gumball_body_run_0003
    { 5, 551, 1613, 86, 178, -58, -57 }, // death_gumball_body_run_0004
    { 1, 1932, 312, 83, 192, -54, -71 }, // death_gumball_body_run_0005
    { 3, 1916, 812, 77, 188, -50, -70 }, // death_gumball_body_run_0006
    { 6, 1951, 825, 78, 175, -47, -55 }, // death_gumball_body_run_0007
    { 6, 1951, 1179, 78, 173, -49, -55 }, // death_gumball_body_run_0008
    { 6, 1951, 1002, 75, 175, -48, -59 }, // death_gumball_body_run_0009
    { 6, 1932, 1354, 78, 170, -49, -52 }, // death_gumball_body_run_0010
    { 6, 545, 1813, 79, 170, -50, -54 }, // death_gumball_body_run_0011
    { 3, 1972, 1727, 67, 177, -34, -54 }, // death_gumball_body_turn_0001
    { 6, 1951, 646, 65, 177, -32, -52 }, // death_gumball_body_turn_0002
    { 5, 551, 1250, 78, 180, -43, -52 }, // death_gumball_body_turn_0003
    { 3, 1972, 1548, 69, 177, -30, -50 }, // death_gumball_body_turn_0004
    { 1, 1932, 2, 71, 308, -33, -180 }, // death_gumball_body_turn_0005
    { 0, 1978, 808, 68, 177, -27, -50 }, // death_gumball_body_turn_0006
    { 3, 1972, 1367, 69, 179, -24, -52 }, // death_gumball_body_turn_0007
    { 5, 551, 1432, 75, 179, -28, -54 }, // death_gumball_body_turn_0008
    { 3, 1972, 1002, 74, 181, -19, -57 }, // death_gumball_body_turn_0009
    { 8, 525, 1267, 74, 64, -59, -99 }, // peppermint_shine_0001
    { 6, 965, 1968, 77, 64, -61, -100 }, // peppermint_shine_0002
    { 6, 886, 1968, 77, 66, -59, -100 }, // peppermint_shine_0003
    { 0, 1144, 1462, 191, 22, -100, 91 }, // peppermint_shadow_0001
    { 0, 1337, 1462, 188, 22, -98, 91 }, // peppermint_shadow_0002
    { 0, 1527, 1462, 187, 22, -98, 92 }, // peppermint_shadow_0003
    { 12, 977, 1578, 378, 323, -199, -173 }, // waffle_explodeFX_0001
    { 11, 1382, 428, 419, 359, -201, -185 }, // waffle_explodeFX_0002
    { 8, 1037, 1267, 511, 436, -262, -232 }, // waffle_explodeFX_0003
    { 8, 554, 2, 543, 474, -279, -259 }, // waffle_explodeFX_0004
    { 7, 2, 619, 566, 499, -283, -278 }, // waffle_explodeFX_0005
    { 7, 1206, 1134, 560, 517, -284, -288 }, // waffle_explodeFX_0006
    { 8, 2, 2, 550, 523, -275, -298 }, // waffle_explodeFX_0007
    { 7, 569, 1151, 559, 537, -285, -302 }, // waffle_explodeFX_0008
    { 7, 2, 1120, 565, 536, -285, -303 }, // waffle_explodeFX_0009
    { 7, 638, 618, 566, 531, -287, -306 }, // waffle_explodeFX_0010
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 9, 2, 337, 475, 444, -235, -229 }, // waffle_explodeFX_0012
    { 7, 1253, 610, 569, 522, -288, -306 }, // waffle_explodeFX_0011
    { 7, 638, 618, 566, 531, -287, -306 }, // waffle_explodeFX_0010
    { 7, 2, 1120, 565, 536, -285, -303 }, // waffle_explodeFX_0009
    { 7, 569, 1151, 559, 537, -285, -302 }, // waffle_explodeFX_0008
    { 8, 2, 2, 550, 523, -275, -298 }, // waffle_explodeFX_0007
    { 7, 1206, 1134, 560, 517, -284, -288 }, // waffle_explodeFX_0006
    { 7, 2, 619, 566, 499, -283, -278 }, // waffle_explodeFX_0005
    { 8, 554, 2, 543, 474, -279, -259 }, // waffle_explodeFX_0004
    { 8, 1037, 1267, 511, 436, -262, -232 }, // waffle_explodeFX_0003
    { 11, 1382, 428, 419, 359, -201, -185 }, // waffle_explodeFX_0002
    { 12, 977, 1578, 378, 323, -199, -173 }, // waffle_explodeFX_0001
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 2, 1866, 579, 164, 184, -75, -89 }, // jawbreak_0001
    { 14, 1283, 1488, 182, 183, -92, -89 }, // jawbreak_turn_0001
    { 14, 1282, 1834, 185, 181, -97, -88 }, // jawbreak_turn_0002
    { 14, 1095, 1834, 185, 182, -98, -91 }, // jawbreak_turn_0003
    { 10, 1444, 587, 184, 181, -98, -89 }, // jawbreak_turn_0004
    { 14, 1095, 1834, 185, 182, -98, -91 }, // jawbreak_turn_0003
    { 14, 1282, 1834, 185, 181, -97, -88 }, // jawbreak_turn_0002
    { 14, 1283, 1488, 182, 183, -92, -89 }, // jawbreak_turn_0001
    { 13, 1879, 763, 162, 181, -74, -87 }, // jawbreak_0002
    { 2, 1866, 579, 164, 184, -75, -89 }, // jawbreak_0001
    { 8, 1576, 1041, 65, 62, -6, -196 }, // gumball_lid_closed_0005
    { 3, 1105, 1885, 67, 61, -5, -197 }, // gumball_lid_closed_0006
    { 7, 1893, 1013, 74, 65, -14, -193 }, // gumball_lid_trans_open_0001
    { 6, 1639, 1937, 91, 82, -11, -208 }, // gumball_lid_trans_open_0002
    { 7, 570, 712, 65, 89, 19, -213 }, // gumball_lid_trans_open_0003
    { 6, 1560, 1937, 77, 93, 3, -212 }, // gumball_lid_trans_close_0001
    { 7, 1130, 1469, 69, 83, -8, -205 }, // gumball_lid_trans_close_0002
    { 1, 2, 1986, 75, 52, -19, -178 }, // gumball_lid_trans_close_0003
    { 0, 1172, 784, 164, 17, -83, 190 }, // gumball_legs_shadow_0005
    { 0, 1716, 1462, 181, 14, -102, 192 }, // gumball_legs_shadow_0006
    { 0, 2, 2020, 179, 18, -97, 189 }, // gumball_legs_shadow_0007
    { 0, 357, 2020, 161, 15, -89, 188 }, // gumball_legs_shadow_0008
    { 0, 520, 2020, 157, 14, -85, 189 }, // gumball_legs_shadow_0009
    { 0, 183, 2020, 172, 13, -93, 193 }, // gumball_legs_shadow_0010
    { 0, 679, 2020, 134, 18, -61, 192 }, // gumball_legs_shadow_0011
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1833, 1245, 49, 56, -24, 0 }, // waffle_death_a_0012
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 6, 1932, 1526, 114, 153, -54, -55 }, // waffle_death_a_0001
    { 6, 1184, 1715, 115, 144, -57, -47 }, // waffle_death_a_0002
    { 6, 1932, 1681, 114, 132, -56, -40 }, // waffle_death_a_0003
    { 4, 115, 1012, 110, 104, -55, -29 }, // waffle_death_a_0004
    { 4, 2, 1012, 111, 86, -55, -16 }, // waffle_death_a_0005
    { 6, 1356, 1937, 100, 83, -48, -16 }, // waffle_death_a_0006
    { 4, 447, 1012, 106, 90, -53, -20 }, // waffle_death_a_0007
    { 6, 727, 1968, 83, 75, -42, -10 }, // waffle_death_a_0008
    { 6, 727, 1968, 83, 75, -42, -10 }, // waffle_death_a_0008
    { 8, 859, 1267, 66, 67, -32, -4 }, // waffle_death_a_0009
    { 1, 1985, 1436, 54, 59, -27, -1 }, // waffle_death_a_0010
    { 1, 500, 1986, 55, 56, -29, 0 }, // waffle_death_a_0011
    { 0, 1833, 1245, 49, 56, -24, 0 }, // waffle_death_a_0012
    { 3, 1856, 321, 188, 246, -86, -108 }, // waffle_death_a_0013
    { 4, 1763, 1765, 249, 280, -117, -118 }, // waffle_death_a_0014
    { 13, 1753, 1287, 265, 304, -129, -129 }, // waffle_death_a_0015
    { 13, 999, 1534, 283, 321, -142, -138 }, // waffle_death_a_0016
    { 14, 304, 283, 303, 257, -161, -146 }, // waffle_death_a_0017
    { 13, 1404, 458, 172, 173, -83, -54 }, // waffle_death_a_0018
    { 13, 1404, 281, 179, 175, -84, -55 }, // waffle_death_a_0019
    { 11, 1193, 854, 186, 191, -87, -61 }, // waffle_death_a_0020
    { 1, 368, 1986, 65, 54, -158, -20 }, // baroness_candy_platform_left_flappers_fast_0002
    { 1, 615, 1986, 49, 55, -143, -13 }, // baroness_candy_platform_left_flappers_fast_0006
    { 1, 557, 1986, 56, 53, -146, -15 }, // baroness_candy_platform_left_flappers_fast_0003
    { 8, 927, 1267, 63, 63, -155, -48 }, // baroness_candy_platform_left_flappers_fast_0004
    { 1, 435, 1986, 63, 54, -153, -40 }, // baroness_candy_platform_left_flappers_fast_0005
    { 1, 228, 1986, 70, 50, 84, -20 }, // baroness_candy_platform_right_flappers_fast_0002
    { 0, 1680, 1997, 64, 49, 84, -11 }, // baroness_candy_platform_right_flappers_fast_0006
    { 1, 154, 1986, 72, 50, 82, -17 }, // baroness_candy_platform_right_flappers_fast_0003
    { 1, 79, 1986, 73, 54, 83, -44 }, // baroness_candy_platform_right_flappers_fast_0004
    { 1, 300, 1986, 66, 53, 85, -41 }, // baroness_candy_platform_right_flappers_fast_0005
    { 0, 1291, 467, 41, 19, 9, -3 }, // baroness_candy_platform_sweat_0001
    { 0, 815, 2020, 44, 26, 10, -4 }, // baroness_candy_platform_sweat_0002
    { 0, 1998, 987, 48, 28, 9, -4 }, // baroness_candy_platform_sweat_0003
    { 0, 1291, 436, 45, 29, 12, -3 }, // baroness_candy_platform_sweat_0004
    { 0, 1899, 1453, 49, 29, 13, -2 }, // baroness_candy_platform_sweat_0005
    { 0, 1833, 1303, 50, 29, 11, 1 }, // baroness_candy_platform_sweat_0006
    { 0, 1304, 488, 33, 23, 36, 12 }, // baroness_candy_platform_sweat_0007
    { 0, 1950, 1453, 36, 27, 45, 18 }, // baroness_candy_platform_sweat_0008
    { 0, 861, 2020, 38, 20, 47, 29 }, // baroness_candy_platform_sweat_0009
    { 0, 1884, 1245, 1, 1, 0, 0 }, // Empty
    { 7, 1130, 1265, 68, 111, -90, -29 }, // jellybean_jump_0001
    { 1, 1985, 1160, 60, 105, -89, -43 }, // jellybean_jump_0002
    { 0, 1974, 1945, 70, 100, -93, -51 }, // jellybean_jump_0003
    { 7, 1130, 1378, 68, 89, -91, -49 }, // jellybean_jump_0004
    { 7, 570, 803, 65, 86, -89, -50 }, // jellybean_jump_0005
    { 6, 1044, 1968, 68, 75, -87, -45 }, // jellybean_jump_0006
    { 7, 570, 891, 66, 75, -87, -46 }, // jellybean_jump_0007
    { 7, 570, 968, 66, 75, -86, -46 }, // jellybean_jump_0008
    { 7, 570, 1045, 66, 75, -85, -45 }, // jellybean_jump_0009
    { 7, 1670, 1960, 66, 74, -85, -45 }, // jellybean_jump_0010
    { 7, 1670, 1730, 66, 75, -86, -44 }, // jellybean_jump_0011
    { 7, 1670, 1960, 66, 74, -85, -45 }, // jellybean_jump_0010
    { 7, 570, 1045, 66, 75, -85, -45 }, // jellybean_jump_0009
    { 7, 570, 968, 66, 75, -86, -46 }, // jellybean_jump_0008
    { 7, 570, 619, 66, 91, -86, -44 }, // jellybean_land_0001
    { 3, 1972, 1906, 69, 114, -86, -29 }, // jellybean_land_0002
    { 2, 1218, 1584, 63, 143, -82, -59 }, // jellybean_land_0003
    { 6, 1932, 1931, 73, 113, -84, -28 }, // jellybean_land_0004
    { 1, 1985, 1267, 57, 83, -83, 0 }, // jellybean_jump_antic_0001
    { 1, 1985, 1352, 57, 82, -77, 4 }, // jellybean_jump_antic_0002
    { 3, 1856, 569, 58, 75, -75, 8 }, // jellybean_jump_antic_0003
    { 8, 601, 1267, 60, 74, -75, 9 }, // jellybean_jump_antic_0004
    { 8, 796, 1267, 61, 68, -75, 15 }, // jellybean_jump_antic_0006
    { 6, 812, 1968, 72, 78, -81, 6 }, // jellybean_jump_antic_0007
    { 3, 1696, 1948, 115, 84, -63, -5 }, // jellybean_death_a_0001
    { 6, 1458, 1937, 100, 81, -32, -23 }, // jellybean_death_a_0002
    { 4, 338, 1012, 107, 78, -19, -36 }, // jellybean_death_a_0003
    { 6, 626, 1968, 99, 69, -5, -46 }, // jellybean_death_a_0004
    { 7, 1824, 1013, 67, 113, -91, -31 }, // pink_jellybean_jump_0001
    { 1, 1369, 1497, 62, 105, -90, -44 }, // pink_jellybean_jump_0002
    { 4, 555, 1012, 69, 100, -94, -51 }, // pink_jellybean_jump_0003
    { 6, 1802, 1937, 67, 91, -92, -52 }, // pink_jellybean_jump_0004
    { 7, 1130, 1554, 68, 83, -90, -48 }, // pink_jellybean_jump_0005
    { 6, 1114, 1968, 67, 75, -88, -45 }, // pink_jellybean_jump_0006
    { 8, 663, 1267, 66, 73, -86, -44 }, // pink_jellybean_jump_0007
    { 7, 1670, 1807, 63, 75, -85, -46 }, // pink_jellybean_jump_0008
    { 7, 1670, 1653, 67, 75, -86, -45 }, // pink_jellybean_jump_0009
    { 7, 1969, 1013, 65, 74, -86, -45 }, // pink_jellybean_jump_0010
    { 7, 1670, 1884, 67, 74, -86, -44 }, // pink_jellybean_jump_0011
    { 7, 1969, 1013, 65, 74, -86, -45 }, // pink_jellybean_jump_0010
    { 7, 1670, 1653, 67, 75, -86, -45 }, // pink_jellybean_jump_0009
    { 7, 1670, 1807, 63, 75, -85, -46 }, // pink_jellybean_jump_0008
    { 6, 1732, 1937, 68, 91, -87, -44 }, // pink_jellybean_land_0001
    { 6, 1932, 1815, 69, 114, -85, -29 }, // pink_jellybean_land_0002
    { 6, 1184, 1861, 65, 142, -83, -58 }, // pink_jellybean_land_0003
    { 7, 1130, 1151, 74, 112, -85, -28 }, // pink_jellybean_land_0004
    { 0, 1988, 1453, 57, 85, -82, -2 }, // pink_jellybean_jump_antic_0001
    { 6, 1871, 1937, 59, 79, -78, 4 }, // pink_jellybean_jump_antic_0002
    { 4, 618, 1658, 57, 74, -76, 9 }, // pink_jellybean_jump_antic_0003
    { 8, 1987, 2, 59, 74, -76, 9 }, // pink_jellybean_jump_antic_0004
    { 2, 1218, 1729, 63, 69, -77, 15 }, // pink_jellybean_jump_antic_0005
    { 8, 731, 1267, 63, 68, -77, 15 }, // pink_jellybean_jump_antic_0006
    { 7, 1039, 1921, 69, 81, -80, 6 }, // pink_jellybean_jump_antic_0007
    { 3, 1813, 1948, 115, 84, -62, -5 }, // pink_jellybean_death_a_0001
    { 6, 1251, 1937, 103, 81, -33, -23 }, // pink_jellybean_death_a_0002
    { 4, 227, 1012, 109, 75, -20, -36 }, // pink_jellybean_death_a_0003
    { 3, 948, 1975, 103, 69, -8, -46 }, // pink_jellybean_death_a_0004
    { 13, 647, 1825, 339, 184, -171, -92 }, // baroness_cloud_1
    { 9, 479, 393, 471, 230, -236, -115 }, // baroness_cloud_2
    { 11, 2, 1713, 413, 180, -207, -90 }, // baroness_cloud_3
    { 10, 330, 1110, 432, 212, -216, -106 }, // baroness_cloud_4
    { 5, 1310, 1775, 546, 241, -274, -121 }, // baroness_cloud_5
    { 13, 277, 381, 376, 186, -188, -93 }, // baroness_low_cloud
    { 13, 1589, 1892, 245, 146, -123, -73 }, // baroness_mid_cloud
    { 6, 2, 1813, 541, 212, -271, -213 }, // baroness_fg_1
    { 0, 1071, 1593, 734, 351, -367, -352 }, // baroness_fg_2
    { 1, 1434, 1497, 611, 200, -306, -201 }, // baroness_fg_3
    { 0, 1144, 987, 741, 256, -371, -257 }, // baroness_fg_4
    { 3, 723, 1408, 380, 565, -190, -566 }, // baroness_fg_lantern
    { 0, 2, 219, 1335, 215, -668, -108 }, // baroness_main_ground
    { 2, 2, 1603, 681, 198, -341, -99 }, // baroness_floor_fix
    { 10, 2, 1775, 235, 110, -118, -10 }, // baroness_floor_fix_2
    { 0, 1172, 808, 804, 177, -402, -89 }, // baroness_fence_border
    { 0, 1833, 1349, 176, 102, -88, -51 }, // baroness_fence_extra
    { 0, 1887, 987, 109, 360, 390, -96 }, // baroness_chase_missing_wall_fix
    { 14, 724, 1525, 217, 177, -109, -89 }, // baroness_gondola_wing_1
    { 1, 1131, 1497, 236, 102, -118, -51 }, // baroness_gondola_wing_2
};
}
