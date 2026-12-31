#pragma once
// Fase 1: el robot gigante, con el `sortingOrder` de `scene_level_robot` (capa Enemies):
// Waist -20, BackArm -15, Torso -10, ojo de buey -6, corazon -5, escotilla -4..0, Torso_Top -2, Head -1,
// HeadTop 0, Gum/Pilot/Hose/FrontArm 1, ojo de buey 2. Posiciones y tiempos de las trazas `_av` de Steam.
#include "render_robot_art.h"

namespace robot_draw
{
// `GiantRobot` en la escena (x sin el retroceso) y los hijos que no cuelgan del mismo punto.
constexpr float ROOT_Y = -519.f, ROOT_X = 265.f;
// `ArmPath/Frame_1..24`: donde va cada brazo nuevo segun el cuadro del torso.
constexpr float ARM_PATH[24][2] = {
    {293, -43},       {291, -45},       {289, -47},       {282, -51},       {278, -53},       {278, -56},
    {275, -57},       {272, -58},       {267, -61},       {266.3f, -57.4f}, {264.1f, -51.4f}, {261.9f, -51.4f},
    {260.4f, -47.7f}, {263.4f, -52.1f}, {267.1f, -54.3f}, {269.3f, -54.3f}, {270, -54.3f},    {273, -59.5f},
    {274.5f, -58.8f}, {279, -58.8f},    {279.7f, -58.1f}, {283.4f, -52.9f}, {287.9f, -46.9f}, {293.1f, -49.1f}};
// `ChestEntityManager/DamageEffect`: baila con el pecho (cada dos cuadros del torso; la de la escotilla no se mueve).
constexpr float CHEST_SPARK[12][2] = {{242.2f, -74.2f}, {237.8f, -81.1f}, {232.8f, -83.7f}, {228.8f, -86.5f},
                                      {227.7f, -86.0f}, {232.3f, -77.9f}, {235.0f, -75.3f}, {233.3f, -77.0f},
                                      {227.8f, -80.5f}, {228.0f, -85.6f}, {230.6f, -81.7f}, {236.7f, -79.8f}};
// `RobotState::target` (core/src/levels/robot/hits.rs).
enum Target : uint8_t { HIT_HEAD, HIT_CHEST, HIT_HEART, HIT_HATCH, HIT_HELI, HIT_INV_BODY, HIT_INV_CORE };
constexpr uint32_t NEVER = 0xFFFFFFFFu;

// La entrada, en cuadros desde `OnIntroEvent` (0.9 s de la tarjeta): el doctor alza las cejas, se mete en la cabeza,
// el robot se enciende, hace una bomba de chicle y echa a andar cuando la pelea ya empezo.
constexpr float INTRO_AT = .9f, HIDE = 70, IGNITION = 80, GUM = 105, HOLD = 107.5f, STAND = 152.5f, INTRO_END = 162.5f;
// Cuadros de la entrada que quedan dentro de la pelea (`IntroEnded` cae en el 44).
constexpr uint32_t INTRO_FRAMES = 44;

// Donde va la entrada en este cuadro; negativo mientras el animador sigue apagado.
inline float intro_clock(const GameState &s, const RobotView &v)
{
    if (v.frame) return INTRO_END - INTRO_FRAMES + v.frame;
    return std::min((s.intro_timer - INTRO_AT) * 60, INTRO_END - INTRO_FRAMES);
}

struct Giant
{
    const isle2::Art &a;
    const RobotView &v;
    float glow;      // `enemy.hit_flash`
    float opening_t; // intro_clock

