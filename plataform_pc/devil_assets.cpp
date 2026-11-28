// Memoria de The Devil: solo se tiene cargado lo que se ve y lo que viene.
// Fondos: devil_bg (sala del trono) vive hasta que el jugador cae al infierno; devil_bg2 grupo 1 (cueva)
// solo durante la subida y grupo 0 (infierno) desde que aparece (DevilTransView del core).
// devil_p1_atlas (Diablo sentado) y devil_p3_atlas (cabeza gigante) estan agrupados por ataque/fase
// (tools/repack_devil_atlas.py). Cada cuadro se calcula:
//  - "necesario": grupos de lo que se dibuja ahora (si falta, se carga de golpe: mejor un tiron que un hueco);
//  - "proximo": grupos de lo que el core avisa que viene (devil_upcoming): se cargan en segundo plano.
// Todo lo demas se libera. Las paginas estan en QOI (sin perdida, se decodifica rapido): un hilo
// decodifica como mucho 2 paginas por delante y se sube una por cuadro.
#include "assets.h"
#include "qoi_codec.h"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>

namespace
{
struct Atlas
{
    Sprite *pages;
    int page_count;
    int ngroups;
    const int *first;
    const int *count;
    const uint8_t *anim_group;
    int anim_count;
    const char *pattern;
    bool loaded[16];
};

const int LOOKAHEAD = 2;
const int MAX_STREAM_PAGES = 32;

struct Slot
{
    unsigned char *px = nullptr;
    int w = 0, h = 0;
    std::atomic<bool> ready{false};
};

struct Stream
{
    std::thread th;
    std::atomic<bool> cancel{false};
    std::atomic<int> uploaded{0};
    Atlas *atlas = nullptr;
    int group = -1, first = 0, count = 0;
    Slot slots[MAX_STREAM_PAGES];
};

Stream g_s;
Atlas g_p1, g_p3, g_bg1, g_bg2;
const int BG1_FIRST[1] = {0};
const int BG1_COUNT[1] = {DEVIL_BG_ATLAS_PAGES};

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
Sprite upload(SDL_Renderer *r, unsigned char *px, int w, int h)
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
    return {tex, w, h};
}

void stream_stop()
{
    if (g_s.th.joinable())
    {
        g_s.cancel.store(true);
        g_s.th.join();
    }
    g_s.cancel.store(false);
    for (Slot &sl : g_s.slots)
    {
        std::free(sl.px);
        sl.px = nullptr;
        sl.ready.store(false);
    }
    g_s.atlas = nullptr;
    g_s.group = -1;
    g_s.count = 0;
    g_s.uploaded.store(0);
}

