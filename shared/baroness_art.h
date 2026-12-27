// Los sprites de la Baronesa: los mismos clips y cuadros en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/baroness_sheets.h" // a la medida de su pantalla (platforms/psp/pack_baroness.py)
#else
#include "baroness_atlas.h"
#include "baroness_bg_atlas.h"
#endif
