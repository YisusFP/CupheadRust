// El jugador dorado del Super Art II (mat_gold_no_black). SDL no puede sacar la luz de un color al dibujar, y otra copia
// de las hojas del jugador (player_body) serian 48 MB de video: aqui se guarda luz y alfa en memoria normal (24 MB, solo con
// ese super equipado) y se sube a una textura chica el cuadro que toca, unas 24 veces por segundo.
#include "gold_player.h"
#include "plane_mugman.h"
#include "render_player_body.h"
#include "render_supers.h"
#include "stb_image.h"
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <thread>
#include <vector>

namespace
{
constexpr int SHEETS = PLAYER_BODY_MAX_PAGES, SIDE = 512;
struct Sheet
{
    int w = 0, h = 0;
    std::vector<uint16_t> px; // luz | alfa << 8
    std::atomic<bool> ready{false};
};
Sheet g_sheet[SHEETS];
std::thread g_reader;
std::atomic<bool> g_stop{false};
bool g_on = false, g_mugman = false;
SDL_Texture *g_tex = nullptr;
SDL_Rect g_shown = {};
int g_page = -2;

void read_sheets(bool mugman)
{
    const float *k = SUPER_GOLD.m[0]; // el rojo de la base es 1: es la luz
    for (int i = 0; i < PLAYER_BODY_PAGES[mugman] && !g_stop.load(); ++i)
    {
        char path[64];
        std::snprintf(path, sizeof(path), "assets/player_body_%s_%d.png", mugman ? "mm" : "ch", i);
        Sheet &s = g_sheet[i];
        unsigned char *rgba = stbi_load(path, &s.w, &s.h, nullptr, 4);
        if (!rgba)
            continue;
        s.px.resize((size_t)s.w * s.h);
        for (size_t p = 0; p < s.px.size(); ++p)
        {
            const unsigned char *c = rgba + p * 4;
            const float light = k[0] * c[0] + k[1] * c[1] + k[2] * c[2] + k[3];
            s.px[p] = (uint16_t)((light <= 0.0f ? 0 : light >= 255.0f ? 255 : (int)(light + 0.5f)) | c[3] << 8);
        }
        stbi_image_free(rgba);
        s.ready.store(true, std::memory_order_release);
    }
}

void drop()
{
    g_stop.store(true);
    if (g_reader.joinable())
        g_reader.join();
    g_stop.store(false);
    for (Sheet &s : g_sheet)
    {
        s.ready.store(false);
        s.px = {};
    }
    if (g_tex)
        SDL_DestroyTexture(g_tex);
    g_tex = nullptr;
    g_page = -2;
}

SDL_Texture *gold_frame(SDL_Renderer *r, int at, SDL_Rect &src)
{
    if (at < 0 || at >= SHEETS || !g_sheet[at].ready.load(std::memory_order_acquire) || src.w + 2 > SIDE || src.h + 2 > SIDE)
        return nullptr;
    if (!g_tex)
    {
        g_tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SIDE, SIDE);
        if (!g_tex)
            return nullptr;
        SDL_SetTextureBlendMode(g_tex, SDL_BLENDMODE_BLEND);
    }
    if (at != g_page || src.x != g_shown.x || src.y != g_shown.y || src.w != g_shown.w || src.h != g_shown.h)
    {
        // Con un margen limpio: el filtro no debe ver el cuadro anterior.
        static std::vector<uint32_t> out;
        const Sheet &s = g_sheet[at];
        const int w = src.w + 2, h = src.h + 2;
        out.assign((size_t)w * h, 0u);
        const float g = SUPER_GOLD.m[1][0] / SUPER_GOLD.m[0][0], b = SUPER_GOLD.m[2][0] / SUPER_GOLD.m[0][0];
        for (int y = 0; y < src.h && src.y + y < s.h; ++y)
            for (int x = 0; x < src.w && src.x + x < s.w; ++x)
            {
                const uint16_t v = s.px[(size_t)(src.y + y) * s.w + src.x + x];
                const unsigned light = v & 255u;
                out[(size_t)(y + 1) * w + x + 1] = (uint32_t)(v >> 8) << 24 | light << 16 |
                                                   (uint32_t)(light * g + 0.5f) << 8 | (uint32_t)(light * b + 0.5f);
            }
        const SDL_Rect all = {0, 0, w, h};
        SDL_UpdateTexture(g_tex, &all, out.data(), w * 4);
        g_page = at;
        g_shown = src;
    }
    src.x = src.y = 1;
    return g_tex;
}
} // namespace

void supers_enter_level(SDL_Renderer *r, const GameState &state, bool on_foot, bool mugman)
{
    SuperArtsView v;
    game_super_arts_view(&state, &v);
    supers_prepare(r, on_foot ? v.equipped : 0, mugman);
    // Solo se quedan en video las hojas del jugador que toca: a pie o en avion.
    if (on_foot)
    {
        plane_mugman_free();
        player_body_load(r);
    }
    else
    {
        player_body_free();
        plane_mugman_load(r);
    }
    const bool gold = on_foot && v.equipped == SUPER_INVINCIBLE;
    if (gold == g_on && (!gold || mugman == g_mugman))
        return;
    drop();
    g_on = gold;
    g_mugman = mugman;
    g_gold_frame = gold ? gold_frame : nullptr;
    if (gold)
        g_reader = std::thread(read_sheets, mugman);
}

void supers_shutdown() { drop(); }
