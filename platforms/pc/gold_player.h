#pragma once
#include "app.h"

// Tras game_set_super al entrar a un nivel o reintentar: carga las hojas de los Super Arts II y III y, en segundo plano,
// el jugador dorado. En avion no hace falta ninguna de las dos.
void supers_enter_level(SDL_Renderer *r, const GameState &state, bool on_foot, bool mugman);
void supers_shutdown();
