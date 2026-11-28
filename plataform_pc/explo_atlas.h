#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_veggies_shared.py

const int EXPLO_ATLAS_PAGES = 1;

enum ExploAnim {
    BOSS_EXPLO = 0,
    EXPLO_ANIM_COUNT = 1
};

static const SpriteAnimDef EXPLO_ANIMS[EXPLO_ANIM_COUNT] = {
    {  0, 11, 24.0f, false }, // BOSS_EXPLO
};

static const SpriteFrame EXPLO_FRAMES[11] = {
    { 0, 1323, 1157, 161, 204,  -81, -102 }, // boss_explosion_0001
    { 0, 1700, 1157, 327, 326, -164, -163 }, // boss_explosion_0002
    { 0, 1249, 1447, 449, 462, -225, -231 }, // boss_explosion_0003
    { 0, 657, 1451, 590, 588, -295, -294 }, // boss_explosion_0004
    { 0, 1349,   2, 668, 659, -334, -330 }, // boss_explosion_0005
    { 0, 674,   2, 673, 704, -337, -352 }, // boss_explosion_0006
    { 0,   2,   2, 670, 723, -335, -362 }, // boss_explosion_0007
    { 0, 663, 727, 658, 718, -329, -359 }, // boss_explosion_0008
    { 0,   2, 727, 659, 722, -330, -361 }, // boss_explosion_0009
    { 0,   2, 1451, 653, 556, -327, -278 }, // boss_explosion_0010
    { 0, 1349, 663, 645, 492, -323, -246 }, // boss_explosion_0011
};
