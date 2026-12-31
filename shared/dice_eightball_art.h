// Los sprites de Mangosteen: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_eightball_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_eightball.py)
#else
#include "dice_eightball_atlas.h"
#endif
