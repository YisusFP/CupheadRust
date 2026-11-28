#pragma once
#include "atlas_types.h"

const int POTATO_ATLAS_PAGES = 5;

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

static const SpriteFrame POTATO_FRAMES[91] = {
    { 2,    2,    2, 642, 510, -187, -510 }, // veggie_potato_idle_0001
    { 2,    2,  514, 616, 506, -159, -506 }, // veggie_potato_idle_0002
    { 2, 1324, 1022, 616, 495, -157, -495 }, // veggie_potato_idle_0003
    { 2,    2, 1523, 619, 488, -160, -484 }, // veggie_potato_idle_0004
    { 2, 1135, 1523, 618, 480, -159, -474 }, // veggie_potato_idle_0005
    { 1,  544,    2, 535, 532, -171, -526 }, // veggie_potato_shoot_001
    { 0, 1323, 1172, 683, 532, -162, -525 }, // veggie_potato_shoot_002
    { 1, 1081,    2, 539, 528, -152, -525 }, // veggie_potato_shoot_003
    { 0,  780, 1172, 541, 533, -149, -526 }, // veggie_potato_shoot_004
    { 1,    2,    2, 540, 532, -145, -525 }, // veggie_potato_shoot_005
    { 1,  574,  536, 528, 522, -145, -515 }, // veggie_potato_shoot_006
    { 2,  623, 1523, 510, 484, -139, -481 }, // veggie_potato_shoot_007
    { 3,  971,  480, 447, 469,  -88, -461 }, // veggie_potato_shoot_008
    { 4, 1584,    2, 449, 447,  -69, -437 }, // veggie_potato_shoot_009
    { 4, 1010,    2, 572, 452, -105, -446 }, // veggie_potato_shoot_0010
    { 3,  638, 1420, 597, 460, -109, -449 }, // veggie_potato_shoot_0011
    { 3,    2, 1420, 634, 460, -127, -450 }, // veggie_potato_shoot_0012
    { 3, 1237, 1420, 653, 455, -142, -447 }, // veggie_potato_shoot_0013
    { 3,    2,  953, 625, 465, -117, -457 }, // veggie_potato_shoot_0014
    { 3,    2,    2, 616, 476, -113, -465 }, // veggie_potato_shoot_0015
    { 3, 1260,    2, 609, 474, -108, -461 }, // veggie_potato_shoot_0016
    { 3,    2,  480, 565, 471,  -70, -457 }, // veggie_potato_shoot_0017
    { 3,  629,  953, 599, 461, -112, -446 }, // veggie_potato_shoot_0018
    { 4,  407,    2, 601, 452, -121, -437 }, // veggie_potato_shoot_0019
    { 3, 1420,  480, 611, 466, -136, -451 }, // veggie_potato_shoot_0020
    { 2, 1002,  514, 617, 505, -146, -494 }, // veggie_potato_shoot_0021
    { 1,    2, 1060, 622, 515, -157, -506 }, // veggie_potato_shoot_0022
    { 4,  671, 1500, 132, 138,  -66,  -69 }, // veggie_potato_shot_0001
    { 4, 1063, 1500, 134, 130,  -67,  -65 }, // veggie_potato_shot_0002
    { 4,  117, 1683, 123, 117,  -62,  -59 }, // veggie_potato_shot_0003
    { 4,  491, 1683, 111, 115,  -56,  -58 }, // veggie_potato_shot_0004
    { 4,    2, 1683, 113, 123,  -57,  -62 }, // veggie_potato_shot_0005
    { 4,  242, 1683, 126, 115,  -63,  -58 }, // veggie_potato_shot_0006
    { 4, 1817, 1500, 116, 124,  -58,  -62 }, // veggie_potato_shot_0007
    { 4,  370, 1683, 119, 115,  -60,  -58 }, // veggie_potato_shot_0008
    { 4,  604, 1683, 130, 112,  -65,  -56 }, // veggie_potato_shot_pink_0001
    { 4, 1199, 1500, 127, 130,  -64,  -65 }, // veggie_potato_shot_pink_0002
    { 4,  805, 1500, 125, 136,  -63,  -68 }, // veggie_potato_shot_pink_0003
    { 4,  932, 1500, 129, 132,  -65,  -66 }, // veggie_potato_shot_pink_0004
    { 4,  172,  880, 315, 346,   -1, -331 }, // veggie_potato_intro_0001
    { 0, 1232,  606, 323, 551,    4, -536 }, // veggie_potato_intro_0002
    { 2,  620,  514, 380, 506,  -19, -558 }, // veggie_potato_intro_0003
    { 1,  626, 1060, 588, 515, -129, -555 }, // veggie_potato_intro_0004
    { 1, 1216, 1060, 636, 512, -131, -544 }, // veggie_potato_intro_0005
    { 2,  622, 1022, 700, 496, -180, -506 }, // veggie_potato_intro_0006
    { 3, 1230,  953, 663, 460, -172, -460 }, // veggie_potato_intro_0007
    { 3,  620,    2, 638, 475, -161, -476 }, // veggie_potato_intro_0008
    { 2,    2, 1022, 618, 499, -155, -500 }, // veggie_potato_intro_0009
    { 2, 1267,    2, 616, 507, -156, -506 }, // veggie_potato_intro_0010
    { 2,  646,    2, 619, 510, -160, -508 }, // veggie_potato_intro_0011
    { 0,    2, 1172, 383, 544,  -33, -526 }, // veggie_potato_death_0001
    { 0,  398,  606, 439, 562,  -39, -539 }, // veggie_potato_death_0002
    { 0,  806,    2, 567, 574,  -40, -550 }, // veggie_potato_death_0003
    { 0,  404,    2, 400, 586,  -37, -563 }, // veggie_potato_death_0004
    { 0, 1375,    2, 392, 572,  -35, -551 }, // veggie_potato_death_0005
    { 0,    2,  606, 394, 564,  -35, -543 }, // veggie_potato_death_0006
    { 0,    2,    2, 400, 602,  -28, -583 }, // veggie_potato_death_0007
    { 0,  839,  606, 391, 551,  -37, -528 }, // veggie_potato_leave_0000
    { 0,  387, 1172, 391, 535,  -37, -512 }, // veggie_potato_leave_0002
    { 1,    2,  536, 570, 522,  -44, -499 }, // veggie_potato_leave_0004
    { 1, 1104,  536, 395, 520,  -37, -498 }, // veggie_potato_leave_0006
    { 0, 1557,  606, 403, 547,  -31, -524 }, // veggie_potato_leave_0008
    { 3,  569,  480, 400, 470,  -37, -447 }, // veggie_potato_leave_0010
    { 4,    2,    2, 403, 454,  -40, -431 }, // veggie_potato_leave_0012
    { 4,    2,  458, 384, 420,  -27, -398 }, // veggie_potato_leave_0014
    { 4,  388,  458, 370, 400,  -16, -378 }, // veggie_potato_leave_0016
    { 4, 1130,  458, 534, 378,   -7, -355 }, // veggie_potato_leave_0018
    { 4,  708,  880, 360, 335,   -3, -312 }, // veggie_potato_leave_0020
    { 4, 1666,  458, 368, 354,    4, -330 }, // veggie_potato_leave_0022
    { 4, 1197,  880, 359, 295,    4, -272 }, // veggie_potato_leave_0024
    { 4,    2, 1235, 324, 263,   39, -240 }, // veggie_potato_leave_0026
    { 4, 1531, 1235, 326, 184,   31, -161 }, // veggie_potato_leave_0028
    { 4,    2, 1500, 331, 181,   23, -159 }, // veggie_potato_leave_0030
    { 4, 1328, 1500, 487, 124,   39, -102 }, // veggie_potato_leave_0032
    { 4,  736, 1683, 139,  46,   76,  -23 }, // veggie_potato_leave_0034
    { 4,  474, 1500,  80, 157, -113,  -63 }, // veggie_potato_shoot_fx_0001
    { 4, 1892,  880, 145, 270, -191, -126 }, // veggie_potato_shoot_fx_0003
    { 4,  489,  880, 217, 339, -274, -167 }, // veggie_potato_shoot_fx_0005
    { 4, 1070,  880, 125, 301, -203, -153 }, // veggie_potato_shoot_fx_0007
    { 4,    2,  880, 168, 353, -243, -180 }, // veggie_potato_shoot_fx_0009
    { 4,  953,  458, 175, 384, -266, -187 }, // veggie_potato_shoot_fx_0011
    { 4,  760,  458, 191, 399, -284, -203 }, // veggie_potato_shoot_fx_0013
    { 4,  335, 1500, 137, 157,  -69,  -79 }, // veggie_potato_shot_death_0001
    { 4, 1104, 1235, 216, 214, -108, -107 }, // veggie_potato_shot_death_0003
    { 4, 1558,  880, 332, 285, -166, -143 }, // veggie_potato_shot_death_0005
    { 4,  328, 1235, 300, 256, -150, -128 }, // veggie_potato_shot_death_0007
    { 4,  556, 1500, 113, 146,  -57,  -73 }, // veggie_potato_shot_pink_death_0001
    { 4, 1859, 1235, 161, 184,  -81,  -92 }, // veggie_potato_shot_pink_death_0002
    { 4, 1322, 1235, 207, 214, -104, -107 }, // veggie_potato_shot_pink_death_0003
    { 4,  881, 1235, 221, 226, -111, -113 }, // veggie_potato_shot_pink_death_0004
    { 4,  630, 1235, 249, 239, -125, -120 }, // veggie_potato_shot_pink_death_0005
};
