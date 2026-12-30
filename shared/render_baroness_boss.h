// Los cinco minijefes, vivos y vencidos, cada uno con su `Animator`.
//
// Unity los reparte en capas: al salir van en `Background` (detras de las almenas) y a los 3 s pasan a `Enemies`; las
// piernas y la tapa del chiclero se quedan en `Background` y los trozos del waffle van en `Default`.
#pragma once
#include "baroness_art.h"
#include "baroness_ids.h"
#include "render_isle2.h"

namespace bonbon
{
using isle2::Art;
namespace art = baroness_art;

constexpr SDL_Color CORN_FLASH = {199, 249, 255, 160};

// Un dibujo con otra transparencia (`SpriteRenderer.color.a`).
template <typename F> void faded(const Art &a, float alpha, F draw)
{
    const auto set = [&a](Uint8 v)
    {
        for (int i = 0; i < art::pages; ++i)
            if (a.pages[i].tex) SDL_SetTextureAlphaMod(a.pages[i].tex, v);
    };
    set(Uint8(255 * alpha));
    draw();
    set(255);
}

struct Boss
{
    const Art &a;
    const BaronessView &v;
    bool flash;

    // El hijo `Baroness_Waffle_Trail` de cada trozo: donde va y cuantos grados gira.
    struct Trail { float x, y, turn; };
    static constexpr Trail TRAILS[8] = {{-56.4f, 34.9f, 45},   {68.3f, 34.2f, -45},  {-54.4f, -70.3f, 135},
                                        {59.3f, -71.9f, -135}, {7, 17.4f, 0},        {-44.8f, -20.9f, 90},
                                        {54, -29.7f, -90},     {1.4f, -61.6f, 180}};
    static constexpr float DIRS[8][2] = {{-1, 1}, {1, 1}, {-1, -1}, {1, -1}, {0, 1}, {-1, 0}, {1, 0}, {0, -1}};

    float x() const { return v.boss_x; }
    float y() const { return v.boss_y; }
    float face() const { return v.boss_face < 0 ? -1.f : 1.f; }
    int clip() const { return std::min<int>(v.boss.clip, 10); }
    bool apart() const { return v.boss_id == B_WAFFLE && v.boss.clip == 3; }

    void draw() const
    {
        switch (v.boss_id)
        {
        case B_GUMBALL: // el cuerpo y la tapa aparecen un poco despues que las piernas
            if (v.boss_age >= .22f) a.washed(.5f).at(art::gum_body[clip()], x(), y(), face(), v.boss.t, flash);
            break;
        case B_WAFFLE: waffle(a.washed(.4f)); break;
        case B_CANDY: candy(); break;
        case B_CUPCAKE: cupcake(a.washed(.5f)); break;
        case B_JAW:
            a.washed(.4f).at(v.boss.clip ? art::JawTurn : art::Jaw, x(), y(), face(), v.boss.t, flash);
            break;
        }
    }

    // `Background`: lo del chiclero que no es el cuerpo, y las nubes del waffle al partirse y al juntarse.
    void behind() const
    {
        const float s = face(), t = v.boss.t;
        if (v.boss_id == B_GUMBALL)
        {
            const Art b = a.washed(.5f);
            b.at(art::GumShadow, x(), y(), s);
            b.at(art::GumLegs, x(), y() + 1, s, -1, flash);
            if (v.boss_age >= .22f) b.at(art::gum_lid[clip()], x() + 2 * s, y() + .9f, s, t, flash);
        }
        if (!apart()) return;
        // `randomRotation`; el waffle no se mueve mientras ataca. La segunda sale cuando vuelve la primera tanda
        const float turn = std::fmod(std::fabs(x()) * 7.3f + std::fabs(y()) * 3.1f, 360.f), back = t - 46 / 60.f;
        if (t < 11 * FRAME) a.at(art::WaffleSplit, x(), y() - 20, 1, t, false, turn);
        if (back >= 0 && back < 13 * FRAME) a.at(art::WaffleReform, x(), y() - 20, 1, back, false, turn);
    }

    void waffle(const Art &b) const
    {
        const float s = face(), t = v.boss.t;
        switch (v.boss.clip)
        {
        case 1: b.at(art::WaffleTurn, x(), y(), s, t, flash); break;
        case 2:
            if (t < 9 * FRAME)
                b.at(art::WaffleTuck, x(), y(), s, t, flash);
            else
                b.at(art::WaffleTuckLoop, x(), y(), s, t - 9 * FRAME, flash);
            break;
        case 3: break; // `parts`
        case 4: b.at(art::WaffleReturn, x(), y(), s, t, flash); break;
        default: b.at(art::WaffleFlap, x(), y(), s, t, flash);
        }
    }

