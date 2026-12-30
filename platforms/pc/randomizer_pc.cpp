// Modo Randomizer en PC: pantalla previa, cambio de jefe al entrar a un nivel, equipo sorteado y avance por lugar.
// Las reglas estan en core/src/randomizer/. El reto usa su propio progreso (App::no_progress): saves.dat no se toca.
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/stat.h>
#endif

#include "app.h"
#include "gold_player.h"
#include "ffi_randomizer.h"
#include "randomizer_pc.h"

namespace
{
const char save_path[] = "build/randomizer.dat";
const char save_magic[4] = {'C', 'H', 'R', 1}; // el ultimo byte es la version

struct SaveFile
{
    char magic[4];
    uint8_t run[RANDO_SAVE_LEN];
    uint8_t world, shot_a, shot_b_plus1, super_art, charm; // isla y equipo propio
    uint8_t _pad[3];
};
static_assert(sizeof(SaveFile) == 28, "SaveFile size mismatch");

struct Session
{
    RandoRun run;
    RandoSetup setup;
    bool choosing; // pantalla previa abierta
    bool swapped;  // el nivel de esta transicion ya se cambio
    uint8_t entry; // MAP_ENTRY_* del lugar en juego, o 0
    bool died, won; // ya apuntado en este intento
    AppMode mode;
    std::string title;
    SaveFile saved;
};
Session session = {};

// ---- Lugares ----

struct Place
{
    uint8_t entry;
    AppMode mode;
};
const Place PLACES[] = {
    {MAP_ENTRY_VEGGIES, MODE_LEVEL},     {MAP_ENTRY_SLIME, MODE_SLIME},       {MAP_ENTRY_FROGS, MODE_FROGS},
    {MAP_ENTRY_BLIMP, MODE_BLIMP},       {MAP_ENTRY_FLOWER, MODE_FLOWER},     {MAP_ENTRY_BARONESS, MODE_BARONESS},
    {MAP_ENTRY_DJIMMI, MODE_DJIMMI},     {MAP_ENTRY_CLOWN, MODE_CLOWN},       {MAP_ENTRY_GRIM, MODE_GRIM},
    {MAP_ENTRY_WALLY, MODE_WALLY},       {MAP_ENTRY_BEE, MODE_BEE},           {MAP_ENTRY_PIRATE, MODE_PIRATE},
    {MAP_ENTRY_SALLY, MODE_SALLY},       {MAP_ENTRY_MOUSE, MODE_MOUSE},       {MAP_ENTRY_ROBOT, MODE_ROBOT},
    {MAP_ENTRY_MERMAID, MODE_MERMAID},   {MAP_ENTRY_TRAIN, MODE_TRAIN},       {MAP_ENTRY_FOREST, MODE_FOREST},
    {MAP_ENTRY_TREE, MODE_TREE},         {MAP_ENTRY_CIRCUS, MODE_CIRCUS},     {MAP_ENTRY_FUNHOUSE, MODE_FUNHOUSE},
    {MAP_ENTRY_HARBOUR, MODE_HARBOUR},   {MAP_ENTRY_MOUNTAIN, MODE_MOUNTAIN},
};

const Place *place_of_mode(AppMode mode)
{
    const Place *end = PLACES + sizeof(PLACES) / sizeof(PLACES[0]);
    const Place *p = std::find_if(PLACES, end, [mode](const Place &q) { return q.mode == mode; });
    return p == end ? nullptr : p;
}

const Place *place_of_entry(uint8_t entry)
{
    const Place *end = PLACES + sizeof(PLACES) / sizeof(PLACES[0]);
    const Place *p = std::find_if(PLACES, end, [entry](const Place &q) { return q.entry == entry; });
    return p == end ? nullptr : p;
}

bool is_plane(AppMode mode)
{
    return mode == MODE_BLIMP || mode == MODE_DJIMMI || mode == MODE_WALLY || mode == MODE_ROBOT || mode == MODE_MERMAID;
}

// Lo que abre un paso y levanta una bandera es el lugar, no el jefe que toco en el.
void clear_place(SlotProgress &p, uint8_t entry, uint8_t grade, uint16_t time_s, bool expert, bool contract)
{
    SaveSlot slot = {};
    slot.used = true; // si no, los record_* no apuntan nada
    switch (entry)
    {
    case MAP_ENTRY_VEGGIES: record_root_pack_win(slot, p, grade, time_s, expert, contract); break;
    case MAP_ENTRY_SLIME: record_slime_win(slot, p, grade, time_s, expert, contract); break;
    case MAP_ENTRY_FROGS: record_frogs_win(slot, p, grade, time_s, expert, contract); break;
    case MAP_ENTRY_BLIMP: record_blimp_win(slot, p, grade, time_s, expert, contract); break;
    case MAP_ENTRY_FLOWER: record_flower_win(slot, p, grade, time_s, expert, contract); break;
    case MAP_ENTRY_FOREST:
    case MAP_ENTRY_TREE: record_platforming_win(slot, p, entry == MAP_ENTRY_TREE, 0, grade, time_s); break;
    default:
        if (map_entry_isle2_level(entry) != ISLE2_NONE)
            record_isle2_win(slot, p, map_entry_isle2_level(entry), grade, time_s, expert, contract);
        else if (map_entry_isle3_level(entry) != ISLE3_NONE)
            record_isle3_win(slot, p, map_entry_isle3_level(entry), grade, time_s, expert, contract);
    }
}

// Todo comprado, para que lo que no se sortea se elija igual en cualquier partida. El tutorial de avion y el mausoleo
// ya cuentan como hechos: sin una partida abierta no se apuntan, y el puente del primero lleva a un jefe.
SlotProgress fresh_progress()
{
    SlotProgress p = {};
    p.owned_weapons = 0x3F;
    p.owned_charms = 0x3F;
    p.unlocked_supers = 7; // el II y el III, porque es lo que da por hechos sus mausoleos
    p.plane_bomb_unlocked = true;
    p.shmup_tut_cleared = true;
    p.mausoleum1_cleared = true;
    return p;
}

// ---- Partida del reto ----

void save_run(const App &app)
{
    const SlotProgress &p = app.no_progress;
    SaveFile f = {};
    std::memcpy(f.magic, save_magic, sizeof(f.magic));
    rando_save(&session.run, &f.run);
    f.world = profile_map_world(p);
    f.shot_a = p.shot_a;
    f.shot_b_plus1 = p.shot_b_plus1;
    f.super_art = p.equipped_super;
    f.charm = p.equipped_charm;
    if (std::memcmp(&f, &session.saved, sizeof(f)) == 0)
        return;
    session.saved = f; // si falla no se reintenta en cada cuadro
#ifdef _WIN32
    CreateDirectoryA("build", nullptr);
#else
    mkdir("build", 0755);
#endif
    std::FILE *out = std::fopen(save_path, "wb");
    const bool ok = out && std::fwrite(&f, sizeof(f), 1, out) == 1;
    if ((out && std::fclose(out) != 0) || !ok)
        std::fprintf(stderr, "Randomizer: no se pudo guardar %s\n", save_path);
}

bool load_run(App &app)
{
    SaveFile f = {};
    std::FILE *in = std::fopen(save_path, "rb");
    const bool read = in && std::fread(&f, sizeof(f), 1, in) == 1;
    if (in)
        std::fclose(in);
    if (!read || std::memcmp(f.magic, save_magic, sizeof(f.magic)) != 0 || rando_load(&session.run, &f.run) != 0)
        return false;
    SlotProgress &p = app.no_progress;
    p = fresh_progress();
    for (const Place &place : PLACES)
        if (rando_is_cleared(&session.run, place.entry))
            clear_place(p, place.entry, 1, 0, false, true);
    slot_set_shots(p, f.shot_a, static_cast<uint8_t>(f.shot_b_plus1 - 1));
    p.equipped_super = f.super_art;
    p.equipped_charm = f.charm;
    p.map_world = f.world;
    session.saved = f;
    return true;
}

std::string run_code()
{
    char code[RANDO_CODE_TEXT];
    rando_code(&session.run, &code);
    return code;
}

void announce(const App &app)
{
    std::printf("Randomizer: %s\n", run_code().c_str());
    std::fflush(stdout);
    save_run(app);
}

int bosses_cleared()
{
    int n = 0;
    for (const Place &place : PLACES)
        n += !map_entry_is_run_and_gun(place.entry) && rando_is_cleared(&session.run, place.entry);
    return n;
}

void show_title(App &app, bool force)
{
    char text[96];
    std::snprintf(text, sizeof(text), "Randomizer %s | %d/%d | muertes: %d%s", run_code().c_str(), bosses_cleared(), RANDO_BOSSES,
                  session.run.deaths, rando_finished(&session.run) ? " | COMPLETADO" : "");
    if (!force && session.title == text)
        return;
    session.title = text;
    SDL_SetWindowTitle(app.window, text);
}

// ---- Pantalla previa (randomizer_setup.cpp) ----

void setup_act(App &app, uint8_t act)
{
    const WorldMapAssets &a = app.map_assets;
    const float vol = 0.85f * sfx_scale(app);
    switch (act)
    {
    case RANDO_ACT_MOVE:
    case RANDO_ACT_CHANGE: play_clip(app.audio, a.sfx_card_move, vol); break;
    case RANDO_ACT_ERROR: play_clip(app.audio, a.sfx_card_back, vol); break;
    case RANDO_ACT_START:
        play_clip(app.audio, a.sfx_card_confirm, vol);
        rando_start(&session.run, session.setup.seed, session.setup.options);
        session.choosing = false;
        announce(app);
        break;
    case RANDO_ACT_BACK: // sin reto: queda el menu de siempre
        session.choosing = false;
        app.no_progress = {};
        start_transition(app, MODE_TITLE, 1, 0.35f, 1);
        break;
    default: break;
    }
}

// ---- Reto en marcha ----

// Lo elegido en la tarjeta de equipo. Sin partida abierta, el mapa no lo apunta.
void keep_equipment(App &app)
{
    if (!app.equip.open)
        return;
    slot_set_shots(app.no_progress, app.equip.shot_a, app.equip.shot_b);
    app.no_progress.equipped_super = app.equip.super_art;
    app.no_progress.equipped_charm = app.equip.charm;
}

void swap_boss(App &app)
{
    if (app.mode != MODE_WORLDMAP || app.trans.phase == SceneTrans::NONE)
    {
        session.swapped = false;
        return;
    }
    if (session.swapped)
        return;
    session.swapped = true;
    const Place *place = place_of_mode(app.trans.next_mode);
    session.entry = place ? place->entry : 0;
    const Place *fight = place_of_entry(rando_enter(&session.run, session.entry));
    if (fight)
        app.trans.next_mode = fight->mode;
}

void watch_result(App &app)
{
    if (!place_of_mode(app.mode) || !session.entry)
        return;
    if (app.end.mode == END_YOUDIED && !session.died)
    {
        session.died = true;
        rando_result(&session.run, 0);
    }
    if (app.end.result_ready && !session.won)
    {
        session.won = true;
        rando_result(&session.run, 1);
        clear_place(app.no_progress, session.entry, static_cast<uint8_t>(app.end.target_grade + 1),
                    static_cast<uint16_t>(std::max(1, static_cast<int>(app.state.fight_time))), app.state.difficulty >= 2,
                    app.state.difficulty >= 1);
        if (rando_finished(&session.run))
            std::printf("Randomizer: %s completado, muertes: %d\n", run_code().c_str(), session.run.deaths);
        std::fflush(stdout);
    }
}
} // namespace

