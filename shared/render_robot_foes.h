#pragma once
// Brazos secundarios, enemigos sueltos, cabeza voladora y Dr. Kahl.
#include <algorithm>
#include "render_robot_giant.h"

namespace robot_draw
{
// Centra el dibujo en (x, y): para piezas cuyo dato es el centro de su caja y no el pivote.
inline void centred(const isle2::Art &a, int clip, float x, float y, float t)
{
    const SpriteFrame &f = a.frame(clip, std::fmod(t, length(a, clip)), true);
    a.at(clip, x - f.ox - f.w * .5f, y + f.oy + f.h * .5f, 1, std::fmod(t, length(a, clip)));
}

// Restos de los Shotbots abatidos. Solo adorno: se ve que falta uno donde estaba hace un momento.
class Wrecks
{
public:
    void update(const RobotView &v)
    {
        if (v.frame < seen_ || v.frame > seen_ + 30) *this = Wrecks{};
        if (v.frame == seen_) return;
        seen_ = v.frame;
        Spot now[8];
        int n = 0;
        for (int i = 0; i < v.n_pieces && n < 8; ++i)
            if (v.pieces[i].kind == ROBOT_SHOTBOT) now[n++] = {v.pieces[i].x, v.pieces[i].y};
        for (int i = 0; i < count_; ++i)
        {
            bool still = false;
            for (int j = 0; j < n; ++j)
                still |= std::abs(now[j].x - last_[i].x) < 30 && std::abs(now[j].y - last_[i].y) < 30;
            if (!still && v.stage == ROBOT_GIANT && std::abs(last_[i].x) < 620)
                dead_[next_++ % 8] = {last_[i].x, last_[i].y, v.frame};
        }
        std::copy(now, now + n, last_);
        count_ = n;
    }

    void draw(const isle2::Art &a, uint32_t frame) const
    {
        for (const Dead &d : dead_)
        {
            if (!d.at || frame < d.at || frame - d.at > 60) continue;
            const float t = secs(frame - d.at);
            // las tres piezas salen disparadas y caen
            once(a, art::BotPieceA, d.x - 90 * t, d.y + 250 * t - 900 * t * t, t);
            once(a, art::BotPieceB, d.x + 40 * t, d.y + 320 * t - 900 * t * t, t);
            once(a, art::BotPieceC, d.x + 130 * t, d.y + 200 * t - 900 * t * t, t);
            once(a, art::BotPoof, d.x, d.y, t);
        }
    }

private:
    struct Spot { float x, y; };
    struct Dead { float x, y; uint32_t at; };
    Spot last_[8] = {};
    Dead dead_[8] = {};
    int count_ = 0, next_ = 0;
    uint32_t seen_ = 0;
};

struct Foes
{
    const isle2::Art &a;
    const RobotView &v;
    bool lit;

    float clock() const { return secs(v.frame); }

