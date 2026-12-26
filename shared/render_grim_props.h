#pragma once
#include "render_grim_boss.h"
#include "grim_lightning.h"

// Lo que vuela en el nivel de Grim, sus nubes, y los efectos que el core no guarda.
namespace matchstick
{
// Memoria del dibujo entre cuadros: el humo de los meteoros, el de los ojos y los relampagos. Se reinicia sola al
// reintentar. Todo es adorno: nada de aqui vuelve al juego.
class Playback
{
public:
    enum Flash : uint8_t { DARK, FIRST, SECOND };

    void update(const GrimView &v, float now)
    {
        if (now <= time_ && now > time_ - .05f) return; // en pausa, o el reloj interpolado dio un paso atras
        if (now < time_ || v.stage < stage_ || now - time_ > .25f) *this = Playback{};
        time_ = now;
        stage_ = v.stage;
        meteors(v);
        eyes(v);
        storm(v);
    }

    // Projectiles, -1000: el mas viejo queda detras.
    void meteor_smoke(const Art &a) const { draw(a, true); }
    // Effects, 2.
    void eye_smoke(const Art &a) const { draw(a, false); }

    Flash flash() const { return flash_; }
    int next_bolt() const { return next_bolt_; } // la PSP tiene un segundo para preparar su hoja

    // Background, 91, 93 o 95: entre las nubes de noche. `slot` = 0, 1 o 2.
    void bolt(const Art &b, int slot) const
    {
        const float age = time_ - bolt_at_;
        if (bolt_ < 0 || slot != bolt_slot_ || age >= b.clips[bolt_].count * FRAME) return;
        b.at(bolt_, 0, 0, 2, age); // guardado a la mitad, ya en su sitio
    }

private:
    struct Fx { int clip = -1; float x = 0, y = 0, start = 0, angle = 0; };
    Fx fx_[96] = {};
    int next_ = 0;
    float time_ = -1, smoke_at_ = 0, last_eyes_ = -1, bolt_at_ = 0, storm_at_ = -1;
    uint8_t stage_ = 0;
    int bolt_ = -1, next_bolt_ = bg::BoltA, bolt_slot_ = 0, step_ = 0;
    uint8_t script_[4] = {};
    Flash flash_ = DARK;
    uint32_t seed_ = 0x6D2B79F5u;

    float random(float lo, float hi)
    {
        seed_ ^= seed_ << 13;
        seed_ ^= seed_ >> 17;
        seed_ ^= seed_ << 5;
        return lo + (hi - lo) * float(seed_ >> 8) / 16777216.f;
    }
    int pick(int n) { return std::min(n - 1, int(random(0, float(n)))); }

    void add(int clip, float x, float y, float angle = 0)
    {
        fx_[next_] = {clip, x, y, time_, angle};
        next_ = (next_ + 1) % 96;
    }

    void draw(const Art &a, bool meteor) const
    {
        for (int i = 0; i < 96; ++i)
        {
            const Fx &f = fx_[(next_ + i) % 96];
            const float age = time_ - f.start;
            if (f.clip < 0 || (f.clip == MeteorSmoke) != meteor || age < 0 || age >= clips[f.clip].count * FRAME) continue;
            a.at(f.clip, f.x, f.y, 1, age, false, f.angle);
        }
    }

    // smoke_cr: una bocanada cada 0.1 s (y un cuadro), girada como el meteoro mas o menos 45 grados.
    void meteors(const GrimView &v)
    {
        if (time_ < smoke_at_) return;
        smoke_at_ = time_ + 7 / 60.f;
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const GrimPiece &p = v.pieces[i];
            if (p.kind == GRIM_METEOR && p.t >= .1f)
                add(MeteorSmoke, p.x, p.y, -std::atan2(-p.vy, -p.vx) * 57.29578f + random(-45, 45));
        }
    }

    // SpawnSmokeFX: en el cuadro 6 de `peashot_idle` (16 cuadros) y en el 6 de `peashot_zinger` (13).
    void eyes(const GrimView &v)
    {
        const float t = v.clip == GRIM_PEASHOT_IDLE ? std::max(v.eyes_t, 0.f) : v.eyes_t;
        if (t >= 0 && last_eyes_ >= 0)
            for (int lap : {16, 13})
                if (mark(t, lap) != mark(last_eyes_, lap)) add(pick(2) ? EyeSmokeA : EyeSmokeB, v.x + 229, v.y + 316);
        last_eyes_ = v.eyes_t;
    }
    static int mark(float t, int lap) { return int(std::floor((t / FRAME - 6) / lap)); }

