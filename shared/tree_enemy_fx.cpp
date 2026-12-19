// Estado solo visual de Treetop Trouble, avanzado una vez por tick (tree_enemies_tick desde main.cpp). La logica (y el
// estado del Animator que importa al juego) vive en core/src/levels/tree; aqui va lo que en Unity no cambia nada:
// - HitFlash.flash_cr: al bajar la vida, 0.0416 s encendido / 0.0832 s apagado mientras queden 0.1 s.
// - Animator de los mosquitos (Pick_Type -> <Tipo>_Idle; Struggling: _Trans -> _Struggle -> _Trans -> _Idle; Death) y
//   la capa FX del Woodpecker (isAttacking).
// - Efectos (Effect.Create con UnityEngine.Random): PlatformingLevelGenericExplosion (SmallExplosion: 0.3/0.3/0.3 de
//   solo rayo / solo estrellas / ambos), Logstacker_Explode_FX y SpriteDeathParts de TreePlatformingLevelLog.KillLog,
//   Log_Puff del disparo del tronco, estela Cigar_Bullet_FX del proyectil de la libelula (cada 0.16-0.2 s), las
//   explosiones de LevelBossDeathExploder de la libelula y el Counter de las mariposas (cambio de P1..P4).
// - Sonidos (AudioManager.Play / PlayLoop) que el core no marca: se deducen de la vista (TREE_SFX_* de tree_sfx_table.h).
#include "tree_enemy_fx.h"
#include "tree_enemy_fx_parts.h"
#include "render.h"
#include "tree_enemy_atlas.h"
#include "tree_sfx_table.h"
#include <cmath>
#include <cstdlib>

TreeObjFx g_tree_obj[TREE_OBJ_FX];
TreeFx g_tree_fx[TREE_FX_MAX];
TreeCoinFx g_tree_coin[TREE_COINS];
using namespace tree_fx;


#ifdef CUPHEAD_PSP_OPT
// Live runs tick and draw on the same thread. Invalidate on every retry.
TreeEnemyView liveTreeEnemies;
const GameState* liveTreeOwner;
#endif
void tree_enemies_reset()
{
#ifdef CUPHEAD_PSP_OPT
    liveTreeOwner=nullptr;
#endif
    for (TreeObjFx &o : g_tree_obj)
        o.seen = false;
    for (TreeFx &f : g_tree_fx)
        f.on = false;
    for (TreeCoinFx &c : g_tree_coin)
        c = {};
}

