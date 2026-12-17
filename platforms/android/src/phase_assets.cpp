// Carga y descarga por fase en QOI para Hilda Berg (blimp_atlas) y Cagney Carnation (flower_atlas).
// Mismo esquema que devil_assets.cpp: grupo necesario sincrono, grupo proximo en hilo secundario (LOOKAHEAD = 2),
// y liberacion inmediata de grupos que ya no aparecen en pantalla.
#include "assets.h"
#include "qoi_streamer.h"

namespace
{
QoiStream g_ps(24, true);
QoiGroupAtlas g_blimp, g_flower;

// Como qoi_step_atlas, y si el hilo esta libre empieza el primer grupo esperado que falte.
void step_group_atlas(SDL_Renderer *r, QoiGroupAtlas &a, const bool *need, const bool *want)
{
    qoi_step_atlas(g_ps, r, a, need, want);
    if (g_ps.group < 0)
        qoi_start_wanted(g_ps, a, want);
}

void mark_blimp(bool *set, int aid)
{
    if (aid >= 0 && aid < g_blimp.anim_count)
        set[g_blimp.anim_group[aid]] = true;
}

void mark_flower(bool *set, int aid)
{
    if (aid >= 0 && aid < g_flower.anim_count)
        set[g_flower.anim_group[aid]] = true;
}

bool any_flower_alive(const FlowerObj *arr, int n)
{
    for (int i = 0; i < n; i++)
        if (arr[i].alive)
            return true;
    return false;
}
} // namespace

void blimp_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_blimp)
        qoi_stream_stop(g_ps);
    g_blimp = {as.blimp, BLIMP_ATLAS_PAGES, BLIMP_GROUP_COUNT_N, BLIMP_GROUP_FIRST, BLIMP_GROUP_COUNT,
               BLIMP_ANIM_GROUP, BLIMP_ANIM_COUNT, "assets/blimp_atlas_%d.qoi", {}};
    for (int i = 0; i < BLIMP_ATLAS_PAGES; i++)
        free_sprite(as.blimp[i]);
}

void blimp_assets_initial(SDL_Renderer *r, Assets &as)
{
    blimp_assets_reset(as);
    // 0 = common, 1 = lady (constelaciones y luna llegan por streaming segun HP)
    qoi_load_group_sync(g_ps, r, g_blimp, 0);
    qoi_load_group_sync(g_ps, r, g_blimp, 1);
}

void blimp_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    if (state.level_id != LEVEL_BLIMP)
        return;
    g_blimp.pages = as.blimp;
    BlimpView v;
    if (!blimp_view(&state, &v))
        return;

    bool need[8] = {}, want[8] = {};
    need[0] = true; // common: avion, balas, canoneros, fondo diurno
    if (v.lady_state != 10)
    {
        need[1] = true; // lady
        mark_blimp(need, BL_BASE_BL + v.lady_anim);
        mark_blimp(need, BL_BASE_BL_L2 + v.l2);
        mark_blimp(need, BL_BASE_BL_L3 + v.l3);
        mark_blimp(need, BL_BASE_BC + v.cst);
    }
    if (v.gemini_on)
        need[3] = true;
    for (int i = 0; i < BLIMP_MAX_SHOTS; i++)
    {
        const BlimpObj &s = v.shots[i];
        if (s.flag & 2)
        {
            if (s.kind == 2) need[3] = true; // gemini projectile
            if (s.kind == 3) need[4] = true; // sagittarius arrow
        }
    }
    for (int i = 0; i < BLIMP_MAX_ARROWS; i++)
        if (v.arrows[i].flag & 1)
            need[4] = true;
    if (v.moon_started || v.night_t > 0.0f)
        need[5] = true;
    for (int i = 0; i < BLIMP_MAX_STARS; i++)
        if (v.stars[i].flag & 1)
            need[5] = true;
    for (int i = 0; i < BLIMP_MAX_UFO; i++)
        if (v.ufos[i].flag & 1)
            need[5] = true;

    const float hp_pct = (v.max_hp > 0.0f) ? (v.hp / v.max_hp) : 1.0f;
    if (!v.moon_started)
    {
        if (hp_pct > 0.74f)
            want[2] = true; // taurus
        else if (hp_pct > 0.44f)
        {
            want[3] = true; // gemini
            want[4] = true; // sagittarius
        }
    }
    if (hp_pct <= 0.48f || v.moon_started)
        want[5] = true; // moon + night bg

    step_group_atlas(r, g_blimp, need, want);
    qoi_stream_pump(g_ps, r);
}

void flower_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_flower)
        qoi_stream_stop(g_ps);
    g_flower = {as.flower, FLOWER_ATLAS_PAGES, FLOWER_GROUP_COUNT_N, FLOWER_GROUP_FIRST, FLOWER_GROUP_COUNT,
                FLOWER_ANIM_GROUP, FLOWER_ANIM_COUNT, "assets/flower_atlas_%d.qoi", {}};
    for (int i = 0; i < FLOWER_ATLAS_PAGES; i++)
        free_sprite(as.flower[i]);
}

void flower_assets_initial(SDL_Renderer *r, Assets &as)
{
    flower_assets_reset(as);
    // 0 = common, 1 = phase1 (phase2 llega por streaming antes de la transicion)
    qoi_load_group_sync(g_ps, r, g_flower, 0);
    qoi_load_group_sync(g_ps, r, g_flower, 1);
}

void flower_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    if (state.level_id != LEVEL_FLOWER)
        return;
    g_flower.pages = as.flower;
    FlowerView v;
    if (!flower_view(&state, &v))
        return;

    bool need[8] = {}, want[8] = {};
    need[0] = true; // common: fondo, plataformas, idle, blink
    mark_flower(need, FL_BASE_MAN + v.man_state);
    if (v.vine_state != 0)
        mark_flower(need, FL_BASE_MAN_L1 + v.vine_state);
    if (v.twinkle_state != 0)
        mark_flower(need, FL_BASE_MAN_L2 + v.twinkle_state);

    if (!v.phase2 || v.mini_alive ||
        any_flower_alive(v.seeds, FLOWER_MAX_SEEDS) ||
        any_flower_alive(v.booms, FLOWER_MAX_BOOMS) ||
        any_flower_alive(v.buls, FLOWER_MAX_BULS) ||
        any_flower_alive(v.clouds, FLOWER_MAX_CLOUDS) ||
        any_flower_alive(v.mbuls, FLOWER_MAX_MBULS) ||
        any_flower_alive(v.venus, FLOWER_MAX_VENUS) ||
        any_flower_alive(v.chomps, FLOWER_MAX_CHOMPS) ||
        any_flower_alive(v.hands, FLOWER_MAX_HANDS) ||
        any_flower_alive(v.sprouts, FLOWER_MAX_SPROUTS))
    {
        need[1] = true;
    }

    if (v.phase2 || any_flower_alive(v.pollen, FLOWER_MAX_POLLEN))
        need[2] = true;

    const float hp_pct = (state.enemy.max_hp > 0.0f) ? (state.enemy.hp / state.enemy.max_hp) : 1.0f;
    if (hp_pct <= 0.48f || v.phase2)
        want[2] = true;

    step_group_atlas(r, g_flower, need, want);
    qoi_stream_pump(g_ps, r);
}
