// Que suena en cada paso de Werner, en PC y en PSP: sale de los cambios de la vista. Los tiempos son los eventos de los
// `.anim` y los de `MouseLevel*.cs`, comprobados con los sonidos de las trazas de Steam.
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"

namespace mouse_audio
{
using namespace isle3_audio::mouse;
static_assert(sizeof(groups) / sizeof(*groups) <= 64, "Mouse cue mask overflow");
constexpr uint64_t bit(Event id) { return 1ull << id; }

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Event id, bool on = true) { if (on) play |= bit(id); }
};

// Los clips de core/src/levels/mouse/view.rs que se oyen.
enum { CAN_DASH = 4, CAN_ROLL, CAN_BRAKE, CAN_BOOM };
enum { TOP_INTRO = 2, TOP_CANNON, TOP_CANNON_SHOT = 5, TOP_CATAPULT = 7, TOP_PUMP, TOP_THROW = 10 };
enum { RAT_UP = 1, RAT_DYING = 8 };
enum { FLAME_OFF, FLAME_BURNS = 2 };
enum { GHOST_INTRO, GHOST_FIRE = 5, GHOST_DEATH };
enum { PAW_RAISE = 1, PAW_SLAP, PAW_HIT, PAW_LEAVE };
enum { HEAD_JAIL_END = 8, SPRING_LANDS = 2, CHERRY_BURSTS = 2, FX_WOOD = 4 };
constexpr int CAT_INTRO_AT = 113, LATER = 60; // `timedAudio*_cr`: un segundo despues

struct Heard
{
    float time = -1;
    uint64_t loops = 0;
    uint16_t clock = 0, ko = 0;
    // Lo que habia en el cuadro anterior.
    uint8_t can = 0, top = 0, rat = 0, flame = 0, head = 0, paw = 0, springs = 0;
    uint16_t can_t = 0, paw_t = 0, cat_t = 0, saws = 0;
    bool up = false, shelf = false, dead = false;
    int snarky = 0, claw = 0; // cuadros que faltan

    Sounds tick(const GameState &s)
    {
        Sounds out;
        static MouseView v;
        const bool valid = s.level_id == LEVEL_MOUSE && mouse_view(&s, &v);
        const bool first = time < 0 || s.world_time < time;
        if (!valid || first)
        {
            out.stop = loops;
            *this = {};
            if (!valid) return out;
        }
        else if (v.clock == clock && v.ko_t == ko && v.dead == dead && s.world_time == time && v.top_clip == top)
        {
            out.loops = loops; // pausa del parry o tarjeta del K.O.
            return out;
        }

        out.cue(CanIntro, v.top_clip == TOP_INTRO && top != TOP_INTRO);
        sprites(out, v);
        if (!v.dead)
        {
            can_and_rat(out, v);
            cat(out, v);
            if (v.can_clip == CAN_DASH || v.can_clip == CAN_ROLL) out.loops |= bit(CanDashLoop);
            out.cue(SnarkyVoice, snarky && !--snarky);
        }
        else if (!dead)
            screams(out, v);
        scissor(out, v);
        out.cue(CatClawEnd, claw && !--claw);
        if (s.hp <= 0) out.loops = 0;
        out.stop |= loops & ~out.loops;

        loops = out.loops;
        time = s.world_time;
        clock = v.clock, ko = v.ko_t, dead = v.dead;
        can = v.can_clip, can_t = v.can_t, top = v.top_clip, rat = v.rat_clip, flame = v.flame_step;
        head = v.head_clip, paw = v.paw_clip, paw_t = v.paw_t, cat_t = v.stage == 4 ? v.cat_t : 0;
        up = v.scissor_up, shelf = v.shelf_t != MOUSE_NEVER;
        return out;
    }

private:
    void screams(Sounds &out, const MouseView &v) const
    {
        const bool leaves = v.stage >= 2 && v.stage < 4 && v.rat_clip == RAT_DYING && rat != RAT_DYING;
        out.cue(ScreamVoice, leaves);
        out.cue(ScreamDeathVoice, leaves && flame == FLAME_OFF); // solo si no estaba escupiendo fuego
    }

    void scissor(Sounds &out, const MouseView &v) const
    {
        const bool rises = v.stage >= 2 && v.stage < 4 && v.scissor_up && !up;
        out.cue(BrokenCanScissorGoingUp, rises);
        out.cue(SnarkyVoice, rises && !v.dead);
        out.cue(BrokenCanScissorGoingDown, v.stage >= 2 && v.stage < 4 && !v.scissor_up && up);
    }

