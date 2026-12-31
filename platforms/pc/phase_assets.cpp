// Carga y descarga por fase en QOI para Hilda Berg (blimp_atlas), Cagney Carnation (flower_atlas), Djimmi (djimmi_atlas),
// Rumor Honeybottoms (bee_atlas), Werner Werman (mouse_atlas), Dr. Kahl's Robot (robot_atlas), Funfair Fever
// (circus_atlas), Rugged Ridge (mountain_atlas) y Perilous Piers (harbour_atlas, por tramos del nivel).
// Mismo esquema que devil_assets.cpp: grupo necesario sincrono, grupo proximo en hilo secundario (LOOKAHEAD = 2),
// y liberacion inmediata de grupos que ya no aparecen en pantalla.
#include "assets.h"
#include "bee_atlas.h"
#include "bee_bg_atlas.h"
#include "circus_atlas.h"
#include "mountain_atlas.h"
#include "pirate_art.h"
#include "train_art.h"
#include "djimmi_atlas.h"
#include "harbour_atlas.h"
#include "jpeg_loop.h"
#include "sally_atlas.h"
#include "sally_bg_atlas.h"
#include "shmup_tut_atlas.h"
#include "mouse_atlas.h"
#include "mouse_bg_atlas.h"
#include "qoi_streamer.h"
#include "robot_atlas.h"
#include "robot_bg_atlas.h"
#include <algorithm>

namespace
{
QoiStream g_ps(24, true);
QoiGroupAtlas g_blimp, g_flower, g_djimmi, g_bee, g_bee_bg, g_pirate, g_pirate_bg, g_mouse, g_mouse_bg, g_robot, g_robot_bg, g_sally, g_sally_bg, g_train, g_train_bg, g_circus, g_mountain, g_harbour;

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
    // El ultimo grupo es el arte agregado (tools/add_isle1_art.py): siempre residente.
    qoi_load_group_sync(g_ps, r, g_blimp, 0);
    qoi_load_group_sync(g_ps, r, g_blimp, 1);
    qoi_load_group_sync(g_ps, r, g_blimp, BLIMP_GROUP_COUNT_N - 1);
}

void blimp_assets_plane(SDL_Renderer *r, Assets &as)
{
    blimp_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_blimp, 0);
}

// El plano del tutorial de avion se ve de uno en uno, tambien mientras se desenrolla.
void shmup_tutorial_paper_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    static bool missing = false;
    ShmupTutView v;
    if (missing || !shmup_tutorial_view(&state, &v))
        return;
    if (!as.isle2_loop.tex)
        missing = !jpeg_loop_open(r, "assets/shmup_tut_paper.jpgs", STUT_PAPER[v.paper], as.isle2_loop);
    jpeg_loop_step(r, STUT_PAPER[v.paper], STUT_PAPER[v.paper_next], as.isle2_loop);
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
    need[0] = need[BLIMP_GROUP_COUNT_N - 1] = true; // common: avion, balas, canoneros, fondo diurno; y lo agregado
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
    qoi_load_group_sync(g_ps, r, g_flower, FLOWER_GROUP_COUNT_N - 1); // petalos de tools/add_isle1_art.py: residentes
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
    need[0] = need[FLOWER_GROUP_COUNT_N - 1] = true; // common: fondo, plataformas, idle, blink; y lo agregado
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

namespace
{
// El desierto corre al reves (`speed = -1` en su Animator) y no se para con la pelea. Trae pintadas las sombras del
// ciclo de 12 s, asi que lleva el mismo reloj que BackgroundShade: 0.667 s mas que el del nivel.
int dunes_frame(const GameState *s, int ahead)
{
    const float now = .667f + (s ? s->world_time : 0);
    const int n = std::max(1, jpeg_loop_frames());
    return n - 1 - (int(now * 24) + ahead) % n;
}

// Grupo del atlas de cada proyectil, para no soltarlo mientras quede alguno en pantalla.
int djimmi_piece_group(const DjimmiPiece &p)
{
    using namespace djimmi_art;
    switch (p.kind)
    {
    case DJIMMI_EYE: case DJIMMI_MUMMY: case DJIMMI_MUMMY_POP: return Coffin;
    case DJIMMI_GHOST: case DJIMMI_STREAM: case DJIMMI_STREAM_TAIL: case DJIMMI_CHILD: return Puppet;
    case DJIMMI_TINY_SHOT: return Tiny;
    case DJIMMI_RING: return Giant;
    case DJIMMI_HEAD_POP: return Pillars;
    default: return Chest;
    }
}
}

