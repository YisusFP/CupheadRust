#pragma once
#include "mermaid_art.h"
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
    float beam_x; // x de la Medusacabeza al soltar el rayo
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
        case Q_IDLE:
            a.at(Idle, x, y, 1, t, lit);
            blink(Blink, x, y, t, 0b100010100, 9);
            break;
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
            break;
        default:
            once(pick(SpreadLaunch, HomerLaunch), x, y, pt, lit);
            once(FishBody, x, y, pt, lit);
            break;
        }
    }

    // `Overlay` y `*FishOverlay` (orden 2): la boca y las manos van por delante de lo que sale de ella (orden 1).
    void queen_over() const
    {
        const float x = v.x, y = v.y, pt = v.queen_pt;
        const bool homer = v.fish == 2;
        if (v.queen_act == Q_YELL && v.queen_phase == 3) a.at(YellTop, x, y, 1, pt, lit);
        if (v.queen_act != Q_FISH || v.queen_phase < 6) return;
        if (v.queen_phase == 7) a.at(homer ? HomerLoopTop : SpreadLoopTop, x, y, 1, pt, lit);
        else once(homer ? HomerLaunchTop : SpreadLaunchTop, x, y, pt, lit);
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
        if (v.merdusa_act != M_ZAP || v.dead) return; // en Simple el K.O. puede llegar a mitad del rayo
        // no la sigue: se queda donde estaba al empezar. En el atlas va a media resolucion.
        const float x = beam_x - 833, y = v.merdusa_y - 30;
        a.at(BeamBottom, x, y, clip_scale[BeamBottom], held(BeamBottom, v.merdusa_t));
        a.at(Beam, x, y, clip_scale[Beam], held(Beam, v.merdusa_t));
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
        case M_IDLE:
            a.at(MerdusaIdle, x, y, 1, t, lit);
            blink(MerdusaBlink, x, y, t, 0b10100, 5);
            break;
        case M_ZAP_START: once(ZapStart, x, y, t, lit); break;
        case M_ZAP: a.at(ZapLoop, x, y, 1, t, lit); break;
        case M_ZAP_END: once(ZapEnd, x, y, t, lit); break;
        case M_DEAD: a.at(MerdusaEasyDeath, x, y, 1, t); break;
        default: break;
        }
    }

    // El cuerpo sin cabeza y los dos brazos, que se hunden cada uno por su lado: el derecho, por delante de la cabeza.
    void parts() const
    {
        if (!v.body_on) return;
        a.at(Body, v.body_x, v.body_y + bob(v.body_t), 1, v.body_t);
        arm(LeftArm, -4, -16, 200, 20);
    }
    void right_arm() const
    {
        if (v.body_on) arm(RightArm, 3, -8, 250, 0);
    }
    // `FlyingMermaidLevelFloater` de los trozos: 10 px una vez por segundo, a 24 cuadros por segundo.
    static float bob(float t) { return 10 * (1 - std::cos(6.2831853f * std::floor(t * 24) / 24)); }
    // Los brazos dejan de mecerse al empezar a hundirse; el izquierdo ademas gira (`rotationSpeed`).
    void arm(int clip, float dx, float dy, float speed, float spin) const
    {
        const float fall = std::max(0.f, v.body_t - PART_WAIT);
        a.at(clip, v.body_x + 300 * fall + dx, v.body_y + (100 - speed) * fall + dy + bob(std::min(v.body_t, PART_WAIT)),
             1, v.body_t, false, spin * fall);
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
        const Art b = a.washed(.3f); // `mat_boss_screen_30`
        if (v.head_act == H_ATTACK)
        {
            const int clip = v.head_attack == 0 ? HeadSkull : v.head_attack == 1 ? HeadBlastAttack : HeadBoth;
            b.at(clip, x, y, 1, held(clip, t), lit);
        }
        else
            b.at(HeadIdle, x, y, 1, t, lit); // su reloj: el ataque sale justo al acabar la vuelta
    }

    // `p` es la caja de la anguila; su sprite cuelga de la esquina.
    void eel(const MermaidPiece &p) const
    {
        const float x = p.x - EEL_DX, y = p.y - EEL_DY;
        const bool flash = p.flash != 0;
        const Art b = a.washed(.6f); // `mat_boss_screen_60`
        switch (p.variant & 15)
        {
        case E_RISE: b.at(EelRise, x, y, 1, p.t, flash); break;
        case E_SETTLE: b.at(EelIntro, x, y, 1, held(EelIntro, length(EelIntro) - p.t), flash); break;
        case E_IDLE:
        {
            // le queda un numero entero de vueltas al llegar a 0
            const float turn = length(EelIdle);
            b.at(EelIdle, x, y, 1, std::max(0.f, std::ceil(p.t / turn - .001f) * turn - p.t), flash);
            break;
        }
        case E_ATTACK: b.at(EelAttack, x, y, 1, held(EelAttack, length(EelAttack) - p.t), flash); break;
        case E_RECOVER: b.at(EelRecover, x, y, 1, held(EelRecover, length(EelRecover) - p.t), flash); break;
        case E_LEAVE: b.at(EelLeave, x, y, 1, held(EelLeave, length(EelLeave) - p.t), flash); break;
        case E_SINK: b.at(EelSink, x, y, 1, p.t, flash); break;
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

    // `BlinkMaybe`: parpadea una de cada pocas vueltas del reposo (2 a 4 la sirena, 2 o 3 la Medusacabeza); `turns`
    // marca cuales de cada `cycle`. Su evento llega a .0417 s de cada vuelta.
    void blink(int clip, float x, float y, float t, unsigned turns, int cycle) const
    {
        const int turn = int(std::max(0.f, t - .0417f) / length(clip));
        const Art b = clip == MerdusaBlink ? a.washed(Art::WASH_OVERLAY) : a; // `mat_boss_overlay_100`
        if (turns >> turn % cycle & 1u) b.at(clip, x, y, 1, t, lit);
    }

    // Eventos `RightSplash` y `LeftSplash` del reposo de cada forma. Van en Default: por detras de su cuerpo.
    void hip_splashes() const
    {
        static constexpr float QUEEN[] = {0, .25f, .625f, .9583f}, MERDUSA[] = {.7917f, .375f};
        if (v.queen_act == Q_IDLE) hips(QUEEN, 4, length(Idle), v.act_t, v.x + 58, v.y - 292);
        if (v.merdusa_act == M_IDLE && ko < 0) hips(MERDUSA, 2, length(MerdusaIdle), v.merdusa_t, v.merdusa_x + 57, v.merdusa_y - 312);
    }

    void hips(const float *at, int n, float period, float t, float x, float y) const
    {
        for (int i = 0; i < n; ++i)
        {
            const int clip = i & 1 ? HipSplashL : HipSplashR;
            const float age = std::fmod(t - at[i] + period, period);
            if (t >= at[i] && age < length(clip)) once(clip, x, y, age);
        }
    }

    // La ola que rompe contra su cintura es hija de cada forma y sube y baja con ella.
    void wakes() const
    {
        if (v.queen_act != Q_GONE) a.at(Wake, v.x + 58, v.y - 312);
        if (v.merdusa_act != M_OFF) a.at(Wake, v.merdusa_x + 58, v.merdusa_y - 312);
    }
};
}
