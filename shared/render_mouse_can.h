#pragma once
#include "render_mouse_scenery.h"

// La lata con ruedas (fase 1) y la lata rota sobre la tijera (fase 2). El core dice que clip corre cada Animator.
namespace mouse_cast
{
using isle2::Art;
using mouse_stage::clip_len;
using mouse_stage::secs;
using namespace mouse_art;

struct Player
{
    const Art &a;
    const MouseView &v;
    bool lit; // el destello de golpe esta encendido

    Player(const Art &art, const MouseView &view, bool flash) : a(art), v(view), lit(flash) {}

    // Un clip que solo se ve una vez se queda en su ultimo cuadro (en Unity casi todos estan en bucle).
    void once(int clip, float x, float y, float sx, float t, bool flash = false, float angle = 0) const
    {
        a.at(clip, x, y, sx, std::min(t, clip_len(clip) - .01f), flash, angle);
    }
    void loop(int clip, float x, float y, float sx, float t, bool flash = false, float angle = 0) const
    {
        a.at(clip, x, y, sx, std::fmod(t, clip_len(clip)), flash, angle);
    }
};

// `CanClip` y `TopClip` del core.
enum CanAct { UP, DROP, IDLE, MOVE, DASH, DASH_LOOP, DASH_END, EXPLODE };
enum TopAct { NOTHING, INTRO_START, INTRO, CANNON_START, CANNON_IDLE, CANNON_SHOOT, CANNON_END, CATAPULT_IDLE,
              CATAPULT_PUMP, CATAPULT_LOOP, CATAPULT_SHOOT };

struct Can : Player
{
    using Player::Player;
    bool on() const { return v.stage <= 1; }
    float t() const { return secs(v.can_t); }

    // `flash`: la sombra es lo unico que no destella.
    void part(int clip, bool flash, float dx = 0, float sx = 1) const
    {
        const float x = v.can_x + dx * v.can_scale, y = v.can_y, side = v.can_scale * sx;
        const bool cycles = v.can_clip <= IDLE ? v.can_clip != DROP : v.can_clip == MOVE || v.can_clip == DASH_LOOP;
        if (cycles) loop(clip, x, y, side, t(), flash); else once(clip, x, y, side, t(), flash);
    }

    // Background, -1898: el borde de atras de la lata; la catapulta (-1800) sale entre los dos.
    void behind() const
    {
        if (!on()) return;
        static constexpr int BACK[] = {CanBack, DropBack, CanBack, MoveBack, DashBack, -1, DashEndBack, SwellBack};
        if (BACK[v.can_clip] >= 0) part(BACK[v.can_clip], lit);
        if (v.top_clip < CATAPULT_IDLE) return;
        const float x = v.can_x, y = v.can_y + v.catapult_y, side = v.can_scale, at = secs(v.top_t);
        switch (v.top_clip)
        {
        case CATAPULT_PUMP: once(PumpPump, x, y, side, at, lit), once(CatapultPump, x, y, side, at, lit); break;
        case CATAPULT_LOOP: loop(CatapultLoop, x, y, side, at, lit); break;
        case CATAPULT_SHOOT: once(PumpShoot, x, y, side, at, lit), once(CatapultShoot, x, y, side, at, lit); break;
        default: loop(Pump, x, y, side, at, lit), loop(Catapult, x, y, side, at, lit); break;
        }
    }

    // Projectiles, 900 a 1010: por delante del jugador.
    void draw() const
    {
        if (!on()) return;
        static constexpr int SHADE[] = {CanShade, DropShade, CanShade, MoveShade, DashShade, MoveShade, DashEndShade,
                                        SwellShade};
        static constexpr int BODY[] = {CanUp, Drop, CanIdle, Move, Dash, DashLoop, DashEnd, Swell};
        // al frenar, la sombra ya va del otro lado tres cuadros antes que la lata (`Shadow` en 39.5 y en espejo)
        const bool ahead = v.can_clip == DASH_END && v.can_t >= 110 && v.can_t < 117;
        part(SHADE[v.can_clip], false, ahead ? 39.5f : 0.f, ahead ? -1.f : 1.f);

        const float x = v.can_x, y = v.can_y, side = v.can_scale, at = secs(v.top_t);
        switch (v.top_clip)
        {
        case INTRO_START: once(Intro, x, y, side, 0, lit); break;
        case INTRO: once(Intro, x, y, side, at, lit); break;
        case CANNON_START: once(CannonStart, x, y, side, at, lit); break;
        case CANNON_IDLE: loop(CannonIdle, x, y, side, at, lit); break;
        case CANNON_SHOOT: once(CannonShoot, x, y, side, at, lit); break;
        case CANNON_END: once(CannonEnd, x, y, side, at, lit); break;
        default: break;
        }
        if (v.can_clip == EXPLODE) part(SwellRat, lit);
        part(BODY[v.can_clip], lit);
        if (v.can_clip == DASH) part(DashFist, lit);
        if (v.wheel < clips[Wheels].count) a.at(Wheels, x, y, side, v.wheel / clips[Wheels].fps + .001f, lit);
    }

