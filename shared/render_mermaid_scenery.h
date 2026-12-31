#pragma once
#include "mermaid_art.h"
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
constexpr float LEAD = 1280.f; // al arrancar, un soltador ya llena desde aqui a la izquierda de su sitio (`leadTime`)
constexpr float SEA_LEAD = 2560.f; // los del mar: de borde a borde, asi la pelea empieza con sus islas puestas
constexpr float CORAL_PERIOD = 2850.6f; // ancho del `ScrollingCoral` que se repite

inline float noise(uint32_t seed, uint32_t n)
{
    uint32_t h = seed * 374761393u + n * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 0xffff) / 65535.f;
}

// `ParallaxLayer`: una capa avanza `pct` de lo que avanza la camara. Las del fondo la siguen y parecen lejos; las de
// delante van al reves y pasan mas deprisa.
struct Layer
{
    float x = g_cam_x, y = g_cam_y;
    explicit Layer(float pct) { g_cam_x *= 1 - pct, g_cam_y *= 1 - pct; }
    ~Layer() { g_cam_x = x, g_cam_y = y; }
    Layer(const Layer &) = delete;
};

inline const SpriteFrame &variant(const Art &a, int clip, int n) { return a.frames[a.clips[clip].start + n]; }

// Un cuadro fijo con su pivote; `flip_y` para lo que va de cabeza. `angle`, a favor del reloj y despues de los espejos.
inline void piece(const Art &a, const SpriteFrame &f, float x, float y, float sx = 1, float sy = 1, bool flip_y = false,
                  float angle = 0)
{
    const float w = f.w * std::abs(sx), h = f.h * std::abs(sy);
    const float left = sx < 0 ? x - f.ox * std::abs(sx) - w : x + f.ox * sx;
    const float top = flip_y ? y + f.oy * sy + h : y - f.oy * sy;
    if (angle)
    {
        const float radius = std::hypot(std::max(std::abs(x - left), std::abs(left + w - x)),
                                        std::max(std::abs(top - y), std::abs(y - top + h)));
        if (x - radius > 700 || x + radius < -700) return;
    }
    else if (left > 700 || left + w < -700) return;
    const auto mode = SDL_RendererFlip((sx < 0 ? SDL_FLIP_HORIZONTAL : 0) | (flip_y ? SDL_FLIP_VERTICAL : 0));
    a.copy(f, {to_screen_fx(left), to_screen_fy(top), w * g_cam_zoom, h * g_cam_zoom}, mode, angle, false,
           {(x - left) * g_cam_zoom, (top - y) * g_cam_zoom});
}

// `FlyingMermaidLevelFloater`: sube y se inclina segun en que parte de la ola va, a 24 cuadros por segundo.
struct Float { float rise, tilt, lean; };
constexpr Float DEBRIS[] = {{28, 10, 25}, {15, 5, 0}, {15, 5, 0}, {7, 3, 0}};
constexpr Float MID_SHIP[] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {4, .5f, 0}, {4, .5f, 0}, {4, .5f, 0}, {4, .5f, 0}};
constexpr Float CLOSE_SHIP[] = {{8, .5f, 0}, {8, .5f, 0}}, FORE_SHIP[] = {{10, .5f, 0}, {50, 10, -25}};

// Tres islas y cuatro barcos (la mitad de probables); de los restos, los dos de en medio salen el doble.
constexpr uint8_t MID_WEIGHTS[] = {2, 2, 2, 1, 1, 1, 1}, DEBRIS_WEIGHTS[] = {1, 2, 2, 1};

// La tira de agua sobre la que flota algo: donde empieza y a que velocidad corre.
struct Water { int clip; float x, speed; };

// Como viene el prefab: su dibujo, su escala (negativa: `m_FlipX`) y si va de cabeza (`m_FlipY`).
struct Look { uint8_t frame; float sx, sy; bool flip_y; };
// `mermaid_ph3_cave_wall_dark_1..4`: anchas arriba. `_5..8`: de cabeza, anchas abajo; entre las dos filas tapan el mar.
constexpr Look FAR_WALLS[] = {{0, 1, 1, false}, {1, 1, 1, false}, {2, 1, 1.25f, false}, {0, 1, 1, true}};
constexpr Look NEAR_WALLS[] = {{1, -1, 1.2f, true}, {0, -1, 1.2f, true}, {0, -1.2f, 1.2f, true}, {2, -1.32f, 1.32f, true}};
// `mermaid_ph3_coral_cluster_fg_1..4`
constexpr Look CLUSTERS[] = {{0, 1.3f, 1.3f, false}, {1, 1.3f, 1.3f, true}, {2, 1.3f, 1.3f, false}, {3, 1.3f, 1.3f, true}};

