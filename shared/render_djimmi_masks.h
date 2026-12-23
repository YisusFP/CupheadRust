#pragma once
#include "render_isle2.h"
#include "djimmi_atlas.h"
#include <vector>

// Lo que en Unity hacen las mascaras de stencil de Djimmi: el espacio que se ve por el hueco del sarcofago y de los
// rayos (BGs/SPACE_BG_1..3 con mat_stencil), y el borde del sarcofago tras el que se esconden el goop y las momias.
namespace genie
{
using namespace djimmi_art;
using isle2::Art;
constexpr float FRAME = 1.f / 24;
constexpr float DEG = 57.295780f;

inline void blend(const Art &a, int clip, float alpha)
{
    const float k = std::max(0.f, std::min(1.f, alpha));
    if (SDL_Texture *tex = a.pages[a.frame(clip, 0, false).page].tex) SDL_SetTextureAlphaMod(tex, Uint8(255 * k));
}

// Como Art::at, con opacidad.
inline void faded(const Art &a, int clip, float x, float y, float alpha, float t = -1, float sx = 1, float angle = 0)
{
    if (alpha <= 0) return;
    blend(a, clip, alpha);
    a.at(clip, x, y, sx, t, false, angle);
    blend(a, clip, 1);
}

// Un poligono en el plano de una imagen: x a la derecha e y hacia abajo desde su pivote.
struct Poly { SDL_FPoint p[10]; int n; };

// Una imagen puesta en el mundo con un giro, para pintar solo trozos de ella.
class Decal
{
public:
    Decal(const Art &a, const SpriteFrame &f, float x, float y, float degrees)
        : a_(a), f_(f), x_(x), y_(y), c_(std::cos(degrees / DEG)), s_(std::sin(degrees / DEG))
    {
        tex_ = a.pages[f.page].tex;
        if (tex_) SDL_QueryTexture(tex_, nullptr, nullptr, &tw_, &th_);
    }

    SDL_Texture *texture() const { return tex_; }

    // Un cuadrilatero del mundo, recortado a lo que ocupa la imagen.
    void add(const SDL_FPoint (&world)[4])
    {
        Poly poly;
        poly.n = 4;
        for (int k = 0; k < 4; ++k)
        {
            const float dx = world[k].x - x_, dy = world[k].y - y_;
            poly.p[k] = {dx * c_ + dy * s_, dx * s_ - dy * c_};
        }
        cut(poly, false, f_.ox + .5f, 1);
        cut(poly, false, f_.ox + f_.w - .5f, -1);
        cut(poly, true, f_.oy + .5f, 1);
        cut(poly, true, f_.oy + f_.h - .5f, -1);
        if (poly.n > 2) polys_.push_back(poly);
    }

    // `alpha(x, y)` da la opacidad (0 a 1) de cada esquina.
    template <class Alpha> void draw(Alpha alpha) const
    {
        std::vector<SDL_Vertex> mesh;
        // Los dos triangulos de una franja no van seguidos: el renderizador por software de SDL tomaria el par por un
        // rectangulo sin girar y lo pintaria liso.
        for (int turn = 0; turn < 2; ++turn)
            for (const Poly &poly : polys_)
                for (int k = 1 + turn; k + 1 < poly.n; k += 2)
                    for (int i : {0, k, k + 1})
                    {
                        const SDL_FPoint &p = poly.p[i];
                        const float x = x_ + p.x * c_ + p.y * s_, y = y_ + p.x * s_ - p.y * c_;
                        const float level = std::max(0.f, std::min(1.f, alpha(x, y)));
                        mesh.push_back({{to_screen_fx(x), to_screen_fy(y)}, {255, 255, 255, Uint8(255 * level)},
                                        {(f_.x + p.x - f_.ox) / tw_, (f_.y + p.y - f_.oy) / th_}});
                    }
        if (tex_ && !mesh.empty()) SDL_RenderGeometry(a_.r, tex_, mesh.data(), int(mesh.size()), nullptr, 0);
    }

private:
    const Art &a_;
    const SpriteFrame &f_;
    float x_, y_, c_, s_;
    SDL_Texture *tex_ = nullptr;
    int tw_ = 1, th_ = 1;
    std::vector<Poly> polys_;

    // Deja la parte del poligono con lado * coordenada >= lado * borde.
    static void cut(Poly &poly, bool vertical, float edge, float side)
    {
        Poly out;
        out.n = 0;
        const auto depth = [&](const SDL_FPoint &p) { return side * ((vertical ? p.y : p.x) - edge); };
        for (int i = 0; i < poly.n; ++i)
        {
            const SDL_FPoint &p = poly.p[i], &q = poly.p[(i + 1) % poly.n];
            const float a = depth(p), b = depth(q);
            if (a >= 0) out.p[out.n++] = p;
            if ((a >= 0) != (b >= 0))
            {
                const float k = a / (a - b);
                out.p[out.n++] = {p.x + (q.x - p.x) * k, p.y + (q.y - p.y) * k};
            }
        }
        poly = out;
    }
};

// Rellena de espacio un hueco descrito por franjas {franja, desde, hasta} en px desde el pivote (hacia abajo).
class Space
{
public:
    explicit Space(const Art &a) : a_(a) {}

