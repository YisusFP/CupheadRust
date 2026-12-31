#pragma once
#include "dice_horse_art.h"
#include "render_isle2.h"
#include "still_grid.h"

// La pista de Phear Lap: todo corre con `ScrollingSprite`, lo del fondo hacia la derecha y lo de cerca hacia la izquierda.
namespace dice_horse_scenery
{
// Segundos que ya lleva la escena al empezar la introduccion del port: `WALLOP!` cae en 3,525 s, y las tarjetas gastan un
// cuadro de mas (`horse::LEAD`).
const float LEAD = 3.525f - INTRO_CARD_START - INTRO_READY_LEN - 1 / 60.f;

struct Scenery
{
    const isle2::Art &a;
    float now;

    void draw(bool front) const
    {
        for (const auto &l : dice_horse_bg::layers)
            if (l.front == front) layer(l);
    }

private:
#ifdef __PSP__
    // Cada capa es un solo dibujo, ya a su tamano, y su esquina cae en un pixel entero. Sin `double`: alli va por programa, y
    // a los cinco minutos de pelea el error de `float` no llega a la decima de unidad.
    void layer(const dice_horse_bg::Layer &l) const
    {
        float x = l.start;
        if (l.size > 0)
        {
            x += l.speed * (now + LEAD);
            x -= l.size * float(int(x / l.size));
        }
        const SpriteFrame &f = a.frames[a.clips[l.clip].start];
        for (int copy = l.twice ? -1 : 0; copy <= (l.twice ? 1 : 0); ++copy)
        {
            const float left = l.x + x + float(copy) * l.step + l.left;
            if (left > 680 || left + f.w < -680) continue;
            const StillPoint p = still({left, l.y + l.top});
            a.copy(f, {to_screen_fx(p.x), to_screen_fy(p.y), float(f.w), float(f.h)}, SDL_FLIP_NONE);
        }
    }
#else
    void layer(const dice_horse_bg::Layer &l) const
    {
        double x = l.start;
        if (l.size > 0) x = std::fmod(x + double(l.speed) * (now + LEAD), double(l.size)); // doble: a 3200 px/s crece mucho
        for (int copy = l.twice ? -1 : 0; copy <= (l.twice ? 1 : 0); ++copy)
            strip(l, l.x + float(x) + (copy * l.size + l.left) * l.scale);
    }

    // Una o dos mitades, una detras de otra.
    void strip(const dice_horse_bg::Layer &l, float x) const
    {
        const SpriteAnimDef &clip = a.clips[l.clip];
        const float unit = l.unit * l.scale, y = l.y + l.top * l.scale;
        for (int i = 0; i < clip.count; ++i)
        {
            const SpriteFrame &f = a.frames[clip.start + i];
            const float w = f.w * unit, left = to_screen_fx(x);
            if (left < 1280 && left + w > 0) a.copy(f, {left, to_screen_fy(y), w, f.h * unit}, SDL_FLIP_NONE);
            x += w;
        }
    }
#endif
};
}