struct Stream
{
    int clip;
    float y, speed, min_gap, avg_gap;
    uint32_t seed;
    bool flip_y = false;
    float start = SPAWN_X, scale = 1;
    const Float *floats = nullptr;
    Water water = {};
    const Look *looks = nullptr; // sus cuatro prefabs, si no salen todos igual
    const uint8_t *weights = nullptr; // `weight` de cada prefab, si no salen todos lo mismo
};

// `MathUtils.ExpRandom(averageSpacing - minSpacing)`
inline float extra_gap(const Stream &st, int n)
{
    return -std::log(1.f - .98f * noise(st.seed + 7, n)) * std::max(0.f, st.avg_gap - st.min_gap);
}

// El prefab que toca segun su peso; nunca dos seguidos iguales.
inline int pick(const Stream &st, int kinds, int last, float luck)
{
    const auto weight = [&](int k) { return k == last && kinds > 1 ? 0 : st.weights ? st.weights[k] : 1; };
    int total = 0, found = 0;
    for (int k = 0; k < kinds; ++k) total += weight(k);
    float left = luck * total;
    for (int k = 0; k < kinds; ++k)
    {
        if (!weight(k)) continue;
        found = k;
        if ((left -= weight(k)) < 0) break;
    }
    return found;
}

// Las piezas que un soltador ha sacado entre `born` y `until` segundos, vistas en el segundo `now`.
inline void stream(const Art &a, const Stream &st, float now, float until, float born = 0)
{
    const int kinds = st.looks ? 4 : a.clips[st.clip].count;
    int last = -1;
    for (int i = 0; i < 2000 && born <= std::min(now, until); ++i)
    {
        const int kind = last = pick(st, kinds, last, noise(st.seed, i));
        const Look look = st.looks ? st.looks[kind] : Look{uint8_t(kind), st.scale, st.scale, false};
        const SpriteFrame &f = variant(a, st.clip, look.frame);
        const float w = f.w * std::abs(look.sx);
        const float x = st.start + w * .5f - st.speed * (now - born);
        if (x > -700 - w)
        {
            float y = st.y, angle = 0;
            if (st.floats && st.floats[kind].rise)
            {
                const Float &on = st.floats[kind];
                const float tick = std::floor(now * 24) / 24, wave = a.frame(st.water.clip, 0, true).w * .5f;
                const float at = (x - st.water.x + st.water.speed * tick) * 6.2831853f / wave;
                y += on.rise * (1 - std::cos(at)), angle = -(on.lean + on.tilt * std::sin(at));
            }
            piece(a, f, x, y, look.sx, look.sy, st.flip_y != look.flip_y, angle);
        }
        born += (st.min_gap + extra_gap(st, i) + w) / st.speed;
    }
}

// `ScrollingSprite`: una tira que se repite cada `ancho - offset` hacia la izquierda.
inline void strip(const Art &a, int clip, float x, float y, float speed, float offset, float now)
{
    const float scale = clip_scale[clip];
    const float width = a.frame(clip, now, true).w * scale;
#ifdef __PSP__
    const bool joined = false;
#else
    const bool joined = offset >= 0;
#endif
    const float period = joined ? a.strip_step(clip, scale) : std::max(64.f, width - offset);
    float left = x - std::fmod(speed * now, period);
    while (left > -640 - width) left -= period;
    for (float at = left; at < 640 + width; at += period)
        if (joined) a.strip(clip, at, y, scale, scale, now);
        else a.at(clip, at, y, scale, -1, false, 0, scale);
}

struct Scenery
{
    const Art &a;
    float now;       // reloj del nivel
    float cave;      // segundos desde que la cueva empezo a correr (< 0: aun no)
    float coral;     // `coral_scroll` del core
    float cave_born; // reloj del nivel en que dejaron de salir barcos e islas
    static constexpr Water FRONT = {FrontB, -403, 1400};