    // `Default`: las estelas de los trozos rectos van hasta atras, luego las de las diagonales y luego los trozos.
    void trails(bool diagonal) const
    {
        const int n = v.boss.out[diagonal ? 0 : 1];
        if (!apart() || !n) return;
        const float s = face();
        for (int k = 0; k < 4; ++k)
        {
            const int i = k + (diagonal ? 0 : 4);
            const Trail &c = TRAILS[i];
            const float px = x() + (v.waffle[i][0] + c.x) * s, py = y() + v.waffle[i][1] + c.y, turn = -c.turn * s;
            // `Trail` empieza en un punto al azar, y al volver se apaga
            if (n <= 46)
                a.at(art::WaffleTrail, px, py, s, float(n - 1) / 60 + .07f * float((k * 5 + i) % 6), false, turn);
            else if (n <= 46 + 8)
                a.at(art::WaffleTrailDie, px, py, s, float(n - 47) / 60, false, turn);
        }
    }
    void parts() const
    {
        if (!apart()) return;
        const float s = face(), t = v.boss.t;
        a.washed(.4f).at(art::WaffleMouth, x(), y(), s, t, flash);
        const Art b = a.washed(.5f);
        for (int i = 0; i < 8; ++i)
            b.at(art::waffle_part[i], x() + v.waffle[i][0] * s, y() + v.waffle[i][1], s, t, flash);
    }

    // `Effects`: el polvo de las ruedas y las chispas de la cabeza, solo mientras escupe.
    void sparks() const
    {
        if (v.boss_id != B_GUMBALL) return;
        dust(x(), y(), face());
        if (v.boss.out[0]) a.at(art::GumSpark, x() + 38.9f * face(), y() + 201.5f, face());
    }
    void dust(float px, float py, float s) const
    {
        faded(a, .566f, [&] { a.at(art::GumDust, px - 2.8f * s, py - 129.7f, s); });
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
        corn().at(id, x(), y(), 1, (frame - from) * FRAME, flash);
    }
    // El maiz y los maices chicos destellan mas claro que los demas.
    Art corn() const
    {
        Art b = a.washed(.6f);
        b.tint = CORN_FLASH;
        return b;
    }

    // `Cupcake::Mode`: Up, Curl, Down, Flat, Hold, Start.
    void cupcake(const Art &b) const
    {
        static constexpr int POSE[] = {art::CakeUp,   art::CakeCurl, art::CakeFall,
                                       art::CakeFlat, art::CakeHold, art::CakeStart};
        b.at(POSE[std::min<int>(v.boss.clip, 5)], x(), y(), face(), v.boss.t, flash);
    }

    // Vencido: `p.variant` es el minijefe y `p.t`, los segundos desde que cayo.
    void husk(const BaronessPiece &p) const
    {
        const float s = v.husk_face < 0 ? -1.f : 1.f, t = p.t;
        switch (p.variant)
        {
        case B_GUMBALL: // sigue rodando sin cabeza hasta salir
        {
            const Art b = a.washed(.5f);
            if (v.husk_turn < 9 * FRAME)
                b.at(art::GumBrokenTurn, p.x, p.y, -s, v.husk_turn, p.lit);
            else
                b.at(art::GumBroken, p.x, p.y, s, t, p.lit);
            break;
        }
        case B_WAFFLE: // un segundo sacudiendose; luego salen los trozos y al final truena la boca
            if (t < 61 / 60.f) a.washed(.4f).at(art::WafflePain, p.x, p.y, s, t, p.lit);
            break;
        case B_CANDY:
            if (t < 12 * FRAME)
                corn().at(art::CornDeathStart, p.x, p.y, 1, t, p.lit);
            else
                corn().at(art::CornDeath, p.x, p.y, 1, t - 12 * FRAME, p.lit);
            break;
        case B_CUPCAKE: a.at(art::CakeDeath, p.x, p.y, s, t); break;
        case B_JAW: a.washed(.4f).at(art::JawDeath, p.x, p.y, s, t * 1.2f, p.lit); break;
        }
    }
    void husk_behind(const BaronessPiece &p) const
    {
        if (p.variant != B_GUMBALL) return;
        const float s = v.husk_face < 0 ? -1.f : 1.f;
        a.at(art::GumShadow, p.x, p.y, s);
        a.at(art::GumLegs, p.x, p.y + 1, s);
    }
    void husk_default(const BaronessPiece &p) const
    {
        const float s = v.husk_face < 0 ? -1.f : 1.f, t = p.t;
        if (p.variant == B_GUMBALL && t < 19 * FRAME) a.washed(.6f).at(art::GumHead, p.x, p.y + 90, s, t, p.lit);
        if (p.variant != B_WAFFLE || t < 1) return;
        const float far = 700 * (t - 1);
        for (int i = 0; i < 8; ++i)
            a.at(art::waffle_part[i], p.x + DIRS[i][0] * far * s, p.y + DIRS[i][1] * far, s, t);
        const float boom = t - 70 / 60.f;
        if (boom >= 0 && boom < 21 * FRAME) a.at(art::WaffleDeadMouth, p.x, p.y, s, boom);
    }
};
}
