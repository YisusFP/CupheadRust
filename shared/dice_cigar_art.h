// Los sprites de Mr. Wheezy: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/dice_cigar_sheets.h" // a la medida de su pantalla (platforms/psp/pack_dice_cigar.py)
#else
#include "dice_cigar_atlas.h"
#endif
