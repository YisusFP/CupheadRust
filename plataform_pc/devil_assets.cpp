// Carga por partes de la cabeza gigante de The Devil (fases 2, 3 y 4).
// Las paginas de devil_p3_atlas estan agrupadas por fase (tools/repack_devil_atlas.py): solo se
// mantiene en memoria lo que se ve o lo que se va a ver pronto, en lugar de las 46 paginas a la vez.
// Un hilo decodifica los PNG (como mucho 2 por delante) y se sube una pagina por cuadro.
#include "assets.h"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#include <stb_image.h>

namespace
{
const int NG = DEVIL_P3_GROUP_COUNT_N;
const int MAX_GROUP_PAGES = 24;
const int LOOKAHEAD = 2;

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
    int group = -1, first = 0, count = 0;
    Slot slots[MAX_GROUP_PAGES];
};

Stream g_s;
bool g_loaded[NG] = {};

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
        if (sl.px)
            stbi_image_free(sl.px);
        sl.px = nullptr;
        sl.ready.store(false);
    }
    g_s.group = -1;
    g_s.count = 0;
    g_s.uploaded.store(0);
}

void stream_start(int g)
{
    stream_stop();
    g_s.group = g;
    g_s.first = DEVIL_P3_GROUP_FIRST[g];
    g_s.count = DEVIL_P3_GROUP_COUNT[g] < MAX_GROUP_PAGES ? DEVIL_P3_GROUP_COUNT[g] : MAX_GROUP_PAGES;
    const int first = g_s.first, count = g_s.count;
    g_s.th = std::thread([first, count]() {
        char path[64];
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
            std::snprintf(path, sizeof(path), "assets/devil_p3_atlas_%d.png", first + i);
            int w = 0, h = 0, ch = 0;
            unsigned char *px = stbi_load(path, &w, &h, &ch, 4);
            if (!px)
                std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, stbi_failure_reason());
            g_s.slots[i].px = px;
            g_s.slots[i].w = w;
            g_s.slots[i].h = h;
            g_s.slots[i].ready.store(true, std::memory_order_release);
        }
    });
}

// Sube como mucho una pagina por cuadro para no trabar la imagen.
void stream_pump(SDL_Renderer *r, Assets &a)
{
    if (g_s.group < 0)
        return;
    const int i = g_s.uploaded.load();
    if (i < g_s.count && g_s.slots[i].ready.load(std::memory_order_acquire))
    {
        Slot &sl = g_s.slots[i];
        Sprite &dst = a.devil_p3[g_s.first + i];
        if (!dst.tex && sl.px)
            dst = sprite_from_rgba(r, sl.px, sl.w, sl.h);
        else if (sl.px)
            stbi_image_free(sl.px);
        sl.px = nullptr;
        g_s.uploaded.store(i + 1);
    }
    if (g_s.uploaded.load() >= g_s.count)
    {
        g_loaded[g_s.group] = true;
        stream_stop();
    }
}

// Si algo que ya se esta viendo no termino de cargar, se carga de golpe (mejor un tiron que un hueco).
void load_group_sync(SDL_Renderer *r, Assets &a, int g)
{
    if (g_s.group == g)
        stream_stop();
    char path[64];
    for (int i = 0; i < DEVIL_P3_GROUP_COUNT[g]; i++)
    {
        const int p = DEVIL_P3_GROUP_FIRST[g] + i;
        if (!a.devil_p3[p].tex)
        {
            std::snprintf(path, sizeof(path), "assets/devil_p3_atlas_%d.png", p);
            a.devil_p3[p] = load_sprite(r, path);
        }
    }
    g_loaded[g] = true;
}

void free_group(Assets &a, int g)
{
    if (g_s.group == g)
        stream_stop();
    for (int i = 0; i < DEVIL_P3_GROUP_COUNT[g]; i++)
        free_sprite(a.devil_p3[DEVIL_P3_GROUP_FIRST[g] + i]);
    g_loaded[g] = false;
}

bool group_has_tex(const Assets &a, int g)
{
    for (int i = 0; i < DEVIL_P3_GROUP_COUNT[g]; i++)
        if (a.devil_p3[DEVIL_P3_GROUP_FIRST[g] + i].tex)
            return true;
    return false;
}

void mark_anim(bool *set, int aid)
{
    if (aid >= 0 && aid < DEVIL_P3_ANIM_COUNT)
        set[DEVIL_P3_ANIM_GROUP[aid]] = true;
}
} // namespace

void devil_assets_reset(Assets &a)
{
    stream_stop();
    for (int g = 0; g < NG; g++)
        g_loaded[g] = false;
    for (int i = 0; i < DEVIL_P3_ATLAS_PAGES; i++)
        free_sprite(a.devil_p3[i]);
}

void devil_assets_step(SDL_Renderer *r, Assets &a, const GameState &state)
{
    if (state.level_id != LEVEL_DEVIL)
        return;
    const DevilState &d = state.devil;
    const int bs = d.boss_state;
    bool need[NG] = {};
    bool want[NG] = {};

    // Lo que se dibuja este cuadro (render_devil.cpp, mundo subterraneo)
    if (d.underground)
    {
        need[0] = true;
        mark_anim(need, d.p3_head_anim);
        if (d.p3_head_anim == DEVIL_P3_HEAD_CRY)
            mark_anim(need, DEVIL_P3_HEAD_TEARS_LYR);
        for (int i = 0; i < MAX_DEVIL_HANDS; i++)
        {
            const DevilHand &h = d.hands[i];
            if (h.state_id != 0 && h.state_id != 5)
            {
                mark_anim(need, h.demon_anim);
                mark_anim(need, h.hand_anim);
            }
        }
    }
    // Lo que viene despues (se carga en segundo plano)
    if (bs >= 6 && bs <= 7)
    {
        want[0] = true;
        want[1] = true; // intro de la cabeza
    }
    if (d.underground && bs <= 8)
        want[2] = true; // cabeza de la fase 2 (bombas y calaveras)
    if (bs == 8)
        want[3] = true; // transicion A, chica
    if (bs == 9)
    {
        want[4] = true; // muecas y manos: se cargan durante la transicion A
        want[5] = true; // transicion B, chica
    }
    if (bs == 10)
        want[6] = true; // llanto y muerte: se cargan durante la transicion B

    for (int g = 0; g < NG; g++)
    {
        if (need[g] && !g_loaded[g])
            load_group_sync(r, a, g);
    }
    for (int g = 0; g < NG; g++)
    {
        if (!need[g] && !want[g] && (g_loaded[g] || group_has_tex(a, g)))
            free_group(a, g);
    }
    if (g_s.group >= 0 && !need[g_s.group] && !want[g_s.group])
        stream_stop();
    if (g_s.group < 0)
    {
        for (int g = 0; g < NG; g++)
        {
            if (want[g] && !g_loaded[g])
            {
                stream_start(g);
                break;
            }
        }
    }
    stream_pump(r, a);
}
