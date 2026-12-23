#pragma once
#include "mermaid_bg_atlas.h"
#include "render_isle2.h"
#include <algorithm>
#include <cmath>

// El decorado de Cala Maria: cielo, mar y todo lo que pasa flotando; en la tercera fase, la cueva de coral. Unity lo
// suelta al azar (`ScrollingSpriteSpawner`); aqui el "azar" sale del numero de pieza, asi el dibujo no toca el core.
namespace mermaid_scenery
{
using isle2::Art;
using namespace mermaid_bg;

constexpr float SPAWN_X = 1280.f;
constexpr float CORAL_PERIOD = 2850.6f; // ancho del `ScrollingCoral` que se repite

inline float noise(uint32_t seed, uint32_t n)
{
    uint32_t h = seed * 374761393u + n * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 0xffff) / 65535.f;
}

inline const SpriteFrame &variant(const Art &a, int clip, int n) { return a.frames[a.clips[clip].start + n]; }

// Un cuadro fijo con su pivote; `flip_y` para las filas de coral del techo.
inline void piece(const Art &a, const SpriteFrame &f, float x, float y, float sx = 1, float sy = 1, bool flip_y = false)
{
    SDL_Texture *tex = a.pages[f.page].tex;
    const float w = f.w * std::abs(sx), h = f.h * std::abs(sy);
    const float left = sx < 0 ? x - f.ox * std::abs(sx) - w : x + f.ox * sx;
    const float top = flip_y ? y + f.oy * sy + h : y - f.oy * sy;
    if (!tex || left > 660 || left + w < -660) return;
    const SDL_Rect src{f.x, f.y, f.w, f.h};
    const SDL_FRect dst{to_screen_fx(left), to_screen_fy(top), w * g_cam_zoom, h * g_cam_zoom};
    const auto mode = SDL_RendererFlip((sx < 0 ? SDL_FLIP_HORIZONTAL : 0) | (flip_y ? SDL_FLIP_VERTICAL : 0));
    SDL_RenderCopyExF(a.r, tex, &src, &dst, 0, nullptr, mode);
}

struct Stream
{
    int clip;
    float y, speed, min_gap, avg_gap;
    uint32_t seed;
    bool flip_y = false;
    float start = SPAWN_X, scale = 1;
};

// Las piezas que un soltador ha sacado entre `0` y `until` segundos, vistas en el segundo `now`.
inline void stream(const Art &a, const Stream &st, float now, float until, float bob = 0)
{
    float born = 0;
    const int kinds = a.clips[st.clip].count;
    for (int i = 0; i < 2000 && born <= std::min(now, until); ++i)
    {
        const SpriteFrame &f = variant(a, st.clip, std::min(kinds - 1, int(noise(st.seed, i) * kinds)));
        const float w = f.w * st.scale;
        const float x = st.start + w * .5f - st.speed * (now - born);
        if (x > -660 - w)
            piece(a, f, x, st.y + bob * std::sin(now * 3.1f + i * 1.7f), st.scale, st.scale, st.flip_y);
        const float extra = -std::log(1.f - .98f * noise(st.seed + 7, i)) * std::max(0.f, st.avg_gap - st.min_gap);
        born += (st.min_gap + extra + w) / st.speed;
    }
}

// `ScrollingSprite`: una tira que se repite cada `ancho - offset` hacia la izquierda.
inline void strip(const Art &a, int clip, float x, float y, float speed, float offset, float now)
{
    const float scale = clip_scale[clip];
    const float width = a.frame(clip, now, true).w * scale;
    const float period = std::max(64.f, width - offset);
    float left = x - std::fmod(speed * now, period);
    while (left > -640 - width) left -= period;
    for (float at = left; at < 640 + width; at += period) a.at(clip, at, y, scale, -1, false, 0, scale);
}

struct Scenery
{
    const Art &a;
    float now;       // reloj del nivel
    float cave;      // segundos desde que la cueva empezo a correr (< 0: aun no)
    float coral;     // `coral_scroll` del core
    float cave_born; // reloj del nivel en que dejaron de salir barcos e islas

