#pragma once
#include <SDL.h>
#include "ffi_core.h"

// Proyectiles de Spread, Chaser, Lobber, Charge y Roundabout (game_weapon_shots) con los sprites de weapons_atlas.
// Carga su atlas la primera vez que se usa; render_weapons_free lo libera al cerrar.
void draw_weapon_shots(SDL_Renderer *r, const GameState &state);
// Icono de LevelHUDWeapon al cambiar Shot-A / Shot-B; va antes de la tarjeta de vida para salir detras de ella.
void draw_weapon_switch_icon(SDL_Renderer *r, const GameState &state, float card_cx, float card_top);
void render_weapons_free();