void djimmi_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_djimmi)
        qoi_stream_stop(g_ps);
    g_djimmi = {as.isle2, djimmi_art::pages, djimmi_art::GROUPS, djimmi_art::group_first, djimmi_art::group_count,
                djimmi_art::clip_group, int(sizeof(djimmi_art::clip_group)), "assets/djimmi_atlas_%d.qoi", {}};
    for (int i = 0; i < djimmi_art::pages; i++)
        free_sprite(as.isle2[i]);
}

void djimmi_assets_initial(SDL_Renderer *r, Assets &as)
{
    djimmi_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_djimmi, djimmi_art::Common);
    qoi_load_group_sync(g_ps, r, g_djimmi, djimmi_art::Chest);
    if (!as.isle2_loop.tex)
        jpeg_loop_open(r, "assets/djimmi_dunes.jpgs", dunes_frame(nullptr, 0), as.isle2_loop);
}

void djimmi_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace djimmi_art;
    DjimmiView v;
    if (state.level_id != LEVEL_DJIMMI || !djimmi_view(&state, &v))
        return;
    g_djimmi.pages = as.isle2;
    jpeg_loop_step(r, dunes_frame(&state, 0), dunes_frame(&state, 1), as.isle2_loop);

    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Common] = true;
    for (int i = 0; i < v.n_pieces; ++i)
        need[djimmi_piece_group(v.pieces[i])] = true;
    for (const DjimmiColumn &c : v.columns)
        if (c.on) need[Pillars] = true;
    if (v.tomb) need[Coffin] = true;
    if (v.hat_on) need[Puppet] = true;
    if (v.tiny_on) need[Tiny] = true;
    if (v.orbit_t >= 0) need[Giant] = true;
    if (v.clip >= DJIMMI_GIANT_IN) need[Giant] = true;
    else if (v.clip >= DJIMMI_HAND_PUPPET) need[Tiny] = true;
    else if (v.clip >= DJIMMI_HEAD_TURN) need[Puppet] = true;
    else if (v.clip) need[Chest] = true;

    // Lo siguiente se empieza a cargar cuando la vida se acerca a su umbral, o en cuanto la fase ya no tiene vuelta.
    const float left = v.max_hp > 0 ? v.hp / v.max_hp : 1;
    want[Chest] = v.stage <= DJIMMI_TREASURE_EXIT;
    want[Pillars] = v.stage <= DJIMMI_PILLARS && left < v.thresholds[0] + .07f;
    want[Coffin] = v.stage >= DJIMMI_PILLARS && v.stage <= DJIMMI_COFFIN_EXIT;
    want[Puppet] = v.stage >= DJIMMI_COFFIN && v.stage <= DJIMMI_MARIONETTE;
    // la ruta secreta se decide al acabar la hipnosis: hasta entonces hay que tener lista su mano
    want[Tiny] = v.stage == DJIMMI_TO_PUPPET || (v.stage == DJIMMI_MORPH && (v.skipped || v.stage_t < 1.1f));
    want[Giant] = (v.stage == DJIMMI_MARIONETTE && left < v.thresholds[2] + .12f) || v.stage == DJIMMI_PUPPET_LEAVE ||
                  v.stage == DJIMMI_GIANT_INTRO || (v.stage == DJIMMI_MORPH && v.skipped);
    if (v.thresholds[2] <= 0) want[Giant] = false; // en Simple no hay gigante

    step_group_atlas(r, g_djimmi, need, want);
    qoi_stream_pump(g_ps, r);
}

