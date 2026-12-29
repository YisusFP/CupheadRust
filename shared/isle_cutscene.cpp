#include "isle_cutscene.h"
#include "lang.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
constexpr float FPS = 24.0f;
constexpr uint16_t NOTHING = 0xFFFF;
constexpr int HEAD = 16;

struct Head
{
    char magic[4];
    uint16_t pages, cells, shots, layers, keys, arrow;
};
static_assert(sizeof(Head) == HEAD && sizeof(IsleCutCell) == 16 && sizeof(IsleCutShot) == 8 && sizeof(IsleCutLayer) == 12
                  && sizeof(IsleCutKey) == 12,
              "las tablas se leen tal cual");

// GenericCutscene.main_cr: 1.25 s hasta la flecha; con specialCase (isla 2), 2.25 en el cuarto plano.
float arrow_wait(const IsleCutsceneAssets &a, int shot)
{
    return a.world == 2 && shot == 3 ? 2.25f : 1.25f;
}

const IsleCutKey &key_at(const IsleCutsceneAssets &a, const IsleCutLayer &l, int tick)
{
    if (tick >= l.total)
        tick = l.lead + (tick - l.lead) % (l.total - l.lead);
    const IsleCutKey *first = a.keys + l.key;
    int lo = 0, hi = l.keys - 1;
    while (lo < hi)
    {
        const int mid = (lo + hi + 1) / 2;
        if (first[mid].at <= tick)
            lo = mid;
        else
            hi = mid - 1;
    }
    return first[lo];
}

void page_path(char *out, size_t size, int world, int page)
{
    std::snprintf(out, size, "assets/isle_cut_w%d_atlas_%d.png", world, page);
}

void draw_cell(SDL_Renderer *r, const IsleCutsceneAssets &a, uint16_t cell, float x, float y, Uint8 alpha)
{
    const IsleCutCell &c = a.cells[cell];
    SDL_Texture *tex = a.pages[c.page].tex;
    if (!tex)
        return;
#ifdef __PSP__
    // Un pixel de la consola son 8/3 unidades: a medio pixel el filtro mezcla dos texeles y se ve borroso.
    x = std::floor(x * 0.375f + 0.5f) / 0.375f;
    y = std::floor(y * 0.375f + 0.5f) / 0.375f;
#endif
    const SDL_Rect src = {c.x, c.y, c.w, c.h};
    const SDL_FRect dst = {x, y, (float)c.w, (float)c.h};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureAlphaMod(tex, 255);
}

// La frase del plano en el idioma activo, o nullptr en ingles (esa ya viene dibujada).
const char *phrase(const IsleCutsceneAssets &a, int shot)
{
    const int language = lang_current();
    if (language < 1 || language > 2)
        return nullptr;
    const char *p = a.text;
    for (int i = (language - 1) * a.shot_count + shot; i > 0; --i)
        p += std::strlen(p) + 1;
    return p;
}
} // namespace

