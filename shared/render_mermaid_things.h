#pragma once
#include "render_mermaid_cast.h"

// Las invocaciones de la primera fase (caballito, tortuga, peces globo) y todo lo que se dispara.
namespace mermaid_things
{
using isle2::Art;
using mermaid_cast::held;
using mermaid_cast::length;
using namespace mermaid_art;

// `critters::{OFF..DYING}` del core y los `MermaidPiece::kind` que no son del avion.
enum Critter { C_OFF, C_RISE, C_WAKE, C_ACT, C_COAST, C_DYING };
enum Kind { K_YELL = 1, K_SPREAD, K_HOMER, K_FISH, K_CANNON, K_SPIRAL, K_EEL_SHOT, K_SKULL, K_BLAST, K_DOT,
            K_PUFF = 32 };
constexpr int PUFF_DYING = 8;
constexpr float DEG = 57.29578f;

struct Things
{
    const Art &a;
    const MermaidView &v;

    void once(int clip, float x, float y, float t, bool flash = false) const
    {
        if (t >= 0 && t < length(clip)) a.at(clip, x, y, 1, held(clip, t), flash);
    }

    // Capa Player: el chorro sale por detras del avion.
    void spray() const
    {
        if (v.seahorse_st == C_OFF || !v.spray_on) return;
        const float x = v.seahorse_x + 5, y = v.seahorse_y + 499;
        if (v.seahorse_st == C_WAKE) a.at(SprayStart, x, y, 1, held(SprayStart, v.seahorse_t - 2.415f));
        else a.at(Spray, x, y);
    }

    void seahorse() const
    {
        const float x = v.seahorse_x, y = v.seahorse_y, t = v.seahorse_t;
        switch (v.seahorse_st)
        {
        case C_RISE: a.at(SeaIntroLoop, x, y, 1, t, v.seahorse_flash); break;
        case C_WAKE:
            // `SeaIntro` dura 2.29 s; en 2.415 s entra `Spit_Start` (0.33 s) y enciende el chorro.
            if (t < 2.415f) a.at(SeaIntro, x, y, 1, held(SeaIntro, t), v.seahorse_flash);
            else a.at(SeaSpitStart, x, y, 1, held(SeaSpitStart, t - 2.415f), v.seahorse_flash);
            break;
        case C_ACT:
        case C_COAST: a.at(SeaSpit, x, y, 1, t, v.seahorse_flash); break;
        case C_DYING:
            a.at(SeaDeath, x, y, 1, t);
            once(SeaDeathFx, x, y, t);
            break;
        default: break;
        }
    }

    void turtle() const
    {
        if (v.turtle_st == C_OFF) return;
        const float x = v.turtle_x, y = v.turtle_y, t = v.turtle_t;
        const bool shot = v.turtle_st == C_ACT && v.turtle_shooting == 3;
        // desde que salio la bala (`TURTLE_AFTER` del core); en los ultimos 0.05 s ya manda `Idle`
        const float since = .8208f - v.turtle_wait;
        const bool back = shot && v.turtle_wait < .05f;
        if (shot) once(ShootFxBack, x + 38, y + 175, since);
        if (v.turtle_st == C_RISE) a.at(TurtleIntroLoop, x, y, 1, t, v.turtle_flash);
        else if (v.turtle_st == C_WAKE) a.at(TurtleIntro, x, y, 1, held(TurtleIntro, t), v.turtle_flash);
        else if (v.turtle_st == C_DYING)
        {
            if (t < length(TurtleDeath)) a.at(TurtleDeath, x, y, 1, t);
            else a.at(TurtleDeathLoop, x, y, 1, t);
        }
        else if (v.turtle_shooting == 2)
            a.at(TurtleShootA, x, y, 1, held(TurtleShootA, .292f - v.turtle_wait), v.turtle_flash);
        else if (shot && since < .083f) a.at(TurtleShootA, x, y, 1, held(TurtleShootA, .292f + since), v.turtle_flash);
        else if (shot && !back) a.at(TurtleShootB, x, y, 1, held(TurtleShootB, since - .083f), v.turtle_flash);
        else a.at(TurtleIdle, x, y, 1, t, v.turtle_flash);
        if (shot) once(ShootFxFront, x + 38, y + 175, since);
    }

