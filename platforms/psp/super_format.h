#pragma once
// Tablas de super{2,3}_{ch,mm}.bin (pack_supers.py): las lee super_bank.h y las dibuja super_shapes.h.
#include "../../shared/super_arts_types.h"
// Una mancha de un solo color: relleno en tiras de filas y contornos con su normal, para el borde suave.
struct SuperShape {uint8_t r,g,b,a;uint16_t strip,strips,loop,loops;};
struct SuperRun {uint16_t first,count;};
struct SuperRow {int16_t y,left,right;};           // unidades del juego por 4, desde el pivote y hacia abajo
struct SuperPoint {int16_t x,y;int8_t nx,ny;};     // normal hacia fuera, por 60
static_assert(sizeof(SuperFrame)==16 && sizeof(SuperPiece)==14 && sizeof(SuperShape)==12);
static_assert(sizeof(SuperRow)==6 && sizeof(SuperPoint)==6);
struct SuperTables {
    const SuperFrame* frames;
    const SuperPiece* pieces;
    const SuperShape* shapes;
    const SuperRun* strips;
    const SuperRow* rows;
    const SuperRun* loops;
    const SuperPoint* points;
};
const SuperTables& psp_super_tables(); // gu_assets.cpp
