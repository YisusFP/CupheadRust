// Funhouse Frazzle: funhouse_atlas (personajes) y funhouse_bg_atlas (decorado) en QOI, por tramos de camara. Cada
// grupo trae en `zones` desde donde hasta donde hace falta; se adelanta AHEAD unidades en un hilo y se suelta al dejarlo atras.
#include "assets.h"
#include "funhouse_atlas.h"
#include "funhouse_bg_atlas.h"
#include "qoi_streamer.h"

namespace
{
const float AHEAD = 2600.f; // unos 5 s corriendo
const float BEHIND = 700.f; // para no descargar y recargar al dar media vuelta

// Un hilo por atlas: comparten camara, asi que suelen pedir paginas a la vez.
QoiStream g_art_stream(24, true), g_bg_stream(24, true);
QoiGroupAtlas g_art, g_bg;

template <class Zone, size_t N> void mark(const Zone (&zones)[N], float x, bool *need, bool *want)
{
    for (const Zone &z : zones)
    {
        need[z.group] |= x >= z.from && x <= z.to;
        want[z.group] |= x + AHEAD >= z.from && x - BEHIND <= z.to;
    }
}

void step(SDL_Renderer *r, QoiStream &s, QoiGroupAtlas &a, const bool *need, const bool *want)
{
    qoi_step_atlas(s, r, a, need, want);
    if (s.group < 0)
        qoi_start_wanted(s, a, want);
    qoi_stream_pump(s, r);
}

void load_now(SDL_Renderer *r, QoiStream &s, QoiGroupAtlas &a, const bool *need)
{
    for (int g = 0; g < a.ngroups; ++g)
        if (need[g])
            qoi_load_group_sync(s, r, a, g);
}
} // namespace

void funhouse_assets_reset(Assets &as)
{
    using namespace funhouse_art;
    qoi_stream_stop(g_art_stream);
    qoi_stream_stop(g_bg_stream);
    g_art = {as.isle2, pages, GROUPS, group_first, group_count, clip_group, int(sizeof(clip_group)),
             "assets/funhouse_atlas_%d.qoi", {}};
    g_bg = {as.isle2_bg, funhouse_bg::pages, funhouse_bg::GROUPS, funhouse_bg::group_first, funhouse_bg::group_count,
            funhouse_bg::clip_group, int(sizeof(funhouse_bg::clip_group)), "assets/funhouse_bg_atlas_%d.qoi", {}};
}

void funhouse_assets_initial(SDL_Renderer *r, Assets &as)
{
    funhouse_assets_reset(as);
    bool art[16] = {}, bg[16] = {}, later[16] = {};
    mark(funhouse_art::zones, 0, art, later);
    mark(funhouse_bg::zones, 0, bg, later);
    load_now(r, g_art_stream, g_art, art);
    load_now(r, g_bg_stream, g_bg, bg);
}

void funhouse_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    FunhouseView v;
    if (state.level_id != LEVEL_FUNHOUSE || !funhouse_view(&state, &v))
        return;
    g_art.pages = as.isle2;
    g_bg.pages = as.isle2_bg;
    bool need[16] = {}, want[16] = {}, bg_need[16] = {}, bg_want[16] = {};
    mark(funhouse_art::zones, v.cam_x, need, want);
    mark(funhouse_bg::zones, v.cam_x, bg_need, bg_want);
    step(r, g_art_stream, g_art, need, want);
    step(r, g_bg_stream, g_bg, bg_need, bg_want);
}
