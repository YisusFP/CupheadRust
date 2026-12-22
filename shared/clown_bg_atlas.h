#pragma once
#include "atlas_types.h"
// tools/pack_clown_atlas.py
namespace clown_bg {
constexpr int pages = 3;
enum Clip { Fair, Rails, Signs, Wheel, Rim, Red, Blue, Yellow, Stop, Go, Off, Lights, Bulbs, SignLights, WheelLight };
static constexpr SpriteAnimDef clips[] = {
    {0, 1, 12.00000f, true}, // Fair
    {1, 1, 12.00000f, true}, // Rails
    {2, 1, 12.00000f, true}, // Signs
    {3, 1, 12.00000f, true}, // Wheel
    {4, 1, 12.00000f, true}, // Rim
    {5, 1, 12.00000f, true}, // Red
    {6, 1, 12.00000f, true}, // Blue
    {7, 1, 12.00000f, true}, // Yellow
    {8, 1, 12.00000f, true}, // Stop
    {9, 1, 12.00000f, true}, // Go
    {10, 1, 12.00000f, true}, // Off
    {11, 1, 12.00000f, true}, // Lights
    {12, 1, 12.00000f, true}, // Bulbs
    {13, 1, 12.00000f, true}, // SignLights
    {14, 1, 12.00000f, true}, // WheelLight
};
static constexpr SpriteFrame frames[] = {
    { 0, 2, 2, 1440, 820, -720, -410 }, // Fair
    { 0, 2, 824, 1440, 820, -720, -410 }, // Rails
    { 1, 2, 2, 1440, 820, -720, -410 }, // Signs
    { 0, 322, 1646, 318, 322, -164, -161 }, // clown_bg_ferris_0004
    { 0, 2, 1646, 318, 324, -161, -162 }, // clown_bg_ferris_0002
    { 0, 110, 1972, 51, 54, -26, 2 }, // clown_bg_cart_red
    { 0, 2, 1972, 52, 55, -26, 1 }, // clown_bg_cart_blue
    { 0, 56, 1972, 52, 55, -26, 1 }, // clown_bg_cart_yellow
    { 0, 322, 1970, 169, 76, -81, -32 }, // clown_bg_light_red
    { 0, 642, 1857, 166, 79, -81, -32 }, // clown_bg_light_green
    { 0, 493, 1970, 169, 76, -84, -32 }, // clown_bg_light_off
    { 1, 2, 824, 1440, 820, -720, -410 }, // Lights
    { 2, 2, 2, 1440, 820, -720, -410 }, // Bulbs
    { 2, 2, 824, 1440, 820, -720, -410 }, // SignLights
    { 0, 642, 1646, 95, 209, -48, -46 }, // clown_bg_ferris_light_0002
};
}
