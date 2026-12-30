#pragma once
#include "render_isle2.h"
#include "atlas_types.h"
#ifdef __PSP__
#include "../platforms/psp/clown_sheets.h" // los mismos clips, a la medida de su pantalla (pack_clown.py)
#else
#include "clown_atlas.h"
#endif
#include "clown_timing.h"

namespace beppi
{
using namespace clown_art;
using isle2::Art;

struct DogPose { float x, y, dir, angle; };

// Mira hacia donde vuela; los que salen de los tubos de la derecha (`act`) llevan ademas `localScale.y` = -1. De (x, y),
// el centro del collider, al pivote; el perro rosa lo tiene en otro lugar.
inline DogPose dog_pose(const ClownPiece &p)
{
    const float angle = std::atan2(p.vy, p.vx), cs = std::cos(angle), sn = std::sin(angle);
    const float dx = p.pink ? 57.7f : 54.2f, dy = (p.pink ? 16.62f : 12.4f) * (p.act ? 1 : -1);
    const float x = p.x - (dx * cs - dy * sn), y = p.y - (dx * sn + dy * cs), turn = -angle * 57.29578f;
    // voltear de arriba abajo es voltear de lado y girar media vuelta
    return p.act ? DogPose{x, y, -1, turn + 180} : DogPose{x, y, 1, turn};
}

// Memoria del dibujo entre cuadros: lo que la simulacion ya quito (un perro que revienta) o nunca tuvo (humo, chispas,
// luces). Se reinicia sola al reintentar. Todo es adorno: nada de aqui vuelve al juego.
class Playback
{
public:
    // Donde se ve cada efecto: entre los tanques y el cuerpo del globo, detras del jugador, o delante de todo.
    enum Layer : uint8_t { TANK, BACK, FRONT };

    void update(const ClownView &v, int n, float now)
    {
        if (now == time_ || (now < time_ && now > time_ - .05f && v.stage == last_.stage && v.hp <= last_.hp && now > 0))
            return; // en pausa, o el reloj interpolado dio un paso atras
        if (now < time_ || v.stage < last_.stage || now - time_ > .25f) *this = Playback{};
        const float dt = now - time_;
        const bool first = time_ < 0;
        time_ = now;
        if (!first) vanished(v, n, dt);
        for (int i = 0; i < n && !first; ++i) started_spinning(v.pieces[i]);
        shoes(v, n);
        horse_spray(v);
        balloon_puffs(v);
        if (v.far_train >= 0 && (first || last_.far_train < 0)) lap_at_ = now;
        for (Light &l : lights_)
        {
            if (first) l.dark = random(0, 2);
            l.step(first ? 0.f : dt, *this);
        }
        last_ = v;
    }

    void draw(const Art &a, Layer layer, float tank_drop = 0) const
    {
        for (const Fx &f : fx_)
        {
            const float age = time_ - f.start;
            if (f.layer != layer || age < 0 || age >= f.secs) continue;
            const float ticks = std::floor(age * 60);
            // SpriteDeathParts: 100 px/s menos en cada cuadro
            const float fall = f.shard ? 100 * ticks * (ticks - 1) / 2 / 60 : 0;
            const float y = f.y + f.vy * age - fall - (f.on_tank ? tank_drop : 0);
            a.at(f.clip, f.x + f.vx * age, y, f.dir, age, false, f.angle);
        }
    }

    // Brillo (0..1) de una luz de la feria; cada una se prende y se apaga a su ritmo.
    enum LightId { RIM, WHEEL, BASE_BACK, BASE_FRONT, HOUSE, FENCE, BOOTH, TENT, GAZEBO, POND, BALLOON_LAMP, BULB_ROW,
                   ARROW, SIGN, LIGHTS };
    float light(LightId id) const { return lights_[id].level; }
    float clock() const { return time_; }
    // Segundos que lleva la vuelta del tren, desde que asoma por el fondo.
    float train_lap() const { return time_ - lap_at_; }

private:
    struct Fx
    {
        int clip;
        float x, y, start, secs, dir, angle, vx, vy;
        Layer layer;
        bool shard, on_tank;
    };

    // ClownLevelBackgroundLights: se desvanece en 0.5 a 2 s, espera apagada hasta 1 s, y de vez en cuando parpadea.
    struct Light
    {
        float level = 0, t = 0, fade = 1, dark = 0, mood = 6;
        bool rising = true, flicker = false;

