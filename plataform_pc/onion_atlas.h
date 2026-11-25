#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_phase2.py (escala Steam 1280x720)

const int ONION_ATLAS_PAGES = 7;

enum OnionAnim {
    ONION_IDLE = 0,
    ONION_CRY = 1,
    ONION_TEAR = 2,
    ONION_PINK = 3,
    ONION_INTRO = 4,
    ONION_DEATH = 5,
    ONION_LEAVE = 6,
    ONION_STREAM = 7,
    ONION_STREAM_IN = 8,
    ONION_STREAM_OUT = 9,
    ONION_SAD_START = 10,
    ONION_BASHFUL = 11,
    ONION_CRY_BREAK = 12,
    ONION_TEAR_DIE = 13,
    ONION_PINK_DIE = 14,
    ONION_ANIM_COUNT = 15
};

static const SpriteAnimDef ONION_ANIMS[ONION_ANIM_COUNT] = {
    {  0,  8, 12.0f, true  }, // ONION_IDLE
    {  8,  8, 16.0f, true  }, // ONION_CRY
    { 16,  3, 14.0f, true  }, // ONION_TEAR
    { 19,  3, 14.0f, true  }, // ONION_PINK
    { 22, 24, 13.1f, false }, // ONION_INTRO
    { 46,  8, 16.0f, true  }, // ONION_DEATH
    { 54, 16, 12.0f, false }, // ONION_LEAVE
    { 70,  4, 18.0f, true  }, // ONION_STREAM
    { 74,  5, 24.0f, false }, // ONION_STREAM_IN
    { 79,  7, 24.0f, false }, // ONION_STREAM_OUT
    { 86,  7, 6.0f, false }, // ONION_SAD_START
    { 93, 23, 6.2f, false }, // ONION_BASHFUL
    { 116,  9, 10.3f, false }, // ONION_CRY_BREAK
    { 125,  4, 16.0f, false }, // ONION_TEAR_DIE
    { 129,  6, 24.0f, false }, // ONION_PINK_DIE
};

