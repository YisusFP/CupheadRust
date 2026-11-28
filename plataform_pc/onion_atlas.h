#pragma once
#include "atlas_types.h"

const int ONION_ATLAS_PAGES = 9;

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
    ONION_TEAR_DIE_B = 15,
    ONION_TEAR_DIE_C = 16,
    ONION_ARMS_IDLE = 17,
    ONION_ARMS_INTRO = 18,
    ONION_ARMS_BASHFUL = 19,
    ONION_ANIM_COUNT = 20
};

static const SpriteAnimDef ONION_ANIMS[ONION_ANIM_COUNT] = {
    {   0,  8, 12.0f, true  }, // ONION_IDLE
    {   8,  8, 16.0f, true  }, // ONION_CRY
    {  16,  3, 14.0f, true  }, // ONION_TEAR
    {  19,  3, 14.0f, true  }, // ONION_PINK
    {  22, 24, 13.1f, false }, // ONION_INTRO
    {  46,  8, 16.0f, true  }, // ONION_DEATH
    {  54, 16, 12.0f, false }, // ONION_LEAVE
    {  70,  4, 18.0f, true  }, // ONION_STREAM
    {  74,  5, 24.0f, false }, // ONION_STREAM_IN
    {  79,  7, 24.0f, false }, // ONION_STREAM_OUT
    {  86,  7, 6.0f, false }, // ONION_SAD_START
    {  93, 23, 6.2f, false }, // ONION_BASHFUL
    { 116,  9, 10.3f, false }, // ONION_CRY_BREAK
    { 125,  4, 16.0f, false }, // ONION_TEAR_DIE
    { 129,  6, 24.0f, false }, // ONION_PINK_DIE
    { 135,  7, 24.0f, false }, // ONION_TEAR_DIE_B
    { 142,  7, 24.0f, false }, // ONION_TEAR_DIE_C
    { 149,  8, 12.0f, true  }, // ONION_ARMS_IDLE
    { 157, 17, 13.1f, false }, // ONION_ARMS_INTRO
    { 174,  7, 12.0f, false }, // ONION_ARMS_BASHFUL
};

