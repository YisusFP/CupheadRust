#pragma once
#include "render_mouse_can.h"

// El gato mecanico (fase 3): cuerpo, cabeza, cola, zarpas y fantasmas.
namespace mouse_cast
{
// `HeadClip`, `PawClip` y `GhostClip` del core.
enum HeadAct { SCRIPTED, HEAD_IDLE, HEAD_BACK, CLAW_START, CLAW, CLAW_END, JAIL_START, JAIL, JAIL_END };
enum PawAct { PAW_HIDDEN, PAW_RAISE, PAW_SLAP, PAW_HIT, PAW_LEAVE_START, PAW_LEAVE };
enum GhostAct { GHOST_INTRO, GHOST_IDLE_A, GHOST_IDLE_B, GHOST_START, GHOST_LOOP, GHOST_FIRE, GHOST_DEATH };

struct Cat : Player
{
    using Player::Player;
    bool on() const { return v.stage == 4 && (v.dead || v.cat_t >= 90); }
    float ko() const { return secs(v.ko_t); }
    float now() const { return secs(v.clock); }

    // Background, -1999 a -1912: detras de la pared mientras no la rompe.
    void draw() const
    {
        if (!on()) return;
        if (v.dead)
        {
            loop(DeadBody, 14, 70, 1, ko());
            if (ko() < clip_len(DeadHead)) once(DeadHead, 14, 70, 1, ko(), lit);
            return;
        }
        if (v.cat_t < mouse_stage::CAT_INTRO)
        {
            once(CatRise, 45, 200, 1, secs(v.cat_t - 90)); // solo una silueta: sin cola ni brazos
            return;
        }
        // la cola se refleja en la mitad de sus clips
        const bool switching = v.tail & 1;
        const float side = v.tail == 2 || v.tail == 3 ? -1.f : 1.f;
        if (switching) once(TailSwitch, 14 * side, 70, side, secs(v.tail_t));
        else loop(TailIdle, 14 * side, 70, side, secs(v.tail_t));

        loop(Body, 14, 70, 1, now()); // solo la cabeza destella
        const bool claw = v.head_clip >= CLAW_START && v.head_clip <= CLAW_END;
        if (!(claw && v.head_flip > 0)) loop(ArmL, 14, 70, 1, now());
        if (!(claw && v.head_flip < 0)) loop(ArmR, 14, 70, 1, now());
        head();
    }

    void head() const
    {
        const float x = v.head_x * v.head_flip, y = v.head_y, side = v.head_flip, t = secs(v.head_t);
        const float angle = -v.head_angle * side; // el espejo invierte el giro
        switch (v.head_clip)
        {
        case SCRIPTED:
        {
            const float enter = (v.cat_t - mouse_stage::CAT_INTRO) / 60.f + .0003f;
            if (enter >= 0) once(CatEnter, 14, 70, 1, enter, lit);
            break;
        }
        case HEAD_BACK: once(HeadBack, x, y, side, t, lit, angle); break;
        case CLAW_START: once(ClawStart, x, y, side, t, lit, angle); break;
        case CLAW: loop(Claw, x, y, side, t, lit, angle); break;
        case CLAW_END: once(ClawEnd, x, y, side, t, lit, angle); break;
        case JAIL_START: once(JailStart, x, y, side, t, lit); break;
        case JAIL: loop(JailLoop, x, y, side, t, lit); break;
        case JAIL_END: once(JailEnd, x, y, side, t, lit); break;
        default: once(HeadIdle, x, y, side, t, lit); break;
        }
    }

    // Background, -1901: los parpados van por delante de la pared.
    void blink() const
    {
        if (!on() || v.dead || !v.blinking) return;
        once(v.head_clip == HEAD_BACK ? BlinkBack : Blink, v.head_x * v.head_flip, v.head_y, v.head_flip,
             secs(v.head_t), lit);
    }

    // Projectiles, 500: la cabeza que atraviesa la pared. Al morir baja a Enemies.
    void front() const
    {
        const float t = (v.cat_t - mouse_stage::CAT_INTRO) / 60.f + .0003f;
        if (!on() || v.dead || t < 0 || t >= clip_len(CatBreakL)) return;
        once(CatBreakL, 14, 70, 1, t), once(CatBreakR, 14, 70, 1, t);
    }

    void fallen() const
    {
        if (!on() || !v.dead) return;
        const float start = clip_len(DeadFront);
        if (ko() >= start) { loop(DeadLoop, 14, 70, 1, ko() - start); return; }
        once(DeadFront, 14, 70, 1, ko());
        once(DeadDust, 14, 0, 1, ko());
    }

    // Projectiles, 0.
    void paw() const
    {
        if (v.stage != 4 || v.paw_clip == PAW_HIDDEN) return;
        const float side = v.paw_left ? 1.f : -1.f, x = v.paw_x * side, t = secs(v.paw_t);
        switch (v.paw_clip)
        {
        case PAW_RAISE: once(PawRaise, x, 0, side, t); break;
        case PAW_SLAP: once(PawSlap, x, 0, side, t); break;
        case PAW_HIT: once(PawHit, x, 0, side, t); break;
        case PAW_LEAVE_START: once(PawLeaveStart, x, 0, side, t); break;
        default: loop(PawLeave, x, 0, side, t); break;
        }
    }
};

struct Props : Player
{
    using Player::Player;
    template <class Fn> void each(int kind, Fn fn) const
    {
        for (int i = 0; i < v.n_sprites; ++i)
            if (v.sprites[i].kind == kind) fn(v.sprites[i], secs(v.sprites[i].t));
    }

