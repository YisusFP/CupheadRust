#pragma once
#include "render_isle2.h"
#include "render_blimp_draw.h"
#include "blimp_extra_atlas.h"

// El avion de los niveles sobre plane::fight, con las capas de Unity: humo, inclinacion, encogerse, parry, golpes, EX,
// bombas y super. El cuerpo y las balas salen de los atlas de Hilda; lo demas, de los clips que ponga cada jefe.
namespace plane_art
{
// Clips del atlas del jefe. `puff` y `trail` son los primeros de 3 y de 6 seguidos.
struct Clips
{
    int puff, shrink_fx, grow_fx, hit_dust, hit_spark, parry_spark;
    int bomb, blast, blast_dust, magnet, magnet_zap, magnet_pop, trail;
    int ex_spark = -1, small_death = -1; // chispas del EX al morder y muerte del peashot encogido (A y B)
};

// Lo que el avion va dejando. Solo adorno: nada de aqui vuelve al juego.
class Trail
{
public:
    explicit Trail(const Clips &c) : c_(c) {}

    // Los fogonazos vivos: cada disparo suelta uno que va con el avion. fn(x, y, segundos).
    template <typename F> void muzzles(F fn) const
    {
        for (const Muzzle &m : muzzle_)
            if (time_ >= m.start && time_ - m.start < .125f) fn(m.x, m.y, time_ - m.start);
    }

    void update(const isle2::Art &a, const GameState &s, const PlaneView &v, float now)
    {
        if (now <= time_ && now > time_ - .05f) return; // en pausa, o el reloj interpolado dio un paso atras
        if (now < time_ || now - time_ > .25f)
        {
            *this = Trail(c_);
            time_ = now;
            last_ = v;
            for (int i = 0; i < MAX_BULLETS; ++i) shot_x_[i] = s.bullets[i].active ? s.bullets[i].x : OFF;
            return;
        }
        const float dt = now - time_;
        time_ = now;
        for (Fx &f : fx_) f.x += f.vx * dt;
        puffs(a, v);
        const uint8_t was = last_.flags & PLANE_SHRUNK, is = v.flags & PLANE_SHRUNK;
        if (was != is) add(a, is ? c_.shrink_fx : c_.grow_fx, v.x, v.y, false);
        if (v.psfx & ~last_.psfx & PLANE_HIT_BIT)
        {
            add(a, c_.hit_spark, v.x, v.y, false, -75);
            add(a, c_.hit_dust, v.x, v.y, false, -300);
        }
        for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
        {
            magnet(a, v.shots[i], last_.shots[i]);
            bite(a, v.shots[i], last_.shots[i], i);
            if (v.shots[i].kind == PLANE_SHOT_BOMB && (last_.shots[i].kind != PLANE_SHOT_BOMB || v.shots[i].t < last_.shots[i].t))
                muzzle();
        }
        for (int i = 0; i < MAX_BULLETS; ++i)
        {
            // Una bala que aparece, o que retrocede porque su lugar se reutilizo.
            const float x = s.bullets[i].active ? s.bullets[i].x : OFF;
            if (x != OFF && (shot_x_[i] == OFF || x < shot_x_[i] - 1)) muzzle();
            shot_x_[i] = x;
        }
        last_ = v;
    }

    void parried(const isle2::Art &a, float x, float y) { add(a, c_.parry_spark, x, y, false); }

    void draw(const isle2::Art &a, bool puffs) const
    {
        for (const Fx &f : fx_)
        {
            const float age = time_ - f.start;
            if (f.puff == puffs && age >= 0 && age < f.secs) a.at(f.clip, f.x, f.y, f.dir, age, false, f.angle);
        }
    }

private:
    static constexpr uint32_t PLANE_HIT_BIT = 1u << 6; // PSFX_PLANE_HIT
    struct Fx
    {
        int clip;
        float x, y, start, secs, vx, angle, dir;
        bool puff;
    };
    Clips c_;
    Fx fx_[48] = {};
    struct Muzzle { float x, y, start = -1; };
    Muzzle muzzle_[4];
    int next_ = 0, next_muzzle_ = 0;
    static constexpr float OFF = -1e6f;
    float shot_x_[MAX_BULLETS] = {};
    uint32_t bitten_ = 0; // EX detenidos en este momento
    float time_ = -1, puff_at_ = 0;
    uint32_t seed_ = 0x2545F491u;
    PlaneView last_ = {};

    float random(float lo, float hi)
    {
        seed_ ^= seed_ << 13;
        seed_ ^= seed_ >> 17;
        seed_ ^= seed_ << 5;
        return lo + (hi - lo) * float(seed_ >> 8) / 16777216.f;
    }

    void add(const isle2::Art &a, int clip, float x, float y, bool puff, float vx = 0)
    {
        const bool turned = !puff && clip != c_.shrink_fx && clip != c_.grow_fx;
        fx_[next_] = {clip, x, y, time_, (a.clips[clip].count) / a.clips[clip].fps, vx,
                      turned ? random(0, 360) : 0.f, turned && random(0, 1) < .5f ? -1.f : 1.f, puff};
        next_ = (next_ + 1) % 48;
    }