    void sky() const
    {
        a.at(Sky, 0, 67);
        strip(a, Cloud5, -32, 68, 25, -1600, now);
        strip(a, Cloud4, 24, 366, 35, -200, now);
        strip(a, Cloud3, 26, 67, 50, -200, now);
        strip(a, Cloud2, 7, 72, 80, -200, now);
        strip(a, Cloud1, -36, 261, 150, 0, now);
    }

    // Capa Background: islas y agua por detras de todo, de lejos a cerca.
    void sea() const
    {
        stream(a, {FarIslands, -460, 120, 200, 400, 11}, now, cave_born);
        stream(a, {Islands, -460, 200, 700, 1800, 23}, now, cave_born);
        stream(a, {MidIslands, -210, 300, 1000, 2000, 37}, now, cave_born);
        strip(a, BackD, -590, -250, 350, 0, now);
        strip(a, BackC, -497, -253, 450, 3, now);
        stream(a, {Debris, -230, 400, 3000, 6000, 41}, now, cave_born, 6);
        strip(a, BackB, -581, -287, 600, 0, now);
        stream(a, {Debris, -273, 540, 4000, 8000, 53}, now, cave_born, 6);
        strip(a, BackA, -427, -350, 800, 0, now);
    }

    // Las paredes entran por la derecha y tapan el mar (`CaveSpawnerFar` y `CaveSpawnerLessFar`).
    void walls() const
    {
        if (cave < 0) return;
        const float speeds[] = {260, 300}, starts[] = {2295, 2163};
        for (int row = 0; row < 2; ++row)
        {
            float left = starts[row] - 441 - speeds[row] * cave;
            for (int i = 0; left < 660 && i < 400; ++i)
            {
                const SpriteFrame &f = variant(a, CaveWall, (i + row * 2) % a.clips[CaveWall].count);
                const float scale = (i + row) % 3 == 2 ? 1.2f : 1.f;
                if (left + f.w * scale > -660) piece(a, f, left - f.ox * scale, 100, scale, scale);
                left += f.w * scale - 6;
            }
        }
    }

    // Una capa de Unity del coral por cuyos huecos sube y baja la cabeza.
    void coral_layer(int layer) const
    {
        if (cave < 0) return;
        for (const Piece &p : mermaid_bg::coral)
        {
            if (p.layer != layer) continue;
            const SpriteFrame &f = variant(a, Coral, p.frame);
            const float reach = f.w * std::abs(p.sx);
            float x = p.x - this->coral;
            while (x < -660 - reach) x += CORAL_PERIOD;
            if (x < 660 + reach) piece(a, f, x, p.y, p.sx, p.sy);
        }
    }

    // Capa Foreground: el agua que tapa lo que sale del mar.
    void water_front_low() const { strip(a, FrontA, -501, -399, 1100, 0, now); }
    void water_front_high() const { strip(a, FrontB, -403, -367, 1400, 0, now); }

    void foreground() const
    {
        stream(a, {ForeRocks, -440, 1200, 500, 4500, 61}, now, cave_born);
        stream(a, {CloseShips, -480, 1550, 10000, 13000, 71}, now, cave_born);
        stream(a, {ForeShips, -480, 1800, 15000, 19000, 83}, now, cave_born);
        if (cave < 0) return;
        stream(a, {CoralDarkFg, -300, 700, 200, 500, 89, false, 3013, 1.1f}, cave, cave);
        stream(a, {CoralDarkFg, 375, 700, 200, 500, 97, true, 3013, 1.1f}, cave, cave);
        stream(a, {CoralFg, -292, 1000, 1000, 4500, 101, false, 2295, 1.3f}, cave, cave);
        stream(a, {CoralFg, 386, 1000, 1000, 4500, 103, true, 2295, 1.3f}, cave, cave);
    }
};
}
