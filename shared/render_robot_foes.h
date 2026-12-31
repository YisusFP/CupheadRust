#pragma once
// Brazos secundarios, enemigos sueltos, cabeza voladora y Dr. Kahl.
#include "render_robot_giant.h"

namespace robot_draw
{
// Restos de los Shotbots abatidos (`SpriteDeathParts`). Solo adorno: se ve que falta uno donde estaba hace un momento.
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
            if (!still && std::abs(last_[i].x) < 620 && last_[i].y < 440) dead_[next_++ % 8] = {last_[i].x, last_[i].y, v.frame};
        }
        std::copy(now, now + n, last_);
        count_ = n;
    }

    // Default: los tres trozos salen disparados y caen; `GRAVITY` les quita 100 px/s en cada cuadro.
    void pieces(const isle2::Art &a, uint32_t frame) const
    {
        for (const Dead &d : dead_)
        {
            const float n = float(frame - d.at);
            if (!d.at || frame < d.at || n > 60) continue;
            for (int i = 0; i < 3; ++i)
            {
                const uint32_t seed = d.at * 16 + i;
                const float vx = 1000 * chance(seed) - 500, vy = 500 + 500 * chance(seed + 8);
                const float y = d.y + (vy * n - 50 * n * (n - 1)) / 60;
                if (y > -460) loop(a, art::BotPieceA + i, d.x + vx * n / 60, y, n / 60);
            }
        }
    }

    // Effects
    void smoke(const isle2::Art &a, uint32_t frame) const
    {
        for (const Dead &d : dead_)
            if (d.at && frame >= d.at) once(a, art::BotPoof, d.x, d.y, secs(frame - d.at));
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
    float glow; // `enemy.hit_flash`

    float clock() const { return secs(v.frame); }
    bool lit() const { return isle2::flash_turn(glow) > .083f; }

    template <class F> void each(uint8_t kind, F draw) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) draw(v.pieces[i], i);
    }

    // Default: lo que pasa por detras de los enemigos. El rayo de los orbes (orden 2), sobre los restos de los Shotbots.
    void behind() const
    {
        if (v.arms == 2 && v.arms_step > 1) loop(a, art::MagnetLines, v.arms_x + 4, v.arms_y + 2, secs(v.arms_t), false, -tilt());
        each(ROBOT_TWISTY_SHOT, [&](const RobotPiece &p, int) { loop(a, art::TwistyShot, p.x, p.y, secs(p.age), false, -p.deg); });
    }
    void orb_lasers() const
    {
        each(ROBOT_ORB_LASER, [&](const RobotPiece &p, int) {
            const float t = secs(p.age), in = length(a, art::OrbLaserIn);
            const int clip = t < in ? art::OrbLaserIn : p.variant ? art::OrbLaserB : art::OrbLaser;
            // el dato es el centro de la caja, no el pivote; el orbe entero va espejado (`transform.right = left`)
            const SpriteFrame &f = a.frame(clip, std::fmod(t < in ? t : t - in, length(a, clip)), true);
            a.at(clip, p.x + f.ox + f.w * .5f, p.y + f.oy + f.h * .5f, -1, std::fmod(t < in ? t : t - in, length(a, clip)));
        });
    }

    // `magnetArmsIntro_cr` gira de 60 a 0 grados mientras sube (de -834 a -76), y al irse al reves.
    float tilt() const { return 60 * std::max(0.f, std::min(1.f, (-76 - v.arms_y) / 758)); }

    void arms() const
    {
        if (!v.arms || !v.arms_step) return;
        const float x = v.arms_x, y = v.arms_y, t = secs(v.arms_t);
        if (v.arms == 2)
        {
            loop(a, art::Magnet, x, y, t, false, -tilt());
            return;
        }
        if (v.arms_step < 5)
        {
            loop(a, art::TwistEnter, x, y, clock());
            return;
        }
        // `Twisty_Arms_Exit` salta a `Shoot A` a media vuelta: una pareja de balas cada 41 cuadros
        const uint32_t u = (v.arms_t + 2) % 41;
        if (u < 15) hold(a, art::TwistShootA, x, y, secs(u));
        else loop(a, art::TwistExit, x, y, secs(u - 15));
    }

    // `slide_out_cr` separa las dos mitades del orbe y, tras el parry, `slide_in_cr` las junta.
    static float gap(const RobotPiece &p)
    {
        float open = 15.6f * ease_sine(p.extra / 30.f);
        for (int i = 1; i <= std::min<int>(p.variant, 30); ++i) open *= 1 - ease_sine(i / 30.f);
        return open;
    }
    // `fade_in_cr`: crece en 0.9 s con easeInSine y lo rosa aparece a la vez.
    static float size(const RobotPiece &p) { return .5f + .5f * (1 - std::cos(1.5707963f * std::min(1.f, p.age / 54.f))); }

    void orb(const RobotPiece &p) const
    {
        const float k = std::min(1.f, p.age / 54.f), t = secs(p.age), top = p.y + gap(p), low = p.y - gap(p);
        const auto part = [&](int clip, float y, float at) {
            a.at(clip, p.x, y, -size(p), std::fmod(at, length(a, clip)), false, 0, size(p));
        };
        const auto pink = [&](int clip, float y) {
            SDL_Texture *tex = a.pages[a.frame(clip, t, true).page].tex;
            if (k < 1 && tex) SDL_SetTextureAlphaMod(tex, Uint8(255 * k));
            part(clip, y, t);
            if (k < 1 && tex) SDL_SetTextureAlphaMod(tex, 255);
        };
        part(art::OrbBack, low, t);
        if (p.pink) pink(art::OrbPinkBack, low);
        part(art::OrbTop, top, t);
        if (p.pink) pink(art::OrbPinkTop, top);
    }

    // Orden 10, por encima de todos los enemigos.
    void sparks(const RobotPiece &p) const
    {
        const float t = secs(p.age), top = p.y + gap(p), low = p.y - gap(p);
        const auto part = [&](int clip, float y, float at) {
            a.at(clip, p.x, y, -size(p), std::fmod(at, length(a, clip)), false, 0, size(p));
        };
        // `Sparks_Start`, `Sparks` y, acabado el cierre, `Sparks_Start` al reves
        if (!p.extra || p.variant >= 40) return;
        const float spark = secs(p.extra), out = secs(40 - p.variant);
        const bool in = spark < length(a, art::SparkTopIn), end = p.variant >= 30;
        part(in || end ? art::SparkTopIn : art::SparkTop, top - 3.75f, end ? out : in ? spark : t);
        part(in || end ? art::SparkBtmIn : art::SparkBtm, low + 1.1f, end ? out : in ? spark : t);
    }

    // Los orbes (orden -8 a -3) salen del pecho por detras de los Shotbots (-2) y de las paredes.
    void enemies() const
    {
        const isle2::Art b = a.washed(isle2::Art::WASH_TINT);
        each(ROBOT_ORB, [&](const RobotPiece &p, int) { orb(p); });
        each(ROBOT_SHOTBOT, [&](const RobotPiece &p, int) {
            // lleva el material corriente: su `HitFlash` solo lo tine
            b.at(art::Bot, p.x, p.y, -1, std::fmod(secs(p.age), length(a, art::Bot)), p.pink & 2, -p.deg);
        });
        each(ROBOT_BLOCK, [&](const RobotPiece &p, int) {
            loop(a, art::WallFlame, p.x, p.y, secs(p.age));
            loop(a, art::Wall, p.x, p.y, secs(p.age));
            loop(a, art::WallZap, p.x, p.y, secs(p.age));
        });
    }

    // Las gemas van por encima de Kahl (orden 4) y vuelan hacia `-transform.right`.
    void gems() const
    {
        each(ROBOT_GEM, [&](const RobotPiece &p, int) {
            const int clip = p.pink ? art::ShotPink : p.variant ? art::ShotRed : art::ShotBlue;
            loop(a, clip, p.x, p.y, secs(p.age + p.extra), false, 180 - p.deg);
        });
        each(ROBOT_ORB, [&](const RobotPiece &p, int) { sparks(p); });
    }

    void projectiles() const
    {
        const isle2::Art b = a.washed(.4f);
        each(ROBOT_BOLT, [&](const RobotPiece &p, int) { loop(a, art::Bolt, p.x, p.y, secs(p.age) + p.extra / 24.f, false, -p.deg); });
        each(ROBOT_NUT, [&](const RobotPiece &p, int) { loop(a, art::Nut, p.x, p.y, secs(p.age) + p.extra / 24.f, false, -p.deg); });
        // `HomingProjectile`: `spriteRotation` 180
        each(ROBOT_BOMB, [&](const RobotPiece &p, int) { loop(b, art::Bomb, p.x, p.y, secs(p.age), p.pink & 2, 180 - p.deg); });
        each(ROBOT_BLAST, [&](const RobotPiece &p, int) { once(a, art::BombBlast, p.x, p.y, secs(p.age)); });
    }

    // Fase 2 y la zambullida del principio de la 3. El sprite va tumbado: gira segun hacia donde vuela. Mientras el
    // robot se desploma, la cabeza sale volando por detras, en pequeno.
    void head() const
    {
        const isle2::Art b = a.washed(.6f);
        if (v.stage == ROBOT_FALLING)
        {
            // ya se le puede pegar mientras escapa
            const bool flash = lit() && v.target == HIT_HELI;
            if (v.t >= 163) loop(b, art::HeliSmall, v.heli_x, v.heli_y, clock(), flash, -90);
            return;
        }
        const bool diving = v.stage == ROBOT_INVENTOR && v.inventor_step == 0, rising = v.stage == ROBOT_INVENTOR && v.inventor_step == 1;
        if (!diving && !rising && !(v.stage == ROBOT_HELI && v.heli_on)) return;
        // si la tumban antes de acabar su primera pasada, la que se zambulle aun es la pequena
        const int clip = v.heli_on == 2 ? art::HeliSmall : art::Heli;
        loop(b, clip, v.heli_x, v.heli_y, clock(), lit() && v.target == HIT_HELI, rising ? 0.f : v.heli_dir < 0 ? -90.f : 90.f);
    }

    void inventor() const
    {
        if (v.stage != ROBOT_INVENTOR || v.inventor_step < 2) return;
        const float x = v.heli_x, y = v.heli_y;
        const bool flash = lit() && (v.target == HIT_INV_BODY || v.target == HIT_INV_CORE);
        const isle2::Art b = a.washed(.6f);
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
                if (left < length(a, clip)) return hold(b, clip, x, y, left, flash);
                left -= length(a, clip);
            }
            loop(b, art::InvIdle, x, y, left, flash);
        }
        else if (v.inventor_step == 3)
            hold(b, red ? art::RedStart : art::BlueStart, x, y, t, flash);
        else if (v.inventor_step == 4)
        {
            loop(b, art::InvAttack, x, y, 2 * t, flash); // su estado va al doble (trazas: 3 vueltas por segundo)
            loop(a, red ? art::RedGem : art::BlueGem, x, y, t);
        }
        else
        {
            // al descansar el color ya cambio: la salida es la del anterior, cortada a 0.8125 de su clip
            const int end = red ? art::BlueEnd : art::RedEnd;
            const float cut = length(a, end) * .8125f;
            if (t < cut) hold(b, end, x, y, t, flash);
            else loop(b, art::InvIdle, x, y, t - cut, flash);
        }
    }

    // Effects: el resplandor de la gema (`GemFX`, con `mat_overlay_blend`: enciende lo que tiene detras). Si el doctor cae atacando, nadie lo apaga.
    void inventor_glow() const
    {
        if (v.stage != ROBOT_INVENTOR || v.inventor_step < 4) return;
        const float x = v.heli_x + 40.3f, y = v.heli_y - 149.3f, t = secs(v.inv_t + v.dead_t);
        const bool red = v.gem_color != 0;
        const isle2::Art b = a.overlaid();
        if (v.inventor_step == 5)
        {
            if (!v.dead_t) once(b, red ? art::BlueFxEnd : art::RedFxEnd, x, y, t);
            return;
        }
        const int in = red ? art::RedFxIntro : art::BlueFxIntro;
        if (t < length(a, in)) hold(b, in, x, y, t);
        else loop(b, red ? art::RedFxLoop : art::BlueFxLoop, x, y, t - length(a, in));
    }
};
}
