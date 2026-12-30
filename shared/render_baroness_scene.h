// El decorado de `scene_level_baroness`: capas que se repiten, nubes, suelo y primer plano.
// Las posiciones y velocidades salen de la escena; `scroll` son los segundos que lleva corriendo al perseguir.
#pragma once
#include "baroness_art.h"
#include "render_isle2.h"

namespace bonbon
{
namespace bg = baroness_bg;
using isle2::Art;

inline float wrap(float x, float period) { return x - period * std::floor((x + period * .5f) / period); }

// Copias de un sprite cada `period` unidades, suficientes para cubrir la pantalla.
inline void row(const Art &b, int id, float x, float y, float period)
{
    x = wrap(x, period);
    const SpriteFrame &f = b.frame(id, 0, false);
    for (int i = -2; i <= 2; ++i)
    {
        const float left = x + period * float(i);
        const float on_screen = to_screen_fx(left + f.ox);
        if (on_screen < 1280 && on_screen + f.w > 0) b.at(id, left, y, 1, 0);
    }
}

// Capa `Background`, de -1500 a -20. Las nubes se mueven siempre; lo demas, solo al perseguir.
inline void landscape(const Art &b, float clock, float scroll)
{
    const auto width = [&b](int id) { return float(b.frame(id, 0, false).w); };
    const auto loop = [&](int id, float x, float y, float speed, float overlap = 0)
    { row(b, id, x + speed * scroll, y, width(id) - overlap); };
    const auto cloud = [&](int id, float x, float y, float speed, float gap)
    { row(b, id, x + speed * clock, y, width(id) + gap); };
    loop(bg::Sky, -85, 123, 20, 3);
    cloud(bg::Low, -446, 79, 30, 699);
    cloud(bg::Mid, 967, 114, 30, 418);
    loop(bg::Far, -771, 59, 60);
    cloud(bg::Cloud1, 614, 297, 40, 814);
    cloud(bg::Cloud2, -996, 311, 50, 601);
    loop(bg::Near, -473, 79, 125);
    cloud(bg::Cloud3, -1419, 261, 60, 314);
    const float hills = width(bg::HillsA) + width(bg::HillsB);
    row(b, bg::HillsA, -736 + 170 * scroll, 89, hills);
    row(b, bg::HillsB, -736 + 170 * scroll, 89, hills);
    cloud(bg::Cloud4, -272, 265, 70, 709);
    cloud(bg::Cloud5, 175, 273, 80, 420);
    loop(bg::Fence, -661, -142, 200);
    b.at(bg::FenceEnd, 46 + 200 * scroll, -146, 1, 0);
    b.at(bg::Ground, -282 + 200 * scroll, -267, 1, 0);
    b.at(bg::FarLantern, 203 + 190 * scroll, -141, 1, 0);
}

// Delante del castillo: suelo fijo, el suelo que corre y la cerca.
inline void floor_layer(const Art &b, float scroll)
{
    const float dx = 200 * scroll, w = float(b.frame(bg::Floor, 0, false).w) - 2;
    b.at(bg::FloorFix, 297 + dx, -263, 1, 0);
    // `ground_loop` empieza fuera por la izquierda: al correr entra y le siguen copias
    float x = -1617 + dx;
    if (x > 1310) x -= w * std::ceil((x - 1310) / w);
    for (; x > -1310; x -= w)
        b.at(bg::Floor, x, -269, 1, 0);
    b.at(bg::Border, 383 + dx, -243, 1, 0);
}

// Los dos pedazos de suelo que van en `Default`: el primero, debajo de todo (0); la cerca, encima (12).
inline void floor_end(const Art &b, float scroll) { b.at(bg::FloorEnd, 519 + 200 * scroll, -263, 1, 0); }
inline void near_border(const Art &b, float scroll) { b.at(bg::Border, 829 + 200 * scroll, -335, 1, 0); }

// Capa `Foreground`: golosinas, alas del globo y farol.
inline void foreground(const Art &b, float scroll)
{
    constexpr float LOOP = 2980;
    const float d = std::fmod(250 * scroll, LOOP);
    for (int i = -1; i <= 0; ++i)
    {
        const float dx = d + float(i) * LOOP;
        b.at(bg::Candy1, -586 + dx, -386, 1, 0);
        b.at(bg::Candy2, 395 + dx, -388, 1, 0);
        b.at(bg::Candy3, -1178 + dx, -390, 1, 0);
        b.at(bg::Candy4, -1882 + dx, -384, 1, 0);
    }
    b.at(bg::Wing1, 564 + 190 * scroll, 307, 1, 0);
    b.at(bg::Wing2, -397 + 190 * scroll, 335, 1, 0);
    b.at(bg::Lantern, wrap(-580 + 350 * scroll, 3300), -395, 1, 0);
}
}
