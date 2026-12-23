#pragma once
// Fase 1: el robot gigante, con el `sortingOrder` de `scene_level_robot` (capa Enemies):
// Waist -20, BackArm -15, Torso -10, ojo de buey -6, corazon -5, escotilla -4..0, Torso_Top -2, Head -1,
// HeadTop 0, Gum/Pilot/Hose/FrontArm 1, ojo de buey 2. Posiciones medidas en las trazas `_av` de Steam.
#include "render_robot_art.h"

namespace robot_draw
{
// `GiantRobot` en la escena (x sin el retroceso) y los hijos que no cuelgan del mismo punto.
constexpr float ROOT_Y = -519.f, ROOT_X = 265.f;
// `ArmPath/Frame_1..24`: donde va cada brazo nuevo segun el cuadro del torso.
constexpr float ARM_PATH[24][2] = {
    {293, -43},       {291, -45},       {289, -47},       {282, -51},       {278, -53},       {278, -56},
    {275, -57},       {272, -58},       {267, -61},       {266.3f, -57.4f}, {264.1f, -51.4f}, {261.9f, -51.4f},
    {260.4f, -47.7f}, {263.4f, -52.1f}, {267.1f, -54.3f}, {269.3f, -54.3f}, {270, -54.3f},   {273, -59.5f},
    {274.5f, -58.8f}, {279, -58.8f},    {279.7f, -58.1f}, {283.4f, -52.9f}, {287.9f, -46.9f}, {293.1f, -49.1f}};
// `RobotState::target` (core/src/levels/robot/hits.rs).
enum Target : uint8_t { HIT_HEAD, HIT_CHEST, HIT_HEART, HIT_HATCH, HIT_HELI, HIT_INV_BODY, HIT_INV_CORE };
constexpr uint32_t NEVER = 0xFFFFFFFFu;
// La traza arranca el paso en el cuadro 48; antes suena la intro.
constexpr uint32_t WALK_FRAME = 48;

struct Giant
{
    const isle2::Art &a;
    const RobotView &v;
    bool lit;
    float intro_clock; // para la tarjeta READY?, cuando el reloj del combate aun no corre

    float dx() const { return v.root_x - ROOT_X; }
    float clock() const { return secs(v.frame); }
    bool intro() const { return v.frame < WALK_FRAME; }
    bool hit(Target t) const { return lit && v.target == t; }
    bool chest_dead() const { return v.chest_dead_t != NEVER; }

    void walking(int clip, float y = ROOT_Y, bool flash = false) const
    {
        loop(a, clip, v.root_x, y, clock(), flash);
    }

    // Capa Default: el haz del laser y el humo trasero del canon quedan detras del robot.
    void behind() const
    {
        if (v.cannon_t != NEVER) once(a, art::CannonSmokeBack, ROOT_X + dx() - 92, 145, secs(v.cannon_t));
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
        loop(a, art::BeamFade, x, y, t - start, false, angle);
        loop(a, art::Beam, x, y, t - start, false, angle);
    }

    void draw() const
    {
        if (intro())
        {
            opening();
            return;
        }
        const float x = v.root_x;
        const int step = int(v.frame * 24 / 60) % 24;
        walking(art::WalkWaist);
        arm(false, (step + 10) % 24);
        walking(art::WalkTorso);
        porthole_damage(art::PortDam);
        heart();
        porthole_damage(art::PortDamTop);
        hatch();
        if (!chest_dead()) walking(art::WalkTorsoTop);
        head();
        hatch_damage_top();
        if (v.head_alive)
        {
            walking(art::WalkHeadTop, -70, hit(HIT_HEAD));
            walking(art::WalkHose);
        }
        arm(true, step);
        porthole();
    }

    // Effects: lo que va delante de todo.
    void effects() const
    {
        const float x = ROOT_X + dx();
        if (v.cannon_t != NEVER) once(a, art::CannonSmoke, x - 92, 145, secs(v.cannon_t));
        if (v.laser_warn) once(a, art::BeamCharge, v.head_x - 56.4f, v.head_y - 13.1f, secs(v.laser_t));
        if (chest_dead()) once(a, art::SmokeA, x - 10, -90, secs(v.chest_dead_t));
        if (v.hatch_dead_t != NEVER) once(a, art::SmokeB, x - 10, -226, secs(v.hatch_dead_t));
        if (v.head_dead_t != NEVER) once(a, art::SmokeA, v.head_x, v.head_y, secs(v.head_dead_t));
    }

private:
    void opening() const
    {
        const float x = v.root_x, t = v.frame ? clock() : intro_clock;
        const float out = 33.f / 60.f;
        if (v.frame && t >= out) hold(a, art::Ignition, x, ROOT_Y, t - out);
        else loop(a, t < 1.f ? art::BoilA : art::BoilB, x, ROOT_Y, t);
        if (!v.frame || t < .55f)
        {
            loop(a, art::Gum, x, ROOT_Y, t);
            loop(a, art::ManBrow, x, ROOT_Y, t);
        }
        else
            once(a, art::ManHide, x, ROOT_Y, t - .55f);
    }

