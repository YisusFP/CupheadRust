#pragma once
#include "bee_timing.h"
#include "bee_art.h"
#include "render_isle2.h"
#include <algorithm>
#include <cmath>

// La colmena de scene_level_bee.unity: el fondo que baja con las plataformas, la miel, las cascadas y las goteras.
namespace bee_stage
{
using isle2::Art;
namespace bg = bee_bg;

struct Light { uint8_t b; float x, y; };
struct Lights { uint8_t n; Light at[4]; };
// Las ventanas encendidas de cada panal (1A..4B), respecto de su origen.
constexpr Lights LIGHTS[9] = {
    {2, {{1, -391.3f, 125.5f}, {0, 391, -102}}},
    {3, {{0, 590, 241}, {1, -204, 243}, {1, -601, 14}}},
    {4, {{1, 587, 240}, {0, -198.2f, 12}, {0, -596, 16}, {1, -598, 243}}},
    {4, {{0, -200, 244}, {0, 588, 241}, {1, -593.2f, 13.9f}, {1, 394, -100}}},
    {3, {{0, -398, -102}, {0, 3, 132}, {1, 393.5f, 129.9f}}},
    {3, {{0, 589, 242}, {1, -187.3f, 11.4f}, {1, -572, 240}}},
    {4, {{0, -202, 245}, {1, -202, 245}, {0, 393.1f, -100.4f}, {1, -591.3f, 12.1f}}},
    {4, {{0, -196, 242}, {0, -594, 12}, {1, 395, 127.8f}, {1, -3, -89}}},
    {3, {{0, -396, 127}, {1, -196, 13}, {0, 590, 11}}},
};

struct Stage
{
    const Art &b;
    const BeeView &v;

    // Buena parte del fondo viene a menos resolucion de la que ocupa: `clip_scale` la devuelve a su tamano.
    void at(int clip, float x, float y, float flip = 1, float t = -1, float zoom = 1) const
    {
        const float s = bg::clip_scale[clip] * zoom;
        b.at(clip, x, y, flip * s, t, false, 0, s);
    }

    // Background: el panal del fondo (-1000, a 0.35 de la velocidad), la columna central (-500) y los cuatro
    // grupos de panales, atras (-100), delante (100) y sus luces (105).
    void behind() const
    {
        const float off = std::fmod(v.travel * .35f, 670.f);
        for (int k = -1; k <= 1; ++k) at(bg::HiveBack, 0, off + k * 670.f);

        constexpr float COLUMN_X[4] = {415, 375, 350, 220};
        const int mid = v.mid & 3;
        const float flip = v.mid_flip ? -1.f : 1.f;
        at(bg::ColumnA + mid, flip * COLUMN_X[mid], v.mid_y, flip);

        for (int layer = 0; layer < 3; ++layer)
            for (int g = 0; g < int(BEE_HIVE_GROUPS); ++g)
            {
                const float y = v.hive_y[g];
                const int hive = v.hive[g] % 9;
                if (std::abs(y) > 700) continue;
                if (layer < 2) { at((layer ? bg::Front1A : bg::Back1A) + hive, 0, y); continue; }
                const Lights &l = LIGHTS[hive];
                for (int i = 0; i < l.n; ++i) at(l.at[i].b ? bg::LightB : bg::LightA, l.at[i].x, y + l.at[i].y);
            }
    }

    // Default, 0: las plataformas. El arte de las filas exteriores va algo mas adentro que su collider.
    void platforms() const
    {
        for (int i = 0; i < v.n_platforms; ++i)
        {
            const BeePlatform &p = v.platforms[i];
            const float ax = std::abs(p.x), side = p.x < 0 ? -1.f : 1.f;
            const int kind = ax > 500 ? bg::PlatformD : ax > 300 ? bg::PlatformC : ax > 100 ? bg::PlatformB
                                                                                        : bg::PlatformA;
            const float x = ax > 500 ? 600 : ax > 300 ? 400 : ax > 100 ? 205 : 0;
            at(kind, side * x, p.y + 32.5f, side);
        }
    }

