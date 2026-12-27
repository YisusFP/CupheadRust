#pragma once
#include <SDL.h>
#include <cstddef>
#include <cstdint>
#include "assets.h"
#include "audio.h"
#include "bitmap_font.h"
#include "worldmap_atlas.h"
#include "world1_obstacles_atlas.h"
#include "contract_atlas.h"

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
    uint8_t world;  // 1 o 2: isla que se recorre
    bool hidden;    // en un pasadizo de la isla 2, detras de la montana
    uint8_t _pad[2];
};

static_assert(sizeof(MapInput) == 2, "FFI MapInput size mismatch");
static_assert(sizeof(MapDust) == 24, "FFI MapDust size mismatch");
static_assert(sizeof(MapState) == 236, "FFI MapState size mismatch");

extern "C"
{
    void map_init(MapState *state, uint32_t seed);
    void map_init_world(MapState *state, uint32_t seed, uint8_t world);
    void map_update(MapState *state, const MapInput *input, float dt);
    void map_update_gated(MapState *state, const MapInput *input, float dt, uint8_t unlocked_gates);
    bool map_at_root_pack_entry(const MapState *state);
    uint8_t map_entry_at(const MapState *state);
    bool map_entry_return_pos(uint8_t id, float *x, float *y);
    void map_place_player(MapState *state, float x, float y);
    void map_spawn_at_root_pack(MapState *state);
}

const int MAP2_TILES = 4;       // map_w2_base_N.png
const int MAP2_ATLAS_PAGES = 8; // map_w2_atlas_N.png (world2_map_atlas.h)
const int MAP_CARD_TITLES = 10; // cinco jefes por isla

struct WorldMapAssets
{
    bool loaded;
    uint8_t world; // isla cuyo terreno esta cargado
    Sprite w2_base[MAP2_TILES];
    Sprite w2_pages[MAP2_ATLAS_PAGES];
    bool cuphead_is_mugman;
    Sprite base_tiles[MAP_TILE_COUNT];
    Sprite top_tiles[MAP_TILE_COUNT];
    Sprite ent_pages[W1_ENT_PAGES];
    Sprite wat_pages[W1_WAT_PAGES];
    Sprite obs_pages[W1_OBS_ATLAS_PAGES];
    Sprite cuphead;
    Sprite entry_font_pages[END_ATLAS_PAGES];
    Sprite bubble[4];   // img_map_ui_bubble_001..004 (MapUIInteractionDialogue)
    Sprite bubble_stem;
    Sprite speech_box, speech_tail, speech_arrow; // SpeechBubble.prefab (dialogos NPC)
    Sprite glyph_box, glyph_tail; // world_map_PC_glyph_box / world_map_PC_glyph_tail
    Sprite card_bg, card_bg_general, card_in, card_tilde, card_legal, card_fader, glyph_circle; // title_card_* (MapDifficultySelectStartUI / MapBasicStartUI)
    Sprite card_selector[3]; // equip_checklist_selector_0001..0003
    BitmapFontBank fonts;
    SoundClip sfx_card_move, sfx_card_confirm, sfx_card_back;
    uint8_t card_title_language; // 0: los dibujos en ingles
    // TitleCards_W1: Botanic Panic, Ruse of an Ooze, Clip Joint Calamity, Threatenin' Zeppelin, Floral Fury.
    // TitleCards_W2: la Baronesa, Djimmi, Beppi, Grim y Wally (Isle2Level + 5). Solo se cargan los de la isla actual.
    Sprite card_title[MAP_CARD_TITLES];
    // ConfirmStartGUI (MapConfirmStartUI, run and gun): title_card_background_platforming, ranura vacia (5 cuadros) y
    // moneda (16 cuadros) de UIImageAnimationLoop (frameDelay 0.07)
    Sprite card_bg_platforming;
    Sprite card_empty_slot[5];
    Sprite card_coin[16];
    SoundClip sfx_step[6];
    SoundClip sfx_bridge_poof;
    Sprite contract_pages[CONTRACT_SPR_ATLAS_PAGES];
    SoundClip sfx_contract_open, sfx_contract_shimmer;
    SoundClip sfx_notif_super_open, sfx_notif_super_loop, sfx_notif_coin_open, sfx_mausoleum_destr;
};

struct EquipMenuAssets;

