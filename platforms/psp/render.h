#pragma once
#include "assets.h"
#include "ffi_psp.h"

extern float g_cam_x;
extern float g_cam_y;

inline float to_screen_fx(float wx) { return (wx - g_cam_x + 640.0f) * 0.375f; }
inline float to_screen_fy(float wy) { return (360.0f - (wy - g_cam_y)) * 0.375f; }

void render_init();
void render_shutdown();
void render_frame(const GameState &state, const Assets &assets, bool show_debug);

void draw_rect(float x, float y, float w, float h, uint32_t abgr);
void draw_box(float x, float y, float w, float h, uint32_t abgr);
void draw_layer(const Texture2D &tex, float x, float y, float w, float h);

void draw_player_shadow(const GameState &state, const Texture2D cuphead_pages[]);
void draw_player(const GameState &state, const Texture2D cuphead_pages[]);
void draw_bullets(const GameState &state, const Texture2D cuphead_pages[]);
void draw_hud(const GameState &state, const Texture2D &hud);

void draw_enemy(const GameState &state, const Assets &assets);
void draw_bg_carrots(const GameState &state, const Assets &assets);
void draw_radish(const GameState &state, const Assets &assets);
void draw_enemy_bullet(const GameState &state, const Assets &assets);
void draw_vfx(const GameState &state, const Assets &assets, bool behind_player);