    // puff_cr: una bocanada 50 px atras cada 0.17 s, o cada 0.07 s si avanza; hacia atras, ninguna.
    void puffs(const isle2::Art &a, const PlaneView &v)
    {
        if (time_ < puff_at_ || v.flags & (PLANE_HIDDEN | PLANE_DEAD) || v.super_phase == 1) return;
        puff_at_ = time_ + (v.dir_x > 0 || (v.dir_x == 0 && v.dir_y != 0) ? .07f : .17f);
        if (v.dir_x >= 0) add(a, c_.puff + std::min(2, int(random(0, 3))), v.x - 50, v.y, true, -300);
    }

    // AbstractPlaneWeapon.fireProjectile: uno por disparo, con +-5 px, tambien encogido y con la bomba.
    void muzzle()
    {
        Muzzle &m = muzzle_[next_muzzle_++ % 4];
        m.x = 62 + random(-5, 5), m.y = 13 + random(-5, 5), m.start = time_;
    }

    // PlaneWeaponPeashotExProjectile.OnDealDamage: el EX se detiene y suelta chispas en su boca.
    void bite(const isle2::Art &a, const PlaneShot &s, const PlaneShot &was, size_t i)
    {
        const uint32_t bit = 1u << i;
        const bool still = s.kind == PLANE_SHOT_EX && was.kind == s.kind && s.t > .1f && s.t > was.t && s.x - was.x < .01f;
        if (still && !(bitten_ & bit) && c_.ex_spark >= 0) add(a, c_.ex_spark, s.x + 73.6f, s.y, false);
        bitten_ = still ? bitten_ | bit : bitten_ & ~bit;
    }

    // trail_cr del iman y su explosion al pegar.
    void magnet(const isle2::Art &a, const PlaneShot &s, const PlaneShot &was)
    {
        if (was.kind != PLANE_SHOT_BOMB_EX) return;
        if (s.kind != was.kind || s.t < was.t)
        {
            if (std::abs(was.x) < 640 && std::abs(was.y - g_cam_y) < 360) add(a, c_.magnet_pop, was.x, was.y, false);
        }
        else if (int(s.t / .2f) != int(was.t / .2f))
        {
            const float rad = s.rot * .017453293f;
            add(a, c_.trail + std::min(5, int(random(0, 6))), s.x - 19.7f * std::cos(rad) + random(-14, 14),
                s.y - 19.7f * std::sin(rad) + random(-14, 14), false);
        }
    }
};

struct Plane
{
    const isle2::Art &a;
    const Assets &assets;
    const GameState &s;
    const PlaneView &v;
    const Clips &c;
    const Trail &trail;
#ifdef __PSP__
    // Hojas propias de cada jefe (pack_djimmi.py): las de Hilda no caben a la vez.
    BlimpAtlas main = {}, extra = {}, parry = {};
#else
    BlimpAtlas main = blimp_main_atlas(assets.blimp, a.r), extra = blimp_extra_atlas(assets.blimp_extra, a.r);
    BlimpAtlas parry = {assets.cuphead, CUPHEAD_ANIMS, CUPHEAD_FRAMES, 0}; // el remolino es del jugador a pie
#endif

    bool shrunk() const { return v.flags & PLANE_SHRUNK; }
    bool dies_small(const Vfx &fx) const
    {
        return fx.active && fx.kind == VFX_PEASHOT_DIE && fx.variant && c.small_death >= 0;
    }

    // Default: lo unico del avion que va detras de los enemigos.
    void small_shots() const
    {
        each_bullet(true);
        for (const Vfx &fx : s.vfx)
            if (dies_small(fx)) a.at(c.small_death + (fx.variant - 1), fx.x, fx.y, 1, fx.anim_time);
        for (const PlaneShot &p : v.shots)
        {
            if (p.kind != PLANE_SHOT_BOMB_EX) continue;
            a.at(c.magnet, p.x, p.y, 1, p.t, false, -p.rot);
            a.at(c.magnet_zap, p.x, p.y, 1, p.t, false, -p.rot);
        }
    }

    // Player
    void body() const
    {
        trail.draw(a, true);
        const Vfx *hit = parrying();
        if (hit) swirl(ANIM_PARRY_FX_B, *hit);
        if (v.flags & PLANE_DEAD)
            blimp_draw_chain(a.r, main, BL_BASE_PD + 1, BL_BASE_PD + 2, v.dead_t, v.x, v.y);
        else if (v.super_phase == 1)
            blimp_draw_anim(a.r, extra, BX_SUPER_INTRO, v.super_t, v.super_x, v.super_y);
        else if (!(v.flags & PLANE_HIDDEN))
            alive();
        if (hit) swirl(ANIM_PARRY_FX, *hit);
    }

