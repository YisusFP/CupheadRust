#pragma once
#include "render_clown_fx.h"

// Lo que Beppi cuelga, escupe y lanza.
namespace beppi
{
struct Props
{
    const Art &a;
    const ClownView &v;

    template <class Draw>
    void each(int kind, Draw draw) const
    {
        for (int i = 0; i < piece_count(v); ++i)
            if (v.pieces[i].kind == kind) draw(v.pieces[i]);
    }

    // Cabeza, foco y cuerpo van en ese orden; al girar es un solo sprite.
    void ducks() const
    {
        // Cada uno aletea desde que nacio, a la derecha de la pantalla: a 210 px/s, su `x` dice hace cuanto.
        const auto age = [](float x) { return std::max(0.f, (740 - x) / 210 + 4 * TICK); };
        each(CLOWN_PIECE_DUCK_HEAD, [&](const ClownPiece &p) {
            const float x = p.x + 33.6f;
            if (p.t <= 0) a.at(p.pink ? PinkBill : Bill, x, p.y + 112.48f, 1, age(x));
        });
        each(CLOWN_PIECE_BULB, [&](const ClownPiece &p) { a.at(Bulb, p.x + 3.08f, p.y + 7.3f, 1, p.vy < 0 ? p.t : 0.f); });
        each(CLOWN_PIECE_DUCK, [&](const ClownPiece &p) {
            const int clip = p.t > 0 ? (p.pink ? PinkSpin : Spin) : (p.pink ? PinkDuck : Duck);
            const float x = p.x + 1.9f;
            a.at(clip, x, p.y + 150.26f, 1, age(x));
        });
    }

    void shoes() const
    {
        each(CLOWN_PIECE_GREEN_SHOE, [&](const ClownPiece &p) { a.at(p.pink ? Pink : Emerald, p.x, p.y, 1, p.t); });
        each(CLOWN_PIECE_GOLD_SHOE, [&](const ClownPiece &p) {
            a.at(p.act == LEAVING ? Gold : p.act == FALLING ? GoldDown : GoldTop, p.x, p.y);
        });
    }

    void dogs() const
    {
        each(CLOWN_PIECE_DOG, [&](const ClownPiece &p) {
            const DogPose d = dog_pose(p);
            const float grown = 13 * FRAME;
            const bool intro = p.t < grown;
            const int clip = intro ? (p.pink ? PinkIntro : DogIntro) : (p.pink ? PinkDog : Dog);
            a.washed(.4f).at(clip, d.x, d.y, d.dir, intro ? std::max(0.f, p.t) : p.t - grown, p.flash, d.angle);
        });
    }

    void penguins() const
    {
        each(CLOWN_PIECE_PENGUIN, [&](const ClownPiece &p) {
            const float ground = 11 * FRAME, end = 13 * FRAME;
            const auto show = [&](int clip, float t) { a.washed(.6f).at(clip, p.vx, p.vy, 1, t, p.flash); };
            switch (p.act)
            {
            case LEAP: // antes de eso lo dibuja la boca
                if (p.t >= PENGUIN_IN_MOUTH) show(RollStart, p.t);
                break;
            case ROLL: p.t < ground ? show(RollGround, p.t) : show(Roll, p.t - ground); break;
            case IDLE: p.t < end ? show(RollEnd, p.t) : show(Penguin, p.t - end); break;
            case CLAP: show(Clap, p.t); break;
            }
        });
    }

    // Capa Effects: el destello de la palmada y las pelotas.
    void balls() const
    {
        each(CLOWN_PIECE_PENGUIN, [&](const ClownPiece &p) {
            if (p.act == CLAP && p.t >= 18 * FRAME && p.t < 28 * FRAME)
                a.at(Spark, p.vx, p.vy + 51, 1, p.t);
        });
        each(CLOWN_PIECE_BASEBALL, [&](const ClownPiece &p) {
            const float angle = -std::atan2(p.vy, p.vx) * 57.29578f;
            const float age = p.t + 20 * TICK; // con los 20 cuadros que espera quieta en las manos
            a.at(age < 8 / 30.f ? BallShoot : Ball, p.x, p.y, 1, age, false, angle);
            if (p.t < 0) return;
            // La estela se queda detras de donde salio.
            const float back = p.t + 33.4f / std::max(1.f, std::hypot(p.vx, p.vy));
            if (p.t < 11 * FRAME) a.at(BallFx, p.x - p.vx * back, p.y - p.vy * back, 1, p.t, false, angle + 90);
        });
    }

    // Las varillas van delante de la cara; los asientos, delante de las varillas.
    void swings(bool front) const
    {
        if (front)
        {
            each(CLOWN_PIECE_SEAT, [&](const ClownPiece &p) { a.at(Rod, p.x + 5.2f, p.y - 15, 1, -1, false, p.t); });
            each(CLOWN_PIECE_SEAT, [&](const ClownPiece &p) { a.at(Seat, p.x - 2.8f, p.y); });
            return;
        }
        each(CLOWN_PIECE_BACK_SEAT, [&](const ClownPiece &p) { a.at(RearSeat, p.x, p.y); });
        each(CLOWN_PIECE_BACK_SEAT, [&](const ClownPiece &p) { a.at(RearRod, p.x + 5.77f, p.y + 7.1f, 1, -1, false, -p.t); });
    }
};
}
