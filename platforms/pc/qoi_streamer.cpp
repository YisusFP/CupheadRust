// Carga por grupos de atlas QOI con un hilo de decodificacion (compartido por devil_assets y phase_assets).
#include "qoi_streamer.h"
#include "qoi_codec.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>

namespace
{
const int LOOKAHEAD = 2;

unsigned char *load_page_pixels(const char *pattern, int page, int *w, int *h)
{
    char path[64];
    std::snprintf(path, sizeof(path), pattern, page);
    unsigned char *px = qoi::load(path, w, h);
    if (!px)
        std::fprintf(stderr, "No se pudo cargar %s\n", path);
    return px;
}

// Las paginas QOI se piden con malloc: se suben y se liberan aqui (sprite_from_rgba usa stbi_image_free).
Sprite upload(SDL_Renderer *r, unsigned char *px, int w, int h, bool progress_cb)
{
    if (!px)
        return {nullptr, 0, 0};
    SDL_Surface *surf = SDL_CreateRGBSurfaceFrom(px, w, h, 32, w * 4, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
    SDL_Texture *tex = surf ? SDL_CreateTextureFromSurface(r, surf) : nullptr;
    if (surf)
        SDL_FreeSurface(surf);
    std::free(px);
    if (!tex)
        return {nullptr, 0, 0};
    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    if (progress_cb && g_load_progress_cb)
        g_load_progress_cb();
    return {tex, w, h};
}
} // namespace

void qoi_stream_stop(QoiStream &s)
{
    if (s.th.joinable())
    {
        s.cancel.store(true);
        s.th.join();
    }
    s.cancel.store(false);
    for (QoiSlot &sl : s.slots)
    {
        std::free(sl.px);
        sl.px = nullptr;
        sl.ready.store(false);
    }
    s.atlas = nullptr;
    s.group = -1;
    s.count = 0;
    s.uploaded.store(0);
}

void qoi_stream_start(QoiStream &s, QoiGroupAtlas &a, int g)
{
    qoi_stream_stop(s);
    s.atlas = &a;
    s.group = g;
    s.first = a.first[g];
    s.count = a.count[g] < s.max_pages ? a.count[g] : s.max_pages;
    const int first = s.first, count = s.count;
    const char *pattern = a.pattern;
    QoiStream *sp = &s;
    s.th = std::thread([sp, first, count, pattern]() {
        for (int i = 0; i < count; i++)
        {
            while (i - sp->uploaded.load() >= LOOKAHEAD) // limita la RAM: no decodifica de mas
            {
                if (sp->cancel.load())
                    return;
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
            if (sp->cancel.load())
                return;
            int w = 0, h = 0;
            sp->slots[i].px = load_page_pixels(pattern, first + i, &w, &h);
            sp->slots[i].w = w;
            sp->slots[i].h = h;
            sp->slots[i].ready.store(true, std::memory_order_release);
        }
    });
}

void qoi_stream_pump(QoiStream &s, SDL_Renderer *r)
{
    if (s.group < 0 || !s.atlas)
        return;
    QoiGroupAtlas &a = *s.atlas;
    const int i = s.uploaded.load();
    if (i < s.count && s.slots[i].ready.load(std::memory_order_acquire))
    {
        QoiSlot &sl = s.slots[i];
        Sprite &dst = a.pages[s.first + i];
        if (!dst.tex && sl.px)
            dst = upload(r, sl.px, sl.w, sl.h, s.progress_cb);
        else
            std::free(sl.px);
        sl.px = nullptr;
        s.uploaded.store(i + 1);
    }
    if (s.uploaded.load() >= s.count)
    {
        a.loaded[s.group] = true;
        qoi_stream_stop(s);
    }
}

bool qoi_group_has_tex(const QoiGroupAtlas &a, int g)
{
    for (int i = 0; i < a.count[g]; i++)
        if (a.pages[a.first[g] + i].tex)
            return true;
    return false;
}

void qoi_load_group_sync(QoiStream &s, SDL_Renderer *r, QoiGroupAtlas &a, int g)
{
    if (s.atlas == &a && s.group == g)
        qoi_stream_stop(s);
    for (int i = 0; i < a.count[g]; i++)
    {
        Sprite &dst = a.pages[a.first[g] + i];
        if (!dst.tex)
        {
            int w = 0, h = 0;
            unsigned char *px = load_page_pixels(a.pattern, a.first[g] + i, &w, &h);
            dst = upload(r, px, w, h, s.progress_cb);
        }
    }
    a.loaded[g] = true;
}

void qoi_free_group(QoiStream &s, QoiGroupAtlas &a, int g)
{
    if (s.atlas == &a && s.group == g)
        qoi_stream_stop(s);
    for (int i = 0; i < a.count[g]; i++)
        free_sprite(a.pages[a.first[g] + i]);
    a.loaded[g] = false;
}

void qoi_step_atlas(QoiStream &s, SDL_Renderer *r, QoiGroupAtlas &a, const bool *need, const bool *want)
{
    for (int g = 0; g < a.ngroups; g++)
        if (need[g] && !a.loaded[g])
            qoi_load_group_sync(s, r, a, g);
    for (int g = 0; g < a.ngroups; g++)
        if (!need[g] && !want[g] && (a.loaded[g] || qoi_group_has_tex(a, g)))
            qoi_free_group(s, a, g);
    if (s.atlas == &a && s.group >= 0 && !need[s.group] && !want[s.group])
        qoi_stream_stop(s);
}

bool qoi_start_wanted(QoiStream &s, QoiGroupAtlas &a, const bool *want)
{
    for (int g = 0; g < a.ngroups; g++)
        if (want[g] && !a.loaded[g])
        {
            qoi_stream_start(s, a, g);
            return true;
        }
    return false;
}

void qoi_mark(const QoiGroupAtlas &a, bool *set, int aid)
{
    if (aid >= 0 && aid < a.anim_count)
        set[a.anim_group[aid]] = true;
}
