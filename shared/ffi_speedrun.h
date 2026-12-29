// Modo speedrun del core (core/src/speedrun/). Va aparte de ffi_core.h porque no comparte nada con GameState.
// tests.rs comprueba que estas constantes y tamanos coincidan con Rust.
#pragma once
#include <cstddef>
#include <cstdint>

const uint8_t SPEEDRUN_STAGES = 28;
const uint8_t SPEEDRUN_NO_STAGE = 0xFF;
const uint8_t SPEEDRUN_NO_DIFFICULTY = 0xFF;
const int32_t SPEEDRUN_NO_DELTA = INT32_MIN;

const uint8_t RUN_OFF = 0;
const uint8_t RUN_ARMED = 1; // categoria elegida, esperando a que empiece
const uint8_t RUN_ON = 2;
const uint8_t RUN_DONE = 3;

// Cuando arranca el reloj (SpeedrunCategoryInfo::start)
const uint8_t RUN_START_FILE = 0;        // al elegir una partida limpia
const uint8_t RUN_START_FIRST_LEVEL = 1; // al entrar al primer nivel de la isla
const uint8_t RUN_START_CARD = 2;        // niveles sueltos: vale el tiempo de la tarjeta de resultados

const uint8_t FAULT_NONE = 0;
const uint8_t FAULT_LOW = 1;
const uint8_t FAULT_OTHER_FILE = 2;
const uint8_t FAULT_TECH = 3;
const uint8_t FAULT_DEBUG = 4;

const uint8_t EV_FILE = 0;   // level = ranura, value = 1 si sirve para empezar
const uint8_t EV_SELECT = 1; // tarjeta de dificultad confirmada en el mapa: level, difficulty
const uint8_t EV_ENTER = 2;  // entro a un nivel o tutorial, o reintento
const uint8_t EV_WIN = 3;    // K.O. o meta: level, difficulty, ms de la tarjeta
const uint8_t EV_GRADE = 4;  // nota de ese intento: level, value (1 = D-, 13 = S, 14 = P)
const uint8_t EV_TECH = 5;   // value = TECH_*
const uint8_t EV_FAULT = 6;  // value = FAULT_*

const uint8_t TECH_BEPPI_FREEZE = 0;
const uint8_t TECH_SALLY_SKIP = 1;
const uint8_t TECH_LUIGI_SWAP = 2;

struct SpeedrunEvent
{
    uint8_t kind, level, difficulty, value;
    uint32_t ms;
};
static_assert(sizeof(SpeedrunEvent) == 8, "SpeedrunEvent");

struct SpeedrunRun
{
    uint64_t rta_us, loadless_us;
    uint32_t done, wrong;
    uint32_t win_ms, win_rta_ms, final_ms, final_rta_ms, penalty_ms;
    uint32_t split_ms[SPEEDRUN_STAGES];
    uint8_t split_stage[SPEEDRUN_STAGES];
    uint16_t minibosses;
    uint8_t splits, category, difficulty, nmg, stage, state, fault, slot, coins, weapons, charms, pad[3];
};
static_assert(sizeof(SpeedrunRun) == 200, "SpeedrunRun");
static_assert(offsetof(SpeedrunRun, split_ms) == 44, "SpeedrunRun::split_ms");
static_assert(offsetof(SpeedrunRun, state) == 191, "SpeedrunRun::state");

// Mascaras: bit = indice del escenario (speedrun_stage_of).
struct SpeedrunContent
{
    uint32_t on_map, loose;
    uint16_t minibosses;
    uint8_t coins, fresh_expert;
};
static_assert(sizeof(SpeedrunContent) == 12, "SpeedrunContent");

struct SpeedrunMissing
{
    uint32_t stages;
    uint16_t minibosses;
    uint8_t coins, fresh_expert;
};
static_assert(sizeof(SpeedrunMissing) == 8, "SpeedrunMissing");

struct SpeedrunRecord
{
    uint32_t key, ms, rta_ms;
    uint32_t split_ms[SPEEDRUN_STAGES];
    uint8_t split_stage[SPEEDRUN_STAGES];
    uint8_t splits, pad[3];
    uint32_t check;
};
static_assert(sizeof(SpeedrunRecord) == 160, "SpeedrunRecord");

struct SpeedrunCategoryInfo
{
    const char *id, *name;
    uint8_t difficulties; // bit = dificultad; 0 si no se elige
    uint8_t nmg;          // tiene tabla No Major Glitches
    uint8_t start;        // RUN_START_*
    uint8_t isle;         // 1 a 3 en Individual Isles
};

extern "C"
{
    // false cuando se acaban las categorias.
    bool speedrun_category(uint8_t index, SpeedrunCategoryInfo *out);
    const char *speedrun_stage_name(uint8_t stage);
    uint8_t speedrun_stage_of(uint8_t level);
    bool speedrun_playable(uint8_t category, uint8_t difficulty, const SpeedrunContent *have, SpeedrunMissing *out);
    bool speedrun_arm(SpeedrunRun *run, uint8_t category, uint8_t difficulty, bool nmg);
    void speedrun_event(SpeedrunRun *run, const SpeedrunEvent *event);
    void speedrun_inventory(SpeedrunRun *run, uint8_t coins, uint8_t weapons, uint8_t charms);
    // Microsegundos reales desde la llamada anterior, despues de los eventos de ese tramo.
    void speedrun_tick(SpeedrunRun *run, uint32_t real_us, bool loading);
    uint32_t speedrun_time_ms(const SpeedrunRun *run, bool loadless);
    bool speedrun_record(const SpeedrunRun *run, SpeedrunRecord *out);
    bool speedrun_record_valid(const SpeedrunRecord *record);
    bool speedrun_record_beats(const SpeedrunRecord *a, const SpeedrunRecord *b);
    int32_t speedrun_delta(const SpeedrunRun *run, const SpeedrunRecord *record);
    uint32_t speedrun_format(uint32_t ms, char out[16]);
}
