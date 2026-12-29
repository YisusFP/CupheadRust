// El palacio del Rey Dado: quien dibuja cada nivel. Cada funcion vive en su shared/render_dice_<nombre>.cpp.
#pragma once
#include "render.h"

void draw_dice_rey(SDL_Renderer *r, const GameState &state, const Assets &assets); // tablero y pelea final
void draw_dice_rey_top(SDL_Renderer *r, const GameState &state, const Assets &assets); // su capa Top, encima del HUD
void draw_dice_booze(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_chips(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_cigar(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_domino(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_eightball(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_horse(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_memory(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_rabbit(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_roulette(SDL_Renderer *r, const GameState &state, const Assets &assets);

void draw_palace_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