    float dx() const { return v.root_x - ROOT_X; }
    float clock() const { return secs(v.frame); }
    int step() const { return int(v.frame * 24 / 60) % 24; } // cuadro del torso: todas las capas van con el
    bool intro() const { return v.frame < INTRO_FRAMES; }
    bool hit(Target t) const { return isle2::flash_turn(glow) > .083f && v.target == t; }
    // `damageEffect_cr`: 1/24 s encendido y 1/24 s apagado.
    bool spark(Target t) const { return v.target == t && glow > 0 && !(int((.125f - isle2::flash_turn(glow)) * 24 + .01f) & 1); }
    bool chest_dead() const { return v.chest_dead_t != NEVER; }
    // La caida empieza con la cabeza rota sobre el cuerpo que aun camina.
    bool walking() const { return v.stage == ROBOT_GIANT ? !v.dead_t : v.stage == ROBOT_FALLING && v.t < 10; }

    void walk(int clip, float y = ROOT_Y, bool flash = false) const { loop(a, clip, v.root_x, y, clock(), flash); }

    // Capa Default: el haz del laser y el humo trasero del canon quedan detras del robot.
    void behind() const
    {
        if (v.cannon_t != NEVER) once(a, art::CannonSmokeBack, v.root_x - 92, 145, secs(v.cannon_t) - .042f);
        if (!v.laser_on && !v.laser_warn) return;
        const float x = v.head_x - 56.4f, y = v.head_y - 13.1f, angle = -v.laser_deg, t = secs(v.laser_t);
        if (v.laser_warn)
        {
            const float start = length(a, art::BeamWarnStart);
            if (t < start) hold(a, art::BeamWarnStart, x, y, t, false, angle);
            else loop(a, art::BeamWarn, x, y, t - start, false, angle);
            return;
        }
        const float start = length(a, art::BeamStart);
        if (t < start)
        {
            hold(a, art::BeamStart, x, y, t, false, angle);
            return;
        }
        // `head_raygun_beam_loop`: el brillo de encima se va apagando y vuelve mientras se apaga el haz, para que el
        // final de la vuelta case con el principio
        const float turn = std::fmod(t - start, length(a, art::Beam)), back = (turn - .8333f) / .125f;
        const float shine = back < 0 ? 1 - ease(turn / .8333f) : ease(back);
        faded(art::Beam, x, y, turn, angle, back < 0 ? 1 : 1 - ease(back));
        faded(art::BeamFade, x, y, turn, angle, shine);
    }

    // Lo que queda por detras de los Shotbots y los orbes que salen de el (hasta el orden -3).
    void back() const
    {
        if (intro()) return opening();
        if (!walking()) return falling();
        loop(a, art::WalkWaist, v.root_x, ROOT_Y, clock() + .2f); // su capa no arranca con las demas
        arm(false, (step() + 10) % 24);
        walk(art::WalkTorso);
        if (chest_dead()) loop(a, art::PortDam, v.root_x, -71, clock());
        heart();
        if (chest_dead()) loop(a, art::PortDamTop, v.root_x, -71, clock());
        hatch();
    }

    // Y lo que los tapa (hasta el orden -1).
    void middle() const
    {
        if (intro() || !walking()) return;
        if (!chest_dead()) walk(art::WalkTorsoTop);
        if (door_open()) loop(a, art::HatchA, v.root_x - 9, -226, clock());
        head();
    }

    // Por delante de los brazos secundarios (orden 0), que asoman entre la cabeza y el brazo.
    void front() const
    {
        if (intro() || !walking()) return;
        if (v.hatch_dead_t != NEVER) loop(a, art::HatchDamTop, v.root_x + 1, -73, clock());
        if (v.head_alive)
        {
            const isle2::Art b = a.washed(.8f);
            loop(b, art::WalkHeadTop, v.root_x, -70, clock(), hit(HIT_HEAD));
            loop(b, art::WalkHose, v.root_x, ROOT_Y, clock(), hit(HIT_HEAD));
        }
        arm(true, step());
        porthole();
    }

