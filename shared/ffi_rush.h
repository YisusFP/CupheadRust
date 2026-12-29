// Boss rush (`core/src/rush/`): jefes seguidos con la misma vida. El orden de llamadas esta en `rush/mod.rs`.
#pragma once
#include "ffi_core.h"

const uint8_t RUSH_ISLE_1 = 0;
const uint8_t RUSH_ISLE_2 = 1;
const uint8_t RUSH_ISLE_3 = 2;
const uint8_t RUSH_ALL = 3; // todos los jefes; una vida mas por cada isla superada

const uint8_t RUSH_PLAYING = 0; // la pelea sigue
const uint8_t RUSH_NEXT = 1;    // cargar rush_level
const uint8_t RUSH_WON = 2;
const uint8_t RUSH_LOST = 3;

const uint8_t RUSH_NO_LEVEL = 0xFF; // rush_level: ya no queda nada que cargar
const int RUSH_MAX_BOSSES = 19;

// La guarda la plataforma entre un nivel y otro.
struct RushRun
{
    float splits[RUSH_MAX_BOSSES]; // segundos de cada jefe, en el orden de rush_route
    float super_meter;
    uint32_t hub[5]; // lo que conserva el palacio del Rey Dado; solo lo toca Rust
    uint16_t parries;
    uint16_t supers;
    uint16_t hits; // vidas perdidas
    uint8_t mode;
    uint8_t difficulty;
    uint8_t boss; // jefe en curso, desde 0
    uint8_t hp;   // vida al entrar al siguiente nivel (0 = aun no se juega ninguno)
    uint8_t mini; // minijefe del palacio que toca (0 = tablero)
    uint8_t status;
    bool inside;
    bool extra_life; // se acaba de ganar una vida por pasar de isla
    uint8_t _pad[2];
};
static_assert(sizeof(RushRun) == 116, "RushRun no coincide con Rust");
static_assert(offsetof(RushRun, hub) == 80, "RushRun::hub");
static_assert(offsetof(RushRun, mode) == 106, "RushRun::mode");
static_assert(offsetof(RushRun, extra_life) == 113, "RushRun::extra_life");

extern "C"
{
    void rush_reset(RushRun *run, uint8_t mode, uint8_t difficulty, uint32_t seed);
    uint8_t rush_level(const RushRun *run);
    void rush_enter(GameState *state, RushRun *run); // despues de armas y amuleto
    uint8_t rush_leave(const GameState *state, RushRun *run);
    uint32_t rush_route(uint8_t mode, uint8_t *out, uint32_t cap);
}
