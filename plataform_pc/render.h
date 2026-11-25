#pragma once
#include <SDL.h>
#include "assets.h"
#include "ffi_core.h"

extern float g_cam_x;
extern float g_cam_y;

inline float to_screen_fx(float wx) { return wx - g_cam_x + 640.0f; }
inline float to_screen_fy(float wy) { return 360.0f - (wy - g_cam_y); }
inline int to_screen_x(float wx) { return (int)to_screen_fx(wx); }
inline int to_screen_y(float wy) { return (int)to_screen_fy(wy); }

void draw_rect(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);
void draw_box(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);

void draw_player_shadow(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_player(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_bullets(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_hud(SDL_Renderer *r, const GameState &state, const Sprite &hud);
void draw_enemy(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_bg_carrots(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_radish(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_enemy_bullet(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_vfx(SDL_Renderer *r, const GameState &state, const Assets &assets, bool behind_player);
void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Sprite *pages);

void render_game(SDL_Renderer *r, const GameState &state, const Assets &assets, bool show_debug);