    // Effects: lo que va delante de todo.
    void effects() const
    {
        if (!walking()) return;
        const float x = v.root_x;
        if (v.chest_alive && spark(HIT_CHEST))
            a.overlaid().at(art::HitTop, CHEST_SPARK[step() / 2][0] + dx(), CHEST_SPARK[step() / 2][1], 1, 0);
        if (v.hatch_alive && spark(HIT_HATCH)) a.overlaid().at(art::HitLow, 281.3f + dx(), -235.8f, 1, 0);
        if (v.cannon_t != NEVER) once(a, art::CannonSmoke, x - 92, 145, secs(v.cannon_t) - .042f);
        smokes(v.chest_dead_t, 101, x - 10, -90);
        smokes(v.hatch_dead_t, 202, x - 10, -226);
        if (v.head_dead_t != NEVER) once(a, art::SmokeB, v.head_x, v.head_y, secs(v.head_dead_t));
    }

private:
    static float ease(float k) { return k * k * (3 - 2 * k); } // curva de animacion con las dos puntas planas
    void faded(int clip, float x, float y, float t, float angle, float alpha) const
    {
        SDL_Texture *tex = a.pages[a.frame(clip, t, true).page].tex;
        if (alpha <= 0 || !tex) return;
        SDL_SetTextureAlphaMod(tex, Uint8(255 * std::min(1.f, alpha) + .5f));
        hold(a, clip, x, y, t, false, angle);
        SDL_SetTextureAlphaMod(tex, 255);
    }

    // `death_effects_cr`: donde hubo una pieza sale humo, y otra vez cada 2 a 5 s.
    void smokes(uint32_t since, uint32_t seed, float x, float y) const
    {
        if (since == NEVER) return;
        for (uint32_t at = 0; at <= since; ++seed)
        {
            if (since - at < 60) once(a, chance(seed * 31) < .5f ? art::SmokeA : art::SmokeB, x, y, secs(since - at));
            at += 120 + uint32_t(180 * chance(seed));
        }
    }

    void opening() const
    {
        const float x = v.root_x, t = opening_t, s = 1 / 60.f;
        if (t < 75) loop(a, art::BoilA, x, ROOT_Y, t * s);
        else if (t < IGNITION) loop(a, art::BoilB, x, ROOT_Y, (t - 75) * s);
        else if (t < HOLD) hold(a, art::Ignition, x, ROOT_Y, (t - IGNITION) * s);
        else if (t < STAND) loop(a, art::GumHold, x, ROOT_Y, (t - HOLD) * s);
        else hold(a, art::IntroEnd, x, ROOT_Y, (t - STAND) * s);
        if (t < HIDE) hold(a, art::ManBrow, x, ROOT_Y, t * s);
        else once(a, art::ManHide, x, ROOT_Y, (t - HIDE) * s);
        once(a, art::Gum, x, ROOT_Y, (t - GUM) * s);
    }

    // Sin corazon baila, se desploma y se va; en Simple ese baile es el K.O.
    void falling() const
    {
        const float x = v.root_x;
        if (v.stage == ROBOT_GIANT || v.t < 162) loop(a, art::DeathDance, x, ROOT_Y, secs(v.stage == ROBOT_GIANT ? v.dead_t : v.t - 10));
        else once(a, art::DeathFall, x, ROOT_Y, secs(v.t - 162));
    }

    // Antes de romper el pecho, los brazos del paso; despues, los que siguen a `ArmPath`.
    void arm(bool front, int at) const
    {
        if (!chest_dead())
        {
            walk(front ? art::FrWalk : art::BkWalk);
            return;
        }
        const float x = ARM_PATH[at][0] + dx(), y = ARM_PATH[at][1];
        const uint32_t t = v.chest_dead_t;
        if (t < 8) hold(a, front ? art::FrTrans : art::BkTrans, x, y, secs(t));
        else if (t < 128) loop(a, front ? art::FrPanic : art::BkPanic, x, y, secs(t - 8));
        else if (t < 148) hold(a, front ? art::FrExtend : art::BkExtend, x, y, secs(t - 128));
        else loop(a, v.arms ? (front ? art::FrFast : art::BkFast) : front ? art::FrSlow : art::BkSlow, x, y, secs(t - 148));
    }

