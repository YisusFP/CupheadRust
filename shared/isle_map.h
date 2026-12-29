#pragma once
#include <cstdint>
#include "atlas_types.h"

// Tipos de los mapas que salen de su escena de Unity (tools/world_map_pack.py): shared/world2_map_atlas.h,
// shared/world3_map_atlas.h y shared/world4_map_atlas.h. Los dibuja worldmap2.cpp.
struct IsleStep { uint16_t first; uint8_t count; };           // piezas de un cuadro: frames[first ...]
// Cuadros: steps[first ...]. scale: las luces difuminadas del infierno van guardadas mas chicas.
struct IsleAnim { uint16_t first; uint8_t steps; float fps; float scale = 1.0f; };

enum IsleBand : uint8_t { ISLE_GROUND, ISLE_SORTED, ISLE_OVER };
// ISLE_OPEN_LATE: no sale hasta que se quita lo viejo (seeDisabledOnlyDuringTransition).
enum IsleWhen : uint8_t { ISLE_ALWAYS, ISLE_OPEN, ISLE_CLOSED, ISLE_OPEN_LATE };

// depth: altura del objeto en el mapa (MapSprite pone z = y). order: solo en ISLE_OVER, para el jugador que un
// MapLayerChanger subio. gate: bit de compuerta; el numero de compuertas = mausoleo; -1 ninguna.
struct IsleLayer
{
    uint8_t anim;
    float wx, wy, depth;
    int16_t order;
    IsleBand band;
    int8_t gate;
    IsleWhen when;
    bool wave;
};

// MapParallaxLayer, delante de todo: su sitio es (wx, wy) + camara * rate.
struct IsleParallax { uint8_t anim; float wx, wy, rate; };

// over: orden si la bandera va siempre encima; 0: se ordena con el jugador por `depth`.
struct IsleFlagSpot { float wx, wy, shadow_x, shadow_y, depth; int16_t over; };

enum IsleFlag : uint8_t
{
    ISLE_FLAG_NONE,
    ISLE_FLAG_EXPERT,
    ISLE_FLAG_EXPERT_S,
    ISLE_FLAG_CONTRACT_A,
    ISLE_FLAG_CONTRACT,
    ISLE_FLAG_SHADOW,
    ISLE_FLAG_RUN,
    ISLE_FLAG_RUN_A,
    ISLE_FLAG_RUN_P,
    ISLE_FLAG_KINDS,
};
