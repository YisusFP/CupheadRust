// Hilda Berg: nubes/explosiones del dash, canoneros, proyectiles, estrellas, flechas de Sagitario, tornado y
// OVNIs de la luna. Sprites y offsets verificados contra trace_blimp_20261129_130144_av.jsonl (Steam).
#include "render_blimp_draw.h"

namespace
{
// Canonero B (animator_level_flying_blimp_enemyb): estados Idle, Attack, Turn, Explode. El core usa los
// indices del animator A (Idle, Turn, Attack, Explode) para los dos tipos.
int enemy_b_state(int a_state)
{
    static const int B_OF_A[4] = {0, 2, 1, 3};
    return (a_state >= 0 && a_state < 4) ? B_OF_A[a_state] : 4;
}

void draw_enemies(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpAtlas &extra, const BlimpView &v)
{
    for (int i = 0; i < BLIMP_MAX_ENEMIES; i++)
    {
        const BlimpObj &e = v.enemies[i];
        if (!(e.flag & 1))
            continue;
        // kind 0 = FlyingBlimp_EnemyA (sprites b_blimp_enemy_*), 1 = EnemyB (a_blimp_enemy_*, atlas extra).
        // Al morir (variant 4) el core pasa a Enemy_Explode (anim 3, enemy_explode / enemy_explode_2).
        const bool flip = (e.flag & 4) != 0;
        const bool hit = (e.flag & 8) != 0; // HitFlash: mat_boss_screen_40 el A y _50 el B
        if (e.kind == 1)
        {
            blimp_draw_anim(r, extra, BLX_BASE_BEB + enemy_b_state(e.anim), e.age, e.x, e.y, flip, 0.0, 255, hit ? 50 : 0);
            // hijo `spark` en (27.77, -27.76) que anima enemy_explode_2
            const float sx = flip ? -27.771866f : 27.771866f;
            blimp_draw_anim(r, extra, BLX_BASE_C_SPARK_B + enemy_b_state(e.anim), e.age, e.x + sx, e.y - 27.760075f, flip);
        }
        else
        {
            blimp_draw_anim(r, atlas, BL_BASE_BE + e.anim, e.age, e.x, e.y, flip, 0.0, 255, hit ? 40 : 0);
            blimp_draw_anim(r, extra, BLX_BASE_C_SPARK_A + e.anim, e.age, e.x, e.y, flip); // hijo `spark` en (0, 0)
        }
    }
}

// Los sprites de flecha miran a la izquierda (como en el arco): `dir_deg` es la direccion de vuelo.
double arrow_angle(float dir_deg)
{
#ifdef __PSP__
    return 180.f - dir_deg;
#else
    return 180.0 - (double)dir_deg;
#endif
}

void draw_shots(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpView &v)
{
    for (int i = 0; i < BLIMP_MAX_SHOTS; i++)
    {
        const BlimpObj &s = v.shots[i];
        if (!(s.flag & 2))
            continue;
        if (s.kind == 0)
        {
            if (s.flag & 1)
                blimp_draw_anim(r, atlas, BL_BASE_BP + (s.variant & 1), s.age, s.x, s.y, false, -(double)s.rot);
            else
                blimp_draw_anim(r, atlas, BL_BASE_BB + (s.variant % 3), s.age, s.x, s.y, false, -(double)s.rot);
        }
        else if (s.kind == 1) // "HA" (animator_level_flying_blimp_shoot): HA_Start (0.25 s) y luego HA en bucle
            blimp_draw_chain(r, atlas, BL_BASE_BS + 0, BL_BASE_BS + 1, s.age, s.x, s.y);
        else if (s.kind == 2)
            blimp_draw_anim(r, atlas, BL_BASE_BGJ + 0, s.age, s.x, s.y, false, -(double)s.rot);
        else // flecha grande de Sagitario (vuela hacia la izquierda)
            blimp_draw_anim(r, atlas, BL_BASE_BAR + 0, s.age, s.x, s.y, false, arrow_angle(s.rot));
    }
}

void draw_stars(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpView &v, float)
{
    for (int i = 0; i < BLIMP_MAX_STARS; i++)
    {
        const BlimpObj &s = v.stars[i];
        if (!(s.flag & 1))
            continue;
        int anim = BSZ_STAR_PINK;
        if (s.kind == 0)
            anim = BL_BASE_BSA + 0;
        else if (s.kind == 1)
            anim = BL_BASE_BSB + 0;
        else if (s.kind == 2)
            anim = BL_BASE_BSC + 0;
        // FlyingBlimpLevelStars.Start: la mitad sale con escala -1 (collider y sprite espejados).
        const bool flip = (s.flag & 2) != 0;
        blimp_draw_anim(r, atlas, anim, s.age, s.x, s.y, flip);
        // Hijo FlyingBlimp_StarFX / Star_Pink_FX: con escala -1 en x+70 sin espejar (-1 x -1); si no, en x-10
        // con escala (1, -1) (espejo vertical = horizontal + 180 grados).
        const int fx = s.kind == 3 ? BSZ_STAR_PINK_FX : BL_BASE_BFX + 0;
        if (flip)
            blimp_draw_anim(r, atlas, fx, s.age, s.x + 70.0f, s.y);
        else
            blimp_draw_anim(r, atlas, fx, s.age, s.x - 10.0f, s.y, true, 180.0);
    }
    // FlyingBlimp_Sagittarius_Arrow (estrellas teledirigidas, sprite sagg_star): prefab con escala -1 y
    // HomingProjectile gira el transform a la direccion de la velocidad (spriteRotation 0).
    for (int i = 0; i < BLIMP_MAX_ARROWS; i++)
    {
        const BlimpObj &a = v.arrows[i];
        if (!(a.flag & 1))
            continue;
        blimp_draw_anim(r, atlas, BL_BASE_BGS + 0, a.age, a.x, a.y, true, -(double)a.rot, 255, (a.flag & 2) ? 50 : 0);
    }
}
}

