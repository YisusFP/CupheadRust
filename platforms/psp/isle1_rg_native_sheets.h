#pragma once
#include <cstdint>
// Auto-generado por platforms/psp/pack_isle1_rg_native.py (Forest y Tree a 5/16 exacto + 64 zonas).
constexpr float RG_NAT_SCALE = 0.3125f;
constexpr float RG_ZONE_FIRST = -512.0f;
constexpr float RG_ZONE_SIZE = 512.0f;
constexpr int RG_ZONE_COUNT = 64;
constexpr int FOREST_NAT_PAGES = 42;
constexpr int FOREST_NAT_SPRITES = 133;
constexpr int FOREST_NAT_PARTS = 152;
constexpr unsigned FOREST_NAT_TAB_BYTES = 6232u;
static const uint64_t FOREST_SHEET_ZONES[FOREST_NAT_PAGES] = {
    0x03ffffffffffffffull, 0x03ffffffffffffffull, 0x000ffffffffffffcull, 0x007fffffffffffc0ull, 0x007fffffffffffc0ull, 0x003fffffffffff80ull, 0x0000000000003fffull, 0x000fff7e000ff01full, 0x0000003fffffffffull, 0x000000000001fffeull, 0x000000001ffffff8ull, 0x000000001ffffff8ull, 0x00000003ffffffe0ull, 0x0000000000001f80ull, 0x000001ffc007ff80ull, 0x007fffffe007fe00ull, 0x00000007c003fc00ull, 0x00000000fffff000ull, 0x001ff83fffffe000ull, 0x0000000001ff8000ull, 0x00000007c03f8000ull, 0x0003fffffcff8000ull, 0x0003e7ff03ff0000ull, 0x0003ffffdffc0000ull, 0x0000f8003ff00000ull, 0x00000000ffc00000ull, 0x00000001ffc00000ull, 0x0001ffffffc00000ull, 0x00001ff8ffc00000ull, 0x0000000ffe000000ull, 0x00007fffc0000000ull, 0x007ffbff80000000ull, 0x000000ff80000000ull, 0x001fe03f80000000ull, 0x03ffffff00000000ull, 0x03ffffff00000000ull, 0x001fffff00000000ull, 0x000003fe00000000ull, 0x000ffffc00000000ull, 0x0001ffe000000000ull, 0x0003ffe000000000ull, 0x000ff00000000000ull
};
constexpr int FOREST_EN_NAT_PAGES = 29;
constexpr int FOREST_EN_NAT_SPRITES = 790;
constexpr unsigned FOREST_EN_NAT_TAB_BYTES = 15800u;
static const uint64_t FOREST_EN_SHEET_ZONES[FOREST_EN_NAT_PAGES] = {
    0x0003ffffffffffffull, 0x0003ffffffffffffull, 0x0003ffffffffffffull, 0x0003ffffffffffffull, 0x0003ffffffffffffull, 0x000000fffc7fffffull, 0x0001ffffffffffffull, 0x000000007fffff00ull, 0x000003f07fffff00ull, 0x0003fffffffff000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull, 0x000003f000000000ull
};
constexpr int TREE_NAT_PAGES = 40;
constexpr int TREE_NAT_SPRITES = 83;
constexpr int TREE_NAT_PARTS = 109;
constexpr unsigned TREE_NAT_TAB_BYTES = 4172u;
static const uint64_t TREE_SHEET_ZONES[TREE_NAT_PAGES] = {
    0x0001ffffffffffffull, 0x0001ffffffffffffull, 0x000000001fffffffull, 0x000000003fffffffull, 0x000000000000000full, 0x00000000007fffffull, 0x000000000000007full, 0x00000000000001ffull, 0x000000000fffffffull, 0x00000007f800003full, 0x0000000001fffffeull, 0x0000000ffff87ffeull, 0x00000000003ff03eull, 0x0000000001fffffcull, 0x0001ffffffffc000ull, 0x000000003fff0000ull, 0x0000000003fe0000ull, 0x0000000003fe0000ull, 0x0000000007fe0000ull, 0x0000000007fe0000ull, 0x0000000007fe0000ull, 0x0000000007fe0000ull, 0x0000000007fe0000ull, 0x0000000007fe0000ull, 0x000000007ffe0000ull, 0x0000000007fe0000ull, 0x0001fffffff80000ull, 0x0001ffffffc00000ull, 0x00000007ffc00000ull, 0x000000007f800000ull, 0x000000007f800000ull, 0x00000007f0000000ull, 0x0001fffff0000000ull, 0x0001ffff80000000ull, 0x0001fc0000000000ull, 0x0001f00000000000ull, 0x0001e00000000000ull, 0x0001800000000000ull, 0x0001800000000000ull, 0x0001800000000000ull
};
constexpr int TREE_EN_NAT_PAGES = 34;
constexpr int TREE_EN_NAT_SPRITES = 990;
constexpr unsigned TREE_EN_NAT_TAB_BYTES = 19800u;
static const uint64_t TREE_EN_SHEET_ZONES[TREE_EN_NAT_PAGES] = {
    0x000fffffffffffffull, 0x000fffffffffffffull, 0x000fffffffffffffull, 0x000fffffffffffffull, 0x000fffffffffffffull, 0x00000000003ffffcull, 0x00000000003ffffcull, 0x00000000003ffffcull, 0x00000007fffffffcull, 0x0007ffffffff1f00ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007f00ffff80000ull, 0x0007fffffff00000ull, 0x0007ffffc0000000ull, 0x0007ffffc0000000ull, 0x0007ffffc0000000ull, 0x000fffffc0000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull, 0x000ff80000000000ull
};
struct ForestSprite;
const ForestSprite &forest_nat_orig(int i);
int forest_nat_count(int i);
const ForestSprite *forest_nat_parts(int i);
const ForestSprite &forest_en_nat_sprite(int i);
const ForestSprite &tree_nat_orig(int i);
int tree_nat_count(int i);
const ForestSprite *tree_nat_parts(int i);
const ForestSprite &tree_en_nat_sprite(int i);
