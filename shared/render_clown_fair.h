#pragma once
#include "render_clown_fx.h"
#ifndef __PSP__
#include "clown_bg_atlas.h"
#endif

// La feria: todo lo que no es pelea. Posiciones, orden y ParallaxLayer.percentage de scene_level_clown.unity.
namespace beppi
{
namespace bg = clown_bg;

// AnimationCurve cubica de Unity: valor y pendientes (por segundo) en cada extremo del tramo.
inline float hermite(float from, float to, float out, float in, float dt, float u)
{
    return from + (to - from) * u * u * (3 - 2 * u) + out * dt * u * (1 - u) * (1 - u) + in * dt * u * u * (u - 1);
}

template <class Key, size_t N>
inline size_t segment(const Key (&keys)[N], float &t)
{
    t = std::fmod(t, keys[N - 1].t);
    size_t i = 1;
    while (i + 1 < N && keys[i].t < t) ++i;
    return i;
}

template <size_t N>
inline SDL_FPoint position(const bg::PosKey (&keys)[N], float t)
{
    const size_t i = segment(keys, t);
    const auto &p = keys[i - 1], &q = keys[i];
    const float dt = q.t - p.t, u = (t - p.t) / dt;
    return {hermite(p.x, q.x, p.ox, q.ix, dt, u), hermite(p.y, q.y, p.oy, q.iy, dt, u)};
}

template <size_t N>
inline float shade(const bg::TintKey (&keys)[N], float t)
{
    const size_t i = segment(keys, t);
    const auto &p = keys[i - 1], &q = keys[i];
    const float dt = q.t - p.t;
    return hermite(p.v, q.v, p.out, q.in, dt, (t - p.t) / dt);
}

class Fair
{
public:
    Fair(const Art &art, const Playback &play, float camera) : b(art), play(play), cam(camera), t(art.clock) {}

    // Capa Background, hasta donde pasa el tren lejano (sorting order 0..22).
    void behind_far_train() const
    {
        b.at(bg::Sky, -5, -31);
        scroll(bg::HighClouds, -1, -64, 10, 1512);
        scroll(bg::LowClouds, 14, -21, 8, 1512);
        const float x = parallax(.1f) - 2, y = -39;
        b.at(bg::Fair, x, y);
        ferris_back();
        const struct { int clip; Playback::LightId light; } LAMPS[] = {
            {bg::HouseLight, Playback::HOUSE}, {bg::FenceLight, Playback::FENCE}, {bg::BoothLight, Playback::BOOTH},
            {bg::TentLight, Playback::TENT}, {bg::GazeeboLight, Playback::GAZEBO}, {bg::PondLight, Playback::POND}};
        for (const auto &l : LAMPS) b.glow(l.clip, x, y, play.light(l.light));
        drift(bg::Moon, position(bg::moon, fast()));
        drift(bg::CloudC, position(bg::cloud_3, fast()));
        drift(bg::CloudA, position(bg::cloud_1, fast()));
        const float nod = std::fmod(slow(), 5.5f);
        b.at(bg::Gazebo, x, y + position(bg::head, nod < 2.0833f ? nod : 0).y);
        drift(bg::CloudB, position(bg::cloud_2, fast()));
        b.at(bg::Roof, x, y);
        ferris_front();
        hot_air_balloon();
        b.at(bg::BackCoaster, 600 + parallax(-.05f), 82);
        b.at(bg::Slide, -635 + parallax(-.2f), -1);
        b.at(bg::MidCoaster, -11 + parallax(-.2f), -44);
        b.at(bg::BulbRow, -620 + parallax(-.4f), -116);
        b.glow(bg::Bulbs, -620 + parallax(-.4f), -116, play.light(Playback::BULB_ROW));
    }

    // El barandal que tapa al tren lejano, la bruma y la montana rusa de junto.
    void before_far_train() const
    {
        b.at(bg::RailTop, 100 + parallax(-.2f), -10);
        scroll(bg::MistA, -27, 148, 10, 1468);
        scroll(bg::MistB, -27, 222, 8, 1468);
        b.at(bg::Close, 648 + parallax(-.3f), -18);
    }

    // El semaforo apagado queda detras de la madera; sus luces, delante.
    void warning_box() const { b.at(bg::Off, 296, -132); }
    void track() const { b.at(bg::Deck, -14, -36); }
    void track_lip() const { b.at(bg::TrackLip, 0, -36); }

    // warning_lights_cr: rojo y verde se turnan, con 0.083 s de cambio y 0.083 s quietos.
    void warning_lights(float lit_for) const
    {
        if (lit_for < 0) return;
        const float u = std::fmod(lit_for / .083f, 4.f);
        const float red = std::min(1.f, std::max(0.f, std::abs(u - 1.5f) - .5f));
        b.glow(bg::Stop, 296, -132, red);
        b.glow(bg::Go, 296, -132, 1 - red);
    }

