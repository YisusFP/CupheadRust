#pragma once
#include "atlas_types.h"
// tools/pack_mouse_atlas.py
namespace mouse_bg {
constexpr int pages = 5;
enum Clip { Room, Wall1, Wall2, Wall3A, Wall3B, FloorFront, FrontA, FrontB1, FrontB2, Broken3A, Broken3B1, Broken3B2, BulletA, BulletB, BulletC, BulletD, Die, BlueSpool, Table, ThimbleA, ThimbleB, RedSpool, Shelf };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Room
    {1, 1, 12.00000f, true}, // Wall1
    {2, 1, 12.00000f, true}, // Wall2
    {3, 1, 12.00000f, true}, // Wall3A
    {4, 1, 12.00000f, true}, // Wall3B
    {5, 1, 12.00000f, true}, // FloorFront
    {6, 1, 12.00000f, true}, // FrontA
    {7, 1, 12.00000f, true}, // FrontB1
    {8, 1, 12.00000f, true}, // FrontB2
    {9, 1, 12.00000f, true}, // Broken3A
    {10, 1, 12.00000f, true}, // Broken3B1
    {11, 1, 12.00000f, true}, // Broken3B2
    {12, 1, 12.00000f, true}, // BulletA
    {13, 1, 12.00000f, true}, // BulletB
    {14, 1, 12.00000f, true}, // BulletC
    {15, 1, 12.00000f, true}, // BulletD
    {16, 1, 12.00000f, true}, // Die
    {17, 1, 12.00000f, true}, // BlueSpool
    {18, 1, 12.00000f, true}, // Table
    {19, 1, 12.00000f, true}, // ThimbleA
    {20, 1, 12.00000f, true}, // ThimbleB
    {21, 1, 12.00000f, true}, // RedSpool
    {22, 9, 12.00000f, true}, // Shelf
};
static constexpr SpriteFrame frames[] = {
    { 2, 2, 670, 1281, 569, -682, -370 }, // mouse_bg_background
    { 0, 2, 2, 1364, 740, -682, -370 }, // mouse_bg_phase_1_wall
    { 0, 2, 744, 1364, 740, -682, -370 }, // mouse_bg_phase_2_wall
    { 1, 2, 2, 1364, 740, -682, -370 }, // mouse_bg_phase_3_wall_a
    { 1, 2, 744, 1364, 740, -682, -370 }, // mouse_bg_phase_3_wall_b
    { 2, 2, 2, 1364, 230, -682, -115 }, // mouse_bg_phase_1_wall_MASK
    { 0, 2, 1486, 1364, 279, -682, -370 }, // mouse_bg_foreground_a
    { 1, 2, 1486, 1364, 269, -682, 101 }, // mouse_bg_foreground_b1
    { 2, 2, 234, 1364, 217, -682, -370 }, // mouse_bg_foreground_b2
    { 0, 2, 1767, 1364, 279, -682, -370 }, // mouse_bg_phase_3_foreground_a
    { 1, 2, 1757, 1364, 269, -682, 101 }, // mouse_bg_phase_3_foreground_b1
    { 2, 2, 453, 1364, 215, -682, -370 }, // mouse_bg_phase_3_foreground_b2
    { 0, 1440, 87, 33, 70, -17, -35 }, // mouse_bg_bullet_a
    { 0, 1368, 87, 28, 87, -14, -43 }, // mouse_bg_bullet_b
    { 0, 1494, 2, 32, 102, -16, -51 }, // mouse_bg_bullet_c
    { 0, 1398, 87, 40, 83, -20, -42 }, // mouse_bg_bullet_d
    { 0, 1654, 2, 42, 45, -21, -23 }, // mouse_bg_die
    { 0, 1528, 2, 62, 79, -32, -40 }, // mouse_bg_blue_stool
    { 0, 1368, 2, 124, 83, -62, -42 }, // mouse_bg_table
    { 0, 1698, 2, 30, 33, -15, -16 }, // mouse_bg_thimble_a
    { 0, 1730, 2, 28, 30, -14, -15 }, // mouse_bg_thimble_b
    { 0, 1592, 2, 60, 70, -30, -35 }, // mouse_bg_red_stool
    { 4, 2, 1529, 1068, 504, -535, -370 }, // mouse_bg_phase2_platform_0001
    { 3, 2, 2, 1070, 507, -537, -370 }, // mouse_bg_phase2_platform_0002
    { 4, 2, 511, 1069, 507, -536, -370 }, // mouse_bg_phase2_platform_0003
    { 3, 2, 511, 1070, 507, -537, -370 }, // mouse_bg_phase2_platform_0004
    { 3, 2, 1020, 1070, 507, -537, -370 }, // mouse_bg_phase2_platform_0005
    { 2, 2, 1241, 1071, 508, -538, -370 }, // mouse_bg_phase2_platform_0006
    { 3, 2, 1529, 1070, 507, -537, -370 }, // mouse_bg_phase2_platform_0007
    { 4, 2, 2, 1070, 507, -537, -370 }, // mouse_bg_phase2_platform_0008
    { 4, 2, 1020, 1069, 507, -536, -370 }, // mouse_bg_phase2_platform_0009
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {5};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
}
