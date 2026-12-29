#include "palace.h"
#include "palace_audio.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace
{
constexpr float FADE = 0.4f;           // SceneLoader: fundido de salida
constexpr float WIN_FADE_AT = 3.425f;  // K.O. (1,125) y espera (2,3): empieza el fundido de draw_ui_cards
constexpr float WIN_LEAVE_AT = 6.425f; // ya esta en negro
constexpr float GOAL = 60.0f;          // goalTime de cada escena del palacio, en las tres dificultades
constexpr const char *CASINO[] = {"assets/audio/bgm_casino_1.wav", "assets/audio/bgm_casino_2.wav", "assets/audio/bgm_casino_3.wav"};
constexpr int CASINO_TRACKS = 3;
// Los AudioSource van a 0,4 (minijefes) y 0,3 (tablero y pelea); los demas jefes, a 0,3, suenan a 0,22 en el port.
constexpr float CASINO_VOLUME = 0.29f, KING_VOLUME = 0.22f;

double ms_since(Uint64 start)
{
    return double(SDL_GetPerformanceCounter() - start) * 1000.0 / double(SDL_GetPerformanceFrequency());
}

// `plain`: a negro y de vuelta, sin reloj de arena (SceneLoader.Icon.None).
void go(App &app, uint8_t level, float out, bool plain)
{
    app.palace.next = level;
    const bool board = (level ? level : app.palace.solo ? app.palace.solo : LEVEL_KING_DICE) == LEVEL_KING_DICE;
    start_transition(app, MODE_PALACE, 0, out, board ? 1 : 2);
    app.trans.plain = plain;
    if (plain && app.trans.phase == SceneTrans::LOAD_IN) app.trans.dur = 0;
    app.prev_ticks = SDL_GetPerformanceCounter();
}

// SetPlayersStats, y lo que ScoringData junta de todas las escenas.
void leave(App &app)
{
    PalaceRun &run = app.palace;
    if (run.left) return;
    run.left = true;
    dice_hub_leave(&app.state, &run.hub);
    run.parries += app.state.parries_count;
    run.supers += app.state.super_used;
    if (run.level != LEVEL_KING_DICE) ++run.fights;
}
}

uint8_t palace_level_named(const char *name)
{
    for (int i = LEVEL_DICE_BOOZE; i <= LEVEL_DICE_ROULETTE; ++i)
        if (std::strcmp(name, PALACE_NAMES[i - LEVEL_KING_DICE]) == 0) return uint8_t(i);
    return 0;
}

void palace_enter(App &app, uint32_t seed)
{
    const Uint64 start = SDL_GetPerformanceCounter();
    PalaceRun &run = app.palace;
    if (!run.next) // CleanUpRetry: al entrar y en cada reintento
    {
        dice_hub_reset(&run.hub, seed);
        run.parries = run.supers = run.fights = 0;
    }
    run.level = run.next ? run.next : run.solo ? run.solo : LEVEL_KING_DICE;
    run.next = 0;
    run.left = run.battle = false;

    reload_retry_assets(app.renderer, app.assets); // la tarjeta de derrota y los resultados
    palace_assets_load(app.renderer, app.assets, run.level);
    const double sheets = ms_since(start);
    palace_audio::load(app.bank, run.level);
    game_init_dice(&app.state, run.level, seed);
    if (run.level == LEVEL_KING_DICE)
    {
        app.end.prior_time = run.hub.time;
        app.end.prior_parries = run.parries;
        app.end.prior_supers = run.supers;
        app.end.goal_time = GOAL * float(1 + run.fights);
        app.end.prev_has_regular = true; // aqui no sale TRY REGULAR MODE
    }
    SDL_SetWindowTitle(app.window, "El palacio del Rey Dado");
    const double all = ms_since(start);
    std::printf("[palacio] %s: %.0f ms (hojas %.0f, sonidos %.0f)\n", PALACE_NAMES[run.level - LEVEL_KING_DICE], all, sheets,
                all - sheets);
    std::fflush(stdout);
}

void palace_music(App &app)
{
    PalaceRun &run = app.palace;
    if (run.level == LEVEL_KING_DICE)
    {
        music_open_stream(&app.audio, "assets/audio/bgm_kings_court.wav", KING_VOLUME);
        return;
    }
    // StartBGMPlaylist avanza antes de empezar: la primera vez suena la segunda pista.
    uint8_t &track = run.track[run.level - LEVEL_KING_DICE];
    track = uint8_t((track + 1) % CASINO_TRACKS);
    music_open_stream_rotation(&app.audio, CASINO, CASINO_TRACKS, track, CASINO_VOLUME);
}

void palace_retry(App &app)
{
    if (app.trans.phase != SceneTrans::NONE) return;
    app.end.want_retry = false;
    const bool closed = app.end.mode == END_GAMEOVER_CARD || app.end.mode == END_WINSCREEN; // su iris ya cerro
    go(app, 0, closed ? 0.0f : FADE, true);
}

bool palace_skips_results(const App &app)
{
    return app.mode == MODE_PALACE && app.palace.level != LEVEL_KING_DICE && app.state.level_won;
}

LoopStep step_palace(App &app)
{
    PalaceRun &run = app.palace;
    const bool king = run.level == LEVEL_KING_DICE;
    if (!king) run.track[run.level - LEVEL_KING_DICE] = uint8_t(music_rotation_track());
    else dice_rey_sheets_step(app.renderer, app.assets, app.state);
    if (app.trans.phase != SceneTrans::NONE) return LOOP_NEXT;

    if (king)
    {
        CourtView v;
        if (!run.battle && king_dice_view(&app.state, &v) && v.battle) // DicePalaceMainLevelKingDice.start_ready_wallop_cr
        {
            run.battle = true;
            music_open_stream(&app.audio, "assets/audio/bgm_king_dice.wav", KING_VOLUME);
        }
        const uint8_t next = dice_hub_next(&app.state);
        if (!next) return LOOP_NEXT;
        leave(app);
        go(app, next, FADE, false);
        return LOOP_CONTINUE;
    }

    const float t = app.state.win_timer;
    if (!app.state.level_won || t < WIN_FADE_AT) return LOOP_NEXT;
    leave(app);
    music_set_fade(&app.audio, 1.0f - std::min(1.0f, (t - WIN_FADE_AT) / FADE));
    if (t < WIN_LEAVE_AT) return LOOP_NEXT;
    go(app, run.solo ? 0 : LEVEL_KING_DICE, 0.0f, true);
    return LOOP_CONTINUE;
}
