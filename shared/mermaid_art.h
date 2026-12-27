#pragma once
#include "atlas_types.h"
// Los clips de Cala Maria: en PC, el atlas entero; en la PSP, las hojas de platforms/psp/pack_mermaid.py.
#ifdef __PSP__
#include "../platforms/psp/mermaid_sheets.h" // a la medida de su pantalla (platforms/psp/pack_mermaid.py)
#else
#include "mermaid_atlas.h"
#include "mermaid_bg_atlas.h"
#endif
