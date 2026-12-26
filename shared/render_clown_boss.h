#pragma once
#include "render_clown_fx.h"

// Los cuatro Beppis. Cada uno dibuja sus sprites en el orden (sortingOrder) de scene_level_clown.unity; quien va delante
// de que lo decide render_clown.cpp.
namespace beppi
{
struct Boss
{
    const Art &a;
    const ClownView &v;
    const Playback &play;
    float ko; // segundos desde el K.O.
    bool flash;

    float dir() const { return v.scale < 0 ? -1.f : 1.f; }
    void put(int clip, float x, float y, float time = -1) const { a.at(clip, x, y, 1, time); }
    void hit(int clip, float x, float y, float time = -1) const { a.at(clip, x, y, 1, time, flash); }

    // --- Fase 1: el coche chocon

    void car() const
    {
        if (v.transition > 0)
            car_exit();
        else if (v.phase_t < 0)
            car_intro();
        else
            car_drive();
    }

    void car_intro() const
    {
        const float t = a.clock - SMILE_AT;
        if (t < 0)
            put(Intro, v.x, v.y);
        else if (t < SMILE_SECS)
        {
            put(Smile, v.x, v.y, t);
            if (t >= 26 * FRAME && t < 38 * FRAME) put(Sheen, v.x, v.y, t);
        }
        else
            put(Ready, v.x, v.y);
    }

    void car_drive() const
    {
        const float t = v.anim_t;
        int clip = Drive;
        float at = t;
        switch (v.action)
        {
        case FORWARD: // First_Forward: el primer avance sale de la pose con la que termino la intro
            if (std::abs(v.phase_t - t) > .02f) break;
            clip = t < 2 * FRAME ? Ready : Drive;
            at = t < 2 * FRAME ? t : t + 3 * FRAME;
            break;
        case BACKWARD: clip = Reverse; break;
        case WARN: // agacha la cabeza, aguanta y tiembla justo antes de salir
            clip = t < 10 * FRAME ? Wind : t < .9f ? Hold : FinalHold;
            at = t < .9f ? t : t - .9f;
            break;
        case RUSH:
            clip = t < 3 * FRAME ? Launch : Rush;
            at = t < 3 * FRAME ? t : t - 3 * FRAME;
            break;
        case BRAKE:
            clip = Brake;
            if (t >= 2 * FRAME && t < .5f) a.at(Dust, v.x - 88 * dir(), v.y + 54, dir(), t);
            break;
        }
        a.at(clip, v.x, v.y, dir(), at, flash);
    }

    // La vista lo tiene quieto un segundo entero; en Unity empieza a caer en CAR_FALLS. Se rehace la caida desde ahi:
    // 300 px/s a la izquierda y 100 px/s mas hacia abajo en cada cuadro.
    void car_exit() const
    {
        const float age = std::max(0.f, car_exit_age(v));
        const int tick = int(age * 60 + .5f);
        const int in_view = std::max(0, tick - 60), real = std::max(0, tick - int(CAR_FALLS * 60 + .5f));
        const float x = v.x - 5.f * (real - in_view);
        const float y = v.y - (100.f / 120) * (real * (real - 1) - in_view * (in_view + 1));
        if (y <= -660) return;
        const bool crash = age < 18 * FRAME;
        a.at(crash ? Crash : Wreck, x, y, dir(), crash ? age : age - 18 * FRAME);
    }

    // --- Fase 2: el globo de helio

    // Cuanto ha bajado el cuerpo cuando la cabeza se suelta (heliumMoveSpeed, y 15 px/s mas por cuadro).
    float tank_drop() const
    {
        if (v.stage != BALLOON || v.transition <= 0) return 0;
        const float t = std::max(0.f, BALLOON_EXIT_SECS - v.transition);
        return t * (207.5f + 450 * t);
    }

    // La cabeza va metida entre el fondo y el cuerpo: el hilo entra por la boca del traje.
    void balloon() const
    {
        const bool rising = v.stage == CAR, leaving = !rising && v.transition > 0;
        const float age = rising ? INFLATE_SECS - v.transition : INFLATE_SECS + v.phase_t; // 0 = se empieza a inflar
        const float y = rising ? v.y : 163 - tank_drop();
        const bool inflated = age >= 21 * FRAME;
        if (inflated)
        {
            put(Bottom, -4, y - 68);
            if (leaving)
                hit(Pop, v.x, v.y, BALLOON_EXIT_SECS - v.transition);
            else if (age < INFLATE_SECS)
                put(Rise, v.x, v.y, age - 21 * FRAME);
            else
                hit(Head, v.x, v.y, v.phase_t);
        }
        if (age > 0)
        {
            const bool growing = age < 25 * FRAME;
            a.at(growing ? Extend : Pipes, -484, y - 40, -1, age);
            a.at(growing ? Extend : Pipes, 460, y - 45, 1, age);
        }
        put(TankR, 173, y - 231);
        put(TankL, -188, y - 214);
        put(TankBase, -15, y - 429);
        play.draw(a, Playback::TANK, tank_drop());
        if (age < 0)
            put(Deflated, -3, y - 68);
        else
            put(inflated ? Body : Inflate, -3, y - 68, inflated ? -1.f : age);
        put(TankTop, -15, y - 429);
    }

    // --- Fase 3: el caballo de carrusel

    bool green() const { return v.action == 1; }
    // Segundos desde que se resbala; negativo mientras sigue montado.
    float slip() const { return RIDER_SLIPS - v.transition; }
    bool leaving() const { return v.transition > 0; }