        void step(float dt, Playback &p)
        {
            mood -= dt;
            if (mood <= 0)
            {
                flicker = !flicker;
                mood = flicker ? p.random(1, 5) : p.random(5, 10);
            }
            if ((dark -= dt) > 0) return;
            t += dt;
            const float u = std::min(1.f, t / fade);
            level = rising ? u : 1 - u;
            if (u < 1) return;
            rising = !rising;
            dark = rising && !flicker ? p.random(0, 1) : 0;
            fade = flicker ? .08f : p.random(.5f, 2);
            t = 0;
        }
    };

    Fx fx_[96] = {};
    int next_ = 0;
    float time_ = -1, spray_at_ = 0, pipe_at_ = 0, tank_at_ = 0, spark_at_ = 0, lap_at_ = 0;
    int spray_ = 0, pipe_ = 0;
    bool tank_right_ = false;
    uint32_t seed_ = 0x51ED270Bu;
    ClownView last_ = {};
    Light lights_[LIGHTS] = {};

    float random(float lo, float hi)
    {
        seed_ ^= seed_ << 13;
        seed_ ^= seed_ >> 17;
        seed_ ^= seed_ << 5;
        return lo + (hi - lo) * float(seed_ >> 8) / 16777216.f;
    }
    int pick(int n) { return std::min(n - 1, int(random(0, float(n)))); }

    Fx &add(int clip, float x, float y, Layer layer, float dir = 1, float angle = 0)
    {
        Fx &f = fx_[next_];
        next_ = (next_ + 1) % 96;
        // El ultimo cuadro de casi todos estos clips no tiene sprite.
        f = {clip, x, y, time_, (clips[clip].count - 1) / clips[clip].fps, dir, angle, 0, 0, layer, false, false};
        return f;
    }

    static bool leaves_a_mark(const ClownPiece &p)
    {
        switch (p.kind)
        {
        case CLOWN_PIECE_DOG:
        case CLOWN_PIECE_BULB:
        case CLOWN_PIECE_GOLD_SHOE: return true;
        case CLOWN_PIECE_PENGUIN: return p.half_w > 0; // el que sigue en la boca no
        default: return false;
        }
    }

    // La vista no dice quien murio: es quien estaba y ya no tiene a nadie de su tipo cerca.
    void vanished(const ClownView &v, int n, float dt)
    {
        for (int j = 0; j < last_.n_pieces && j < CLOWN_MAX_PIECES; ++j)
        {
            const ClownPiece &p = last_.pieces[j];
            if (!leaves_a_mark(p) || std::abs(p.x) > 720) continue;
            const bool alive = std::any_of(v.pieces, v.pieces + n, [&](const ClownPiece &q) {
                if (q.kind != p.kind) return false;
                if (p.kind == CLOWN_PIECE_PENGUIN) return std::abs(q.vx - p.vx) <= 15 + dt * 1800; // su caja brinca
                const bool same_leg = p.kind != CLOWN_PIECE_GOLD_SHOE || p.act != FALLING || q.act == FALLING;
                return same_leg && std::abs(q.x - p.x) <= 15 + dt * 1800 && std::abs(q.y - p.y) <= 16 + dt * 1200;
            });
            if (!alive) gone(p, dt);
        }
    }

    void gone(const ClownPiece &p, float dt)
    {
        const float y = p.y + dt * p.vy;
        if (p.kind == CLOWN_PIECE_DOG)
        {
            const DogPose d = dog_pose(p);
            add(p.pink ? PinkPop : DogPop, d.x, d.y, FRONT, d.dir, d.angle);
        }
        else if (p.kind == CLOWN_PIECE_PENGUIN)
            add(PenguinPop, p.vx, p.vy, FRONT);
        else if (p.kind == CLOWN_PIECE_GOLD_SHOE && p.act == FALLING && p.y < -100)
        {
            add(GoldBurst, p.x, -207, FRONT);
            add(ShoePuff, p.x, -207, FRONT, 1, random(0, 360));
        }
        else if (p.kind == CLOWN_PIECE_BULB && p.vy < 0 && y < -190)
        {
            add(BulbBurst, p.x + 3.08f, y + 7.3f, BACK, pick(2) ? 1.f : -1.f);
            for (int clip = ShardA; clip <= ShardF; ++clip)
            {
                Fx &f = add(clip, p.x + 3.08f, y + 7.3f, BACK);
                f.vx = random(-1000, 1000);
                f.vy = random(500, 1000);
                f.secs = 1;
                f.shard = true;
            }
        }
    }