    // Projectiles
    void shots() const
    {
        each_bullet(false);
        for (const PlaneShot &p : v.shots)
        {
            if (p.kind == PLANE_SHOT_EX)
            {
                blimp_draw_chain(a.r, extra, BX_EX_FIRE_INTRO, BX_EX_FIRE_LOOP, p.t, p.x, p.y);
                blimp_draw_chain(a.r, extra, BX_EX_INTRO, BX_EX_LOOP, p.t, p.x, p.y);
            }
            else if (p.kind == PLANE_SHOT_BOMB)
                a.at(c.bomb, p.x, p.y, 1, p.t);
            else if (p.kind == PLANE_SHOT_BOOM)
            {
                a.at(c.blast_dust, p.x, p.y, 1, p.t);
                a.at(c.blast, p.x, p.y, 1, p.t);
            }
        }
        for (const Vfx &fx : s.vfx)
            if (fx.active && fx.kind == VFX_PEASHOT_DIE && !dies_small(fx))
                blimp_draw_anim(a.r, main, BL_BASE_PW + 3, fx.anim_time, fx.x, fx.y);
    }

    // Effects: todo lo que estalla, tambien el jefe.
    void effects() const
    {
        trail.muzzles([&](float x, float y, float t) { blimp_draw_anim(a.r, main, BSZ_MUZZLE, t, v.x + x, v.y + y); });
        trail.draw(a, false);
        for (const Vfx &fx : s.vfx)
        {
            if (!fx.active || fx.kind != VFX_BOSS_EXPLO) continue;
            const SpriteAnimDef &clip = EXPLO_ANIMS[BOSS_EXPLO];
            const SpriteFrame &f = EXPLO_FRAMES[clip.start + pick_anim_frame(clip, fx.anim_time, false)];
            const SDL_Rect src{f.x, f.y, f.w, f.h};
            const SDL_FRect dst{to_screen_fx(fx.x) + f.ox, to_screen_fy(fx.y) + f.oy, float(f.w), float(f.h)};
            if (assets.explo[f.page].tex) SDL_RenderCopyF(a.r, assets.explo[f.page].tex, &src, &dst);
        }
        if (v.super_phase != 3) return;
        const float x = v.super_x - 7.1f, y = v.super_y + 33.8f;
        blimp_draw_anim(a.r, extra, BX_SUPER_EXPLODE, v.super_t, x, y);
        blimp_draw_anim(a.r, extra, BX_SUPER_BOOM, v.super_t, x, y, false, 0, 255, false,
                        v.super_boom > 0 ? v.super_boom : 1.f);
    }

private:
    void alive() const
    {
        // El parpadeo de invulnerabilidad: translucido cada dos cuadros de 24.
        const Uint8 alpha = v.flags & PLANE_INVULNERABLE && int(a.clock * 12) & 1 ? 90 : 255;
        const float scale = v.scale > .1f ? v.scale : 1.f;
        const int id = v.anim < 33 ? v.anim : 0;
        if (v.super_phase == 2 && extra.anims[BLX_BASE_C_BOMB + id].count)
        {
            blimp_draw_anim(a.r, extra, BLX_BASE_C_BOMB + id, v.anim_t, v.x, v.y, false, -v.rot, alpha, false, scale);
            return;
        }
        const int clip = shrunk() && main.anims[BL_BASE_PLS + id].count ? BL_BASE_PLS + id : BL_BASE_PL + id;
        blimp_draw_anim(a.r, main, clip, v.anim_t, v.x, v.y, false, -v.rot, alpha, false, scale);
    }

    void each_bullet(bool small) const
    {
        static const int VARIANT[3] = {7, 1, 2}; // animator_player_plane_weapon_peashot_basic: A, B, C
        for (int i = 0; i < MAX_BULLETS; ++i)
        {
            const Bullet &b = s.bullets[i];
            if (!b.active || bool(v.pea_shrunk >> i & 1u) != small) continue;
            const float t = a.clock + i * .04f;
            const int look = int(v.pea_var_lo >> i & 1u) | int(v.pea_var_hi >> i & 1u) << 1;
            if (small)
                blimp_draw_anim(a.r, extra, i & 1 ? BX_SHRUNK_B : BX_SHRUNK_A, t, b.x, b.y);
            else
                blimp_draw_anim(a.r, main, BL_BASE_PW + VARIANT[look % 3], t, b.x, b.y);
        }
    }

    const Vfx *parrying() const
    {
        for (const Vfx &fx : s.vfx)
            if (fx.active && fx.kind == VFX_PARRY) return &fx;
        return nullptr;
    }

    // Plane_Parry_Effect: el remolino va con el avion.
    void swirl(int clip, const Vfx &fx) const
    {
        if (!parry.anims) return; // el tutorial en PSP no lo carga
        const SpriteAnimDef &d = parry.anims[clip];
        const SpriteFrame &f = parry.frames[d.start + pick_anim_frame(d, fx.anim_time, false)];
        draw_sprite_frame(a.r, parry.pages, f, to_screen_fx(v.x), to_screen_fy(v.y), false, false);
    }
};
}
