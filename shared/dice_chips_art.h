// Los sprites de Chips Bettigan: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_chips_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_chips.py)
#else
#include "dice_chips_atlas.h"
#endif
