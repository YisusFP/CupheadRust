// Estado de la aplicacion SDL (antes eran variables locales de main): escenas, transiciones, guardado y cuadro.
// Cada escena se ejecuta desde main.cpp; las funciones de abajo eran lambdas de main con captura [&].
#pragma once
#include <SDL.h>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include "frame_pacer.h"
#include "assets.h"
#include "audio.h"
#include "debug_draw.h"
#include "hourglass_atlas.h"
#include "ffi_core.h"
#include "greybox.h"
#include "input.h"
#include "render.h"
#include "render_end.h"
#include "overworld.h"
#include "worldmap.h"
#include "equip_menu.h"
#include "shop_scene.h"
#include "isle1_dialogue.h"
#include "render_weapons.h"
#include "weapon_sfx.h"
#include "menu_profile.h"
#include "house_tutorial.h"
#include "intro_cutscene.h"
#include "isle_cutscene.h"
#include "title_menu.h"
#include "film_grain.h"
#include "frogs_sfx_table.h"
#include "flower_sfx_table.h"
#include "blimp_sfx_table.h"
#include "forest_sfx_table.h"
#include "tree_sfx_table.h"
#include "audio_dispatch.h"

enum AppMode
{
    MODE_TITLE,
    MODE_INTRO_CUTSCENE,
    MODE_ISLE_CUTSCENE, // primera llegada a las islas 2 y 3 (la isla va en pending_island)
    MODE_HOUSE,
    MODE_TUTORIAL,
    MODE_WORLDMAP,
    MODE_SANDBOX_MAP,
    MODE_LEVEL,
    MODE_DEVIL,
    MODE_SLIME,
    MODE_FROGS,
    MODE_FLOWER,
    MODE_BLIMP,
    MODE_FOREST, // Forest Follies (primer run and gun)
    MODE_TREE,   // Treetop Trouble (segundo run and gun)
    MODE_MAUSOLEUM,
    MODE_SHMUP_TUTORIAL,
    MODE_DICE_GATE,
    MODE_SHOP,
    MODE_CUSTOM,
    MODE_CLOWN,
    MODE_BARONESS,
    MODE_DJIMMI,
    MODE_WALLY,
    MODE_GRIM,
    MODE_BEE,
    MODE_PIRATE,
    MODE_MOUSE,
    MODE_ROBOT,
    MODE_SALLY,
    MODE_MERMAID,
    MODE_TRAIN,
    MODE_CIRCUS,
    MODE_FUNHOUSE,
    MODE_MOUNTAIN,
    MODE_HARBOUR,
    MODE_PALACE // el palacio del Rey Dado: tablero, minijefes y pelea final (el nivel va en App::palace)
};

// Transicion entre escenas (fundido, iris o pantalla de carga con reloj de arena).
struct SceneTrans
{
    enum Phase { NONE, OUT_FADE, OUT_IRIS, LOAD_IN, LOAD_HOLD, LOAD_OUT, IN_FADE, IN_IRIS } phase;
    AppMode next_mode;
    uint8_t next_spawn;
    uint8_t in_kind; // 0 = NONE, 1 = IN_FADE, 2 = IN_IRIS
    float t;
    float dur;
    float load_anim_t;
    bool plain; // sin reloj de arena (SceneLoader.Icon.None)
};

// Una vuelta por el palacio del Rey Dado (platforms/pc/palace.cpp).
struct PalaceRun
{
    Hub hub = {};
    uint8_t level = LEVEL_KING_DICE; // el que se juega
    uint8_t next = 0;                // el que carga la transicion; 0 = empezar de cero
    uint8_t solo = 0;                // --dice <nombre>: solo ese minijefe, una y otra vez
    bool left = false;               // ya se llamo a dice_hub_leave
    bool battle = false;             // ya empezo la musica de la pelea final
    int parries = 0, supers = 0;     // de los niveles anteriores: el Hub solo lleva el tiempo
    int fights = 0;                  // minijefes vencidos
    uint8_t track[10] = {};          // PlayerLevelDataObject.bgmPlayListCurrent de cada nivel
};

// Modo foto: estado guardado de cada cuadro para retroceder.
struct PhotoSnap
{
    GameState state;
    KoAudio ko;
    IntroAudio intro;
    EndScreenState end;
    bool prev_shoot;
    bool prev_cry;
    float displayed_super_meter;
    double render_time;
};

