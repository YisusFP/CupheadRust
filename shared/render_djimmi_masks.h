#pragma once
#include "render_isle2.h"
#ifdef __PSP__
#include "../platforms/psp/djimmi_sheets.h" // los mismos clips, a la medida de su pantalla (pack_djimmi.py)
#else
#include "djimmi_atlas.h"
#endif
#include <vector>

// Lo que en Unity hacen las mascaras de stencil de Djimmi: el espacio que se ve por el hueco del sarcofago y de los
// rayos (BGs/SPACE_BG_1..3 con mat_stencil), y el borde del sarcofago tras el que se esconden el goop y las momias.
namespace genie
{
using namespace djimmi_art;
using isle2::Art;
constexpr float FRAME = 1.f / 24;
constexpr float DEG = 57.295780f;
// Segundos que lleva despierto el nivel cuando arranca su reloj.
constexpr float AWAKE = .667f;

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

#ifdef __PSP__
// La copia en sombra de un dibujo: el mismo, con sus luces (`lamps` de djimmi_sheets.h) en una rejilla de vertices.
inline void lamp_sprite(const Art &a, int clip, const uint8_t *lamp, float shade, float x, float y, float t)
{
    const SpriteFrame &f = a.frame(clip, t < 0 ? a.clock : t, t < 0);
    const SDL_Rect src{f.x, f.y, f.w, f.h};
    const SDL_FRect dst{to_screen_fx(x + f.ox), to_screen_fy(y - f.oy), float(f.w), float(f.h)};
    if (SDL_Texture *tex = a.pages[f.page].tex) gu_lamp_sprite(tex, src, dst, lamp, shade);
}
#endif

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
        polys().clear();
    }

    SDL_Texture *texture() const { return tex_; }

    // Un cuadrilatero del mundo, recortado a lo que ocupa la imagen.
    void add(const SDL_FPoint (&world)[4])
    {
        const float left = f_.ox + .5f, right = f_.ox + f_.w - .5f, top = f_.oy + .5f, low = f_.oy + f_.h - .5f;
        Poly poly;
        poly.n = 4;
        bool whole = true;
        for (int k = 0; k < 4; ++k)
        {
            const float dx = world[k].x - x_, dy = world[k].y - y_, px = dx * c_ + dy * s_, py = dx * s_ - dy * c_;
            poly.p[k] = {px, py};
            whole &= px >= left && px <= right && py >= top && py <= low;
        }
        if (!whole)
        {
            cut(poly, false, left, 1);
            cut(poly, false, right, -1);
            cut(poly, true, top, 1);
            cut(poly, true, low, -1);
        }
        if (poly.n > 2) polys().push_back(poly);
    }

    // `alpha(x, y)` da la opacidad (0 a 1) de cada esquina. El color va en los vertices: SDL_RenderGeometry no hace
    // caso de SDL_SetTextureColorMod ni de SDL_SetTextureAlphaMod.
    template <class Alpha> void draw(Alpha alpha, SDL_Color tint = {255, 255, 255, 255}) const
    {
        static std::vector<SDL_Vertex> mesh;
        mesh.clear();
        // Los dos triangulos de una franja no van seguidos: el renderizador por software de SDL tomaria el par por un
        // rectangulo sin girar y lo pintaria liso.
        for (int turn = 0; turn < 2; ++turn)
            for (const Poly &poly : polys())
                for (int k = 1 + turn; k + 1 < poly.n; k += 2)
                    for (int i : {0, k, k + 1})
                    {
                        const SDL_FPoint &p = poly.p[i];
                        const float x = x_ + p.x * c_ + p.y * s_, y = y_ + p.x * s_ - p.y * c_;
                        const float level = std::max(0.f, std::min(1.f, alpha(x, y)));
                        mesh.push_back({{to_screen_fx(x), to_screen_fy(y)}, {tint.r, tint.g, tint.b, Uint8(tint.a * level)},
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

    // Una imagen a la vez: la memoria se queda para el cuadro siguiente.
    static std::vector<Poly> &polys()
    {
        static std::vector<Poly> list;
        return list;
    }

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

// Rellena de espacio un hueco descrito por franjas en px desde el pivote (hacia abajo).
class Space
{
public:
    explicit Space(const Art &a) : a_(a) { holes().clear(); }

    // Trozos {franja, desde, hasta} de alto `band`. Con `across` las franjas son columnas.
    void fill(const int16_t (*spans)[3], int first, int last, int band, bool across, float x, float y, float degrees)
    {
        const Turn turn(across, x, y, degrees);
        // un pixel de sobra por lado: lo tapa el dibujo que va encima
        for (int i = first; i < last; ++i)
            add(spans[i][0], spans[i][1] - 1.f, spans[i][2] + 1.f, float(spans[i][0] + band), spans[i][1] - 1.f,
                spans[i][2] + 1.f, turn);
        paint();
    }

    // Lo mismo con las franjas seguidas ya unidas en trapecios {fila, desde, hasta, otra fila, desde, hasta}.
    void fill(const int16_t (*parts)[6], int first, int last, bool across, float x, float y, float degrees)
    {
        const Turn turn(across, x, y, degrees);
        for (int i = first; i < last; ++i)
        {
            const int16_t *p = parts[i];
            add(p[0], p[1], p[2], p[3], p[4], p[5], turn);
        }
        paint();
    }

private:
    struct Quad { SDL_FPoint p[4]; };
    struct Turn
    {
        bool across;
        float x, y, c, s;
        Turn(bool across, float x, float y, float degrees)
            : across(across), x(x), y(y), c(std::cos(degrees / DEG)), s(std::sin(degrees / DEG)) {}
    };
    const Art &a_;

    static std::vector<Quad> &holes()
    {
        static std::vector<Quad> list;
        return list;
    }

    static void add(float r0, float a0, float b0, float r1, float a1, float b1, const Turn &t)
    {
        const float u[4] = {a0, b0, b1, a1}, v[4] = {r0, r0, r1, r1};
        Quad q;
        for (int k = 0; k < 4; ++k)
        {
            const float px = t.across ? v[k] : u[k], py = t.across ? -u[k] : -v[k];
            q.p[k] = {t.x + px * t.c - py * t.s, t.y + px * t.s + py * t.c};
        }
        holes().push_back(q);
    }

    // anim_level_flying_genie_space_bg: una vuelta cada 10 s. La segunda capa acelera y la tercera va al reves.
    float spin(int layer) const
    {
        const float t = std::fmod(a_.clock + AWAKE, 10.f);
        if (layer != 1) return layer ? 359 - 35.9f * t : 35.9f * t;
        const bool late = t >= 6;
        const float span = late ? 4 : 6, k = (t - (late ? 6 : 0)) / span;
        const float from = late ? 180 : 0, to = late ? 359 : 180, out = late ? 37.375f : 30, in = late ? 44.75f : 37.375f;
        return ((2 * k - 3) * k * k + 1) * from + (3 - 2 * k) * k * k * to +
               ((k - 2) * k * k + k) * span * out + (k - 1) * k * k * span * in;
    }

#ifdef __PSP__
    // Sus hojas estan vacias alrededor del dibujo (y la primera, negra): no hay que recortar nada ni pintar el fondo.
    void paint() const
    {
        if (holes().empty()) return;
        for (Quad &q : holes())
            for (SDL_FPoint &p : q.p) p = {to_screen_fx(p.x), to_screen_fy(p.y)};
        for (int k = 0; k < 3; ++k) layer(Space1 + k, k ? -2.f : -1.f, k ? -4.f : -2.f, spin(k));
        holes().clear();
    }

    void layer(int clip, float x, float y, float degrees) const
    {
        const SpriteFrame &f = a_.frame(clip, 0, false);
        const float c = std::cos(degrees / DEG), s = std::sin(degrees / DEG);
        // de la pantalla a la hoja: quitar el centro, deshacer el giro y sumar el pivote
        const float cx = to_screen_fx(x), cy = to_screen_fy(y);
        const float map[6] = {c, -s, float(f.x - f.ox) - cx * c + cy * s, s, c, float(f.y - f.oy) - cx * s - cy * c};
        gu_mapped_quads(a_.pages[f.page].tex, holes().data()->p, int(holes().size()), map, clip == Space1);
    }
#else
    void paint() const
    {
        if (holes().empty()) return;
        static std::vector<SDL_Vertex> mesh;
        mesh.clear();
        for (const Quad &q : holes())
            for (int k : {0, 1, 2, 0, 2, 3})
                mesh.push_back({{to_screen_fx(q.p[k].x), to_screen_fy(q.p[k].y)}, {0, 0, 0, 255}, {0, 0}});
        SDL_RenderGeometry(a_.r, nullptr, mesh.data(), int(mesh.size()), nullptr, 0);
        for (int k = 0; k < 3; ++k) layer(Space1 + k, k ? -2.f : -1.f, k ? -4.f : -2.f, spin(k));
        holes().clear();
    }

    void layer(int clip, float x, float y, float degrees) const
    {
        Decal decal(a_, a_.frame(clip, 0, false), x, y, degrees);
        for (const Quad &q : holes()) decal.add(q.p);
        decal.draw([](float, float) { return 1.f; });
    }
#endif
};

// ENEMY_MASK (mat_alpha_mask): a la derecha de este borde difuminado el sarcofago tapa al goop y a las momias que aun
// lleva dentro. LIP guarda, cada 8 px, donde empieza a tapar y donde ya no se ve nada.
struct Lip
{
    static constexpr int ROWS = int(sizeof(LIP) / sizeof(LIP[0]));
#ifdef __PSP__
    static constexpr float STEP = 24; // alto de cada franja
#else
    static constexpr float STEP = 8;
#endif
    float x, y; // esquina de la mascara

    Lip(float tomb_x, float tomb_y) : x(tomb_x + 18.43f), y(tomb_y - 16.82f + LIP_TOP) {}

    float edge(float at_y, int side) const
    {
        const float row = std::max(0.f, std::min(ROWS - 1.001f, (y - at_y) / 8));
        const int i = int(row);
        return x + LIP[i][side] + (LIP[i + 1][side] - LIP[i][side]) * (row - i);
    }

    // Lo mas a la izquierda que empieza a tapar entre dos alturas.
    float inner(float top, float low) const
    {
        const auto row = [&](float at_y) { return std::max(0, std::min(ROWS - 1, int((y - at_y) / 8))); };
        int16_t least = LIP[row(top)][0];
        for (int i = row(top); i <= std::min(ROWS - 1, row(low) + 1); ++i) least = std::min(least, LIP[i][0]);
        return x + least;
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
        // lo que aun no llega al borde va entero
        if (px + reach <= inner(py + reach, py - reach))
        {
            blend(a, clip, alpha);
            a.at(clip, px, py, 1, t, flash, -degrees);
            return blend(a, clip, 1);
        }
        for (float top = py + reach; top > py - reach; top -= STEP)
        {
            const float low = top - STEP, l = px - reach;
            const float a0 = edge(top, 0), a1 = edge(low, 0), b0 = edge(top, 1) + 1, b1 = edge(low, 1) + 1;
            decal.add({{l, top}, {std::max(l, a0), top}, {std::max(l, a1), low}, {l, low}});
            decal.add({{std::max(l, a0), top}, {std::max(l, b0), top}, {std::max(l, b1), low}, {std::max(l, a1), low}});
        }
        const auto shown = [&](float wx, float wy) { return alpha * visible(wx, wy); };
        decal.draw(shown);
        if (!flash) return;
        // el destello de draw_hit_flash
        SDL_SetTextureBlendMode(decal.texture(), SDL_BLENDMODE_ADD);
        decal.draw(shown, {125, 208, 255, 160});
        SDL_SetTextureBlendMode(decal.texture(), SDL_BLENDMODE_BLEND);
    }
};
}
