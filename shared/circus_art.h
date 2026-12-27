#pragma once
// Los sprites de Funfair Fever: en PC, el atlas entero; en la PSP, sus hojas (platforms/psp/pack_circus.py), donde un
// dibujo grande puede venir en varios trozos.
#ifdef __PSP__
#include "../platforms/psp/circus_sheets.h"
namespace circus_art
{
inline float unit_x(const Image &s) { return s.ux; }
inline float unit_y(const Image &s) { return s.uy; }
inline bool more(const Image &s) { return s.more; }
}
#else
#include "circus_atlas.h"
namespace circus_art
{
constexpr int decor_count = int(sizeof(decor) / sizeof(decor[0]));
inline float unit_x(const Image &s) { return s.unit; }
inline float unit_y(const Image &s) { return s.unit; }
inline bool more(const Image &) { return false; }
}
#endif