void stream_start(Atlas &a, int g)
{
    stream_stop();
    g_s.atlas = &a;
    g_s.group = g;
    g_s.first = a.first[g];
    g_s.count = a.count[g] < MAX_STREAM_PAGES ? a.count[g] : MAX_STREAM_PAGES;
    const int first = g_s.first, count = g_s.count;
    const char *pattern = a.pattern;
    g_s.th = std::thread([first, count, pattern]() {
        for (int i = 0; i < count; i++)
        {
            while (i - g_s.uploaded.load() >= LOOKAHEAD) // limita la RAM: no decodifica de mas
            {
                if (g_s.cancel.load())
                    return;
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
            if (g_s.cancel.load())
                return;
            int w = 0, h = 0;
            g_s.slots[i].px = load_page_pixels(pattern, first + i, &w, &h);
            g_s.slots[i].w = w;
            g_s.slots[i].h = h;
            g_s.slots[i].ready.store(true, std::memory_order_release);
        }
    });
}

void stream_pump(SDL_Renderer *r)
{
    if (g_s.group < 0)
        return;
    Atlas &a = *g_s.atlas;
    const int i = g_s.uploaded.load();
    if (i < g_s.count && g_s.slots[i].ready.load(std::memory_order_acquire))
    {
        Slot &sl = g_s.slots[i];
        Sprite &dst = a.pages[g_s.first + i];
        if (!dst.tex && sl.px)
            dst = upload(r, sl.px, sl.w, sl.h);
        else
            std::free(sl.px);
        sl.px = nullptr;
        g_s.uploaded.store(i + 1);
    }
    if (g_s.uploaded.load() >= g_s.count)
    {
        a.loaded[g_s.group] = true;
        stream_stop();
    }
}

bool group_has_tex(const Atlas &a, int g)
{
    for (int i = 0; i < a.count[g]; i++)
        if (a.pages[a.first[g] + i].tex)
            return true;
    return false;
}

void load_group_sync(SDL_Renderer *r, Atlas &a, int g)
{
    if (g_s.atlas == &a && g_s.group == g)
        stream_stop();
    for (int i = 0; i < a.count[g]; i++)
    {
        Sprite &dst = a.pages[a.first[g] + i];
        if (!dst.tex)
        {
            int w = 0, h = 0;
            unsigned char *px = load_page_pixels(a.pattern, a.first[g] + i, &w, &h);
            dst = upload(r, px, w, h);
        }
    }
    a.loaded[g] = true;
}

void free_group(Atlas &a, int g)
{
    if (g_s.atlas == &a && g_s.group == g)
        stream_stop();
    for (int i = 0; i < a.count[g]; i++)
        free_sprite(a.pages[a.first[g] + i]);
    a.loaded[g] = false;
}

void mark(const Atlas &a, bool *set, int aid)
{
    if (aid >= 0 && aid < a.anim_count)
        set[a.anim_group[aid]] = true;
}

void bind(Assets &as)
{
    g_p1 = {as.devil_p1, DEVIL_P1_ATLAS_PAGES, DEVIL_P1_GROUP_COUNT_N, DEVIL_P1_GROUP_FIRST, DEVIL_P1_GROUP_COUNT,
            DEVIL_P1_ANIM_GROUP, DEVIL_P1_ANIM_COUNT, "assets/devil_p1_atlas_%d.qoi", {}};
    g_p3 = {as.devil_p3, DEVIL_P3_ATLAS_PAGES, DEVIL_P3_GROUP_COUNT_N, DEVIL_P3_GROUP_FIRST, DEVIL_P3_GROUP_COUNT,
            DEVIL_P3_ANIM_GROUP, DEVIL_P3_ANIM_COUNT, "assets/devil_p3_atlas_%d.qoi", {}};
    g_bg1 = {as.devil_bg, DEVIL_BG_ATLAS_PAGES, 1, BG1_FIRST, BG1_COUNT, nullptr, 0, "assets/devil_bg_atlas_%d.qoi", {}};
    g_bg2 = {as.devil_bg2, DEVIL_BG2_ATLAS_PAGES, 2, DEVIL_BG2_GROUP_FIRST, DEVIL_BG2_GROUP_COUNT, nullptr, 0,
             "assets/devil_bg2_atlas_%d.qoi", {}};
}

// Grupos de lo que render_devil.cpp dibuja este cuadro.
void needed(const GameState &state, bool *n1, bool *n3)
{
    const DevilState &d = state.devil;
    mark(g_p1, n1, DEVIL_MUGSHOT_P1); // retratos de la pantalla final
    if (!d.underground && d.boss_state == 7)
    {
        mark(g_p3, n3, DEVIL_P3_HEAD_BODY); // la cabeza gigante sube por la cueva
        mark(g_p3, n3, d.p3_head_anim);
    }
    if (!d.underground)
    {
        mark(g_p1, n1, DEVIL_P1_IDLE); // grupo comun: diablillos, llamas, humo
        mark(g_p1, n1, d.body_anim);
        if (d.trident_parts_on)
            mark(g_p1, n1, DEVIL_P1_TRIDENT_BODY);
        if (d.boss_state == 6)
            mark(g_p1, n1, DEVIL_P1_DEATH_JUMP);
        if (d.arm_state != 0)
            mark(g_p1, n1, d.arm_anim);
        if (d.spider_active)
            mark(g_p1, n1, d.spider_anim);
        if (d.dragon_state != 0)
            mark(g_p1, n1, DEVIL_P1_DRAGON_ATK);
        if (d.hole_open || d.boss_state == 7)
            mark(g_p1, n1, DEVIL_P1_HOLE_FRONT);
        return;
    }
    mark(g_p3, n3, DEVIL_P3_HEAD_BODY); // grupo comun: cuello, plataformas, proyectiles
    mark(g_p3, n3, d.p3_head_anim);
    if (d.p3_head_anim == DEVIL_P3_HEAD_CRY)
        mark(g_p3, n3, DEVIL_P3_HEAD_TEARS_LYR);
    for (int i = 0; i < MAX_DEVIL_HANDS; i++)
    {
        const DevilHand &h = d.hands[i];
        if (h.state_id != 0 && h.state_id != 5)
        {
            mark(g_p3, n3, h.demon_anim);
            mark(g_p3, n3, h.hand_anim);
        }
    }
}

void step_atlas(SDL_Renderer *r, Atlas &a, const bool *need, const bool *want)
{
    for (int g = 0; g < a.ngroups; g++)
        if (need[g] && !a.loaded[g])
            load_group_sync(r, a, g);
    for (int g = 0; g < a.ngroups; g++)
        if (!need[g] && !want[g] && (a.loaded[g] || group_has_tex(a, g)))
            free_group(a, g);
    if (g_s.atlas == &a && g_s.group >= 0 && !need[g_s.group] && !want[g_s.group])
        stream_stop();
}

bool start_wanted(Atlas &a, const bool *want)
{
    for (int g = 0; g < a.ngroups; g++)
        if (want[g] && !a.loaded[g])
        {
            stream_start(a, g);
            return true;
        }
    return false;
}
} // namespace

