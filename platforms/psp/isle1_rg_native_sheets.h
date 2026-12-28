#pragma once
#include <cstdint>
// Auto-generado por platforms/psp/pack_isle1_rg_native.py (Forest Follies y Treetop Trouble a 3/8 puro).
constexpr int FOREST_NAT_PAGES = 52;
constexpr int FOREST_NAT_SPRITES = 133;
constexpr int FOREST_NAT_PARTS = 157;
constexpr unsigned FOREST_NAT_TAB_BYTES = 6332u;
constexpr float FOREST_ZONE_FIRST = -1200.00f;
constexpr float FOREST_ZONE_SIZE = 891.31f;
constexpr int FOREST_ZONE_COUNT = 32;
static const uint32_t FOREST_SHEET_ZONES[FOREST_NAT_PAGES] = {
    0x380000f0u, 0xffffffffu, 0x0ffff81cu, 0xffffffffu, 0x01fffc0eu, 0x0fffff03u, 0x1e7df800u, 0xfffffff0u, 0xfffffff0u, 0x7fff1ffeu, 0x001fbe1bu, 0x00039ffeu, 0x07ff0fdeu, 0x7c7bff8fu, 0xfff3fffcu, 0x03ffffffu, 0x1fffffffu, 0x7fc0ff00u, 0x7e7fff00u, 0x00fffffcu, 0x7effffffu, 0x00003ff8u, 0xffffffffu, 0xffffffffu, 0x7ffde078u, 0xfff87ff0u, 0xffffe1e0u, 0x00fc0f1fu, 0xffffffffu, 0x07ffff80u, 0xfdf8f000u, 0xfffdf800u, 0xfffdffc0u, 0x7fffc780u, 0x7fffffffu, 0x3fffffffu, 0x03f000ffu, 0x3ffffdffu, 0x1ffdffffu, 0x79f80000u, 0x787f8000u, 0xfff80f00u, 0xfffffc00u, 0x7877f000u, 0x0007ffffu, 0x00003c00u, 0x00071f80u, 0x001ffff0u, 0x7bf78780u, 0x003f0000u, 0xfffffff0u, 0xffffffe0u
};
constexpr int FOREST_EN_NAT_PAGES = 35;
constexpr int FOREST_EN_NAT_SPRITES = 790;
constexpr unsigned FOREST_EN_NAT_TAB_BYTES = 15800u;
constexpr int TREE_NAT_PAGES = 48;
constexpr int TREE_NAT_SPRITES = 83;
constexpr int TREE_NAT_PARTS = 118;
constexpr unsigned TREE_NAT_TAB_BYTES = 4352u;
constexpr float TREE_ZONE_FIRST = -1200.00f;
constexpr float TREE_ZONE_SIZE = 752.55f;
constexpr int TREE_ZONE_COUNT = 32;
static const uint32_t TREE_SHEET_ZONES[TREE_NAT_PAGES] = {
    0xff800000u, 0x0003e000u, 0x0007e780u, 0x0007e000u, 0xfffff800u, 0x0003e07fu, 0x0007e00fu, 0x00000e0fu, 0xff07e180u, 0xff07e07cu, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0xffffffffu, 0x0007fffcu, 0x0007fffcu, 0x0007f0e0u, 0x0007ff00u, 0x0007e000u, 0x0007e000u, 0x0007e000u, 0x3803e000u, 0x3800003cu, 0x38000000u, 0x38000000u, 0x000ff000u, 0x0000003fu, 0x0001ffffu, 0x0003ffffu, 0x0003fffcu, 0x0000007fu, 0xfc01ffffu, 0xfc01ffffu, 0x1fffc79eu, 0x1fff8000u, 0x0007ffffu, 0x000ff800u, 0x0003ffffu, 0x3fffffffu, 0x3fffffffu, 0xfffffffeu, 0xfffffffeu, 0x0003fffeu, 0x3c03f000u, 0x0001ffffu
};
constexpr int TREE_EN_NAT_PAGES = 41;
constexpr int TREE_EN_NAT_SPRITES = 990;
constexpr unsigned TREE_EN_NAT_TAB_BYTES = 19800u;
struct ForestSprite;
const ForestSprite &forest_nat_orig(int i);
int forest_nat_count(int i);
const ForestSprite *forest_nat_parts(int i);
const ForestSprite &forest_en_nat_sprite(int i);
const ForestSprite &tree_nat_orig(int i);
int tree_nat_count(int i);
const ForestSprite *tree_nat_parts(int i);
const ForestSprite &tree_en_nat_sprite(int i);
