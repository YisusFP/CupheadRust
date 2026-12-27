// Que suena en cada paso de la abeja, en PC y en PSP: sale de los cambios de la vista.
#pragma once
#include "ffi_core.h"
#ifndef __PSP__
#include "audio_internal.h"
#endif
#include "bee_timing.h"
#include "bee_art.h"
#include "bee_sfx_table.h"
#include <algorithm>
#include <cmath>

namespace bee_audio
{
static_assert(SoundCount <= 64, "Bee cue mask overflow");
constexpr uint64_t bit(Sound id) { return 1ull << id; }

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Sound id, bool on) { if (on) play |= bit(id); }
    bool changed() const { return play || loops || stop; }
};

struct Heard
{
    float time = -1, intro = -1;
    int guard = -1, queen = -1, queenTime = -1, head = -1, plane = -1, planeTime = -1, ko = -1;
    uint64_t loops = 0;
    bool dead = false;
    uint16_t turns[BEE_MAX_PIECES] = {};
    int turnCount = 0;

    // Cada gota suena al empezar (bee_timing.h).
    bool honey(float now, const BeeView &v) const
    {
        bool starts = false;
        bee_stage::drips(now, now - time, 0, bee_stage::drips_end(v.queen_act, v.queen_t, now),
                         [&](const bee_stage::Drip &) { starts = true; });
        return starts;
    }

    void projectiles(Sounds &out, const BeeView &v)
    {
        uint16_t next[BEE_MAX_PIECES];
        int count = 0;
        for (int i = 0; i < v.n_pieces && i < int(BEE_MAX_PIECES); ++i)
        {
            const auto &p = v.pieces[i];
            switch (p.kind)
            {
            case BEE_BOMB:
                if (p.h > 0) out.loops |= bit(BombWarning);
                break;
            case BEE_TRIANGLE:
                out.cue(TriangleSpawn, p.t == 1);
                out.cue(TriangleShoot, p.h == 0); // cuadros desde la rafaga: las semillas no llevan edad
                out.loops |= bit(TriangleLoop);
                break;
            case BEE_FOLLOWER: out.loops |= bit(FollowerLoop); break;
            case BEE_SPIT:
            {
                out.cue(Spit, p.t == 1);
                // rotate_cr solo suena al completar la primera media vuelta.
                // El angulo queda fijo varios ticks. La edad identifica la bala.
                if (std::abs(p.angle - (p.facing ? 180.f : 0.f)) > .01f) break;
                bool held = false;
                for (int j = 0; j < turnCount; ++j)
                {
                    if (turns[j] + 1 == p.t)
                    {
                        held = true;
                        turns[j] = 0xFFFF;
                        break;
                    }
                }
                out.cue(BulletTurn, !held);
                next[count++] = p.t;
                break;
            }
            case BEE_BOLT: out.cue(Pylon, p.t == 1); break;
            }
        }
        turnCount = count;
        std::copy_n(next, count, turns);
        for (int i = 0; i < v.n_fx && i < int(BEE_MAX_FX); ++i)
        {
            if (v.fx[i].t != 1) continue;
            out.cue(BombExplode, v.fx[i].kind == 1);
            out.cue(GruntDeath, v.fx[i].kind == 2);
        }
    }