void devil_assets_reset(Assets &as)
{
    stream_stop();
    bind(as);
    for (int i = 0; i < DEVIL_P1_ATLAS_PAGES; i++)
        free_sprite(as.devil_p1[i]);
    for (int i = 0; i < DEVIL_P3_ATLAS_PAGES; i++)
        free_sprite(as.devil_p3[i]);
    for (int i = 0; i < DEVIL_BG_ATLAS_PAGES; i++)
        free_sprite(as.devil_bg[i]);
    for (int i = 0; i < DEVIL_BG2_ATLAS_PAGES; i++)
        free_sprite(as.devil_bg2[i]);
}

void devil_assets_initial(SDL_Renderer *r, Assets &as)
{
    devil_assets_reset(as);
    // Lo que se ve al empezar: sala del trono, comun, intro y retratos.
    load_group_sync(r, g_bg1, 0);
    load_group_sync(r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_P1_IDLE]);
    load_group_sync(r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_P1_INTRO]);
    load_group_sync(r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_MUGSHOT_P1]);
}

void devil_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    if (state.level_id != LEVEL_DEVIL)
        return;
    g_p1.pages = as.devil_p1;
    g_p3.pages = as.devil_p3;
    g_bg1.pages = as.devil_bg;
    g_bg2.pages = as.devil_bg2;
    bool n1[16] = {}, w1[16] = {}, n3[16] = {}, w3[16] = {};
    needed(state, n1, n3);
    DevilUpcoming up;
    if (devil_upcoming(&state, &up))
    {
        for (int i = 0; i < up.n1; i++)
            mark(g_p1, w1, up.p1[i]);
        for (int i = 0; i < up.n3; i++)
            mark(g_p3, w3, up.p3[i]);
        if (up.n3 > 0)
            mark(g_p3, w3, DEVIL_P3_HEAD_BODY); // grupo comun de la cabeza
    }
    // Fondos (ver DevilTransView en core/src/levels/devil/transition.rs)
    const DevilState &d = state.devil;
    DevilTransView tv = {};
    devil_transition_view(&state, &tv);
    bool nb1[1] = {tv.phase1_on && !d.underground}, wb1[1] = {false};
    bool nb2[2] = {tv.p2_alpha > 0.0f, tv.phase1_on && (d.boss_state == 7 || d.underground)};
    bool wb2[2] = {d.boss_state == 7, d.boss_state == 6};
    step_atlas(r, g_bg1, nb1, wb1);
    step_atlas(r, g_bg2, nb2, wb2);
    step_atlas(r, g_p1, n1, w1);
    step_atlas(r, g_p3, n3, w3);
    if (g_s.group < 0 && !start_wanted(g_bg2, wb2) && !start_wanted(g_p1, w1))
        start_wanted(g_p3, w3);
    stream_pump(r);
}
