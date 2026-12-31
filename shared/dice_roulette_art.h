// Los sprites de Pirouletta: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_roulette_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_roulette.py)
#else
#include "dice_roulette_atlas.h"
#endif
