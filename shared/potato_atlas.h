#pragma once
#include "atlas_types.h"

const int POTATO_ATLAS_PAGES = 6;

enum PotatoAnim {
    POTATO_IDLE = 0,
    POTATO_SHOOT = 1,
    POTATO_SHOT = 2,
    POTATO_PINK = 3,
    POTATO_INTRO = 4,
    POTATO_DEATH = 5,
    POTATO_LEAVE = 6,
    POTATO_SPIT_FX = 7,
    POTATO_SHOT_DIE = 8,
    POTATO_PINK_DIE = 9,
    POTATO_ANIM_COUNT = 10
};

static const SpriteAnimDef POTATO_ANIMS[POTATO_ANIM_COUNT] = {
    {   0,  5, 12.0f, true  }, // POTATO_IDLE
    {   5, 22, 24.0f, false }, // POTATO_SHOOT
    {  27,  8, 18.0f, true  }, // POTATO_SHOT
    {  35,  4, 14.0f, true  }, // POTATO_PINK
    {  39, 11, 24.0f, false }, // POTATO_INTRO
    {  50,  7, 16.0f, true  }, // POTATO_DEATH
    {  57, 18, 12.3f, false }, // POTATO_LEAVE
    {  75,  7, 12.0f, false }, // POTATO_SPIT_FX
    {  82,  4, 16.0f, false }, // POTATO_SHOT_DIE
    {  86,  5, 24.0f, false }, // POTATO_PINK_DIE
};

