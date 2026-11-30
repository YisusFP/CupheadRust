#pragma once
#include <SDL.h>
#include "assets.h"
#include "ffi_core.h"

extern float g_cam_x;
extern float g_cam_y;
extern float g_cam_zoom;

inline float to_screen_fx(float wx) { return (wx - g_cam_x) * g_cam_zoom + 640.0f; }
inline float to_screen_fy(float wy) { return 360.0f - (wy - g_cam_y) * g_cam_zoom; }
inline int to_screen_x(float wx) { return (int)to_screen_fx(wx); }
inline int to_screen_y(float wy) { return (int)to_screen_fy(wy); }

void draw_rect(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);
void draw_box(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);

void draw_player_shadow(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_player(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_bullets(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_hud(SDL_Renderer *r, const GameState &state, const Sprite &hud, float displayed_super_meter);
void draw_enemy(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_bg_carrots(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_radish(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_enemy_bullet(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_vfx(SDL_Renderer *r, const GameState &state, const Assets &assets, bool behind_player);
void draw_devil_frame(SDL_Renderer *r, const Sprite *pages, const DevilSpriteFrame &f,
                      float base_x, float base_y, bool flip_x, bool hit_flash,
                      float scale = 1.0f, Uint8 cr = 255, Uint8 cg = 255, Uint8 cb = 255, Uint8 alpha = 255,
                      float scale_y = -1.0f);
void draw_devil_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_devil_hell_bg(SDL_Renderer *r, const GameState &state, const Assets &assets, const DevilTransView &tv);
void draw_devil_cave(SDL_Renderer *r, const Assets &assets, bool front); // camara ya desplazada por el scroll
void draw_slime_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_frogs_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_flower_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_blimp_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Sprite *pages);
void draw_iris(SDL_Renderer *r, const Sprite *pages, float norm_progress, bool opening);

struct EndScreenState;
void render_game(SDL_Renderer *r, const GameState &state, Assets &assets,
                 const EndScreenState *end, bool show_debug, double render_time, float displayed_super_meter,
                 bool present = true);
