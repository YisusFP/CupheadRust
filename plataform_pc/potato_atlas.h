#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_phase1.py (escala Steam 1280x720)

const int POTATO_ATLAS_PAGES = 4;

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
    {  0,  5, 12.0f, true  }, // POTATO_IDLE
    {  5, 11, 16.0f, false }, // POTATO_SHOOT
    { 16,  8, 18.0f, true  }, // POTATO_SHOT
    { 24,  4, 14.0f, true  }, // POTATO_PINK
    { 28, 11, 24.0f, false }, // POTATO_INTRO
    { 39,  7, 16.0f, true  }, // POTATO_DEATH
    { 46, 18, 12.3f, false }, // POTATO_LEAVE
    { 64,  7, 12.0f, false }, // POTATO_SPIT_FX
    { 71,  4, 16.0f, false }, // POTATO_SHOT_DIE
    { 75,  5, 24.0f, false }, // POTATO_PINK_DIE
};

static const SpriteFrame POTATO_FRAMES[80] = {
    { 0, 1400,   2, 642, 510, -187, -510 }, // veggie_potato_idle_0001
    { 1,   2,   2, 616, 506, -159, -506 }, // veggie_potato_idle_0002
    { 1, 620,   2, 616, 495, -157, -495 }, // veggie_potato_idle_0003
    { 0, 1305, 991, 619, 488, -160, -484 }, // veggie_potato_idle_0004
    { 0, 623, 1546, 618, 480, -159, -474 }, // veggie_potato_idle_0005
    { 0, 704,   2, 694, 527, -171, -526 }, // veggie_potato_shoot_001
    { 2, 542, 1119, 535, 527, -152, -524 }, // veggie_potato_shoot_003
    { 2,   2, 1075, 538, 528, -147, -524 }, // veggie_potato_shoot_005
    { 3,   2,   2, 507, 482, -140, -480 }, // veggie_potato_shoot_007
    { 3, 511,   2, 446, 442,  -69, -436 }, // veggie_potato_shoot_009
    { 1, 1234, 955, 594, 458, -109, -448 }, // veggie_potato_shoot_0011
    { 0,   2, 962, 650, 456, -143, -451 }, // veggie_potato_shoot_0013
    { 1, 620, 499, 612, 475, -113, -464 }, // veggie_potato_shoot_0015
    { 2, 574,   2, 564, 466,  -69, -456 }, // veggie_potato_shoot_0017
    { 1, 1234, 506, 598, 447, -121, -436 }, // veggie_potato_shoot_0019
    { 1, 1238,   2, 614, 502, -147, -494 }, // veggie_potato_shoot_0021
    { 2, 336, 1731, 132, 138,  -66,  -69 }, // veggie_potato_shot_0001
    { 2, 407, 526, 134, 130,  -67,  -65 }, // veggie_potato_shot_0002
    { 2, 407, 907, 123, 117,  -62,  -59 }, // veggie_potato_shot_0003
    { 2, 1354, 1879, 111, 115,  -56,  -58 }, // veggie_potato_shot_0004
    { 0, 1926, 1265, 113, 123,  -57,  -62 }, // veggie_potato_shot_0005
    { 2, 407, 790, 126, 115,  -63,  -58 }, // veggie_potato_shot_0006
    { 0, 1926, 1139, 116, 124,  -58,  -62 }, // veggie_potato_shot_0007
    { 2, 1869, 1119, 119, 115,  -60,  -58 }, // veggie_potato_shot_0008
    { 0,   2, 1932, 130, 112,  -65,  -56 }, // veggie_potato_shot_pink_0001
    { 2, 407, 658, 127, 130,  -64,  -65 }, // veggie_potato_shot_pink_0002
    { 2, 336, 1871, 125, 136,  -63,  -68 }, // veggie_potato_shot_pink_0003
    { 2, 1223, 1879, 129, 132,  -65,  -66 }, // veggie_potato_shot_pink_0004
    { 3, 388, 1466, 315, 346,   -1, -331 }, // veggie_potato_intro_0001
    { 2, 574, 470, 323, 551,    4, -536 }, // veggie_potato_intro_0002
    { 3,   2, 486, 380, 506,  -19, -558 }, // veggie_potato_intro_0003
    { 1,   2, 1415, 588, 515, -129, -555 }, // veggie_potato_intro_0004
    { 0, 667, 531, 636, 512, -131, -544 }, // veggie_potato_intro_0005
    { 0,   2,   2, 700, 496, -180, -506 }, // veggie_potato_intro_0006
    { 0,   2, 500, 663, 460, -172, -460 }, // veggie_potato_intro_0007
    { 0, 1400, 514, 638, 475, -161, -476 }, // veggie_potato_intro_0008
    { 0, 654, 1045, 618, 499, -155, -500 }, // veggie_potato_intro_0009
    { 0, 1274, 1481, 616, 507, -156, -506 }, // veggie_potato_intro_0010
    { 0,   2, 1420, 619, 510, -160, -508 }, // veggie_potato_intro_0011
    { 2, 899, 568, 383, 544,  -33, -526 }, // veggie_potato_death_0001
    { 2, 1536,   2, 439, 562,  -39, -539 }, // veggie_potato_death_0002
    { 1, 994, 1415, 567, 574,  -40, -550 }, // veggie_potato_death_0003
    { 1, 592, 1415, 400, 586,  -37, -563 }, // veggie_potato_death_0004
    { 1, 1563, 1415, 392, 572,  -35, -551 }, // veggie_potato_death_0005
    { 2, 1140,   2, 394, 564,  -35, -543 }, // veggie_potato_death_0006
    { 1,   2, 510, 400, 602,  -28, -583 }, // veggie_potato_death_0007
    { 2, 1536, 566, 391, 551,  -37, -528 }, // veggie_potato_leave_0000
    { 2, 1079, 1114, 391, 535,  -37, -512 }, // veggie_potato_leave_0002
    { 2,   2,   2, 570, 522,  -44, -499 }, // veggie_potato_leave_0004
    { 2, 1472, 1119, 395, 520,  -37, -498 }, // veggie_potato_leave_0006
    { 2,   2, 526, 403, 547,  -31, -524 }, // veggie_potato_leave_0008
    { 3,   2, 994, 400, 470,  -37, -447 }, // veggie_potato_leave_0010
    { 3, 384, 486, 403, 454,  -40, -431 }, // veggie_potato_leave_0012
    { 3,   2, 1466, 384, 420,  -27, -398 }, // veggie_potato_leave_0014
    { 2, 1472, 1641, 370, 400,  -16, -378 }, // veggie_potato_leave_0016
    { 1, 404, 976, 534, 378,   -7, -355 }, // veggie_potato_leave_0018
    { 2, 861, 1651, 360, 335,   -3, -312 }, // veggie_potato_leave_0020
    { 2, 491, 1651, 368, 354,    4, -330 }, // veggie_potato_leave_0022
    { 1,   2, 1114, 359, 295,    4, -272 }, // veggie_potato_leave_0024
    { 3, 404, 1128, 324, 263,   39, -240 }, // veggie_potato_leave_0026
    { 3, 404, 942, 326, 184,   31, -161 }, // veggie_potato_leave_0028
    { 3, 388, 1814, 331, 181,   23, -159 }, // veggie_potato_leave_0030
    { 2,   2, 1605, 487, 124,   39, -102 }, // veggie_potato_leave_0032
    { 0, 1243, 1990, 139,  46,   76,  -23 }, // veggie_potato_leave_0034
    { 0, 1305, 531,  80, 157, -113,  -63 }, // veggie_potato_shoot_fx_0001
    { 1, 404, 510, 145, 270, -191, -126 }, // veggie_potato_shoot_fx_0003
    { 1, 940, 976, 217, 339, -274, -167 }, // veggie_potato_shoot_fx_0005
    { 0, 1892, 1481, 125, 301, -203, -153 }, // veggie_potato_shoot_fx_0007
    { 1, 1834, 789, 168, 353, -243, -180 }, // veggie_potato_shoot_fx_0009
    { 1, 1854, 403, 175, 384, -266, -187 }, // veggie_potato_shoot_fx_0011
    { 1, 1854,   2, 191, 399, -284, -203 }, // veggie_potato_shoot_fx_0013
    { 0, 1892, 1784, 137, 157,  -69,  -79 }, // veggie_potato_shot_death_0001
    { 1, 1830, 1144, 216, 214, -108, -107 }, // veggie_potato_shot_death_0003
    { 2,   2, 1731, 332, 285, -166, -143 }, // veggie_potato_shot_death_0005
    { 3, 705, 1393, 300, 256, -150, -128 }, // veggie_potato_shot_death_0007
    { 0, 1926, 991, 113, 146,  -57,  -73 }, // veggie_potato_shot_pink_death_0001
    { 1, 404, 782, 161, 184,  -81,  -92 }, // veggie_potato_shot_pink_death_0002
    { 2, 1284, 809, 207, 214, -104, -107 }, // veggie_potato_shot_pink_death_0003
    { 2, 1223, 1651, 221, 226, -111, -113 }, // veggie_potato_shot_pink_death_0004
    { 2, 1284, 568, 249, 239, -125, -120 }, // veggie_potato_shot_pink_death_0005
};
