#pragma once
#include "atlas_types.h"
// Auto-generado por tools/pack_slime_atlas.py (scene_level_slime.unity)

const int SLIME_BG_ATLAS_PAGES = 3;

enum SlimeBgAnim {
    BG_BG_FAR_FOREST = 0,
    BG_BG_EVERGREENS = 1,
    BG_BG_FOREST = 2,
    BG_MG_SLIME_1 = 3,
    BG_MG_SLIME_2 = 4,
    BG_MG_SLIME_3 = 5,
    BG_MG_ROCK_1 = 6,
    BG_MG_ROCK_2 = 7,
    BG_MG_ROCK_3 = 8,
    BG_MG_ROCK_4 = 9,
    BG_MG_STICK_1 = 10,
    BG_MG_STICK_2 = 11,
    BG_MG_MAIN_GROUND = 12,
    BG_FG_MUSHROOMS_LEFT = 13,
    BG_FG_MUSHROOMS_RIGHT = 14,
    BG_FG_LEAVES_1 = 15,
    BG_FG_LEAVES_2 = 16,
    BG_FG_LEFT_BRANCH = 17,
    BG_FG_RIGHT_BRANCHES = 18,
    LIGHT_RAY_MASK_A = 19,
    LIGHT_RAY_MASK_B = 20,
    LIGHT_RAY_MASK_C = 21,
    LIGHT_RAY_MASK_D = 22,
    BG_STREAM = 23,
    SLIME_BG_ANIM_COUNT = 24
};

static const SpriteAnimDef SLIME_BG_ANIMS[SLIME_BG_ANIM_COUNT] = {
    {   0,   1, 12.0f, false }, // BG_BG_FAR_FOREST
    {   1,   1, 12.0f, false }, // BG_BG_EVERGREENS
    {   2,   1, 12.0f, false }, // BG_BG_FOREST
    {   3,   1, 12.0f, false }, // BG_MG_SLIME_1
    {   4,   1, 12.0f, false }, // BG_MG_SLIME_2
    {   5,   1, 12.0f, false }, // BG_MG_SLIME_3
    {   6,   1, 12.0f, false }, // BG_MG_ROCK_1
    {   7,   1, 12.0f, false }, // BG_MG_ROCK_2
    {   8,   1, 12.0f, false }, // BG_MG_ROCK_3
    {   9,   1, 12.0f, false }, // BG_MG_ROCK_4
    {  10,   1, 12.0f, false }, // BG_MG_STICK_1
    {  11,   1, 12.0f, false }, // BG_MG_STICK_2
    {  12,   1, 12.0f, false }, // BG_MG_MAIN_GROUND
    {  13,   1, 12.0f, false }, // BG_FG_MUSHROOMS_LEFT
    {  14,   1, 12.0f, false }, // BG_FG_MUSHROOMS_RIGHT
    {  15,   1, 12.0f, false }, // BG_FG_LEAVES_1
    {  16,   1, 12.0f, false }, // BG_FG_LEAVES_2
    {  17,   1, 12.0f, false }, // BG_FG_LEFT_BRANCH
    {  18,   1, 12.0f, false }, // BG_FG_RIGHT_BRANCHES
    {  19,   1, 12.0f, false }, // LIGHT_RAY_MASK_A
    {  20,   1, 12.0f, false }, // LIGHT_RAY_MASK_B
    {  21,   1, 12.0f, false }, // LIGHT_RAY_MASK_C
    {  22,   1, 12.0f, false }, // LIGHT_RAY_MASK_D
    {  23,  12, 12.0f, true  }, // BG_STREAM
};

static const SpriteFrame SLIME_BG_FRAMES[35] = {
    { 1,    2,    2, 1433, 553,  -717,  -277 }, // slime_bg_bg_far_forest
    { 0,    2, 1565, 1394, 397,  -697,  -198 }, // slime_bg_bg_evergreens
    { 0,    2,  963, 1456, 600,  -728,  -300 }, // slime_bg_bg_forest
    { 0, 1496,  313, 278, 124,  -139,   -62 }, // slime_bg_mg_slime_1
    { 0, 1734,  578, 236, 165,  -118,   -84 }, // slime_bg_mg_slime_2
    { 0, 1496,  174, 310, 137,  -155,   -69 }, // slime_bg_mg_slime_3
    { 0, 1998,  111,  44,  32,   -24,   -16 }, // slime_bg_mg_rock_1
    { 0, 2017,  635,  20,  16,   -10,    -8 }, // slime_bg_mg_rock_2
    { 0, 1734,  439,  39,  26,   -20,    -6 }, // slime_bg_mg_rock_3
    { 0, 2017,  616,  24,  17,   -12,   -10 }, // slime_bg_mg_rock_4
    { 0, 1972,  578,  74,  36,   -37,   -18 }, // slime_bg_mg_stick_1
    { 0, 1842,  111,  77,  18,   -39,   -10 }, // slime_bg_mg_stick_2
    { 0,    2,    2, 1492, 959,  -746,  -479 }, // slime_bg_mg_main_ground
    { 2,    2, 1567, 697, 267,  -349,  -134 }, // slime_bg_fg_mushrooms_left
    { 2,    2, 1223, 1002, 342,  -502,  -171 }, // slime_bg_fg_mushrooms_right
    { 0, 1496,    2, 344, 170,  -172,   -87 }, // slime_bg_fg_leaves_1
    { 0, 1842,    2, 186, 107,   -93,   -54 }, // slime_bg_fg_leaves_2
    { 0, 1496,  439, 236, 264,  -118,  -132 }, // slime_bg_fg_left_branch
    { 0, 1776,  313, 267, 263,  -134,  -133 }, // slime_bg_fg_right_branches
    { 1,    2,  557, 1163, 1269,  -582,  -634 }, // light_ray_mask_a
    { 2,    2,    2, 1094, 1219,  -547,  -609 }, // light_ray_mask_b
    { 1, 1167,  557, 784, 1237,  -392,  -618 }, // light_ray_mask_c
    { 2, 1098,    2, 617, 1165,  -309,  -582 }, // light_ray_mask_d
    { 0, 1830, 1151, 181, 134,   -88,   -69 }, // slime_bg_stream_0001
    { 0, 1647, 1016, 183, 133,   -89,   -70 }, // slime_bg_stream_0002
    { 0, 1496,  842, 185, 133,   -89,   -68 }, // slime_bg_stream_0003
    { 0, 1683,  881, 185, 133,   -89,   -68 }, // slime_bg_stream_0004
    { 0, 1460, 1112, 183, 133,   -88,   -69 }, // slime_bg_stream_0005
    { 0, 1496,  705, 185, 135,   -90,   -68 }, // slime_bg_stream_0006
    { 0, 1460,  977, 185, 133,   -90,   -70 }, // slime_bg_stream_0007
    { 0, 1460, 1247, 182, 133,   -89,   -68 }, // slime_bg_stream_0008
    { 0, 1832, 1016, 183, 133,   -88,   -70 }, // slime_bg_stream_0009
    { 0, 1808,  174, 188, 133,   -91,   -69 }, // slime_bg_stream_0010
    { 0, 1683,  745, 185, 134,   -88,   -70 }, // slime_bg_stream_0011
    { 0, 1645, 1151, 183, 133,   -89,   -70 }, // slime_bg_stream_0012
};
