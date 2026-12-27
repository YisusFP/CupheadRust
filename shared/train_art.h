// Los sprites del Phantom Express: los mismos clips en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/train_sheets.h" // a la medida de su pantalla (platforms/psp/pack_train.py)
#else
#include "train_atlas.h"
#include "train_bg_atlas.h"
#endif