enum MapNotifKind : uint8_t
{
    MAP_NOTIF_CONTRACT = 0,
    MAP_NOTIF_SUPER_I = 1,
    MAP_NOTIF_COIN = 2,
    MAP_NOTIF_THREE_COINS = 3,
    MAP_NOTIF_CANTEEN = 4,
};

struct MapContractState
{
    bool active;
    uint8_t kind;     // MapNotifKind
    uint8_t boss_idx; // 0=Root Pack, 1=Slime, 2=Blimp, 3=Flower, 4=Frogs, 5 + Isle2Level los de la isla 2
    int phase;        // 0=abriendo (0..1.792s), 1=esperando confirmar, 2=cerrando (0..0.60s)
    float t;
    float confirm_a;
    bool open_sfx_played;
    bool shimmer_active;
};

void worldmap_notif_start(MapContractState &st, uint8_t kind, uint8_t sub_idx = 0);
void worldmap_contract_start(MapContractState &st, uint8_t boss_idx);
bool worldmap_contract_update(MapContractState &st, bool confirm_pressed, float dt, AudioEngine &audio,
                              const WorldMapAssets &assets, float sfx_scale = 1.0f);
void worldmap_draw_contract(SDL_Renderer *r, const MapContractState &st, const WorldMapAssets &assets,
                            const EquipMenuAssets *equip_assets = nullptr);

struct MapObstacleAnimState
{
    uint8_t seen_gates;
    uint8_t pending_gates;
    int active_gate; // -1 = inactivo, 0..7 = bit
    int phase;       // 0=pan_to, 1=poof_flash, 2=hold, 3=pan_back
    float phase_t;
    float cam_from_x;
    float cam_from_y;
    bool sfx_played;
};

void worldmap_begin_unlock_check(MapObstacleAnimState &anim, const MapState &ms, uint8_t unlocked_gates);
bool worldmap_step_unlock_anim(MapObstacleAnimState &anim, MapState &ms, AudioEngine &audio,
                               const WorldMapAssets &assets, float dt, float sfx_scale = 1.0f);

void worldmap_load_titles(SDL_Renderer *r, WorldMapAssets &assets);
void worldmap_load_assets(SDL_Renderer *r, WorldMapAssets &assets, bool mugman_palette = false, uint8_t world = 1);
void worldmap_free_assets(WorldMapAssets &assets);
void worldmap_play_step_sfx(AudioEngine &audio, const WorldMapAssets &assets, const MapState &ms, float sfx_scale = 1.0f);
void worldmap_render(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                     SDL_Texture *film_grain, bool show_debug, bool present = true,
                     bool root_pack_cleared = false, bool slime_cleared = false,
                     uint8_t root_pack_grade = 0, uint8_t slime_grade = 0,
                     bool frogs_cleared = false, uint8_t frogs_grade = 0,
                     bool blimp_cleared = false, uint8_t blimp_grade = 0,
                     bool flower_cleared = false, uint8_t flower_grade = 0,
                     bool hidden_coin_taken = false,
                     bool forest_cleared = false, bool tree_cleared = false,
                     uint8_t unlocked_gates = 0xFF,
                     uint8_t forest_grade = 0, uint8_t tree_grade = 0,
                     const MapObstacleAnimState *obs_anim = nullptr,
                     uint8_t contracts_mask = 0, uint8_t expert_mask = 0,
                     bool mausoleum1_cleared = false, bool chip_relocated = false);

// Lo que cambia en el mapa de la isla 2 con la partida. Las mascaras van por Isle2Level.
struct MapWorld2View
{
    uint8_t gates; // niveles superados: abren su paso y levantan su bandera
    uint8_t contracts, expert;
    const uint8_t *grades; // una por nivel
    bool coin_taken;
    bool mausoleum_cleared;
};
void worldmap_render_world2(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, const MapWorld2View &view,
                            const MapObstacleAnimState *obs_anim = nullptr, bool show_debug = false, bool present = true);
// Piezas de worldmap.cpp que usa tambien la isla 2.
void worldmap_draw_player(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets);
void worldmap_draw_poof(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets, float phase_t, float wx, float wy);
// Donde sale la nube de una compuerta de la isla 2.
void worldmap2_gate_spot(int gate, float &wx, float &wy);
int worldmap2_gate_count();