    void can_and_rat(Sounds &out, const MouseView &v)
    {
        const auto opens = [&](int clip) { return v.top_clip == clip && top != clip; };
        const auto dash = [&](int at) { return v.can_clip == CAN_DASH && v.can_t >= at && (can != CAN_DASH || can_t < at); };
        const auto boom = [&](int at) { return v.can_clip == CAN_BOOM && v.can_t >= at && (can != CAN_BOOM || can_t < at); };
        out.cue(CanCannonEnd, opens(TOP_CANNON));
        out.cue(CanCannonShoot, opens(TOP_CANNON_SHOT));
        out.cue(CanCatapultGlug, opens(TOP_PUMP));
        out.cue(CanCatapultShoot, opens(TOP_THROW));
        if (opens(TOP_CANNON) || (opens(TOP_CATAPULT) && top < TOP_CATAPULT)) snarky = LATER;
        out.cue(ChargeVoice, dash(100));
        out.cue(CanDashStart, dash(147));
        const bool brakes = v.can_clip == CAN_BRAKE && can != CAN_BRAKE;
        out.cue(CanDashStop, brakes);
        out.cue(CanDashEnd, brakes);
        out.cue(CanExplodePre, boom(0));
        out.cue(CanExplode, boom(120));
        out.cue(Phase2BackgroundShelfDrop, v.shelf_t != MOUSE_NEVER && !shelf);
        out.cue(Flamethrower, v.flame_step == FLAME_BURNS && flame != FLAME_BURNS);
        screams(out, v);
    }

    void cat(Sounds &out, const MouseView &v)
    {
        out.cue(CatIntro, v.stage == 4 && v.cat_t >= CAT_INTRO_AT && cat_t < CAT_INTRO_AT);
        out.cue(CatJailEnd, v.head_clip == HEAD_JAIL_END && head != HEAD_JAIL_END);
        out.cue(CatPawAttack, v.paw_clip == PAW_HIT && paw == PAW_RAISE);
        out.cue(CatPawAttack, v.paw_clip == PAW_SLAP && v.paw_t >= 8 && (paw != PAW_SLAP || paw_t < 8));
        if (v.paw_clip == PAW_LEAVE && paw != PAW_LEAVE) claw = LATER;
    }

    // Los dibujos sueltos traen su reloj, y cada cuadro pasa una sola vez.
    void sprites(Sounds &out, const MouseView &v)
    {
        uint16_t cutting = 0;
        int now = 0;
        for (int i = 0; i < v.n_sprites && i < int(MOUSE_MAX_SPRITES); ++i)
        {
            const MouseSprite &p = v.sprites[i];
            switch (p.kind)
            {
            case MOUSE_SAW:
                if (p.state) cutting |= 1u << p.variant;
                break;
            case MOUSE_SPRING:
                ++now;
                out.cue(CanSpringboardLand, p.state == SPRING_LANDS && p.t == 0);
                break;
            case MOUSE_CHERRY: out.cue(CannonBombExplode, p.state == CHERRY_BURSTS && p.t == 0); break;
            case MOUSE_FX: out.cue(DebrisSmash, p.state == FX_WOOD && p.t == 1); break;
            case MOUSE_GHOST:
                out.cue(GhostMouseWail, p.state == GHOST_INTRO && p.t == 5);
                out.cue(p.pink ? GhostMouseLaugh : GhostAttack, p.state == GHOST_FIRE && p.t == 0);
                out.cue(GhostDeathStart, p.state == GHOST_DEATH && p.t == 0);
                out.cue(GhostDeath, p.state == GHOST_DEATH && p.t == 55);
                break;
            }
        }
        const bool launched = now > springs && v.stage == 0;
        out.cue(CanSpringboardShoot, launched);
        if (launched) snarky = LATER;
        const unsigned fresh = cutting & ~saws;
        // `fullAttack_cr`: las seis de un lado a la vez
        const bool wall = (fresh & 63) == 63 || fresh >> 6 == 63;
        out.cue(BuzzsawWall, wall);
        out.cue(BuzzsawSmall, fresh && !wall);
        saws = cutting;
        springs = uint8_t(now);
    }
};
}