    Sounds tick(const GameState &s)
    {
        using namespace bee_cast;
        Sounds out;
        BeeView v = {};
        const bool valid = s.level_id == LEVEL_BEE && bee_view(&s, &v);
        if (!valid || s.world_time < time)
        {
            out.stop = loops;
            *this = {};
            if (!valid) return out;
        }
        if (v.dead)
        {
            out.stop |= loops;
            loops = 0;
            // En Simple se gana sin que la reina se convierta en avion.
            out.cue(PlaneDeath, !dead && v.plane_flight == DEAD);
            // la cabeza da vueltas: suena al empezar cada una (17 cuadros)
            const auto spins = [](int t) { return t < 40 ? 0 : 1 + int((t - 40) / 42.5f); };
            out.cue(DeathHead, v.plane_flight == DEAD && spins(v.ko_t) > spins(ko));
            ko = v.ko_t;
            dead = true;
            time = s.world_time;
            return out;
        }
        if (s.hp <= 0)
        {
            out.stop |= loops;
            loops = 0;
            time = s.world_time;
            return out;
        }
        if (s.world_time == time)
        {
            out.loops = loops;
            return out;
        }

        out.cue(IntroVocal, time < 0);
        if (s.intro_state == INTRO_STATE_BATTLE)
        {
            const float t = s.intro_timer;
            out.cue(Cutlery, t < INTRO_CARD_START && (intro < 0 || int(t * 1.5f) > int(intro * 1.5f)));
            const float snap = INTRO_CARD_START + .25f;
            out.cue(Snap, intro < snap && t >= snap);
            intro = t;
        }
        out.cue(Honey, !v.plane_flight && time >= 0 && honey(s.world_time, v));
        if (v.guard_step >= MOVE && v.guard_step <= ATTACK) out.loops |= bit(GuardFly);
        if (guard != v.guard_step)
        {
            out.cue(GuardSpawn, v.guard_step == MOVE && guard <= WAIT);
            out.cue(GuardAttack, v.guard_step == ATTACK);
            out.cue(GuardLeave, v.guard_step == LEAVE);
            out.cue(GuardDeath, v.guard_step == FLY);
        }
        projectiles(out, v);

        const int act = v.queen_act;
        const auto at = [&](int tick) { return (queen != act || queenTime < tick) && v.queen_t >= tick; };
        out.cue(Warning, queen != act && (act == WARNING || act == CHAIN));
        if (v.queen_attack == QUEEN_TRIANGLE && act >= CHARGE && act <= ATTACK_END) out.loops |= bit(Shake);
        out.cue(AttackStart, queen != act && act == ATTACK_START);
        if (act >= ATTACK_START && act <= REPEAT) out.loops |= bit(AttackLoop);
        out.cue(AttackEnd, queen != act && act == ATTACK_END);
        const int currentHead = v.head_on ? int(v.head_clip) : -1;
        if (act == CHAIN && currentHead >= 0 && currentHead != head)
        {
            out.cue(AscendVoice, head < 0);
            out.cue(Ascend, head < 0);
            out.cue(SpitStart, currentHead == 1 || currentHead == 4);
            out.cue(SpitDelay, currentHead == 4 && v.spits_left > 0);
            out.cue(Descend, currentHead == 6);
        }
        out.cue(SpitDelay, act == CHAIN && at(SPIT_WAIT_AT));
        if (act == MORPH)
        {
            if (v.queen_t >= ANTIC_AT && v.queen_t < TOSS_AT) out.loops |= bit(Antic);
            out.cue(Toss, at(TOSS_AT));
            out.cue(Cast, at(CAST_AT));
            out.cue(FlyDown, at(MORPH_AT));
        }

        const int flight = v.plane_flight;
        if (flight >= HOVER && flight < DEAD && (flight < SAW_WARN || flight > SWIPE_HOLD))
            out.loops |= bit(PlaneIdle);
        out.cue(SawContinue, flight == SAW_START && plane != flight);
        // SawLoopSFX a los 11 cuadros de la animacion Saw_Continue (27.5 ticks).
        if ((flight == SWIPE || flight == SWIPE_HOLD) && v.plane_t >= 28)
        {
            out.loops |= bit(SawLoop);
            out.cue(SawStart, planeTime < 28 || plane == SAW_WARN);
        }
        out.cue(SawEnd, flight == SAW_END && plane != flight);
        out.stop |= loops & ~out.loops;
        loops = out.loops;
        time = s.world_time;
        guard = v.guard_step;
        queen = act; queenTime = v.queen_t;
        head = currentHead;
        plane = flight; planeTime = v.plane_t;
        return out;
    }
};

#ifndef __PSP__
// Bajo el bloqueo de SDL. Tras una pausa se recupera la misma toma del bucle.
inline void dispatch(AudioEngine &audio, const SoundBank &bank, const Sounds &s)
{
    static_assert(sizeof(bank.sfx_bee) / sizeof(SoundClip) == ClipCount, "Bee bank mismatch");
    static int cursor[SoundCount] = {};
    const auto *fx = bank.sfx_bee;
    for (int i = 0; i < SoundCount; ++i)
    {
        const uint64_t mask = 1ull << i;
        if (!((s.play | s.loops | s.stop) & mask)) continue;
        const Group &g = groups[i];
        if (s.stop & mask)
        {
            for (int j = 0; j < g.count; ++j) audio_stop_clip(&audio, fx + g.takes[j].clip);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        const Take &take = g.takes[cursor[i]];
        if (take.volume <= 0) continue; // dos grupos estan silenciados en la escena
        if (s.play & mask)
        {
            play_clip(audio, fx[take.clip], .65f * take.volume);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        if (s.loops & mask)
        {
            bool playing = false;
            for (const auto &voice : audio.voices)
                playing |= voice.active && voice.loop && voice.clip == fx + take.clip;
            if (!playing) audio_play_sfx_loop_unlocked(&audio, fx + take.clip, .65f * take.volume);
        }
    }
}
#endif
}
