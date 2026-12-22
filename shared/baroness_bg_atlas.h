#pragma once
#include "atlas_types.h"
// tools/pack_baroness_atlas.py
namespace baroness_bg {
constexpr int pages = 3;
enum Clip { Sky, Far, Near, Fence, Floor, HillsA, HillsB, Clouds, Front };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Sky
    {1, 1, 12.00000f, true}, // Far
    {2, 1, 12.00000f, true}, // Near
    {3, 1, 12.00000f, true}, // Fence
    {4, 1, 12.00000f, true}, // Floor
    {5, 1, 12.00000f, true}, // HillsA
    {6, 1, 12.00000f, true}, // HillsB
    {7, 1, 12.00000f, true}, // Clouds
    {8, 1, 12.00000f, true}, // Front
};
static constexpr SpriteFrame frames[] = {
    { 2, 2, 2, 1067, 529, -534, -264 }, // baroness_sky_loop
    { 1, 2, 1618, 915, 102, -458, -51 }, // baroness_far_hills_loop
    { 1, 2, 2, 1168, 294, -584, -147 }, // baroness_near_hills_loop
    { 0, 2, 1863, 1287, 95, -644, -48 }, // baroness_fence_loop
    { 0, 2, 1646, 1335, 215, -668, -108 }, // baroness_ground_loop
    { 1, 2, 958, 1139, 658, -1140, -329 }, // HillsA
    { 1, 2, 298, 1140, 658, -1, -329 }, // HillsB
    { 0, 2, 2, 1440, 820, -720, -410 }, // Clouds
    { 0, 2, 824, 1440, 820, -720, -410 }, // Front
};
}
