#pragma once
#include "clown_sfx_table.h"
#include "clown_timing.h"
#include <algorithm>

// Que suena en la pelea de Beppi y cuando, mirando solo la vista de cada cuadro. Los momentos son los de Steam
// (trace_clown_20261204_001142_ev.csv); los volumenes y las tomas, los de la escena (clown_sfx_table.h).
namespace beppi
{
// Cada sonido va rotando sus tomas, sin tocar el RNG del juego.
inline const Take &pick_take(int id)
{
    static int cursor[SoundCount] = {};
    const Group &g = groups[id];
    const Take &take = g.takes[cursor[id]];
    cursor[id] = (cursor[id] + 1) % g.count;
    return take;
}

// Mascaras de `Sound`. Los bucles van aparte para callarlos al reintentar o al salir del nivel.
struct Sounds
{
    uint64_t play = 0, start = 0, stop = 0;
    bool changed() const { return play || start || stop; }
};

struct AudioState
{
    float time = -1, transition = 0, phase = 0, attack = -100;
    float lap = -1; // lo que lleva la vuelta del tren, desde que asoma por el fondo; -1 = no hay
    float gas = -1; // segundos desde que el globo se empieza a inflar
    uint64_t loops = 0;
    unsigned stage = 0, action = 0;
    int count[16] = {};
    int spinning = 0, falling = 0, waiting = 0, arrived = 0, chomps = 0;
    bool dead = false, rests = false, open = false;
};

// Cuantas veces ha pasado algo que se repite cada `every` segundos, la primera a los `first`.
inline int beats(float t, float first, float every) { return t < first ? 0 : int((t - first) / every + .02f) + 1; }

inline float inflated_for(const ClownView &v)
{
    return v.stage == BALLOON ? INFLATE_SECS + v.phase_t : tank_rising(v) ? INFLATE_SECS - v.transition : -1.f;
}

inline AudioState listen(const ClownView &v, float t)
{
    AudioState now;
    now.time = t;
    now.stage = v.stage;
    now.action = v.action;
    now.phase = v.phase_t;
    now.transition = v.transition;
    now.attack = v.attack_t;
    now.gas = inflated_for(v);
    now.dead = v.dead != 0;
    now.open = v.stage == SWING && v.phase_t >= UMBRELLA_OPENS;
    for (int i = 0; i < piece_count(v); ++i)
    {
        const ClownPiece &p = v.pieces[i];
        if (p.kind <= CLOWN_PIECE_BACK_SEAT) ++now.count[p.kind];
        if (p.kind == CLOWN_PIECE_BOSS) now.rests |= v.stage == CAR && p.act;
        if (p.kind == CLOWN_PIECE_DUCK && p.t > 0) ++now.spinning;
        if (p.kind == CLOWN_PIECE_PENGUIN && p.pink) ++now.arrived;
        if (p.kind == CLOWN_PIECE_BASEBALL && p.t < 0) ++now.waiting; // la que acaba de salir de las manos
        if (p.kind == CLOWN_PIECE_GOLD_SHOE && p.act == FALLING) ++now.falling;
        // solo el perro rosa mastica con ruido: en el segundo cuadro de su mordida, que sigue a los 13 de inflarse
        if (p.kind == CLOWN_PIECE_DOG && p.pink) now.chomps += beats(p.t, 14 * FRAME, 8 * FRAME);
    }
    return now;
}

inline bool &reset_flag() { static bool f = false; return f; }
inline bool &resync_flag() { static bool f = false; return f; }
inline void reset() { reset_flag() = true; resync_flag() = false; }
inline void reset_loops() { resync_flag() = true; }

inline Sounds sounds(const GameState &s, uint32_t &flags)
{
    static AudioState prev;
    Sounds events;
    const float t = s.world_time;
    if (reset_flag())
    {
        reset_flag() = false;
        prev = {};
    }
    if (resync_flag())
    {
        resync_flag() = false;
        prev.loops = 0;
    }
    if (s.level_id != LEVEL_CLOWN || t < prev.time)
    {
        events.stop = prev.loops;
        prev = {};
    }
    if (s.level_id != LEVEL_CLOWN) return events;
    ClownView v = {};
    if (!clown_view(&s, &v)) return events;
    if (t == prev.time) return events;
    // El core marca igual cuando revientan un foco, un perro o un pinguino.
    const bool impact = (flags & SFX_WORM_EXPLODE) != 0;
    flags &= ~SFX_WORM_EXPLODE;
    AudioState now = listen(v, t);
    const auto cue = [&](Sound id, bool play) { if (play) events.play |= 1ull << id; };
    const auto loop = [&](Sound id, bool play) { if (play && !v.dead) now.loops |= 1ull << id; };
    const auto spawn = [&](int k) { return now.count[k] > prev.count[k]; };
    const auto gone = [&](int k) { return now.count[k] < prev.count[k]; };

    // El tren. Muerde en el cuadro 3 de los 8 de su vuelta, tambien cuando pasa por el fondo.
    const bool train = now.count[CLOWN_PIECE_TRAIN_ENGINE] > 0;
    loop(Ratchet, train);
    loop(Warning, v.train_lights != 0);
    loop(Distant, v.far_train >= 0);
    if (train || v.far_train >= 0) now.lap = prev.lap < 0 ? 0 : prev.lap + (t - prev.time);
    const auto bites = [](float lap) { return beats(lap, 3 * FRAME, 8 * FRAME); };
    cue(Chomp, now.lap >= 0 && bites(now.lap) > bites(prev.lap));

    const bool car = v.stage == CAR, leaves = v.transition > 0 && !prev.transition;
    cue(Smile, car && t >= SMILE_AT && prev.time < SMILE_AT);
    cue(Move, now.rests && !prev.rests);
    cue(Dash, car && v.action == WARN && prev.action != WARN);
    cue(Sound::Brake, car && ((v.action == CarClip::BRAKE && prev.action != CarClip::BRAKE) || leaves));
    cue(Crash, car && v.transition > 0 && car_exit_age(v) >= CAR_FALLS &&
        (prev.transition == 0 || CAR_EXIT_SECS - prev.transition < CAR_FALLS));
    cue(Spin, now.spinning > prev.spinning);
    cue(BulbBurst, impact && car);

    // El globo: los tanques silban en cada vuelta de su clip (14 cuadros a 12 fps).
    const bool inflate = now.gas >= 0 && prev.gas < 0;
    cue(Inflate, inflate);
    cue(Extend, inflate);
    cue(Tanks, beats(now.gas, 0, 28 * FRAME) > beats(prev.gas, 0, 28 * FRAME));
    cue(DogSpawn, spawn(CLOWN_PIECE_DOG));
    cue(DogChomp, now.chomps > prev.chomps);
    cue(DogPop, impact && v.stage == BALLOON);

    // El caballo relincha cada vez que Beppi rebota en la silla. Al perder grita hasta que se cae.
    const bool horse = v.stage == HORSE;
    const float slip = horse && v.transition > 0 ? RIDER_SLIPS - v.transition : -100.f;
    const auto bounces = [](float phase) { return beats(phase, TICK, 16 * FRAME); };
    cue(HorseBounce, horse && !v.dead && slip == -100.f &&
        bounces(v.phase_t) > (prev.stage == HORSE ? bounces(prev.phase) : 0));
    cue(HorseSpit, horse && v.attack_t >= 0 && (prev.attack < 0 || v.attack_t < prev.attack));
    cue(Drop, now.falling && !prev.falling);
    cue(Land, gone(CLOWN_PIECE_GOLD_SHOE) || now.falling < prev.falling);
    cue(HorseDeath, horse && now.dead && !prev.dead);
    loop(HorseDeath, slip > -100.f && slip < RIDER_LANDS);
    cue(Fall, slip >= 0 && prev.transition > RIDER_SLIPS);
    cue(HorseEnd, slip >= RIDER_LANDS && RIDER_SLIPS - prev.transition < RIDER_LANDS);

    const bool swing = v.stage == SWING;
    cue(SwingIntro, swing && prev.stage != SWING);
    cue(SwingOpen, now.open && !prev.open);
    cue(FaceIn, now.open && !v.dead && gone(CLOWN_PIECE_TRAIN_ENGINE)); // OnCoasterLeave
    cue(FaceOut, swing && prev.attack >= 0 && v.attack_t < 0 && !v.dead);
    cue(RollStart, spawn(CLOWN_PIECE_PENGUIN));
    cue(RollEnd, now.arrived > prev.arrived);
    cue(Clap, now.waiting > prev.waiting);
    cue(PenguinDeath, swing && (impact || gone(CLOWN_PIECE_PENGUIN)));
    cue(Death, swing && now.dead && !prev.dead);
    events.start = now.loops & ~prev.loops;
    events.stop |= prev.loops & ~now.loops;
    prev = now;
    return events;
}
}
