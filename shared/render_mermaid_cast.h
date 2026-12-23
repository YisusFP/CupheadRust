#pragma once
#include "mermaid_atlas.h"
#include "render_isle2.h"
#include <algorithm>
#include <cmath>

// Cala Maria en sus tres formas y sus anguilas. El core dice que hace cada una y desde cuando; aqui solo se elige el
// clip. Quien va delante de quien lo decide render_mermaid.cpp.
namespace mermaid_cast
{
using isle2::Art;
using namespace mermaid_art;

// `queen::Act`, `merdusa::Act`, `head::Act` y los estados de una anguila del core.
enum Queen { Q_INTRO, Q_IDLE, Q_YELL, Q_SUMMON, Q_FISH, Q_TRANSFORM, Q_GONE };
enum Merdusa { M_OFF, M_INTRO, M_IDLE, M_ZAP_START, M_ZAP, M_ZAP_END, M_DEAD };
enum Head { H_OFF, H_INTRO, H_IDLE, H_ATTACK, H_REST, H_DEAD };
enum Eel { E_WAIT, E_RISE, E_SETTLE, E_IDLE, E_ATTACK, E_RECOVER, E_LEAVE, E_SINK };

constexpr float EEL_DX = 59.f, EEL_DY = -60.f; // `EEL_BOX`: centro de la caja respecto del sprite
constexpr float PART_WAIT = 1.75f;

inline float length(int clip) { return clips[clip].count / clips[clip].fps; }
// Cuadro `t` segundos despues de empezar un clip que solo se ve una vez (en Unity muchos estan en bucle).
inline float held(int clip, float t) { return std::max(0.f, std::min(t, (clips[clip].count - .5f) / clips[clip].fps)); }

struct Actors
{
    const Art &a;
    const MermaidView &v;
    bool lit;  // el destello de golpe esta encendido
    float ko;  // segundos desde el K.O. (< 0: sigue viva); el core ya no avanza los relojes de sus actos

    void once(int clip, float x, float y, float t, bool flash = false, float sx = 1) const
    {
        a.at(clip, x, y, sx, held(clip, t), flash);
    }

    void queen() const
    {
        const float x = v.x, y = v.y, t = v.act_t, pt = v.queen_pt;
        switch (v.queen_act)
        {
        case Q_INTRO: once(Intro, x, y, t, lit); break;
        case Q_IDLE: a.at(Idle, x, y, 1, t, lit); break;
        case Q_YELL: yell(x, y, pt); break;
        case Q_SUMMON:
            if (v.queen_phase == 0) once(SummonStart, x, y, pt, lit);
            else if (v.queen_phase == 3) once(SummonEnd, x, y, pt, lit);
            else a.at(SummonLoop, x, y, 1, pt, lit);
            break;
        case Q_FISH: fish(x, y, pt); break;
        case Q_TRANSFORM: transform(x, y, t); break;
        default: break;
        }
    }

    void yell(float x, float y, float pt) const
    {
        switch (v.queen_phase)
        {
        case 0: once(YellStart, x, y, pt, lit); break;
        case 1: a.at(AnticipationLoop, x, y, 1, pt, lit); break;
        case 2: once(AnticipationEnd, x, y, pt, lit); break;
        case 3:
            a.at(YellAttack, x, y, 1, pt, lit);
            a.at(YellTop, x, y, 1, pt);
            break;
        case 4: once(YellBack, x, y, pt, lit); break;
        default: once(YellEnd, x, y, pt, lit); break;
        }
    }

    // Cada pez tiene sus propios clips con la sirena entera sujetandolo.
    void fish(float x, float y, float pt) const
    {
        const bool homer = v.fish == 2;
        const auto pick = [homer](int spread, int other) { return homer ? other : spread; };
        switch (v.queen_phase)
        {
        case 0: once(Tuckdown, x, y, pt, lit); break;
        case 1: a.at(TuckdownLoop, x, y, 1, pt, lit); break;
        case 2: break; // bajo el agua cambiando de pez
        case 3: a.at(pick(SpreadIdle, HomerIdle), x, y, 1, pt, lit); break;
        case 4: once(pick(SpreadStart, HomerStart), x, y, pt, lit); break;
        case 5:
        {
            const int attack = pick(SpreadAttack, HomerAttack), repeat = pick(SpreadRepeat, HomerRepeat);
            if (pt < length(attack)) once(attack, x, y, pt, lit);
            else if (pt < length(attack) + length(repeat)) once(repeat, x, y, pt - length(attack), lit);
            else a.at(pick(SpreadIdle, HomerIdle), x, y, 1, pt, lit);
            break;
        }
        case 7:
            a.at(pick(SpreadLaunchLoop, HomerLaunchLoop), x, y, 1, pt, lit);
            a.at(pick(SpreadLoopTop, HomerLoopTop), x, y, 1, pt);
            break;
        default:
            once(pick(SpreadLaunch, HomerLaunch), x, y, pt, lit);
            once(FishBody, x, y, pt, lit);
            once(pick(SpreadLaunchTop, HomerLaunchTop), x, y, pt);
            break;
        }
    }

