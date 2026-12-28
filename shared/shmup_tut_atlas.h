#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_isle1_extras.py a partir de Cuphead oficial (Isla 1).

#ifdef __PSP__
#include "isle1_rooms_native_sheets.h"
const int STUT_ATLAS_PAGES = SHMUP_TUT_NAT_PAGES;
#else
const int STUT_ATLAS_PAGES = 5;
#endif
const int STUT_FRAME_COUNT = 12;

enum ShmupTutSpriteId {
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0001 = 0,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0002 = 1,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0003 = 2,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0004 = 3,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0005 = 4,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0006 = 5,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0007 = 6,
    STUT_SHMUP_TUTORIAL_BLUEPRINT_BG_0008 = 7,
    STUT_SHMUP_TUTORIAL_EXIT = 8,
    STUT_SHMUP_TUTORIAL_LINEWORK = 9,
    STUT_SHMUP_TUTORIAL_PINK_SPHERE_1 = 10,
    STUT_SHMUP_TUTORIAL_PINK_SPHERE_2 = 11,
};

#ifndef __PSP__
static const SpriteFrame STUT_FRAMES[STUT_FRAME_COUNT] = {
    {0,    2,    2, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0001
    {0,    2,  724, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0002
    {1,    2,    2, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0003
    {1,    2,  724, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0004
    {2,    2,    2, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0005
    {2,    2,  724, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0006
    {3,    2,    2, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0007
    {3,    2,  724, 1280,  720,  -640,  -360}, // shmup_tutorial_blueprint_bg_0008
    {4, 1358,    2,   69,   27,   -32,   -14}, // shmup_tutorial_exit
    {4,    2,    2, 1232,  720,  -592,  -360}, // shmup_tutorial_linework
    {4, 1236,    2,   59,   59,   -30,   -29}, // shmup_tutorial_pink_sphere_1
    {4, 1297,    2,   59,   58,   -32,   -28}, // shmup_tutorial_pink_sphere_2
};
#endif
