#pragma once
#include "../../shared/render.h"
// Que hojas de un banco van siempre en memoria y cuales se turnan (phase_bank.h).
struct PhasePlan {
    const char *name,*bank,*late;   // Hojas assets/<name>_atlas_N.gu. `late`: banco HDB1 con las que se leen al vuelo.
    int pages;
    const unsigned char* scale;     // Texeles por unidad de cada hoja, en octavos.
    short fixed[2][2],phase[4][2];  // Desde la primera hoja hasta la siguiente a la ultima.
    int phases;
    unsigned keep;                  // Memoria libre que se deja para el resto.
    const char* table;              // Tablas de sus dibujos, que tampoco ocupan sitio en los demas niveles.
    unsigned tableBytes;
};
// Devuelve las tablas, o nulo si el banco no se puede usar.
const void* phase_open(const PhasePlan&,Sprite* pages);
void phase_want(int turn,int phase);   // En segundo plano, a trozos.
void phase_need(int turn,int phase);   // Ahora mismo, con la pantalla tapada.
bool phase_ready(int turn,int phase);
void phase_pump();