static const SpriteFrame ONION_FRAMES[181] = {
    { 0,  948, 1249, 472, 587, -249, -587 }, // veggie_onion_idle_0001
    { 1, 1438, 1158, 475, 565, -249, -565 }, // veggie_onion_idle_0003
    { 2,  507,  569, 479, 559, -253, -561 }, // veggie_onion_idle_0005
    { 4,  946,    2, 491, 550, -265, -545 }, // veggie_onion_idle_0007
    { 5,    2,    2, 490, 535, -267, -527 }, // veggie_onion_idle_0009
    { 3,  452, 1118, 486, 552, -262, -551 }, // veggie_onion_idle_0011
    { 4, 1439,    2, 477, 550, -259, -550 }, // veggie_onion_idle_0013
    { 4,    2,    2, 477, 551, -258, -550 }, // veggie_onion_idle_0015
    { 6, 1481,    2, 434, 463, -234, -463 }, // veggie_onion_cry_0015
    { 6, 1044,    2, 435, 465, -234, -461 }, // veggie_onion_cry_0016
    { 6,    2,  939, 432, 453, -232, -459 }, // veggie_onion_cry_0017
    { 6, 1303,  939, 432, 450, -233, -453 }, // veggie_onion_cry_0018
    { 6,  923,  474, 431, 454, -230, -454 }, // veggie_onion_cry_0019
    { 6,  870,  939, 431, 452, -230, -451 }, // veggie_onion_cry_0020
    { 6,  521, 1394, 436, 448, -232, -446 }, // veggie_onion_cry_0021
    { 6,  959, 1394, 432, 448, -232, -451 }, // veggie_onion_cry_0022
    { 8,  697, 1540,  41,  73,  -21,  -37 }, // veggie_onion_tear_drop_a_0001
    { 8,  740, 1540,  40,  71,  -20,  -36 }, // veggie_onion_tear_drop_a_0002
    { 8,  994, 1540,  41,  68,  -21,  -34 }, // veggie_onion_tear_drop_a_0003
    { 8,  453, 1540,  44,  76,  -22,  -38 }, // veggie_onion_tear_drop_pink_0001
    { 8,  605, 1540,  43,  74,  -22,  -37 }, // veggie_onion_tear_drop_pink_0002
    { 8,  650, 1540,  45,  73,  -23,  -37 }, // veggie_onion_tear_drop_pink_0003
    { 0,    2,    2, 406, 646, -212, -666 }, // veggie_onion_intro_0001
    { 0,    2,  650, 465, 597, -246, -683 }, // veggie_onion_intro_0002
    { 1, 1401,  587, 466, 567, -247, -717 }, // veggie_onion_intro_0003
    { 1,  432,  587, 469, 568, -247, -739 }, // veggie_onion_intro_0004
    { 1,  469,    2, 456, 579, -241, -719 }, // veggie_onion_intro_0005
    { 0, 1422, 1249, 455, 584, -236, -699 }, // veggie_onion_intro_0006
    { 0,  410,    2, 433, 623, -226, -668 }, // veggie_onion_intro_0007
    { 5, 1513,    2, 520, 528, -267, -528 }, // veggie_onion_intro_0008
    { 5, 1005,    2, 506, 532, -264, -532 }, // veggie_onion_intro_0009
    { 4,  956, 1106, 492, 544, -257, -544 }, // veggie_onion_intro_0010
    { 3, 1398, 1118, 479, 551, -256, -550 }, // veggie_onion_intro_0011
    { 3,    2,    2, 464, 557, -246, -561 }, // veggie_onion_intro_0012
    { 3,  940, 1118, 456, 552, -242, -558 }, // veggie_onion_intro_0013
    { 3, 1497,  561, 458, 553, -246, -559 }, // veggie_onion_intro_0014
    { 3,  468,    2, 459, 557, -245, -560 }, // veggie_onion_intro_0015
    { 3, 1436,    2, 455, 556, -246, -558 }, // veggie_onion_intro_0016
    { 4,  481,    2, 463, 551, -245, -557 }, // veggie_onion_intro_0017
    { 3, 1029,  561, 466, 553, -248, -560 }, // veggie_onion_intro_0018
    { 3,    2, 1118, 448, 553, -241, -562 }, // veggie_onion_intro_0019
    { 1,    2,  587, 428, 569, -228, -571 }, // veggie_onion_intro_0020
    { 4,    2, 1106, 454, 547, -244, -553 }, // veggie_onion_intro_0021
    { 4,  966,  555, 455, 548, -244, -554 }, // veggie_onion_intro_0022
    { 4,  512,  555, 452, 549, -242, -554 }, // veggie_onion_intro_0023
    { 2, 1502,  569, 472, 558, -249, -559 }, // veggie_onion_intro_0024
    { 0, 1291,    2, 444, 601, -246, -604 }, // veggie_onion_death_0001
    { 0, 1376,  650, 450, 593, -245, -597 }, // veggie_onion_death_0003
    { 4,  458, 1106, 496, 546, -264, -553 }, // veggie_onion_death_0005
    { 5,  494,    2, 509, 532, -266, -536 }, // veggie_onion_death_0007
    { 5, 1039,  539, 532, 516, -274, -523 }, // veggie_onion_death_0009
    { 5,    2,  539, 519, 528, -276, -530 }, // veggie_onion_death_0011
    { 1,  954, 1158, 482, 565, -270, -568 }, // veggie_onion_death_0013
    { 1,    2,    2, 465, 583, -264, -595 }, // veggie_onion_death_0015
    { 0,  845,    2, 444, 602, -247, -605 }, // veggie_onion_death_leave_0001
    { 0,  923,  650, 451, 594, -246, -581 }, // veggie_onion_death_leave_0003
    { 4, 1423,  555, 497, 547, -265, -518 }, // veggie_onion_death_leave_0005
    { 5,  916, 1069, 510, 505, -267, -479 }, // veggie_onion_death_leave_0007
    { 6,    2,    2, 532, 470, -274, -442 }, // veggie_onion_death_leave_0009
    { 6,    2, 1394, 517, 449, -277, -423 }, // veggie_onion_death_leave_0011
    { 6,  438,  474, 483, 458, -271, -429 }, // veggie_onion_death_leave_0013
    { 6, 1356,  474, 466, 453, -265, -423 }, // veggie_onion_death_leave_0015
    { 7,    2,    2, 439, 426, -247, -397 }, // veggie_onion_death_leave_0017
    { 7,    2, 1243, 431, 381, -246, -352 }, // veggie_onion_death_leave_0019
    { 7,    2, 1626, 404, 297, -233, -268 }, // veggie_onion_death_leave_0021
    { 8,  574,    2, 335, 236, -206, -207 }, // veggie_onion_death_leave_0023
    { 8,    2,  247, 216, 180, -102, -151 }, // veggie_onion_death_leave_0025
    { 8, 1003,  742, 121, 140, -101, -111 }, // veggie_onion_death_leave_0027
    { 8,  394, 1292,  92, 125,  -70,  -96 }, // veggie_onion_death_leave_0029
    { 8, 1686, 1419,  95,  99,  -74,  -70 }, // veggie_onion_death_leave_0031
    { 7,    2,  838, 659, 403,  -17, -421 }, // veggie_onion_tears_loop_0001
    { 7,  443,    2, 662, 407,  -20, -421 }, // veggie_onion_tears_loop_0002
    { 7,  663,  838, 655, 401,  -13, -421 }, // veggie_onion_tears_loop_0003
    { 7, 1107,    2, 655, 407,  -13, -421 }, // veggie_onion_tears_loop_0004
    { 8,  761, 1160,  73, 129,  -18, -135 }, // veggie_onion_tears_intro_0001
    { 7,  408, 1626, 318, 293,  -17, -304 }, // veggie_onion_tears_intro_0002
    { 7,    2,  430, 489, 406,  -14, -421 }, // veggie_onion_tears_intro_0003
    { 7, 1156,  430, 625, 404,  -14, -421 }, // veggie_onion_tears_intro_0004
    { 7,  493,  430, 661, 405,  -19, -421 }, // veggie_onion_tears_intro_0005
    { 7,  435, 1243, 646, 379,   -4, -421 }, // veggie_onion_tears_outro_0001
    { 7,  728, 1626, 607, 281,   35, -421 }, // veggie_onion_tears_outro_0002
    { 8,    2,    2, 570, 243,   72, -421 }, // veggie_onion_tears_outro_0003
    { 8,  220,  247, 434, 169,  208, -421 }, // veggie_onion_tears_outro_0004
    { 8,    2, 1540, 342,  94,  271, -397 }, // veggie_onion_tears_outro_0005
    { 8,    2, 1292, 199, 125,  344, -397 }, // veggie_onion_tears_outro_0006
    { 8,  203, 1292, 189, 125,  372, -395 }, // veggie_onion_tears_outro_0007
    { 1,    2, 1158, 452, 566, -247, -567 }, // veggie_onion_cry_0001
    { 2,    2,    2, 449, 565, -246, -568 }, // veggie_onion_cry_0003
    { 2, 1418, 1131, 461, 558, -252, -560 }, // veggie_onion_cry_0005
    { 1,  927,    2, 478, 574, -248, -572 }, // veggie_onion_cry_0007
    { 2,  453,    2, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 2,    2, 1131, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 5, 1573,  539, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 0,  480, 1249, 466, 588, -248, -590 }, // veggie_onion_bashful_0001
    { 0,  469,  650, 452, 597, -244, -603 }, // veggie_onion_bashful_0003
    { 0,    2, 1249, 476, 591, -250, -597 }, // veggie_onion_bashful_0005
    { 2,  988,  569, 512, 558, -249, -563 }, // veggie_onion_bashful_0007
    { 4,    2,  555, 508, 549, -251, -553 }, // veggie_onion_bashful_0009
    { 3,  929,    2, 505, 556, -251, -549 }, // veggie_onion_bashful_0011
    { 1,  456, 1158, 496, 565, -248, -561 }, // veggie_onion_bashful_0013
    { 3,  518,  561, 509, 553, -252, -556 }, // veggie_onion_bashful_leave_0001
    { 3,    2,  561, 514, 555, -256, -551 }, // veggie_onion_bashful_leave_0003
    { 2,    2,  569, 503, 560, -251, -547 }, // veggie_onion_bashful_leave_0005
    { 1,  903,  587, 496, 567, -248, -544 }, // veggie_onion_bashful_leave_0007
    { 4, 1450, 1106, 506, 540, -252, -514 }, // veggie_onion_bashful_leave_0009
    { 5,  523,  539, 514, 523, -256, -494 }, // veggie_onion_bashful_leave_0011
    { 5, 1428, 1069, 509, 500, -252, -471 }, // veggie_onion_bashful_leave_0013
    { 6,  536,    2, 506, 466, -252, -438 }, // veggie_onion_bashful_leave_0015
    { 6, 1393, 1394, 497, 446, -249, -417 }, // veggie_onion_bashful_leave_0017
    { 7, 1320,  838, 499, 399, -247, -370 }, // veggie_onion_bashful_leave_0019
    { 7, 1083, 1243, 486, 349, -233, -320 }, // veggie_onion_bashful_leave_0021
    { 7, 1571, 1243, 386, 305, -211, -276 }, // veggie_onion_bashful_leave_0023
    { 7, 1337, 1626, 290, 251, -157, -222 }, // veggie_onion_bashful_leave_0025
    { 8, 1362,    2, 180, 196, -115, -167 }, // veggie_onion_bashful_leave_0027
    { 8,  889,  742, 112, 142, -109, -113 }, // veggie_onion_bashful_leave_0029
    { 8, 1037, 1540,  58,  58, -111,  -30 }, // veggie_onion_bashful_leave_0031
    { 5,    2, 1069, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 2,  474, 1131, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 2,  959,    2, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 1, 1407,    2, 478, 574, -248, -572 }, // veggie_onion_cry_0007
    { 2, 1465,    2, 504, 563, -246, -565 }, // veggie_onion_cry_0009
    { 2,  946, 1131, 470, 558, -243, -559 }, // veggie_onion_cry_0011
    { 5,  459, 1069, 455, 511, -246, -511 }, // veggie_onion_cry_0013
    { 6,    2,  474, 434, 463, -234, -463 }, // veggie_onion_cry_0015
    { 6,  436,  939, 432, 453, -232, -459 }, // veggie_onion_cry_0017
    { 8,  782, 1540,  52,  70,  -26,  -35 }, // veggie_onion_tear_drop_death_a_0001
    { 8, 1552, 1419, 132, 100,  -66,  -50 }, // veggie_onion_tear_drop_death_a_0003
    { 8,  836, 1160, 193, 128,  -97,  -64 }, // veggie_onion_tear_drop_death_a_0005
    { 8, 1514,  742, 222, 138, -111,  -69 }, // veggie_onion_tear_drop_death_a_0007
    { 8,  917, 1540,  75,  68,  -38,  -34 }, // veggie_onion_tear_drop_death_pink_0001
    { 8,  346, 1540, 105,  76,  -53,  -38 }, // veggie_onion_tear_drop_death_pink_0002
    { 8, 1135, 1419, 134, 110,  -67,  -55 }, // veggie_onion_tear_drop_death_pink_0003
    { 8, 1218, 1292, 169, 123,  -85,  -62 }, // veggie_onion_tear_drop_death_pink_0004
    { 8, 1667,  886, 195, 134,  -98,  -67 }, // veggie_onion_tear_drop_death_pink_0005
    { 8, 1463, 1160, 209, 127, -105,  -64 }, // veggie_onion_tear_drop_death_pink_0006
    { 8,  836, 1540,  79,  69,  -35,  -33 }, // veggie_onion_tear_drop_death_b_0001
    { 8,  499, 1540, 104,  75,  -45,  -28 }, // veggie_onion_tear_drop_death_b_0002
    { 8, 1271, 1419, 133, 108,  -69,  -42 }, // veggie_onion_tear_drop_death_b_0003
    { 8, 1389, 1292, 169, 123,  -89,  -45 }, // veggie_onion_tear_drop_death_b_0004
    { 8, 1814, 1025, 194, 132, -104,  -49 }, // veggie_onion_tear_drop_death_b_0005
    { 8, 1674, 1160, 208, 127, -111,  -41 }, // veggie_onion_tear_drop_death_b_0006
    { 8, 1438,  886, 227, 134, -120,  -43 }, // veggie_onion_tear_drop_death_b_0007
    { 8, 1097, 1540,  93,  48,  -45,   -9 }, // veggie_onion_tear_drop_death_c_0001
    { 8, 1406, 1419, 144, 102,  -52,  -55 }, // veggie_onion_tear_drop_death_c_0002
    { 8, 1783, 1419, 142,  96,  -71,  -29 }, // veggie_onion_tear_drop_death_c_0003
    { 8, 1560, 1292, 184, 121,  -88,  -38 }, // veggie_onion_tear_drop_death_c_0004
    { 8,  779,  886, 209, 136, -103,  -43 }, // veggie_onion_tear_drop_death_c_0005
    { 8,  847,  588, 220, 145, -110,  -49 }, // veggie_onion_tear_drop_death_c_0006
    { 8, 1584, 1025, 228, 132, -113,  -32 }, // veggie_onion_tear_drop_death_c_0007
    { 8,  391,  886, 386, 136, -225, -174 }, // arms_veggie_onion_idle_0001
    { 8, 1126,  742, 386, 139, -227, -178 }, // arms_veggie_onion_idle_0002
    { 8,  393, 1025, 383, 133, -220, -178 }, // arms_veggie_onion_idle_0003
    { 8,    2,  886, 387, 137, -222, -177 }, // arms_veggie_onion_idle_0004
    { 8,    2, 1025, 389, 133, -226, -172 }, // arms_veggie_onion_idle_0005
    { 8, 1198, 1025, 384, 132, -224, -161 }, // arms_veggie_onion_idle_0006
    { 8,  751, 1419, 382, 110, -209, -135 }, // arms_veggie_onion_idle_0007
    { 8,  375, 1419, 374, 113, -192, -127 }, // arms_veggie_onion_idle_0008
    { 8, 1555,  429, 459, 153, -230, -166 }, // arms_veggie_onion_intro_0008
    { 8,  990,  886, 446, 134, -227, -140 }, // arms_veggie_onion_intro_0009
    { 8,  778, 1025, 418, 132, -224, -132 }, // arms_veggie_onion_intro_0010
    { 8,    2,  588, 391, 152, -199, -158 }, // arms_veggie_onion_intro_0011
    { 8,  786,  429, 382, 156, -195, -167 }, // arms_veggie_onion_intro_0012
    { 8,  656,  247, 382, 162, -191, -174 }, // arms_veggie_onion_intro_0013
    { 8,  393,  429, 391, 156, -192, -170 }, // arms_veggie_onion_intro_0014
    { 8, 1040,  247, 386, 159, -186, -168 }, // arms_veggie_onion_intro_0015
    { 8, 1428,  247, 387, 158, -198, -169 }, // arms_veggie_onion_intro_0016
    { 8,    2,  429, 389, 157, -197, -168 }, // arms_veggie_onion_intro_0017
    { 8, 1170,  429, 383, 155, -194, -169 }, // arms_veggie_onion_intro_0018
    { 8, 1510,  588, 370, 144, -189, -157 }, // arms_veggie_onion_intro_0019
    { 8,  381, 1160, 378, 129, -188, -142 }, // arms_veggie_onion_intro_0020
    { 8,  852, 1292, 364, 123, -187, -158 }, // arms_veggie_onion_intro_0021
    { 8,    2, 1419, 371, 119, -187, -157 }, // arms_veggie_onion_intro_0022
    { 8,  488, 1292, 362, 124, -186, -159 }, // arms_veggie_onion_intro_0023
    { 8,    2, 1160, 377, 130, -204, -163 }, // arms_veggie_onion_intro_0024
    { 8, 1031, 1160, 430, 127, -231, -135 }, // arms_veggie_onion_bashful_0001
    { 8,  446,  742, 441, 142, -235, -143 }, // arms_veggie_onion_bashful_0002
    { 8, 1069,  588, 439, 144, -233, -149 }, // arms_veggie_onion_bashful_0003
    { 8,    2,  742, 442, 142, -227, -155 }, // arms_veggie_onion_bashful_0004
    { 8,  395,  588, 450, 145, -221, -166 }, // arms_veggie_onion_bashful_0005
    { 8, 1544,    2, 461, 182, -204, -221 }, // arms_veggie_onion_bashful_0006
    { 8,  911,    2, 449, 204, -183, -264 }, // arms_veggie_onion_bashful_0007
};
