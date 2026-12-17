#pragma once
#include "ffi_psp.h"
#include "SDL.h"
void gu_init();
void gu_begin();
void gu_flush();
void gu_pollen_effect(float remaining);
void gu_toggle_stats();
void gu_count_tick(unsigned level);
void gu_present(const char* menu, const char* stats, bool sync = true);
void gu_stop();
void gu_character(bool);
void gu_level(uint8_t id);
void gu_draw(const GameState& s);
void gu_release();
void cache_reset();
void cache_frame();
void invalidate_texture_binding();
bool cache_bind(SDL_Texture* tex);
// Texture coordinates are in logical atlas pixels, destinations in scene pixels.
struct GuStrip { float x0,y0,x1,y1,u0,v0,u1,v1; };
void gu_draw_strips(SDL_Texture*,const GuStrip*,int);
bool cache_opaque(const SDL_Texture*,int u,int v);
void tree_window_draw(SDL_Texture*,int index,float x,float y);
extern unsigned cache_misses, cache_errors;