    // Capa Foreground.
    void foreground() const
    {
        b.at(bg::Shade, -48, 4, 1.1124917f, -1, false, 0, 1);
        scroll(bg::MistB, -25, -20, 15, 1468);
        scroll(bg::MistA, -25, -55, 10, 1468);
        b.at(bg::LeftSign, -538 + parallax(-.2f), -277);
        b.at(bg::RightSign, 494 + parallax(-.2f), -244);
        b.at(bg::Arrow, -531 + parallax(-.3f), -292);
        b.glow(bg::SignLight, 494 + parallax(-.2f), -244, play.light(Playback::SIGN));
        b.glow(bg::ArrowLight, -531 + parallax(-.3f), -292, play.light(Playback::ARROW));
        b.at(bg::Flag, 497 + parallax(-1), -235);
    }

private:
    const Art &b;
    const Playback &play;
    float cam, t;

    // ParallaxLayer.UpdateComparative: cuanto acompania esta capa a la camara.
    float parallax(float percentage) const { return cam * percentage; }
    // twelveFpsAnimations y twentyFourFpsAnimations
    float slow() const { return std::floor(t * 12) / 12; }
    float fast() const { return std::floor(t * 24) / 24; }

    void drift(int id, SDL_FPoint p) const { b.at(id, p.x - 54, p.y - 6); }

    // ScrollingSprite: se repite hacia la izquierda cada `period` (el ancho del lienzo, 1512, menos su `offset`).
    // Las dos copias se tocan justo ahi y sin su orilla, donde el filtro mezcla con el hueco de la hoja: si no, entre
    // una y otra se veia una raya vertical cruzando la bruma.
    void scroll(int id, float x, float y, float speed, float period) const
    {
        constexpr int EDGE = 3;
        SpriteFrame f = b.frame(id, 0, false);
        const float left = x - std::fmod(speed * t, period) + f.ox;
        f.x += EDGE;
        f.w -= 2 * EDGE;
        for (int i = 0; i < 2; ++i) b.draw(f, left + i * period, y - f.oy, period, f.h, false, 0, false, 0, 0);
    }

    float wheel_angle() const { return std::fmod(slow(), 10.f) * 36; }
    float wheel_x() const { return 316 + parallax(-.1f); }

    void ferris_back() const
    {
        b.at(bg::Wheel, wheel_x(), 160, 1, -1, false, wheel_angle());
        b.glow(bg::LightRim, wheel_x(), 160, play.light(Playback::RIM), wheel_angle());
        b.at(bg::BaseBack, wheel_x() + 5, 140);
        b.glow(bg::LightBack, wheel_x() + 5, 140, play.light(Playback::BASE_BACK));
    }

    void ferris_front() const
    {
        const float s = slow(), rad = wheel_angle() * .017453293f, cs = std::cos(rad), sn = std::sin(rad);
        // Las canastas giran con la rueda pero cuelgan derechas, y se oscurecen al pasar por detras.
        auto cart = [&](int id, SDL_FPoint p, float light) {
            p.x -= 12;
            p.y += 27;
            b.tinted(id, wheel_x() + p.x * cs - p.y * sn, 160 + p.x * sn + p.y * cs, light);
        };
        cart(bg::Blue, position(bg::Blue_1, s), shade(bg::Blue_1_tint, s));
        cart(bg::Red, position(bg::Red_2, s), shade(bg::Red_2_tint, s));
        cart(bg::Yellow, position(bg::Yellow_3, s), shade(bg::Yellow_3_tint, s));
        cart(bg::Blue, position(bg::Blue_4, s), shade(bg::Blue_4_tint, s));
        cart(bg::Red, position(bg::Red_5, s), shade(bg::Red_5_tint, s));
        cart(bg::Yellow, position(bg::Yellow_6, s), shade(bg::Yellow_6_tint, s));
        cart(bg::Blue, position(bg::Blue_7, s), shade(bg::Blue_7_tint, s));
        cart(bg::Yellow, position(bg::Yellow_8, s), shade(bg::Yellow_8_tint, s));
        b.at(bg::Rim, wheel_x(), 160, 1, -1, false, wheel_angle());
        b.glow(bg::WheelLight, wheel_x(), 161, play.light(Playback::WHEEL), wheel_angle());
        b.at(bg::BaseFront, wheel_x() + 5, 140);
        b.glow(bg::LightFront, wheel_x() + 5, 140, play.light(Playback::BASE_FRONT));
    }

    // balloon_loop_cr: dos circulos de 20 px que se turnan, uno junto al otro.
    void hot_air_balloon() const
    {
        const bool left = int(t / 6.2831853f) % 2 != 0;
        const float x = 73 + (left ? -40.f : 0.f) + std::cos(t) * (left ? 20.f : -20.f);
        const float y = 258 + 20 * std::sin(t);
        b.at(bg::Balloon, x, y);
        b.glow(bg::BalloonLight, x, y, play.light(Playback::BALLOON_LAMP));
    }
};
}
