#pragma once
#include "ffi_core.h"
#include <SDL.h>
#include <cstdint>
#include <vector>

// El arte (.charte) del nivel custom que se juega. render_custom.cpp.

// Lo usa desde ahora. False si no sirve: el nivel se juega igual, con formas de colores.
bool custom_art_open(SDL_Renderer *r, std::vector<uint8_t> file);
void custom_art_close();
// F1: las cajas y formas de todo, tambien de lo que ya tiene dibujo. True si el nivel es de avion.
bool draw_custom_boxes(SDL_Renderer *r, const GameState &state);
