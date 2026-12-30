#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_shared.py

const int DIRT_ATLAS_PAGES = 3;

enum DirtAnim {
    DIRT_SHAKE = 0,
    DIRT_FRONT = 1,
    DIRT_BACK = 2,
    DIRT_ANIM_COUNT = 3
};

static const SpriteAnimDef DIRT_ANIMS[DIRT_ANIM_COUNT] = {
    {  0,  5, 12.0f, true  }, // DIRT_SHAKE
    {  5, 13, 24.0f, false }, // DIRT_FRONT
    { 18, 11, 24.0f, false }, // DIRT_BACK
};

#ifndef __PSP__
static const SpriteFrame DIRT_FRAMES[30] = {
    { 0, 1569,   2, 411, 500,  -23, -282 }, // veggie_potato_ground_burst_front_0001
    { 1, 1067,   2, 530, 182,  -98,   35 }, // veggie_potato_ground_burst_front_0002
    { 1, 539, 515, 522, 203,  -95,   16 }, // veggie_potato_ground_burst_front_0003
    { 0, 1112, 1756, 531, 219,  -98,    0 }, // veggie_potato_ground_burst_front_0004
    { 1, 1061, 762, 519, 238,  -94,  -19 }, // veggie_potato_ground_burst_front_0005
    { 1, 1067, 508, 524, 252,  -97,  -33 }, // veggie_potato_ground_burst_front_0006
    { 1, 539, 720, 520, 284,  -99,  -65 }, // veggie_potato_ground_burst_front_0007
    { 1, 1067, 186, 526, 320,  -99,  -93 }, // veggie_potato_ground_burst_front_0008
    { 1, 535,   2, 530, 511, -101, -283 }, // veggie_potato_ground_burst_front_0009
    { 1,   2, 584, 535, 562, -101, -364 }, // veggie_potato_ground_burst_front_0010
    { 1,   2,   2, 531, 580,  -93, -381 }, // veggie_potato_ground_burst_front_0011
    { 0, 698, 1151, 551, 603, -102, -375 }, // veggie_potato_ground_burst_front_0012
    { 0, 1251, 722, 590, 596, -121, -371 }, // veggie_potato_ground_burst_front_0013
    { 0,   2, 571, 772, 578, -270, -361 }, // veggie_potato_ground_burst_front_0014
    { 0,   2, 1151, 694, 571, -170, -338 }, // veggie_potato_ground_burst_front_0015
    { 0, 788,   2, 779, 568, -205, -327 }, // veggie_potato_ground_burst_front_0016
    { 0,   2,   2, 784, 567, -222, -323 }, // veggie_potato_ground_burst_front_0017
    { 0, 1506, 572, 515, 142, -105,   95 }, // veggie_potato_ground_burst_front_0018
    { 0, 776, 867, 272, 158,   72,  -21 }, // veggie_potato_ground_burst_back_0008
    { 1, 1599,   2, 272, 158,   72,  -21 }, // veggie_potato_ground_burst_back_0009
    { 0, 1645, 1826, 316, 163,   22,  -19 }, // veggie_potato_ground_burst_back_0010
    { 0, 1645, 1697, 342, 127,   14,  -11 }, // veggie_potato_ground_burst_back_0011
    { 0, 776, 722, 440, 143,  -29,    1 }, // veggie_potato_ground_burst_back_0012
    { 1, 539, 1006, 492, 164,  -58,    0 }, // veggie_potato_ground_burst_back_0013
    { 1, 1061, 1002, 502, 158,  -71,    9 }, // veggie_potato_ground_burst_back_0014
    { 0, 1251, 1320, 588, 375, -159, -150 }, // veggie_potato_ground_burst_back_0015
    { 0, 563, 1756, 547, 163, -110,   32 }, // veggie_potato_ground_burst_back_0016
    { 0,   2, 1756, 559, 163, -114,   31 }, // veggie_potato_ground_burst_back_0017
    { 0, 776, 572, 728, 148, -285,   37 }, // veggie_potato_ground_burst_back_0018
    { 2,    2,    2, 358, 145,    53,    93 }, // veggie_potato_ground_burst_front_special_0001
};
#endif
