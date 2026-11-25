#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_phase3.py (escala Steam 1280x720)

const int CARROT_ATLAS_PAGES = 6;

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
    CARROT_ANIM_COUNT = 14
};

static const SpriteAnimDef CARROT_ANIMS[CARROT_ANIM_COUNT] = {
    {  0,  8, 12.0f, true  }, // CARROT_IDLE
    {  8,  6, 14.0f, true  }, // CARROT_SHOOT
    { 14,  6, 14.0f, true  }, // CARROT_BOMB
    { 20, 12, 24.0f, true  }, // CARROT_RING
    { 32, 13, 12.5f, false }, // CARROT_INTRO
    { 45, 13, 14.0f, true  }, // CARROT_DEATH
    { 58,  7, 18.0f, false }, // CARROT_BOMB_DEATH
    { 65,  5, 12.0f, false }, // CARROT_ATTACK_START
    { 70,  9, 24.0f, false }, // CARROT_ATTACK_END
    { 79,  9, 12.0f, false }, // CARROT_SPARK
    { 88,  6, 24.0f, true  }, // CARROT_BG
    { 94,  5, 12.0f, true  }, // CARROT_DIRT_SHAKE
    { 99, 13, 24.0f, false }, // CARROT_DIRT_FRONT
    { 112, 10, 24.0f, false }, // CARROT_DIRT_BACK
};

