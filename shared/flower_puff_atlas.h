#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_flower_puff.py (anim_level_flower_man_projectiles_acorn_puff)

const int FLOWER_PUFF_ATLAS_PAGES = 1;

enum FlowerPuffAnim {
    FLP_PUFF = 0,
    FLOWER_PUFF_ANIM_COUNT = 1
};

static const SpriteAnimDef FLOWER_PUFF_ANIMS[FLOWER_PUFF_ANIM_COUNT] = {
    {   0,  11, 24.0f, false }, // FLP_PUFF
};

#ifndef __PSP__
static const SpriteFrame FLOWER_PUFF_FRAMES[11] = {
    { 0,  109,  263,  98,  68,    -4,   -29 }, // flower_acorn_puff_0001
    { 0,    2,  271,  93,  96,    21,   -46 }, // flower_acorn_puff_0002
    { 0,  138,  136,  63, 125,    74,   -63 }, // flower_acorn_puff_0003
    { 0,   44,  145,  63, 124,    79,   -66 }, // flower_acorn_puff_0004
    { 0,  138,    2,  59, 132,    86,   -71 }, // flower_acorn_puff_0005
    { 0,   89,    2,  47, 137,    89,   -76 }, // flower_acorn_puff_0006
    { 0,   44,    2,  43, 141,    92,   -78 }, // flower_acorn_puff_0007
    { 0,    2,    2,  40, 149,    99,   -82 }, // flower_acorn_puff_0008
    { 0,    2,  153,  29,  32,   108,   -87 }, // flower_acorn_puff_0009
    { 0,  109,  141,  25,  28,   114,   -87 }, // flower_acorn_puff_0010
    { 0,  109,  141,  25,  28,   114,   -87 }, // flower_acorn_puff_0010
};
#endif
