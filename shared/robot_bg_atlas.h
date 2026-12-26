#pragma once
#include "atlas_types.h"
// tools/pack_robot_atlas.py
namespace robot_bg {
constexpr int pages = 1;
enum Clip { Sky, Clouds4, Clouds3, Clouds2, Clouds1, Hills, Fence, FarFog, CraneFront, MauveFog, MidPiles, FgCrane, FarCity, MidCity, CloseCity, CraneBack, Junk, FgFog, FgMisc, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Sky
    {1, 1, 12.00000f, true}, // Clouds4
    {2, 1, 12.00000f, true}, // Clouds3
    {3, 1, 12.00000f, true}, // Clouds2
    {4, 1, 12.00000f, true}, // Clouds1
    {5, 1, 12.00000f, true}, // Hills
    {6, 1, 12.00000f, true}, // Fence
    {7, 1, 12.00000f, true}, // FarFog
    {8, 1, 12.00000f, true}, // CraneFront
    {9, 1, 12.00000f, true}, // MauveFog
    {10, 1, 12.00000f, true}, // MidPiles
    {11, 1, 12.00000f, true}, // FgCrane
    {12, 4, 12.00000f, true}, // FarCity
    {16, 4, 12.00000f, true}, // MidCity
    {20, 4, 12.00000f, true}, // CloseCity
    {24, 1, 12.00000f, true}, // CraneBack
    {25, 6, 12.00000f, true}, // Junk
    {31, 2, 12.00000f, true}, // FgFog
    {33, 8, 12.00000f, true}, // FgMisc
    {41, 3, 12.00000f, true}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 0, 1488, 1382, 1444, 494, -722, -247 }, // robot_bg_sky_0001
    { 0, 2, 3898, 705, 125, -352, -62 }, // robot_bg_clouds_0004
    { 0, 2124, 501, 1518, 251, -759, -126 }, // robot_bg_clouds_0003
    { 0, 2, 1295, 1484, 249, -742, -125 }, // robot_bg_clouds_0002
    { 0, 2124, 754, 1492, 186, -746, -93 }, // robot_bg_clouds_0001
    { 0, 709, 3898, 677, 147, -338, -74 }, // robot_bg_hills
    { 0, 892, 3445, 642, 152, -321, -76 }, // robot_bg_fence
    { 0, 985, 2586, 352, 164, -176, -82 }, // robot_bg_far_fog
    { 0, 3644, 501, 299, 367, -149, -184 }, // robot_bg_crane_front
    { 0, 2048, 2354, 576, 128, -288, -64 }, // robot_fg_mauve_fog
    { 0, 1976, 942, 1484, 438, -742, -219 }, // junkyard_mid_piles
    { 0, 954, 2754, 523, 404, -262, -202 }, // junkyard_fg_crane_b
    { 0, 796, 3665, 765, 229, -382, -114 }, // robot_bg_far_city_a
    { 0, 2, 2330, 1035, 220, -518, -110 }, // robot_bg_far_city_b
    { 0, 2, 2552, 981, 200, -490, -100 }, // robot_bg_far_city_c
    { 0, 900, 3243, 560, 195, -280, -98 }, // robot_bg_far_city_d
    { 0, 1039, 2354, 1007, 230, -504, -115 }, // robot_bg_mid_city_a
    { 0, 2, 1853, 1415, 238, -708, -119 }, // robot_bg_mid_city_b
    { 0, 2, 3243, 896, 200, -448, -100 }, // robot_bg_mid_city_c
    { 0, 2639, 2120, 1029, 239, -514, -120 }, // robot_bg_mid_city_d
    { 0, 2, 500, 2120, 304, -1060, -152 }, // robot_bg_close_city_a
    { 0, 2934, 1858, 1087, 260, -544, -130 }, // robot_bg_close_city_b
    { 0, 2, 2093, 1211, 235, -606, -118 }, // robot_bg_close_city_c
    { 0, 2, 1546, 1430, 305, -714, -152 }, // robot_bg_close_city_d
    { 0, 1215, 2093, 181, 245, -90, -122 }, // robot_bg_crane_back
    { 0, 2, 2754, 950, 487, -475, -244 }, // robot_bg_junk_a
    { 0, 2934, 1382, 1150, 474, -575, -237 }, // robot_bg_junk_b
    { 0, 1419, 1878, 1218, 474, -609, -237 }, // robot_bg_junk_c
    { 0, 2357, 2, 1702, 497, -851, -248 }, // robot_bg_junk_d
    { 0, 2, 2, 2353, 496, -1178, -248 }, // robot_bg_junk_e
    { 0, 2, 806, 1972, 487, -986, -244 }, // robot_bg_junk_f
    { 0, 1339, 2586, 352, 131, -176, -66 }, // robot_fg_fog_a
    { 0, 3670, 2120, 352, 130, -176, -65 }, // robot_fg_fog_b
    { 0, 3670, 2252, 349, 182, -174, -182 }, // robot_fg_barrels
    { 0, 2, 3665, 792, 231, -396, -231 }, // robot_fg_car
    { 0, 2, 3445, 888, 218, -444, -218 }, // robot_fg_fence_b
    { 0, 3462, 942, 599, 320, -300, -320 }, // robot_fg_fence-crane
    { 0, 1462, 3160, 498, 214, -249, -214 }, // robot_fg_mattress
    { 0, 1388, 3896, 674, 190, -337, -190 }, // robot_fg_fence_a
    { 0, 3945, 652, 80, 140, -40, -140 }, // robot_fg_plant_a
    { 0, 3945, 501, 84, 149, -42, -149 }, // robot_fg_plant_b
    { 0, 2639, 1878, 221, 219, -112, -111 }, // death_card_mugshot_robot1
    { 0, 1536, 3376, 221, 219, -112, -111 }, // death_card_mugshot_robot2
    { 0, 1563, 3597, 221, 219, -112, -111 }, // death_card_mugshot_robot3scientist
};
enum Group { Scenery, GROUPS };
static constexpr int group_first[] = {0};
static constexpr int group_count[] = {1};
static constexpr uint8_t clip_group[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static constexpr float clip_scale[] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 1.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f};
}
