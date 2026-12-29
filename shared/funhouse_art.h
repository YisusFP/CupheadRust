#pragma once
// Los sprites de Funhouse Frazzle: en PC, los dos atlas enteros; en la PSP, sus hojas (platforms/psp/pack_funhouse.py),
// donde un dibujo grande puede venir en varios trozos y las escalas de cada clip ya van incluidas.
#ifdef __PSP__
#include "../platforms/psp/funhouse_sheets.h"
namespace funhouse_bg
{
using funhouse_art::frames; // una sola tabla para los dos
}
#else
#include "funhouse_atlas.h"
#include "funhouse_bg_atlas.h"
#endif
