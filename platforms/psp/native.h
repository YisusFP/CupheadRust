#pragma once
#include "ffi_psp.h"
#include "SDL.h"
void gu_init();
void gu_begin();
void gu_flush();
// Recorte de lo tapado y lo vacio (occlusion.h).
void gu_world_begin(bool layered);
void gu_world_end();
unsigned gu_paced_elapsed(unsigned measured); // Tiempo de pantalla del ultimo cuadro.
bool gu_pacing();
void gu_toggle_pacing();
void gu_kick(); // El GE arranca con lo que ya tiene. Antes de cualquier trabajo largo de CPU.
bool gu_culling();
void gu_toggle_culling();
void gu_bind(const SDL_Texture* t,const void* image,const uint32_t* palette);
void cover_open(unsigned level);
bool coverSerial_ready();
const Cover* cover_load(SDL_Texture*);
void gu_bake_close();
const Cover* cover_known(const SDL_Texture*); // Nulo hasta que la hoja se enlaza por primera vez.
void gu_pollen_effect(float remaining);
// Grano de pelicula (film_grain.h). gu_present lo pone solo; se llama antes solo si algo va por encima.
void gu_film_grain();
void gu_skip_film_grain();
void gu_wake_film_grain();
bool gu_film_grain_on();
void gu_toggle_film_grain();
void gu_toggle_stats();
void gu_count_tick(unsigned level);
void gu_present(const char* menu, const char* stats, bool sync = true);
void gu_stop();
void gu_character(bool);
void gu_level(uint8_t id);
void gu_draw(const GameState& s, bool last = false); // last: nadie pinta nada encima; el grano puede ir ya.
void gu_release();
void cache_reset();
void cache_frame();
void invalidate_texture_binding();
bool cache_bind(SDL_Texture* tex,int y0=0,int y1=512); // Texel rows that will be sampled.
void cache_lazy(bool);
void warm_far_scenery();
void cache_idle(bool capped);
// Texture coordinates are in logical atlas pixels, destinations in scene pixels.
struct GuStrip { float x0,y0,x1,y1,u0,v0,u1,v1; };
void gu_draw_strips(SDL_Texture*,const GuStrip*,int);
bool cache_opaque(const SDL_Texture*,int u,int v);
void tree_window_draw(SDL_Texture*,int index,float x,float y);
extern unsigned cache_misses, cache_errors;
