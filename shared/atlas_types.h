#pragma once
#include <cstdint>

// En C++17 (PSP) deduplica tablas constantes incluidas en varios .cpp; en C++14 (MSVC) mantiene static const.
#if defined(__cplusplus) && __cplusplus >= 201703L
#define CH_RODATA inline const
#else
#define CH_RODATA static const
#endif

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

// El mismo dibujo con otros colores: cada canal nuevo es una suma de los tres y una constante (0 a 255). La PSP repinta
// asi la paleta en vez de guardar dos hojas (platforms/psp/palette_tone.h).
struct PaletteTone
{
    float m[3][4];
};

struct SpriteAnimDef
{
    uint16_t start;
    uint16_t count;
    float fps;
    bool loop;
};