const uint8_t MAP_ENTRY_VEGGIES = 1;
const uint8_t MAP_ENTRY_SLIME = 2;
const uint8_t MAP_ENTRY_FROGS = 3;
const uint8_t MAP_ENTRY_BLIMP = 4;
const uint8_t MAP_ENTRY_FLOWER = 5;
const uint8_t MAP_ENTRY_HOUSE = 6;
const uint8_t MAP_ENTRY_FOREST = 7; // Forest Follies (Levels.Platforming_Level_1_1)
const uint8_t MAP_ENTRY_TREE = 8;   // Treetop Trouble (Levels.Platforming_Level_1_2)
const uint8_t MAP_ENTRY_SHOP = 9;
const uint8_t MAP_ENTRY_MAUSOLEUM = 10;
const uint8_t MAP_ENTRY_SHMUP_TUT = 11;
const uint8_t MAP_ENTRY_DIE_HOUSE = 12;
const uint8_t MAP_ENTRY_BARONESS = 13;
const uint8_t MAP_ENTRY_DJIMMI = 14;
const uint8_t MAP_ENTRY_CLOWN = 15;
const uint8_t MAP_ENTRY_GRIM = 16;
const uint8_t MAP_ENTRY_WALLY = 17;
const uint8_t MAP_ENTRY_CIRCUS = 18;      // Funfair Fever (Levels.Platforming_Level_2_1)
const uint8_t MAP_ENTRY_FUNHOUSE = 19;    // Funhouse Frazzle (Levels.Platforming_Level_2_2)
const uint8_t MAP_ENTRY_SHOP_2 = 20;
const uint8_t MAP_ENTRY_MAUSOLEUM_2 = 21; // sin hacer
const uint8_t MAP_ENTRY_DIE_HOUSE_1 = 22; // casa del dado que vuelve a la isla 1
const uint8_t MAP_ENTRY_DIE_HOUSE_2 = 23; // sin hacer: paso a la isla 3
const uint8_t MAP_ENTRY_COUNT = 24;

inline bool map_entry_is_shop(uint8_t e) { return e == MAP_ENTRY_SHOP || e == MAP_ENTRY_SHOP_2; }
inline bool map_entry_is_run_and_gun(uint8_t e)
{
    return e == MAP_ENTRY_FOREST || e == MAP_ENTRY_TREE || e == MAP_ENTRY_CIRCUS || e == MAP_ENTRY_FUNHOUSE;
}
// Isle2Level de una entrada, o 0xFF si no es un nivel de la isla 2.
inline uint8_t map_entry_isle2_level(uint8_t e)
{
    return e >= MAP_ENTRY_BARONESS && e <= MAP_ENTRY_FUNHOUSE ? (uint8_t)(e - MAP_ENTRY_BARONESS) : 0xFF;
}
// Entrada al alcance del jugador, si su nivel existe en esta plataforma.
inline uint8_t worldmap_entry_at(const MapState &ms)
{
    const uint8_t e = map_entry_at(&ms);
#ifdef __PSP__
    if (e == MAP_ENTRY_FUNHOUSE) // todavia no tiene hojas de PSP
        return 0;
#endif
    return e;
}
// MapLevelLoader.askDifficulty: solo los jefes eligen dificultad; la casa, tienda, tutoriales, mausoleo y run and gun entran directo.
inline bool map_entry_has_difficulty(uint8_t e)
{
    return e == MAP_ENTRY_VEGGIES || e == MAP_ENTRY_SLIME || e == MAP_ENTRY_FROGS || e == MAP_ENTRY_BLIMP
           || e == MAP_ENTRY_FLOWER || (e >= MAP_ENTRY_BARONESS && e <= MAP_ENTRY_WALLY);
}
void worldmap_draw_entry_prompt(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets);
void worldmap_draw_coin_hud(SDL_Renderer *r, const WorldMapAssets &assets, uint16_t coins, uint8_t contracts, float t);
void worldmap_draw_dialogue(SDL_Renderer *r, const MapState &ms, const WorldMapAssets &assets,
                            uint8_t npc_id, const char *speaker, const char *body, float anim_t,
                            bool chip_relocated = false);

// Tarjeta de seleccion de dificultad que aparece al entrar a un nivel (difficulty: 0 Simple, 1 Regular, 2 Experto).
// Para un run and gun dibuja la tarjeta de MapConfirmStartUI con sus monedas (bit i = moneda i recogida).
void worldmap_draw_difficulty_card(SDL_Renderer *r, const WorldMapAssets &assets, uint8_t entry,
                                   uint8_t difficulty, bool expert_unlocked, float t, uint8_t coins = 0);
