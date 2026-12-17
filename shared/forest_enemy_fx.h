#pragma once
// Estado solo visual de los enemigos de Forest Follies (forest_enemy_fx.cpp), que el core no guarda y que
// render_forest_enemies.cpp lee al dibujar. Indice por objeto: kind << 4 | ranura de su id (ranuras < 16).
#include <cstdint>

struct ForestObjFx
{
    bool seen;
    float hp, x, y, cx, cy;
    float flash_time;
    int flash_frames;
    bool flashing, flash_on;
    float t, t_off; // reloj propio (mariposa) / fase aleatoria (semilla)
    float sx;       // espejo aleatorio
    int var, loops, max_loops;
    float trail_wait;
    int idle_phase;
    float idle_wait;
};

struct ForestFx
{
    bool on;
    uint16_t clip;
    float x, y, t, rot, sx, sy;
};

// LevelCoin.Collect: momento de la recogida (reloj del tick) y volteo aleatorio del sprite.
struct ForestCoinFx
{
    bool dying;
    float t;
    float sx, sy;
};

const int FOREST_COINS = 5;
const int FOREST_OBJ_FX = 14 * 16;
const int FOREST_FX_MAX = 48;
extern ForestObjFx g_forest_obj[FOREST_OBJ_FX];
extern ForestFx g_forest_fx[FOREST_FX_MAX];
extern ForestCoinFx g_forest_coin[FOREST_COINS];

inline int forest_obj_index(uint16_t id) { return ((id >> 8) & 15) * 16 + (id & 15); }
