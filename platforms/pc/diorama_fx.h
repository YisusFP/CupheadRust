#pragma once
#include <SDL.h>
#include "ffi_core.h"

// Efecto visual opcional solo para PC: profundidad de campo (tilt-shift), bloom real por
// luminancia, contraste filmico con sombras teñidas, neblina entre capas y brasas con bokeh.
// Apagado por defecto: F6 activa/desactiva, F7 cambia de preset.
bool diorama_fx_is_enabled();
void diorama_fx_toggle();
void diorama_fx_next_preset();
const char *diorama_fx_preset_name();

// Captura del mundo antes del HUD (o del fondo en mapa/casa/menus). Devuelve true si redirigio el target.
bool diorama_fx_begin_scene(SDL_Renderer *r);
// Neblina atmosferica opcional entre el fondo lejano y la arena de combate (solo si esta activo).
void diorama_fx_draw_mid_haze(SDL_Renderer *r, float time_sec);
// Compone la escena capturada con DoF + bloom real + contraste + acentos dinamicos del nivel.
void diorama_fx_end_level(SDL_Renderer *r, const GameState &state, double time_sec);
// Compone la escena capturada en mapa/casa/tienda/menus (sin entidades de combate).
void diorama_fx_end_ambient(SDL_Renderer *r, float time_sec);

void diorama_fx_reset();
void diorama_fx_free();
