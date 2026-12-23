#pragma once
#include "mouse_atlas.h"
#include "mouse_bg_atlas.h"
#include "render_isle2.h"
#include <algorithm>
#include <cmath>

// La sala, la pared del ratonero y sus adornos (scene_level_mouse.unity).
namespace mouse_stage
{
using isle2::Art;
namespace bg = mouse_bg;
namespace art = mouse_art;

// Segundos de un reloj del core (cuadros de 60 Hz), un pelo por encima para que el cuadro del clip no baile.
inline float secs(int frames) { return (frames + .02f) / 60.f; }
inline float clip_len(int clip) { return art::clips[clip].count / art::clips[clip].fps; }

inline float out_sine(float k) { return std::sin(k * 1.5707963f); }

// Relojes de la entrada del gato: aparece a los 90 cuadros, `Intro_Start` dura 22.5 e `Intro` 187.5.
constexpr float CAT_INTRO = 90 + 22.5f;
constexpr int WALL_BREAKS = 203, WALL_GONE = 228, CAT_READY = 300;

struct Stage
{
    const Art &b;    // escenario
    const Art &a;    // actores (el gato que se asoma y los pedazos de pared)
    const MouseView &v;

    bool cat() const { return v.stage == 4; }
    bool wall_broken() const { return cat() && v.cat_t >= WALL_GONE; }
    bool shelf() const { return v.shelf_t != MOUSE_NEVER; }

    // MouseLevelBackgroundHopper: cada sacudida de la camara los hace brincar.
    struct Hop { float height, time; };
    float hop(const Hop (&hops)[2]) const
    {
        if (v.hop_t == MOUSE_NEVER) return 0;
        float t = v.hop_t / 60.f;
        for (const Hop &h : hops)
        {
            if (h.time <= 0) break;
            const float half = h.time / 2;
            if (t < half) return h.height * out_sine(t / half);
            if (t < h.time) return h.height * out_sine((h.time - t) / half);
            t -= h.time;
        }
        return 0;
    }

    // ParallaxLayer comparativo: la capa se mueve una fraccion de lo que se mueve la camara.
    void layer(int clip, float share, float y = 0) const { b.at(clip, g_cam_x * share, y + g_cam_y * share); }

    void room() const { layer(bg::Room, .3f); }

    // Background, -1910 y -1909: la pared de cada fase y la repisa que cae al reventar la lata.
    void wall() const
    {
        const int clip = wall_broken() ? bg::Wall3B : cat() && v.cat_t >= WALL_BREAKS ? bg::Wall3A
                         : shelf()     ? bg::Wall2
                                       : bg::Wall1;
        b.at(clip, 0, 0);
        if (shelf() && !(cat() && v.cat_t >= WALL_BREAKS))
            b.at(bg::Shelf, 0, 0, 1, std::min(secs(v.shelf_t), 8.5f / 12));
    }

    // -1911: por los huecos de la pared se asoma el gato.
    void peeking_cat() const
    {
        if (v.peek_t == MOUSE_NEVER || (cat() && v.cat_t >= 90)) return;
        const bool right = v.peek_side & 1, low = v.peek_side & 2;
        const float f = v.peek_t * .4f; // a 24 por segundo
        const float away = f < 10 ? 1 - f / 10 : f > 64 ? std::min(1.f, (f - 64) / 10) : 0.f;
        const float x = low ? 300 + 200 * away : right ? 374.f : 360.f, y = low ? 102.f : right ? 314.f : 21.f;
        a.at(art::Peek, right ? x : -x, y, right ? -1.f : 1.f, secs(v.peek_t), false, -v.peek_angle);
    }

    // Los adornos (-1900): balas y dado en su repisa hasta que se rompe la pared; carretes y mesa un poco mas.
    void trinkets() const
    {
        if (!(cat() && v.cat_t >= WALL_BREAKS))
        {
            struct Item { int clip; float x, y; Hop hops[2]; };
            static constexpr Item ITEMS[] = {
                {bg::BulletB, -356, -70.1f, {{60, .3f}, {20, .15f}}},
                {bg::BulletC, -321, -62.2f, {{50, .25f}, {15, .1f}}},
                {bg::BulletD, -275.8f, -77.1f, {{60, .3f}, {10, .15f}}},
                {bg::Die, -212.6f, -98.8f, {{30, .2f}, {0, 0}}},
                {bg::BulletA, -393, -81, {{70, .35f}, {15, .15f}}},
            };
            for (const Item &i : ITEMS) b.at(i.clip, i.x, i.y + hop(i.hops));
        }
        if (wall_broken()) return;
        const float table = -154 + hop({{15, .15f}, {0, 0}});
        b.at(bg::BlueSpool, 216.3f, -154.1f + hop({{35, .2f}, {15, .1f}}));
        b.at(bg::Table, 308, table);
        b.at(bg::RedSpool, 401.9f, -155.9f + hop({{50, .25f}, {20, .15f}}));
        b.at(bg::ThimbleA, 281.6f, table + 45.6f + hop({{40, .23f}, {10, .15f}}));
        b.at(bg::ThimbleB, 326.8f, table + 43.5f + hop({{50, .25f}, {15, .15f}}));
    }

    // Default, 0: la franja de suelo que tapa la parte baja de la catapulta.
    void floor_front() const
    {
        if (!shelf()) b.at(bg::FloorFront, 2.4f, -350.8f);
    }

    // Default, 0: las tablas que saltan mientras el gato rompe la pared.
    void wall_pieces() const { entrance(art::WallPiecesL, 0, 0); }
    // Enemies, 600.
    void wall_burst() const { entrance(art::WallBurstL, 14, 0); }

    // Clip de `Intro` partido en dos mitades.
    void entrance(int left, float x, float y) const
    {
        const float t = (v.cat_t - CAT_INTRO) / 60.f;
        if (!cat() || v.dead || t < 0 || t >= clip_len(left)) return;
        a.at(left, x, y, 1, t + .0003f);
        a.at(left + 1, x, y, 1, t + .0003f);
    }

    // Foreground: tuberias, costurero y soldado; con la pared rota cambia la luz.
    void foreground() const
    {
        const bool lit = wall_broken();
        layer(lit ? bg::Broken3B2 : bg::FrontB2, -.25f);
        layer(lit ? bg::Broken3B1 : bg::FrontB1, -.5f, -4);
        layer(lit ? bg::Broken3A : bg::FrontA, -1);
    }
};
}
