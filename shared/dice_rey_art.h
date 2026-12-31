// Los sprites del tablero del Rey Dado y su pelea final: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_rey_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_rey.py)
#else
#include "dice_rey_atlas.h"
#endif
