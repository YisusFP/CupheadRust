// Los sonidos de la Baronesa: salen de los cambios de clip de la vista, como los eventos de animacion de Unity.
#pragma once
#include "baroness_ids.h"
#include <cmath>

namespace bonbon
{
enum Sound {
    GateOpen, GateClose, Roar, Fire, Roll, BeanSpawn, Land, Angry, IntroA, IntroB,
    Effort, Pop, Grab, Hands, Go, Yank, LidOpen, LidClose, Split, Reform,
    JawDeath, BeanDeath, Jump, Cane, Feet, Shoot, SoundCount
};
struct Sounds
{
    unsigned play = 0, start = 0, stop = 0;
    bool changed() const { return play || start || stop; }
};

// Lo que se compara de un muestreo al siguiente.
struct Heard
{
    BaronessView v = {};
    int count[P_DYING_JAW + 1] = {};
    int bean_deaths = 0;
    float chase = 0;

    static Heard of(const BaronessView &v)
    {
        Heard h;
        h.v = v;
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

inline Sounds sounds(const GameState &s)
{
    static Heard last;
    static unsigned loops = 0;
    static float last_time = 0;
    static bool primed = false;
    Sounds out;
    if (s.level_id != LEVEL_BARONESS || s.world_time < last_time)
    {
        out.stop = loops;
        loops = 0;
        last = {};
        primed = false;
    }
    last_time = s.world_time;
    BaronessView v = {};
    if (s.level_id != LEVEL_BARONESS || !baroness_view(&s, &v)) return out;
    const Heard now = Heard::of(v);
    if (!primed)
    {
        primed = true;
        last = now;
        return out;
    }
    const auto cue = [&](int id, bool on) { if (on) out.play |= 1u << id; };
    // El clip `clip` acaba de pasar por el segundo `at`.
    const auto at = [](const BaronessTrack &t, const BaronessTrack &before, int clip, float when)
    { return t.clip == clip && t.t >= when && (before.clip != clip || before.t < when); };
    const auto enters = [](const BaronessTrack &t, const BaronessTrack &before, int clip)
    { return t.clip == clip && before.clip != clip; };
    const auto lady = [&](int clip, float when) { return at(v.lady, last.v.lady, clip, when); };
    const auto boss = [&](int id, int clip)
    { return v.boss_id == id && last.v.boss_id == id && enters(v.boss, last.v.boss, clip); };
    const auto chase = [&](float when) { return last.chase < when && now.chase >= when; };
    // los brazos repiten un bucle de 23 cuadros
    const auto hand = [&](float when)
    {
        return v.stage == 3 && !v.dead &&
               std::floor((now.chase - when) * 24 / 23) > std::floor((last.chase - when) * 24 / 23);
    };

    cue(GateOpen, enters(v.castle, last.v.castle, C_OPEN));
    cue(GateClose, enters(v.castle, last.v.castle, C_CLOSE));
    cue(IntroA, lady(L_INTRO, 8 * FRAME));
    cue(IntroB, lady(L_INTRO, 21 * FRAME));
    cue(Angry, lady(L_MAD_START, 8 * FRAME));
    cue(Pop, lady(L_MAD_START, 0) || lady(L_MAD_END, 0));
    cue(Effort, lady(L_INTRO, 62 * FRAME) || lady(L_POP_UP, 0) || lady(L_TO_IDLE_1, FRAME));
    cue(Cane, lady(L_BREAK, 0));
    cue(Yank, lady(L_BREAK, 6 * FRAME));
    cue(Grab, enters(v.castle, last.v.castle, C_TR4));
    // el castillo se levanta a los 187 cuadros de juego
    cue(Roar, v.stage == 2 && chase(187.f / 60 + 9 * FRAME));
    cue(Go, v.stage == 2 && chase(187.f / 60 + 25 * FRAME));
    cue(Hands, hand(11 * FRAME) || hand(19 * FRAME));

    cue(Fire, now.count[P_BUNCH] > last.count[P_BUNCH]);
    cue(Roll, now.count[P_MINT] > last.count[P_MINT]);
    cue(BeanSpawn, now.count[P_BEAN] > last.count[P_BEAN]);
    cue(BeanDeath, now.bean_deaths > last.bean_deaths);
    cue(LidOpen, now.gum(5, 8) && !last.gum(5, 8) && !last.gum(10, 10));
    cue(LidClose, now.gum(9, 9) && !last.gum(9, 9));
    cue(Split, boss(B_WAFFLE, 3));
    cue(Reform, boss(B_WAFFLE, 4));
    cue(Land, boss(B_CUPCAKE, 3));
    cue(Jump, boss(B_CUPCAKE, 5));
    cue(JawDeath, last.v.boss_id == B_JAW && v.boss_id != B_JAW);

    bool rolling = v.boss_id == B_GUMBALL;
    for (int i = 0; i < pieces_of(v); ++i)
        rolling |= v.pieces[i].kind == P_HUSK && v.pieces[i].variant == B_GUMBALL;
    unsigned next = 0;
    if (!v.dead && rolling)
    {
        next |= 1u << Feet;
        if (now.gum(5, 8) || now.gum(10, 10)) next |= 1u << Shoot;
    }
    out.start = next & ~loops;
    out.stop |= loops & ~next;
    loops = next;
    last = now;
    return out;
}
}
