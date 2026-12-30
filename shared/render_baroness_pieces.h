// Lo que anda suelto: la plataforma, las bolas chicas, maices, gomitas, proyectiles y sus efectos.
#pragma once
#include "render_baroness_boss.h"

namespace bonbon
{
// `BaronessLevelPlatform`: la base, las dos helices (rapidas si lucha contra el escenario) y el sudor.
inline void platform(const Art &a, const BaronessView &v, const BaronessPiece &p)
{
    const float x = p.x, y = p.y - 10;
    a.at(art::Platform, x, y);
    const bool strain = v.stage == 3 && p.vx < 0;
    a.at(strain ? art::FlapFastL : art::FlapL, x - 1, y - 1);
    a.at(strain ? art::FlapFastR : art::FlapR, x - 1, y - 3);
    const float u = std::fmod(a.clock, 1.5f);
    if (strain && u < 10 * FRAME) a.at(art::Sweat, x, y, 1, u);
}

// Las bolas chicas: color (bit 0), girando (bit 1) y espejada (bit 2).
inline void small_jaw(const Art &a, const BaronessPiece &p)
{
    const bool red = p.variant & 1;
    const float s = p.variant & 4 ? -1.f : 1.f;
    if (p.kind == P_DYING_JAW && p.t >= 0)
    {
        if (p.t < 5 * FRAME)
            a.at(red ? art::MiniRedDie : art::MiniBlueDie, p.x, p.y, s, p.t);
        else if (p.t < 15 * FRAME)
            a.at(red ? art::MiniRedDie2 : art::MiniBlueDie2, p.x, p.y, s, p.t - 5 * FRAME);
        return;
    }
    const bool turning = p.variant & 2;
    const int id = red ? (turning ? art::MiniRedTurn : art::MiniRed) : (turning ? art::MiniBlueTurn : art::MiniBlue);
    a.at(id, p.x, p.y, s, p.kind == P_DYING_JAW ? a.clock : p.t);
}

// `BaronessLevelGumballProjectile` deja una huella cada 0.2 s por donde paso (`Default`, girada al azar).
inline void gumball_trail(const Art &a, const BaronessView &v, const BaronessPiece &p)
{
    if (p.kind != P_GUMBALL) return;
    const float gravity = v.difficulty == 0 ? 850.f : 950.f;
    int n = int(p.t / 0.2f);
    for (float born = 0.2f * float(n); n >= 0 && p.t - born < 7 * FRAME; born -= 0.2f, --n)
    {
        const float back = p.t - born, turn = float((n * 137 + p.variant * 61) % 360);
        a.at(art::BallTrail, p.x - p.vx * back, p.y - p.vy * back - .5f * gravity * back * back, 1, back, false, turn);
    }
}

// Un maiz chico va justo detras del grande que lo solto, en la capa que este llevaba.
enum CornLayer { CORN_ENEMIES, CORN_DEFAULT, CORN_BACKGROUND };
inline void small_corn(const Boss &boss, const BaronessPiece &p, int layer)
{
    if (p.kind != P_CORN || (p.variant >> 1) != layer) return;
    const bool born = p.t < 10 * FRAME;
    boss.corn().at(born ? art::TinyAppear : art::Tiny, p.x, p.y + 6.2f, p.variant & 1 ? -1.f : 1.f,
                   born ? p.t : p.t - 10 * FRAME, p.lit);
}

// Las bolas chicas pasan a `Enemies` 3 s despues de salir, y salen una cada 0.9 s.
inline bool ball_behind(const BaronessView &v, const BaronessPiece &p)
{
    return p.kind == P_MINI_JAW && v.boss_id == B_JAW && v.boss_age < 3 + .9f * float(1 + (p.variant & 1));
}

// La caja de una gomita va (-55.6, -46) del transform.
inline void bean(const Art &a, const BaronessPiece &p)
{
    Art b = a.washed(.9f);
    b.tint = {255, 255, 255, 160};
    b.at(p.pink ? art::PinkBean : art::Bean, p.x + 55.6f, p.y + 46, 1, p.t, p.lit);
}

// El racimo: los sprites ya traen la orbita y el crecimiento alrededor del origen.
inline int bunch_ball(const BaronessPiece &p) { return std::min<int>(p.variant, 2); }

inline void mint_main(const Art &a, const BaronessPiece &p)
{
    // `fade_color_cr`: solo el caramelo sale en negro y se aclara en 0.7 s; la sombra y el brillo no
    const Uint8 c = Uint8(255 * std::min(1.f, p.t / .7f));
    const auto tint = [&a](Uint8 k)
    {
        for (int i = 0; i < art::pages; ++i)
            if (a.pages[i].tex) SDL_SetTextureColorMod(a.pages[i].tex, k, k, k);
    };
    if (c < 255) tint(c);
    a.at(art::Mint, p.x + 3.68f, p.y - 6.1f, 1, p.t);
    if (c < 255) tint(255);
}

// `Baroness_Follow_Projectile`: escala 0.664 y la caja en (2.74, -6.64).
inline void tossed_head(const Art &a, const BaronessPiece &p)
{
    a.at(art::Head, p.x - 2.74f, p.y + 6.64f, .66373f, p.t);
}

// Capa `Projectiles`: los chicles, delante de Cuphead, tambien mientras se deshacen (`half_w` dice cual es).
inline void gumball(const Art &a, const BaronessPiece &p)
{
    if (p.kind == P_GUMBALL) a.at(art::gum_ball[p.variant % 6], p.x, p.y, 1, p.t);
    if (p.kind == P_FX && p.variant == FX_GUM) a.at(art::gum_die[int(p.half_w) % 6], p.x, p.y, 1, p.t);
}

// Capa `Effects`: salpicaduras del cupcake y las explosiones chicas de las gomitas y del racimo.
inline void splash(const Art &a, const BaronessPiece &p)
{
    static constexpr int SPLASH[] = {art::SplashA, art::SplashB, art::SplashC};
    if (p.kind == P_SPLASH)
        a.at(SPLASH[std::min(p.variant & 3, 2)], p.x, p.y, p.variant & 4 ? 1.f : -1.f, p.t);
    if (p.kind == P_FX && p.variant == FX_POOF) a.at(art::Poof, p.x, p.y, 1, p.t, false, p.half_h);
}

// Capa `Default`, orden 0: lo que se deshace.
inline void effect(const Art &a, const BaronessPiece &p)
{
    const bool b = p.half_w > 0;
    switch (p.variant)
    {
    case FX_BEAN: a.at(b ? art::BeanDieB : art::BeanDie, p.x, p.y, 1, p.t); break;
    case FX_PINK_BEAN: a.at(b ? art::PinkBeanDieB : art::PinkBeanDie, p.x, p.y, 1, p.t); break;
    case FX_CORN: a.at(art::TinyDeath, p.x, p.y, 1, p.t, false, p.half_h); break;
    case FX_GHOST: a.at(art::JawGhost, p.x, p.y, 1, p.t); break;
    }
}
}
