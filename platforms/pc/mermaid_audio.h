// Que suena en cada cuadro de Cala Maria, en PC y en PSP: sale de comparar la vista con la del cuadro anterior.
// Tiempos: eventos de los .anim y `AudioManager` en FlyingMermaidLevel*.cs, comprobados con los sonidos de las trazas
// trace_flyingmermaid_20261221_*_av.jsonl.
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"
#include <cmath>

namespace mermaid_audio
{
using namespace isle3_audio::mermaid;
constexpr int SoundCount = int(sizeof(groups) / sizeof(*groups));
static_assert(SoundCount <= 64, "Mermaid cue mask overflow");

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Event id, bool on) { if (on) play |= 1ull << id; }
    void loop(Event id, bool on) { if (on) loops |= 1ull << id; }
};

// Estados del core que importan aqui (`queen`, `merdusa`, `critters` y `MermaidPiece::kind`).
enum : uint8_t { YELL = 2, SUMMON = 3, FISH = 4, TRANSFORM = 5 };
enum : uint8_t { MED_INTRO = 1, MED_ZAP_START = 3, MED_ZAP = 4, MED_ZAP_END = 5 };
enum : uint8_t { RISE = 1, WAKE = 2, ACT = 3, DYING = 5 };
enum : uint8_t { P_CANNON = 5, P_PUFF = 32, P_EEL = 33 };

// Estado de cada anguila (0 = escondida).
inline void eel_states(const MermaidView &v, uint8_t (&st)[8])
{
    for (uint8_t &s : st) s = 0;
    for (int i = 0; i < v.n_pieces; ++i)
        if (v.pieces[i].kind == P_EEL) st[v.pieces[i].variant >> 4 & 7] = v.pieces[i].variant & 15;
}

// Un pez globo recibio un golpe: su destello volvio a empezar. Suben en vertical, asi que `x` dice cual es.
inline bool puffer_hit(const MermaidView &a, const MermaidView &b)
{
    for (int i = 0; i < b.n_pieces; ++i)
    {
        const MermaidPiece &now = b.pieces[i];
        if (now.kind != P_PUFF || now.vx <= 0) continue;
        for (int k = 0; k < a.n_pieces; ++k)
            if (a.pieces[k].kind == P_PUFF && a.pieces[k].x == now.x && std::abs(a.pieces[k].y - now.y) < 40 &&
                now.vx > a.pieces[k].vx) return true;
    }
    return false;
}

