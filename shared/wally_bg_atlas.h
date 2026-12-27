#pragma once
#include "atlas_types.h"
// tools/pack_wally_atlas.py
namespace wally_bg {
constexpr int pages = 3;
enum Clip { L8A, L8B, L7A, L7B, L6A, L6B, L5A, L5B, L4A, L4B, L3A, L3B, L2A, L2B, L1A, L1B, Portrait };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // L8A
    {1, 1, 12.00000f, true}, // L8B
    {2, 1, 12.00000f, true}, // L7A
    {3, 1, 12.00000f, true}, // L7B
    {4, 1, 12.00000f, true}, // L6A
    {5, 1, 12.00000f, true}, // L6B
    {6, 1, 12.00000f, true}, // L5A
    {7, 1, 12.00000f, true}, // L5B
    {8, 1, 12.00000f, true}, // L4A
    {9, 1, 12.00000f, true}, // L4B
    {10, 1, 12.00000f, true}, // L3A
    {11, 1, 12.00000f, true}, // L3B
    {12, 1, 12.00000f, true}, // L2A
    {13, 1, 12.00000f, true}, // L2B
    {14, 1, 12.00000f, true}, // L1A
    {15, 1, 12.00000f, true}, // L1B
    {16, 3, 12.00000f, true}, // Portrait
};
static constexpr SpriteFrame frames[] = {
    { 1, 2, 833, 1096, 829, -1097, -414 }, // L8A
    { 1, 2, 2, 1097, 829, -1, -414 }, // L8B
    { 1, 1101, 2, 930, 384, -948, -414 }, // L7A
    { 1, 1101, 388, 930, 384, -18, -414 }, // L7B
    { 2, 982, 2, 977, 591, -978, -220 }, // L6A
    { 2, 2, 2, 978, 591, -1, -220 }, // L6B
    { 1, 985, 1664, 980, 318, -981, 71 }, // L5A
    { 1, 2, 1664, 981, 318, -1, 71 }, // L5B
    { 0, 2, 1031, 1776, 445, -1776, -32 }, // L4A
    { 0, 2, 584, 1777, 445, 0, -32 }, // L4B
    { 0, 1151, 1568, 763, 88, -784, 326 }, // L3A
    { 0, 1151, 1478, 764, 88, -21, 326 }, // L3B
    { 0, 2, 1478, 1147, 169, -1190, 245 }, // L2A
    { 0, 2, 1649, 1147, 169, -43, 245 }, // L2B
    { 0, 2, 293, 1805, 289, -1955, 124 }, // L1A
    { 0, 2, 2, 1806, 289, -150, 124 }, // L1B
    { 0, 2, 1820, 219, 226, -111, -119 }, // death_card_mugshot_bird_house
    { 0, 223, 1820, 220, 217, -112, -110 }, // death_card_mugshot_bird_baby
    { 0, 445, 1820, 219, 217, -111, -110 }, // death_card_mugshot_bird_stretcher
};
}
