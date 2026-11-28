#pragma once
#include <SDL.h>
#include <cstddef>
#include <cstdint>
#include "assets.h"
#include "audio.h"
#include "worldmap_atlas.h"

const int MAX_MAP_DUST = 8;

struct MapInput
{
    int8_t move_x;
    int8_t move_y;
};

struct MapDust
{
    float x;
    float y;
    float anim_time;
    float scale;
    float alpha;
    bool active;
    uint8_t _pad0;
    uint8_t _pad1;
    uint8_t _pad2;
};

struct MapState
{
    float x;
    float y;
    float vx;
    float vy;
    float cam_x;
    float cam_y;
    float world_time;
    float anim_time;
    uint8_t dir; // 0=Up, 1=DiagUp, 2=Side, 3=DiagDown, 4=Down
    bool flip_x;
    bool walking;
    uint8_t step_sfx;
    MapDust dust[MAX_MAP_DUST];
    uint32_t rng;
};

static_assert(sizeof(MapInput) == 2, "FFI MapInput size mismatch");
static_assert(sizeof(MapDust) == 24, "FFI MapDust size mismatch");
static_assert(sizeof(MapState) == 232, "FFI MapState size mismatch");

extern "C"
{
    void map_init(MapState *state, uint32_t seed);
    void map_update(MapState *state, const MapInput *input, float dt);
    bool map_at_root_pack_entry(const MapState *state);
    uint8_t map_entry_at(const MapState *state);
    bool map_entry_return_pos(uint8_t id, float *x, float *y);
    void map_place_player(MapState *state, float x, float y);
    void map_spawn_at_root_pack(MapState *state);
}

struct WorldMapAssets
{
    bool loaded;
    bool cuphead_is_mugman;
    Sprite base_tiles[MAP_TILE_COUNT];
    Sprite top_tiles[MAP_TILE_COUNT];
    Sprite ent_pages[W1_ENT_PAGES];
    Sprite wat_pages[W1_WAT_PAGES];
    Sprite cuphead;
    Sprite entry_font_pages[END_ATLAS_PAGES];
    Sprite bubble[4];   // img_map_ui_bubble_001..004 (MapUIInteractionDialogue)
    Sprite bubble_stem;
    Sprite card_bg, card_in, card_tilde, card_legal, card_fader, glyph_circle; // title_card_* (MapDifficultySelectStartUI)
    SoundClip sfx_card_move, sfx_card_confirm, sfx_card_back;
    Sprite card_title[2];  // [0] Botanic Panic, [1] Ruse of an Ooze (TitleCards_W1)
    SoundClip sfx_step[6];
};

void worldmap_load_assets(SDL_Renderer *r, WorldMapAssets &assets, bool mugman_palette = false);
void worldmap_free_assets(WorldMapAssets &assets);
void worldmap_play_step_sfx(AudioEngine &audio, const WorldMapAssets &assets, const MapState &ms, float sfx_scale = 1.0f);
void worldmap_render(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                     SDL_Texture *film_grain, bool show_debug, bool present = true, bool root_pack_cleared = false);
const uint8_t MAP_ENTRY_VEGGIES = 1;
const uint8_t MAP_ENTRY_SLIME = 2;
const uint8_t MAP_ENTRY_FROGS = 3;
void worldmap_draw_entry_prompt(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets);

// Tarjeta de seleccion de dificultad que aparece al entrar a un nivel (difficulty: 0 Simple, 1 Regular, 2 Experto).
void worldmap_draw_difficulty_card(SDL_Renderer *r, const WorldMapAssets &assets, uint8_t entry,
                                   uint8_t difficulty, bool expert_unlocked, float t);
