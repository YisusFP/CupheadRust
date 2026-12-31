// Los sprites de Pip and Dot: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_domino_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_domino.py)
#else
#include "dice_domino_atlas.h"
#endif