struct App
{
    // Arranque (argumentos de la linea de comandos)
    bool devil_greybox;
    bool greybox;
    bool sandbox_map;
    AppMode initial_mode;
    uint8_t initial_world = 1; // --map2, --map3 y --map4 abren ese mapa
    uint8_t pending_island = 0; // isla a la que se viaja; 0: ninguna
    float blimp_debug_hp = 0.0f;
    std::string custom_path;
    std::vector<uint8_t> custom_bytes;
    std::vector<uint8_t> custom_art; // .charte que acompana al nivel (vacio = formas de colores)
    bool custom_flight = false;
    // Ventana, audio, menu y partida guardada
    SDL_Window *window;
    SDL_Renderer *renderer;
    AudioEngine audio;
    TitleMenuAssets menu_assets;
    MenuState menu_state;
    ProfileProgress profile_progress;
    int active_save = -1;
    SlotProgress no_progress;
    bool retry_progress_save = false;
    Uint32 next_progress_retry = 0;
    uint8_t applied_resolution = 0;
    bool applied_vsync = true;
    int display_hz;
    Sprite shared_grain;
    Sprite hourglass_pages[HGLASS_ATLAS_PAGES] = {};
    // Escenas, mapa y sus tarjetas
    IntroCutsceneAssets icut_assets;
    IntroCutsceneState icut_state;
    IsleCutsceneAssets isle_cut_assets = {};
    IsleCutsceneState isle_cut_state = {};
    HouseAssets house_assets;
    TutorialAssets tutorial_assets;
    WorldMapAssets map_assets;
    Assets assets;
    bool level_assets_loaded = false;
    uint8_t loaded_level_kind = 0; // 1 = Veggies, 2 = Devil
    bool house_is_mugman = false;
    bool tut_is_mugman = false;
    bool level_is_mugman = false;
    bool level_from_map = false;
    uint8_t mausoleum_isle = 1; // MODE_MAUSOLEUM: de que isla es (1 a 3)
    bool map_card = false; // tarjeta de dificultad abierta (MapDifficultySelectStartUI)
    uint8_t map_card_entry = 0;
    uint8_t map_card_diff = 1; // 0 Simple, 1 Regular
    uint8_t last_card_diff[MAP_ENTRY_COUNT]; // Regular al empezar (main.cpp)
    uint8_t level_difficulty = 1; // dificultad del combate en curso (Level.Mode); Regular fuera del mapa
    float map_card_t = 0.0f;
    EquipMenuState equip; // tarjeta de equipamiento (MapEquipUI), solo en el mapa
    EquipMenuAssets equip_assets;
    ShopSceneState shop_scene;
    MapObstacleAnimState map_obs_anim;
    MapContractState map_contract;
    int pending_contract_boss = -1; // CHK_LVL_VEGGIES..CHK_LVL_FROGS, 5 + Isle2Level o 10 + Isle3Level, pendiente de mostrar al volver al mapa
    uint8_t pending_map_notif = 0; // MAP_NOTIF_* pendiente al volver al mapa o cerrar dialogo
    bool map_dlg_open = false;
    char map_dlg_speaker[64] = {};
    char map_dlg_body[256] = {};
    const char *const *map_dlg_pages = nullptr;
    int map_dlg_page = 0;
    int map_dlg_count = 0;
    uint8_t map_dlg_npc = MAP_NPC_NONE;
    bool map_dlg_pending_toast = false;
    BarbershopSong map_song = {};
    char map_toast_speaker[64] = {};
    char map_toast_body[256] = {};
    bool prev_tut_coin = false;
    bool win_progress_saved = false;
    SoundBank bank;
    bool bank_loaded = false;
    SceneTrans trans = {};
    uint32_t seed;
    HouseState house_state;
    TutorialState tutorial_state;
    MapState map_state;
    OverworldState sandbox_state;
    AppMode return_map = MODE_WORLDMAP;
    PalaceRun palace;
    // Simulacion (core Rust) y estados anteriores para interpolar el dibujo
    GameState state;
    GameState prev_state;
    GameState interp_state;
    MapState prev_map_state;
    HouseState prev_house_state;
    TutorialState prev_tut_state;
    EquipMenuState prev_equip;
    MenuState prev_menu_state;
    // Bucle principal
    bool running = true;
    bool paused = false;
    bool photo_paused = false;
    double frozen_render_time = 0.0;
    bool show_debug = false;
    bool prev_shoot = false;
    bool prev_cry = false;
    bool first_frame = true;
    KoAudio ko;
    IntroAudio intro;
    EndScreenState end;
    std::vector<PhotoSnap> photo_hist; // ~6 s a 60 Hz para retroceder cuadro a cuadro
    size_t photo_head = 0;
    size_t photo_len = 0;
    InputTracker tracker;
    SDL_Event event;
    AppMode mode;
    Uint64 render_start_ticks;
    Uint64 prev_ticks;
    float displayed_super_meter;
    double freq;
    double accumulator = 0.0;
    static constexpr double FIXED_DT = 1.0 / 60.0;
    // Datos de cada vuelta del bucle (se recalculan en cada cuadro)
    const Uint8 *keys;
    FrameInput frame;
    bool pause_now;
    bool equip_now;
    bool did_step;
    Uint64 now_ticks;
    double frame_time;
    bool is_60hz_vsync;
    bool high_hz_vsync;
    bool photo_step;
    bool just_paused;
    bool in_boss_level;
    InputState step_input;
    bool sim_active;
    double active_dt;
    float meter_step;
    EndScreenMode prev_end_mode;
    bool can_death_equip;
};

