// Los sprites de Grim: los mismos clips y cuadros en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/grim_sheets.h" // a la medida de su pantalla (platforms/psp/pack_grim.py)
#else
#include "grim_atlas.h"
#include "grim_bg_atlas.h"
#endif
