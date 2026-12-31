// Los sprites de Phear Lap: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_horse_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_horse.py)
#else
#include "dice_horse_atlas.h"
#endif
