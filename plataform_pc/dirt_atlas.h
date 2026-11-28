#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_shared.py

const int DIRT_ATLAS_PAGES = 2;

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

static const SpriteFrame DIRT_FRAMES[29] = {
    { 0, 1569,   2, 411, 500,  -24, -282 }, // veggie_potato_ground_burst_front_0001
    { 1, 1067,   2, 530, 182,  -99,   35 }, // veggie_potato_ground_burst_front_0002
    { 1, 539, 515, 522, 203,  -96,   15 }, // veggie_potato_ground_burst_front_0003
    { 0, 1112, 1756, 531, 219,  -99,   -1 }, // veggie_potato_ground_burst_front_0004
    { 1, 1061, 762, 519, 238,  -95,  -19 }, // veggie_potato_ground_burst_front_0005
    { 1, 1067, 508, 524, 252,  -97,  -34 }, // veggie_potato_ground_burst_front_0006
    { 1, 539, 720, 520, 284, -100,  -66 }, // veggie_potato_ground_burst_front_0007
    { 1, 1067, 186, 526, 320, -100,  -94 }, // veggie_potato_ground_burst_front_0008
    { 1, 535,   2, 530, 511, -101, -285 }, // veggie_potato_ground_burst_front_0009
    { 1,   2, 584, 535, 562, -101, -364 }, // veggie_potato_ground_burst_front_0010
    { 1,   2,   2, 531, 580,  -93, -382 }, // veggie_potato_ground_burst_front_0011
    { 0, 698, 1151, 551, 603, -103, -377 }, // veggie_potato_ground_burst_front_0012
    { 0, 1251, 722, 590, 596, -121, -370 }, // veggie_potato_ground_burst_front_0013
    { 0,   2, 571, 772, 578, -271, -362 }, // veggie_potato_ground_burst_front_0014
    { 0,   2, 1151, 694, 571, -171, -340 }, // veggie_potato_ground_burst_front_0015
    { 0, 788,   2, 779, 568, -204, -329 }, // veggie_potato_ground_burst_front_0016
    { 0,   2,   2, 784, 567, -223, -325 }, // veggie_potato_ground_burst_front_0017
    { 0, 1506, 572, 515, 142, -105,   94 }, // veggie_potato_ground_burst_front_0018
    { 0, 776, 867, 272, 158,   71,  -22 }, // veggie_potato_ground_burst_back_0008
    { 1, 1599,   2, 272, 158,   71,  -22 }, // veggie_potato_ground_burst_back_0009
    { 0, 1645, 1826, 316, 163,   21,  -19 }, // veggie_potato_ground_burst_back_0010
    { 0, 1645, 1697, 342, 127,   13,  -11 }, // veggie_potato_ground_burst_back_0011
    { 0, 776, 722, 440, 143,  -29,    1 }, // veggie_potato_ground_burst_back_0012
    { 1, 539, 1006, 492, 164,  -59,   -1 }, // veggie_potato_ground_burst_back_0013
    { 1, 1061, 1002, 502, 158,  -72,    9 }, // veggie_potato_ground_burst_back_0014
    { 0, 1251, 1320, 588, 375, -159, -150 }, // veggie_potato_ground_burst_back_0015
    { 0, 563, 1756, 547, 163, -111,   31 }, // veggie_potato_ground_burst_back_0016
    { 0,   2, 1756, 559, 163, -115,   30 }, // veggie_potato_ground_burst_back_0017
    { 0, 776, 572, 728, 148, -287,   37 }, // veggie_potato_ground_burst_back_0018
};