    void fill(const int16_t (*spans)[3], int first, int last, int band, bool across, float x, float y, float degrees)
    {
        holes_.clear();
        const float c = std::cos(degrees / DEG), s = std::sin(degrees / DEG);
        for (int i = first; i < last; ++i)
        {
            // un pixel de sobra por lado: lo tapa el dibujo que va encima
            const float r0 = float(spans[i][0]), r1 = r0 + band, from = spans[i][1] - 1.f, to = spans[i][2] + 1.f;
            const float u[4] = {from, to, to, from}, v[4] = {r0, r0, r1, r1};
            Quad q;
            for (int k = 0; k < 4; ++k)
            {
                const float px = across ? v[k] : u[k], py = across ? -u[k] : -v[k];
                q.p[k] = {x + px * c - py * s, y + px * s + py * c};
            }
            holes_.push_back(q);
        }
        if (holes_.empty()) return;
        paint_black();
        // cada capa gira a su ritmo; la segunda y la tercera, al reves que la primera
        layer(Space1, -1, -2, a_.clock * 36);
        layer(Space2, -2, -4, a_.clock * -46);
        layer(Space3, -2, -4, a_.clock * -36);
    }

private:
    struct Quad { SDL_FPoint p[4]; };
    const Art &a_;
    std::vector<Quad> holes_;

    void paint_black() const
    {
        std::vector<SDL_Vertex> mesh;
        for (const Quad &q : holes_)
            for (int k : {0, 1, 2, 0, 2, 3})
                mesh.push_back({{to_screen_fx(q.p[k].x), to_screen_fy(q.p[k].y)}, {0, 0, 0, 255}, {0, 0}});
        SDL_RenderGeometry(a_.r, nullptr, mesh.data(), int(mesh.size()), nullptr, 0);
    }

    void layer(int clip, float x, float y, float degrees) const
    {
        Decal decal(a_, a_.frame(clip, 0, false), x, y, degrees);
        for (const Quad &q : holes_) decal.add(q.p);
        decal.draw([](float, float) { return 1.f; });
    }
};

// ENEMY_MASK (mat_alpha_mask): a la derecha de este borde difuminado el sarcofago tapa al goop y a las momias que aun
// lleva dentro. LIP guarda, cada 8 px, donde empieza a tapar y donde ya no se ve nada.
struct Lip
{
    static constexpr int ROWS = int(sizeof(LIP) / sizeof(LIP[0]));
    float x, y; // esquina de la mascara

    Lip(float tomb_x, float tomb_y) : x(tomb_x + 18.43f), y(tomb_y - 16.82f + LIP_TOP) {}

    float edge(float at_y, int side) const
    {
        const float row = std::max(0.f, std::min(ROWS - 1.001f, (y - at_y) / 8));
        const int i = int(row);
        return x + LIP[i][side] + (LIP[i + 1][side] - LIP[i][side]) * (row - i);
    }

    float visible(float at_x, float at_y) const
    {
        const float from = edge(at_y, 0), to = edge(at_y, 1);
        return at_x <= from ? 1.f : at_x >= to ? 0.f : (to - at_x) / (to - from);
    }

    void draw(const Art &a, int clip, float px, float py, float t, float degrees, float alpha = 1, bool flash = false) const
    {
        const SpriteFrame &f = a.frame(clip, t, false);
        Decal decal(a, f, px, py, degrees);
        if (!decal.texture() || alpha <= 0) return;
        const float reach = std::max({std::abs(float(f.ox)), std::abs(float(f.ox + f.w)), std::abs(float(f.oy)),
                                      std::abs(float(f.oy + f.h))}) * 1.42f;
        for (float top = py + reach; top > py - reach; top -= 8)
        {
            const float low = top - 8, l = px - reach;
            const float a0 = edge(top, 0), a1 = edge(low, 0), b0 = edge(top, 1) + 1, b1 = edge(low, 1) + 1;
            decal.add({{l, top}, {std::max(l, a0), top}, {std::max(l, a1), low}, {l, low}});
            decal.add({{std::max(l, a0), top}, {std::max(l, b0), top}, {std::max(l, b1), low}, {std::max(l, a1), low}});
        }
        const auto shown = [&](float wx, float wy) { return alpha * visible(wx, wy); };
        decal.draw(shown);
        if (!flash) return;
        // el destello de draw_hit_flash
        SDL_SetTextureBlendMode(decal.texture(), SDL_BLENDMODE_ADD);
        SDL_SetTextureColorMod(decal.texture(), 125, 208, 255);
        SDL_SetTextureAlphaMod(decal.texture(), 160);
        decal.draw(shown);
        SDL_SetTextureAlphaMod(decal.texture(), 255);
        SDL_SetTextureColorMod(decal.texture(), 255, 255, 255);
        SDL_SetTextureBlendMode(decal.texture(), SDL_BLENDMODE_BLEND);
    }
};
}