void robot_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_robot)
        qoi_stream_stop(g_ps);
    g_robot = {as.isle2, robot_art::pages, robot_art::GROUPS, robot_art::group_first, robot_art::group_count,
               robot_art::clip_group, int(sizeof(robot_art::clip_group)), "assets/robot_atlas_%d.qoi", {}};
    g_robot_bg = {as.isle2_bg, robot_bg::pages, robot_bg::GROUPS, robot_bg::group_first, robot_bg::group_count,
                  robot_bg::clip_group, int(sizeof(robot_bg::clip_group)), "assets/robot_bg_atlas_%d.qoi", {}};
}

void robot_assets_initial(SDL_Renderer *r, Assets &as)
{
    robot_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_robot_bg, robot_bg::Scenery);
    qoi_load_group_sync(g_ps, r, g_robot, robot_art::Always);
    qoi_load_group_sync(g_ps, r, g_robot, robot_art::GiantSet);
}

void robot_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace robot_art;
    RobotView v;
    if (state.level_id != LEVEL_ROBOT || !robot_view(&state, &v))
        return;
    g_robot.pages = as.isle2;

    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Always] = true;
    // los brazos, los orbes y las balas viven en el grupo del gigante y pueden sobrevivirle
    need[GiantSet] = v.stage <= ROBOT_FALLING || v.arms || (v.stage == ROBOT_INVENTOR && v.heli_on == 2 && v.inventor_step < 2);
    for (int i = 0; i < v.n_pieces; ++i)
        need[GiantSet] |= v.pieces[i].kind <= ROBOT_TWISTY_SHOT || v.pieces[i].kind == ROBOT_ORB;
    need[HeliSet] = v.stage == ROBOT_HELI || (v.stage == ROBOT_INVENTOR && v.inventor_step < 2);
    need[InventorSet] = v.stage == ROBOT_INVENTOR;
    want[HeliSet] = v.stage == ROBOT_FALLING;
    want[InventorSet] = v.stage == ROBOT_HELI;

    step_group_atlas(r, g_robot, need, want);
    qoi_stream_pump(g_ps, r);
}

void bee_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_bee)
        qoi_stream_stop(g_ps);
    g_bee = {as.isle2, bee_art::pages, bee_art::GROUPS, bee_art::group_first, bee_art::group_count,
             bee_art::clip_group, int(sizeof(bee_art::clip_group)), "assets/bee_atlas_%d.qoi", {}};
    g_bee_bg = {as.isle2_bg, bee_bg::pages, bee_bg::GROUPS, bee_bg::group_first, bee_bg::group_count,
                bee_bg::clip_group, int(sizeof(bee_bg::clip_group)), "assets/bee_bg_atlas_%d.qoi", {}};
}

void bee_assets_initial(SDL_Renderer *r, Assets &as)
{
    bee_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_bee_bg, bee_bg::Scenery);
    qoi_load_group_sync(g_ps, r, g_bee, bee_art::Always);
    qoi_load_group_sync(g_ps, r, g_bee, bee_art::GuardSet);
}

void bee_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace bee_art;
    BeeView v;
    if (state.level_id != LEVEL_BEE || !bee_view(&state, &v))
        return;
    g_bee.pages = as.isle2;

    // `queen::Act`: 1..10 son los hechizos y la cadena, 11 la transformacion
    const bool casting = v.queen_act >= 1 && v.queen_act <= 10, morph = v.queen_act == 11;
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Always] = true;
    need[GuardSet] = v.phase == 0 || v.guard_step < 6 || state.intro_state != INTRO_STATE_FIGHT;
    need[QueenSet] = casting || morph;
    need[MorphSet] = morph;
    need[PlaneSet] = v.plane_flight != 0;
    for (int i = 0; i < v.n_pieces; ++i)
    {
        const uint8_t kind = v.pieces[i].kind;
        if (kind <= BEE_BRIEFCASE) need[GuardSet] = true;
        else if (kind <= BEE_SPIT) need[QueenSet] = true;
        else need[PlaneSet] = true;
    }

    // lo siguiente se va leyendo en segundo plano; Simple no llega al avion
    const bool airplane = state.difficulty != 0;
    want[QueenSet] = !v.plane_flight;
    want[MorphSet] = airplane && !v.plane_flight && v.phase >= 1;
    want[PlaneSet] = airplane && morph;

    step_group_atlas(r, g_bee, need, want);
    qoi_stream_pump(g_ps, r);
}

