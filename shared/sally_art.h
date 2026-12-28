// Los sprites de Sally Stageplay: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/sally_sheets.h" // a la medida de su pantalla (platforms/psp/pack_sally.py)
#else
#include "sally_atlas.h"
#include "sally_bg_atlas.h"
#endif
