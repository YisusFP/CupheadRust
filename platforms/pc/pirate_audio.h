// Que suena en cada cuadro de Captain Brineybeard, en PC y en PSP: sale de comparar la vista con la del cuadro anterior.
// Tiempos: eventos de los .anim y `AudioManager` en PirateLevel*.cs, comprobados con los sonidos de las trazas
// trace_pirate_20261221_*_av.jsonl.
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"

namespace pirate_audio
{
using namespace isle3_audio::pirate;
constexpr int SoundCount = int(sizeof(groups) / sizeof(*groups));
static_assert(SoundCount <= 64, "Pirate cue mask overflow");

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Event id, bool on) { if (on) play |= 1ull << id; }
    void loop(Event id, bool on) { if (on) loops |= 1ull << id; }
};

// `first`: no hay cuadro anterior (`a` esta en cero).
inline Sounds listen(const PirateView &a, const PirateView &b, bool first)
{
    Sounds s;
    const auto clip = [&](unsigned c, unsigned tick) {
        return b.pirate_clip == c && b.pirate_clip_t >= tick &&
               (first || a.pirate_clip != b.pirate_clip || a.pirate_clip_t < tick);
    };
    const auto enters = [](uint32_t before, uint32_t now, uint32_t stage) { return now == stage && before != stage; };
    const auto crosses = [](uint32_t before, uint32_t now, uint32_t tick) { return before < tick && now >= tick; };

    // El pirata (`pirate_clip`: 1 risa, 2 saca la pistola, 4 dispara, 5 la guarda, 6 silba)
    s.cue(Laugh, clip(1, 0));
    s.cue(GunStart, clip(2, 40));
    s.cue(GunShoot, clip(4, 15));
    s.cue(GunEnd, clip(5, 0));
    s.cue(PirateFoot, clip(6, 53));
    s.cue(Whistle, clip(6, 68));
    s.cue(FallDeath, b.ko && !a.ko && b.pirate_present);
    // Barril, canon y periscopio
    s.cue(BarrelDropAttack, enters(a.barrel_stage, b.barrel_stage, 1));
    s.cue(ShipCannonChew, crosses(a.cannon_t, b.cannon_t, 18));
    s.cue(ShipCannonFire, crosses(a.cannon_t, b.cannon_t, 88));
    s.cue(PeriscopeWarning, enters(a.scope_t, b.scope_t, 1));
    // Tiburon
    s.cue(SharkWarning, enters(a.shark_stage, b.shark_stage, 1));
    s.cue(SharkAttack, enters(a.shark_stage, b.shark_stage, 2));
    s.loop(SharkExitNormalLoop, b.shark_stage == 3);
    // Pulpo (`PlayPopSFX` es del arranque del ataque: una vez, no por gota)
    s.cue(SquidEnter, enters(a.squid_stage, b.squid_stage, 1));
    s.loop(SquidAttackLoop, b.squid_stage == 2);
    s.cue(SquidAttackPop, b.squid_stage == 2 && b.squid_t >= 5 && (a.squid_stage != 2 || a.squid_t < 5));
    s.cue(SquidExit, enters(a.squid_stage, b.squid_stage, 3));
    s.cue(SquidDeath, enters(a.squid_stage, b.squid_stage, 4));
    s.cue(SquidBlackoutScreen, b.ink > 0 && a.ink <= 0);
    // Perros
    for (size_t i = 0; i < PIRATE_N_DOGS; ++i)
    {
        const uint32_t was = a.dogs[i].stage, now = b.dogs[i].stage;
        s.cue(DogfishJump, enters(was, now, 1));
        s.cue(DogfishSlide, enters(was, now, 2));
        s.cue(DogfishDeathPoof, enters(was, now, 3));
        s.cue(DogfishDeathFlap, enters(was, now, 3));
        if (enters(was, now, 3)) s.stop |= 1ull << DogfishJump;
    }
    // El barco: 2 es la mueca y 7 el laser. En `shots`, `kind` son los cuadros que lleva volando
    s.cue(BoatTransform, enters(a.boat_stage, b.boat_stage, 2));
    s.cue(ShipBeamFire, enters(a.boat_stage, b.boat_stage, 7));
    for (size_t i = 0; i < PIRATE_N_SHOTS; ++i)
        s.cue(ShipUvulaShoot, b.shots[i].kind == 1 || (b.shots[i].kind && b.shots[i].kind < (a.shots[i].kind ? a.shots[i].kind : ~0u)));
    return s;
}

// Lo mismo llevando la cuenta de lo que ya suena (PSP; en PC lo hace isle3_boss_audio.h).
struct Heard
{
    PirateView was = {};
    float time = -1;
    uint64_t loops = 0;
    bool over = false;

    Sounds tick(const GameState &state)
    {
        Sounds out;
        PirateView now = {};
        const bool valid = state.level_id == LEVEL_PIRATE && pirate_view(&state, &now);
        if (!valid || state.world_time < time)
        {
            const uint64_t left = loops;
            *this = {};
            out.stop = left;
            if (!valid) return out;
        }
        if (over || (state.world_time == time && !now.ko))
        {
            out.loops = loops;
            return out;
        }
        const uint64_t cut = out.stop;
        out = listen(was, now, time < 0);
        if (now.ko || state.hp <= 0) out.loops = 0;
        out.stop |= cut | (loops & ~out.loops);
        loops = out.loops;
        time = state.world_time;
        over = now.ko != 0;
        was = now;
        return out;
    }
};
}