uint32_t tree_enemies_tick(const GameState &state, uint32_t *loops)
{
#ifdef CUPHEAD_PSP_OPT
    auto& v=liveTreeEnemies;
    liveTreeOwner=nullptr;
#else
    static TreeEnemyView v;
#endif
    TreeView tv;
    *loops = 0;
    if (!tree_enemy_view(&state, &v) || !tree_view(&state, &tv))
        return 0;
#ifdef CUPHEAD_PSP_OPT
    liveTreeOwner=&state;
#endif
    tv.cam_x += state.shake_x;
    tv.cam_y += state.shake_y;
    uint32_t sfx = 0;
    if (v.sfx & TREE_SFX_BIT_WOODPECKER_ATTACK)
        sfx |= 1u << TREE_SFX_WOODPECKER_ATTACK;
    if (v.sfx & TREE_SFX_BIT_BEETLE_DEATH)
        sfx |= 1u << TREE_SFX_BEETLE_DEATH;
    // TreePlatformingLevelAudioArea: amb_treecave activo solo dentro del area del tronco hueco (StartPoint 401 .. EndPoint 11585)
    if (state.x > 401.0f && state.x < 11585.0f)
        *loops |= 1u << TREE_SFX_AMB_TREECAVE;
    bool present[TREE_OBJ_FX] = {};
    for (uint32_t i = 0; i < v.count; ++i)
    {
        const ForestEnemySprite &it = v.items[i];
        const int idx = tree_obj_index(it.id);
        TreeObjFx &o = g_tree_obj[idx];
        present[idx] = true;
        const bool fresh = !o.seen;
        if (fresh)
            init_obj(o, it);
        const bool on_cam = cam_contains(tv, it.x, it.y, 100.0f, 100.0f);
        step_flash(o, it.hp);
        switch (it.kind)
        {
        case TREE_EK_WOODPECKER:
            if ((it.anim & TREE_WP_ATTACKING) && !(o.anim & TREE_WP_ATTACKING))
                o.t = 0.0f;
            o.t += DT;
            break;
        case TREE_EK_BEETLE:
            if (on_cam)
                *loops |= 1u << TREE_SFX_BEETLE_IDLE; // onCamera: PlayLoop("level_platform_beetle_idle_loop")
            break;
        case TREE_EK_LADYBUG:
        {
            o.t += DT;
            const int ty = it.anim & 15;
            if (ty >= 2 && (it.anim & TREE_LB_GROUNDED) && !(o.anim & TREE_LB_GROUNDED) && !fresh)
                sfx |= 1u << TREE_SFX_LADYBUG_BOUNCE; // y_cr: Jump() al tocar suelo
            static const int LOOP[5] = {TREE_SFX_LADYBUG_GROUND_FAST, TREE_SFX_LADYBUG_GROUND_SLOW, TREE_SFX_LADYBUG_BOUNCE_FAST,
                                        TREE_SFX_LADYBUG_BOUNCE_SLOW, TREE_SFX_LADYBUG_GROUND_SLOW};
            if (ty < 5 && on_cam)
                *loops |= 1u << LOOP[ty];
            break;
        }
        case TREE_EK_MOSQUITO:
            step_mosquito(o, it.anim, sfx);
            if ((it.anim & TREE_MQ_DYING) && !(o.anim & TREE_MQ_DYING) && !fresh)
            {
                sfx |= 1u << TREE_SFX_MOSQ_DEATH;
                explode(false, it.x, it.y, 0.85f); // KillPlatform: explosion.Create(position, 0.85)
            }
            if (on_cam && !(it.anim & TREE_MQ_DYING))
                *loops |= 1u << ((it.anim & TREE_MQ_STRUGGLING) ? TREE_SFX_MOSQ_STRUGGLE : TREE_SFX_MOSQ_LOOP);
            break;
        case TREE_EK_DRAGONFLY:
        {
            const int st = it.anim, pst = o.anim;
            if (!fresh && st != pst)
            {
                if (st == TEN_DRAGONFLY_WARNING_START - TEN_DRAGONFLY_BASE)
                    sfx |= 1u << TREE_SFX_DF_WARNING;
                else if (st == TEN_DRAGONFLY_ATTACK_START - TEN_DRAGONFLY_BASE)
                    sfx |= 1u << TREE_SFX_DF_ATTACK;
                else if (st == TEN_DRAGONFLY_DEATH - TEN_DRAGONFLY_BASE)
                {
                    sfx |= 1u << TREE_SFX_DF_DEATH;
                    o.t = 0.0f;
                }
            }
            // LevelBossDeathExploder: una explosion cada STEADY_DELAY (0.3 s) en un punto del circulo de radio 100
            if (st == TEN_DRAGONFLY_DEATH - TEN_DRAGONFLY_BASE)
            {
                o.t -= DT;
                if (o.t <= 0.0f)
                {
                    o.t = 0.3f;
                    const float a = frand(0.0f, 6.2831853f), d = 200.0f * frand(0.0f, 1.0f);
                    explode(true, it.cx + d * std::cos(a), it.cy + d * std::sin(a));
                }
            }
            break;
        }
        case TREE_EK_LOG:
        {
            const int type = (it.anim >> 4) & 7, st = it.anim & 15;
            if (!fresh && log_attack_state(type, st) && !log_attack_state(type, o.anim & 15))
                sfx |= 1u << TREE_SFX_LOG_ATTACK;
            break;
        }
        case TREE_EK_LOG_SHOT:
            if (fresh)
            {
                // Shoot(): projectilePuff.Create(root) con flipY = facingRight (el proyectil sale hacia la derecha)
                TreeFx *f = spawn_fx(TEN_LOG_PUFF_BASE, it.x, it.y, false, false, false);
                if (f && it.sx < 0.0f)
                    f->sy = -1.0f;
            }
            break;
        case TREE_EK_DF_SHOT:
            // bullet_trail_cr: Cigar_Bullet_FX con sortingOrder -1 cada Random(0.16, 0.2) s
            o.t -= DT;
            if (o.t <= 0.0f)
            {
                o.t = frand(0.16f, 0.2f);
                if (TreeFx *f = spawn_fx(TEN_DF_SHOT_FX_BASE, it.x, it.y, false, false, false))
                    f->order = -1;
            }
            break;
        case TREE_EK_BUTTERFLY:
        {
            // Counter (t = 0.25 de cada vuelta): tras maxCounter vueltas cambia a otro P al azar
            const float len = TREE_EN_CLIPS[TEN_BUTTERFLY_P1].len;
            const float a = std::fmod(o.t, len), b = a + DT;
            o.t += DT;
            if (a < 0.25f && b >= 0.25f && o.loops++ >= o.max_loops)
            {
                o.var = 1 + std::rand() % 4;
                o.max_loops = 4 + std::rand() % 2;
                o.loops = 0;
                o.t = 0.0f;
            }
            break;
        }
        default:
            break;
        }
        o.hp = it.hp;
        o.x = it.x;
        o.y = it.y;
        o.cx = it.cx;
        o.cy = it.cy;
        o.sx = it.sx;
        o.anim = it.anim;
    }
    for (int idx = 0; idx < TREE_OBJ_FX; ++idx)
    {
        TreeObjFx &o = g_tree_obj[idx];
        if (!o.seen || present[idx])
            continue;
        const int kind = idx / 64;
        const bool on_cam = cam_contains(tv, o.x, o.y, DEATH_PAD, DEATH_PAD);
        if (kind == TREE_EK_LADYBUG && on_cam && !(state.level_won))
        {
            // Die(): explosion (SmallExplosion) y "level_platform_ladybug_death"; las que salen de pantalla no
            sfx |= 1u << TREE_SFX_LADYBUG_DEATH;
            explode(false, o.cx, o.cy);
        }
        else if (kind == TREE_EK_BEETLE && on_cam)
            explode(false, o.x, o.y); // Die(): explosion.Create(position)
        else if (kind == TREE_EK_LOG)
        {
            // KillLog: piezas, Logstacker_Explode_FX en el centro del collider y "level_platform_logface_death"
            sfx |= 1u << TREE_SFX_LOG_DEATH;
            spawn_pieces((o.anim >> 4) & 7, o.x, o.y);
            if (on_cam && ((o.anim >> 4) & 7) != 4)
                spawn_fx(TEN_LOG_EXPLODE_BASE, o.cx, o.cy, false, false, false);
        }
        o.seen = false;
    }
    const float bottom = tv.cam_y - ORTHO - 600.0f;
    for (TreeFx &f : g_tree_fx)
    {
        if (!f.on)
            continue;
        f.t += DT;
        if (f.part)
        {
            // SpriteDeathParts.Step(Time.fixedDeltaTime)
            f.x += f.vx * DT;
            f.y += (f.vy + f.acc_g) * DT;
            f.acc_g += -100.0f;
            if (f.y < bottom)
                f.on = false;
        }
        else if (f.t >= TREE_EN_CLIPS[f.clip].end)
            f.on = false;
    }
    // LevelCoin.Collect: "level_coin_pickup", SetTrigger("OnDeath"), escala * 1.2 y flipX/flipY al azar
    for (int i = 0; i < TREE_COINS; ++i)
    {
        TreeCoinFx &c = g_tree_coin[i];
        if (tv.coin_events & (1u << i))
        {
            c = {true, 0.0f, rsign(), rsign()};
            sfx |= 1u << TREE_SFX_COIN_PICKUP;
        }
        else if (c.dying)
            c.t += DT;
    }
    return sfx;
}