bool isle_cutscene_load(SDL_Renderer *r, IsleCutsceneAssets &a, uint8_t world)
{
    if (a.file && a.world == world)
        return true;
    isle_cutscene_free(a);
    char path[48];
    std::snprintf(path, sizeof(path), "assets/isle_cut_w%d.bin", (int)world);
    std::FILE *f = std::fopen(path, "rb");
    if (!f)
        return false;
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    char *data = size > HEAD ? static_cast<char *>(std::malloc((size_t)size)) : nullptr;
    const bool read = data && std::fread(data, 1, (size_t)size, f) == (size_t)size;
    std::fclose(f);
    Head h = {};
    if (read)
        std::memcpy(&h, data, sizeof(h));
    const long text = HEAD + h.cells * (long)sizeof(IsleCutCell) + h.shots * (long)sizeof(IsleCutShot)
                    + h.layers * (long)sizeof(IsleCutLayer) + h.keys * (long)sizeof(IsleCutKey);
    int phrases = 0;
    for (long i = text; read && i < size; ++i)
        phrases += data[i] == 0;
    if (!read || std::memcmp(h.magic, "ICT1", 4) || !h.shots || h.pages > ISLE_CUT_PAGES || phrases != h.shots * 2)
    {
        std::free(data);
        return false;
    }
    a.file = data;
    a.cells = reinterpret_cast<const IsleCutCell *>(data + HEAD);
    a.shots = reinterpret_cast<const IsleCutShot *>(a.cells + h.cells);
    a.layers = reinterpret_cast<const IsleCutLayer *>(a.shots + h.shots);
    a.keys = reinterpret_cast<const IsleCutKey *>(a.layers + h.layers);
    a.text = data + text;
    a.page_count = h.pages;
    a.shot_count = h.shots;
    a.arrow = h.arrow;
    a.world = world;
    bmf_load(r, a.fonts, BMF_HENRIETTE);
#ifdef __PSP__
    for (int i = 0; i < a.page_count; ++i) // solo las apunta: se leen con warm_page y queue_page
    {
        page_path(path, sizeof(path), world, i);
        a.pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
#else
    // Los dos primeros planos, tras el reloj de arena. Los demas llegan mientras se ven (isle_cutscene_stream).
    for (int shot = 0; shot < std::min(2, a.shot_count); ++shot)
    {
        uint8_t need[ISLE_CUT_PAGES];
        const int n = isle_cutscene_shot_pages(a, shot, need);
        for (int i = 0; i < n; ++i)
        {
            if (a.pages[need[i]].tex)
                continue;
            page_path(path, sizeof(path), world, need[i]);
            a.pages[need[i]] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
        }
    }
#endif
    return true;
}

void isle_cutscene_free(IsleCutsceneAssets &a)
{
    if (!a.file)
        return;
    for (Sprite &page : a.pages)
        free_sprite(page);
    bmf_free_all(a.fonts);
    std::free(a.file);
    a = {};
}

int isle_cutscene_shot_pages(const IsleCutsceneAssets &a, int shot, uint8_t out[ISLE_CUT_PAGES])
{
    uint16_t first[ISLE_CUT_PAGES];
    std::memset(first, 0xFF, sizeof(first));
    const IsleCutShot &s = a.shots[shot];
    for (int i = s.layer; i < s.layer + s.layers; ++i)
        for (int k = a.layers[i].key; k < a.layers[i].key + a.layers[i].keys; ++k)
            if (a.keys[k].cell != NOTHING)
            {
                uint16_t &at = first[a.cells[a.keys[k].cell].page];
                at = std::min(at, a.keys[k].at);
            }
    first[a.cells[a.arrow].page] = 0; // la flecha sale en todos
    int n = 0;
    for (int page = 0; page < a.page_count; ++page)
    {
        if (first[page] == 0xFFFF)
            continue;
        int at = n++;
        for (; at > 0 && first[out[at - 1]] > first[page]; --at)
            out[at] = out[at - 1];
        out[at] = (uint8_t)page;
    }
    return n;
}

void isle_cutscene_stream(SDL_Renderer *r, IsleCutsceneAssets &a, const IsleCutsceneState &s)
{
    if (!a.file)
        return;
    uint8_t need[ISLE_CUT_PAGES];
    bool keep[ISLE_CUT_PAGES] = {};
    bool loaded = false;
    for (int shot = s.shot; shot < a.shot_count; ++shot)
    {
        const int n = isle_cutscene_shot_pages(a, shot, need);
        for (int i = 0; i < n; ++i)
        {
            keep[need[i]] = true;
            // Del plano que se ve, todo lo que falte; del siguiente, una por cuadro.
            if (a.pages[need[i]].tex || (shot != s.shot && (loaded || shot > s.shot + 1)))
                continue;
            char path[48];
            page_path(path, sizeof(path), a.world, need[i]);
            a.pages[need[i]] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
            loaded = true;
        }
    }
    for (int page = 0; page < a.page_count; ++page)
        if (!keep[page])
            free_sprite(a.pages[page]);
}

void isle_cutscene_init(IsleCutsceneState &s)
{
    s = {};
    s.wait_t = 0.25f + 1.25f;
    s.swap_t = -1.0f;
}

bool isle_cutscene_update(IsleCutsceneState &s, AudioEngine &audio, const SoundBank &bank, const IsleCutsceneAssets &a,
                          bool any_btn_pressed, bool pause_pressed, float dt)
{
    if (s.done)
        return true;
    s.total_t += dt;
    s.shot_t += dt;

    // anim_cutscene_generic_N: el plano nuevo se enciende un cuadro despues del Continue.
    if (s.swap_t >= 0.0f && (s.swap_t -= dt) < 0.0f)
    {
        ++s.shot;
        s.shot_t = 0.0f;
    }

    // skip_cr: la pausa salta la escena a partir del primer segundo.
    if (pause_pressed && s.total_t >= 1.0f)
    {
        s.done = true;
        return true;
    }

    if (s.arrow_on)
    {
        s.arrow = std::min(1.0f, s.arrow + dt / 0.25f);
        if (any_btn_pressed && !pause_pressed)
        {
            audio_play_sfx(audio, bank.sfx_menu_select, 0.55f); // ui_confirm_generic
            s.arrow_on = false;
            s.arrow = 0.0f;
            if (s.shot + 1 < a.shot_count)
            {
                s.swap_t = 1.0f / FPS;
                s.wait_t = arrow_wait(a, s.shot + 1);
            }
            else
            {
                s.closing = true;
                s.wait_t = 1.0f;
            }
        }
        return false;
    }

    s.wait_t -= dt;
    if (s.wait_t <= 0.0f)
    {
        if (s.closing)
            s.done = true;
        else
            s.arrow_on = true;
    }
    return s.done;
}

void isle_cutscene_render(SDL_Renderer *r, const IsleCutsceneState &s, const IsleCutsceneAssets &a)
{
    if (!a.file)
    {
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
        SDL_RenderClear(r);
        return;
    }
    const IsleCutShot &shot = a.shots[s.shot];
    const Uint8 bar = (Uint8)shot.bar;
    SDL_SetRenderDrawColor(r, bar, bar, bar, 255);
    SDL_RenderClear(r);

    const char *text = phrase(a, s.shot);
    const int tick = (int)(s.shot_t * FPS + 0.01f);
    for (int i = shot.layer; i < shot.layer + shot.layers; ++i)
    {
        const IsleCutLayer &l = a.layers[i];
        if (l.words && text)
            continue;
        const IsleCutKey &k = key_at(a, l, tick);
        if (k.cell != NOTHING)
            draw_cell(r, a, k.cell, (float)(a.cells[k.cell].left + k.dx), (float)(a.cells[k.cell].top + k.dy), (Uint8)k.alpha);
    }

    // Canvas/Translation: una banda lisa sobre el letrero en ingles y la frase traducida (CupheadHenriette, 38).
    if (text)
    {
        const SDL_FRect band = {0.0f, 601.8f, 1280.0f, 118.2f};
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(r, 5, 5, 5, 255);
        SDL_RenderFillRectF(r, &band);
        if (tick >= shot.text)
            bmf_draw_text_wrapped(r, a.fonts, BMF_HENRIETTE, text, 641.8f, 650.8f, 38.0f, 1238.0f,
                                  SDL_Color{255, 255, 255, 255}, true, 1.0f);
    }

    // Canvas/Arrow: su RectTransform la centra en (1240.8, 680.6), o en (1225.8, 680.6) en la isla 3.
    if (s.arrow > 0.01f)
    {
        // speech_bubble_anim_arrow: de 0 a -10 y de vuelta en un tercio de segundo.
        const float u = std::fmod(s.total_t, 1.0f / 3.0f) * 3.0f;
        const float sway = -10.0f * (0.5f - 0.5f * std::cos(u * 6.2831853f));
        draw_cell(r, a, a.arrow, (a.world == 3 ? 1205.8f : 1220.8f) + sway, 664.1f, (Uint8)(s.arrow * 255.0f + 0.5f));
    }
}
