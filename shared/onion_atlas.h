#pragma once
#include "atlas_types.h"

const int ONION_ATLAS_PAGES = 13;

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

#ifndef __PSP__
static const SpriteFrame ONION_FRAMES[259] = {
    { 0,  948, 1249, 472, 587, -248, -422 }, // veggie_onion_idle_0001
    { 1, 1438, 1158, 475, 565, -248, -399 }, // veggie_onion_idle_0003
    { 2,  507,  569, 479, 559, -252, -395 }, // veggie_onion_idle_0005
    { 4,  946,    2, 491, 550, -264, -379 }, // veggie_onion_idle_0007
    { 5,    2,    2, 490, 535, -266, -362 }, // veggie_onion_idle_0009
    { 3,  452, 1118, 486, 552, -261, -386 }, // veggie_onion_idle_0011
    { 4, 1439,    2, 477, 550, -258, -384 }, // veggie_onion_idle_0013
    { 4,    2,    2, 477, 551, -257, -384 }, // veggie_onion_idle_0015
    { 6, 1481,    2, 434, 463, -233, -297 }, // veggie_onion_cry_0015
    { 6, 1044,    2, 435, 465, -233, -296 }, // veggie_onion_cry_0016
    { 6,    2,  939, 432, 453, -230, -294 }, // veggie_onion_cry_0017
    { 6, 1303,  939, 432, 450, -231, -287 }, // veggie_onion_cry_0018
    { 6,  923,  474, 431, 454, -229, -289 }, // veggie_onion_cry_0019
    { 6,  870,  939, 431, 452, -229, -285 }, // veggie_onion_cry_0020
    { 6,  521, 1394, 436, 448, -231, -280 }, // veggie_onion_cry_0021
    { 6,  959, 1394, 432, 448, -230, -285 }, // veggie_onion_cry_0022
    { 8,  697, 1540,  41,  73,  -20,  -35 }, // veggie_onion_tear_drop_a_0001
    { 8,  740, 1540,  40,  71,  -19,  -34 }, // veggie_onion_tear_drop_a_0002
    { 8,  994, 1540,  41,  68,  -19,  -32 }, // veggie_onion_tear_drop_a_0003
    { 8,  453, 1540,  44,  76,  -20,  -35 }, // veggie_onion_tear_drop_pink_0001
    { 8,  605, 1540,  43,  74,  -19,  -34 }, // veggie_onion_tear_drop_pink_0002
    { 8,  650, 1540,  45,  73,  -20,  -34 }, // veggie_onion_tear_drop_pink_0003
    { 0,    2,    2, 406, 646, -210, -500 }, // veggie_onion_intro_0001
    { 0,    2,  650, 465, 597, -245, -518 }, // veggie_onion_intro_0002
    { 1, 1401,  587, 466, 567, -246, -551 }, // veggie_onion_intro_0003
    { 1,  432,  587, 469, 568, -246, -573 }, // veggie_onion_intro_0004
    { 1,  469,    2, 456, 579, -240, -554 }, // veggie_onion_intro_0005
    { 0, 1422, 1249, 455, 584, -235, -533 }, // veggie_onion_intro_0006
    { 0,  410,    2, 433, 623, -226, -502 }, // veggie_onion_intro_0007
    { 5, 1513,    2, 520, 528, -266, -362 }, // veggie_onion_intro_0008
    { 5, 1005,    2, 506, 532, -262, -366 }, // veggie_onion_intro_0009
    { 4,  956, 1106, 492, 544, -256, -378 }, // veggie_onion_intro_0010
    { 3, 1398, 1118, 479, 551, -255, -385 }, // veggie_onion_intro_0011
    { 3,    2,    2, 464, 557, -245, -395 }, // veggie_onion_intro_0012
    { 3,  940, 1118, 456, 552, -240, -392 }, // veggie_onion_intro_0013
    { 3, 1497,  561, 458, 553, -245, -393 }, // veggie_onion_intro_0014
    { 3,  468,    2, 459, 557, -244, -394 }, // veggie_onion_intro_0015
    { 3, 1436,    2, 455, 556, -244, -392 }, // veggie_onion_intro_0016
    { 4,  481,    2, 463, 551, -244, -391 }, // veggie_onion_intro_0017
    { 3, 1029,  561, 466, 553, -246, -394 }, // veggie_onion_intro_0018
    { 3,    2, 1118, 448, 553, -240, -397 }, // veggie_onion_intro_0019
    { 1,    2,  587, 428, 569, -227, -406 }, // veggie_onion_intro_0020
    { 4,    2, 1106, 454, 547, -243, -387 }, // veggie_onion_intro_0021
    { 4,  966,  555, 455, 548, -243, -388 }, // veggie_onion_intro_0022
    { 4,  512,  555, 452, 549, -241, -388 }, // veggie_onion_intro_0023
    { 2, 1502,  569, 472, 558, -248, -394 }, // veggie_onion_intro_0024
    { 0, 1291,    2, 444, 601, -244, -438 }, // veggie_onion_death_0001
    { 0, 1376,  650, 450, 593, -244, -432 }, // veggie_onion_death_0003
    { 4,  458, 1106, 496, 546, -263, -387 }, // veggie_onion_death_0005
    { 5,  494,    2, 509, 532, -265, -370 }, // veggie_onion_death_0007
    { 5, 1039,  539, 532, 516, -272, -357 }, // veggie_onion_death_0009
    { 5,    2,  539, 519, 528, -274, -364 }, // veggie_onion_death_0011
    { 1,  954, 1158, 482, 565, -268, -403 }, // veggie_onion_death_0013
    { 1,    2,    2, 465, 583, -262, -429 }, // veggie_onion_death_0015
    { 0,  845,    2, 444, 602, -245, -440 }, // veggie_onion_death_leave_0001
    { 0,  923,  650, 451, 594, -245, -415 }, // veggie_onion_death_leave_0003
    { 4, 1423,  555, 497, 547, -264, -353 }, // veggie_onion_death_leave_0005
    { 5,  916, 1069, 510, 505, -266, -313 }, // veggie_onion_death_leave_0007
    { 6,    2,    2, 532, 470, -273, -276 }, // veggie_onion_death_leave_0009
    { 6,    2, 1394, 517, 449, -276, -257 }, // veggie_onion_death_leave_0011
    { 6,  438,  474, 483, 458, -269, -263 }, // veggie_onion_death_leave_0013
    { 6, 1356,  474, 466, 453, -263, -258 }, // veggie_onion_death_leave_0015
    { 7,    2,    2, 439, 426, -245, -232 }, // veggie_onion_death_leave_0017
    { 7,    2, 1243, 431, 381, -244, -186 }, // veggie_onion_death_leave_0019
    { 7,    2, 1626, 404, 297, -231, -103 }, // veggie_onion_death_leave_0021
    { 8,  574,    2, 335, 236, -204,  -41 }, // veggie_onion_death_leave_0023
    { 8,    2,  247, 216, 180, -101,   15 }, // veggie_onion_death_leave_0025
    { 8, 1003,  742, 121, 140,  -99,   55 }, // veggie_onion_death_leave_0027
    { 8,  394, 1292,  92, 125,  -68,   70 }, // veggie_onion_death_leave_0029
    { 8, 1686, 1419,  95,  99,  -73,   96 }, // veggie_onion_death_leave_0031
    { 7,    2,  838, 659, 403,  -17, -421 }, // veggie_onion_tears_loop_0001
    { 7,  443,    2, 662, 407,  -20, -422 }, // veggie_onion_tears_loop_0002
    { 7,  663,  838, 655, 401,  -13, -421 }, // veggie_onion_tears_loop_0003
    { 7, 1107,    2, 655, 407,  -13, -421 }, // veggie_onion_tears_loop_0004
    { 8,  761, 1160,  73, 129,  -17, -135 }, // veggie_onion_tears_intro_0001
    { 7,  408, 1626, 318, 293,  -18, -304 }, // veggie_onion_tears_intro_0002
    { 7,    2,  430, 489, 406,  -14, -421 }, // veggie_onion_tears_intro_0003
    { 7, 1156,  430, 625, 404,  -14, -421 }, // veggie_onion_tears_intro_0004
    { 7,  493,  430, 661, 405,  -18, -421 }, // veggie_onion_tears_intro_0005
    { 7,  435, 1243, 646, 379,   -4, -421 }, // veggie_onion_tears_outro_0001
    { 7,  728, 1626, 607, 281,   35, -421 }, // veggie_onion_tears_outro_0002
    { 8,    2,    2, 570, 243,   73, -421 }, // veggie_onion_tears_outro_0003
    { 8,  220,  247, 434, 169,  208, -421 }, // veggie_onion_tears_outro_0004
    { 8,    2, 1540, 342,  94,  270, -397 }, // veggie_onion_tears_outro_0005
    { 8,    2, 1292, 199, 125,  347, -396 }, // veggie_onion_tears_outro_0006
    { 8,  203, 1292, 189, 125,  375, -395 }, // veggie_onion_tears_outro_0007
    { 1,    2, 1158, 452, 566, -246, -401 }, // veggie_onion_cry_0001
    { 2,    2,    2, 449, 565, -245, -402 }, // veggie_onion_cry_0003
    { 2, 1418, 1131, 461, 558, -252, -395 }, // veggie_onion_cry_0005
    { 1,  927,    2, 478, 574, -247, -406 }, // veggie_onion_cry_0007
    { 2,  453,    2, 504, 563, -245, -400 }, // veggie_onion_cry_0009
    { 2,    2, 1131, 470, 558, -243, -394 }, // veggie_onion_cry_0011
    { 5, 1573,  539, 455, 511, -245, -345 }, // veggie_onion_cry_0013
    { 0,  480, 1249, 466, 588, -247, -424 }, // veggie_onion_bashful_0001
    { 0,  469,  650, 452, 597, -243, -437 }, // veggie_onion_bashful_0003
    { 0,    2, 1249, 476, 591, -250, -432 }, // veggie_onion_bashful_0005
    { 2,  988,  569, 512, 558, -249, -397 }, // veggie_onion_bashful_0007
    { 4,    2,  555, 508, 549, -250, -387 }, // veggie_onion_bashful_0009
    { 3,  929,    2, 505, 556, -250, -383 }, // veggie_onion_bashful_0011
    { 1,  456, 1158, 496, 565, -247, -396 }, // veggie_onion_bashful_0013
    { 3,  518,  561, 509, 553, -251, -391 }, // veggie_onion_bashful_leave_0001
    { 3,    2,  561, 514, 555, -255, -386 }, // veggie_onion_bashful_leave_0003
    { 2,    2,  569, 503, 560, -250, -382 }, // veggie_onion_bashful_leave_0005
    { 1,  903,  587, 496, 567, -248, -379 }, // veggie_onion_bashful_leave_0007
    { 4, 1450, 1106, 506, 540, -251, -348 }, // veggie_onion_bashful_leave_0009
    { 5,  523,  539, 514, 523, -255, -328 }, // veggie_onion_bashful_leave_0011
    { 5, 1428, 1069, 509, 500, -251, -305 }, // veggie_onion_bashful_leave_0013
    { 6,  536,    2, 506, 466, -251, -272 }, // veggie_onion_bashful_leave_0015
    { 6, 1393, 1394, 497, 446, -248, -252 }, // veggie_onion_bashful_leave_0017
    { 7, 1320,  838, 499, 399, -246, -205 }, // veggie_onion_bashful_leave_0019
    { 7, 1083, 1243, 486, 349, -232, -155 }, // veggie_onion_bashful_leave_0021
    { 7, 1571, 1243, 386, 305, -211, -110 }, // veggie_onion_bashful_leave_0023
    { 7, 1337, 1626, 290, 251, -156,  -57 }, // veggie_onion_bashful_leave_0025
    { 8, 1362,    2, 180, 196, -115,   -1 }, // veggie_onion_bashful_leave_0027
    { 8,  889,  742, 112, 142, -108,   53 }, // veggie_onion_bashful_leave_0029
    { 8, 1037, 1540,  58,  58, -109,  136 }, // veggie_onion_bashful_leave_0031
    { 5,    2, 1069, 455, 511, -245, -345 }, // veggie_onion_cry_0013
    { 2,  474, 1131, 470, 558, -243, -394 }, // veggie_onion_cry_0011
    { 2,  959,    2, 504, 563, -245, -400 }, // veggie_onion_cry_0009
    { 1, 1407,    2, 478, 574, -247, -406 }, // veggie_onion_cry_0007
    { 2, 1465,    2, 504, 563, -245, -400 }, // veggie_onion_cry_0009
    { 2,  946, 1131, 470, 558, -243, -394 }, // veggie_onion_cry_0011
    { 5,  459, 1069, 455, 511, -245, -345 }, // veggie_onion_cry_0013
    { 6,    2,  474, 434, 463, -233, -297 }, // veggie_onion_cry_0015
    { 6,  436,  939, 432, 453, -230, -294 }, // veggie_onion_cry_0017
    { 8,  782, 1540,  52,  70,  -26,  -54 }, // veggie_onion_tear_drop_death_a_0001
    { 8, 1552, 1419, 132, 100,  -66,  -56 }, // veggie_onion_tear_drop_death_a_0003
    { 8,  836, 1160, 193, 128, -100,  -65 }, // veggie_onion_tear_drop_death_a_0005
    { 8, 1514,  742, 222, 138, -118,  -63 }, // veggie_onion_tear_drop_death_a_0007
    { 8,  917, 1540,  75,  68,  -35,  -54 }, // veggie_onion_tear_drop_death_pink_0001
    { 8,  346, 1540, 105,  76,  -47,  -48 }, // veggie_onion_tear_drop_death_pink_0002
    { 8, 1135, 1419, 134, 110,  -70,  -63 }, // veggie_onion_tear_drop_death_pink_0003
    { 8, 1218, 1292, 169, 123,  -89,  -64 }, // veggie_onion_tear_drop_death_pink_0004
    { 8, 1667,  886, 195, 134, -105,  -70 }, // veggie_onion_tear_drop_death_pink_0005
    { 8, 1463, 1160, 209, 127, -113,  -60 }, // veggie_onion_tear_drop_death_pink_0006
    { 8,  836, 1540,  79,  69,  -36,  -54 }, // veggie_onion_tear_drop_death_b_0001
    { 8,  499, 1540, 104,  75,  -47,  -49 }, // veggie_onion_tear_drop_death_b_0002
    { 8, 1271, 1419, 133, 108,  -71,  -63 }, // veggie_onion_tear_drop_death_b_0003
    { 8, 1389, 1292, 169, 123,  -90,  -66 }, // veggie_onion_tear_drop_death_b_0004
    { 8, 1814, 1025, 194, 132, -105,  -70 }, // veggie_onion_tear_drop_death_b_0005
    { 8, 1674, 1160, 208, 127, -112,  -62 }, // veggie_onion_tear_drop_death_b_0006
    { 8, 1438,  886, 227, 134, -122,  -64 }, // veggie_onion_tear_drop_death_b_0007
    { 8, 1097, 1540,  93,  48,  -47,  -30 }, // veggie_onion_tear_drop_death_c_0001
    { 8, 1406, 1419, 144, 102,  -53,  -76 }, // veggie_onion_tear_drop_death_c_0002
    { 8, 1783, 1419, 142,  96,  -73,  -50 }, // veggie_onion_tear_drop_death_c_0003
    { 8, 1560, 1292, 184, 121,  -90,  -59 }, // veggie_onion_tear_drop_death_c_0004
    { 8,  779,  886, 209, 136, -104,  -64 }, // veggie_onion_tear_drop_death_c_0005
    { 8,  847,  588, 220, 145, -111,  -70 }, // veggie_onion_tear_drop_death_c_0006
    { 8, 1584, 1025, 228, 132, -114,  -53 }, // veggie_onion_tear_drop_death_c_0007
    { 8,  391,  886, 386, 136, -225,  -10 }, // arms_veggie_onion_idle_0001
    { 8, 1126,  742, 386, 139, -227,  -14 }, // arms_veggie_onion_idle_0002
    { 8,  393, 1025, 383, 133, -220,  -14 }, // arms_veggie_onion_idle_0003
    { 8,    2,  886, 387, 137, -222,  -13 }, // arms_veggie_onion_idle_0004
    { 8,    2, 1025, 389, 133, -226,   -8 }, // arms_veggie_onion_idle_0005
    { 8, 1198, 1025, 384, 132, -224,    3 }, // arms_veggie_onion_idle_0006
    { 8,  751, 1419, 382, 110, -209,   29 }, // arms_veggie_onion_idle_0007
    { 8,  375, 1419, 374, 113, -192,   37 }, // arms_veggie_onion_idle_0008
    { 8, 1555,  429, 459, 153, -230,   -2 }, // arms_veggie_onion_intro_0008
    { 8,  990,  886, 446, 134, -227,   24 }, // arms_veggie_onion_intro_0009
    { 8,  778, 1025, 418, 132, -224,   32 }, // arms_veggie_onion_intro_0010
    { 8,    2,  588, 391, 152, -200,    6 }, // arms_veggie_onion_intro_0011
    { 8,  786,  429, 382, 156, -195,   -3 }, // arms_veggie_onion_intro_0012
    { 8,  656,  247, 382, 162, -191,  -10 }, // arms_veggie_onion_intro_0013
    { 8,  393,  429, 391, 156, -192,   -6 }, // arms_veggie_onion_intro_0014
    { 8, 1040,  247, 386, 159, -186,   -4 }, // arms_veggie_onion_intro_0015
    { 8, 1428,  247, 387, 158, -198,   -5 }, // arms_veggie_onion_intro_0016
    { 8,    2,  429, 389, 157, -197,   -4 }, // arms_veggie_onion_intro_0017
    { 8, 1170,  429, 383, 155, -194,   -5 }, // arms_veggie_onion_intro_0018
    { 8, 1510,  588, 370, 144, -190,    7 }, // arms_veggie_onion_intro_0019
    { 8,  381, 1160, 378, 129, -188,   22 }, // arms_veggie_onion_intro_0020
    { 8,  852, 1292, 364, 123, -187,    6 }, // arms_veggie_onion_intro_0021
    { 8,    2, 1419, 371, 119, -187,    7 }, // arms_veggie_onion_intro_0022
    { 8,  488, 1292, 362, 124, -186,    5 }, // arms_veggie_onion_intro_0023
    { 8,    2, 1160, 377, 130, -205,    1 }, // arms_veggie_onion_intro_0024
    { 8, 1031, 1160, 430, 127, -232,   29 }, // arms_veggie_onion_bashful_0001
    { 8,  446,  742, 441, 142, -235,   21 }, // arms_veggie_onion_bashful_0002
    { 8, 1069,  588, 439, 144, -233,   15 }, // arms_veggie_onion_bashful_0003
    { 8,    2,  742, 442, 142, -228,    9 }, // arms_veggie_onion_bashful_0004
    { 8,  395,  588, 450, 145, -222,   -2 }, // arms_veggie_onion_bashful_0005
    { 8, 1544,    2, 461, 182, -204,  -57 }, // arms_veggie_onion_bashful_0006
    { 8,  911,    2, 449, 204, -183, -100 }, // arms_veggie_onion_bashful_0007
    { 10,  568, 1135, 484, 560,  -257,  -391 }, // veggie_onion_idle_0006
    { 9, 1376, 1145, 475, 566,  -250,  -401 }, // veggie_onion_idle_0002
    { 9,    2,    2, 478, 652,  -247,  -488 }, // veggie_onion_idle_0004
    { 11, 1502,  531, 504, 526,  -268,  -350 }, // veggie_onion_idle_0008
    { 11,    2, 1119, 485, 554,  -264,  -383 }, // veggie_onion_idle_0010
    { 11,    2,    2, 479, 557,  -259,  -387 }, // veggie_onion_idle_0012
    { 11,    2,  561, 486, 556,  -263,  -387 }, // veggie_onion_idle_0014
    { 10,    2,    2, 456, 566,  -250,  -402 }, // veggie_onion_cry_0006
    { 10,  456,  570, 450, 563,  -246,  -401 }, // veggie_onion_cry_0002
    { 10,    2,  570, 452, 566,  -246,  -403 }, // veggie_onion_cry_0004
    { 11,  489, 1119, 464, 541,  -244,  -371 }, // veggie_onion_cry_0012
    { 11, 1008,  542, 448, 493,  -241,  -325 }, // veggie_onion_cry_0014
    { 10, 1473,    2, 477, 558,  -248,  -394 }, // veggie_onion_cry_0010
    { 9,  934,    2, 477, 571,  -246,  -402 }, // veggie_onion_cry_0008
    { 9,  445,  656, 449, 598,  -245,  -434 }, // veggie_onion_death_0002
    { 9, 1413,    2, 477, 570,  -253,  -407 }, // veggie_onion_death_0004
    { 11,  995,    2, 505, 538,  -264,  -379 }, // veggie_onion_death_0006
    { 9,  482,    2, 450, 596,  -246,  -425 }, // veggie_onion_death_leave_0002
    { 9,  896,  600, 478, 572,  -254,  -384 }, // veggie_onion_death_leave_0004
    { 11, 1502,    2, 506, 527,  -265,  -333 }, // veggie_onion_death_leave_0006
    { 10,    2, 1138, 564, 493,  -314,  -298 }, // veggie_onion_death_leave_0008
    { 11,  955, 1099, 525, 464,  -274,  -269 }, // veggie_onion_death_leave_0010
    { 12,  520,    2, 498, 455,  -273,  -260 }, // veggie_onion_death_leave_0012
    { 12, 1020,    2, 475, 458,  -267,  -263 }, // veggie_onion_death_leave_0014
    { 12,  520,  459, 454, 441,  -255,  -246 }, // veggie_onion_death_leave_0016
    { 12,    2,  487, 439, 404,  -246,  -209 }, // veggie_onion_death_leave_0018
    { 10,  499, 1697, 435, 340,  -244,  -145 }, // veggie_onion_death_leave_0020
    { 10, 1307, 1680, 368, 268,  -204,   -73 }, // veggie_onion_death_leave_0022
    { 9, 1412, 1713, 423, 212,  -314,   -17 }, // veggie_onion_death_leave_0024
    { 11,    2, 1675, 215, 164,   -96,    31 }, // veggie_onion_death_leave_0026
    { 9, 1914,  177,  99, 131,   -80,    64 }, // veggie_onion_death_leave_0028
    { 9, 1642, 1927,  99, 115,   -75,    80 }, // veggie_onion_death_leave_0030
    { 9, 1412, 1966,  94,  76,   -69,   119 }, // veggie_onion_death_leave_0032
    { 9,    2,  656, 441, 610,  -236,  -445 }, // veggie_onion_bashful_0002
    { 9,    2, 1268, 458, 599,  -244,  -437 }, // veggie_onion_bashful_0004
    { 9,  462, 1256, 503, 580,  -247,  -417 }, // veggie_onion_bashful_0006
    { 10, 1418, 1121, 512, 557,  -256,  -394 }, // veggie_onion_bashful_0008
    { 10, 1473,  562, 514, 557,  -255,  -388 }, // veggie_onion_bashful_0010
    { 10,  460,    2, 504, 561,  -250,  -390 }, // veggie_onion_bashful_0012
    { 11,  483,    2, 510, 555,  -252,  -392 }, // veggie_onion_bashful_leave_0002
    { 10,  908,  565, 508, 559,  -252,  -381 }, // veggie_onion_bashful_leave_0004
    { 9, 1413,  574, 499, 569,  -249,  -386 }, // veggie_onion_bashful_leave_0006
    { 10,  966,    2, 505, 559,  -251,  -364 }, // veggie_onion_bashful_leave_0008
    { 11,  490,  559, 516, 538,  -256,  -343 }, // veggie_onion_bashful_leave_0010
    { 11, 1482, 1059, 511, 518,  -252,  -323 }, // veggie_onion_bashful_leave_0012
    { 12,    2,    2, 516, 483,  -256,  -290 }, // veggie_onion_bashful_leave_0014
    { 11,  955, 1579, 505, 458,  -251,  -263 }, // veggie_onion_bashful_leave_0016
    { 11, 1462, 1579, 499, 429,  -249,  -234 }, // veggie_onion_bashful_leave_0018
    { 10,    2, 1633, 495, 371,  -239,  -176 }, // veggie_onion_bashful_leave_0020
    { 9,  967, 1713, 443, 330,  -219,  -135 }, // veggie_onion_bashful_leave_0022
    { 10, 1054, 1126, 362, 283,  -204,   -88 }, // veggie_onion_bashful_leave_0024
    { 10, 1677, 1680, 224, 221,  -120,   -26 }, // veggie_onion_bashful_leave_0026
    { 9, 1892,    2, 144, 173,  -110,    22 }, // veggie_onion_bashful_leave_0028
    { 9, 1743, 1927,  79, 100,  -113,    93 }, // veggie_onion_bashful_leave_0030
    { 9,  754,  600,  47,  32,  -103,   161 }, // veggie_onion_bashful_leave_0032
    { 9, 1210, 1638,  89,  68,   -43,   -40 }, // veggie_onion_tear_drop_death_a_0002
    { 9, 1853, 1145, 173, 123,   -90,   -64 }, // veggie_onion_tear_drop_death_a_0004
    { 9, 1837, 1713, 207, 139,  -110,   -68 }, // veggie_onion_tear_drop_death_a_0006
    { 9,  967, 1469, 370, 128,  -184,    15 }, // arms_veggie_onion_idle_0009
    { 10,  936, 1697, 369, 138,  -171,    -3 }, // arms_veggie_onion_idle_0010
    { 9,  967, 1323, 370, 144,  -169,   -12 }, // arms_veggie_onion_idle_0011
    { 9,    2, 1869, 375, 148,  -161,   -17 }, // arms_veggie_onion_idle_0012
    { 10,  936, 1837, 366, 149,  -163,   -18 }, // arms_veggie_onion_idle_0013
    { 9,  379, 1869, 373, 148,  -161,   -20 }, // arms_veggie_onion_idle_0014
    { 9,  967, 1174, 370, 147,  -161,   -18 }, // arms_veggie_onion_idle_0015
    { 9,  896, 1209,  66,  43,   -74,   -64 }, // veggie_onion_intro_dirt_0001
    { 9,  896, 1174,  68,  33,   -24,   -58 }, // veggie_onion_intro_dirt_0002
    { 9,  738, 1838, 105,  29,   -44,   -56 }, // veggie_onion_intro_dirt_0003
    { 9, 1220, 1599, 152,  36,   -52,   -61 }, // veggie_onion_intro_dirt_0004
    { 9, 1412, 1927, 228,  37,   -93,   -59 }, // veggie_onion_intro_dirt_0005
    { 10, 1054, 1411, 257, 219,  -104,  -237 }, // veggie_onion_intro_dirt_0006
    { 9,  967, 1599, 251,  37,   -86,   -56 }, // veggie_onion_intro_dirt_0007
    { 9, 1853, 1270, 169,  44,  -131,   -62 }, // veggie_onion_intro_dirt_0008
    { 9,  967, 1672, 230,  32,  -146,   -54 }, // veggie_onion_intro_dirt_0009
    { 9,  462, 1838, 274,  29,  -158,   -53 }, // veggie_onion_intro_dirt_0010
    { 9,  967, 1638, 241,  32,  -115,   -54 }, // veggie_onion_intro_dirt_0011
    { 9,  482,  600, 270,  33,  -141,   -49 }, // veggie_onion_intro_dirt_0012
    { 9,  445, 1256,  10,  10,  -150,   -32 }, // veggie_onion_intro_dirt_0013
};
#endif
