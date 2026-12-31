// Que suena en cada cuadro del Phantom Express, en PC y en PSP: sale de comparar la vista con la del cuadro anterior.
// Tiempos: `AudioManager` en TrainLevel*.cs y eventos de los .anim, comprobados con los sonidos de las trazas
// trace_train_20261221_*_av.jsonl.
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"

namespace train_audio
{
using namespace isle3_audio::train;
constexpr int SoundCount = int(sizeof(groups) / sizeof(*groups));
static_assert(SoundCount <= 64, "Train cue mask overflow");

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Event id, bool on) { if (on) play |= 1ull << id; }
    void loop(Event id, bool on) { if (on) loops |= 1ull << id; }
};

// `PieceKind` de core/src/levels/train/view.rs.
enum : uint8_t { SPECTER = 1, EYE = 2, PUMPKIN = 3, SKULL = 5, HAND = 6, GHOUL = 7, GHOST = 9, HEART = 11 };

// Lo que hay que recordar de un cuadro; la vista entera pesa 2.8 KB.
struct Heard
{
    float time = -1, clock = 0, between = 0, cannon = -1, attack = -9, slap = -1, run = -1;
    float fallen[2] = {-1, -1};
    uint64_t loops = 0;
    uint8_t stage = 0, specter = 0, skull = 0, hand = 0, door = 0, eyes = 0, rising = 0, pumpkins = 0, ghosts = 0;
    uint8_t ghoul[2] = {8, 8};
    bool intro = false, valves = true, engine = false, dead = false;

    Sounds tick(const GameState &state)
    {
        Sounds out;
        static TrainView v;
        const bool valid = state.level_id == LEVEL_TRAIN && train_view(&state, &v);
        if (!valid || time < 0 || state.world_time < time)
        {
            out.stop = loops;
            *this = {};
            if (!valid) return out;
        }
        Heard now = *this;
        now.time = state.world_time, now.clock = v.clock, now.between = v.between_t;
        now.stage = v.stage, now.valves = v.valves_on, now.engine = v.engine_on, now.dead = v.dead;
        now.cannon = v.cannon_t, now.attack = v.attack_t;
        now.look(v);
        listen(out, now);
        if (now.dead || state.hp <= 0) out.loops = 0;
        out.stop |= loops & ~out.loops;
        now.loops = out.loops;
        *this = now;
        return out;
    }

private:
    void look(const TrainView &v)
    {
        specter = skull = hand = door = eyes = rising = pumpkins = ghosts = 0;
        ghoul[0] = ghoul[1] = 8;
        fallen[0] = fallen[1] = slap = run = -1;
        for (int i = 0; i < v.n_pieces && i < int(TRAIN_MAX_PIECES); ++i)
        {
            const TrainPiece &p = v.pieces[i];
            const int right = p.flags & TRAIN_MIRROR ? 1 : 0;
            switch (p.kind)
            {
            case SPECTER: specter = p.state, intro |= p.t >= 1.f / 24; break;
            case EYE: ++eyes, rising += p.state == 0; break;
            case PUMPKIN: pumpkins += p.state == 1; break;
            case SKULL: skull = p.state; break;
            case HAND: hand = p.state, slap = p.vx; break;
            case GHOUL: ghoul[right] = p.state, fallen[right] = p.vy; break;
            case GHOST: ghosts += p.state == 3; break;
            case HEART: door = p.state, run = p.t; break;
            }
        }
    }

    // `run` pisa dos veces por vuelta de 40 cuadros (`IronStepSFX`).
    static int steps(float t)
    {
        const float f = t * 60;
        return f < 0 ? 0 : int((f + 37.5f) / 40) + int((f + 22.5f) / 40);
    }

    void listen(Sounds &s, const Heard &b) const
    {
        const Heard &a = *this;
        const auto enters = [](uint8_t was, uint8_t is, uint8_t state) { return is == state && was != state; };
        const auto crosses = [](float was, float is, float at) { return was < at && is >= at; };
        const bool next = b.stage != a.stage;

        // El vagon y las calabazas
        s.cue(HandCarValvesSpin, a.valves && !b.valves);
        s.cue(PumpkinDie, b.pumpkins > a.pumpkins);
        // Fase 1: cada ojo suena al nacer y otra vez en cada salto
        s.cue(BlindspecterIntro, b.intro && !a.intro);
        s.cue(BlindspectorAttack, b.eyes > a.eyes);
        s.cue(BlindspectorEyeBounce, b.rising > a.rising);
        s.cue(BlindspectorDeath, b.stage == 0 && enters(a.specter, b.specter, 5));
        // Fase 2 (cabeza: 1 entra, 3 sale, 4 muere)
        s.cue(TopExplode, next && (b.stage == 1 || b.stage == 2));
        s.cue(PassengerCarExplode, next && b.stage == 1);
        s.cue(SkeletonUp, enters(a.skull, b.skull, 1));
        s.cue(SkeletonHandSlap, crosses(a.slap, b.slap, 0) && b.skull != 4);
        s.cue(SkeletonHandOut, enters(a.hand, b.hand, 3) && b.skull != 4);
        s.cue(SkeletonHandDeath, enters(a.skull, b.skull, 4));
        // Fase 3 (ghoul: 3 carga, 5 rayo, 6 termina)
        s.cue(LollipopGhoulIntro, next && b.stage == 2);
        for (int i = 0; i < 2; ++i)
        {
            const bool fell = b.fallen[i] >= 0;
            s.cue(LollipopGhoulAttackStart, !fell && enters(a.ghoul[i], b.ghoul[i], 3));
            s.loop(LollipopGhoulAttackLoop, !fell && b.ghoul[i] == 5);
            s.cue(LollipopGhoulAttackEnd, enters(a.ghoul[i], b.ghoul[i], 6));
            s.cue(LollipopGhoulDie, fell && a.fallen[i] < 0);
        }
        s.cue(CannonShoot, crosses(a.cannon, b.cannon, .45f));
        s.cue(LollipopCannonGhostDeath, b.ghosts > a.ghosts);
        // Fase 4 (puerta: 0 cerrada, 1 abriendose, 2 abierta, 3 cerrandose)
        s.cue(EngineCarRageLoop, b.stage == 2 && crosses(a.between, b.between, 297.f / 60));
        s.cue(EngineBossRunStart, b.engine && !a.engine);
        s.loop(EngineBossRunLoop, b.engine && b.run >= 3);
        s.loop(EngineBossFireIdle, b.engine && b.run >= 3);
        // se oye al pedir el ataque (`projectileDelay` = 4.2 s -> 28 f antes de terminar la vuelta de `run`)
        s.cue(EngineBossAttack, crosses(a.attack, b.attack, -28.f / 60));
        s.cue(EngineBossDoor, enters(a.door, b.door, 2));
        s.cue(EngineBossDoorShut, a.door == 3 && b.door == 0 && !b.dead);
        s.cue(EngineStep, b.engine && !b.dead && b.attack < 0 && steps(b.run) > steps(a.run));
        s.cue(EngineBossDie, b.dead && !a.dead && b.engine);
    }
};
}
