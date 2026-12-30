// Mausoleos: mausoleum_atlas en QOI por momentos. Al entrar, lo comun de la pelea y lo de esa isla; la escena del caliz, que
// pesa mas que todo lo demas, la lee un hilo durante la ultima ola. Si se pierde antes, no se llega a cargar.
#include "assets.h"
#include "mausoleum_atlas.h"
#include "qoi_streamer.h"
#include "render.h"

namespace
{
QoiStream g_stream(16, true);
Sprite g_sheets[MAUS_PAGES] = {};
QoiGroupAtlas g_atlas = {g_sheets, MAUS_PAGES, MAUS_GROUPS, MAUS_GROUP_FIRST, MAUS_GROUP_COUNT, nullptr, 0, "assets/mausoleum_atlas_%d.qoi", {}};
} // namespace

void mausoleum_assets_reset()
{
    qoi_stream_stop(g_stream);
    for (int g = 0; g < MAUS_GROUPS; ++g)
        qoi_free_group(g_stream, g_atlas, g);
    mausoleum_free_art();
}

void mausoleum_assets_initial(SDL_Renderer *r, uint8_t isle)
{
    mausoleum_assets_reset();
    qoi_load_group_sync(g_stream, r, g_atlas, MAUS_GROUP_FIGHT);
    qoi_load_group_sync(g_stream, r, g_atlas, MAUS_GROUP_ISLE1 + isle - 1);
    mausoleum_load_art(r);
}

const Sprite *mausoleum_assets_step(SDL_Renderer *r, const MausoleumView &v)
{
    bool need[MAUS_GROUPS] = {}, want[MAUS_GROUPS] = {};
    need[MAUS_GROUP_FIGHT] = need[MAUS_GROUP_ISLE1 + v.isle - 1] = true;
    need[MAUS_GROUP_FINALE] = v.won && !v.no_chalice;
    want[MAUS_GROUP_FINALE] = !v.no_chalice && v.wave >= MAUSOLEUM_LAST_WAVE;
    qoi_step_atlas(g_stream, r, g_atlas, need, want);
    if (g_stream.group < 0)
        qoi_start_wanted(g_stream, g_atlas, want);
    qoi_stream_pump(g_stream, r);
    return g_sheets;
}