    // Cuando sale la primera pieza: su hueco va de 0 a `minSpacing`, mas el azar de siempre.
    static float first(const Stream &st)
    {
        return (st.min_gap * noise(st.seed + 13, 0) + extra_gap(st, 5000)) / st.speed;
    }

    void drift(float pct, const Stream &st) const
    {
        const Layer layer(pct);
        stream(a, st, now, cave_born, first(st) - SEA_LEAD / st.speed);
    }

    void water(float pct, const Water &w, float y, float offset = 0) const
    {
        const Layer layer(pct);
        strip(a, w.clip, w.x, y, w.speed, offset, now);
    }

    void sky() const
    {
        const Layer far(.5f);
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
        const Water c = {BackC, -497, 450}, b = {BackB, -581, 600};
        drift(.5f, {FarIslands, -460, 120, 200, 400, 11});
        drift(.47f, {Islands, -460, 200, 700, 1800, 23});
        drift(.3f, {MidIslands, -210, 300, 1000, 2000, 37, false, SPAWN_X, 1, MID_SHIP, c, nullptr, MID_WEIGHTS});
        water(.42f, {BackD, -590, 350}, -250);
        water(.34f, c, -253, 3);
        drift(.26f, {Debris, -230, 400, 3000, 6000, 41, false, SPAWN_X, 1, DEBRIS, b, nullptr, DEBRIS_WEIGHTS});
        water(.26f, b, -287);
    }
    // Desde el orden 80: los pedazos de anguila que caen al fondo (75) quedan entre las dos partes.
    void sea_near() const
    {
        const Water near = {BackA, -427, 800};
        drift(.15f, {Debris, -273, 540, 4000, 8000, 53, false, SPAWN_X, 1, DEBRIS, near, nullptr, DEBRIS_WEIGHTS});
        water(.15f, near, -350);
    }

    // Un soltador de la cueva (`StartLoop`).
    void grow(const Stream &st) const
    {
        stream(a, st, cave, cave, first(st));
    }

    // Las paredes entran por la derecha y tapan el mar (`CaveSpawnerFar` y `CaveSpawnerLessFar`).
    void walls() const
    {
        if (cave < 0) return;
        grow({CaveWall, 100, 260, 0, 0, 107, false, 2295 - LEAD, 1, nullptr, {}, FAR_WALLS});
        grow({CaveWall, 100, 300, 0, 0, 109, false, 2163 - LEAD, 1, nullptr, {}, NEAR_WALLS});
    }

    // Una capa de Unity del coral por cuyos huecos sube y baja la cabeza.
    void coral_layer(int layer) const
    {
        if (cave < 0) return;
        for (const Piece &p : mermaid_bg::coral)
        {
            if (p.layer != layer) continue;
            const SpriteFrame &f = variant(a, Coral, p.frame);
            const float reach = std::max(f.w * std::abs(p.sx), f.h * std::abs(p.sy)); // las hay tumbadas
            float x = p.x - this->coral;
            while (x < -660 - reach) x += CORAL_PERIOD;
            if (x < 660 + reach) piece(a, f, x, p.y, p.sx, std::abs(p.sy), p.sy < 0, p.angle);
        }
    }

    // Capa Foreground: el agua que tapa lo que sale del mar.
    void water_front_low() const { water(0, {FrontA, -501, 1100}, -399); }
    void water_front_high() const { water(-.2f, FRONT, -367); }

    void foreground() const
    {
        drift(-.45f, {ForeRocks, -440, 1200, 500, 4500, 61});
        drift(-.6f, {CloseShips, -463, 1550, 10000, 13000, 71, false, 1123, 1, CLOSE_SHIP, FRONT});
        drift(-.9f, {ForeShips, -463, 1800, 15000, 19000, 84, false, 1123, 1, FORE_SHIP, FRONT});
        if (cave < 0) return;
        grow({CoralDarkFg, -300, 700, 200, 500, 89, false, 3013 - LEAD, 1.1f});
        grow({CoralDarkFg, 375, 700, 200, 500, 97, true, 3013 - LEAD, 1.1f});
        grow({CoralFg, -292, 1000, 1000, 4500, 101, false, 2295 - LEAD, 1, nullptr, {}, CLUSTERS});
        grow({CoralFg, 386, 1000, 1000, 4500, 103, true, 2295 - LEAD, 1, nullptr, {}, CLUSTERS});
    }
};
}
