// Hojas del Rey Dado por grupos (`dice_rey_art::Group`), con el esquema de phase_assets.cpp: lo que se ve se lee de golpe, lo
// que puede salir en esta visita al tablero se va leyendo en segundo plano y lo que ya no sale se suelta.
#include "palace.h"
#include "dice_rey_atlas.h"
#include "qoi_streamer.h"

namespace
{
QoiStream g_ps(24, true);
QoiGroupAtlas g_art;
bool g_returned = false; // START OVER ya dejo la ficha en la salida

constexpr int LAST = 13, START_OVER_BIT = 12;
constexpr uint16_t FREE = 1 << 3 | 1 << 7 | 1 << 11; // casillas que nacen libres

// Que puede salir con el siguiente tiro. La casilla se sabe en cuanto cae el dado (`moved += roll` al empezar a andar), asi
// que mirar uno basta; y nunca son las dos cosas: la meta solo se alcanza desde la 11, y de ahi en adelante no hay minijefes.
struct Ahead { bool boss, fight; };

Ahead look_ahead(const CourtView &v)
{
    if (v.battle || v.moved > LAST) return {false, true};
    const uint16_t safe = v.safe | FREE;
    const int here = v.moved - 1;
    // va hacia un minijefe, o ya cayo en el: esta visita acaba ahi
    const bool landed = here >= 0 && here != START_OVER_BIT && !(safe >> here & 1);
    if (landed) return {true, false};
    const bool sent_back = v.cues[dice_rey::cue::StartOver] && !g_returned;
    const bool returns = v.moved == LAST && (sent_back || !(safe >> START_OVER_BIT & 1));

    const int from = returns ? 0 : v.moved;
    bool boss = false;
    for (int to = from + 1; to <= from + 3 && to <= LAST; ++to) boss |= to - 1 != START_OVER_BIT && !(safe >> (to - 1) & 1);
    return {boss, from + 3 > LAST};
}
}

void dice_rey_sheets_stop()
{
    qoi_stream_stop(g_ps);
    g_art.pages = nullptr;
}

void dice_rey_sheets_load(SDL_Renderer *r, Assets &as)
{
    using namespace dice_rey_art;
    qoi_stream_stop(g_ps);
    g_art = {as.isle2, pages, GROUPS, group_first, group_count, clip_group, int(sizeof(clip_group)),
             "assets/dice_rey_atlas_%d.qoi", {}};
    g_returned = false;
    qoi_load_group_sync(g_ps, r, g_art, Always);
    qoi_load_group_sync(g_ps, r, g_art, Entry);
}

void dice_rey_sheets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace dice_rey_art;
    namespace clip = dice_rey::king;
    CourtView v;
    if (!g_art.pages || state.level_id != LEVEL_KING_DICE || !king_dice_view(&state, &v)) return;
    g_art.pages = as.isle2;
    if (v.moved == 0 && v.cues[dice_rey::cue::StartOver]) g_returned = true;

    const bool swallows = v.king == clip::EAT || v.king == clip::EAT_END, board = !v.battle && !swallows;
    const Ahead ahead = look_ahead(v);
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Always] = true;
    need[Entry] = v.king == clip::INTRO;
    // al empezar la pelea, el Rey Dado aun acaba su animacion del tablero
    need[Board] = (v.king > clip::IDLE && v.king < clip::EAT) || (board && v.die != dice_rey::die::HIDDEN);
    want[Board] = board;
    need[Swallow] = swallows;
    want[Swallow] = ahead.boss && !need[Entry]; // la entrada se suelta antes de leer lo que sigue
    need[Fight] = v.king >= clip::ATTACK || v.n_cards;
    want[Fight] = ahead.fight && !need[Entry];
    qoi_step_atlas(g_ps, r, g_art, need, want);
    if (g_ps.group < 0) qoi_start_wanted(g_ps, g_art, want);
    qoi_stream_pump(g_ps, r);
}