static const SpriteFrame CARROT_FRAMES[122] = {
    { 2,   2, 684, 442, 676, -224, -676 }, // veggie_carrot_idle_0001
    { 0, 1566,   2, 455, 723, -225, -728 }, // veggie_carrot_idle_0004
    { 3,   2,   2, 456, 636, -231, -642 }, // veggie_carrot_idle_0007
    { 3,   2, 640, 463, 630, -238, -630 }, // veggie_carrot_idle_0010
    { 3, 460,   2, 456, 623, -231, -626 }, // veggie_carrot_idle_0013
    { 3,   2, 1272, 446, 620, -223, -624 }, // veggie_carrot_idle_0016
    { 2, 1131, 960, 443, 643, -221, -646 }, // veggie_carrot_idle_0019
    { 1, 1317, 1371, 442, 672, -224, -678 }, // veggie_carrot_idle_0022
    { 1, 442, 699, 435, 690, -220, -695 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0001
    { 1, 879, 694, 436, 686, -219, -692 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0002
    { 1, 1331,   2, 495, 683, -223, -687 }, // veggie_carrot_shoot_body_0003+veggie_carrot_shoot_eyes_0003
    { 2,   2,   2, 443, 680, -225, -686 }, // veggie_carrot_shoot_body_0004+veggie_carrot_shoot_eyes_0004
    { 1, 456,   2, 435, 690, -220, -695 }, // veggie_carrot_shoot_body_0001+veggie_carrot_shoot_eyes_0005
    { 1, 893,   2, 436, 686, -219, -692 }, // veggie_carrot_shoot_body_0002+veggie_carrot_shoot_eyes_0006
    { 1, 1209, 1813,  79, 140,  -40,  -70 }, // veggie_carrot_bomb_large_0001
    { 1, 1209, 1670,  77, 141,  -39,  -71 }, // veggie_carrot_bomb_large_0002
    { 1, 1209, 1382,  86, 142,  -43,  -71 }, // veggie_carrot_bomb_large_0003
    { 1, 1855, 1134,  78, 140,  -39,  -70 }, // veggie_carrot_bomb_large_0004
    { 1, 1209, 1526,  80, 142,  -40,  -71 }, // veggie_carrot_bomb_large_0005
    { 1, 1935, 1134,  78, 137,  -39,  -69 }, // veggie_carrot_bomb_large_0006
    { 0, 2023,   2,  20,  34,  -10,  -17 }, // carrot_hypno_ring_0001
    { 0, 1711, 1112,  47,  53,  -24,  -27 }, // carrot_hypno_ring_0002
    { 0, 1711, 1039,  59,  71,  -30,  -36 }, // carrot_hypno_ring_0003
    { 0, 1075, 1966,  67,  76,  -34,  -38 }, // carrot_hypno_ring_0004
    { 2, 919, 1802,  90, 112,  -45,  -56 }, // carrot_hypno_ring_0005
    { 2, 972, 474, 106, 122,  -53,  -61 }, // carrot_hypno_ring_0006
    { 1, 1855, 981, 146, 151,  -73,  -76 }, // carrot_hypno_ring_0007
    { 1, 1855, 824, 147, 155,  -74,  -78 }, // carrot_hypno_ring_0008
    { 1, 1855, 177, 166, 161,  -83,  -81 }, // carrot_hypno_ring_0009
    { 1, 1828, 502, 162, 159,  -81,  -80 }, // carrot_hypno_ring_0010
    { 1, 1855, 340, 162, 160,  -81,  -80 }, // carrot_hypno_ring_0011
    { 1, 1855, 663, 156, 159,  -78,  -80 }, // carrot_hypno_ring_0012
    { 0, 1777, 1039, 255, 459, -133, -468 }, // veggie_carrot_intro_0001
    { 1, 1331, 687, 522, 682, -212, -691 }, // veggie_carrot_intro_0003
    { 0,   2, 1172, 507, 731, -271, -738 }, // veggie_carrot_intro_0005
    { 0, 511, 1172, 556, 707, -270, -716 }, // veggie_carrot_intro_0007
    { 2, 447,   2, 523, 654, -192, -663 }, // veggie_carrot_intro_0009
    { 1,   2, 1393, 680, 607, -324, -618 }, // veggie_carrot_intro_0011
    { 0,   2,   2, 788, 572, -398, -578 }, // veggie_carrot_intro_0013
    { 0, 792,   2, 772, 567, -384, -572 }, // veggie_carrot_intro_0015
    { 0, 792, 571, 752, 599, -374, -607 }, // veggie_carrot_intro_0017
    { 0, 1069, 1172, 706, 655, -344, -667 }, // veggie_carrot_intro_0019
    { 2, 446, 684, 656, 639, -332, -648 }, // veggie_carrot_intro_0021
    { 1, 684, 1391, 523, 655, -267, -662 }, // veggie_carrot_intro_0023
    { 2,   2, 1362, 475, 670, -240, -671 }, // veggie_carrot_intro_0025
    { 3, 918,   2, 375, 611, -229, -598 }, // veggie_carrot_death_0001
    { 3, 1644,   2, 386, 604, -235, -594 }, // veggie_carrot_death_0002
    { 3, 1314, 1214, 399, 596, -240, -583 }, // veggie_carrot_death_0003
    { 4,   2, 1192, 434, 576, -253, -560 }, // veggie_carrot_death_0004
    { 4, 559, 591, 423, 550, -223, -538 }, // veggie_carrot_death_0005
    { 4, 1390, 478, 415, 523, -196, -510 }, // veggie_carrot_death_0006
    { 4, 984, 591, 404, 527, -184, -510 }, // veggie_carrot_death_0007
    { 4, 837, 1143, 410, 528, -181, -511 }, // veggie_carrot_death_0008
    { 4, 438, 1192, 397, 563, -161, -550 }, // veggie_carrot_death_0009
    { 0,   2, 576, 743, 587, -492, -575 }, // veggie_carrot_death_0010
    { 3, 1688, 608, 331, 604,  -99, -594 }, // veggie_carrot_death_0011
    { 3, 998, 1216, 314, 607,  -95, -596 }, // veggie_carrot_death_0012
    { 3, 1295,   2, 347, 606, -121, -594 }, // veggie_carrot_death_0013
    { 2, 1780, 465, 229, 155, -115,  -78 }, // veggie_carrot_bomb_death_a_0001
    { 1, 1761, 1733, 230, 230, -115, -115 }, // veggie_carrot_bomb_death_a_0003
    { 1, 1761, 1371, 270, 360, -135, -180 }, // veggie_carrot_bomb_death_a_0005
    { 2, 1626,   2, 403, 461, -202, -231 }, // veggie_carrot_bomb_death_a_0007
    { 5,   2,   2, 481, 476, -241, -238 }, // veggie_carrot_bomb_death_a_0009
    { 5, 448, 480, 438, 354, -219, -177 }, // veggie_carrot_bomb_death_a_0011
    { 5, 485,   2, 429, 433, -215, -217 }, // veggie_carrot_bomb_death_a_0013
    { 2, 1576, 960, 467, 640, -232, -640 }, // veggie_carrot_shoot_transition_0001
    { 4,   2, 598, 555, 592, -270, -594 }, // veggie_carrot_shoot_transition_0003
    { 3, 467, 627, 611, 587, -298, -588 }, // veggie_carrot_shoot_transition_0005
    { 3, 450, 1272, 546, 616, -259, -615 }, // veggie_carrot_shoot_transition_0007
    { 1,   2, 699, 438, 692, -221, -690 }, // veggie_carrot_shoot_transition_0009
    { 1,   2, 699, 438, 692, -221, -690 }, // veggie_carrot_shoot_transition_0009
    { 1,   2,   2, 452, 695, -231, -692 }, // veggie_carrot_shoot_transition_0008
    { 3, 450, 1272, 546, 616, -259, -615 }, // veggie_carrot_shoot_transition_0007
    { 3, 1080, 615, 606, 594, -282, -594 }, // veggie_carrot_shoot_transition_0006
    { 3, 467, 627, 611, 587, -298, -588 }, // veggie_carrot_shoot_transition_0005
    { 4, 516,   2, 588, 587, -291, -588 }, // veggie_carrot_shoot_transition_0004
    { 4,   2, 598, 555, 592, -270, -594 }, // veggie_carrot_shoot_transition_0003
    { 4,   2,   2, 512, 594, -251, -596 }, // veggie_carrot_shoot_transition_0002
    { 2, 1576, 960, 467, 640, -232, -640 }, // veggie_carrot_shoot_transition_0001
    { 2, 1780, 758, 225, 191, -113,  -96 }, // 1
    { 1, 1828,   2, 217, 173, -109,  -87 }, // 3
    { 5,   2, 1435, 395, 380, -198, -190 }, // 5
    { 5, 399, 1435, 354, 340, -177, -170 }, // 7
    { 3, 1715, 1214, 296, 293, -148, -147 }, // 9
    { 0, 1777, 1638, 233, 165, -117,  -83 }, // 11
    { 0, 1546, 1039, 163, 106,  -82,  -53 }, // 13
    { 1, 1209, 1955,  90,  90,  -45,  -45 }, // 15
    { 0, 1546, 1147,  25,  23,  -13,  -12 }, // 17
    { 0, 1313, 1966,  53,  73,  -27,  -37 }, // veggie_carrot_bomb_small_0001
    { 0, 1368, 1966,  55,  72,  -28,  -36 }, // veggie_carrot_bomb_small_0002
    { 0, 1425, 1966,  51,  71,  -26,  -36 }, // veggie_carrot_bomb_small_0003
    { 0, 1201, 1966,  52,  74,  -26,  -37 }, // veggie_carrot_bomb_small_0004
    { 0, 1255, 1966,  56,  73,  -28,  -37 }, // veggie_carrot_bomb_small_0005
    { 0, 1144, 1966,  55,  76,  -28,  -38 }, // veggie_carrot_bomb_small_0006
    { 4, 1687,   2, 343, 418, -156, -404 }, // veggie_carrot_ground_burst_front_0001
    { 2, 1579, 1871, 440, 152, -219, -139 }, // veggie_carrot_ground_burst_front_0002
    { 3, 1434, 1812, 431, 171, -216, -157 }, // veggie_carrot_ground_burst_front_0003
    { 2, 479, 1802, 438, 179, -217, -169 }, // veggie_carrot_ground_burst_front_0004
    { 3, 998, 1825, 434, 199, -217, -185 }, // veggie_carrot_ground_burst_front_0005
    { 0, 1532, 1829, 440, 211, -217, -197 }, // veggie_carrot_ground_burst_front_0006
    { 4,   2, 1770, 431, 236, -220, -224 }, // veggie_carrot_ground_burst_front_0007
    { 2, 1579, 1602, 443, 267, -221, -247 }, // veggie_carrot_ground_burst_front_0008
    { 2, 1131, 1605, 446, 427, -221, -407 }, // veggie_carrot_ground_burst_front_0009
    { 5,   2, 962, 451, 471, -223, -472 }, // veggie_carrot_ground_burst_front_0010
    { 5,   2, 480, 444, 480, -215, -486 }, // veggie_carrot_ground_burst_front_0011
    { 4, 1390, 1003, 460, 503, -223, -483 }, // veggie_carrot_ground_burst_front_0012
    { 4, 1249, 1508, 494, 500, -239, -480 }, // veggie_carrot_ground_burst_front_0013
    { 2, 1131, 474, 647, 484, -364, -474 }, // veggie_carrot_ground_burst_front_0014
    { 4, 1106,   2, 579, 474, -280, -448 }, // veggie_carrot_ground_burst_front_0015
    { 2, 479, 1325, 650, 475, -310, -444 }, // veggie_carrot_ground_burst_front_0016
    { 2, 972,   2, 652, 470, -322, -435 }, // veggie_carrot_ground_burst_front_0017
    { 3,   2, 1894, 426, 120, -224,  -91 }, // veggie_carrot_ground_burst_front_0018
    { 2, 1780, 622, 228, 134,  -79, -187 }, // veggie_carrot_ground_burst_back_0009
    { 0, 1777, 1500, 264, 136, -119, -185 }, // veggie_carrot_ground_burst_back_0010
    { 3, 1715, 1509, 286, 106, -127, -179 }, // veggie_carrot_ground_burst_back_0011
    { 4, 438, 1757, 367, 120, -160, -168 }, // veggie_carrot_ground_burst_back_0012
    { 4, 837, 1673, 410, 138, -184, -169 }, // veggie_carrot_ground_burst_back_0013
    { 3, 430, 1894, 420, 132, -196, -161 }, // veggie_carrot_ground_burst_back_0014
    { 0, 1546, 727, 490, 310, -268, -292 }, // veggie_carrot_ground_burst_back_0015
    { 0, 1075, 1829, 455, 135, -228, -143 }, // veggie_carrot_ground_burst_back_0016
    { 0, 610, 1881, 463, 136, -232, -144 }, // veggie_carrot_ground_burst_back_0017
    { 0,   2, 1905, 606, 126, -375, -139 }, // veggie_carrot_ground_burst_back_0018
};
