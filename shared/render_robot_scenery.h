#pragma once
// Fondo y primer plano de `scene_level_robot`: capas `ScrollingSprite` y los `RobotLevelScrollingSprite`,
// que van soltando un sprite al azar cada cierta distancia.
#include "render_robot_art.h"

namespace robot_draw
{
namespace bg = robot_bg;

// (x, y) de la escena, velocidad y `offset` del ScrollingSprite (se resta al ancho para repetirlo).
struct Scroller { int clip; float x, y, speed, offset; };
// Posicion del generador, velocidad, `minSpacing`, `averageSpacing`, temblor vertical y separacion minima visible.
struct Spawner { int clip; float x, y, speed, least, average, jitter; };

inline void scroll(const isle2::Art &b, const Scroller &s)
{
    const SpriteFrame &f = b.frame(s.clip, 0, false);
    const float scale = bg::clip_scale[s.clip], width = f.w * scale;
    // Las hojas de PSP ya vienen a la medida de su vuelta. En PC las que se tocan pierden la orilla (`Art::strip`).
#ifdef __PSP__
    const bool joined = false;
    const float period = width - std::min(0.f, s.offset);
#else
    const bool joined = s.speed > 0 && s.offset >= 0;
    const float period = joined ? b.strip_step(s.clip, scale) : width - s.offset;
#endif
    const float shift = s.speed > 0 ? std::fmod(b.clock * s.speed, period) : 0.f;
    const int copies = s.speed > 0 ? 3 : 0;
    for (int k = -copies; k <= copies; ++k)
    {
        const float x = s.x + k * period - shift;
        if (x + width * .5f <= -660 || x - width * .5f >= 660) continue;
        if (joined) b.strip(s.clip, x, s.y, scale, scale, 0);
        else b.at(s.clip, x, s.y, scale, 0);
    }
}

// La fila es una cinta que se repite cada `N` sprites: la misma para el mismo instante.
inline void spawn(const isle2::Art &b, const Spawner &s)
{
    constexpr int N = 48;
    const SpriteAnimDef &set = b.clips[s.clip];
    const float scale = bg::clip_scale[s.clip];
    const bool mist = s.average <= 0;
#ifdef __PSP__
    const bool joined = false;
#else
    const bool joined = mist;
#endif
    float at[N], total = 0;
    int pick[N], last = -1;
    for (int i = 0; i < N; ++i)
    {
        const uint32_t seed = uint32_t(s.clip) * 977u + uint32_t(i) * 7919u;
        const int choices = set.count > 1 && last >= 0 ? set.count - 1 : set.count;
        int n = std::min(choices - 1, int(chance(seed) * choices));
        if (set.count > 1 && last >= 0 && n >= last) ++n; // nunca dos veces seguidas el mismo
        pick[i] = last = n;
        at[i] = total;
        float gap = chance(seed + 1) * s.least - std::log(1.f - .98f * chance(seed + 2)) * (s.average - s.least);
        if (mist) gap = joined ? b.strip_step(s.clip, scale) : b.frames[set.start + n].w * scale - 2; // una pegada a otra
        total += gap;
    }
    const float travel = std::fmod(b.clock * s.speed + 2560.f, total);
    for (int i = 0; i < N; ++i)
    {
        float x = at[i] - travel;
        x += x < -total * .5f ? total : x > total * .5f ? -total : 0;
        const SpriteFrame &f = b.frames[set.start + pick[i]];
        const float half = f.w * scale * .5f;
        if (x + half < -660 || x - half > 660) continue;
        const uint32_t seed = uint32_t(s.clip) * 977u + uint32_t(i) * 7919u;
        const float y = s.y + (chance(seed + 3) * 2 - 1) * s.jitter;
        const float flip = chance(seed + 4) < .5f ? -1.f : 1.f;
        // los sprites de la fila van uno por "cuadro" del clip
        const float cell = (pick[i] + .5f) / set.fps;
        if (joined) b.strip(s.clip, x, y, scale * flip, scale, cell);
        else b.at(s.clip, x, y, scale * flip, cell, false, 0, scale);
    }
}

// Capa Background, en orden de `sortingOrder`.
inline void backdrop(const isle2::Art &b)
{
    scroll(b, {bg::Sky, 0, 73, 0, 0});
    spawn(b, {bg::FarCity, -55.6f, -59, 40, 100, 425, 0});
    spawn(b, {bg::MidCity, 62.3f, -31, 50, 50, 425, 0});
    scroll(b, {bg::Clouds4, 0, 191, 20, 0});
    scroll(b, {bg::Clouds3, 0, 266, 40, 0});
    scroll(b, {bg::Clouds2, 0, 274, 60, 2});
    spawn(b, {bg::CloseCity, 14, 16, 60, 900, 1500, 0});
    scroll(b, {bg::Fence, 55, -120, 70, 0});
    scroll(b, {bg::Clouds1, 0, 315, 80, 0});
    scroll(b, {bg::Hills, 144, -173, 80, 0});
    scroll(b, {bg::FarFog, 129, -104, 90, 0});
    scroll(b, {bg::CraneFront, -21, -241, 110, -1000});
    spawn(b, {bg::CraneBack, 46, -104, 70, 50, 100, 2});
    scroll(b, {bg::MidPiles, -70, -187, 100, 1});
    spawn(b, {bg::Junk, -40, -196, 120, 500, 800, 5});
}

// Capa Foreground: tapa la base del robot.
inline void foreground(const isle2::Art &b)
{
    scroll(b, {bg::MauveFog, 71, -248, 220, 0});
    spawn(b, {bg::FgFog, 120, -370, 220, 0, 0, 0});
    scroll(b, {bg::FgCrane, -15, -262, 340, -4500});
    spawn(b, {bg::FgMisc, 221, -416, 200, 700, 1050, 0});
}
}
