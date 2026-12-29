#pragma once
// Los sprites de Perilous Piers: en PC, el atlas entero; en la PSP, sus hojas (platforms/psp/pack_harbour.py), donde un
// dibujo grande puede venir en varios trozos.
#ifdef __PSP__
#include "../platforms/psp/harbour_sheets.h"
namespace harbour_art
{
inline float unit_x(const Image &s) { return s.ux; }
inline float unit_y(const Image &s) { return s.uy; }
inline bool more(const Image &s) { return s.more; }
// Cuantas entradas de `sprites` ocupa cada cuadro de una capa de agua.
inline int water_pieces(const Water &w) { return w.pieces; }
}
#else
#include "harbour_atlas.h"
namespace harbour_art
{
constexpr int decor_count = int(sizeof(decor) / sizeof(decor[0]));
inline float unit_x(const Image &s) { return s.unit; }
inline float unit_y(const Image &s) { return s.unit; }
inline bool more(const Image &) { return false; }
inline int water_pieces(const Water &) { return 1; }
}
#endif