    // Las salidas de Unity interpolan desde donde va, no desde el principio: se rehacen cuadro por cuadro.
    static float ease_out_of_sight(float y, float target, float secs, int ticks, bool sine)
    {
        const int done = std::min(ticks, int(std::max(0.f, secs) * 60));
        for (int i = 1; i <= done; ++i)
        {
            const float u = float(i) / ticks;
            y += (target - y) * (sine ? .5f - .5f * std::cos(3.14159265f * u) : u);
        }
        return y;
    }

    void horse() const
    {
        if (v.dead || leaving())
        {
            horse_defeated();
            return;
        }
        a.at(Leg, v.x, v.y, dir());
        a.at(green() ? Green : Horse, v.x, v.y, dir(), -1, flash);
        const float t = v.attack_t, start = 4 * FRAME;
        if (t < 0)
            a.at(green() ? GreenMuzzle : Muzzle, v.x, v.y, dir(), -1, flash);
        else if (t < start)
            a.at(green() ? GreenSpit : Spit, v.x, v.y, dir(), t, flash);
        else
            a.at(green() ? GreenLoop : SpitLoop, v.x, v.y, dir(), t - start, flash);
        a.at(Rider, v.x, v.y, dir(), -1, flash);
    }

    void horse_defeated() const
    {
        if (v.dead || slip() < 0)
        {
            const float y = v.dead ? ease_out_of_sight(v.y, 250, ko - .2f, 60, true) : v.y;
            a.at(Lower, v.x, y, dir());
            a.at(green() ? LoseGreen : LoseHorse, v.x, y, dir(), -1, flash);
            a.at(Fall, v.x, y, dir(), -1, flash);
            a.at(Tears, v.x, y, dir());
            return;
        }
        // Separate suelta al caballo, que se va para arriba solo.
        const bool apart = slip() >= RIDER_FALLS;
        if (!apart) a.at(DropLower, v.x, v.y, dir(), slip());
        const float y = apart ? ease_out_of_sight(250, 860, slip() - 18 * FRAME, 180, false) : v.y;
        a.at(green() ? DropGreen : DropHorse, apart ? 0 : v.x, y, dir(), slip());
    }

    // Beppi cayendo pasa por delante de todo (Player, orden 200).
    void rider_falling() const
    {
        if (v.stage == HORSE && leaving() && !v.dead && slip() >= 0 && v.y > -660) a.at(Drop, v.x, v.y, dir(), slip());
    }

    // --- Fase 4: el carrusel

    // La vista da el centro de su caja de golpe.
    float tower_x() const { return v.x + 11.8f; }
    float tower_y() const { return v.y - 75.8f; }
    float opening() const { return v.phase_t - UMBRELLA_OPENS; }

    void tower_back() const
    {
        put(Base, tower_x(), tower_y());
        if (opening() >= 14 * FRAME)
            put(v.dead ? BackDead : Back, tower_x(), tower_y() + 24);
        else if (opening() >= FRAME)
            put(OpenBack, tower_x(), tower_y() + 24, opening());
    }

    void tower_face() const
    {
        const float x = tower_x(), y = tower_y(), in = v.attack_t - FACE_LAG;
        int brow = -1;
        float brow_at = -1;
        if (v.dead)
            hit(Death, x, y, ko);
        else if (in >= 0 && in < FACE_IN_SECS)
        {
            hit(FaceStart, x, y, in);
            brow = BrowStart, brow_at = in;
        }
        else if (in >= FACE_IN_SECS)
        {
            hit(Attack, x, y);
            brow = AttackBrow;
        }
        else if (v.attack_t < 0 && -v.attack_t < FACE_OUT_SECS)
        {
            hit(FaceEnd, x, y, -v.attack_t);
            brow = BrowEnd, brow_at = -v.attack_t;
        }
        else
        {
            hit(Face, x, y);
            const int frame = int(a.clock * 24) % 16; // en los demas cuadros la ceja no tiene sprite
            if ((frame >= 1 && frame <= 3) || (frame >= 8 && frame <= 10)) brow = Brow;
        }
        put(Top, x, y);
        if (brow == AttackBrow) put(Tongue, x, y);
        in_mouth();
        if (brow >= 0) a.at(brow, x, y, 1, brow_at, flash);
    }

    // Cerrada sube con el poste y, antes de abrirse, se encoge 30 px.
    void umbrella_closed() const
    {
        if (opening() >= 0) return;
        const float dip = 15 * (1 - std::cos(6.2831853f * std::max(0.f, v.phase_t - (UMBRELLA_OPENS - .5f))));
        put(Rising, tower_x(), tower_y() - dip);
    }

    // Abierta queda delante de todo (Player, orden 200).
    void umbrella_open() const
    {
        if (v.stage != SWING || opening() < 0) return;
        if (opening() < 14 * FRAME)
            put(Open, tower_x(), tower_y(), opening());
        else
            put(v.dead ? CanopyDead : Canopy, tower_x(), tower_y());
    }

    // Los pinguinos nacen detras de los dientes.
    void in_mouth() const
    {
        for (int i = 0; i < piece_count(v); ++i)
        {
            const ClownPiece &p = v.pieces[i];
            if (p.kind == CLOWN_PIECE_PENGUIN && p.act == LEAP && p.t < PENGUIN_IN_MOUTH)
                put(RollStart, p.x + PENGUIN_DX, PENGUIN_Y, p.t);
        }
    }
};
}