void sally_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_sally || g_ps.atlas == &g_sally_bg)
        qoi_stream_stop(g_ps);
    g_sally = {as.isle2, sally_art::pages, sally_art::GROUPS, sally_art::group_first, sally_art::group_count,
               sally_art::clip_group, int(sizeof(sally_art::clip_group)), "assets/sally_atlas_%d.qoi", {}};
    g_sally_bg = {as.isle2_bg, sally_bg::pages, sally_bg::GROUPS, sally_bg::group_first, sally_bg::group_count,
                  sally_bg::clip_group, int(sizeof(sally_bg::clip_group)), "assets/sally_bg_atlas_%d.qoi", {}};
}

void sally_assets_initial(SDL_Renderer *r, Assets &as)
{
    sally_assets_reset(as);
    for (int group : {int(sally_bg::Frame), int(sally_bg::Curtain), int(sally_bg::Church), int(sally_bg::Props)})
        qoi_load_group_sync(g_ps, r, g_sally_bg, group);
    qoi_load_group_sync(g_ps, r, g_sally, sally_art::Common);
    qoi_load_group_sync(g_ps, r, g_sally, sally_art::Church);
}

void sally_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    SallyView v;
    if (state.level_id != LEVEL_SALLY || !sally_view(&state, &v))
        return;
    g_sally.pages = as.isle2;
    g_sally_bg.pages = as.isle2_bg;

    bool need_art[sally_art::GROUPS] = {}, want_art[sally_art::GROUPS] = {};
    bool need_bg[sally_bg::GROUPS] = {}, want_bg[sally_bg::GROUPS] = {};
    const int home_art = sally_art::House, home_bg = v.secret ? sally_bg::Nunnery : sally_bg::House;
    need_art[sally_art::Common] = true;
    need_bg[sally_bg::Frame] = need_bg[sally_bg::Curtain] = need_bg[sally_bg::Props] = true;
    if (v.stage == 0)
    {
        need_art[sally_art::Church] = need_bg[sally_bg::Church] = true;
        // la ruta (casa o convento) no se sabe hasta que cae o no el candelabro
        want_art[home_art] = true;
        want_bg[home_bg] = v.secret || v.hp < v.max_hp * .85f;
    }
    else if (v.stage == 1)
    {
        const bool leaving = !v.moved || v.curtain > 0.f;
        need_art[sally_art::Church] = need_bg[sally_bg::Church] = leaving;
        need_art[home_art] = need_bg[home_bg] = true;
        want_art[sally_art::Angel] = true;
        want_bg[sally_bg::Purgatory] = v.curtain <= 0.f;
    }
    else
    {
        need_art[sally_art::Angel] = true;
        need_art[home_art] = need_bg[home_bg] = v.stage == 2 && v.stage_t < 4.6f;
        need_bg[sally_bg::Purgatory] = v.stage == 2 || v.stage_t < 2.6f;
        need_bg[sally_bg::Finale] = need_art[sally_art::Bows] = v.stage == 3;
        want_bg[sally_bg::Finale] = want_art[sally_art::Bows] = v.stage == 2;
    }
    step_group_atlas(r, g_sally_bg, need_bg, want_bg);
    step_group_atlas(r, g_sally, need_art, want_art);
}

