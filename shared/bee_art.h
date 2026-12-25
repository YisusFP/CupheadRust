// Los sprites de Rumor Honeybottoms: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/bee_sheets.h" // a la medida de su pantalla (platforms/psp/pack_bee.py)
#else
#include "bee_atlas.h"
#include "bee_bg_atlas.h"
#endif
