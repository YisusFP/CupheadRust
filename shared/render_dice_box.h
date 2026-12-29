// Cajas del palacio del Rey Dado: lo que se ve en un nivel mientras no tenga sus sprites. Cuando su chat los ponga,
// render_dice_<nombre>.cpp deja de usar este archivo; cuando ya no lo use ninguno, se borra.
#pragma once
#include "render.h"

namespace dice_box
{
// Camara, fondo liso, nombre del nivel y barra de vida (max_hp 0 = sin barra).
void scene(SDL_Renderer *r, const GameState &state, const char *name, SDL_Color back, float hp, float max_hp, float flash);
// Todo lo que toca, segun el nucleo: amarillo recibe disparos, rojo lastima, rosa se parrea, azul se pisa, gris frena balas.
void colliders(SDL_Renderer *r, const GameState &state);
// Cruz en el `transform` de una pieza y su nombre. En mundo.
void tag(SDL_Renderer *r, float x, float y, const char *name, SDL_Color color = {240, 240, 235, 255});
// `NOMBRE n t.tt`: clip y segundos en el.
void tag_clip(SDL_Renderer *r, float x, float y, const char *name, int clip, float t);
// Letra de 3x5 en pantalla: solo mayusculas, numeros y . - ? !
void text(SDL_Renderer *r, float x, float y, float size, const char *line, SDL_Color color);
// Cuphead a pie con sus disparos y efectos.
void player(SDL_Renderer *r, const GameState &state, const Assets &assets);
// Cuphead en avion; EX, bombas y super, con circulos.
void player(SDL_Renderer *r, const GameState &state, const Assets &assets, const PlaneView &plane);
}
