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

// `BaronessLevelBonbonProjectile` deja una huella cada 0.2 s por donde paso.
inline void gumball_trail(const Art &a, const BaronessView &v, const BaronessPiece &p)
{
    const float gravity = v.difficulty == 0 ? 850.f : 950.f;
    for (float born = 0.2f * std::floor(p.t / 0.2f); born > 0 && p.t - born < 7 * FRAME; born -= 0.2f)
    {
        const float back = p.t - born;
        a.at(art::BallTrail, p.x - p.vx * back, p.y - p.vy * back - .5f * gravity * back * back, 1, back);
    }
}

// Capa `Enemies`: lo que va detras de Cuphead.
inline void creature(const Art &a, const BaronessPiece &p)
{
    switch (p.kind)
    {
    case P_MINI_JAW:
    case P_DYING_JAW: small_jaw(a, p); break;
    case P_CORN:
        if (p.t < 10 * FRAME)
            a.at(art::TinyAppear, p.x, p.y + 6.2f, 1, p.t);
        else
            a.at(art::Tiny, p.x, p.y + 6.2f, 1, p.t - 10 * FRAME);
        break;
    // la caja va (-55.6, -46) del transform
    case P_BEAN: a.at(p.pink ? art::PinkBean : art::Bean, p.x + 55.6f, p.y + 46, 1, p.t); break;
    }
}

// Capa `Projectiles`: delante de Cuphead.
inline void projectile(const Art &a, const BaronessView &v, const BaronessPiece &p)
{
    switch (p.kind)
    {
    // los sprites del racimo ya traen la orbita y el crecimiento alrededor del origen
    case P_BUNCH:
    {
        const int k = std::min<int>(p.variant, 2);
        a.at(art::pop_ball[k], p.x, p.y, 1, p.t);
        a.at(art::pop_fx[k], p.x, p.y, 1, p.t);
        break;
    }
    case P_GUMBALL:
        gumball_trail(a, v, p);
        a.at(art::gum_ball[p.variant % 6], p.x, p.y, 1, p.t);
        break;
    case P_SPLASH:
    {
        static constexpr int SPLASH[] = {art::SplashA, art::SplashB, art::SplashC};
        a.at(SPLASH[std::min(p.variant & 3, 2)], p.x, p.y, p.variant & 4 ? 1.f : -1.f, p.t);
        break;
    }
    // `Baroness_Follow_Projectile`: escala 0.664 y la caja en (2.74, -6.64)
    case P_HEAD: a.at(art::Head, p.x - 2.74f, p.y + 6.64f, .66373f, p.t); break;
    case P_MINT:
    {
        const float x = p.x + 3.68f, y = p.y - 6.1f;
        a.at(art::MintShadow, x, y, 1, p.t);
        a.at(art::Mint, x, y, 1, p.t);
        a.at(art::MintShine, x, y, 1, p.t);
        break;
    }
    }
}

// Capa `Effects`. `half_w` trae la bola de los chicles deshechos.
inline void effect(const Art &a, const BaronessPiece &p)
{
    switch (p.variant)
    {
    case FX_BEAN:
    case FX_PINK_BEAN:
        a.at(p.variant == FX_PINK_BEAN ? art::PinkBeanDie : art::BeanDie, p.x, p.y, 1, p.t);
        break;
    case FX_CORN: a.at(art::TinyDeath, p.x, p.y, 1, p.t); break;
    case FX_GUM: a.at(art::gum_die[int(p.half_w) % 6], p.x, p.y, 1, p.t); break;
    case FX_GHOST: a.at(art::JawGhost, p.x, p.y, 1, p.t); break;
    }
}
}