// `first`: no hay cuadro anterior (`a` esta en cero).
inline Sounds listen(const MermaidView &a, const MermaidView &b, bool first)
{
    Sounds s;
    const auto enters = [](uint8_t was, uint8_t now, uint8_t st) { return now == st && was != st; };
    const auto crosses = [](float was, float now, float at) { return was < at && now >= at; };
    s.cue(Intro, first);
    if (first) return s;

    // La sirena. `queen_pt` es el reloj del paso dentro del ataque
    const bool same = a.queen_act == b.queen_act;
    const uint8_t was = same ? a.queen_phase : 255, now = b.queen_phase;
    const float pt = was == now ? a.queen_pt : -1.f;
    if (b.queen_act == YELL)
    {
        s.cue(YellStart, now == 0 && crosses(pt, b.queen_pt, 1.f / 3));
        // el evento esta al principio de `mermaid_yell_attack`, que da vueltas de 1/6 s mientras tiene la boca abierta
        s.cue(YellAttack, now == 3 && std::floor(b.queen_pt * 6 + .01f) > std::floor(pt * 6 + .01f));
    }
    if (b.queen_act == SUMMON)
    {
        s.cue(SummonLoopStart, enters(was, now, 1));
        // `holdAfterCreature` (1 s): se corta sin esperar a que la animacion acabe su vuelta
        s.loop(SummonLoop, now == 2 && b.queen_pt < 1);
        s.cue(SummonLoopEnd, now == 2 && crosses(pt, b.queen_pt, 1));
        s.cue(MerdusaPufferFishBubbleUp, enters(was, now, 2) && !enters(a.seahorse_st, b.seahorse_st, RISE) &&
                                             !enters(a.turtle_st, b.turtle_st, RISE));
    }
    if (b.queen_act == FISH)
    {
        s.cue(TuckdownLaugh, now == 0 && crosses(pt, b.queen_pt, .7917f));
        s.cue(FishAttack, was == 4 && now != 4);
        s.cue(FishLaunch, enters(was, now, 8));
    }
    s.cue(Transform, enters(a.queen_act, b.queen_act, TRANSFORM));

    // Lo que invoca. El caballito canta al acabar de subir (`riseTime` 1 s); el reloj del core sigue hasta que despierta
    s.cue(MerdusaPufferFishHit, puffer_hit(a, b));
    s.cue(SeahorseIntro, b.seahorse_st == RISE && crosses(a.seahorse_st == RISE ? a.seahorse_t : -1.f, b.seahorse_t, 1));
    s.cue(SeahorseSpit, enters(a.seahorse_st, b.seahorse_st, ACT));
    s.cue(SeahorseDeath, enters(a.seahorse_st, b.seahorse_st, DYING));
    s.cue(TurtleEnter, enters(a.turtle_st, b.turtle_st, RISE));
    s.cue(TurtleShellPop, enters(a.turtle_shooting, b.turtle_shooting, 1));
    s.cue(TurtleCannon, enters(a.turtle_shooting, b.turtle_shooting, 3));
    s.cue(TurtlePostCannon, a.turtle_shooting == 3 && b.turtle_shooting != 3 && b.turtle_st == ACT);
    s.cue(TurtleFlag, enters(a.turtle_st, b.turtle_st, DYING));

    // La Medusacabeza: `StartZap` suena al pedir el rayo, antes de que su animacion pueda empezar
    const bool asked = (b.zapping & 2) && !(a.zapping & 2);
    s.cue(MerdusaCackle, enters(a.merdusa_act, b.merdusa_act, MED_INTRO));
    s.cue(MerdusaZapLoopStart, asked);
    s.loop(MerdusaZapLoop, b.merdusa_act == MED_ZAP);
    const bool split = b.head_act && !a.head_act;
    s.cue(MerdusaZapLoopEnd, enters(a.merdusa_act, b.merdusa_act, MED_ZAP_END) ||
                                 (split && (a.merdusa_act == MED_ZAP_START || a.merdusa_act == MED_ZAP)));
    s.cue(MerdusaFallapartTurnstone, split);
    s.cue(MerdusaFallapartBreak, split);
    uint8_t before[8], eels[8];
    eel_states(a, before), eel_states(b, eels);
    for (int i = 0; i < 8; ++i)
    {
        s.cue(EelIntro, enters(before[i], eels[i], 1));
        s.cue(EelAttackStart, enters(before[i], eels[i], 4));
        s.cue(EelAttackEnd, before[i] == 5 && eels[i] == 3);
        s.cue(EelAttackLeave, enters(before[i], eels[i], 7));
    }

    // La cabeza: eventos de `head_snake_attack` y `head_snake_eyewave`; el rayo solo no lleva sonido
    if (b.head_act == 3)
    {
        const float t = a.head_act == 3 ? a.head_t : -1.f;
        s.cue(Phase3Snakeshoot, b.head_attack == 0 && crosses(t, b.head_t, .2917f));
        s.cue(Phase3Ghostshoot, b.head_attack == 2 && crosses(t, b.head_t, .25f));
    }
    return s;
}

// Lo mismo llevando la cuenta de lo que ya suena (PSP; en PC lo hace isle3_boss_audio.h).
struct Heard
{
    MermaidView was = {};
    float time = -1;
    uint64_t loops = 0;
    bool over = false;

    Sounds tick(const GameState &state)
    {
        Sounds out;
        static MermaidView now; // 4 KB: fuera de la pila de la PSP
        const bool valid = state.level_id == LEVEL_MERMAID && mermaid_view(&state, &now);
        if (!valid || state.world_time < time)
        {
            const uint64_t left = loops;
            *this = {};
            out.stop = left;
            if (!valid) return out;
        }
        if (over || (state.world_time == time && !now.dead))
        {
            out.loops = loops;
            return out;
        }
        const uint64_t cut = out.stop;
        out = listen(was, now, time < 0);
        if (now.dead || state.hp <= 0) out.loops = 0;
        out.stop |= cut | (loops & ~out.loops);
        loops = out.loops;
        time = state.world_time;
        over = now.dead != 0;
        was = now;
        return out;
    }
};
}
