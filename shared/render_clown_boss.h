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
    // Lo que destella: `mat_boss_screen_30` en el coche y en la cara del carrusel, `_40` en el globo y en el caballo.
    void hit(int clip, float x, float y, float time = -1, float sx = 1) const
    {
        a.washed(v.stage == CAR || v.stage == SWING ? .3f : .4f).at(clip, x, y, sx, time, flash);
    }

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
            dust(t);
            break;
        }
        hit(clip, v.x, v.y, at, dir());
    }

    // El humo de la frenada; la ultima, con la que se desarma, tambien lo suelta.
    void dust(float t) const
    {
        if (t >= 2 * FRAME && t < .5f) a.at(Dust, v.x - 88 * dir(), v.y + 54, dir(), t);
    }

    void car_exit() const
    {
        const float age = std::max(0.f, car_exit_age(v));
        const bool crash = age < 18 * FRAME;
        dust(age);
        a.at(crash ? Crash : Wreck, v.x, v.y, dir(), crash ? age : age - 18 * FRAME);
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
        const float y = rising ? v.y : 163 - tank_drop(), x = rising ? v.x + 10 : 0; // sube un poco en diagonal
        const bool inflated = age >= 21 * FRAME;
        if (inflated)
        {
            put(Bottom, -4, y - 68, age - 21 * FRAME);
            if (leaving)
                hit(Pop, v.x, v.y, BALLOON_EXIT_SECS - v.transition);
            else if (age >= INFLATE_SECS + 5 * TICK)
                hit(Head, v.x, v.y, v.phase_t - 5 * TICK);
            else if (age >= 22 * FRAME)
                put(Rise, v.x, v.y, age - 22 * FRAME);
        }
        if (age > 0)
        {
            const bool growing = age < 25 * FRAME;
            const float at = growing ? age : age - 25 * FRAME;
            a.at(growing ? Extend : Pipes, -484, y - 40, -1, at);
            a.at(growing ? Extend : Pipes, 460, y - 45, 1, at);
        }
        put(TankR, x + 173, y - 231, std::max(0.f, age));
        put(TankL, x - 188, y - 214, std::max(0.f, age));
        put(TankBase, x - 15, y - 429);
        play.draw(a, Playback::TANK, tank_drop());
        if (age < 0)
            put(Deflated, x - 3, y - 68);
        else
            put(inflated ? Body : Inflate, -3, y - 68, inflated ? age - 21 * FRAME : age);
        put(TankTop, x - 15, y - 429);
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
        const float idle = std::max(0.f, v.phase_t - TICK);
        ride(Leg, idle);
        ride(green() ? Green : Horse, idle);
        const float t = v.attack_t, start = 4 * FRAME; // lo que tarda en abrir la boca, y en cerrarla
        if (t >= start)
            ride(green() ? GreenLoop : SpitLoop, t - start);
        else if (t >= 0 || t > -start)
            ride(green() ? GreenSpit : Spit, t >= 0 ? t : start + t);
        else
            ride(green() ? GreenMuzzle : Muzzle, std::min(idle, -t - start));
        ride(Rider, idle);
    }

    void ride(int clip, float time) const { hit(clip, v.x, v.y, time, dir()); }

    void horse_defeated() const
    {
        if (v.dead || slip() < 0)
        {
            const float y = v.dead ? ease_out_of_sight(v.y, 250, ko - .2f, 60, true) : v.y;
            for (const int clip : {int(Lower), int(green() ? LoseGreen : LoseHorse), int(Fall), int(Tears)})
                hit(clip, v.x, y, v.dead ? ko : HORSE_EXIT_SECS - v.transition, dir());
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
    float spinning() const { return v.dead ? ko : opening() - 14 * FRAME; } // la sombrilla ya abierta

    void tower_back() const
    {
        put(Base, tower_x(), tower_y(), std::max(0.f, opening()));
        if (opening() >= 14 * FRAME)
            put(v.dead ? BackDead : Back, tower_x(), tower_y() + 24, spinning());
        else if (opening() >= FRAME)
            put(OpenBack, tower_x(), tower_y() + 24, opening());
    }

    void tower_face() const
    {
        const float x = tower_x(), y = tower_y(), in = v.attack_t;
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
            brow = AttackBrow, brow_at = in - FACE_IN_SECS;
            hit(Attack, x, y, brow_at);
        }
        else if (v.attack_t < 0 && -v.attack_t < FACE_OUT_SECS)
        {
            hit(FaceEnd, x, y, -v.attack_t);
            brow = BrowEnd, brow_at = -v.attack_t;
        }
        else
        {
            const float t = std::max(0.f, -v.attack_t - FACE_OUT_SECS);
            hit(Face, x, y, t);
            const int frame = int(t * 24) % 16; // en los demas cuadros la ceja no tiene sprite
            brow_at = t;
            if ((frame >= 1 && frame <= 3) || (frame >= 8 && frame <= 10)) brow = Brow;
        }
        put(Top, x, y, std::max(0.f, opening()));
        if (brow == AttackBrow) put(Tongue, x, y, brow_at);
        in_mouth();
        if (brow >= 0) put(brow, x, y, brow_at);
    }

    // Cerrada sube con el poste y, antes de abrirse, se encoge 30 px.
    void umbrella_closed() const
    {
        if (opening() >= 0) return;
        const float dip = 15 * (1 - std::cos(6.2831853f * std::max(0.f, v.phase_t - (UMBRELLA_OPENS - .5f))));
        put(Rising, tower_x(), tower_y() - dip, std::max(0.f, v.phase_t));
    }

    // Abierta queda delante de todo (Player, orden 200).
    void umbrella_open() const
    {
        if (v.stage != SWING || opening() < 0) return;
        if (opening() < 14 * FRAME)
            put(Open, tower_x(), tower_y(), opening());
        else
            put(v.dead ? CanopyDead : Canopy, tower_x(), tower_y(), spinning());
    }

    // Los pinguinos nacen detras de los dientes.
    void in_mouth() const
    {
        for (int i = 0; i < piece_count(v); ++i)
        {
            const ClownPiece &p = v.pieces[i];
            if (p.kind == CLOWN_PIECE_PENGUIN && p.act == LEAP && p.t < PENGUIN_IN_MOUTH)
                put(RollStart, p.vx, p.vy, std::max(0.f, p.t));
        }
    }
};
}
