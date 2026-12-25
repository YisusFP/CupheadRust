#pragma once
#include <cstdint>

struct SpriteFrame
{
    uint8_t page;
    int16_t x, y, w, h;
    int16_t ox, oy;
};

// Un trozo de un cuadro que se guarda en varios rectangulos (platforms/psp/pack_baroness.py). `dx`, `dy`: donde va
// dentro del cuadro; `more`: le sigue otro trozo.
struct SpritePart
{
    uint8_t page, more;
    int16_t x, y, w, h;
    int16_t dx, dy;
};

struct SpriteAnimDef
{
    uint16_t start;
    uint16_t count;
    float fps;
    bool loop;
};
