#pragma once
#include "render_mermaid_things.h"

// Lo que salta y se apaga solo: salpicaduras, pedazos de anguila, burbujas, impactos del chorro y el avion de piedra.
// Se deduce comparando un cuadro con el anterior; es solo adorno y nada vuelve al core.
namespace mermaid_fx
{
using isle2::Art;
using mermaid_cast::held;
using mermaid_cast::length;
using namespace mermaid_art;

// Capas de Unity en las que caen los efectos. Con apellido, las que dependen del `sortingOrder`: `FAR_SEA` es
// Background:75 y `NEAR_SEA`, 81; `BEHIND_BOSS`, Enemies -30 a -9 (lo de las anguilas del fondo) y `OVER_BOSS`, 1000;
// `BUBBLES`, Projectiles:2; `CREST`, Effects:100 y 200, por encima de la ola; `BY_EELS`, Foreground:10 y 11;
// `OVER_WATER`, Foreground:21; `TOPMOST`, Foreground:31.
enum Layer : uint8_t { FAR_SEA, NEAR_SEA, DEFAULT, BEHIND_BOSS, ENEMIES, OVER_BOSS, PLAYER, BUBBLES, PROJECTILES, EFFECTS,
                       CREST, FOREGROUND, BY_EELS, OVER_WATER, TOPMOST };

constexpr float WATER = -238.7f;       // borde de arriba del disparador de `SplashManager`
constexpr float SKULL_FALL = 205.f;    // `velocity` del craneo
constexpr float FISH_SPLASH_Y = -109.f; // altura del pez lanzado al tocar ese disparador (trazas)

class Effects
{
public:
    float beam_x = 0;

    void update(const MermaidView &v, float now)
    {
        if (now <= now_ && now > now_ - .05f) return; // en pausa, o el reloj interpolado dio un paso atras
        if (now < now_ || now - now_ > .25f)
        {
            *this = Effects();
            now_ = now, last_ = v, beam_x = v.merdusa_x;
            return;
        }
        dt_ = now - now_, now_ = now;
        queen(v);
        for (int i = 0; i < v.n_pieces; ++i) piece(v.pieces[i]);
        eels(v);
        skulls(v);
        seahorse(v);
        stone(v);
        if (v.merdusa_act != mermaid_cast::M_ZAP) beam_x = v.merdusa_x;
        last_ = v;
    }

    void draw(const Art &a, Layer layer) const
    {
        for (const Fx &f : fx_)
        {
            const float age = now_ - f.start;
            if (age < 0 || age >= f.secs) continue;
            // `LayerUp`: dentro de Foreground y del mar sube un escalon; lo demas pasa a Foreground:1
            const Layer up = f.layer == TOPMOST ? TOPMOST : f.layer == FAR_SEA ? NEAR_SEA :
                             f.layer == BY_EELS || f.layer == OVER_WATER ? OVER_WATER : FOREGROUND;
            if ((f.surface > 0 && age >= f.surface ? up : f.layer) != layer) continue;
            const float x = f.x + f.vx * age, y = f.y + f.vy * age - f.gravity * age * age * .5f;
            a.at(f.clip, x, y, f.dir, age + f.phase, false, f.angle);
        }
    }

    // El avion de piedra ocupa el lugar del normal. Devuelve false si ya esta libre.
    bool stone_plane(const Art &a, const MermaidView &v) const
    {
        const int who = render_player_is_mugman() ? StoneMugman - StoneCuphead : 0;
        const float x = v.plane.x, y = v.plane.y;
        const float shake = now_ - shaken_, freed = now_ - freed_;
        const bool held_still = v.stone > 0, cracking = freed < length(CrackCuphead);
        if (held_still && shake < length(ShakeCuphead)) a.at(ShakeCuphead + who, x, y, 1, shake);
        else if (held_still) a.at(StoneCuphead + who, x, y, 1, now_ - stoned_);
        else if (cracking) a.at(CrackCuphead + who, x, y, 1, freed);
        return held_still || cracking;
    }

    // Los cascotes salen pegados al avion y su humo queda por delante.
    void stone_debris(const Art &a, const MermaidView &v) const
    {
        const float flash = now_ - stoned_, freed = now_ - freed_ - length(CrackCuphead);
        if (flash < length(StoneFlash)) a.at(StoneFlash, v.plane.x, v.plane.y, 1, flash);
        if (freed < 0 || freed >= length(StoneBreak)) return;
        a.at(StoneBreak, v.plane.x, v.plane.y, 1, freed);
        a.at(StoneBreakTop, v.plane.x, v.plane.y, 1, freed);
    }

private:
    struct Fx
    {
        int clip;
        float x, y, start = -1e6f, secs = 0;
        float vx = 0, vy = 0, gravity = 0, angle = 0, dir = 1, phase = 0;
        float surface = 0; // `LayerUp`: desde aqui sale por delante del agua
        Layer layer = EFFECTS;
    };
    Fx fx_[96];
    int next_ = 0;
    float now_ = -1, dt_ = 0;
    float stoned_ = -1e6f, shaken_ = -1e6f, freed_ = -1e6f, poof_at_ = 0, spray_at_ = 0;
    uint32_t seed_ = 0x9E3779B9u;
    MermaidView last_ = {};