void train_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_train)
        qoi_stream_stop(g_ps);
    g_train = {as.isle2, train_art::pages, train_art::GROUPS, train_art::group_first, train_art::group_count,
               train_art::clip_group, int(sizeof(train_art::clip_group)), "assets/train_atlas_%d.qoi", {}};
    g_train_bg = {as.isle2_bg, train_bg::pages, train_bg::GROUPS, train_bg::group_first, train_bg::group_count,
                  train_bg::clip_group, int(sizeof(train_bg::clip_group)), "assets/train_bg_atlas_%d.qoi", {}};
}

void train_assets_initial(SDL_Renderer *r, Assets &as)
{
    train_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_train_bg, train_bg::Scenery);
    qoi_load_group_sync(g_ps, r, g_train, train_art::Stage);
    qoi_load_group_sync(g_ps, r, g_train, train_art::Specter);
}

// Un grupo de sprites por fase; el siguiente se lee en segundo plano y entra al empezar a correr el tren.
void train_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace train_art;
    TrainView v;
    if (state.level_id != LEVEL_TRAIN || !train_view(&state, &v))
        return;
    g_train.pages = as.isle2;

    static constexpr Group BOSS[] = {Specter, Skeleton, Ghouls, Engine};
    const int stage = v.stage < 3 ? v.stage : 3;
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Stage] = true;
    need[BOSS[stage]] = true;
    if (stage < 3)
        (v.between ? need : want)[BOSS[stage + 1]] = true;

    step_group_atlas(r, g_train, need, want);
    qoi_stream_pump(g_ps, r);
}

void pirate_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_pirate)
        qoi_stream_stop(g_ps);
    g_pirate = {as.isle2, pirate_art::pages, pirate_art::GROUPS, pirate_art::group_first, pirate_art::group_count,
                pirate_art::clip_group, int(sizeof(pirate_art::clip_group)), "assets/pirate_atlas_%d.qoi", {}};
    g_pirate_bg = {as.isle2_bg, pirate_bg::pages, pirate_bg::GROUPS, pirate_bg::group_first, pirate_bg::group_count,
                   pirate_bg::clip_group, int(sizeof(pirate_bg::clip_group)), "assets/pirate_bg_atlas_%d.qoi", {}};
}

void pirate_assets_initial(SDL_Renderer *r, Assets &as)
{
    pirate_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_pirate_bg, pirate_bg::Scenery);
    qoi_load_group_sync(g_ps, r, g_pirate, pirate_art::Deck);
    qoi_load_group_sync(g_ps, r, g_pirate, pirate_art::Creatures);
}

void pirate_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace pirate_art;
    PirateView v;
    if (state.level_id != LEVEL_PIRATE || !pirate_view(&state, &v))
        return;
    g_pirate.pages = as.isle2;

    // los bichos solo salen antes de la transformacion; lo que quede de ellos se ve hasta que se va
    bool creatures = v.boat_stage == 0 || v.squid_stage != 0 || v.shark_stage != 0 || v.ink > 0.0f;
    for (const PirateDog &d : v.dogs)
        creatures = creatures || d.stage != 0;
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Deck] = true;
    need[Creatures] = creatures;
    need[Final] = v.boat_stage != 0;
    // la fase final se va leyendo en segundo plano cuando queda poca vida; Simple no la tiene
    want[Final] = state.difficulty != 0 && state.enemy.hp < state.enemy.max_hp * 0.4f;

    step_group_atlas(r, g_pirate, need, want);
    qoi_stream_pump(g_ps, r);
}

void mouse_assets_reset(Assets &as)
{
    if (g_ps.atlas == &g_mouse)
        qoi_stream_stop(g_ps);
    g_mouse = {as.isle2, mouse_art::pages, mouse_art::GROUPS, mouse_art::group_first, mouse_art::group_count,
               mouse_art::clip_group, int(sizeof(mouse_art::clip_group)), "assets/mouse_atlas_%d.qoi", {}};
    g_mouse_bg = {as.isle2_bg, mouse_bg::pages, mouse_bg::GROUPS, mouse_bg::group_first, mouse_bg::group_count,
                  mouse_bg::clip_group, int(sizeof(mouse_bg::clip_group)), "assets/mouse_bg_atlas_%d.qoi", {}};
}

