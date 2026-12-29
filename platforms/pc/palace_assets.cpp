// Hojas de cada nivel del palacio del Rey Dado: assets/dice_<nombre>_atlas_N.qoi (Assets::isle2) y _bg_atlas_N.qoi
// (Assets::isle2_bg), de 0 en adelante. Si no hay ninguna, el nivel se dibuja con cajas. Al pasar de un nivel a otro solo
// se cambian estas: las de Cuphead, el HUD, las tarjetas y las explosiones se quedan.
#include "palace.h"
#include "qoi_codec.h"
#include <cstdio>
#include <cstdlib>

namespace
{
constexpr int PAGES = 64;
static_assert(sizeof(Assets::isle2) == PAGES * sizeof(Sprite) && sizeof(Assets::isle2_bg) == PAGES * sizeof(Sprite),
              "Assets::isle2 cambio de tamano");

int load_sheets(SDL_Renderer *r, Sprite (&pages)[PAGES], const char *name, const char *suffix)
{
    int n = 0;
    for (; n < PAGES; ++n)
    {
        char path[80];
        std::snprintf(path, sizeof path, "assets/dice_%s%s_%d.qoi", name, suffix, n);
        std::FILE *file = std::fopen(path, "rb");
        if (!file) break;
        std::fclose(file);
        int w = 0, h = 0;
        unsigned char *px = qoi::load(path, &w, &h);
        SDL_Surface *s = px ? SDL_CreateRGBSurfaceFrom(px, w, h, 32, w * 4, 0xFF, 0xFF00, 0xFF0000, 0xFF000000) : nullptr;
        SDL_Texture *tex = s ? SDL_CreateTextureFromSurface(r, s) : nullptr;
        if (s) SDL_FreeSurface(s);
        std::free(px);
        if (tex) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
        else std::fprintf(stderr, "No se pudo cargar %s\n", path);
        pages[n] = {tex, tex ? w : 0, tex ? h : 0};
        if (g_load_progress_cb) g_load_progress_cb();
    }
    return n;
}
}

void palace_assets_load(SDL_Renderer *r, Assets &assets, uint8_t level)
{
    palace_assets_free(assets);
    if (level_is_palace_plane(level)) plane_sheets_load(r, assets);
    const char *name = PALACE_NAMES[level - LEVEL_KING_DICE];
    if (level == LEVEL_KING_DICE) dice_rey_sheets_load(r, assets); // por grupos (dice_rey_assets.cpp)
    else load_sheets(r, assets.isle2, name, "_atlas");
    load_sheets(r, assets.isle2_bg, name, "_bg_atlas");
}

void palace_assets_free(Assets &assets)
{
    dice_rey_sheets_stop();
    for (Sprite &page : assets.isle2) free_sprite(page);
    for (Sprite &page : assets.isle2_bg) free_sprite(page);
    plane_sheets_free(assets);
}