    // Antes de romper el pecho, los brazos del paso; despues, los que siguen a `ArmPath`.
    void arm(bool front, int step) const
    {
        if (!chest_dead())
        {
            walking(front ? art::FrWalk : art::BkWalk);
            return;
        }
        const float x = ARM_PATH[step][0] + dx(), y = ARM_PATH[step][1];
        const uint32_t t = v.chest_dead_t;
        if (t < 12) hold(a, front ? art::FrTrans : art::BkTrans, x, y, secs(t));
        else if (t < 132) loop(a, front ? art::FrPanic : art::BkPanic, x, y, secs(t - 12));
        else if (t < 150) hold(a, front ? art::FrExtend : art::BkExtend, x, y, secs(t - 132));
        else if (v.arms && v.arms_step) loop(a, front ? art::FrFast : art::BkFast, x, y, secs(t));
        else loop(a, front ? art::FrSlow : art::BkSlow, x, y, secs(t - 150));
    }

    void head() const
    {
        const float x = v.root_x;
        if (v.head_alive)
        {
            walking(art::WalkHead, ROOT_Y, hit(HIT_HEAD));
            return;
        }
        const uint32_t t = v.head_dead_t;
        if (t < 90) loop(a, art::HeadAngry, x, ROOT_Y, secs(t));
        else if (t < 102) hold(a, art::HeadTrans, x, ROOT_Y, secs(t - 90));
        else if (v.cannon_t < 25) hold(a, art::HeadShoot, x, ROOT_Y, secs(v.cannon_t));
        else loop(a, art::HeadIdle, x, ROOT_Y, secs(t - 102));
    }

    void porthole_damage(int clip) const
    {
        if (chest_dead() && v.chest_dead_t >= 72) loop(a, clip, v.root_x, -71, secs(v.chest_dead_t));
    }

    void heart() const
    {
        if (v.heart_t < 66) return;
        const float x = v.root_x - 10;
        const bool flash = hit(HIT_HEART);
        if (v.heart_t < 78) hold(a, art::HeartIntro, x, -90, secs(v.heart_t - 66), flash);
        else loop(a, v.heart_broken ? art::HeartBreak : art::Heart, x, -90, secs(v.heart_t - 78), flash);
    }

    // El ojo de buey: gira cerrado, se abre antes de soltar el orbe y se cierra cuando ya salio.
    void porthole() const
    {
        if (!v.chest_alive || v.frame < 102) return;
        const float x = v.root_x;
        const bool flash = hit(HIT_CHEST);
        if (v.orb_in <= 24)
        {
            once(a, art::PortOpen, x, -71, secs(24 - v.orb_in));
            return;
        }
        uint32_t youngest = NEVER;
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == ROBOT_ORB) youngest = std::min(youngest, v.pieces[i].age);
        if (youngest < 6) return;
        const uint32_t closing = youngest < 18 ? youngest - 6 : v.frame < 114 ? v.frame - 102 : NEVER;
        if (closing != NEVER) hold(a, art::PortClose, x, -71, secs(closing), flash);
        else loop(a, art::PortIdle, x, -71, clock(), flash);
    }

    void hatch() const
    {
        const float x = v.root_x - 10, y = -226;
        const bool flash = hit(HIT_HATCH);
        if (v.hatch_dead_t != NEVER)
        {
            loop(a, art::HatchDam, v.root_x + 2, -73, secs(v.hatch_dead_t));
            return;
        }
        if (v.hatch_open_t == NEVER) return;
        if (v.hatch_close_t != NEVER && v.hatch_close_t < v.hatch_open_t)
        {
            once(a, art::HatchClose, x, y, secs(v.hatch_close_t));
            return;
        }
        const float t = secs(v.hatch_open_t);
        loop(a, art::HatchC, x, y, t, flash);
        loop(a, art::HatchB, x, y, t, flash);
        once(a, art::HatchOpen, x, y, t);
        loop(a, art::HatchA, x + 1, y, t, flash);
    }

    void hatch_damage_top() const
    {
        if (v.hatch_dead_t != NEVER) loop(a, art::HatchDamTop, v.root_x + 1, -73, secs(v.hatch_dead_t));
    }
};
}