void mouse_assets_initial(SDL_Renderer *r, Assets &as)
{
    mouse_assets_reset(as);
    qoi_load_group_sync(g_ps, r, g_mouse_bg, mouse_bg::Scenery);
    qoi_load_group_sync(g_ps, r, g_mouse, mouse_art::Always);
    qoi_load_group_sync(g_ps, r, g_mouse, mouse_art::CanSet);
}

void mouse_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    using namespace mouse_art;
    MouseView v;
    if (state.level_id != LEVEL_MOUSE || !mouse_view(&state, &v))
        return;
    g_mouse.pages = as.isle2;

    // `Stage`: 0 lata, 1 revienta, 2 lata rota, 3 la van a comer, 4 gato (entra en 300 cuadros)
    const bool entering = v.stage == 4 && !v.dead && v.cat_t < 302;
    bool need[GROUPS] = {}, want[GROUPS] = {};
    need[Always] = true;
    need[CanSet] = v.stage <= 1;
    need[BrokenSet] = v.stage == 2 || v.stage == 3 || (entering && v.cat_t < 125);
    need[EntranceSet] = entering && v.cat_t >= 90;
    need[CatSet] = v.stage == 4 && v.cat_t >= 112;
    for (int i = 0; i < v.n_sprites; ++i)
    {
        const MouseSprite &s = v.sprites[i];
        if (s.kind == MOUSE_SAW) need[BrokenSet] = true;
        else if (s.kind == MOUSE_CHERRY || s.kind == MOUSE_CATAPULT_BALL || (s.kind == MOUSE_FX && s.state == 1))
            need[CanSet] = true;
        else if (s.kind == MOUSE_GHOST || s.kind == MOUSE_GHOST_BALL || s.kind == MOUSE_DEBRIS ||
                 (s.kind == MOUSE_FX && s.state >= 3))
            need[CatSet] = true;
    }

    // lo siguiente se va leyendo en segundo plano; en Simple no hay gato
    const float left = v.max_hp > 0 ? v.hp / v.max_hp : 1;
    want[BrokenSet] = v.stage <= 2;
    want[EntranceSet] = v.thresholds[1] > 0 && v.stage >= 2 && (v.stage < 4 || entering) && left < v.thresholds[1] + .15f;
    want[CatSet] = v.stage >= 3;

    step_group_atlas(r, g_mouse, need, want);
    qoi_stream_pump(g_ps, r);
}

namespace
{
// Cada grupo de circus_atlas sirve para un tramo de la camara. `ahead`: cuanto antes se empieza a leer; atras solo se
// guarda un margen corto, para no juntar en memoria dos tramos grandes.
void circus_groups(float cam_x, float ahead, bool *set)
{
    for (int g = 0; g < circus_art::GROUPS; ++g)
        set[g] = cam_x > circus_art::group_cam[g][0] - ahead && cam_x < circus_art::group_cam[g][1] + ahead * 0.1f;
}

void mountain_groups(float cam_x, float ahead, bool *set)
{
    for (int g = 0; g < mountain_art::GROUPS; ++g)
        set[g] = cam_x > mountain_art::group_cam[g][0] - ahead && cam_x < mountain_art::group_cam[g][1] + ahead * 0.1f;
}
}

void circus_assets_reset(Assets &as)
{
    using namespace circus_art;
    static_assert(GROUPS <= sizeof(QoiGroupAtlas::loaded) / sizeof(bool), "circus_atlas: demasiados grupos");
    if (g_ps.atlas == &g_circus)
        qoi_stream_stop(g_ps);
    g_circus = {as.isle2, pages, GROUPS, group_first, group_count, nullptr, 0, "assets/circus_atlas_%d.qoi", {}};
}

