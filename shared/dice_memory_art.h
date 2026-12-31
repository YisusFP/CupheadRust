// Los sprites de Mr. Chimes: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_memory_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_memory.py)
#else
#include "dice_memory_atlas.h"
#endif
