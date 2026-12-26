// Los sprites del Dr. Kahl: los mismos clips y cuadros en las dos plataformas, cada una con sus hojas.
#pragma once
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/robot_sheets.h" // a la medida de su pantalla (platforms/psp/pack_robot.py)
#else
#include "robot_atlas.h"
#include "robot_bg_atlas.h"
#endif
