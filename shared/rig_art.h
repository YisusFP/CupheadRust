#pragma once
#include "render.h"
#include <cstdio>
#include <vector>

// Titeres de un `.charte` (core/src/rig/): el core coloca cada pieza y aqui solo se pinta. Los usa render_custom.cpp, y
// un jefe escrito a mano puede usarlos con `Puppets` en lugar de una tabla de piezas y desplazamientos:
//
//     static rig_art::Puppets robot;                      // robot.open(r, "assets/robot.charte") al cargar
//     robot.draw(r, robot_rigs::cuerpo, robot_rigs::cuerpo_clip::andar, t, v.root_x, v.root_y);
//
// Los nombres salen de `python tools/charte.py header carpeta`.
namespace rig_art
{
// Pinta los que estan en [from, to) de z. `list` ya viene de atras hacia delante.
inline void paint(SDL_Renderer *r, const std::vector<SDL_Texture *> &pages, const SpriteDraw *list, int n,
                  int from = -32768, int to = 32768)
{
    static std::vector<SDL_Vertex> verts;
    static std::vector<int> index;
    // Los seguidos de la misma pagina van en una sola llamada.
    const auto flush = [&](SDL_Texture *tex, SDL_BlendMode blend) {
        if (tex && !index.empty())
        {
            SDL_BlendMode was;
            SDL_GetTextureBlendMode(tex, &was);
            SDL_SetTextureBlendMode(tex, blend);
            SDL_RenderGeometry(r, tex, verts.data(), int(verts.size()), index.data(), int(index.size()));
            SDL_SetTextureBlendMode(tex, was);
        }
        verts.clear();
        index.clear();
    };
    SDL_Texture *tex = nullptr;
    SDL_BlendMode blend = SDL_BLENDMODE_BLEND;
    float tw = 1, th = 1;
    const auto add = [&](const SpriteDraw &d, SDL_Texture *t, SDL_BlendMode b, SDL_Color c) {
        if (t != tex || b != blend)
        {
            flush(tex, blend);
            tex = t, blend = b;
            int w = 1, h = 1;
            SDL_QueryTexture(t, nullptr, nullptr, &w, &h);
            tw = float(w), th = float(h);
        }
        const float u0 = d.src[0] / tw, v0 = d.src[1] / th, u1 = (d.src[0] + d.src[2]) / tw, v1 = (d.src[1] + d.src[3]) / th;
        const SDL_FPoint uv[4] = {{u0, v0}, {u1, v0}, {u1, v1}, {u0, v1}};
        const int base = int(verts.size());
        for (int k = 0; k < 4; ++k)
            verts.push_back({{to_screen_fx(d.quad[2 * k]), to_screen_fy(d.quad[2 * k + 1])}, c, uv[k]});
        for (int k : {0, 1, 2, 0, 2, 3}) index.push_back(base + k);
    };
    for (int i = 0; i < n; ++i)
    {
        const SpriteDraw &d = list[i];
        if (d.z < from || d.z >= to || d.page >= pages.size() || !pages[d.page]) continue;
        float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
        for (int k = 0; k < 4; ++k)
        {
            const float x = to_screen_fx(d.quad[2 * k]), y = to_screen_fy(d.quad[2 * k + 1]);
            x0 = SDL_min(x0, x), x1 = SDL_max(x1, x), y0 = SDL_min(y0, y), y1 = SDL_max(y1, y);
        }
        if (x1 < 0 || x0 > 1280 || y1 < 0 || y0 > 720) continue;
        add(d, pages[d.page], d.additive ? SDL_BLENDMODE_ADD : SDL_BLENDMODE_BLEND, {255, 255, 255, d.alpha});
        // `HitFlash`: el mismo tinte azulado de draw_hit_flash
        if (d.flash) add(d, pages[d.page], SDL_BLENDMODE_ADD, {125, 208, 255, Uint8(d.alpha * 160 / 255)});
    }
    flush(tex, blend);
}

inline void free_pages(std::vector<SDL_Texture *> &pages)
{
    for (SDL_Texture *t : pages)
        if (t) SDL_DestroyTexture(t);
    pages.clear();
}

// Sube las imagenes de un archivo ya revisado (render_custom.cpp).
bool upload_pages(SDL_Renderer *r, const std::vector<uint8_t> &file, std::vector<SDL_Texture *> &pages);

// Un archivo de titeres con sus texturas, para un jefe escrito a mano.
struct Puppets
{
    std::vector<uint8_t> file;
    std::vector<SDL_Texture *> pages;

    bool open(SDL_Renderer *r, const char *path)
    {
        close();
        if (FILE *f = std::fopen(path, "rb"))
        {
            uint8_t part[4096];
            for (size_t n; (n = std::fread(part, 1, sizeof part, f)) > 0;) file.insert(file.end(), part, part + n);
            std::fclose(f);
        }
        const int bad = rig_check(file.data(), file.size());
        if (bad) std::fprintf(stderr, "%s: no es un arte valido (%d)\n", path, bad);
        if (!bad && upload_pages(r, file, pages)) return true;
        close();
        return false;
    }

    void close()
    {
        free_pages(pages);
        file.clear();
    }

    void draw(SDL_Renderer *r, uint16_t rig, uint16_t clip, float t, float x, float y, bool flash = false, float deg = 0,
              float sx = 1, float sy = 1) const
    {
        SpriteDraw list[128];
        const int n = rig_draw(file.data(), file.size(), rig, clip, t, x, y, deg, sx, sy, flash, list, 128);
        paint(r, pages, list, n);
    }
};
}