void circus_assets_initial(SDL_Renderer *r, Assets &as)
{
    circus_assets_reset(as);
    bool need[circus_art::GROUPS];
    circus_groups(0.0f, 0.0f, need);
    for (int g = 0; g < circus_art::GROUPS; ++g)
        if (need[g])
            qoi_load_group_sync(g_ps, r, g_circus, g);
}

void circus_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    CircusView v;
    if (state.level_id != LEVEL_CIRCUS || !circus_view(&state, &v))
        return;
    g_circus.pages = as.isle2;
    bool need[circus_art::GROUPS], want[circus_art::GROUPS];
    circus_groups(v.cam_x, 0.0f, need);
    circus_groups(v.cam_x, 2500.0f, want); // unos 5 s corriendo
    step_group_atlas(r, g_circus, need, want);
    qoi_stream_pump(g_ps, r);
}

void mountain_assets_reset(Assets &as)
{
    using namespace mountain_art;
    static_assert(GROUPS <= sizeof(QoiGroupAtlas::loaded) / sizeof(bool), "mountain_atlas: demasiados grupos");
    if (g_ps.atlas == &g_mountain)
        qoi_stream_stop(g_ps);
    g_mountain = {as.isle2, pages, GROUPS, group_first, group_count, nullptr, 0, "assets/mountain_atlas_%d.qoi", {}};
}

void mountain_assets_initial(SDL_Renderer *r, Assets &as)
{
    mountain_assets_reset(as);
    bool need[mountain_art::GROUPS];
    mountain_groups(0.0f, 0.0f, need);
    for (int g = 0; g < mountain_art::GROUPS; ++g)
        if (need[g])
            qoi_load_group_sync(g_ps, r, g_mountain, g);
}

void mountain_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    MountainView v;
    if (state.level_id != LEVEL_MOUNTAIN || !mountain_view(&state, &v))
        return;
    g_mountain.pages = as.isle2;
    bool need[mountain_art::GROUPS], want[mountain_art::GROUPS];
    mountain_groups(v.cam_x, 0.0f, need);
    mountain_groups(v.cam_x, 2500.0f, want); // unos 5 s corriendo
    step_group_atlas(r, g_mountain, need, want);
    qoi_stream_pump(g_ps, r);
}

namespace
{
// Cada grupo de harbour_atlas sirve para un tramo de la camara. `ahead`: cuanto antes se empieza a leer; atras solo se
// guarda un margen corto, para no juntar en memoria dos tramos grandes.
void harbour_groups(float cam_x, float ahead, bool *set)
{
    for (int g = 0; g < harbour_art::GROUPS; ++g)
        set[g] = cam_x > harbour_art::group_cam[g][0] - ahead && cam_x < harbour_art::group_cam[g][1] + ahead * 0.1f;
}
}

void harbour_assets_reset(Assets &as)
{
    using namespace harbour_art;
    if (g_ps.atlas == &g_harbour)
        qoi_stream_stop(g_ps);
    g_harbour = {as.isle2, pages, GROUPS, group_first, group_count, nullptr, 0, "assets/harbour_atlas_%d.qoi", {}};
}

void harbour_assets_initial(SDL_Renderer *r, Assets &as)
{
    harbour_assets_reset(as);
    bool need[harbour_art::GROUPS];
    harbour_groups(0.0f, 0.0f, need);
    for (int g = 0; g < harbour_art::GROUPS; ++g)
        if (need[g])
            qoi_load_group_sync(g_ps, r, g_harbour, g);
}

void harbour_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    HarbourView v;
    if (state.level_id != LEVEL_HARBOUR || !harbour_view(&state, &v))
        return;
    g_harbour.pages = as.isle2;
    bool need[harbour_art::GROUPS], want[harbour_art::GROUPS];
    harbour_groups(v.cam_x, 0.0f, need);
    harbour_groups(v.cam_x, 2500.0f, want); // unos 5 s corriendo
    step_group_atlas(r, g_harbour, need, want);
    qoi_stream_pump(g_ps, r);
}