    // Projectiles, 10000.
    void boom() const
    {
        if (on() && v.can_clip == EXPLODE) once(Boom, v.can_x + 25 * v.can_scale, v.can_y - 29, v.can_scale, t());
    }
};

// `FlameStep` del core.
enum Fire { FLAME_OFF, FLAME_CHARGE, FLAME_ON, FLAME_END };

struct Tank : Player
{
    using Player::Player;
    // Hasta que el gato se la come, en el 5 de `Intro`.
    bool on() const { return v.stage == 2 || v.stage == 3 || (v.stage == 4 && !v.dead && v.cat_t < 125); }

    // Enemies, 900 a 1001: el carrito y la tijera, por detras del jugador. No destellan con los golpes.
    void cart() const
    {
        if (!on()) return;
        const float x = v.broken_x, y = v.can_y, side = v.broken_scale;
        if (v.parked) loop(CartIdleShade, x, y, side, secs(v.clock)), loop(CartIdle, x, y, side, secs(v.clock));
        else
        {
            // las ruedas siguen al carrito: una vuelta del clip cada 100 px
            const float turn = -side * x / 100;
            const float t = (turn - std::floor(turn)) * clip_len(Cart);
            once(CartShade, x, y, side, t), once(Cart, x, y, side, t);
        }
        once(v.scissor_up ? ScissorUp : ScissorDown, x, y, side, still() ? 9.f : secs(v.scissor_t));
    }

    // Aun no se mueve: la tijera recogida es el final de `Going_Down`.
    bool still() const { return !v.scissor_up && v.rat_y == v.can_y; }

    // Projectiles, 1000 a 1020.
    void draw() const
    {
        if (!on()) return;
        static constexpr int RAT[] = {RatDown, RatUpStart, RatUpLoop, RatUpEnd, RatUp, RatDownStart, RatDownLoop,
                                      RatDownEnd, RatDying};
        const float x = v.broken_x, y = v.rat_y, side = v.broken_scale, now = secs(v.clock);
        loop(TinBack, x, y, side, now, lit);
        loop(Cannon, x, y, side, now, lit);
        loop(Cannon, x + 36 * side, y, -side, now, lit);
        const int rat = v.rat_clip < 9 ? RAT[v.rat_clip] : int(RatDown);
        const bool ends = rat == RatUpStart || rat == RatUpEnd || rat == RatDownStart || rat == RatDownEnd;
        if (ends) once(rat, x, y, side, secs(v.rat_t), lit); else loop(rat, x, y, side, secs(v.rat_t), lit);
        loop(TinFront, x, y, side, now, lit);
        flames();
    }

    // 1400: padre e hijo crecen a la vez, asi que el tamano va al cuadrado; el hijo ademas aplasta a 0.85.
    void flames() const
    {
        if (v.flame_step == FLAME_OFF || v.flame_scale <= 0) return;
        const float t = secs(v.flame_t), s = v.flame_scale * v.flame_scale;
        for (int side = 0; side < 2; ++side)
        {
            const float sx = side ? s : -s;
            int clip = FlameCharge;
            float at = std::fmod(t, clip_len(FlameCharge));
            if (v.flame_step == FLAME_ON)
            {
                const bool starting = t < clip_len(FlameStart);
                clip = starting ? FlameStart : FlameLoop;
                at = starting ? t : std::fmod(t - clip_len(FlameStart), clip_len(FlameLoop));
            }
            else if (v.flame_step == FLAME_END && t < clip_len(FlameEnd)) clip = FlameEnd, at = t;
            a.at(clip, v.flame_x[side], v.flame_y[side], sx, at, false, 0, s * .85f);
        }
    }
};
}
