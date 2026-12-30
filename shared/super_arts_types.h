#pragma once
// Los cuadros de los Super Arts II y III (tools/pack_supers.py), en PC y en PSP.
#include <cstdint>

// Un cuadro: esquina respecto al pivote, unidades por texel y sus trozos.
struct SuperFrame
{
    float left, top, unit;
    uint16_t first, count;
};
// Un trozo: donde esta en la hoja y donde va dentro del cuadro, en texeles.
struct SuperPiece
{
    int16_t page, x, y, w, h, dx, dy;
};