void parse_args(App &app, int argc, char **argv);
const SlotProgress &current_progress(App &app);
bool save_profile(App &app);
void autosave_progress(App &app);
void ensure_bank(App &app);
void free_inactive_assets(App &app, AppMode keep);
float music_scale(App &app);
float sfx_scale(App &app);
void apply_menu_options(App &app);
void enter_mode(App &app, AppMode next, uint8_t house_spawn_mode = 0);
void start_transition(App &app, AppMode next_m, uint8_t spawn_m, float out_dur, uint8_t in_kind, bool out_iris = false);
// Map.CreatePlayers: el jugador aparece en MapData.playerOnePosition (guardada al activar un nivel).
void restore_map_position(App &app);
void enter_worldmap(App &app, bool start_iris = true);
void play_map_music(App &app);
void draw_hourglass_screen(App &app, float anim_t, float icon_alpha);
void present_with_fx(App &app, const std::function<void()> &draw_bg_fn, const std::function<void()> &draw_ui_fn);
void pace_idle_frame(App &app);
void interp_menu(MenuState &dst, const MenuState &prev, const MenuState &cur, float a);

// Resultado de un paso del bucle principal extraido a una funcion (continue/break del while original).
enum LoopStep
{
    LOOP_NEXT,
    LOOP_CONTINUE,
    LOOP_BREAK
};

// Pasos del bucle principal (scene_*.cpp), en el orden en que main.cpp los llama.
LoopStep step_loading_screen(App &app);
LoopStep step_transition(App &app);
LoopStep step_sandbox_map(App &app);
LoopStep step_title(App &app);
LoopStep step_intro_cutscene(App &app);
LoopStep step_isle_cutscene(App &app);
LoopStep step_shop(App &app);
LoopStep step_pause(App &app);
LoopStep step_house(App &app);
LoopStep step_tutorial(App &app);
LoopStep step_worldmap(App &app);
void start_map_entry(App &app, uint8_t entry);
void draw_worldmap(App &app);
// El mapa de la isla actual con el progreso de la partida.
void render_island(App &app, const MapState &ms);
// Isle2Level del nivel en curso, o ISLE2_NONE.
uint8_t isle2_level_of(AppMode mode);
// Isle3Level del nivel en curso, o ISLE3_NONE.
uint8_t isle3_level_of(AppMode mode);
// Isle4Level del nivel en curso, o ISLE4_NONE. Al Diablo tambien se entra con el atajo de teclado desde cualquier mapa:
// solo cuenta si se llego por su torre.
uint8_t isle4_level_of(App &app);
// LevelCoin.Awake: las monedas ya guardadas no aparecen.
void apply_saved_coins(App &app);
// Cambia de isla al entrar al mapa: hasta entonces se sigue viendo la de antes.
void travel_to_island(App &app);
void step_retry(App &app);
void step_simulation(App &app);
LoopStep step_special_levels(App &app);
void step_level_frame(App &app);
LoopStep step_results(App &app);
