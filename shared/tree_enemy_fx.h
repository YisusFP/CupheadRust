#pragma once
// Estado solo visual de Treetop Trouble (tree_enemy_fx.cpp), que el core no guarda y que render_tree_enemies.cpp lee
// al dibujar: destellos de HitFlash, Animator de los mosquitos y de la capa FX del Woodpecker, relojes de las
// mariquitas y mariposas, efectos (explosiones, astillas de los troncos, humo de los disparos) y monedas recogidas.
// Indice por objeto: tipo << 6 | ranura de su id (ranuras < 64).
#include <cstdint>

struct TreeObjFx
{
    bool seen;
    float hp, x, y, cx, cy, sx, sy;
    float flash_time;
    int flash_frames;
    bool flashing, flash_on;
    float t;   // reloj propio (mariquita, mariposa, mosquito, capa FX del Woodpecker)
    uint8_t anim, vis; // ultimo anim de la vista; estado visual (mosquito)
    int var, loops, max_loops; // mariposa: P1..P4 y vueltas del Counter
};

// Efecto suelto: clip del atlas, posicion y transformacion. Las astillas de los troncos (SpriteDeathParts) llevan
// velocidad y gravedad acumulada.
struct TreeFx
{
    bool on;
    uint16_t clip;
    int16_t order; // < 0x7fff: orden que pisa el de la pista (puff con sortingOrder -1)
    float x, y, t, rot, sx, sy;
    float vx, vy, acc_g; // SpriteDeathParts
    bool part;
};

struct TreeCoinFx
{
    bool dying;
    float t;
    float sx, sy;
};

const int TREE_COINS = 5;
const int TREE_OBJ_FX = 9 * 64;
const int TREE_FX_MAX = 96;
extern TreeObjFx g_tree_obj[TREE_OBJ_FX];
extern TreeFx g_tree_fx[TREE_FX_MAX];
extern TreeCoinFx g_tree_coin[TREE_COINS];

inline int tree_obj_index(uint16_t id) { return ((id >> 8) & 15) * 64 + (id & 63); }

// Estados visuales del mosquito (Animator Mosquito.controller, segun FirstLetter/SecondLetter y Struggling)
enum TreeMosqVis : uint8_t
{
    MQV_PICK = 0, // Pick_Type antes de SetLetters: el sprite de la escena
    MQV_IDLE,
    MQV_TRANS_IN,
    MQV_STRUGGLE,
    MQV_TRANS_OUT,
    MQV_DEATH,
};