    float random(float lo, float hi)
    {
        seed_ ^= seed_ << 13;
        seed_ ^= seed_ >> 17;
        seed_ ^= seed_ << 5;
        return lo + (hi - lo) * float(seed_ >> 8) / 16777216.f;
    }
    int pick(int n) { return std::min(n - 1, int(random(0, float(n)))); }

    Fx &add(int clip, float x, float y, Layer layer, float delay = 0)
    {
        Fx &f = fx_[next_];
        next_ = (next_ + 1) % 96;
        f = Fx();
        f.clip = clip, f.x = x, f.y = y, f.layer = layer, f.start = now_ + delay, f.secs = length(clip);
        return f;
    }

    void large_splash(float x, float y)
    {
        for (int i = 2; i >= 0; --i) add(LargeBottom1 + i, x, y, DEFAULT);
        for (int i = 2; i >= 0; --i) add(LargeTop1 + i, x, y, EFFECTS);
    }
    void medium_burst(float x, float y)
    {
        for (int i = 1; i >= 0; --i) add(MediumBottom1 + i, x, y, DEFAULT);
        for (int i = 1; i >= 0; --i) add(MediumTop1 + i, x, y, CREST);
    }
    void splash(bool medium, float x, float y, Layer layer)
    {
        const bool b = random(0, 1) < .5f;
        Fx &f = add((medium ? SplashMediumA : SplashSmallA) + b, x, y, layer);
        f.surface = medium != b ? .375f : .1667f;
    }

    void queen(const MermaidView &v)
    {
        using namespace mermaid_cast;
        const auto passed = [&](float at) { return v.act_t >= at && last_.act_t < at; };
        if (v.queen_act == Q_INTRO && passed(1.225f)) medium_burst(v.x - 50, -200);
        if (v.queen_act != Q_FISH || v.queen_phase == last_.queen_phase) return;
        if (v.queen_phase == 1) large_splash(v.x, -214);     // se hunde a cambiar de pez
        if (v.queen_phase == 3) large_splash(v.x + 50, -40); // y vuelve a salir
    }

    // Un proyectil que entra en el agua en este cuadro.
    void piece(const MermaidPiece &p)
    {
        using namespace mermaid_things;
        const float half = p.kind == K_YELL ? turned_height(p) : p.half_h;
        const float line = p.kind == K_FISH ? FISH_SPLASH_Y : WATER + half;
        if (p.y > line || before(p) <= line || std::abs(p.x) > 700) return;
        const float angle = std::atan2(p.vy, p.vx);
        switch (p.kind)
        {
        case K_FISH: medium_burst(p.x, p.y - 77); break;
        case K_YELL: splash(true, p.x, p.y - 25, ENEMIES); break;
        case K_HOMER: splash(true, p.x, p.y, EFFECTS); break;
        case K_SKULL: splash(true, p.x, p.y - 17, PROJECTILES); break;
        case K_SPIRAL: splash(false, p.x - 35 * std::cos(angle), p.y - 35 * std::sin(angle), EFFECTS); break;
        case K_SPREAD: splash(false, p.x, p.y, EFFECTS); break;
        case K_EEL_SHOT: splash(false, p.x, p.y, TOPMOST); break; // la bala lleva su sprite en la raiz (Foreground:30)
        default: break;
        }
    }
    static float turned_height(const MermaidPiece &p)
    {
        const float len = std::max(1e-3f, std::hypot(p.vx, p.vy));
        return p.t < .5125f ? p.half_h : (p.half_w * std::abs(p.vy) + p.half_h * std::abs(p.vx)) / len;
    }
    // Altura que tenia en el cuadro anterior; las piezas no llevan nombre, asi que es la mas cercana de su clase.
    float before(const MermaidPiece &p) const
    {
        const MermaidPiece *q = nearest(last_, p, 90);
        return q ? q->y : p.y;
    }
    static const MermaidPiece *nearest(const MermaidView &v, const MermaidPiece &p, float reach)
    {
        const MermaidPiece *found = nullptr;
        float best = reach * reach;
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &q = v.pieces[i];
            const float d = (q.x - p.x) * (q.x - p.x) + (q.y - p.y) * (q.y - p.y);
            if (q.kind == p.kind && d < best) best = d, found = &q;
        }
        return found;
    }