#ifndef __PSP__
static const SpriteFrame POTATO_FRAMES[118] = {
    { 2,    2,    2, 642, 510, -186, -346 }, // veggie_potato_idle_0001
    { 2,    2,  514, 616, 506, -159, -342 }, // veggie_potato_idle_0002
    { 2, 1324, 1022, 616, 495, -157, -331 }, // veggie_potato_idle_0003
    { 2,    2, 1523, 619, 488, -161, -321 }, // veggie_potato_idle_0004
    { 2, 1135, 1523, 618, 480, -158, -310 }, // veggie_potato_idle_0005
    { 1,  544,    2, 535, 532, -173, -364 }, // veggie_potato_shoot_001
    { 0, 1323, 1172, 683, 532, -164, -363 }, // veggie_potato_shoot_002
    { 1, 1081,    2, 539, 528, -153, -363 }, // veggie_potato_shoot_003
    { 0,  780, 1172, 541, 533, -151, -364 }, // veggie_potato_shoot_004
    { 1,    2,    2, 540, 532, -147, -363 }, // veggie_potato_shoot_005
    { 1,  574,  536, 528, 522, -147, -353 }, // veggie_potato_shoot_006
    { 2,  623, 1523, 510, 484, -140, -319 }, // veggie_potato_shoot_007
    { 3,  971,  480, 447, 469,  -89, -299 }, // veggie_potato_shoot_008
    { 4, 1584,    2, 449, 447,  -71, -275 }, // veggie_potato_shoot_009
    { 4, 1010,    2, 572, 452, -107, -284 }, // veggie_potato_shoot_0010
    { 3,  638, 1420, 597, 460, -111, -287 }, // veggie_potato_shoot_0011
    { 3,    2, 1420, 634, 460, -129, -288 }, // veggie_potato_shoot_0012
    { 3, 1237, 1420, 653, 455, -144, -285 }, // veggie_potato_shoot_0013
    { 3,    2,  953, 625, 465, -119, -295 }, // veggie_potato_shoot_0014
    { 3,    2,    2, 616, 476, -115, -303 }, // veggie_potato_shoot_0015
    { 3, 1260,    2, 609, 474, -110, -299 }, // veggie_potato_shoot_0016
    { 3,    2,  480, 565, 471,  -72, -295 }, // veggie_potato_shoot_0017
    { 3,  629,  953, 599, 461, -113, -284 }, // veggie_potato_shoot_0018
    { 4,  407,    2, 601, 452, -123, -275 }, // veggie_potato_shoot_0019
    { 3, 1420,  480, 611, 466, -137, -289 }, // veggie_potato_shoot_0020
    { 2, 1002,  514, 617, 505, -148, -333 }, // veggie_potato_shoot_0021
    { 1,    2, 1060, 622, 515, -159, -344 }, // veggie_potato_shoot_0022
    { 4,  671, 1500, 132, 138,  -59,  -71 }, // veggie_potato_shot_0001
    { 4, 1063, 1500, 134, 130,  -67,  -63 }, // veggie_potato_shot_0002
    { 4,  117, 1683, 123, 117,  -68,  -63 }, // veggie_potato_shot_0003
    { 4,  491, 1683, 111, 115,  -56,  -60 }, // veggie_potato_shot_0004
    { 4,    2, 1683, 113, 123,  -57,  -61 }, // veggie_potato_shot_0005
    { 4,  242, 1683, 126, 115,  -71,  -63 }, // veggie_potato_shot_0006
    { 4, 1817, 1500, 116, 124,  -63,  -62 }, // veggie_potato_shot_0007
    { 4,  370, 1683, 119, 115,  -60,  -58 }, // veggie_potato_shot_0008
    { 4,  604, 1683, 130, 112,  -57,  -61 }, // veggie_potato_shot_pink_0001
    { 4, 1199, 1500, 127, 130,  -54,  -76 }, // veggie_potato_shot_pink_0002
    { 4,  805, 1500, 125, 136,  -50,  -82 }, // veggie_potato_shot_pink_0003
    { 4,  932, 1500, 129, 132,  -55,  -78 }, // veggie_potato_shot_pink_0004
    { 4,  172,  880, 315, 346,   -1, -167 }, // veggie_potato_intro_0001
    { 0, 1232,  606, 323, 551,    5, -372 }, // veggie_potato_intro_0002
    { 2,  620,  514, 380, 506,  -18, -394 }, // veggie_potato_intro_0003
    { 1,  626, 1060, 588, 515, -127, -391 }, // veggie_potato_intro_0004
    { 1, 1216, 1060, 636, 512, -130, -380 }, // veggie_potato_intro_0005
    { 2,  622, 1022, 700, 496, -179, -342 }, // veggie_potato_intro_0006
    { 3, 1230,  953, 663, 460, -171, -297 }, // veggie_potato_intro_0007
    { 3,  620,    2, 638, 475, -161, -312 }, // veggie_potato_intro_0008
    { 2,    2, 1022, 618, 499, -154, -337 }, // veggie_potato_intro_0009
    { 2, 1267,    2, 616, 507, -155, -343 }, // veggie_potato_intro_0010
    { 2,  646,    2, 619, 510, -159, -346 }, // veggie_potato_intro_0011
    { 0,    2, 1172, 383, 544,  -34, -362 }, // veggie_potato_death_0001
    { 0,  398,  606, 439, 562,  -38, -375 }, // veggie_potato_death_0002
    { 0,  806,    2, 567, 574,  -42, -387 }, // veggie_potato_death_0003
    { 0,  404,    2, 400, 586,  -37, -399 }, // veggie_potato_death_0004
    { 0, 1375,    2, 392, 572,  -34, -387 }, // veggie_potato_death_0005
    { 0,    2,  606, 394, 564,  -34, -379 }, // veggie_potato_death_0006
    { 0,    2,    2, 400, 602,  -27, -419 }, // veggie_potato_death_0007
    { 0,  839,  606, 391, 551,  -37, -365 }, // veggie_potato_leave_0000
    { 0,  387, 1172, 391, 535,  -38, -349 }, // veggie_potato_leave_0002
    { 1,    2,  536, 570, 522,  -44, -335 }, // veggie_potato_leave_0004
    { 1, 1104,  536, 395, 520,  -37, -334 }, // veggie_potato_leave_0006
    { 0, 1557,  606, 403, 547,  -30, -359 }, // veggie_potato_leave_0008
    { 3,  569,  480, 400, 470,  -37, -283 }, // veggie_potato_leave_0010
    { 4,    2,    2, 403, 454,  -39, -268 }, // veggie_potato_leave_0012
    { 4,    2,  458, 384, 420,  -26, -233 }, // veggie_potato_leave_0014
    { 4,  388,  458, 370, 400,  -15, -214 }, // veggie_potato_leave_0016
    { 4, 1130,  458, 534, 378,   -8, -191 }, // veggie_potato_leave_0018
    { 4,  708,  880, 360, 335,   -3, -149 }, // veggie_potato_leave_0020
    { 4, 1666,  458, 368, 354,    5, -167 }, // veggie_potato_leave_0022
    { 4, 1197,  880, 359, 295,    3, -109 }, // veggie_potato_leave_0024
    { 4,    2, 1235, 324, 263,   39,  -76 }, // veggie_potato_leave_0026
    { 4, 1531, 1235, 326, 184,   31,    4 }, // veggie_potato_leave_0028
    { 4,    2, 1500, 331, 181,   24,    6 }, // veggie_potato_leave_0030
    { 4, 1328, 1500, 487, 124,   38,   64 }, // veggie_potato_leave_0032
    { 4,  736, 1683, 139,  46,   77,  141 }, // veggie_potato_leave_0034
    { 4,  474, 1500,  80, 157, -112,  -62 }, // veggie_potato_shoot_fx_0001
    { 4, 1892,  880, 145, 270, -190, -125 }, // veggie_potato_shoot_fx_0003
    { 4,  489,  880, 217, 339, -273, -167 }, // veggie_potato_shoot_fx_0005
    { 4, 1070,  880, 125, 301, -203, -152 }, // veggie_potato_shoot_fx_0007
    { 4,    2,  880, 168, 353, -243, -179 }, // veggie_potato_shoot_fx_0009
    { 4,  953,  458, 175, 384, -267, -186 }, // veggie_potato_shoot_fx_0011
    { 4,  760,  458, 191, 399, -284, -201 }, // veggie_potato_shoot_fx_0013
    { 4,  335, 1500, 137, 157,  -69,  -85 }, // veggie_potato_shot_death_0001
    { 4, 1104, 1235, 216, 214, -102, -104 }, // veggie_potato_shot_death_0003
    { 4, 1558,  880, 332, 285, -145, -138 }, // veggie_potato_shot_death_0005
    { 4,  328, 1235, 300, 256, -125, -167 }, // veggie_potato_shot_death_0007
    { 4,  556, 1500, 113, 146,  -56,  -82 }, // veggie_potato_shot_pink_death_0001
    { 4, 1859, 1235, 161, 184,  -85,  -92 }, // veggie_potato_shot_pink_death_0002
    { 4, 1322, 1235, 207, 214, -108, -107 }, // veggie_potato_shot_pink_death_0003
    { 4,  881, 1235, 221, 226, -123, -109 }, // veggie_potato_shot_pink_death_0004
    { 4,  630, 1235, 249, 239, -135, -123 }, // veggie_potato_shot_pink_death_0005
    { 5,    2,  428, 394, 552,   -39,  -366 }, // veggie_potato_leave_0001
    { 5,    2, 1515, 444, 530,   -41,  -342 }, // veggie_potato_leave_0003
    { 5,  410,  956, 407, 522,   -43,  -334 }, // veggie_potato_leave_0005
    { 5,  398,  428, 403, 526,   -39,  -338 }, // veggie_potato_leave_0007
    { 5,    2,  982, 406, 531,   -32,  -344 }, // veggie_potato_leave_0009
    { 5,  448, 1480, 398, 462,   -39,  -274 }, // veggie_potato_leave_0011
    { 5,    2,    2, 556, 424,   -28,  -237 }, // veggie_potato_leave_0013
    { 5,  803,  228, 386, 426,   -31,  -238 }, // veggie_potato_leave_0015
    { 5,  848, 1461, 368, 388,    -9,  -201 }, // veggie_potato_leave_0017
    { 5, 1012,  656, 367, 374,    -3,  -186 }, // veggie_potato_leave_0019
    { 5, 1554,    2, 363, 304,     1,  -117 }, // veggie_potato_leave_0021
    { 5, 1181, 1032, 371, 364,     3,  -177 }, // veggie_potato_leave_0023
    { 5, 1191,  328, 326, 279,    34,   -91 }, // veggie_potato_leave_0025
    { 5,  560,    2, 495, 224,    34,   -37 }, // veggie_potato_leave_0027
    { 5,  848, 1851, 334, 180,    22,     7 }, // veggie_potato_leave_0029
    { 5, 1184, 1851, 330, 155,    30,    33 }, // veggie_potato_leave_0031
    { 5, 1218, 1731, 220, 103,    60,    85 }, // veggie_potato_leave_0033
    { 5, 1057,    2, 104, 223,  -145,   -97 }, // veggie_potato_shoot_fx_0002
    { 5, 1381,  609, 198, 319,  -247,  -154 }, // veggie_potato_shoot_fx_0004
    { 5, 1797,  308, 234, 273,  -300,  -138 }, // veggie_potato_shoot_fx_0006
    { 5, 1218, 1398, 139, 331,  -221,  -167 }, // veggie_potato_shoot_fx_0008
    { 5, 1010, 1060, 169, 378,  -261,  -183 }, // veggie_potato_shoot_fx_0010
    { 5,  819, 1060, 189, 399,  -280,  -195 }, // veggie_potato_shoot_fx_0012
    { 5,  819,  656, 191, 402,  -285,  -201 }, // veggie_potato_shoot_fx_0014
    { 5,  560,  228, 168, 168,   -73,   -88 }, // veggie_potato_shot_death_0002
    { 5, 1519,  328, 276, 245,  -129,  -118 }, // veggie_potato_shot_death_0004
    { 5, 1191,    2, 347, 324,  -155,  -156 }, // veggie_potato_shot_death_0006
};
#endif