    // Las dos anguilas que se le desprenden van delante, colgando a los lados.
    void transform(float x, float y, float t) const
    {
        once(Transform, x, y, t, lit);
        const float after = t - length(Transform);
        const float ey = y - 299;
        if (after < 0)
        {
            once(TransformLeft, x - 229, ey, t, false, -1);
            once(TransformRight, x + 229, ey, t);
        }
        else
        {
            a.at(SinkLeft, x - 229, ey, -1, after);
            a.at(SinkRight, x + 229, ey, 1, after);
        }
    }

    void beam() const
    {
        if (v.merdusa_act != M_ZAP) return;
        const float x = v.merdusa_x - 833, y = v.merdusa_y - 30;
        once(BeamBottom, x, y, v.merdusa_t);
        once(Beam, x, y, v.merdusa_t);
    }

    void merdusa() const
    {
        const float x = v.merdusa_x, y = v.merdusa_y, t = v.merdusa_t;
        if (ko >= 0 && v.merdusa_act != M_OFF) // `DieEasyMode`: en Simple muere como Medusacabeza
        {
            a.at(MerdusaEasyDeath, x, y, 1, ko);
            return;
        }
        switch (v.merdusa_act)
        {
        case M_INTRO: once(MerdusaIntro, x, y, t, lit); break;
        case M_IDLE: a.at(MerdusaIdle, x, y, 1, t, lit); break;
        case M_ZAP_START: once(ZapStart, x, y, t, lit); break;
        case M_ZAP: a.at(ZapLoop, x, y, 1, t, lit); break;
        case M_ZAP_END: once(ZapEnd, x, y, t, lit); break;
        case M_DEAD: a.at(MerdusaEasyDeath, x, y, 1, t); break;
        default: break;
        }
    }

    // El cuerpo sin cabeza y los dos brazos, que se hunden cada uno por su lado.
    void parts() const
    {
        if (!v.body_on) return;
        const float fall = std::max(0.f, v.body_t - PART_WAIT);
        a.at(Body, v.body_x, v.body_y, 1, v.body_t);
        const float x0 = v.body_x + 300 * fall, y0 = v.body_y + 100 * fall;
        a.at(LeftArm, x0 - 4, y0 - 16 - 200 * fall, 1, v.body_t);
        a.at(RightArm, x0 + 3, y0 - 8 - 250 * fall, 1, v.body_t);
    }

    void head() const
    {
        const float x = v.head_x, y = v.head_y, t = v.head_t;
        if (v.head_act == H_OFF) return;
        if (ko >= 0 || v.head_act == H_DEAD)
        {
            if (ko < length(HeadDeath)) once(HeadDeath, x, y, std::max(0.f, ko));
            else a.at(HeadDeathLoop, x, y, 1, ko);
            return;
        }
        if (v.head_act == H_ATTACK)
        {
            const int clip = v.head_attack == 0 ? HeadSkull : v.head_attack == 1 ? HeadBlastAttack : HeadBoth;
            once(clip, x, y, t, lit);
        }
        else
            a.at(HeadIdle, x, y, 1, -1, lit);
    }

    // `p` es la caja de la anguila; su sprite cuelga de la esquina.
    void eel(const MermaidPiece &p) const
    {
        const float x = p.x - EEL_DX, y = p.y - EEL_DY;
        const bool flash = p.flash != 0;
        switch (p.variant & 15)
        {
        case E_RISE: a.at(EelRise, x, y, 1, p.t, flash); break;
        case E_SETTLE: once(EelIntro, x, y, length(EelIntro) - p.t, flash); break;
        case E_IDLE: a.at(EelIdle, x, y, 1, -1, flash); break;
        case E_ATTACK: once(EelAttack, x, y, length(EelAttack) - p.t, flash); break;
        case E_RECOVER: once(EelRecover, x, y, length(EelRecover) - p.t, flash); break;
        case E_LEAVE: once(EelLeave, x, y, length(EelLeave) - p.t, flash); break;
        case E_SINK: a.at(EelSink, x, y, 1, p.t, flash); break;
        default: break;
        }
    }

    // Orden de la escena: 0, 2 y 1 por detras de la Medusacabeza; 7 delante; 3 a 6 en el frente.
    void eels(const int *order, int n) const
    {
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < v.n_pieces; ++i)
                if (v.pieces[i].kind == 33 && (v.pieces[i].variant >> 4) == order[k]) eel(v.pieces[i]);
    }

    // Salpicaduras de los eventos `RightSplash`/`LeftSplash` del clip de reposo, y la estela en el agua.
    void splashes(float x) const
    {
        constexpr float PERIOD = 4.f / 3.f;
        static constexpr float AT[] = {0.f, .25f, .625f, .9583f};
        for (int i = 0; i < 4; ++i)
        {
            const float age = std::fmod(v.act_t - AT[i] + PERIOD, PERIOD);
            const int clip = i & 1 ? HipSplashL : HipSplashR;
            if (v.act_t >= AT[i] && age < length(clip)) once(clip, x + 58, -172, age);
        }
    }
};
}
