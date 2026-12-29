// Modo speedrun en PC: convierte lo que pasa en App en eventos del core (core/src/speedrun/), muestra el cronometro en
// el titulo de la ventana y guarda las marcas en build/speedrun.dat. No toca la partida ni la simulacion.
#include <SDL.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/stat.h>
#endif

#include "app.h"
#include "ffi_speedrun.h"
#include "speedrun_pc.h"

namespace
{
const char *const DIFFICULTY_NAMES[3] = {"Simple", "Regular", "Expert"};
const char *const DIFFICULTY_IDS[3] = {"simple", "regular", "expert"};
const char records_path[] = "build/speedrun.dat";
const char records_magic[8] = {'C', 'H', 'S', 'R', 1, 0, 0, 0}; // el quinto byte es la version

struct Watch
{
    SpeedrunRun run;
    SpeedrunCategoryInfo category;
    std::vector<SpeedrunRecord> records;
    bool records_locked; // el archivo es de otra version: no se sobrescribe
    // Lo que se vio en la vuelta anterior
    AppMode mode;
    int save;
    bool won, graded, loading;
    float world_time;
    uint8_t splits, state, fault;
    uint32_t wrong;
    Uint64 start, sent_us, next_title;
};
Watch watch = {};

// ---- Lo que tiene el port ----

uint32_t stage_bits(const uint8_t *levels, size_t count)
{
    uint32_t bits = 0;
    for (size_t i = 0; i < count; ++i)
        bits |= 1u << speedrun_stage_of(levels[i]);
    return bits;
}

// Actualizar al conectar algo nuevo con el mapa: las categorias se abren solas.
// Faltan King Dice y sus minijefes, y el infierno con su moneda.
SpeedrunContent pc_content()
{
    static const uint8_t ON_MAP[] = {
        LEVEL_VEGGIES, LEVEL_SLIME, LEVEL_BLIMP, LEVEL_FLOWER, LEVEL_FROGS,
        LEVEL_BARONESS, LEVEL_CLOWN, LEVEL_DJIMMI, LEVEL_GRIM, LEVEL_WALLY,
        LEVEL_BEE, LEVEL_PIRATE, LEVEL_SALLY, LEVEL_MOUSE, LEVEL_ROBOT, LEVEL_MERMAID, LEVEL_TRAIN,
        LEVEL_FOREST, LEVEL_TREE, LEVEL_CIRCUS, LEVEL_FUNHOUSE, LEVEL_HARBOUR, LEVEL_MOUNTAIN,
        LEVEL_MAUSOLEUM, LEVEL_MAUSOLEUM_2, LEVEL_MAUSOLEUM_3};
    static const uint8_t LOOSE_ONLY[] = {LEVEL_DEVIL}; // --devil
    SpeedrunContent have = {};
    have.on_map = stage_bits(ON_MAP, sizeof(ON_MAP));
    have.loose = have.on_map | stage_bits(LOOSE_ONLY, sizeof(LOOSE_ONLY));
    have.coins = 39;
    have.fresh_expert = 0; // profile_expert_unlocked pide los contratos de la isla 1
    return have;
}

int popcount(unsigned bits)
{
    int n = 0;
    for (; bits; bits &= bits - 1)
        ++n;
    return n;
}

// Monedas encontradas en total, como en compute_completion_percent.
uint8_t coins_found(const SlotProgress &p)
{
    int n = popcount(p.forest_coins) + popcount(p.tree_coins) + popcount(p.isle2.coins[0]) + popcount(p.isle2.coins[1])
          + popcount(p.isle3.coins[0]) + popcount(p.isle3.coins[1]);
    n += (p.map_flags & MAP_FLAG_TUT_COIN) ? 1 : 0;
    n += (p.map_flags & MAP_FLAG_MAC_COIN) ? 3 : 0;
    n += (p.map_flags & MAP_FLAG_HIDDEN_COIN) ? 1 : 0;
    n += (p.isle2.hidden_coin ? 1 : 0) + (p.isle3.hidden_coin ? 1 : 0) + (p.isle4.hidden_coin ? 1 : 0);
    n += (p.npc_flags & NPC_FLAG_W2_GINGER_COIN) ? 1 : 0;
    n += (p.npc_flags & NPC_FLAG_W2_JUGGLER_COIN) ? 1 : 0;
    return static_cast<uint8_t>(n);
}

// Si la partida sirve para empezar: limpia, o recien llegada a la isla en Isle II e Isle III.
bool file_ready(const SlotProgress &p, uint8_t isle)
{
    if (isle == 2 || isle == 3)
        return profile_map_world(p) == isle && (isle == 2 ? p.isle2.cleared : p.isle3.cleared) == 0;
    return !p.map_valid && p.played_mask == 0 && p.coins == 0 && slot_owned_weapons(p) == 1 && p.owned_charms == 0
        && compute_completion_percent(p) == 0;
}

// ---- Marcas ----

void load_records()
{
    watch.records.clear();
    std::FILE *f = std::fopen(records_path, "rb");
    if (!f)
        return;
    char magic[sizeof(records_magic)];
    if (std::fread(magic, 1, sizeof(magic), f) != sizeof(magic) || std::memcmp(magic, records_magic, sizeof(magic)) != 0)
    {
        std::fprintf(stderr, "Speedrun: %s es de otra version; no se guardaran marcas\n", records_path);
        watch.records_locked = true;
    }
    SpeedrunRecord r;
    while (!watch.records_locked && std::fread(&r, sizeof(r), 1, f) == 1)
        if (speedrun_record_valid(&r))
            watch.records.push_back(r);
    std::fclose(f);
}

bool save_records()
{
    if (watch.records_locked)
        return false;
#ifdef _WIN32
    CreateDirectoryA("build", nullptr);
#else
    mkdir("build", 0755);
#endif
    const std::string temp = std::string(records_path) + ".tmp";
    std::FILE *f = std::fopen(temp.c_str(), "wb");
    if (!f)
        return false;
    bool ok = std::fwrite(records_magic, 1, sizeof(records_magic), f) == sizeof(records_magic);
    for (const SpeedrunRecord &r : watch.records)
        ok = ok && std::fwrite(&r, sizeof(r), 1, f) == 1;
    ok = std::fclose(f) == 0 && ok;
#ifdef _WIN32
    ok = ok && MoveFileExA(temp.c_str(), records_path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
#else
    ok = ok && std::rename(temp.c_str(), records_path) == 0;
#endif
    if (!ok)
        std::remove(temp.c_str());
    return ok;
}

SpeedrunRecord *record_for(uint32_t key)
{
    for (SpeedrunRecord &r : watch.records)
        if (r.key == key)
            return &r;
    return nullptr;
}

// ---- Texto ----

std::string time_text(uint32_t ms, int decimals = 3)
{
    char buf[16];
    const uint32_t n = speedrun_format(ms, buf);
    return std::string(buf, n - (3 - decimals));
}

std::string delta_text(int32_t delta)
{
    if (delta == SPEEDRUN_NO_DELTA)
        return "";
    const uint32_t size = static_cast<uint32_t>(delta < 0 ? -static_cast<int64_t>(delta) : delta);
    return std::string(delta < 0 ? "  (-" : "  (+") + time_text(size) + ")";
}

std::string run_name(const SpeedrunRun &run, const SpeedrunCategoryInfo &category)
{
    std::string name = category.name;
    if (category.start == RUN_START_CARD && run.stage != SPEEDRUN_NO_STAGE)
        name += std::string(" | ") + speedrun_stage_name(run.stage);
    if (run.difficulty < 3)
        name += std::string(" ") + DIFFICULTY_NAMES[run.difficulty];
    return run.nmg ? name + " NMG" : name;
}

const char *fault_text(uint8_t fault)
{
    switch (fault)
    {
    case FAULT_LOW: return "Low% no permite run and guns, mausoleos, monedas ni compras";
    case FAULT_OTHER_FILE: return "siguio en otra partida";
    case FAULT_TECH: return "tecnica prohibida en NMG";
    case FAULT_DEBUG: return "se uso una ayuda de prueba (modo foto, F1 o un atajo)";
    default: return "";
    }
}

void print_missing(const SpeedrunMissing &m)
{
    std::string text;
    for (uint8_t s = 0; s < SPEEDRUN_STAGES; ++s)
        if (m.stages >> s & 1)
            text += std::string(text.empty() ? "" : ", ") + speedrun_stage_name(s);
    if (m.minibosses)
        text += std::string(text.empty() ? "" : ", ") + "minijefes de King Dice";
    if (m.coins)
        text += std::string(text.empty() ? "" : ", ") + std::to_string(m.coins) + " moneda(s)";
    if (m.fresh_expert)
        text += std::string(text.empty() ? "" : ", ") + "Expert en una partida nueva";
    std::printf("falta: %s\n", text.c_str());
}

// ---- Eventos ----

void emit(uint8_t kind, uint8_t level = 0, uint8_t difficulty = 0, uint8_t value = 0, uint32_t ms = 0)
{
    const SpeedrunEvent e = {kind, level, difficulty, value, ms};
    speedrun_event(&watch.run, &e);
}

// Niveles y tutoriales. Por exclusion, para que un modo nuevo entre solo.
bool is_stage(AppMode mode)
{
    switch (mode)
    {
    case MODE_TITLE:
    case MODE_INTRO_CUTSCENE:
    case MODE_ISLE_CUTSCENE:
    case MODE_HOUSE:
    case MODE_WORLDMAP:
    case MODE_SANDBOX_MAP:
    case MODE_SHOP:
    case MODE_DICE_GATE: return false;
    default: return true;
    }
}

void observe(App &app)
{
    const bool has_save = app.active_save >= 0 && app.active_save < 3;
    if (has_save && watch.save < 0)
        emit(EV_FILE, static_cast<uint8_t>(app.active_save), 0, file_ready(current_progress(app), watch.category.isle) ? 1 : 0);

    const bool stage = is_stage(app.mode);
    const bool restarted = app.state.world_time < watch.world_time && !app.photo_paused; // el modo foto tambien retrocede
    if (stage && (app.mode != watch.mode || restarted))
    {
        emit(EV_ENTER);
        watch.won = watch.graded = false;
    }
    if (app.photo_paused || app.show_debug || app.frame.devil_toggled || app.blimp_debug_hp > 0.0f)
        emit(EV_FAULT, 0, 0, FAULT_DEBUG);

    // Una carrera completa solo cuenta lo que se juega desde el mapa.
    if (stage && (app.level_from_map || watch.category.start == RUN_START_CARD))
    {
        if (app.state.level_won && !watch.won)
            emit(EV_WIN, app.state.level_id, app.state.difficulty, 0, static_cast<uint32_t>(app.state.fight_time * 1000.0f));
        if (app.end.result_ready && !watch.graded)
            emit(EV_GRADE, app.state.level_id, 0, static_cast<uint8_t>(app.end.target_grade + 1));
        watch.won = app.state.level_won;
        watch.graded = app.end.result_ready;
    }
    if (has_save)
    {
        const SlotProgress &p = current_progress(app);
        speedrun_inventory(&watch.run, coins_found(p), p.owned_weapons, p.owned_charms);
    }
    watch.mode = app.mode;
    watch.save = app.active_save;
    watch.world_time = app.state.world_time;
}

void finish()
{
    const SpeedrunRun &run = watch.run;
    const std::string name = run_name(run, watch.category);
    SpeedrunRecord mine;
    if (!speedrun_record(&run, &mine))
    {
        std::printf("Speedrun: %s en %s, no cuenta: %s\n", name.c_str(), time_text(run.final_ms).c_str(), fault_text(run.fault));
        return;
    }
    SpeedrunRecord *best = record_for(mine.key);
    const bool better = !best || speedrun_record_beats(&mine, best);
    std::printf("Speedrun: %s en %s", name.c_str(), time_text(mine.ms).c_str());
    if (watch.category.start != RUN_START_CARD)
        std::printf(" (con cargas %s)", time_text(mine.rta_ms).c_str());
    if (best)
        std::printf("%s", delta_text(static_cast<int32_t>(mine.ms - best->ms)).c_str());
    std::printf("%s\n", better ? "  MARCA NUEVA" : "");
    if (!better)
        return;
    if (best)
        *best = mine;
    else
        watch.records.push_back(mine);
    if (!save_records())
        std::fprintf(stderr, "Speedrun: no se pudo guardar %s\n", records_path);
}

void report()
{
    const SpeedrunRun &run = watch.run;
    if (run.splits < watch.splits || run.state < watch.state)
        watch.splits = 0;
    if (run.state == RUN_ON && watch.state != RUN_ON)
        std::printf("Speedrun: empieza %s\n", run_name(run, watch.category).c_str());
    if (run.fault != watch.fault && run.fault != FAULT_NONE && watch.category.start != RUN_START_CARD)
        std::printf("Speedrun: esta carrera ya no cuenta: %s\n", fault_text(run.fault));
    for (uint8_t s = 0; s < SPEEDRUN_STAGES; ++s)
        if (run.wrong & ~watch.wrong & 1u << s)
            std::printf("  %s: no cuenta en esa dificultad, hay que repetirlo\n", speedrun_stage_name(s));
    if (run.splits > watch.splits)
    {
        const SpeedrunRecord *best = record_for(run.category | run.difficulty << 8 | run.nmg << 16 | uint32_t(SPEEDRUN_NO_STAGE) << 24);
        const std::string delta = best ? delta_text(speedrun_delta(&run, best)) : "";
        const uint8_t last = static_cast<uint8_t>(run.splits - 1);
        std::printf("  %2d  %12s  %s%s\n", run.splits, time_text(run.split_ms[last]).c_str(),
                    speedrun_stage_name(run.split_stage[last]), delta.c_str());
    }
    if (run.state == RUN_DONE && watch.state != RUN_DONE)
        finish();
    if (run.splits != watch.splits || run.state != watch.state || run.fault != watch.fault || run.wrong != watch.wrong)
        std::fflush(stdout);
    watch.splits = run.splits;
    watch.state = run.state;
    watch.fault = run.fault;
    watch.wrong = run.wrong;
}

void show_title(App &app, Uint64 now_us)
{
    if (now_us < watch.next_title)
        return;
    watch.next_title = now_us + 100000;
    const SpeedrunRun &run = watch.run;
    std::string title = run_name(run, watch.category) + "  ";
    if (watch.category.start == RUN_START_CARD && run.state != RUN_DONE)
        title += time_text(is_stage(app.mode) ? static_cast<uint32_t>(app.state.fight_time * 1000.0f) : 0, 1);
    else
        title += time_text(speedrun_time_ms(&run, true), run.state == RUN_DONE ? 3 : 1);
    if (run.state == RUN_ARMED && watch.category.start != RUN_START_CARD && run.slot > 2)
        title += watch.category.isle < 2 ? "  (elige una partida vacia)" : "  (elige una partida recien llegada a la isla)";
    if (run.fault != FAULT_NONE)
        title += "  NO CUENTA";
    SDL_SetWindowTitle(app.window, title.c_str());
}

int list_categories(const SpeedrunContent &have)
{
    std::printf("Uso: --speedrun <categoria> [--difficulty simple|regular|expert] [--nmg]\n\n");
    SpeedrunCategoryInfo c;
    for (uint8_t i = 0; speedrun_category(i, &c); ++i)
        for (uint8_t d = 0; d < 4; ++d)
        {
            if (c.difficulties == 0 ? d != 3 : (d == 3 || !(c.difficulties >> d & 1)))
                continue;
            SpeedrunMissing m = {};
            const bool ok = speedrun_playable(i, d == 3 ? SPEEDRUN_NO_DIFFICULTY : d, &have, &m);
            std::printf("  %-11s %-20s %-8s %s ", c.id, c.name, d == 3 ? "" : DIFFICULTY_NAMES[d], c.nmg ? "+NMG" : "    ");
            if (ok)
                std::printf("lista\n");
            else
                print_missing(m);
        }
    return 0;
}
} // namespace

int speedrun_begin(int argc, char **argv)
{
    const char *wanted = nullptr, *difficulty_arg = nullptr;
    bool nmg = false;
    for (int i = 1; i < argc; ++i)
    {
        if (std::strcmp(argv[i], "--speedrun") == 0)
            wanted = i + 1 < argc ? argv[++i] : "list";
        else if (std::strcmp(argv[i], "--difficulty") == 0 && i + 1 < argc)
            difficulty_arg = argv[++i];
        else if (std::strcmp(argv[i], "--nmg") == 0)
            nmg = true;
    }
    if (!wanted)
        return -1;
    const SpeedrunContent have = pc_content();
    if (std::strcmp(wanted, "list") == 0)
        return list_categories(have);

    uint8_t index = 0;
    while (speedrun_category(index, &watch.category) && std::strcmp(watch.category.id, wanted) != 0)
        ++index;
    if (!speedrun_category(index, &watch.category))
    {
        std::fprintf(stderr, "No existe la categoria '%s'.\n", wanted);
        list_categories(have);
        return 2;
    }
    uint8_t difficulty = SPEEDRUN_NO_DIFFICULTY;
    if (watch.category.difficulties != 0)
    {
        difficulty = watch.category.difficulties == 1 ? 0 : 1; // Simple% solo tiene Simple
        for (uint8_t d = 0; difficulty_arg && d < 3; ++d)
            if (std::strcmp(difficulty_arg, DIFFICULTY_IDS[d]) == 0)
                difficulty = d;
    }
    SpeedrunMissing missing = {};
    if (!speedrun_arm(&watch.run, index, difficulty, nmg))
    {
        std::fprintf(stderr, "%s no tiene esa dificultad o no tiene tabla NMG.\n", watch.category.name);
        return 2;
    }
    if (!speedrun_playable(index, difficulty, &have, &missing))
    {
        std::printf("%s todavia no se puede terminar en el port; ", run_name(watch.run, watch.category).c_str());
        print_missing(missing);
        return 2;
    }
    watch.save = -1;
    watch.mode = MODE_TITLE;
    watch.state = watch.run.state;
    std::printf("Speedrun: %s lista\n", run_name(watch.run, watch.category).c_str());
    return -1;
}

void speedrun_frame(App &app)
{
    if (watch.run.state == RUN_OFF)
        return;
    const Uint64 now = SDL_GetPerformanceCounter();
    if (watch.start == 0)
    {
        watch.start = now;
        load_records(); // no antes: main cambia de carpeta despues de leer los argumentos
    }
    // Lo que se ve aqui paso en la vuelta anterior: los eventos van antes de sumar su tiempo.
    observe(app);
    const Uint64 now_us = static_cast<Uint64>(static_cast<double>(now - watch.start) * 1e6 / static_cast<double>(SDL_GetPerformanceFrequency()));
    for (Uint64 left = now_us - watch.sent_us; left > 0;)
    {
        const Uint32 part = left > 0xFFFFFFFFu ? 0xFFFFFFFFu : static_cast<Uint32>(left);
        speedrun_tick(&watch.run, part, watch.loading);
        left -= part;
    }
    watch.sent_us = now_us;
    watch.loading = app.trans.phase == SceneTrans::LOAD_IN || app.trans.phase == SceneTrans::LOAD_HOLD || app.trans.phase == SceneTrans::LOAD_OUT;
    report();
    show_title(app, now_us);
}