int randomizer_begin(App &app, int argc, char **argv)
{
    int at = 1;
    while (at < argc && std::strcmp(argv[at], "--randomizer") != 0)
        ++at;
    if (at >= argc)
        return -1;
    const char *arg = at + 1 < argc ? argv[at + 1] : nullptr;
    if (arg && std::strcmp(arg, "continue") == 0)
    {
        if (!load_run(app))
        {
            std::fprintf(stderr, "Randomizer: no hay un reto guardado en %s\n", save_path);
            return 2;
        }
    }
    else
    {
        app.no_progress = fresh_progress();
        if (arg && std::strncmp(arg, "--", 2) != 0)
        {
            const uint8_t error = rando_start_code(&session.run, arg, std::strlen(arg));
            if (error != 0)
            {
                std::fprintf(stderr, "Randomizer: '%s': %s\n", arg, rando_error_text(app, error));
                return 2;
            }
        }
        else
        {
            rando_setup_init(&session.setup, static_cast<uint32_t>(SDL_GetPerformanceCounter()), 0);
            session.choosing = true;
        }
    }
    app.initial_mode = MODE_WORLDMAP;
    app.initial_world = profile_map_world(app.no_progress);
    app.map_obs_anim.seen_gates = profile_unlocked_gates(app.no_progress); // lo que ya esta abierto no se anima
    if (session.run.active)
        std::printf("Randomizer: %s\n", run_code().c_str());
    std::fflush(stdout);
    return -1;
}