    // Las hojas de un cuadro: en PSP un dibujo viene cortado y puede estar repartido en varias.
    template <class Fn> void sheets(int clip, float t, bool repeat, Fn fn) const
    {
        const SpriteFrame &f = b.frame(clip, t, repeat);
#ifdef __PSP__
        for (const SpritePart *p = bg::parts + bg::first[&f - bg::frames];; ++p)
        {
            if (p->w && b.pages[p->page].tex) fn(b.pages[p->page].tex);
            if (!p->more) return;
        }
#else
        if (b.pages[f.page].tex) fn(b.pages[f.page].tex);
#endif
    }

    // Lo de `mat_honey`: primero multiplica y luego aclara en modo pantalla, como el overlay del shader.
    void honey(int mul, int scr, float x, float y, float flip, float t, float zoom = 1) const
    {
#ifdef __PSP__
        const SDL_BlendMode screen = SDL_BLENDMODE_SCREEN; // gu_backend.cpp
#else
        static const SDL_BlendMode screen = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
#endif
        for (int pass = 0; pass < 2; ++pass)
        {
            const int clip = pass ? scr : mul;
            const float time = t < 0 ? b.clock : t;
            sheets(clip, time, t < 0, [pass](SDL_Texture *tex) {
                // sin mezclas a medida (render por software) la capa clara se suma
                if (SDL_SetTextureBlendMode(tex, pass ? screen : SDL_BLENDMODE_MOD) != 0)
                    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
            });
            at(clip, x, y, flip, t, zoom);
            sheets(clip, time, t < 0, [](SDL_Texture *tex) { SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND); });
        }
    }

    // Honey/Waterfalls: las dos de los lados, la izquierda en espejo.
    void falls() const
    {
        for (float side : {1.f, -1.f}) honey(bg::FallAMul, bg::FallAScr, side * 765, 0, side, -1, 1.07f);
    }

    void falls_over() const
    {
        for (float side : {1.f, -1.f}) at(bg::FallB, side * 765, 0, side, -1, 1.07f);
    }

    // Una gota cada 1 a 3 s desde arriba; la mitad de las veces le sigue la variante siguiente.
    void drips(float now) const
    {
        if (v.plane_flight) return;
        const int last = int(now / 2);
        for (int i = std::max(0, last - 2); i <= last; ++i)
        {
            float t = now - drip_start(i);
            if (t < 0) continue;
            int kind = drip_kind(i);
            const float x = dice(i, 3) * 1080 - 540;
            for (int link = 0; link < (drip_pair(i) ? 2 : 1); ++link, kind = (kind + 1) % 6)
            {
                const int clip = bg::Drip1AMul + kind * 3; // Mul, Scr y la capa normal de encima
                const float length = bg::clips[clip].count / 24.f;
                if (t < length)
                {
                    honey(clip, clip + 1, x, 415, 1, t);
                    at(clip + 2, x, 415, 1, t);
                    break;
                }
                t -= length;
            }
        }
    }

    // Honey/Bottom, en Foreground: tapa al jugador. Al transformarse la reina baja 300 px y no vuelve.
    void foreground(float now) const
    {
        float low = v.plane_flight ? 1.f : 0.f;
        if (v.queen_act == 11) low = std::max(0.f, std::min(1.f, (v.queen_t - 333) / 150.f));
        const float y = -260 - 300 * low;
        falls();
        // SpriteRenderer.color.a = .204
        sheets(bg::HoneyB, b.clock, true, [](SDL_Texture *tex) { SDL_SetTextureAlphaMod(tex, 52); });
        at(bg::HoneyB, 0, y);
        sheets(bg::HoneyB, b.clock, true, [](SDL_Texture *tex) { SDL_SetTextureAlphaMod(tex, 255); });
        falls_over();
        drips(now);
        honey(bg::HoneyAMul, bg::HoneyAScr, 0, y, 1, -1);
    }
};
}