    void head() const
    {
        const float x = v.root_x;
        if (v.stage == ROBOT_FALLING) return hold(a, art::HeadDeath, x, ROOT_Y, secs(v.t));
        if (v.head_alive) return walk(art::WalkHead);
        const uint32_t t = v.head_dead_t;
        if (v.cannon_t < 17) hold(a, art::HeadShoot, x, ROOT_Y, secs(v.cannon_t));
        else if (v.cannon_t != NEVER) loop(a, art::HeadIdle, x, ROOT_Y, secs(v.cannon_t - 17));
        else if (t < 88) loop(a, art::HeadAngry, x, ROOT_Y, secs(t)); // la mezcla con `head_trans` se come sus tres primeros cuadros
        else if (t < 98) hold(a, art::HeadTrans, x, ROOT_Y, secs(t - 80));
        else loop(a, art::HeadIdle, x, ROOT_Y, secs(t - 98));
    }

    // `heart_cr`: sale con la primera vuelta del paso, un segundo despues de romper la ultima pieza.
    void heart() const
    {
        if (!v.heart_t) return;
        const float x = v.root_x - 10;
        const bool flash = hit(HIT_HEART);
        const isle2::Art b = a.washed(.7f);
        const float t = secs(v.heart_t - 1);
        if (v.heart_broken) loop(b, art::HeartBreak, x, -90, clock(), flash);
        else if (t < 1) hold(b, art::HeartIntro, x, -90, t, flash);
        else loop(b, art::Heart, x, -90, t, flash);
    }

    // El ojo de buey gira cerrado, se abre para soltar el orbe y vuelve a cerrarse dos vueltas despues.
    void porthole() const
    {
        if (!v.chest_alive || v.frame < 102) return;
        const bool flash = hit(HIT_CHEST);
        const isle2::Art b = a.washed(.7f);
        if (v.orb_in <= 18)
        {
            hold(b, art::PortOpen, v.root_x, -71, secs(18 - v.orb_in), flash);
            return;
        }
        uint32_t youngest = NEVER;
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == ROBOT_ORB) youngest = std::min(youngest, v.pieces[i].age);
        if (youngest < 114) return;
        const uint32_t closing = youngest < 126 ? youngest - 114 : v.frame < 114 ? v.frame - 102 : NEVER;
        if (closing != NEVER) hold(b, art::PortClose, v.root_x, -71, secs(closing), flash);
        else loop(b, art::PortIdle, v.root_x, -71, clock(), flash);
    }

    bool door_open() const
    {
        return v.hatch_dead_t == NEVER && v.hatch_open_t != NEVER && v.hatch_open_t >= 3 &&
               (v.hatch_close_t >= v.hatch_open_t || v.hatch_close_t < 48);
    }

    void hatch() const
    {
        const float x = v.root_x - 10, y = -226;
        const bool flash = hit(HIT_HATCH);
        const isle2::Art b = a.washed(.7f);
        if (v.hatch_dead_t != NEVER) return loop(a, art::HatchDam, v.root_x + 2, -73, clock());
        if (v.hatch_open_t == NEVER) return;
        const bool closing = v.hatch_close_t < v.hatch_open_t;
        if (door_open())
        {
            loop(b, art::HatchC, x, y, clock(), flash);
            loop(a, art::HatchB, x, y, clock());
        }
        // la puerta solo se ve mientras se mueve: cuadros 2 a 8 y 14 a 20 de la vuelta
        const int door = closing ? art::HatchClose : art::HatchOpen;
        const float at = closing ? secs(v.hatch_close_t) - 13 / 24.f : secs(v.hatch_open_t) - 1 / 24.f;
        if ((!closing || v.hatch_close_t < 50) && at >= 0 && at < length(b, door)) hold(b, door, x, y, at, flash);
    }
};
}