    // Default, 3.
    void springs() const
    {
        each(MOUSE_SPRING, [&](const MouseSprite &s, float t) {
            static constexpr int CLIP[] = {-1, SpringFlip, SpringLand, SpringBoil, SpringLaunch, SpringDeath};
            if (s.state == 1 || s.state == 3) loop(CLIP[s.state], s.x, s.y, 1, t);
            else if (s.state < 6 && CLIP[s.state] >= 0) once(CLIP[s.state], s.x, s.y, 1, t);
        });
    }

    // Enemies, 0.
    void ghosts() const
    {
        each(MOUSE_GHOST, [&](const MouseSprite &s, float t) {
            const float side = s.variant ? -1.f : 1.f;
            int clip = GhostIdleA;
            switch (s.state)
            {
            case GHOST_INTRO: clip = GhostIntro; break;
            case GHOST_IDLE_B: clip = GhostIdleB; break;
            case GHOST_START: clip = s.pink ? PinkStart : BlueStart; break;
            case GHOST_LOOP: loop(s.pink ? PinkLoop : BlueLoop, s.x, s.y, side, t, s.flash); return;
            case GHOST_FIRE: clip = s.pink ? PinkFire : BlueFire; break;
            case GHOST_DEATH: clip = GhostDeath; break;
            default: break;
            }
            once(clip, s.x, s.y, side, t, s.flash, -s.angle);
        });
    }

    // Projectiles (3), 800: el fuego que corre por el suelo. El de la derecha es el mismo dibujo girado media vuelta.
    void fires() const
    {
        each(MOUSE_CHERRY, [&](const MouseSprite &s, float t) {
            if (s.state != 3) return;
            const float intro = clip_len(FireIntro);
            const bool first = t < intro;
            const int clip = first ? FireIntro : s.variant ? FireRight : FireLeft;
            a.at(clip, s.x, s.y, .6f, first ? t : std::fmod(t - intro, clip_len(FireLeft)), false, s.variant ? 180.f : 0);
        });
    }

    // Capa siguiente a Projectiles (4): bombas, bolas y tablas.
    void shots() const
    {
        each(MOUSE_CATAPULT_BALL, [&](const MouseSprite &s, float t) {
            loop(BallBolt + std::min<int>(s.variant, 4), s.x, s.y, 1, t, false, -s.angle);
        });
        each(MOUSE_DEBRIS, [&](const MouseSprite &s, float t) { loop(WoodA + s.variant % 3, s.x, s.y, 1, t); });
        each(MOUSE_FX, [&](const MouseSprite &s, float t) {
            if (s.state == 1) a.at(Cloud, s.x, s.y, .52f, std::min(t, clip_len(Cloud) - .01f));
            else if (s.state == 3) once(s.variant == 2 ? PinkBallDeath : BlueBallDeath, s.x - 5, s.y, 1, t);
            else if (s.state == 4) once(WoodDeathA + s.variant % 3, s.x, s.y, 1, t);
        });
        each(MOUSE_GHOST_BALL, [&](const MouseSprite &s, float t) {
            const float intro = clip_len(PinkBallIntro);
            const int clip = (t < intro ? PinkBallIntro : PinkBall) + (s.variant ? 0 : BlueBall - PinkBall);
            const float at = t < intro ? t : std::fmod(t - intro, clip_len(PinkBall));
            if (s.state) a.at(clip, s.x, s.y, s.angle > 90 ? -.5f : .5f, at, false, 90.f, .5f);
            else
            {
                // `Sprite` va 5 px a un lado del centro, y gira con la bola (0 grados = hacia arriba)
                const float turn = (s.angle - 90) * .0174533f;
                a.at(clip, s.x - 5 * std::cos(turn), s.y - 5 * std::sin(turn), 1, at, false, 90 - s.angle);
            }
        });
        each(MOUSE_CHERRY, [&](const MouseSprite &s, float t) {
            if (s.state == 1) loop(Cherry, s.x, s.y, 1, t);
            else if (s.state == 2) once(CherryBurst, s.x, s.y, 1, t);
        });
    }

    // Effects.
    void puffs() const
    {
        each(MOUSE_FX, [&](const MouseSprite &s, float t) { if (s.state == 2) once(Puff, s.x, s.y, 1, t); });
    }

    // Foreground, 5000: las corcholatas con filo y sus palos, por delante de todo.
    void saws() const
    {
        // sawId y stickId de cada una en la escena
        static constexpr uint8_t SAW[12] = {0, 3, 4, 0, 5, 1, 5, 0, 1, 2, 0, 3};
        static constexpr uint8_t STICK[12] = {7, 0, 5, 2, 4, 2, 2, 3, 6, 1, 7, 0};
        // giro con que empieza cada tapa (localRotation)
        static constexpr float TURN[12] = {127, -155, -100, 159, 163, 146, 67, -135, 143, -114, -16, 141};
        for (int pass = 0; pass < 2; ++pass)
            each(MOUSE_SAW, [&](const MouseSprite &s, float t) {
                const int i = s.variant % 12;
                const float side = i < 6 ? 1.f : -1.f;
                if (pass == 0)
                {
                    // al atacar el palo tiembla 3 px y va al doble de velocidad
                    const int beat = int(t * 24) % 3;
                    loop(StickA + STICK[i], s.x - 260 * side, s.y + (s.state && beat == 1 ? 3 : 0), side,
                         s.state ? t * 2 : t);
                    return;
                }
                // las de la derecha llevan ademas `flipX`, que con el espejo del lado se anula
                loop((s.state == 1 ? SawHotA : SawA) + SAW[i], s.x, s.y, 1, t, false, -(TURN[i] + s.angle) * side);
            });
    }
};
}
