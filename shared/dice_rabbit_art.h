// Los sprites de Hopus Pocus: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_rabbit_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_rabbit.py)
#else
#include "dice_rabbit_atlas.h"
#endif
