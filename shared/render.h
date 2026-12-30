#pragma once
#include <SDL.h>
#include "assets.h"
#include "ffi_core.h"

extern float g_cam_x;
extern float g_cam_y;
extern float g_cam_zoom;
extern uint8_t g_equipped_charm;
extern const GameState *g_prev_game_state;
extern float g_render_alpha;

inline float render_lerp_pos(float a, float b, float t, float max_jump = 240.0f)
{
    const float d = b - a;
    return (d >= -max_jump && d <= max_jump) ? (a + d * t) : b;
}

void render_set_interp(const GameState *prev, float alpha);
void render_interpolate_gamestate(GameState &dst, const GameState &prev, const GameState &curr, float alpha);

inline float to_screen_fx(float wx) { return (wx - g_cam_x) * g_cam_zoom + 640.0f; }
inline float to_screen_fy(float wy) { return 360.0f - (wy - g_cam_y) * g_cam_zoom; }
// Cuerpo del jugador: cuphead_atlas.h alinea las suelas de cuphead_idle_0001 con el pivote ("foot"), pero en
// Unity el pivote del sprite queda arriba de las suelas (cuphead_idle_0001: pivote 18.48 px sobre el rect y 2 px
// transparentes abajo, PixelsToUnits 0.9142857 -> 18.03 unidades). Steam dibuja a Cuphead 18 px mas abajo.
constexpr float PLAYER_FOOT_DROP = 18.0f;
inline int to_screen_x(float wx) { return (int)to_screen_fx(wx); }
inline int to_screen_y(float wy) { return (int)to_screen_fy(wy); }

void draw_rect(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);
void draw_box(SDL_Renderer *r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);

void render_player_set_mugman(bool is_mugman);
// Clip *_hold del jugador (ANIM_HOLD_*): cuadro y textura, o nulo si anim_id es otro. tex nula: va en cuphead_pages.
const SpriteFrame *player_hold_frame(SDL_Renderer *r, int anim_id, float t, SDL_Texture *&tex);
bool render_player_is_mugman();
/// Hoja y rectangulo de una carta del medidor (HUD_CARD_*): las caras de Mugman llevan picas.
const SpriteFrame &hud_card(SDL_Renderer *r, int card, const Sprite &hud, SDL_Texture *&sheet);
void draw_player_shadow_at(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[], float gy);
void draw_player_shadow(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_player(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
void draw_bullets(SDL_Renderer *r, const GameState &state, const Sprite cuphead_pages[]);
extern bool g_defer_super_beam;
void draw_super_beam(SDL_Renderer *r, const GameState &state);
void draw_smoke_dash_vfx(SDL_Renderer *r, float sx, float sy, float anim_time, uint8_t variant, bool flip_x);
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
void draw_mausoleum_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void mausoleum_tick_audio(AudioEngine &audio, const GameState &state, float sfx_vol);
void mausoleum_load_audio();
void draw_mausoleum_mugshot(SDL_Renderer *r, uint8_t isle, float x, float y, float scale, float angle); // en pantalla
#ifdef __PSP__
/// Hojas que pide la pelea o la escena final del mausoleo de esa isla (como mucho 32). Devuelve cuantas.
int mausoleum_pages(SDL_Renderer *r, uint8_t isle, bool finale, Sprite *out);
#else
/// Las piezas sueltas (rayo, aro, globo, luz de la ventana): las hojas grandes son de mausoleum_assets.cpp.
void mausoleum_load_art(SDL_Renderer *r);
void mausoleum_free_art();
#endif
void draw_shmup_tutorial_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_dice_gate_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_custom_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_clown_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_baroness_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_djimmi_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_wally_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_grim_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_bee_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_pirate_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_mouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_robot_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_sally_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_mermaid_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_train_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
// Funfair Fever (render_circus.cpp, render_circus_actors.cpp); circus_fx.cpp lleva su estado visual y sus sonidos.
void draw_circus_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void circus_fx_reset();
void draw_circus_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle); // en pantalla
void draw_funhouse_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_funhouse_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle); // solo PSP
void draw_mountain_world(SDL_Renderer *r, const GameState &state, const Assets &assets); // render_mountain.cpp; mountain_fx.cpp lleva su estado visual
void mountain_fx_reset();
void draw_mountain_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle); // en pantalla
// Perilous Piers (render_harbour.cpp, render_harbour_actors.cpp); harbour_fx.cpp lleva su estado visual.
void draw_harbour_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
void harbour_fx_tick(const GameState &state); // una vez por tick
void harbour_fx_reset();
void draw_harbour_mugshot(SDL_Renderer *r, const Assets &assets, float x, float y, float scale, double angle); // en pantalla
void dice_gate_tick_audio(AudioEngine &audio, const GameState &state, float sfx_vol);
void draw_forest_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
#ifdef CUPHEAD_PSP_OPT
void bake_forest_decor(SDL_Renderer *r, const Assets &assets);
#endif
// Enemigos, monedas y helices de Forest Follies (render_forest_enemies.cpp): un sprite listo para dibujar, con su
// capa y orden de la escena para intercalarlo con el decorado. render_forest.cpp agrega los rayos de luz (ray >= 0).
struct ForestEnDraw
{
    int16_t order;
    uint8_t layer;
    uint8_t flash; // HitFlash encendido
    int8_t ray;    // >= 0: Light_Ray_a k (render_forest.cpp); si no, sprite del atlas de enemigos
    uint16_t spr;  // FOREST_EN_SPRITES
    float wx, wy;  // pivote en mundo
    float sx, sy, rot;
};
uint32_t forest_enemies_tick(const GameState &state); // una vez por tick: estado visual; devuelve los bits de sonido
void forest_enemies_reset();
int forest_enemy_draws(const GameState &state, ForestEnDraw *out, int cap); // sin ordenar
void draw_forest_enemy(SDL_Renderer *r, const Assets &assets, const ForestEnDraw &d);
void sort_forest_draws(ForestEnDraw *d, int n); // orden de Unity: capa y luego orden
// Treetop Trouble (render_tree.cpp, render_tree_enemies.cpp, tree_enemy_fx.cpp). ForestEnDraw.spr indexa TREE_EN_SPRITES.
void draw_tree_world(SDL_Renderer *r, const GameState &state, const Assets &assets);
uint32_t tree_enemies_tick(const GameState &state, uint32_t *loops); // una vez por tick: bits TREE_SFX_* (y bucles)
void tree_enemies_reset();
int tree_enemy_draws(const GameState &state, ForestEnDraw *out, int cap); // sin ordenar
void draw_tree_enemy(SDL_Renderer *r, const Assets &assets, const ForestEnDraw &d);
void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Assets &assets);
void draw_iris(SDL_Renderer *r, const Sprite *pages, float norm_progress, bool opening);

struct EndScreenState;
void render_game(SDL_Renderer *r, const GameState &state, Assets &assets,
                 const EndScreenState *end, bool show_debug, double render_time, float displayed_super_meter,
                 bool present = true);
