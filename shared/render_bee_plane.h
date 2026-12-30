#pragma once
#include "render_bee_boss.h"

// La reina hecha avion (capa Player, ordenes 95 a 102): va por delante del jugador.
namespace bee_cast
{
struct Airplane
{
    const Art &a;
    const BeeView &v;
    float now;
    bool lit;

    void part(int clip, float t, float sx = 1, bool flash = false) const
    {
        a.at(clip, v.plane_x, v.plane_y, sx, t, flash);
    }

    // Volando recto: aro del cuello, helice, fuselaje, los dos motores y el parpadeo. El motor que dispara cambia de
    // clip y ensena el aro de atras.
    void idle() const
    {
        const float shot = v.plane_t / 60.f;
        part(Backer, now);
        part(Prop, now);
        part(Plane, now, 1, lit);
        for (int side = 0; side < 2; ++side)
        {
            const int clip = side ? ShootR : ShootL;
            if ((v.pylons >> side & 1) && shot < length(clip))
            {
                part(side ? ShootRBack : ShootLBack, held(clip, shot));
                part(clip, held(clip, shot), 1, lit);
            }
            else part(side ? PylonR : PylonL, now, 1, lit);
        }
        const float turn = length(Plane);
        const int eye = bee_stage::blink(int(now / turn));
        const float t = std::fmod(now, turn);
        if (eye && (t >= 18 / 24.f) == (eye == 2)) part(Blink, t);
    }

    // El brazo de la sierra: todo va en el mismo dibujo, en espejo si las sierras salen por la izquierda.
    void saw() const
    {
        const float side = v.plane_right ? 1.f : -1.f, t = v.plane_t / 60.f;
        if (v.plane_flight == SAW_START) part(SawStart, held(SawStart, t), side, lit);
        else if (v.plane_flight == SAW_MOVE || v.plane_flight == SAW_WARN) part(SawAnti, t, side, lit);
        else if (v.plane_flight == SAW_END)
        {
            // SawEnd cuadros 1..20 ya traen el brazo replegandose horneado; SawEndArm solo va en 0 (risa) y 21 (idle).
            const int f = int(held(SawEnd, t) * 24.f);
            if (f == 0 || f >= 21) part(SawEndArm, held(SawEndArm, t), side, lit);
            part(SawEnd, held(SawEnd, t), side, lit);
        }
        else if (v.plane_t < 30) part(SawContinue, held(SawContinue, t), side, lit);
        else
        {
            part(SawArm, t - .5f, side, lit);
            part(SawLoop, t - .5f, side, lit);
        }
    }

    void death() const
    {
        const float t = v.ko_t / 60.f, side = v.plane_right ? 1.f : -1.f;
        if (t >= 16 / 24.f) part(DeathHead, t - 16 / 24.f, side);
        if (t < length(DeathStart)) part(DeathStart, held(DeathStart, t), side);
        else part(Death, t - length(DeathStart), side);
    }

    void draw() const
    {
        switch (v.plane_flight)
        {
        case AWAY: break;
        case SAW_START: case SAW_MOVE: case SAW_WARN: case SWIPE: case SWIPE_HOLD: case SAW_END: saw(); break;
        case DEAD: death(); break;
        default: idle(); break;
        }
    }
};
}
