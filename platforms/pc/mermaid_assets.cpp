// Carga por fase en QOI para Cala Maria (mermaid_atlas), con el mismo esquema que phase_assets.cpp: lo que hace falta
// se lee de golpe, lo siguiente en segundo plano y lo que ya no sale se suelta.
#include "assets.h"
#include "mermaid_atlas.h"
#include "mermaid_bg_atlas.h"
#include "qoi_streamer.h"

namespace
{
QoiStream g_ps(24, true);
QoiGroupAtlas g_art, g_bg;

// `MermaidPiece::kind` del core: hasta la espiral son de la sirena; los que siguen, de sus otras dos formas.
int piece_group(uint8_t kind)
{
    using namespace mermaid_art;
    if (kind == 7 || kind == 33) return Merdusa; // disparo de anguila y anguila
    if (kind >= 8 && kind <= 10) return Head;    // craneo, onda y columna
    if ((kind >= 1 && kind <= 6) || kind == 32) return Queen;
    return Always;
}
}

void mermaid_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_art || g_ps.atlas == &g_bg)
        qoi_stream_stop(g_ps);
    g_art = {as.isle2, mermaid_art::pages, mermaid_art::GROUPS, mermaid_art::group_first, mermaid_art::group_count,
             mermaid_art::clip_group, int(sizeof(mermaid_art::clip_group)), "assets/mermaid_atlas_%d.qoi", {}};
    g_bg = {as.isle2_bg, mermaid_bg::pages, mermaid_bg::GROUPS, mermaid_bg::group_first, mermaid_bg::group_count,
            mermaid_bg::clip_group, int(sizeof(mermaid_bg::clip_group)), "assets/mermaid_bg_atlas_%d.qoi", {}};
}

void mermaid_assets_initial(SDL_Renderer *r, Assets &as)
{
    mermaid_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_bg, mermaid_bg::Sea);
    qoi_load_group_sync(g_ps, r, g_art, mermaid_art::Always);
    qoi_load_group_sync(g_ps, r, g_art, mermaid_art::Queen);
}

void mermaid_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace mermaid_art;
    MermaidView v;
    if (state.level_id != LEVEL_MERMAID || !mermaid_view(&state, &v))
        return;
    g_art.pages = as.isle2; // `Assets` se devuelve por valor: los punteros de la carga inicial ya no valen
    g_bg.pages = as.isle2_bg;

    constexpr uint8_t QUEEN_GONE = 6;
    const bool queen = v.queen_act != QUEEN_GONE, merdusa = v.merdusa_act != 0, head = v.head_act != 0;
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Always] = true;
    need[Queen] = queen || v.seahorse_st || v.turtle_st;
    need[Merdusa] = merdusa;
    need[Head] = head;
    for (int i = 0; i < v.n_pieces; ++i)
        need[piece_group(v.pieces[i].kind)] = true;
    // la forma siguiente se va leyendo mientras dura la anterior
    want[Merdusa] = queen;
    want[Head] = merdusa && !head && state.difficulty != 0;
    qoi_step_atlas(g_ps, r, g_art, need, want);
    if (g_ps.group < 0)
        qoi_start_wanted(g_ps, g_art, want);

    bool bg_need[mermaid_bg::GROUPS] = {}, bg_want[mermaid_bg::GROUPS] = {};
    bg_need[mermaid_bg::Sea] = true;
    bg_need[mermaid_bg::Cave] = head;
    bg_want[mermaid_bg::Cave] = want[Head];
    qoi_step_atlas(g_ps, r, g_bg, bg_need, bg_want);
    if (g_ps.group < 0)
        qoi_start_wanted(g_ps, g_bg, bg_want);
    qoi_stream_pump(g_ps, r);
}
