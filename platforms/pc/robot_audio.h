// Que suena en cada cuadro del Dr. Kahl, en PC y en PSP: sale de comparar la vista con la del cuadro anterior.
// Tiempos: eventos de los .anim y `AudioManager` en RobotLevel*.cs, comprobados con los sonidos de las trazas
// trace_robot_20261221_*_av.jsonl. El avion suena aparte (`PlaneView`).
#pragma once
#include "ffi_core.h"
#include "isle3_boss_sfx.h"

namespace robot_audio
{
using namespace isle3_audio::robot;
constexpr int SoundCount = int(sizeof(groups) / sizeof(*groups));
static_assert(SoundCount <= 64, "Robot cue mask overflow");

struct Sounds
{
    uint64_t play = 0, loops = 0, stop = 0;
    void cue(Event id, bool on) { if (on) play |= 1ull << id; }
    void loop(Event id, bool on) { if (on) loops |= 1ull << id; }
    void cut(Event id, bool on) { if (on) stop |= 1ull << id; }
};

struct Pieces
{
    int bots = 0, escaped = 0, blasts = 0, orbs = 0, rays = 0, parried = 0, closing = 0, sliding = 0, twisty = 0;
    explicit Pieces(const RobotView &v)
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const RobotPiece &p = v.pieces[i];
            if (p.kind == ROBOT_SHOTBOT) ++bots, escaped += p.y > 440;
            else if (p.kind == ROBOT_BLAST) ++blasts;
            else if (p.kind == ROBOT_TWISTY_SHOT) ++twisty;
            else if (p.kind == ROBOT_ORB_LASER) ++rays;
            else if (p.kind == ROBOT_ORB)
            {
                ++orbs;
                parried += !p.pink;
                closing += !p.pink && p.variant < 40;
                sliding += p.extra > 0;
            }
        }
    }
};

