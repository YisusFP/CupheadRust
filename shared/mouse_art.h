// Los sprites de Werner Werman: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/mouse_sheets.h" // a la medida de su pantalla (platforms/psp/pack_mouse.py)
#else
#include "mouse_atlas.h"
#include "mouse_bg_atlas.h"
#endif
