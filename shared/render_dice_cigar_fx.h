// Mr. Wheezy: el humo que es solo dibujo. La estela de cada espiral (`bullet_trail_cr`), los jirones de los fantasmas
// (`spawn_fx_cr`) y las nubes del teletransporte (`SmokeB`, `SmokeAB`). No estan en el nucleo: salen de mirar la vista en cada
// tick, con su propio azar. Los tiempos y el sitio de cada uno, comprobados en las trazas trace_dicepalacecigar_*_av.
#pragma once
#include "dice_cigar_atlas.h"
#include "ffi_core.h"
#include <cmath>

namespace cigar_fx
{
constexpr float TICK = 1.f / 60.f;

struct Puff
{
    float x, y, t; // segundos en su clip; negativo = `Pick` de Ciggy_Demon_FX, que tarda 0,1 s en mostrar algo
    float angle;
    uint8_t clip;
    bool mirror;
};

class Smoke
{
public:
    int count = 0;
    Puff puffs[72] = {};

    // `now`: `world_time` del tick de `v`. Se puede llamar varias veces por tick.
    void watch(const CigarView &v, float now)
    {
        const int ticks = int(std::floor((now - last_) / TICK + .5f));
        if (!started_ || ticks < 0 || ticks > 15) // otra pelea, o el modo foto retrocedio
        {
            started_ = true;
            count = 0;
            n_ = 0;
            note(v, now);
            return;
        }
        if (!ticks) return;
        age(float(ticks) * TICK);
        for (int i = 0; i < v.n_pieces; ++i) follow(v.pieces[i], ticks);
        // Eventos de `Teleport`: `SmokeB` y despues `SmokeAB`, antes de `SwitchSides`
        cloud(v, 23.f / 24.f, false);
        cloud(v, 35.f / 24.f, true);
        note(v, now);
    }

private:
    // Lo que lleva cada espiral o fantasma. Se reconoce por su reloj: no hay dos con el mismo.
    struct Track
    {
        float x, y, t;
        int wait;      // ticks hasta el siguiente
        int left;      // jirones que faltan de esta tanda
        uint8_t kind;
        bool slow;     // `isVal1`
    };
    Track tracks_[DICE_CIGAR_PIECES] = {}, next_[DICE_CIGAR_PIECES] = {};
    int n_ = 0, m_ = 0;
    float last_ = 0, t_ = 0;
    uint8_t clip_ = 0;
    bool started_ = false;
    uint32_t seed_ = 0x51CA7u;

    float random(float a, float b)
    {
        seed_ = seed_ * 1664525u + 1013904223u;
        return a + (b - a) * float(seed_ >> 8) / 16777216.f;
    }
    bool coin() { return random(0, 1) < .5f; }
    // `CupheadTime.WaitForSeconds`, en ticks
    int wait(float a, float b) { return int(std::ceil(random(a, b) / TICK)); }

    void add(int clip, float x, float y, float t, float angle, bool mirror)
    {
        if (count < int(sizeof puffs / sizeof *puffs)) puffs[count++] = {x, y, t, angle, uint8_t(clip), mirror};
    }

    void age(float dt)
    {
        int kept = 0;
        for (int i = 0; i < count; ++i)
        {
            Puff p = puffs[i];
            p.t += dt;
            const SpriteAnimDef &clip = dice_cigar_art::clips[p.clip];
            if (p.t * clip.fps < float(clip.count - 1)) puffs[kept++] = p; // `OnEffectComplete`
        }
        count = kept;
    }

    void cloud(const CigarView &v, float at, bool both)
    {
        const float before = clip_ == v.clip ? t_ : 0;
        if (v.clip != dice_cigar::boss::VANISH || before >= at || v.t < at) return;
        const float x = v.x + (v.flip ? -20.f : 20.f), late = v.t - at;
        if (both) add(dice_cigar_art::SmokeA, x, -56, late, 0, coin());
        add(dice_cigar_art::SmokeB, x, -56, late, 0, coin());
    }

    Track born(const CigarPiece &p)
    {
        Track k = {p.x, p.y, p.t, 0, 0, p.kind, coin()};
        k.wait = p.kind == dice_cigar::piece::Spit ? wait(.16f, .2f) : burst(k);
        return k;
    }

    // Cada tanda espera lo mismo que dura, y en su bucle solo cuenta un cuadro por jiron
    int burst(Track &k)
    {
        k.left = k.slow ? wait(.4f, .6f) : wait(.2f, .3f);
        return k.left;
    }

    void follow(const CigarPiece &p, int ticks)
    {
        Track k = {};
        bool known = false;
        for (int i = 0; i < n_ && !known; ++i)
            if (tracks_[i].kind == p.kind && std::fabs(tracks_[i].t + float(ticks) * TICK - p.t) < .004f)
                k = tracks_[i], known = true;
        if (!known)
        {
            next_[m_++] = born(p);
            return;
        }
        for (int i = 1; i <= ticks; ++i)
        {
            if (--k.wait > 0) continue;
            const float f = float(i) / float(ticks), late = float(ticks - i) * TICK;
            const float x = k.x + (p.x - k.x) * f, y = k.y + (p.y - k.y) * f;
            if (p.kind == dice_cigar::piece::Spit)
            {
                add(dice_cigar_art::Trail, x, y, late + TICK, random(0, 360), false);
                k.wait = wait(.16f, .2f) + 1;
                continue;
            }
            // el nucleo cuenta desde 1 tick el cuadro en que nace; `Root` va donde lo dejo el Animator en el anterior
            const float *root = dice_cigar_art::ghost_root[int((p.t - late) / TICK - .5f) % 50];
            add(dice_cigar_art::WispA + int(random(0, 2.999f)), x + root[0], y + root[1], late + TICK - .1f, 0, coin());
            // 0,1 s cae en el limite entre 6 y 7 cuadros
            k.wait = 7 + coin();
            if (--k.left > 0) continue;
            k.wait += wait(.25f, .45f) + 1;
            k.wait += burst(k);
        }
        k.x = p.x, k.y = p.y, k.t = p.t;
        next_[m_++] = k;
    }

    void note(const CigarView &v, float now)
    {
        if (!n_ && !m_)
            for (int i = 0; i < v.n_pieces; ++i) next_[m_++] = born(v.pieces[i]);
        for (int i = 0; i < m_; ++i) tracks_[i] = next_[i];
        n_ = m_, m_ = 0;
        last_ = now, clip_ = v.clip, t_ = v.t;
    }
};
}
