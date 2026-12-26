#pragma once
#include "atlas_types.h"
// tools/pack_djimmi_atlas.py
namespace djimmi_bg {
constexpr int pages = 2;
enum Clip { SkyA, SkyB, MountA, MountB, MountDarkA, MountDarkB, Forest, ForestDark, Bricks, BricksDark, Hiero, HieroDark, Trees, TreesDark, Shade, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // SkyA
    {1, 1, 12.00000f, true}, // SkyB
    {2, 1, 12.00000f, true}, // MountA
    {3, 1, 12.00000f, true}, // MountB
    {4, 1, 12.00000f, true}, // MountDarkA
    {5, 1, 12.00000f, true}, // MountDarkB
    {6, 1, 12.00000f, true}, // Forest
    {7, 1, 12.00000f, true}, // ForestDark
    {8, 1, 12.00000f, true}, // Bricks
    {9, 1, 12.00000f, true}, // BricksDark
    {10, 1, 12.00000f, true}, // Hiero
    {11, 1, 12.00000f, true}, // HieroDark
    {12, 2, 12.00000f, true}, // Trees
    {14, 2, 12.00000f, true}, // TreesDark
    {16, 1, 12.00000f, true}, // Shade
    {17, 5, 12.00000f, true}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 2, 1949, 366, -1950, -183 }, // SkyA
    { 0, 2, 370, 1949, 366, -1, -183 }, // SkyB
    { 0, 2, 1717, 1386, 134, -1386, -67 }, // MountA
    { 0, 2, 1445, 1387, 134, 0, -67 }, // MountB
    { 0, 2, 1853, 1386, 134, -1386, -67 }, // MountDarkA
    { 0, 2, 1581, 1387, 134, 0, -67 }, // MountDarkB
    { 0, 2, 1243, 1468, 99, -734, -50 }, // genie_bg_forest_sunny
    { 0, 2, 1344, 1468, 99, -734, -50 }, // genie_bg_forest_shady
    { 1, 2, 2, 1302, 158, -651, -79 }, // genie_bg_pillars_bricks_btm_sunny
    { 1, 2, 162, 1302, 158, -651, -79 }, // genie_bg_pillars_bricks_btm_shady
    { 1, 2, 322, 1270, 84, -636, -42 }, // genie_bg_pillars_tophieroglyphs_sunny
    { 1, 2, 408, 1269, 84, -635, -42 }, // genie_bg_pillars_tophieroglyphs_shady
    { 0, 1391, 1445, 475, 533, -230, -267 }, // genie_bg_tree_sunny_0001
    { 1, 1273, 477, 385, 472, -189, -236 }, // genie_bg_tree_sunny_0002
    { 0, 1481, 738, 473, 531, -231, -265 }, // genie_bg_tree_shady_0001
    { 1, 1306, 2, 386, 473, -189, -237 }, // genie_bg_tree_shady_0002
    { 0, 2, 738, 1477, 503, -739, -190 }, // sombra
    { 1, 1694, 222, 235, 216, -127, -109 }, // death_card_mugshot_genie1
    { 1, 1660, 659, 219, 216, -111, -109 }, // death_card_mugshot_geniepillar
    { 1, 1660, 877, 219, 216, -111, -110 }, // death_card_mugshot_geniecasket
    { 1, 1694, 440, 219, 217, -111, -110 }, // death_card_mugshot_marionette
    { 1, 1694, 2, 237, 218, -111, -110 }, // death_card_mugshot_genie3
};
}