    void started_spinning(const ClownPiece &q)
    {
        if (q.kind != CLOWN_PIECE_DUCK || q.t <= 0) return;
        for (int j = 0; j < last_.n_pieces && j < CLOWN_MAX_PIECES; ++j)
        {
            const ClownPiece &p = last_.pieces[j];
            if (p.kind == CLOWN_PIECE_DUCK && p.t <= 0 && std::abs(q.x - p.x) < 40 && std::abs(q.y - p.y) < 60)
                add(FlashDuck, q.x + 1.9f, q.y + 150.26f, BACK);
        }
    }

    // spawn_sparkle_cr: una chispa cada 0.1 s por herradura, menos mientras espera sobre su columna.
    void shoes(const ClownView &v, int n)
    {
        if (time_ < spark_at_) return;
        spark_at_ = time_ + 7 / 60.f;
        for (int i = 0; i < n; ++i)
        {
            const ClownPiece &p = v.pieces[i];
            const bool gold = p.kind == CLOWN_PIECE_GOLD_SHOE;
            if (!(gold || p.kind == CLOWN_PIECE_GREEN_SHOE) || (gold && p.act == HOLDING)) continue;
            const int first = gold ? GoldSparkA : p.pink ? PinkSparkA : GreenSparkA;
            add(first + pick(4), p.x, p.y, FRONT, 1, random(0, 360));
        }
    }

    // spit_fx_cr: dos rociadas que se turnan frente a la boca mientras escupe.
    void horse_spray(const ClownView &v)
    {
        if (v.stage != HORSE || v.attack_t < 0 || v.dead) return;
        if (last_.attack_t < 0 || v.attack_t < last_.attack_t)
        {
            spray_at_ = time_ - v.attack_t + .167f;
            spray_ = 0;
        }
        if (time_ < spray_at_) return;
        const float dir = v.scale < 0 ? -1.f : 1.f;
        const bool upside_down = pick(2) != 0;
        add(spray_ % 2 ? SprayB : SprayA, v.x - 283.2f * dir, v.y - (spray_ % 2 ? 183.6f : 205.6f), FRONT,
            upside_down ? -dir : dir, upside_down ? 180.f : 0.f);
        ++spray_;
        spray_at_ = time_ + random(.125f, .21f);
    }

    // pipe_puffs_cr y tank_effects_cr: los tubos y los tanques sueltan helio desde que el globo acaba de subir.
    static bool puffing(const ClownView &v)
    {
        return v.stage == BALLOON ? v.transition <= 0 : v.stage == CAR && v.transition > 0 && v.transition <= INFLATE_SECS;
    }
    void balloon_puffs(const ClownView &v)
    {
        if (!puffing(v)) return;
        if (!puffing(last_))
        {
            pipe_ = pick(10);
            tank_right_ = pick(2) != 0;
            pipe_at_ = time_ + random(.16f, .65f);
            tank_at_ = time_ + random(.16f, .85f);
        }
        if (time_ >= pipe_at_)
        {
            // Punta de cada tubo y su giro (Unity), y de cada bocanada respecto de la punta.
            static const struct { float x, y, turn; } PIPE[6] = {{-621.4f, 12.8f, 25}, {-589, 287.2f, 0}, {-366, 279, 0},
                                                                 {344, 273, 0}, {563, 279, 0}, {596, 11.3f, -25}};
            static const SDL_FPoint PUFF[3] = {{-.6f, 4.1f}, {-8.1f, 17.7f}, {-11.2f, 8.9f}};
            static const int ORDER[10] = {0, 5, 1, 4, 2, 3, 5, 1, 2, 3};
            const auto &pipe = PIPE[ORDER[pipe_]];
            const int kind = pick(3);
            const float rad = pipe.turn * .017453293f, cs = std::cos(rad), sn = std::sin(rad);
            const SDL_FPoint o = PUFF[kind];
            const float x = pipe.x + o.x * cs - o.y * sn, y = pipe.y + o.x * sn + o.y * cs;
            add(PuffA + kind, x, y, BACK, 1, -pipe.turn * 1.38f).on_tank = true;
            pipe_ = (pipe_ + 1) % 10;
            pipe_at_ = time_ + random(.16f, .65f);
        }
        if (time_ >= tank_at_)
        {
            Fx &f = tank_right_ ? add(TankPuff, 197.2f, -24.7f, TANK, 1, 57) : add(TankPuff, -188.8f, -8, TANK, 1, 1);
            f.on_tank = true;
            tank_right_ = !tank_right_;
            tank_at_ = time_ + random(.16f, .85f);
        }
    }
};
}