    void puffers() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind != K_PUFF) continue;
            const int look = p.variant & 7, kind = p.pink ? 3 : look % 3;
            const bool dead = (p.variant & PUFF_DYING) != 0;
            const int clip = (dead ? PufferDieA : PufferA) + kind;
            const Art b = p.pink ? a.washed(.3f) : a; // el rosa lleva `mat_boss_screen_30`
            b.at(clip, p.x - 2, p.y + 5, 1, std::max(0.f, p.t), p.flash != 0);
        }
    }
    // Effects: la nubecita queda por detras del pez, que sigue en Foreground.
    void puffer_poofs() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == K_PUFF && v.pieces[i].variant & PUFF_DYING) once(PufferPoof, v.pieces[i].x, v.pieces[i].y, v.pieces[i].t);
    }

    // Al reventar, la bala de cañon deja su explosion donde nacieron las espirales.
    void cannon_blasts() const
    {
        float seen[4][2];
        int n = 0;
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind != K_SPIRAL || p.t >= length(CannonBoom)) continue;
            const float angle = std::atan2(p.vy, p.vx);
            const float x = p.x - 35 * std::cos(angle) - p.vx * p.t, y = p.y - 35 * std::sin(angle) - p.vy * p.t;
            bool repeated = false;
            for (int k = 0; k < n; ++k) repeated |= std::abs(seen[k][0] - x) + std::abs(seen[k][1] - y) < 40;
            if (repeated || n == 4) continue;
            seen[n][0] = x, seen[n++][1] = y;
            once(CannonBoom, x, y, p.t);
        }
    }

    void yell(const MermaidPiece &p, bool tail) const
    {
        const bool aimed = p.t >= .5125f;
        const float angle = aimed ? std::atan2(p.vy, p.vx) + 3.14159265f : 0.f;
        const float c = std::cos(angle), s = std::sin(angle);
        // el transform respecto del centro de la caja, girado con ella
        const float x = p.x + 37.8f * c - 3.15f * s, y = p.y + 37.8f * s + 3.15f * c;
        const int voice = p.variant % 3;
        if (tail)
        {
            if (p.t < .41f || aimed) a.at(GhostTail, x, y, 1, p.t, false, -angle * DEG);
            return;
        }
        const float turn = p.t - .5125f; // `Continue`: gira hacia el jugador en dos cuadros
        const int look = !aimed ? GhostFlyA : turn < length(GhostTurnA) ? GhostTurnA : GhostA;
        a.at(look + voice * 3, x, y, 1, aimed ? turn : p.t, false, -angle * DEG);
    }

    // `FlyingMermaidLevelFishSpreadProjectile`: el enum intercala `SpreadA, SpreadPinkA, SpreadFxA, SpreadB,
    // SpreadPinkB, SpreadFxB`, asi que `+ half` elegia los clips equivocados. El humo empieza a 0.25..0.5 s.
    void spread(const MermaidPiece &p) const
    {
        const int half = p.variant & 1;
        const int fx = half ? SpreadFxB : SpreadFxA;
        const int bullet = p.pink ? (half ? SpreadPinkB : SpreadPinkA) : (half ? SpreadB : SpreadA);
        const float first = half ? .35f : .25f;
        for (float born = first; born < p.t; born += .15f)
        {
            const float age = p.t - born;
            if (age < length(fx))
                a.at(fx, p.x - p.vx * (age + .028f), p.y - p.vy * (age + .028f), 1, held(fx, age), false,
                     born * 731.f);
        }
        a.at(bullet, p.x, p.y, 1, p.t, false, 180.f - std::atan2(p.vy, p.vx) * DEG);
    }

    // Enemies: fantasmas, abanico (< 0.2 s), teledirigido y el pez que salta.
    void enemy_shots() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            const float heading = std::atan2(p.vy, p.vx) * DEG;
            const float left_facing = 180.f - heading; // los peces estan dibujados mirando a la izquierda
            if (p.kind == K_YELL) yell(p, false);
            else if (p.kind == K_SPREAD && p.t < .2f) spread(p);
            else if (p.kind == K_HOMER && !p.variant && p.t < .2f) homer(p);
            else if (p.kind == K_FISH) a.at(p.variant ? JumpHomer : JumpSpread, p.x, p.y, 1, p.t, false, left_facing);
        }
    }
    // Default: la cola de los fantasmas, detras de la sirena.
    void ghost_tails() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == K_YELL) yell(v.pieces[i], true);
    }

    // Mientras sigue al jugador va en `Slow`; al rendirse (`variant` 1) da el aviso y acelera en linea recta.
    void homer(const MermaidPiece &p) const
    {
        const float left_facing = 180.f - std::atan2(p.vy, p.vx) * DEG, turn = p.t;
        if (!p.variant) a.at(HomerSlow, p.x, p.y, 1, p.t, false, left_facing);
        else if (turn >= length(HomerTurn)) a.at(HomerFast, p.x, p.y, 1, turn - length(HomerTurn), false, left_facing);
        else
        {
            a.at(HomerTurn, p.x, p.y, 1, held(HomerTurn, turn), false, left_facing);
            a.at(HomerSpark, p.x, p.y, 1, held(HomerSpark, turn), false, left_facing);
        }
    }

    // `layer_change_cr` y `timer_cr`: a los 0.2 s el abanico y el teledirigido pasan a Foreground:30.
    void fish_front() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind == K_SPREAD && p.t >= .2f) spread(p);
            else if (p.kind == K_HOMER && (p.variant || p.t >= .2f)) homer(p);
        }
    }

    // Default: las columnas de coral que escupe la cueva.
    void pillars() const
    {
        static constexpr int LOOK[] = {PillarTopA, PillarTopB, PillarBottom, PillarPlain, PillarSingle};
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind == K_DOT) a.at(LOOK[p.variant % 5], p.x, p.y + 5, 1, p.t + (p.variant + 1) * .09f);
        }
    }

    // Projectiles:3: los craneos, por delante de sus burbujas (2) y de todo lo demas (0).
    void skulls() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == K_SKULL)
                a.at(v.pieces[i].variant ? SkullDrop : Skull, v.pieces[i].x, v.pieces[i].y + 14.2f, 1, v.pieces[i].t);
    }
    // Default: la burbuja que revienta al tocar al avion, detras de su calavera (`Pop_Effect`) y pegada a ella.
    void skull_pops() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == K_SKULL && v.pieces[i].variant)
                once(SkullPop, v.pieces[i].x, v.pieces[i].y + 14.2f, v.pieces[i].t);
    }

    // Projectiles: espirales y el rayo del ojo.
    void projectiles() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind == K_SPIRAL)
            {
                const float angle = std::atan2(p.vy, p.vx);
                const float x = p.x - 35 * std::cos(angle), y = p.y - 35 * std::sin(angle);
                a.at(SpiralFlame, x, y, 1, p.t, false, -angle * DEG);
                a.at(Spiral, x, y, 1, p.t, false, -angle * DEG);
            }
            else if (p.kind == K_BLAST)
            {
                const float x = p.x + 94.2f, y = p.y - 10.5f;
                if (p.t < .1667f) a.at(BlastStart, x, y, 1, p.t);
                else a.at(Blast, x, y, 1, p.t);
            }
        }
    }

    void cannonballs() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == K_CANNON) a.at(Cannonball, v.pieces[i].x, v.pieces[i].y, 1, v.pieces[i].t);
    }

    // Foreground, por delante de todo lo demas de la pelea.
    void eel_shots() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind != K_EEL_SHOT) continue;
            a.at(p.pink ? EelSparkPink : EelSpark, p.x, p.y, 1, p.t, false, std::floor(p.t * 24) * 97);
            a.at(p.pink ? EelShotPink : EelShot, p.x, p.y, 1, p.t);
        }
    }

    // Effects: la onda del grito y el escupitajo del pez.
    void queen_effects() const
    {
        const float pt = v.queen_pt;
        if (v.queen_act == mermaid_cast::Q_YELL && v.queen_phase == 3) once(YellWave, v.x - 183, v.y + 9, pt);
        if (v.queen_act != mermaid_cast::Q_FISH) return;
        float age = -1;
        if (v.queen_phase == 4) age = pt - .125f;
        else if (v.queen_phase == 5 || v.queen_phase == 7) age = pt + .042f;
        once(SpitFx, v.x - 245, v.y - 107, age);
    }
};
}
