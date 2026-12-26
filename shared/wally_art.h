// Los sprites de Wally: los mismos clips y cuadros en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/wally_sheets.h" // a la medida de su pantalla (platforms/psp/pack_wally.py)
#else
#include "wally_atlas.h"
#include "wally_bg_atlas.h"
#endif
