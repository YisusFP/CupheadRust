#pragma once
#include <cstdint>

struct SpriteFrame
{
    uint8_t page;
    int16_t x, y, w, h;
    int16_t ox, oy;
};

struct SpriteAnimDef
{
    uint16_t start;
    uint16_t count;
    float fps;
    bool loop;
};
