// Los sprites de Captain Brineybeard: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/pirate_sheets.h" // a la medida de su pantalla (platforms/psp/pack_pirate.py)
#else
#include "pirate_atlas.h"
#include "pirate_bg_atlas.h"
#endif
