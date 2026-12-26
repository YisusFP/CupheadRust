#pragma once
#include "cuphead_atlas.h"
// Auto-generado por tools/pack_player_hold.py: la pose entre tiro y tiro (anim_player_*_hold.anim).

// Ids fuera de CUPHEAD_ANIMS (ANIM_COUNT es ANIM_PLAYER_SCARED). Mismos valores en core/src/player/anim.rs.
const int ANIM_HOLD_STRAIGHT = 45;
const int ANIM_HOLD_UP = 46;
const int ANIM_HOLD_DIAG_UP = 47;
const int ANIM_HOLD_DOWN = 48;
const int ANIM_HOLD_DIAG_DOWN = 49;
const int ANIM_HOLD_DUCK = 50;
const int ANIM_HOLD_FIRST = ANIM_HOLD_STRAIGHT, ANIM_HOLD_LAST = ANIM_HOLD_DUCK;
const int PLAYER_HOLD_W = 1360, PLAYER_HOLD_H = 680, PLAYER_HOLD_ROWS = 144;

// [Cuphead, Mugman][clip * 3 + cuadro]. Bucle a 24 cuadros por segundo.
static const SpriteFrame PLAYER_HOLD_FRAMES[2][18] = {
    {
        { 0, 1074,   2, 135, 165,  -51, -164 }, // cuphead_shoot_straight_boil_0001
        { 0, 1212,   2, 135, 165,  -52, -164 }, // cuphead_shoot_straight_boil_0002
        { 0,    2, 193, 135, 165,  -50, -163 }, // cuphead_shoot_straight_boil_0003
        { 0,  236,   2, 112, 186,  -68, -186 }, // cuphead_shoot_up_boil_0001
        { 0,  121,   2, 112, 187,  -68, -187 }, // cuphead_shoot_up_boil_0002
        { 0,    2,   2, 116, 188,  -69, -188 }, // cuphead_shoot_up_boil_0003
        { 0,  418, 193, 135, 160,  -58, -160 }, // cuphead_shoot_diagonal_up_boil_0001
        { 0,  140, 193, 135, 162,  -61, -161 }, // cuphead_shoot_diagonal_up_boil_0002
        { 0,  278, 193, 137, 161,  -60, -161 }, // cuphead_shoot_diagonal_up_boil_0003
        { 0,  351,   2, 105, 181,  -52, -175 }, // cuphead_shoot_down_boil_0001
        { 0,  459,   2, 107, 180,  -54, -175 }, // cuphead_shoot_down_boil_0002
        { 0,  569,   2, 111, 180,  -54, -174 }, // cuphead_shoot_down_boil_0003
        { 0,  943,   2, 128, 171,  -52, -171 }, // cuphead_shoot_diagonal_down_boil_0001
        { 0,  683,   2, 127, 172,  -52, -171 }, // cuphead_shoot_diagonal_down_boil_0002
        { 0,  813,   2, 127, 172,  -51, -172 }, // cuphead_shoot_diagonal_down_boil_0003
        { 0,  556, 193, 190,  71,  -82,  -73 }, // cuphead_duck_shoot_boil_0001
        { 0,  749, 193, 189,  70,  -82,  -72 }, // cuphead_duck_shoot_boil_0002
        { 0,  941, 193, 189,  70,  -82,  -72 }, // cuphead_duck_shoot_boil_0003
    },
    {
        { 0, 1148,   2, 131, 159,  -47, -158 }, // mugman_shoot_straight_boil_0001
        { 0,  396, 193, 132, 158,  -49, -157 }, // mugman_shoot_straight_boil_0002
        { 0,    2, 193, 132, 159,  -48, -157 }, // mugman_shoot_straight_boil_0003
        { 0,  103,   2,  95, 186,  -51, -186 }, // mugman_shoot_up_boil_0001
        { 0,  201,   2,  97, 185,  -52, -185 }, // mugman_shoot_up_boil_0002
        { 0,    2,   2,  98, 188,  -52, -188 }, // mugman_shoot_up_boil_0003
        { 0,  137, 193, 126, 159,  -50, -159 }, // mugman_shoot_diagonal_up_boil_0001
        { 0,  634,   2, 123, 161,  -50, -160 }, // mugman_shoot_diagonal_up_boil_0002
        { 0,  266, 193, 127, 159,  -51, -159 }, // mugman_shoot_diagonal_up_boil_0003
        { 0,  301,   2, 108, 169,  -54, -163 }, // mugman_shoot_down_boil_0001
        { 0,  522,   2, 109, 168,  -54, -163 }, // mugman_shoot_down_boil_0002
        { 0,  412,   2, 107, 169,  -52, -163 }, // mugman_shoot_down_boil_0003
        { 0,  760,   2, 128, 161,  -52, -161 }, // mugman_shoot_diagonal_down_boil_0001
        { 0,  891,   2, 124, 161,  -49, -160 }, // mugman_shoot_diagonal_down_boil_0002
        { 0, 1018,   2, 127, 161,  -51, -161 }, // mugman_shoot_diagonal_down_boil_0003
        { 0,  915, 193, 190,  73,  -82,  -75 }, // mugman_duck_shoot_boil_0001
        { 0,  531, 193, 189,  74,  -82,  -76 }, // mugman_duck_shoot_boil_0002
        { 0,  723, 193, 189,  74,  -82,  -76 }, // mugman_duck_shoot_boil_0003
    },
};
