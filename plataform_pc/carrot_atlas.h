#pragma once
#include "atlas_types.h"

const int CARROT_ATLAS_PAGES = 8;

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

static const SpriteFrame CARROT_FRAMES[135] = {
    { 1,  447,  690, 442, 676, -224, -676 }, // veggie_carrot_idle_0001
    { 0,  511,    2, 455, 723, -225, -728 }, // veggie_carrot_idle_0004
    { 2,    2,  647, 456, 636, -231, -642 }, // veggie_carrot_idle_0007
    { 2,  460,  647, 463, 630, -238, -630 }, // veggie_carrot_idle_0010
    { 2,  925,  647, 456, 623, -231, -626 }, // veggie_carrot_idle_0013
    { 2, 1383,  647, 446, 620, -223, -624 }, // veggie_carrot_idle_0016
    { 2,    2,    2, 443, 643, -221, -646 }, // veggie_carrot_idle_0019
    { 1,  891,  690, 442, 672, -224, -678 }, // veggie_carrot_idle_0022
    { 0,  882,  735, 435, 690, -220, -695 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0001
    { 1,    2,    2, 436, 686, -219, -692 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0002
    { 1,  878,    2, 495, 683, -223, -687 }, // veggie_carrot_shoot_body_0003+veggie_carrot_shoot_eyes_0003
    { 1,    2,  690, 443, 680, -225, -686 }, // veggie_carrot_shoot_body_0004+veggie_carrot_shoot_eyes_0004
    { 0, 1319,  735, 435, 690, -220, -695 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0005
    { 1,  440,    2, 436, 686, -219, -692 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0006
    { 7, 1455,    2,  79, 140,  -40,  -70 }, // veggie_carrot_bomb_large_0001
    { 7, 1376,    2,  77, 141,  -39,  -71 }, // veggie_carrot_bomb_large_0002
    { 7, 1206,    2,  86, 142,  -43,  -71 }, // veggie_carrot_bomb_large_0003
    { 7, 1536,    2,  78, 140,  -39,  -70 }, // veggie_carrot_bomb_large_0004
    { 7, 1294,    2,  80, 142,  -40,  -71 }, // veggie_carrot_bomb_large_0005
    { 7,  414,  162,  78, 137,  -39,  -69 }, // veggie_carrot_bomb_large_0006
    { 7, 1060,  436,  20,  34,  -10,  -17 }, // carrot_hypno_ring_0001
    { 7, 1011,  436,  47,  53,  -24,  -27 }, // carrot_hypno_ring_0002
    { 7,  897,  436,  59,  71,  -30,  -36 }, // carrot_hypno_ring_0003
    { 7,  547,  436,  67,  76,  -34,  -38 }, // carrot_hypno_ring_0004
    { 7, 1937,  302,  90, 112,  -45,  -56 }, // carrot_hypno_ring_0005
    { 7, 1032,  302, 106, 122,  -53,  -61 }, // carrot_hypno_ring_0006
    { 7, 1058,    2, 146, 151,  -73,  -76 }, // carrot_hypno_ring_0007
    { 7,  467,    2, 147, 155,  -74,  -78 }, // carrot_hypno_ring_0008
    { 6, 1366, 1723, 166, 161,  -83,  -81 }, // carrot_hypno_ring_0009
    { 6, 1698, 1723, 162, 159,  -81,  -80 }, // carrot_hypno_ring_0010
    { 6, 1534, 1723, 162, 160,  -81,  -80 }, // carrot_hypno_ring_0011
    { 6, 1862, 1723, 156, 159,  -78,  -80 }, // carrot_hypno_ring_0012
    { 6,  407,    2, 255, 459, -133, -468 }, // veggie_carrot_intro_0001
    { 1, 1375,    2, 522, 682, -212, -691 }, // veggie_carrot_intro_0003
    { 0,    2,    2, 507, 731, -271, -738 }, // veggie_carrot_intro_0005
    { 0,  968,    2, 556, 707, -270, -716 }, // veggie_carrot_intro_0007
    { 1, 1235, 1372, 523, 654, -192, -663 }, // veggie_carrot_intro_0009
    { 3,    2,    2, 680, 607, -324, -618 }, // veggie_carrot_intro_0011
    { 4,    2, 1185, 788, 572, -398, -578 }, // veggie_carrot_intro_0013
    { 4,  792, 1185, 772, 567, -384, -572 }, // veggie_carrot_intro_0015
    { 3,  335,  611, 752, 599, -374, -607 }, // veggie_carrot_intro_0017
    { 1,    2, 1372, 706, 655, -344, -667 }, // veggie_carrot_intro_0019
    { 2, 1385,    2, 656, 639, -332, -648 }, // veggie_carrot_intro_0021
    { 1,  710, 1372, 523, 655, -267, -662 }, // veggie_carrot_intro_0023
    { 1, 1335,  690, 475, 670, -240, -671 }, // veggie_carrot_intro_0025
    { 2, 1098, 1285, 375, 611, -229, -598 }, // veggie_carrot_death_0001
    { 3, 1349,    2, 386, 604, -235, -594 }, // veggie_carrot_death_0002
    { 3, 1089,  611, 399, 596, -240, -583 }, // veggie_carrot_death_0003
    { 4, 1205,  596, 434, 576, -253, -560 }, // veggie_carrot_death_0004
    { 5,    2,    2, 423, 550, -223, -538 }, // veggie_carrot_death_0005
    { 5, 1245,    2, 415, 523, -196, -510 }, // veggie_carrot_death_0006
    { 5,  839,    2, 404, 527, -184, -510 }, // veggie_carrot_death_0007
    { 5,  427,    2, 410, 528, -181, -511 }, // veggie_carrot_death_0008
    { 4, 1566, 1185, 397, 563, -161, -550 }, // veggie_carrot_death_0009
    { 4,  559,    2, 743, 587, -492, -575 }, // veggie_carrot_death_0010
    { 3,    2,  611, 331, 604,  -99, -594 }, // veggie_carrot_death_0011
    { 3,  684,    2, 314, 607,  -95, -596 }, // veggie_carrot_death_0012
    { 3, 1000,    2, 347, 606, -121, -594 }, // veggie_carrot_death_0013
    { 7,  236,    2, 229, 155, -115,  -78 }, // veggie_carrot_bomb_death_a_0001
    { 6,    2, 1491, 230, 230, -115, -115 }, // veggie_carrot_bomb_death_a_0003
    { 6, 1206,  465, 270, 360, -135, -180 }, // veggie_carrot_bomb_death_a_0005
    { 6,    2,    2, 403, 461, -202, -231 }, // veggie_carrot_bomb_death_a_0007
    { 5,  448, 1059, 481, 476, -241, -238 }, // veggie_carrot_bomb_death_a_0009
    { 6, 1478,  465, 438, 354, -219, -177 }, // veggie_carrot_bomb_death_a_0011
    { 6,  664,    2, 429, 433, -215, -217 }, // veggie_carrot_bomb_death_a_0013
    { 2,  447,    2, 467, 640, -232, -640 }, // veggie_carrot_shoot_transition_0001
    { 3, 1124, 1217, 555, 592, -270, -594 }, // veggie_carrot_shoot_transition_0003
    { 4, 1304,    2, 611, 587, -298, -588 }, // veggie_carrot_shoot_transition_0005
    { 2,    2, 1285, 546, 616, -259, -615 }, // veggie_carrot_shoot_transition_0007
    { 0,    2,  735, 438, 692, -221, -690 }, // veggie_carrot_shoot_transition_0009
    { 0,  442,  735, 438, 692, -221, -690 }, // veggie_carrot_shoot_transition_0009
    { 0, 1526,    2, 452, 695, -231, -692 }, // veggie_carrot_shoot_transition_0008
    { 2,  550, 1285, 546, 616, -259, -615 }, // veggie_carrot_shoot_transition_0007
    { 3,    2, 1217, 606, 594, -282, -594 }, // veggie_carrot_shoot_transition_0006
    { 4,    2,  596, 611, 587, -298, -588 }, // veggie_carrot_shoot_transition_0005
    { 4,  615,  596, 588, 587, -291, -588 }, // veggie_carrot_shoot_transition_0004
    { 4,    2,    2, 555, 592, -270, -594 }, // veggie_carrot_shoot_transition_0003
    { 3,  610, 1217, 512, 594, -251, -596 }, // veggie_carrot_shoot_transition_0002
    { 2,  916,    2, 467, 640, -232, -640 }, // veggie_carrot_shoot_transition_0001
    { 6, 1333, 1491, 225, 191, -113,  -96 }, // 1
    { 6,  318, 1723, 217, 173, -109,  -87 }, // 3
    { 6,  809,  465, 395, 380, -198, -190 }, // 5
    { 6,  360,  858, 354, 340, -177, -170 }, // 7
    { 6, 1498,  858, 296, 293, -148, -147 }, // 9
    { 6,  970, 1723, 233, 165, -117,  -83 }, // 11
    { 7,  290,  436, 163, 106,  -82,  -53 }, // 13
    { 7,  455,  436,  90,  90,  -45,  -45 }, // 15
    { 7, 1082,  436,  25,  23,  -13,  -12 }, // 17
    { 7,  785,  436,  53,  73,  -27,  -37 }, // veggie_carrot_bomb_small_0001
    { 7,  840,  436,  55,  72,  -28,  -36 }, // veggie_carrot_bomb_small_0002
    { 7,  958,  436,  51,  71,  -26,  -36 }, // veggie_carrot_bomb_small_0003
    { 7,  673,  436,  52,  74,  -26,  -37 }, // veggie_carrot_bomb_small_0004
    { 7,  727,  436,  56,  73,  -28,  -37 }, // veggie_carrot_bomb_small_0005
    { 7,  616,  436,  55,  76,  -28,  -38 }, // veggie_carrot_bomb_small_0006
    { 6, 1543,    2, 343, 418, -156, -404 }, // veggie_carrot_ground_burst_front_0001
    { 7,  616,    2, 440, 152, -219, -139 }, // veggie_carrot_ground_burst_front_0002
    { 6,  537, 1723, 431, 171, -216, -157 }, // veggie_carrot_ground_burst_front_0003
    { 6, 1560, 1491, 438, 179, -217, -169 }, // veggie_carrot_ground_burst_front_0004
    { 6,  897, 1491, 434, 199, -217, -185 }, // veggie_carrot_ground_burst_front_0005
    { 6,  234, 1491, 440, 211, -217, -197 }, // veggie_carrot_ground_burst_front_0006
    { 6, 1434, 1207, 431, 236, -220, -224 }, // veggie_carrot_ground_burst_front_0007
    { 6,  989, 1207, 443, 267, -221, -247 }, // veggie_carrot_ground_burst_front_0008
    { 6, 1095,    2, 446, 427, -221, -407 }, // veggie_carrot_ground_burst_front_0009
    { 5,  583, 1541, 451, 471, -223, -472 }, // veggie_carrot_ground_burst_front_0010
    { 5,    2, 1059, 444, 480, -215, -486 }, // veggie_carrot_ground_burst_front_0011
    { 5,    2,  554, 460, 503, -223, -483 }, // veggie_carrot_ground_burst_front_0012
    { 5,  464,  554, 494, 500, -239, -480 }, // veggie_carrot_ground_burst_front_0013
    { 5,  960,  554, 647, 484, -364, -474 }, // veggie_carrot_ground_burst_front_0014
    { 5,    2, 1541, 579, 474, -280, -448 }, // veggie_carrot_ground_burst_front_0015
    { 5,  931, 1059, 650, 475, -310, -444 }, // veggie_carrot_ground_burst_front_0016
    { 5, 1036, 1541, 652, 470, -322, -435 }, // veggie_carrot_ground_burst_front_0017
    { 7, 1140,  302, 426, 120, -224,  -91 }, // veggie_carrot_ground_burst_front_0018
    { 7, 1682,  162, 228, 134,  -79, -187 }, // veggie_carrot_ground_burst_back_0009
    { 7,  959,  162, 264, 136, -119, -185 }, // veggie_carrot_ground_burst_back_0010
    { 7,    2,  436, 286, 106, -127, -179 }, // veggie_carrot_ground_burst_back_0011
    { 7, 1568,  302, 367, 120, -160, -168 }, // veggie_carrot_ground_burst_back_0012
    { 7,    2,  162, 410, 138, -184, -169 }, // veggie_carrot_ground_burst_back_0013
    { 7,    2,  302, 420, 132, -196, -161 }, // veggie_carrot_ground_burst_back_0014
    { 6, 1006,  858, 490, 310, -268, -292 }, // veggie_carrot_ground_burst_back_0015
    { 7, 1225,  162, 455, 135, -228, -143 }, // veggie_carrot_ground_burst_back_0016
    { 7,  494,  162, 463, 136, -232, -144 }, // veggie_carrot_ground_burst_back_0017
    { 7,  424,  302, 606, 126, -375, -139 }, // veggie_carrot_ground_burst_back_0018
    { 6, 1205, 1723, 159, 164,  -78,  -87 }, // carrot_hypno_death_0001
    { 6,    2, 1723, 156, 174,  -82,  -90 }, // carrot_hypno_death_0002
    { 6,  160, 1723, 156, 174,  -89,  -94 }, // carrot_hypno_death_0003
    { 7,    2,    2, 232, 158, -115,  -78 }, // veggie_carrot_bomb_death_b_0001
    { 7, 1616,    2, 156, 139,  -19,  -32 }, // veggie_carrot_bomb_death_b_0002
    { 6,  676, 1491, 219, 205,  -46,  -73 }, // veggie_carrot_bomb_death_b_0003
    { 6,  747, 1207, 240, 271,  -50, -122 }, // veggie_carrot_bomb_death_b_0004
    { 6,  716,  858, 288, 329,  -75, -162 }, // veggie_carrot_bomb_death_b_0005
    { 6,    2,  858, 356, 347, -124, -165 }, // veggie_carrot_bomb_death_b_0006
    { 6,    2,  465, 437, 391, -165, -192 }, // veggie_carrot_bomb_death_b_0007
    { 6,  441,  465, 366, 389, -126, -172 }, // veggie_carrot_bomb_death_b_0008
    { 6,  380, 1207, 365, 273, -135, -118 }, // veggie_carrot_bomb_death_b_0009
    { 6,    2, 1207, 376, 282, -145,  -89 }, // veggie_carrot_bomb_death_b_0010
};
