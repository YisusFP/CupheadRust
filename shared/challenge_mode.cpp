#include "challenge_mode.h"

namespace
{
// Una fila por modo. Para que un run and gun cuente en otro modo, basta con cambiarla aqui.
struct Rule
{
    bool boss_one_hp, run_one_hp;
    ChallengeDeath boss_death, run_death;
};
constexpr Rule RULES[CHALLENGE_MODES] = {
    {false, false, ChallengeDeath::Retry, ChallengeDeath::Retry},
    {true, false, ChallengeDeath::Retry, ChallengeDeath::Retry},
    {true, true, ChallengeDeath::BackToIsle, ChallengeDeath::BackToIsle},
    {true, false, ChallengeDeath::BackToStart, ChallengeDeath::Retry},
};
const Rule &rule(uint8_t mode) { return RULES[mode < CHALLENGE_MODES ? mode : 0]; }

// Lo que no es progreso y se conserva: la platica de la tetera, el tutorial y el total de muertes.
constexpr uint8_t KEPT_FLAGS = MAP_FLAG_KETTLE_INTRO | MAP_FLAG_TUT_DONE;
} // namespace

ChallengeFight challenge_fight(uint8_t level_id)
{
    switch (level_id)
    {
    case LEVEL_FOREST: case LEVEL_TREE: case LEVEL_CIRCUS: case LEVEL_FUNHOUSE: case LEVEL_MOUNTAIN: case LEVEL_HARBOUR:
        return ChallengeFight::RunAndGun;
    case LEVEL_MAUSOLEUM: case LEVEL_MAUSOLEUM_2: case LEVEL_MAUSOLEUM_3: case LEVEL_SHMUP_TUTORIAL: case LEVEL_DICE_GATE: case LEVEL_CUSTOM:
        return ChallengeFight::Exempt;
    default:
        return ChallengeFight::Boss;
    }
}

bool challenge_one_hp(uint8_t mode, uint8_t level_id)
{
    const ChallengeFight fight = challenge_fight(level_id);
    return fight == ChallengeFight::Boss ? rule(mode).boss_one_hp : fight == ChallengeFight::RunAndGun && rule(mode).run_one_hp;
}

ChallengeDeath challenge_death(const ChallengeSlot &c, uint8_t level_id)
{
    const ChallengeFight fight = challenge_fight(level_id);
    if (fight == ChallengeFight::Exempt)
        return ChallengeDeath::Retry;
    const ChallengeDeath cost = fight == ChallengeFight::Boss ? rule(c.mode).boss_death : rule(c.mode).run_death;
    // En la primera isla no hay punto de control: repetirla es empezar de cero.
    return cost == ChallengeDeath::BackToIsle && c.checkpoint_world == 0 ? ChallengeDeath::BackToStart : cost;
}

void challenge_begin(ChallengeSlot &c, uint8_t mode)
{
    c = {};
    c.mode = mode < CHALLENGE_MODES ? mode : static_cast<uint8_t>(CHALLENGE_OFF);
}

bool challenge_reach_isle(ChallengeSlot &c, const SlotProgress &p)
{
    const uint8_t world = profile_map_world(p);
    if (c.mode != CHALLENGE_ISLE || world < 2 || world <= c.checkpoint_world)
        return false;
    c.checkpoint_world = world;
    c.checkpoint = p;
    return true;
}

ChallengeDeath challenge_apply_death(ChallengeSlot &c, SaveSlot &slot, SlotProgress &p, uint8_t level_id)
{
    const ChallengeDeath result = challenge_death(c, level_id);
    if (result == ChallengeDeath::Retry)
        return result;
    const uint16_t deaths = p.death_count;
    if (result == ChallengeDeath::BackToIsle)
    {
        p = c.checkpoint;
        slot.world = c.checkpoint_world;
    }
    else
    {
        const uint8_t kept = p.map_flags & KEPT_FLAGS;
        p = {};
        p.map_flags = kept;
        slot.world = 0;
        c.checkpoint_world = 0;
        c.checkpoint = {};
    }
    p.death_count = deaths;
    slot.percent = compute_completion_percent(p);
    if (c.attempts < 65535u)
        ++c.attempts;
    return result;
}

const char *challenge_name(uint8_t mode, bool spanish)
{
    static const char *const NAMES[CHALLENGE_MODES][2] = {
        {"NORMAL", "NORMAL"},
        {"1 HP PER BOSS", "1 HP POR JEFE"},
        {"1 HP PER ISLE", "1 HP POR ISLA"},
        {"1 HP WHOLE GAME", "1 HP TODA LA PARTIDA"},
    };
    return NAMES[mode < CHALLENGE_MODES ? mode : 0][spanish ? 1 : 0];
}

const char *challenge_death_notice(ChallengeDeath result, uint8_t world, bool spanish)
{
    if (result == ChallengeDeath::BackToStart)
        return spanish ? "LA PARTIDA EMPIEZA DE CERO" : "THE RUN STARTS OVER";
    if (result != ChallengeDeath::BackToIsle)
        return nullptr;
    if (world == 4)
        return spanish ? "VUELVES AL INICIO DEL INFIERNO" : "BACK TO THE START OF INKWELL HELL";
    if (world == 3)
        return spanish ? "VUELVES AL INICIO DE LA ISLA 3" : "BACK TO THE START OF ISLE 3";
    return spanish ? "VUELVES AL INICIO DE LA ISLA 2" : "BACK TO THE START OF ISLE 2";
}