void draw_blimp_objects(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpAtlas &extra, const BlimpView &v,
                        float now)
{
    for (int i = 0; i < BLIMP_MAX_CLOUDS; i++)
    {
        const BlimpObj &c = v.clouds[i];
        if (c.age >= 0.6f)
            continue;
        if (c.kind == 1)
            blimp_draw_anim(r, atlas, BL_BASE_BDX + 0, c.age, c.x, c.y);
        else if (c.kind == 5) // destello al soltar la flecha de Sagitario (sagg_arrow_fx)
        {
            if (c.age < blimp_anim_len(atlas, BL_X_ARROW_FX))
                blimp_draw_anim(r, atlas, BL_X_ARROW_FX, c.age, c.x, c.y);
        }
        else
            blimp_draw_anim(r, atlas, BSZ_SMALL_CLOUD, c.age, c.x, c.y);
    }
    draw_enemies(r, atlas, extra, v);
    draw_shots(r, atlas, v);
    draw_stars(r, atlas, v, now);
    if (v.tornado_on)
        blimp_draw_chain(r, atlas, BL_BASE_BT + 0, BL_BASE_BT + 1, v.tornado_t, v.tornado_x, v.tornado_y);
}

// OVNIs (FlyingBlimpLevelUFO): capa Move siempre animada; el hijo Beam esta 360 px por debajo (igual que su
// collider, UFO_BEAM). ActivateBeam: StartBeam -> Warning (UFOWarningBeamDuration 0.3 s), Continue ->
// Beam_Start + Beam (beamDuration 0.5 s) y End -> Beam_End (0.333 s).
void draw_blimp_ufos(SDL_Renderer *r, const BlimpAtlas &atlas, const BlimpView &v, float beam_dur)
{
    for (int i = 0; i < BLIMP_MAX_UFO; i++)
    {
        const BlimpObj &u = v.ufos[i];
        if (!(u.flag & 1))
            continue;
        const bool a = (u.kind == 0);
        blimp_draw_anim(r, atlas, (a ? BL_BASE_BUA_L1 : BL_BASE_BUB_L1) + 0, u.rot, u.x, u.y);
        const int base = a ? BL_BASE_BUA : BL_BASE_BUB;
        const float by = u.y - 360.0f;
        if (u.flag & 4)
        {
            // beam_end: el core da los cuadros de 60 Hz desde End (el collider solo dura 0.0833 s).
            blimp_draw_anim(r, atlas, base + (a ? 4 : 3), u.anim / 60.0f, u.x, by);
        }
        else if (u.age > 0.0f)
        {
            // age = tiempo que le queda al aviso + rayo (0.3 + beam_dur)
            const float elapsed = (0.3f + beam_dur) - u.age;
            const int warn = base + (a ? 1 : 4);
            const int start = base + (a ? 2 : 1);
            const int loop = base + (a ? 3 : 2);
            if (elapsed < 0.3f)
                blimp_draw_anim(r, atlas, warn, elapsed, u.x, by);
            else
                blimp_draw_chain(r, atlas, start, loop, elapsed - 0.3f, u.x, by);
        }
    }
}