static const SpriteFrame ONION_FRAMES[135] = {
    { 1, 907, 1194, 472, 587, -249, -587 }, // veggie_onion_idle_0001
    { 2, 941,   2, 475, 565, -249, -565 }, // veggie_onion_idle_0003
    { 2, 1489, 569, 479, 559, -253, -561 }, // veggie_onion_idle_0005
    { 4, 483, 1109, 491, 550, -265, -545 }, // veggie_onion_idle_0007
    { 5, 500, 548, 490, 535, -267, -527 }, // veggie_onion_idle_0009
    { 4,   2,   2, 486, 552, -262, -551 }, // veggie_onion_idle_0011
    { 4, 939, 555, 477, 550, -259, -550 }, // veggie_onion_idle_0013
    { 4, 460, 556, 477, 551, -258, -550 }, // veggie_onion_idle_0015
    { 4, 976, 1574, 434, 463, -234, -463 }, // veggie_onion_cry_0015
    { 4, 976, 1107, 435, 465, -234, -461 }, // veggie_onion_cry_0016
    { 6, 518,   2, 432, 453, -232, -459 }, // veggie_onion_cry_0017
    { 6, 952,   2, 432, 450, -233, -453 }, // veggie_onion_cry_0018
    { 6, 514, 527, 431, 454, -230, -454 }, // veggie_onion_cry_0019
    { 6, 947, 457, 431, 452, -230, -451 }, // veggie_onion_cry_0020
    { 6, 981, 911, 436, 448, -232, -446 }, // veggie_onion_cry_0021
    { 6, 1380, 454, 432, 448, -232, -451 }, // veggie_onion_cry_0022
    { 0, 621, 669,  41,  73,  -21,  -37 }, // veggie_onion_tear_drop_a_0001
    { 0, 1423, 1969,  40,  71,  -20,  -36 }, // veggie_onion_tear_drop_a_0002
    { 0, 1816, 1150,  41,  68,  -21,  -34 }, // veggie_onion_tear_drop_a_0003
    { 0, 1330, 1969,  44,  76,  -22,  -38 }, // veggie_onion_tear_drop_pink_0001
    { 0, 621, 593,  43,  74,  -22,  -37 }, // veggie_onion_tear_drop_pink_0002
    { 0, 1376, 1969,  45,  73,  -23,  -37 }, // veggie_onion_tear_drop_pink_0003
    { 0,   2, 411, 406, 646, -212, -666 }, // veggie_onion_intro_0001
    { 1,   2,   2, 465, 597, -246, -683 }, // veggie_onion_intro_0002
    { 2, 473,   2, 466, 567, -247, -717 }, // veggie_onion_intro_0003
    { 2,   2,   2, 469, 568, -247, -739 }, // veggie_onion_intro_0004
    { 1, 1404,   2, 456, 579, -241, -719 }, // veggie_onion_intro_0005
    { 1, 934, 592, 455, 584, -236, -699 }, // veggie_onion_intro_0006
    { 0,   2, 1222, 433, 623, -226, -668 }, // veggie_onion_intro_0007
    { 5, 1526, 536, 520, 528, -267, -528 }, // veggie_onion_intro_0008
    { 5, 510, 1085, 506, 532, -264, -532 }, // veggie_onion_intro_0009
    { 5, 458,   2, 492, 544, -257, -544 }, // veggie_onion_intro_0010
    { 4,   2, 1110, 479, 551, -256, -550 }, // veggie_onion_intro_0011
    { 3, 465, 1122, 464, 557, -246, -561 }, // veggie_onion_intro_0012
    { 4,   2, 556, 456, 552, -242, -558 }, // veggie_onion_intro_0013
    { 3, 1451, 557, 458, 553, -246, -559 }, // veggie_onion_intro_0014
    { 3, 474, 562, 459, 557, -245, -560 }, // veggie_onion_intro_0015
    { 3, 931, 1121, 455, 556, -246, -558 }, // veggie_onion_intro_0016
    { 4, 490,   2, 463, 551, -245, -557 }, // veggie_onion_intro_0017
    { 3, 1494,   2, 466, 553, -248, -560 }, // veggie_onion_intro_0018
    { 3, 1451, 1112, 448, 553, -241, -562 }, // veggie_onion_intro_0019
    { 1, 1391, 1159, 428, 569, -228, -571 }, // veggie_onion_intro_0020
    { 5,   2,   2, 454, 547, -244, -553 }, // veggie_onion_intro_0021
    { 4, 1418, 553, 455, 548, -244, -554 }, // veggie_onion_intro_0022
    { 4, 1465,   2, 452, 549, -242, -554 }, // veggie_onion_intro_0023
    { 3,   2,   2, 472, 558, -249, -559 }, // veggie_onion_intro_0024
    { 0, 1492, 1222, 444, 601, -246, -604 }, // veggie_onion_death_0001
    { 1, 455, 1200, 450, 593, -245, -597 }, // veggie_onion_death_0003
    { 5,   2, 551, 496, 546, -264, -553 }, // veggie_onion_death_0005
    { 5, 1486,   2, 509, 532, -266, -536 }, // veggie_onion_death_0007
    { 5, 952,   2, 532, 516, -274, -523 }, // veggie_onion_death_0009
    { 5, 1018, 1066, 519, 528, -276, -530 }, // veggie_onion_death_0011
    { 2, 500, 571, 482, 565, -270, -568 }, // veggie_onion_death_0013
    { 1, 937,   2, 465, 583, -264, -595 }, // veggie_onion_death_0015
    { 0, 1046, 1222, 444, 602, -247, -605 }, // veggie_onion_death_leave_0001
    { 1,   2, 1200, 451, 594, -246, -581 }, // veggie_onion_death_leave_0003
    { 4, 1418, 1103, 497, 547, -265, -518 }, // veggie_onion_death_leave_0005
    { 6,   2, 527, 510, 505, -267, -479 }, // veggie_onion_death_leave_0007
    { 5, 992, 536, 532, 470, -274, -442 }, // veggie_onion_death_leave_0009
    { 5, 1018, 1596, 517, 449, -277, -423 }, // veggie_onion_death_leave_0011
    { 6, 501, 1536, 483, 458, -271, -429 }, // veggie_onion_death_leave_0013
    { 6, 513, 1034, 466, 453, -265, -423 }, // veggie_onion_death_leave_0015
    { 6, 1386,   2, 439, 426, -247, -397 }, // veggie_onion_death_leave_0017
    { 4,   2, 1663, 431, 381, -246, -352 }, // veggie_onion_death_leave_0019
    { 0, 438, 1721, 404, 297, -233, -268 }, // veggie_onion_death_leave_0021
    { 0, 1685, 912, 335, 236, -206, -207 }, // veggie_onion_death_leave_0023
    { 0, 410, 411, 216, 180, -102, -151 }, // veggie_onion_death_leave_0025
    { 0, 1723, 1825, 121, 140, -101, -111 }, // veggie_onion_death_leave_0027
    { 0, 1938, 1281,  92, 125,  -70,  -96 }, // veggie_onion_death_leave_0029
    { 0, 1938, 1408,  95,  99,  -74,  -70 }, // veggie_onion_death_leave_0031
    { 0, 1329,   2, 659, 403,  -17, -421 }, // veggie_onion_tears_loop_0001
    { 0,   2,   2, 662, 407,  -20, -421 }, // veggie_onion_tears_loop_0002
    { 0, 666, 409, 655, 401,  -13, -421 }, // veggie_onion_tears_loop_0003
    { 0, 1329, 407, 655, 407,  -13, -421 }, // veggie_onion_tears_loop_0004
    { 0, 1938, 1150,  73, 129,  -18, -135 }, // veggie_onion_tears_intro_0001
    { 2,   2, 1709, 318, 293,  -17, -304 }, // veggie_onion_tears_intro_0002
    { 5, 510, 1619, 489, 406,  -14, -421 }, // veggie_onion_tears_intro_0003
    { 0, 1058, 816, 625, 404,  -14, -421 }, // veggie_onion_tears_intro_0004
    { 0, 666,   2, 661, 405,  -19, -421 }, // veggie_onion_tears_intro_0005
    { 0, 410, 812, 646, 379,   -4, -421 }, // veggie_onion_tears_outro_0001
    { 0, 437, 1193, 607, 281,   35, -421 }, // veggie_onion_tears_outro_0002
    { 0, 437, 1476, 570, 243,   72, -421 }, // veggie_onion_tears_outro_0003
    { 0,   2, 1847, 434, 169,  208, -421 }, // veggie_onion_tears_outro_0004
    { 0, 1685, 816, 342,  94,  271, -397 }, // veggie_onion_tears_outro_0005
    { 0, 844, 1721, 199, 125,  344, -397 }, // veggie_onion_tears_outro_0006
    { 0, 1418, 1826, 189, 125,  372, -395 }, // veggie_onion_tears_outro_0007
    { 2,   2, 1141, 452, 566, -247, -567 }, // veggie_onion_cry_0001
    { 2, 1418,   2, 449, 565, -246, -568 }, // veggie_onion_cry_0003
    { 3,   2, 1122, 461, 558, -252, -560 }, // veggie_onion_cry_0005
    { 1, 1404, 583, 478, 574, -248, -572 }, // veggie_onion_cry_0007
    { 2, 954, 1138, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 3,   2, 562, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 5, 1539, 1066, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 1, 469,   2, 466, 588, -248, -590 }, // veggie_onion_bashful_0001
    { 1,   2, 601, 452, 597, -244, -603 }, // veggie_onion_bashful_0003
    { 1, 456, 601, 476, 591, -250, -597 }, // veggie_onion_bashful_0005
    { 2, 1489, 1130, 512, 558, -249, -563 }, // veggie_onion_bashful_0007
    { 4, 955,   2, 508, 549, -251, -553 }, // veggie_onion_bashful_0009
    { 3, 476,   2, 505, 556, -251, -549 }, // veggie_onion_bashful_0011
    { 2, 456, 1141, 496, 565, -248, -561 }, // veggie_onion_bashful_0013
    { 3, 983,   2, 509, 553, -252, -556 }, // veggie_onion_bashful_leave_0001
    { 3, 935, 560, 514, 555, -256, -551 }, // veggie_onion_bashful_leave_0003
    { 2, 984, 569, 503, 560, -251, -547 }, // veggie_onion_bashful_leave_0005
    { 2,   2, 572, 496, 567, -248, -544 }, // veggie_onion_bashful_leave_0007
    { 5,   2, 1099, 506, 540, -252, -514 }, // veggie_onion_bashful_leave_0009
    { 6,   2,   2, 514, 523, -256, -494 }, // veggie_onion_bashful_leave_0011
    { 6,   2, 1034, 509, 500, -252, -471 }, // veggie_onion_bashful_leave_0013
    { 5, 1539, 1579, 506, 466, -252, -438 }, // veggie_onion_bashful_leave_0015
    { 6,   2, 1536, 497, 446, -249, -417 }, // veggie_onion_bashful_leave_0017
    { 5,   2, 1641, 499, 399, -247, -370 }, // veggie_onion_bashful_leave_0019
    { 2, 1460, 1690, 486, 349, -233, -320 }, // veggie_onion_bashful_leave_0021
    { 1, 1381, 1730, 386, 305, -211, -276 }, // veggie_onion_bashful_leave_0023
    { 1, 455, 1795, 290, 251, -157, -222 }, // veggie_onion_bashful_leave_0025
    { 0, 844, 1848, 180, 196, -115, -167 }, // veggie_onion_bashful_leave_0027
    { 0, 1609, 1825, 112, 142, -109, -113 }, // veggie_onion_bashful_leave_0029
    { 0, 1986, 407,  58,  58, -111,  -30 }, // veggie_onion_bashful_leave_0031
    { 5, 1539, 1066, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 3,   2, 562, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 2, 954, 1138, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 1, 1404, 583, 478, 574, -248, -572 }, // veggie_onion_cry_0007
    { 2, 954, 1138, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 3,   2, 562, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 5, 1539, 1066, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 4, 976, 1574, 434, 463, -234, -463 }, // veggie_onion_cry_0015
    { 6, 518,   2, 432, 453, -232, -459 }, // veggie_onion_cry_0017
    { 0, 1762, 1150,  52,  70,  -26,  -35 }, // veggie_onion_tear_drop_death_a_0001
    { 0, 1846, 1937, 132, 100,  -66,  -50 }, // veggie_onion_tear_drop_death_a_0003
    { 0, 1223, 1826, 193, 128,  -97,  -64 }, // veggie_onion_tear_drop_death_a_0005
    { 0,   2, 1059, 222, 138, -111,  -69 }, // veggie_onion_tear_drop_death_a_0007
    { 0, 1685, 1150,  75,  68,  -38,  -34 }, // veggie_onion_tear_drop_death_pink_0001
    { 0, 1223, 1969, 105,  76,  -53,  -38 }, // veggie_onion_tear_drop_death_pink_0002
    { 0, 1846, 1825, 134, 110,  -67,  -55 }, // veggie_onion_tear_drop_death_pink_0003
    { 0, 226, 1059, 169, 123,  -85,  -62 }, // veggie_onion_tear_drop_death_pink_0004
    { 0, 1026, 1848, 195, 134,  -98,  -67 }, // veggie_onion_tear_drop_death_pink_0005
    { 0, 410, 593, 209, 127, -105,  -64 }, // veggie_onion_tear_drop_death_pink_0006
};