// `first`: no hay cuadro anterior (`a` esta en cero). `was` y `now`: segundos desde que se abrio el nivel.
inline Sounds listen(const RobotView &a, const RobotView &b, bool first, float was, float now, uint8_t difficulty = 1)
{
    Sounds s;
    const Pieces p(a), q(b);
    const auto reaches = [](uint32_t before, uint32_t after, uint32_t tick) { return before < tick && after >= tick; };
    const auto broke = [](uint32_t before, uint32_t after) { return before == ~0u && after != ~0u; };
    // `Random.Range(0, 100) <= 25`
    const bool chuckle = b.frame * 2654435761u >> 30 == 0;
    s.cue(Intro, was < .9f && now >= .9f);
    s.cue(VocalsLaugh, reaches(a.frame, b.frame, 44));
    if (first) return s;

    // Fase 1: laser, piezas y canon
    s.cue(RaygunCharge, b.laser_warn && !a.laser_warn);
    s.cue(RaygunShoot, b.laser_on && !a.laser_on);
    const bool beam_off = a.laser_on && !b.laser_on;
    // Con la antena caida, `warningLaser_cr` y `attackLaser_cr` siguen: el zumbido se apaga cuando le tocaba (trazas: 90 y
    // 91 cuadros despues de empezar, con la antena fuera desde el 77 y el 11)
    const uint32_t warned = difficulty == 0 ? 120u : 90u, beamed = warned + (difficulty == 2 ? 62u : 122u);
    const bool late = b.stage == ROBOT_GIANT && !b.head_alive && (reaches(a.laser_t, b.laser_t, warned) || reaches(a.laser_t, b.laser_t, beamed));
    s.cut(RaygunCharge, late || (b.head_alive && (beam_off || (a.laser_warn && !b.laser_warn && !b.laser_on))));
    s.cue(VocalsLaugh, beam_off && b.head_alive == 1 && chuckle);
    // La antena grita en cuanto se rompe (2) y se suelta al acabar la vuelta (0)
    const bool head = !b.head_alive && a.head_alive;
    s.cue(HeadAntennaeDestroyed, head);
    s.cue(UpperChestPortDestroyed, head || broke(a.chest_dead_t, b.chest_dead_t));
    s.cue(LowerChestPortDestroyed, broke(a.hatch_dead_t, b.hatch_dead_t));
    s.cue(VocalsAngry, (b.head_alive == 2 && a.head_alive == 1) || broke(a.chest_dead_t, b.chest_dead_t) || broke(a.hatch_dead_t, b.hatch_dead_t));
    s.cue(HeadShoot, b.cannon_t != ~0u && b.cannon_t < a.cannon_t);
    s.cue(ShotbotDeath, q.bots < p.bots && !p.escaped);
    s.cue(BombbotDeath, q.blasts != p.blasts); // `Die` suena al estallar y otra vez al acabar la explosion
    s.cue(OrbSparkStart, q.sliding > p.sliding);
    s.cue(OrbDeath, q.parried > p.parried);
    s.loop(OrbSparkLoop, q.rays > 0 || (p.rays > 0 && q.closing > 0));

    // Brazos. Iman: 1 espera abajo, 2 sube, 3 atrae, 4 baja, 6 se queda sin robot. Retorcidos: 1 y 2 avisan, 3 cruza, 5 se van
    const auto step = [&](int kind, int n) { return b.arms == kind && b.arms_step == n && (a.arms != kind || a.arms_step != n); };
    s.cue(ArmsExtendAppear, step(1, 1));
    s.cue(VocalsLaugh, (step(1, 1) || step(2, 1)) && chuckle);
    s.cue(ArmsExtendAcross, step(1, 3));
    s.cue(ArmsExtendBack, step(1, 5));
    s.cue(ArmsHandShoot, q.twisty > p.twisty);
    const uint32_t magnet_frames = (difficulty == 0) ? 120u : 60u;
    s.cue(MagnetArmsStart, b.arms == 2 && b.arms_step == 1 && reaches(a.arms_t, b.arms_t, magnet_frames));
    // `magnetStayDelay`: deja de tirar y aun acaba su vuelta antes de bajar
    const uint32_t stay = (difficulty == 0) ? 240u : 180u;
    const bool pulls = b.arms == 2 && (b.arms_step == 2 || (b.arms_step == 3 && b.arms_t < stay));
    const bool pulled = a.arms == 2 && (a.arms_step == 2 || (a.arms_step == 3 && a.arms_t < stay));
    s.loop(MagnetArmsLoop, pulls);
    s.cue(MagnetArmsEnd, pulled && !pulls && b.arms == 2 && b.stage == ROBOT_GIANT && !b.dead_t); // si cae el corazon, se corta sin mas

    // Corazon y caida
    s.cue(HeartSpringOut, b.heart_t && !a.heart_t); // `HeartIntroSFX`, en el primer cuadro del clip
    s.cue(HeartSpringCracked, b.heart_broken && !a.heart_broken);
    s.cue(HeartSpringDestroyed, (a.stage == ROBOT_GIANT && b.stage != ROBOT_GIANT) || (b.stage == ROBOT_GIANT && b.dead_t && !a.dead_t));
    s.cue(VocalsDying, a.stage == ROBOT_FALLING && reaches(a.t, b.t, 162));

    // La cabeza zumba mientras esta en pantalla
    const auto spins = [](const RobotView &v) {
        if (v.stage == ROBOT_FALLING) return v.t >= 162 && v.t < 214;
        if (v.stage == ROBOT_INVENTOR) return v.inventor_step < 2;
        return v.stage == ROBOT_HELI && v.heli_x > -640 && v.heli_x < 640;
    };
    s.loop(Headspin, spins(b));

    // Dr. Kahl: 2 entra, 3 carga, 4 ataca, 5 descansa
    const auto kahl = [&](int n) { return b.stage == ROBOT_INVENTOR && b.inventor_step == n && a.inventor_step != n; };
    s.cue(HeadTransform, kahl(2));
    s.cue(DiamondAttackStart, kahl(3));
    s.loop(DiamondAttackLoop, b.stage == ROBOT_INVENTOR && (b.inventor_step == 3 || b.inventor_step == 4));
    s.cue(DiamondAttackEnd, kahl(5));
    return s;
}

// Lo mismo llevando la cuenta de lo que ya suena (PSP; en PC lo hace isle3_boss_audio.h).
struct Heard
{
    RobotView was = {};
    float time = -1;
    uint64_t loops = 0;
    bool over = false;

    Sounds tick(const RobotView *now, const GameState &state)
    {
        Sounds out;
        uint64_t cut = 0;
        if (!now || state.world_time < time)
        {
            cut = loops;
            *this = {};
        }
        out.stop = cut;
        if (!now) return out;
        if (over || state.world_time == time)
        {
            out.loops = loops;
            return out;
        }
        out = listen(was, *now, time < 0, time, state.world_time, state.difficulty);
        if (now->dead_t || state.hp <= 0) out.loops = 0;
        out.stop |= cut | (loops & ~out.loops);
        loops = out.loops;
        time = state.world_time;
        over = now->dead_t != 0;
        was = *now;
        return out;
    }
};
}
