#pragma once
#include "isle1_rooms_native_sheets.h"
// GENERADO por platforms/psp/pack_mausoleum.py. No editar a mano.
// Los tres mausoleos. Los trozos de la tabla estan en texeles: DENSITY dice cuantos son una unidad.
constexpr int MAUS_NAT_PAGES = 19;
constexpr int MAUS_NAT_FRAMES = 662; // los de MAUS_FRAMES y los 120 de la luz de la ventana
constexpr unsigned MAUS_NAT_TAB_BYTES = 16508;
constexpr float MAUS_NAT_DENSITY = 0.3375f, MAUS_NAT_RAY_DENSITY = 0.08f;
constexpr int MAUS_NAT_GROUP_RAYS = 5; // detras de los de MausGroup
constexpr int MAUS_NAT_GROUP_FIRST[] = {0, 1, 4, 7, 12, 17};
constexpr int MAUS_NAT_GROUP_COUNT[] = {1, 3, 3, 5, 5, 2};