bool randomizer_event(App &app, const SDL_Event &event)
{
    if (!session.choosing || event.type != SDL_KEYDOWN)
        return false;
    uint8_t act = RANDO_ACT_NONE;
    const bool taken = rando_setup_key(session.setup, event.key, act);
    setup_act(app, act);
    return taken;
}

bool randomizer_frame(App &app)
{
    if (session.choosing)
    {
        const MenuInput in = app.tracker.menu;
        app.tracker.menu = {};
        app.tracker.pending_confirm = app.tracker.pending_jump = app.tracker.pending_dash = false;
        app.tracker.pending_ex = app.tracker.pending_weapon_switch = false;
        app.pause_now = app.equip_now = false;
        app.accumulator = 0.0;
        app.prev_ticks = SDL_GetPerformanceCounter();
        setup_act(app, rando_setup_update(&session.setup, &in));
        music_refill(&app.audio);
        present_with_fx(app, [&]() { render_island(app, app.map_state); }, [&]() { rando_setup_draw(app, session.setup); });
        SDL_Delay(app.applied_vsync ? 1 : 12);
        return session.choosing;
    }
    if (!session.run.active)
        return false;
    if (app.active_save >= 0 || app.mode == MODE_TITLE)
    {
        session.run.active = false; // salio al titulo: lo que siga es una partida normal
        app.no_progress = {};
        SDL_SetWindowTitle(app.window, "cuphead");
        return false;
    }
    app.frame.map_toggled = app.frame.devil_toggled = false; // atajos de prueba que se saltan el mapa
    keep_equipment(app);
    swap_boss(app);
    watch_result(app);
    show_title(app, app.mode != session.mode);
    session.mode = app.mode;
    if (app.trans.phase == SceneTrans::NONE)
        save_run(app);
    return false;
}

void randomizer_gear(App &app)
{
    // world_time en cero: recien preparado, por la entrada, el reintento o la pausa.
    if (!session.run.active || !session.entry || !place_of_mode(app.mode) || app.state.world_time != 0.0f)
        return;
    session.died = session.won = false;
    const SlotProgress &p = app.no_progress;
    RandoLoadout l = {p.shot_a, slot_shot_b(p), p.equipped_super, p.equipped_charm, 1};
    rando_loadout(&session.run, &l);
    if (!is_plane(app.mode))
        game_set_weapon(&app.state, l.shot_a, l.shot_b);
    game_set_charm(&app.state, l.charm);
    game_set_super(&app.state, l.super_art);
    supers_enter_level(app.renderer, app.state, !is_plane(app.mode), render_player_is_mugman());
    game_set_plane_bomb(&app.state, l.plane_bomb);
    g_equipped_charm = l.charm;
    app.prev_state = app.state;
}