    template <class F> void each(uint8_t kind, F draw) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) draw(v.pieces[i], i);
    }

    // Default: lo que pasa por detras de los enemigos.
    void behind() const
    {
        each(ROBOT_TWISTY_SHOT, [&](const RobotPiece &p, int i) { loop(a, art::TwistyShot, p.x, p.y, clock() + i * .05f); });
        each(ROBOT_ORB_LASER, [&](const RobotPiece &p, int) {
            const int clip = secs(p.age) < length(a, art::OrbLaserIn) ? art::OrbLaserIn
                             : p.variant ? art::OrbLaserB : art::OrbLaser;
            centred(a, clip, p.x, p.y, secs(p.age));
        });
        each(ROBOT_BLOCK, [&](const RobotPiece &p, int) {
            loop(a, art::Wall, p.x, p.y, secs(p.age));
            loop(a, art::WallZap, p.x, p.y, secs(p.age));
            loop(a, art::WallFlame, p.x, p.y, secs(p.age));
        });
    }

    void arms() const
    {
        if (!v.arms || !v.arms_step) return;
        const float x = v.arms_x, y = v.arms_y, t = secs(v.arms_t);
        if (v.arms == 2)
        {
            if (v.arms_step == 3) loop(a, art::MagnetLines, x, y, t);
            loop(a, art::Magnet, x, y, t);
            return;
        }
        if (v.arms_step < 5)
        {
            loop(a, art::TwistEnter, x, y, clock());
            return;
        }
        // una pareja de balas cada 41 cuadros desde el 11; el evento de disparo cae a los 13 del clip
        const uint32_t u = v.arms_t + 2;
        const int clip = (u / 41) & 1 ? art::TwistShootB : art::TwistShootA;
        if (u % 41 < 15) hold(a, clip, x, y, secs(u % 41));
        else loop(a, art::TwistExit, x, y, clock());
    }

    void enemies() const
    {
        each(ROBOT_SHOTBOT, [&](const RobotPiece &p, int) {
            a.at(art::Bot, p.x, p.y, -1, std::fmod(secs(p.age), length(a, art::Bot)));
        });
        each(ROBOT_ORB, [&](const RobotPiece &p, int) {
            const float t = secs(p.age), grow = .5f + .5f * std::min(1.f, p.age / 54.f);
            const auto part = [&](int clip) { a.at(clip, p.x, p.y, grow, std::fmod(t, length(a, clip))); };
            part(art::OrbBack);
            if (p.pink) part(art::OrbPinkBack);
            part(art::OrbTop);
            if (p.pink) part(art::OrbPinkTop);
            if (p.pink && p.age > 90) part(art::SparkTop), part(art::SparkBtm);
        });
        each(ROBOT_GEM, [&](const RobotPiece &p, int) {
            const int clip = p.pink ? art::ShotPink : p.variant ? art::ShotRed : art::ShotBlue;
            loop(a, clip, p.x, p.y, secs(p.age), false, -p.deg);
        });
    }

    void projectiles() const
    {
        each(ROBOT_BOLT, [&](const RobotPiece &p, int i) { loop(a, art::Bolt, p.x, p.y, clock() + i * .07f, false, -p.deg); });
        each(ROBOT_NUT, [&](const RobotPiece &p, int i) { loop(a, art::Nut, p.x, p.y, clock() + i * .07f, false, -p.deg); });
        each(ROBOT_BOMB, [&](const RobotPiece &p, int) { loop(a, art::Bomb, p.x, p.y, secs(p.age)); });
        each(ROBOT_BLAST, [&](const RobotPiece &p, int) { hold(a, art::BombBlast, p.x, p.y, secs(p.age)); });
    }

    // Fase 2 y la zambullida del principio de la 3. El sprite va tumbado: gira segun hacia donde vuela.
    void head() const
    {
        const bool diving = v.stage == ROBOT_INVENTOR && v.inventor_step < 2;
        if (v.stage == ROBOT_FALLING)
        {
            const float x = v.root_x;
            if (v.t < 12) hold(a, art::HeadDeath, x, ROOT_Y, secs(v.t));
            else if (v.t < 162) loop(a, art::DeathDance, x, ROOT_Y, secs(v.t - 12));
            else hold(a, art::DeathFall, x, ROOT_Y, secs(v.t - 162));
            return;
        }
        if (!diving && !(v.stage == ROBOT_HELI && v.heli_on)) return;
        loop(a, art::Heli, v.heli_x, v.heli_y, clock(), lit && v.target == HIT_HELI, v.heli_dir < 0 ? -90.f : 90.f);
    }

    void inventor() const
    {
        if (v.stage != ROBOT_INVENTOR || v.inventor_step < 2) return;
        const float x = v.heli_x, y = v.heli_y, fx = x + 40, fy = y - 149;
        const bool flash = lit && (v.target == HIT_INV_BODY || v.target == HIT_INV_CORE);
        if (v.dead_t)
        {
            const float t = secs(v.dead_t), first = length(a, art::InvDeath);
            if (t < first) hold(a, art::InvDeath, x, y, t);
            else loop(a, art::InvDeathLoop, x, y, t - first);
            once(a, art::InvDeathGem, x, y, t);
            return;
        }
        const float t = secs(v.inv_t);
        const bool red = v.gem_color != 0;
        if (v.inventor_step == 2) // entrada: Start, Eye Spin, Pause y End seguidos
        {
            float left = t;
            for (int clip : {int(art::InvIntro), int(art::InvEyeSpin), int(art::InvPause), int(art::InvIntroEnd)})
            {
                if (left < length(a, clip))
                {
                    hold(a, clip, x, y, left, flash);
                    return;
                }
                left -= length(a, clip);
            }
            loop(a, art::InvIdle, x, y, left, flash);
        }
        else if (v.inventor_step == 3)
            hold(a, red ? art::RedStart : art::BlueStart, x, y, t, flash);
        else if (v.inventor_step == 4)
        {
            loop(a, art::InvAttack, x, y, t, flash);
            loop(a, red ? art::RedGem : art::BlueGem, x, y, t, flash);
            const int in = red ? art::RedFxIntro : art::BlueFxIntro;
            if (t < length(a, in)) hold(a, in, fx, fy, t);
            else loop(a, red ? art::RedFxLoop : art::BlueFxLoop, fx, fy, t - length(a, in));
        }
        else
        {
            // al descansar el color ya cambio: la salida es la del anterior
            const int end = red ? art::BlueEnd : art::RedEnd;
            once(a, red ? art::BlueFxEnd : art::RedFxEnd, fx, fy, t);
            if (t < length(a, end)) hold(a, end, x, y, t, flash);
            else loop(a, art::InvIdle, x, y, t - length(a, end), flash);
        }
    }
};
}
