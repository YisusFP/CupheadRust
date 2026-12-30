#pragma once
#include "atlas_types.h"

const int CARROT_ATLAS_PAGES = 11;

enum CarrotAnim {
    CARROT_IDLE = 0,
    CARROT_SHOOT = 1,
    CARROT_BOMB = 2,
    CARROT_RING = 3,
    CARROT_INTRO = 4,
    CARROT_DEATH = 5,
    CARROT_BOMB_DEATH = 6,
    CARROT_ATTACK_START = 7,
    CARROT_ATTACK_END = 8,
    CARROT_SPARK = 9,
    CARROT_BG = 10,
    CARROT_DIRT_SHAKE = 11,
    CARROT_DIRT_FRONT = 12,
    CARROT_DIRT_BACK = 13,
    CARROT_RING_DIE = 14,
    CARROT_BOMB_DEATH_B = 15,
    CARROT_ANIM_COUNT = 16
};

static const SpriteAnimDef CARROT_ANIMS[CARROT_ANIM_COUNT] = {
    {   0,  8, 12.0f, true  }, // CARROT_IDLE
    {   8,  6, 14.0f, true  }, // CARROT_SHOOT
    {  14,  6, 14.0f, true  }, // CARROT_BOMB
    {  20, 12, 24.0f, true  }, // CARROT_RING
    {  32, 13, 12.5f, false }, // CARROT_INTRO
    {  45, 13, 14.0f, true  }, // CARROT_DEATH
    {  58,  7, 18.0f, false }, // CARROT_BOMB_DEATH
    {  65,  5, 12.0f, false }, // CARROT_ATTACK_START
    {  70,  9, 24.0f, false }, // CARROT_ATTACK_END
    {  79,  9, 12.0f, false }, // CARROT_SPARK
    {  88,  6, 24.0f, true  }, // CARROT_BG
    {  94,  5, 12.0f, true  }, // CARROT_DIRT_SHAKE
    {  99, 13, 24.0f, false }, // CARROT_DIRT_FRONT
    { 112, 10, 24.0f, false }, // CARROT_DIRT_BACK
    { 122,  3, 24.0f, false }, // CARROT_RING_DIE
    { 125, 10, 24.0f, false }, // CARROT_BOMB_DEATH_B
};

