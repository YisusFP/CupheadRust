#ifndef __PSP__
#include "plane_mugman.h"
#include "plane_mm_atlas.h"
#include "render_blimp_draw.h"
#include <algorithm>
#include <cstdio>
#include <vector>

namespace
{
Sprite g_sheet[PLANE_MM_PAGES];
bool g_tried = false;

struct Merged
{
    std::vector<Sprite> pages;
    std::vector<SpriteFrame> frames;
    std::vector<SpriteAnimDef> anims;
};
Merged g_main, g_extra;

template <size_t F, size_t A, size_t M>
void merge(Merged &m, const SpriteFrame (&frames)[F], const SpriteAnimDef (&anims)[A], const PlaneMmFrame (&mine)[M], int pages)
{
    m.pages.assign(pages + PLANE_MM_PAGES, Sprite{});
    std::copy(g_sheet, g_sheet + PLANE_MM_PAGES, m.pages.begin() + pages);
    m.frames.assign(frames, frames + F);
    m.anims.assign(anims, anims + A);
    for (const PlaneMmFrame &p : mine)
    {
        m.frames[p.at] = p.f;
        m.frames[p.at].page += pages;
    }
}
} // namespace

void plane_mugman_load(SDL_Renderer *r)
{
    if (g_tried || !r || !render_player_is_mugman())
        return;
    g_tried = true;
    for (int i = 0; i < PLANE_MM_PAGES; ++i)
    {
        char path[64];
        std::snprintf(path, sizeof path, "assets/plane_mm_%d.png", i);
        g_sheet[i] = load_sprite(r, path);
        if (!g_sheet[i].tex)
            return;
    }
    merge(g_main, BLIMP_FRAMES, BLIMP_ANIMS, PLANE_MM_MAIN, BLIMP_ATLAS_PAGES);
    merge(g_extra, BLIMP_EXTRA_FRAMES, BLIMP_EXTRA_ANIMS, PLANE_MM_EXTRA, BLIMP_EXTRA_ATLAS_PAGES);
    // animator_player_plane_weapon_peashot_basic: A, B y C de Cuphead son 7, 1 y 2; las de Mugman, 4, 5 y 6.
    const int from[3] = {4, 5, 6}, to[3] = {7, 1, 2};
    for (int i = 0; i < 3; ++i)
        g_main.anims[BL_BASE_PW + to[i]] = BLIMP_ANIMS[BL_BASE_PW + from[i]];
}

void plane_mugman_free()
{
    for (Sprite &s : g_sheet)
        free_sprite(s);
    g_main = g_extra = {};
    g_tried = false;
}

void plane_mugman(BlimpAtlas &atlas, bool extra, SDL_Renderer *r)
{
    if (!render_player_is_mugman() || !atlas.pages)
        return;
    plane_mugman_load(r);
    Merged &m = extra ? g_extra : g_main;
    if (m.frames.empty())
        return;
    // Las hojas del nivel van llegando durante la pelea.
    std::copy(atlas.pages, atlas.pages + (m.pages.size() - PLANE_MM_PAGES), m.pages.begin());
    atlas.pages = m.pages.data();
    atlas.frames = m.frames.data();
    atlas.anims = m.anims.data();
}
#endif