    // Una anguila que desaparece sin haberse ido revienta en pedazos; la que se va salpica al hundirse.
    void eels(const MermaidView &v)
    {
        using namespace mermaid_cast;
        for (int i = 0; i < last_.n_pieces; ++i)
        {
            const MermaidPiece &was = last_.pieces[i];
            if (was.kind != 33) continue;
            const int index = was.variant >> 4, st = was.variant & 15;
            const MermaidPiece *is = nullptr;
            for (int k = 0; k < v.n_pieces; ++k)
                if (v.pieces[k].kind == 33 && v.pieces[k].variant >> 4 == index) is = &v.pieces[k];
            const bool front = index >= 3 && index <= 6;
            const Layer own = front ? BY_EELS : index == 7 ? ENEMIES : BEHIND_BOSS;
            const float water = front ? -380.f : -270.f;
            const float x = was.x - EEL_DX, y = was.y - EEL_DY;
            if (is && st == E_SINK && y >= water - 80 && is->y - EEL_DY < water - 80)
                splash(true, x + 35, water + 80, own);
            if (!is && st >= E_IDLE && st <= E_LEAVE) burst(x, y, water, own);
        }
    }
    void burst(float x, float y, float water, Layer own)
    {
        for (int i = 0; i < 12; ++i)
        {
            const float at = y - 295 + 470 * i / 11.f;
            if (at < water + 30) continue;
            const int side = pick(3);
            // un tercio al fondo, otro en su sitio y otro delante
            const bool front = own == BY_EELS;
            const Layer where = side == 1 ? own : side == 0 ? (front ? OVER_BOSS : FAR_SEA) : front ? OVER_WATER : FOREGROUND;
            Fx &f = add(i == 11 ? EelHead : EelSegmentA + pick(2), x, at, where);
            const float angle = random(20, 160) / mermaid_things::DEG;
            f.vx = 700 * std::cos(angle), f.vy = 700 * std::sin(angle), f.gravity = 2500;
            f.angle = random(0, 360), f.dir = random(0, 1) < .5f ? -1.f : 1.f, f.phase = random(0, .6f);
            // hasta `despawnY` = -500, y su chapuzon al cruzar el agua
            const auto when = [&](float down) { return (f.vy + std::sqrt(f.vy * f.vy + 5000 * (at - down))) / 2500; };
            f.secs = when(-500);
            const float surface = WATER + 40;
            if (i % 3 || at <= surface) continue; // los de abajo ya nacen en el agua
            const float wet = when(surface), sx = x + f.vx * wet;
            Fx &drop = add(SplashMediumA, sx, WATER + 10, where, wet);
            drop.surface = .375f;
        }
    }

    // Cada craneo suelta burbujitas cada 0.2 s; si toca al avion, revienta y la calavera cae.
    void skulls(const MermaidView &v)
    {
        using mermaid_things::K_SKULL;
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const MermaidPiece &p = v.pieces[i];
            if (p.kind != K_SKULL || int(p.t / .2f) == int((p.t - dt_) / .2f)) continue;
            const int clip = BubbleA + pick(4);
            const float x = p.x + random(-15, 15);
            add(clip, x, p.y + 14.2f + random(-15, 15), BUBBLES);
        }
        for (int i = 0; i < last_.n_pieces; ++i)
        {
            const MermaidPiece &was = last_.pieces[i];
            if (was.kind != K_SKULL || std::abs(was.x) > 640 || std::abs(was.y - last_.cam_y) > 360 || v.dead ||
                nearest(v, was, 60))
                continue;
            add(SkullPop, was.x, was.y + 14.2f, DEFAULT);
            Fx &f = add(SkullDrop, was.x, was.y + 14.2f, PROJECTILES);
            f.vy = -SKULL_FALL, f.gravity = 1500, f.secs = 1;
        }
    }

    void seahorse(const MermaidView &v)
    {
        if (last_.spray_on && !v.spray_on) add(SprayEnd, v.seahorse_x + 5, v.seahorse_y + 499, PLAYER);
        const bool wet = v.spray_on && std::abs(v.plane.x - v.seahorse_x) < 75 && !(v.plane.flags & PLANE_DEAD);
        if (!wet || now_ < spray_at_) return;
        spray_at_ = now_ + random(.125f, .17f);
        const int clip = SprayHitA + pick(3);
        add(clip, v.plane.x, v.plane.y - 40, EFFECTS);
    }

    void stone(const MermaidView &v)
    {
        if (v.stone > 0 && last_.stone <= 0) stoned_ = now_, freed_ = -1e6f;
        if (v.stone > 0 && last_.stone > v.stone && now_ - shaken_ > .1f) shaken_ = now_;
        if (v.stone <= 0 && last_.stone > 0) freed_ = now_;
        if (v.stone <= 0 || now_ - shaken_ > length(ShakeCuphead) || now_ < poof_at_) return;
        poof_at_ = now_ + .1f;
        const Layer layer = random(0, 1) < .5f ? EFFECTS : ENEMIES;
        add(StonePoofA + pick(3), v.plane.x, v.plane.y, layer);
    }
};
}
