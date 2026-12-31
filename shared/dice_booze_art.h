// Los sprites de Tipsy Troop: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_booze_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_booze.py)
#else
#include "dice_booze_atlas.h"
#endif