    // lightning_cr: espera 1 s mas una exponencial de media 2, cae un rayo y la escena parpadea uno o tres cuadros.
    void storm(const GrimView &v)
    {
        if (v.storm < 0)
        {
            storm_at_ = -1;
            flash_ = DARK;
            return;
        }
        if (storm_at_ < 0) wait_for_bolt();
        while (time_ >= storm_at_)
        {
            const uint8_t next = script_[step_];
            if (step_ == 0) strike();
            if (step_ == 3 || next == END)
            {
                flash_ = DARK;
                wait_for_bolt();
                break;
            }
            flash_ = Flash(next);
            ++step_;
            storm_at_ += .041f;
        }
    }
    static constexpr uint8_t END = 9;

    void wait_for_bolt()
    {
        step_ = 0;
        next_bolt_ = bg::BoltA + pick(10);
        storm_at_ = time_ + 1 - 2 * std::log(random(.001f, 1));
        const float dice = random(0, 1);
        const uint8_t one[4] = {FIRST, END}, two[4] = {SECOND, END}, both[4] = {FIRST, DARK, SECOND, END};
        std::copy_n(dice < .25f ? one : dice < .5f ? two : both, 4, script_);
    }
    void strike()
    {
        ++lightning_serial();
        bolt_ = next_bolt_;
        bolt_slot_ = pick(3);
        bolt_at_ = time_;
    }
};

struct Props
{
    const Art &a;
    const GrimView &v;
    Light light;

    // Background, 2000; con el jugador encima se hunde y una parte pasa delante de el (Player, 5000).
    void clouds() const
    {
        for (const GrimPiece *p = begin(); p != end(); ++p)
            if (p->kind == GRIM_CLOUD) cloud(*p, false);
    }
    void cloud_tops() const
    {
        for (const GrimPiece *p = begin(); p != end(); ++p)
            if (p->kind == GRIM_CLOUD && p->state % 4) cloud(*p, true);
    }

    // Default: las chispas y la saliva pasan por detras de todos.
    void behind() const
    {
        for (const GrimPiece *p = begin(); p != end(); ++p)
            if (p->kind == GRIM_SPARK) a.at(Spark, p->x, p->y, .6f, p->t, false, nose_first(*p));
        if (v.spit_t >= 0) a.at(Spittle, v.spit_x + 46, v.spit_y + 52, 1, v.spit_t);
    }

    // Map, 9 y 10. `Sprite` y `JumpSprite` no estan en el centro del prefab.
    void marchers() const
    {
        static const SDL_FPoint OFFSET[4] = {{25, 26}, {0, 0}, {0, -12}, {0, -14}};
        for (const GrimPiece *p = begin(); p != end(); ++p)
        {
            if (p->kind != GRIM_MARCHER || p->state > 8) continue;
            const SDL_FPoint o = p->state < 4 ? OFFSET[p->state] : SDL_FPoint{9.8f, 38};
            a.at(Leader + p->state, p->x + o.x * p->scale, p->y + o.y, p->scale, p->t, false, 0, 1);
        }
    }

    // Projectiles, 0.
    void shots() const
    {
        for (const GrimPiece *p = begin(); p != end(); ++p)
        {
            switch (p->kind)
            {
            case GRIM_TAIL: a.at(Tail, p->x, p->y, 1, p->t); break;
            case GRIM_METEOR: a.at(Meteor, p->x, p->y, 1, p->t, false, tail_first(*p)); break;
            case GRIM_RING: a.at(p->pink ? PinkRing : Ring, p->x, p->y, .9f, p->t, false, nose_first(*p)); break;
            case GRIM_FIREBALL: fireball(*p); break;
            }
        }
    }

private:
    const GrimPiece *begin() const { return v.pieces; }
    const GrimPiece *end() const { return v.pieces + std::min<size_t>(v.n_pieces, GRIM_MAX_PIECES); }

    // Grados de SDL. Los BasicProjectile miran hacia donde van; el meteoro (LookAt2D), hacia donde estaba.
    static float nose_first(const GrimPiece &p) { return -std::atan2(p.vy, p.vx) * 57.29578f; }
    static float tail_first(const GrimPiece &p) { return -std::atan2(-p.vy, -p.vx) * 57.29578f; }

    void cloud(const GrimPiece &p, bool top) const
    {
        // clips de una nube en el atlas: Up, On, OnTop, Off, OffTop, Down, DownTop
        static const int CLIP[4] = {0, 1, 5, 3};
        const int clip = CloudAUp + (p.state / 4) * (CloudBUp - CloudAUp) + CLIP[p.state % 4] + (top ? 1 : 0);
        const Tone tone(a, clip, p.t, light.cloud[0], light.cloud[1], light.cloud[2]);
        a.at(clip, p.x, p.y, 1, p.t);
    }

    void fireball(const GrimPiece &p) const
    {
        const float start = 18 * FRAME;
        const int clip = p.state ? OrbPop : p.t < start ? OrbStart : Orb;
        a.at(clip, p.x, p.y, .7f, clip == Orb ? p.t - start : p.t, false, nose_first(p));
    }
};
}