#ifndef __PSP__
static const SpriteFrame CARROT_FRAMES[178] = {
    { 1,  447,  690, 442, 676, -223, -650 }, // veggie_carrot_idle_0001
    { 0,  511,    2, 455, 723, -225, -701 }, // veggie_carrot_idle_0004
    { 2,    2,  647, 456, 636, -230, -614 }, // veggie_carrot_idle_0007
    { 2,  460,  647, 463, 630, -237, -602 }, // veggie_carrot_idle_0010
    { 2,  925,  647, 456, 623, -231, -598 }, // veggie_carrot_idle_0013
    { 2, 1383,  647, 446, 620, -222, -597 }, // veggie_carrot_idle_0016
    { 2,    2,    2, 443, 643, -221, -619 }, // veggie_carrot_idle_0019
    { 1,  891,  690, 442, 672, -223, -650 }, // veggie_carrot_idle_0022
    { 0,  882,  735, 435, 690, -219, -667 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0001
    { 1,    2,    2, 436, 686, -218, -664 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0002
    { 1,  878,    2, 495, 683, -222, -659 }, // veggie_carrot_shoot_body_0003+veggie_carrot_shoot_eyes_0003
    { 1,    2,  690, 443, 680, -224, -658 }, // veggie_carrot_shoot_body_0004+veggie_carrot_shoot_eyes_0004
    { 0, 1319,  735, 435, 690, -219, -667 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0005
    { 1,  440,    2, 436, 686, -218, -664 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0006
    { 7, 1455,    2,  79, 140,  -38,  -67 }, // veggie_carrot_bomb_large_0001
    { 7, 1376,    2,  77, 141,  -37,  -69 }, // veggie_carrot_bomb_large_0002
    { 7, 1206,    2,  86, 142,  -42,  -69 }, // veggie_carrot_bomb_large_0003
    { 7, 1536,    2,  78, 140,  -37,  -67 }, // veggie_carrot_bomb_large_0004
    { 7, 1294,    2,  80, 142,  -37,  -69 }, // veggie_carrot_bomb_large_0005
    { 7,  414,  162,  78, 137,  -38,  -65 }, // veggie_carrot_bomb_large_0006
    { 7, 1060,  436,  20,  34,   -9,  -14 }, // carrot_hypno_ring_0001
    { 7, 1011,  436,  47,  53,  -22,  -26 }, // carrot_hypno_ring_0002
    { 7,  897,  436,  59,  71,  -31,  -35 }, // carrot_hypno_ring_0003
    { 7,  547,  436,  67,  76,  -33,  -38 }, // carrot_hypno_ring_0004
    { 7, 1937,  302,  90, 112,  -44,  -57 }, // carrot_hypno_ring_0005
    { 7, 1032,  302, 106, 122,  -56,  -69 }, // carrot_hypno_ring_0006
    { 7, 1058,    2, 146, 151,  -74,  -83 }, // carrot_hypno_ring_0007
    { 7,  467,    2, 147, 155,  -78,  -81 }, // carrot_hypno_ring_0008
    { 6, 1366, 1723, 166, 161,  -86,  -81 }, // carrot_hypno_ring_0009
    { 6, 1698, 1723, 162, 159,  -79,  -80 }, // carrot_hypno_ring_0010
    { 6, 1534, 1723, 162, 160,  -80,  -81 }, // carrot_hypno_ring_0011
    { 6, 1862, 1723, 156, 159,  -79,  -81 }, // carrot_hypno_ring_0012
    { 6,  407,    2, 255, 459, -133, -440 }, // veggie_carrot_intro_0001
    { 1, 1375,    2, 522, 682, -212, -663 }, // veggie_carrot_intro_0003
    { 0,    2,    2, 507, 731, -270, -711 }, // veggie_carrot_intro_0005
    { 0,  968,    2, 556, 707, -269, -689 }, // veggie_carrot_intro_0007
    { 1, 1235, 1372, 523, 654, -193, -635 }, // veggie_carrot_intro_0009
    { 3,    2,    2, 680, 607, -322, -590 }, // veggie_carrot_intro_0011
    { 4,    2, 1185, 788, 572, -397, -550 }, // veggie_carrot_intro_0013
    { 4,  792, 1185, 772, 567, -383, -544 }, // veggie_carrot_intro_0015
    { 3,  335,  611, 752, 599, -374, -580 }, // veggie_carrot_intro_0017
    { 1,    2, 1372, 706, 655, -343, -639 }, // veggie_carrot_intro_0019
    { 2, 1385,    2, 656, 639, -331, -620 }, // veggie_carrot_intro_0021
    { 1,  710, 1372, 523, 655, -266, -634 }, // veggie_carrot_intro_0023
    { 1, 1335,  690, 475, 670, -239, -643 }, // veggie_carrot_intro_0025
    { 2, 1098, 1285, 375, 611, -229, -570 }, // veggie_carrot_death_0001
    { 3, 1349,    2, 386, 604, -234, -566 }, // veggie_carrot_death_0002
    { 3, 1089,  611, 399, 596, -240, -556 }, // veggie_carrot_death_0003
    { 4, 1205,  596, 434, 576, -253, -533 }, // veggie_carrot_death_0004
    { 5,    2,    2, 423, 550, -222, -510 }, // veggie_carrot_death_0005
    { 5, 1245,    2, 415, 523, -196, -482 }, // veggie_carrot_death_0006
    { 5,  839,    2, 404, 527, -183, -484 }, // veggie_carrot_death_0007
    { 5,  427,    2, 410, 528, -180, -484 }, // veggie_carrot_death_0008
    { 4, 1566, 1185, 397, 563, -161, -522 }, // veggie_carrot_death_0009
    { 4,  559,    2, 743, 587, -490, -548 }, // veggie_carrot_death_0010
    { 3,    2,  611, 331, 604,  -98, -566 }, // veggie_carrot_death_0011
    { 3,  684,    2, 314, 607,  -94, -571 }, // veggie_carrot_death_0012
    { 3, 1000,    2, 347, 606, -121, -568 }, // veggie_carrot_death_0013
    { 7,  236,    2, 229, 155, -167,  -89 }, // veggie_carrot_bomb_death_a_0001
    { 6,    2, 1491, 230, 230, -101, -112 }, // veggie_carrot_bomb_death_a_0003
    { 6, 1206,  465, 270, 360, -113, -160 }, // veggie_carrot_bomb_death_a_0005
    { 6,    2,    2, 403, 461, -188, -257 }, // veggie_carrot_bomb_death_a_0007
    { 5,  448, 1059, 481, 476, -274, -299 }, // veggie_carrot_bomb_death_a_0009
    { 6, 1478,  465, 438, 354, -237, -292 }, // veggie_carrot_bomb_death_a_0011
    { 6,  664,    2, 429, 433, -230, -272 }, // veggie_carrot_bomb_death_a_0013
    { 2,  447,    2, 467, 640, -231, -612 }, // veggie_carrot_shoot_transition_0001
    { 3, 1124, 1217, 555, 592, -269, -566 }, // veggie_carrot_shoot_transition_0003
    { 4, 1304,    2, 611, 587, -297, -560 }, // veggie_carrot_shoot_transition_0005
    { 2,    2, 1285, 546, 616, -259, -587 }, // veggie_carrot_shoot_transition_0007
    { 0,    2,  735, 438, 692, -220, -662 }, // veggie_carrot_shoot_transition_0009
    { 0,  442,  735, 438, 692, -220, -662 }, // veggie_carrot_shoot_transition_0009
    { 0, 1526,    2, 452, 695, -230, -665 }, // veggie_carrot_shoot_transition_0008
    { 2,  550, 1285, 546, 616, -259, -587 }, // veggie_carrot_shoot_transition_0007
    { 3,    2, 1217, 606, 594, -282, -566 }, // veggie_carrot_shoot_transition_0006
    { 4,    2,  596, 611, 587, -297, -560 }, // veggie_carrot_shoot_transition_0005
    { 4,  615,  596, 588, 587, -290, -561 }, // veggie_carrot_shoot_transition_0004
    { 4,    2,    2, 555, 592, -269, -566 }, // veggie_carrot_shoot_transition_0003
    { 3,  610, 1217, 512, 594, -250, -569 }, // veggie_carrot_shoot_transition_0002
    { 2,  916,    2, 467, 640, -231, -612 }, // veggie_carrot_shoot_transition_0001
    { 6, 1333, 1491, 225, 191, -116,  -88 }, // 1
    { 6,  318, 1723, 217, 173, -112,  -80 }, // 3
    { 6,  809,  465, 395, 380, -197, -188 }, // 5
    { 6,  360,  858, 354, 340, -173, -174 }, // 7
    { 6, 1498,  858, 296, 293, -144, -150 }, // 9
    { 6,  970, 1723, 233, 165, -126,  -82 }, // 11
    { 7,  290,  436, 163, 106,  -79,  -57 }, // 13
    { 7,  455,  436,  90,  90,  -35,  -61 }, // 15
    { 7, 1082,  436,  25,  23,  -17,  -13 }, // 17
    { 7,  785,  436,  53,  73,  -27,  -38 }, // veggie_carrot_bomb_small_0001
    { 7,  840,  436,  55,  72,  -28,  -37 }, // veggie_carrot_bomb_small_0002
    { 7,  958,  436,  51,  71,  -26,  -37 }, // veggie_carrot_bomb_small_0003
    { 7,  673,  436,  52,  74,  -26,  -37 }, // veggie_carrot_bomb_small_0004
    { 7,  727,  436,  56,  73,  -28,  -37 }, // veggie_carrot_bomb_small_0005
    { 7,  616,  436,  55,  76,  -27,  -38 }, // veggie_carrot_bomb_small_0006
    { 6, 1543,    2, 343, 418, -155, -375 }, // veggie_carrot_ground_burst_front_0001
    { 7,  616,    2, 440, 152, -218, -111 }, // veggie_carrot_ground_burst_front_0002
    { 6,  537, 1723, 431, 171, -215, -130 }, // veggie_carrot_ground_burst_front_0003
    { 6, 1560, 1491, 438, 179, -217, -142 }, // veggie_carrot_ground_burst_front_0004
    { 6,  897, 1491, 434, 199, -217, -158 }, // veggie_carrot_ground_burst_front_0005
    { 6,  234, 1491, 440, 211, -217, -170 }, // veggie_carrot_ground_burst_front_0006
    { 6, 1434, 1207, 431, 236, -219, -196 }, // veggie_carrot_ground_burst_front_0007
    { 6,  989, 1207, 443, 267, -220, -219 }, // veggie_carrot_ground_burst_front_0008
    { 6, 1095,    2, 446, 427, -221, -378 }, // veggie_carrot_ground_burst_front_0009
    { 5,  583, 1541, 451, 471, -222, -445 }, // veggie_carrot_ground_burst_front_0010
    { 5,    2, 1059, 444, 480, -214, -457 }, // veggie_carrot_ground_burst_front_0011
    { 5,    2,  554, 460, 503, -222, -454 }, // veggie_carrot_ground_burst_front_0012
    { 5,  464,  554, 494, 500, -238, -451 }, // veggie_carrot_ground_burst_front_0013
    { 5,  960,  554, 647, 484, -363, -445 }, // veggie_carrot_ground_burst_front_0014
    { 5,    2, 1541, 579, 474, -279, -419 }, // veggie_carrot_ground_burst_front_0015
    { 5,  931, 1059, 650, 475, -309, -415 }, // veggie_carrot_ground_burst_front_0016
    { 5, 1036, 1541, 652, 470, -321, -407 }, // veggie_carrot_ground_burst_front_0017
    { 7, 1140,  302, 426, 120, -223,  -64 }, // veggie_carrot_ground_burst_front_0018
    { 7, 1682,  162, 228, 134,  -78, -161 }, // veggie_carrot_ground_burst_back_0009
    { 7,  959,  162, 264, 136, -118, -158 }, // veggie_carrot_ground_burst_back_0010
    { 7,    2,  436, 286, 106, -126, -151 }, // veggie_carrot_ground_burst_back_0011
    { 7, 1568,  302, 367, 120, -161, -140 }, // veggie_carrot_ground_burst_back_0012
    { 7,    2,  162, 410, 138, -183, -143 }, // veggie_carrot_ground_burst_back_0013
    { 7,    2,  302, 420, 132, -195, -134 }, // veggie_carrot_ground_burst_back_0014
    { 6, 1006,  858, 490, 310, -267, -265 }, // veggie_carrot_ground_burst_back_0015
    { 7, 1225,  162, 455, 135, -227, -115 }, // veggie_carrot_ground_burst_back_0016
    { 7,  494,  162, 463, 136, -231, -116 }, // veggie_carrot_ground_burst_back_0017
    { 7,  424,  302, 606, 126, -374, -111 }, // veggie_carrot_ground_burst_back_0018
    { 6, 1205, 1723, 159, 164,  -78,  -85 }, // carrot_hypno_death_0001
    { 6,    2, 1723, 156, 174,  -82,  -88 }, // carrot_hypno_death_0002
    { 6,  160, 1723, 156, 174,  -90,  -92 }, // carrot_hypno_death_0003
    { 7,    2,    2, 232, 158, -169,  -90 }, // veggie_carrot_bomb_death_b_0001
    { 7, 1616,    2, 156, 139,  -73,  -44 }, // veggie_carrot_bomb_death_b_0002
    { 6,  676, 1491, 219, 205, -100,  -85 }, // veggie_carrot_bomb_death_b_0003
    { 6,  747, 1207, 240, 271, -104, -134 }, // veggie_carrot_bomb_death_b_0004
    { 6,  716,  858, 288, 329, -129, -174 }, // veggie_carrot_bomb_death_b_0005
    { 6,    2,  858, 356, 347, -178, -177 }, // veggie_carrot_bomb_death_b_0006
    { 6,    2,  465, 437, 391, -219, -204 }, // veggie_carrot_bomb_death_b_0007
    { 6,  441,  465, 366, 389, -180, -184 }, // veggie_carrot_bomb_death_b_0008
    { 6,  380, 1207, 365, 273, -189, -130 }, // veggie_carrot_bomb_death_b_0009
    { 6,    2, 1207, 376, 282, -199, -101 }, // veggie_carrot_bomb_death_b_0010
    { 9,    2,    2, 484, 671,  -267,  -644 }, // veggie_carrot_idle_0002
    { 9,    2,  675, 523, 666,  -296,  -641 }, // veggie_carrot_idle_0003
    { 9,  940, 1292, 459, 652,  -231,  -625 }, // veggie_carrot_idle_0005
    { 9, 1151,  636, 462, 648,  -235,  -621 }, // veggie_carrot_idle_0006
    { 10,    2,  646, 464, 639,  -236,  -612 }, // veggie_carrot_idle_0008
    { 10,  451,    2, 459, 634,  -235,  -608 }, // veggie_carrot_idle_0009
    { 9, 1154,    2, 467, 628,  -239,  -600 }, // veggie_carrot_idle_0011
    { 10,  912,    2, 467, 623,  -240,  -599 }, // veggie_carrot_idle_0012
    { 10,  450, 1287, 455, 627,  -231,  -599 }, // veggie_carrot_idle_0014
    { 10,  468,  638, 454, 624,  -227,  -599 }, // veggie_carrot_idle_0015
    { 10,    2, 1287, 446, 628,  -221,  -603 }, // veggie_carrot_idle_0017
    { 10,    2,    2, 447, 642,  -221,  -612 }, // veggie_carrot_idle_0018
    { 9,    2, 1343, 444, 664,  -223,  -637 }, // veggie_carrot_idle_0020
    { 8, 1583, 1260, 443, 672,  -223,  -646 }, // veggie_carrot_idle_0021
    { 9, 1615,  632, 343, 602,  -168,  -584 }, // veggie_carrot_intro_0002
    { 8, 1560,  547, 475, 711,  -243,  -688 }, // veggie_carrot_intro_0004
    { 8,    2, 1195, 546, 727,  -272,  -704 }, // veggie_carrot_intro_0006
    { 8,  550, 1260, 531, 688,  -235,  -673 }, // veggie_carrot_intro_0008
    { 9, 1401, 1286, 614, 646,  -265,  -625 }, // veggie_carrot_intro_0010
    { 8,    2,    2, 791, 582,  -392,  -560 }, // veggie_carrot_intro_0012
    { 8,  795,    2, 783, 543,  -392,  -522 }, // veggie_carrot_intro_0014
    { 8,  795,  547, 763, 579,  -380,  -561 }, // veggie_carrot_intro_0016
    { 8,    2,  586, 730, 607,  -360,  -585 }, // veggie_carrot_intro_0018
    { 9,  488,    2, 664, 632,  -324,  -611 }, // veggie_carrot_intro_0020
    { 9,  527,  636, 622, 654,  -315,  -628 }, // veggie_carrot_intro_0022
    { 9,  448, 1343, 490, 662,  -247,  -638 }, // veggie_carrot_intro_0024
    { 8, 1820,  356, 220, 181,  -115,   -83 }, // 2
    { 10, 1257, 1213, 313, 301,  -151,  -148 }, // 4
    { 10, 1354,  847, 379, 364,  -189,  -184 }, // 6
    { 10,  924,  930, 331, 324,  -159,  -167 }, // 8
    { 10, 1819,  520, 223, 223,  -117,  -109 }, // 10
    { 8, 1580,  356, 238, 141,  -139,   -70 }, // 12
    { 8,    2, 1950, 101,  90,   -40,   -56 }, // 14
    { 8, 1680, 1934,  90, 103,   -28,   -69 }, // 16
    { 8, 1583, 1934,  95, 111,   -13,  -103 }, // 18
    { 8, 1083, 1260, 498, 687,  -224,  -661 }, // veggie_carrot_shoot_body_0003+veggie_carrot_shoot_eyes_0005
    { 9, 1859,  386, 156, 139,   -73,   -44 }, // veggie_carrot_bomb_death_a_0002
    { 9, 1623,  386, 234, 232,  -104,  -115 }, // veggie_carrot_bomb_death_a_0004
    { 9, 1623,    2, 353, 382,  -163,  -214 }, // veggie_carrot_bomb_death_a_0006
    { 10, 1381,    2, 487, 516,  -250,  -300 }, // veggie_carrot_bomb_death_a_0008
    { 10, 1381,  520, 436, 325,  -234,  -300 }, // veggie_carrot_bomb_death_a_0010
    { 8, 1580,    2, 439, 352,  -238,  -245 }, // veggie_carrot_bomb_death_a_0012
    { 10,  924,  627, 428, 301,  -229,  -123 }, // veggie_carrot_bomb_death_a_0014
};
#endif
