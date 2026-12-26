// Los cinco minijefes, vivos y vencidos, cada uno con su `Animator`.
#pragma once
#include "baroness_art.h"
#include "baroness_ids.h"
#include "render_isle2.h"

namespace bonbon
{
using isle2::Art;
namespace art = baroness_art;

struct Boss
{
    const Art &a;
    const BaronessView &v;
    bool flash;

    float x() const { return v.boss_x; }
    float y() const { return v.boss_y; }
    float face() const { return v.boss_face < 0 ? -1.f : 1.f; }

    // Sale del castillo en negro y se aclara mientras avanza.
    void draw() const
    {
        const bool dark = v.boss_age < .5f;
        if (dark) tint(Uint8(255 * std::max(0.f, v.boss_age / .5f)));
        switch (v.boss_id)
        {
        case B_GUMBALL: gumball(); break;
        case B_WAFFLE: waffle(); break;
        case B_CANDY: candy(); break;
        case B_CUPCAKE: cupcake(); break;
        case B_JAW: jaw(); break;
        }
        if (dark) tint(255);
    }

    void tint(Uint8 c) const
    {
        for (int i = 0; i < art::pages; ++i)
            if (a.pages[i].tex) SDL_SetTextureColorMod(a.pages[i].tex, c, c, c);
    }

    // Legs y Shadow corren en su propio bucle; la tapa (`Lid`) acompana al cuerpo.
    void gumball() const
    {
        if (v.boss_age < .22f) return;
        const float s = face();
        const int clip = std::min<int>(v.boss.clip, 10);
        a.at(art::GumShadow, x(), y(), s);
        a.at(art::GumDust, x() - 2.8f * s, y() - 129.7f, s);
        const auto body = [&] { a.at(art::gum_body[clip], x(), y(), s, v.boss.t, flash); };
        // al salir del castillo el cuerpo va detras de piernas y tapa
        if (v.boss_age < 3) body();
        a.at(art::GumLegs, x(), y() + 1, s, -1, flash);
        a.at(art::gum_lid[clip], x() + 2 * s, y() + .9f, s, v.boss.t, flash);
        if (v.boss_age >= 3) body();
        // `headSpark`: encendida mientras escupe, apagada al girar (clips 5..8 = abierto)
        if (clip >= 5 && clip <= 8) a.at(art::GumSpark, x() + 38.9f * s, y() + 201.5f, s);
    }

    void waffle() const
    {
        const float s = face(), t = v.boss.t;
        switch (v.boss.clip)
        {
        case 1: a.at(art::WaffleTurn, x(), y(), s, t, flash); break;
        case 2:
            if (t < 9 * FRAME)
                a.at(art::WaffleTuck, x(), y(), s, t, flash);
            else
                a.at(art::WaffleTuckLoop, x(), y(), s, t - 9 * FRAME, flash);
            break;
        case 3:
            a.at(art::WaffleMouth, x(), y(), s, t, flash);
            for (int i = 0; i < 8; ++i)
                a.at(art::waffle_part[i], x() + v.waffle[i][0] * s, y() + v.waffle[i][1], s, t, flash);
            if (t < 5 * FRAME) a.at(art::WaffleBurst, x(), y(), s, t);
            if (t < 11 * FRAME) a.at(art::WaffleSplit, x(), y(), 1, t);
            break;
        case 4:
            a.at(art::WaffleReturn, x(), y(), s, t, flash);
            if (t < 13 * FRAME) a.at(art::WaffleReform, x(), y(), 1, t);
            break;
        default: a.at(art::WaffleFlap, x(), y(), s, t, flash);
        }
    }

    // `animator_level_baroness_candycorn` encadena cuatro clips: 32 + 7 + 4 + 7 cuadros.
    void candy() const
    {
        const float frame = std::fmod(v.boss.t * 24, 50.f);
        int id = art::CornTurnA;
        float from = 0;
        if (frame >= 43)
            id = art::CornTurnEnd, from = 43;
        else if (frame >= 39)
            id = art::CornTurnB, from = 39;
        else if (frame >= 32)
            id = art::CornBetween, from = 32;
        a.at(id, x(), y(), 1, (frame - from) * FRAME, flash);
    }

    // `Cupcake::Mode`: Up, Curl, Down, Flat, Hold, Start.
    void cupcake() const
    {
        static constexpr int POSE[] = {art::CakeUp,   art::CakeCurl, art::CakeFall,
                                       art::CakeFlat, art::CakeHold, art::CakeStart};
        a.at(POSE[std::min<int>(v.boss.clip, 5)], x(), y(), face(), v.boss.t, flash);
    }

    void jaw() const { a.at(v.boss.clip ? art::JawTurn : art::Jaw, x(), y(), face(), v.boss.t, flash); }

    // Vencido: `id` del minijefe, segundos desde que cayo y hacia donde miraba.
    void husk(int id, float px, float py, float t) const
    {
        const float s = v.husk_face < 0 ? -1.f : 1.f;
        switch (id)
        {
        case B_GUMBALL:
            // sigue rodando sin cabeza hasta salir
            a.at(art::GumShadow, px, py, s);
            a.at(art::GumLegs, px, py + 1, s);
            if (v.husk_turn < 9 * FRAME)
                a.at(art::GumBrokenTurn, px, py, -s, v.husk_turn);
            else
                a.at(art::GumBroken, px, py, s, t);
            if (t < 19 * FRAME) a.at(art::GumHead, px, py + 90, s, t);
            break;
        case B_WAFFLE:
            a.at(art::WaffleDead, px, py, s, t);
            a.at(art::WaffleDeadMouth, px, py, s, t);
            break;
        case B_CANDY:
            if (t < 12 * FRAME)
                a.at(art::CornDeathStart, px, py, 1, t);
            else
                a.at(art::CornDeath, px, py, 1, t - 12 * FRAME);
            break;
        case B_CUPCAKE: a.at(art::CakeDeath, px, py, s, t); break;
        case B_JAW: a.at(art::JawDeath, px, py, s, t * 1.2f); break;
        }
    }
};
}
