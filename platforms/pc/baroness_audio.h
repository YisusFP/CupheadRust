// Los sonidos de la Baronesa: salen de los cambios de clip de la vista, como los eventos de animacion de Unity.
#pragma once
#include "baroness_ids.h"
#include <cmath>

#include "baroness_sfx_table.h"
#include <cstdint>

namespace bonbon
{
static_assert(SoundCount <= 64, "Baroness cue mask overflow");

// Rotacion independiente por evento, sin tocar el RNG del juego.
inline int pickTake(int id)
{
    static int cursor[SoundCount] = {};
    const Group &g = groups[id];
    int clip = g.clip[cursor[id]];
    cursor[id] = (cursor[id] + 1) % g.count;
    return clip;
}

struct Sounds
{
    uint64_t play = 0, start = 0, stop = 0;
    bool changed() const { return play || start || stop; }
};

// Lo que se compara de un muestreo al siguiente. Sin las piezas de la vista: en PSP se copia en cada tick.
struct Heard
{
    struct
    {
        BaronessTrack castle, lady, boss;
        float clock;
        uint8_t boss_id;
    } v = {};
    int count[P_DYING_JAW + 1] = {};
    int bean_deaths = 0;
    float chase = 0;

    static Heard of(const BaronessView &v)
    {
        Heard h;
        h.v = {v.castle, v.lady, v.boss, v.clock, v.boss_id};
        for (int i = 0; i < pieces_of(v); ++i)
        {
            const BaronessPiece &p = v.pieces[i];
            if (p.kind <= P_DYING_JAW) ++h.count[p.kind];
            if (p.kind == P_FX && (p.variant == FX_BEAN || p.variant == FX_PINK_BEAN)) ++h.bean_deaths;
            if (p.kind == P_CHASE_BARONESS) h.chase = p.t;
        }
        return h;
    }
    bool gum(const int first, const int last) const
    {
        return v.boss_id == B_GUMBALL && v.boss.clip >= first && v.boss.clip <= last;
    }
};

inline bool &reset_flag() { static bool f = false; return f; }
inline bool &resync_flag() { static bool f = false; return f; }
inline void reset() { reset_flag() = true; resync_flag() = false; }
inline void reset_loops() { resync_flag() = true; }

inline Sounds sounds(const GameState &s)
{
    static Heard last;
    static uint64_t loops = 0;
    static float last_time = 0;
    static bool primed = false;
    Sounds out;
    if (reset_flag())
    {
        reset_flag() = false;
        loops = 0;
        last = {};
        last_time = 0;
        primed = false;
    }
    if (resync_flag())
    {
        resync_flag() = false;
        loops = 0;
    }
    if (s.level_id != LEVEL_BARONESS || s.world_time < last_time)
    {
        out.stop = loops;
        loops = 0;
        last = {};
        primed = false;
    }
    last_time = s.world_time;
    BaronessView v;
    if (s.level_id != LEVEL_BARONESS || !baroness_view(&s, &v)) return out;
    const Heard now = Heard::of(v);
    if (!primed)
    {
        primed = true;
        last = now;
        return out;
    }
    const auto cue = [&](int id, bool on) { if (on) out.play |= 1ull << id; };
    // El clip `clip` acaba de pasar por el segundo `at`.
    const auto at = [](const BaronessTrack &t, const BaronessTrack &before, int clip, float when)
    { return t.clip == clip && t.t >= when && (before.clip != clip || before.t < when); };
    const auto enters = [](const BaronessTrack &t, const BaronessTrack &before, int clip)
    { return t.clip == clip && before.clip != clip; };
    const auto lady = [&](int clip, float when) { return at(v.lady, last.v.lady, clip, when); };
    const auto boss = [&](int id, int clip)
    { return v.boss_id == id && v.boss.clip == clip && (last.v.boss_id != id || last.v.boss.clip != clip); };
    // Los tiempos del clip pueden seguir avanzando durante varios ciclos.
    const auto crossed = [](float before, float t, int frame, int period)
    {
        return std::floor((t * 24 - frame) / period) > std::floor((before * 24 - frame) / period);
    };
    const auto hand = [&](int frame)
    { return v.stage == 3 && !v.dead && crossed(last.chase, now.chase, frame, 23); };

    cue(GateOpen, enters(v.castle, last.v.castle, C_OPEN));
    cue(GateClose, enters(v.castle, last.v.castle, C_CLOSE));
    cue(IntroA, lady(L_INTRO, 8 * FRAME));
    cue(IntroB, lady(L_INTRO, 21 * FRAME));
    cue(Angry, lady(L_MAD_START, 8 * FRAME));
    cue(Pop, lady(L_MAD_START, 0) || lady(L_MAD_END, 0));
    cue(Effort, lady(L_INTRO, 62 * FRAME) || lady(L_POP_UP, FRAME) || lady(L_TO_IDLE_1, FRAME));
    cue(HeadOpen, lady(L_POP_UP, 0));
    // suena al decidir irse; el clip de esconderse espera a que acabe el que va
    cue(HeadClosed, last.v.lady.out[0] && !v.lady.out[0]);
    // El mecanismo del baston no tiene evento explicito en el export.
    cue(Clockwork, lady(L_GRAB, 0));
    cue(Cane, lady(L_BREAK, 0));
    cue(Yank, lady(L_BREAK, 6 * FRAME));
    cue(Grab, enters(v.castle, last.v.castle, C_TR4));
    cue(Roar, enters(v.castle, last.v.castle, 8));
    cue(Go, at(v.castle, last.v.castle, C_TR10, 2 * FRAME));
    cue(Hands, hand(11) || hand(19));

    cue(Fire, now.count[P_BUNCH] > last.count[P_BUNCH]);
    cue(Roll, now.count[P_MINT] > last.count[P_MINT]);
    cue(BeanSpawn, now.count[P_BEAN] > last.count[P_BEAN]);
    cue(BeanDeath, now.bean_deaths < last.bean_deaths); // `DeathComplete`: al acabar de deshacerse
    cue(LidOpen, now.gum(5, 8) && !last.gum(5, 8) && !last.gum(10, 10));
    cue(LidClose, now.gum(9, 9) && !last.gum(9, 9));
    const auto cycle = [&](int id, int frame, int period)
    {
        if (v.boss_id != id || v.boss.clip != 0) return false;
        if (boss(id, 0) || v.boss.t < last.v.boss.t) return v.boss.t >= frame * FRAME;
        return crossed(last.v.boss.t, v.boss.t, frame, period);
    };
    cue(Flap, cycle(B_WAFFLE, 0, 9) ||
              (v.boss_id == B_WAFFLE && at(v.boss, last.v.boss, 1, 4 * FRAME)));
    cue(Split, boss(B_WAFFLE, 2));
    cue(Reform, boss(B_WAFFLE, 4));
    cue(Land, boss(B_CUPCAKE, 3));
    cue(Jump, boss(B_CUPCAKE, 0));
    cue(Spin, boss(B_CUPCAKE, 1));
    cue(Bite, cycle(B_CANDY, 33, 50));
    const float dt = v.clock - last.v.clock;
    for (int i = 0; i < pieces_of(v); ++i)
    {
        const BaronessPiece &p = v.pieces[i];
        // Tras los 10 cuadros de entrada, muerde en el 2 y el 11 del bucle.
        if (p.kind != P_CORN || p.t < 12 * FRAME || dt <= 0) continue;
        cue(MiniBite, crossed(p.t - dt, p.t, 12, 21) || crossed(p.t - dt, p.t, 21, 21));
    }
    cue(JawMouth, cycle(B_JAW, 0, 12) || boss(B_JAW, 1));
    cue(JawDeath, last.v.boss_id == B_JAW && v.boss_id != B_JAW);

    if (out.play & (1ull << JawDeath)) out.stop |= 1ull << JawMouth;

    bool rolling = v.boss_id == B_GUMBALL;
    for (int i = 0; i < pieces_of(v); ++i)
        rolling |= v.pieces[i].kind == P_HUSK && v.pieces[i].variant == B_GUMBALL;
    uint64_t next = 0;
    if (!v.dead && rolling)
    {
        next |= 1ull << Feet;
        if (v.boss_id == B_GUMBALL && v.boss.out[0]) next |= 1ull << Shoot;
    }
    out.start = next & ~loops;
    out.stop |= loops & ~next;
    loops = next;
    last = now;
    return out;
}
}
