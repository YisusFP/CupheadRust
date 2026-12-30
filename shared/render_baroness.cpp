// Baroness von Bon Bon. Aqui solo se decide el orden, el mismo de Unity: capas `Background`, `Default`,
// `Enemies`, `Player`, `Projectiles`, `Effects` y `Foreground`. El estado de cada animacion viene de la vista.
#include "render_baroness_castle.h"
#include "render_baroness_pieces.h"

namespace
{
using namespace bonbon;

// La pieza del mismo tipo y orden en el cuadro anterior.
const BaronessPiece *previous(const BaronessView &was, int kind, int nth)
{
    for (int i = 0; i < pieces_of(was); ++i)
        if (was.pieces[i].kind == kind && nth-- == 0) return &was.pieces[i];
    return nullptr;
}

void mix(BaronessTrack &now, const BaronessTrack &before, float k)
{
    if (now.clip == before.clip && now.t >= before.t) now.t = before.t + (now.t - before.t) * k;
}

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. Devuelve el reloj.
float smooth(BaronessView &v, const GameState &s)
{
    const float now = s.world_time;
    BaronessView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !baroness_view(g_prev_game_state, &was))
        return now;
    const float before = g_prev_game_state->world_time;
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha, behind = (1 - k) / 60;
    if (v.boss_id == was.boss_id)
    {
        v.boss_x = render_lerp_pos(was.boss_x, v.boss_x, k);
        v.boss_y = render_lerp_pos(was.boss_y, v.boss_y, k);
        mix(v.boss, was.boss, k);
        for (int i = 0; i < 8; ++i)
            for (int axis = 0; axis < 2; ++axis)
                v.waffle[i][axis] = render_lerp_pos(was.waffle[i][axis], v.waffle[i][axis], k);
    }
    if (v.scroll >= was.scroll) v.scroll = was.scroll + (v.scroll - was.scroll) * k;
    if (v.ko_t >= was.ko_t) v.ko_t = was.ko_t + (v.ko_t - was.ko_t) * k;
    mix(v.castle, was.castle, k);
    mix(v.lady, was.lady, k);
    mix(v.mouth, was.mouth, k);
    int seen[P_DYING_JAW + 1] = {};
    for (int i = 0; i < pieces_of(v); ++i)
    {
        BaronessPiece &p = v.pieces[i];
        if (p.kind > P_DYING_JAW) continue;
        const int nth = seen[p.kind]++;
        if (p.vx != 0 || p.vy != 0)
        {
            p.x -= p.vx * behind;
            p.y -= p.vy * behind;
        }
        else if (const BaronessPiece *q = previous(was, p.kind, nth))
        {
            p.x = render_lerp_pos(q->x, p.x, k, 60);
            p.y = render_lerp_pos(q->y, p.y, k, 60);
        }
    }
    return before + (now - before) * k;
}

// El reloj de la persecucion lo trae la pieza de la Baronesa (el del castillo se reinicia al lanzar).
float chase_clock(const BaronessView &v)
{
    const BaronessPiece *p = previous(v, P_CHASE_BARONESS, 0);
    return p ? p->t : 0.f;
}

struct Scene
{
    const Art &a, &b;
    const BaronessView &v;
    const Castle &castle;
    const Boss &boss;

    template <typename F> void each(F draw) const
    {
        for (int i = 0; i < pieces_of(v); ++i)
            draw(v.pieces[i]);
    }
    template <typename F> void each(int kind, F draw) const
    {
        each([&](const BaronessPiece &p) { if (p.kind == kind) draw(p); });
    }
    void corn(int layer) const
    {
        each([&](const BaronessPiece &p) { small_corn(boss, p, layer); });
    }
    // Las bolas chicas del rompemuelas, en `Background` o ya en `Enemies`.
    void balls(bool behind) const
    {
        each([&](const BaronessPiece &p)
        {
            if ((p.kind == P_MINI_JAW || p.kind == P_DYING_JAW) && ball_behind(v, p) == behind) small_jaw(a, p);
        });
    }
    // Un minijefe suelta varias cajas, pero es un solo sprite.
    bool boss_alive() const { return previous(v, P_MINI, 0) != nullptr; }
    // Los primeros segundos esta detras de las almenas.
    bool emerging() const { return v.boss_age < 3; }

    void stage_and_castle() const
    {
        const bool alive = boss_alive();
        castle.back();
        floor_layer(b, v.scroll);
        castle.right_arm();
        castle.wall_fix(true);
        each(P_PLATFORM, [&](const BaronessPiece &p) { platform(a, v, p); });
        if (emerging())
        {
            if (alive) boss.behind();
            corn(CORN_BACKGROUND);
            if (alive) boss.draw();
        }
        balls(true);
        castle.front();
        if (!emerging())
        {
            corn(CORN_BACKGROUND);
            if (alive) boss.behind();
        }
        each(P_HUSK, [&](const BaronessPiece &p) { boss.husk_behind(p); });
    }
    // Capa `Default`, por orden.
    void defaults() const
    {
        const bool alive = boss_alive();
        corn(CORN_DEFAULT);
        floor_end(b, v.scroll);
        castle.inside();
        each(P_BEAN, [&](const BaronessPiece &p) { bean(a, p); });
        each([&](const BaronessPiece &p) { gumball_trail(a, v, p); });
        each(P_FX, [&](const BaronessPiece &p) { effect(a, p); });
        each(P_HUSK, [&](const BaronessPiece &p) { boss.husk_default(p); });
        if (alive) boss.trails(false);
        each(P_BUNCH, [&](const BaronessPiece &p) { a.at(art::pop_fx[bunch_ball(p)], p.x, p.y, 1, p.t); });
        castle.shell();
        if (alive) boss.trails(true);
        const Art popcorn = a.washed(Art::WASH_OVERLAY);
        each(P_BUNCH, [&](const BaronessPiece &p)
             { popcorn.at(art::pop_ball[bunch_ball(p)], p.x, p.y, 1, p.t, p.lit); });
        each(P_MINT, [&](const BaronessPiece &p)
        {
            a.at(art::MintShadow, p.x + 3.68f, p.y - 6.1f, 1, p.t);
            mint_main(a, p);
            a.at(art::MintShine, p.x + 3.68f, p.y - 6.1f, 1, p.t);
        });
        if (alive) boss.parts();
        castle.trim();
        each(P_HEAD, [&](const BaronessPiece &p) { tossed_head(a, p); });
        near_border(b, v.scroll);
    }
    void enemies() const
    {
        corn(CORN_ENEMIES);
        balls(false);
        each(P_HUSK, [&](const BaronessPiece &p) { boss.husk(p); });
        if (boss_alive() && !emerging()) boss.draw();
    }
    void projectiles() const
    {
        each([&](const BaronessPiece &p) { gumball(a, p); });
    }
    void effects() const
    {
        if (boss_alive()) boss.sparks();
        each(P_HUSK, [&](const BaronessPiece &p)
        {
            if (p.variant == B_GUMBALL) boss.dust(p.x, p.y, v.husk_face < 0 ? -1.f : 1.f);
        });
        each([&](const BaronessPiece &p) { splash(a, p); });
    }
};
}

// La vista del ultimo cuadro dibujado: 2,8 KB que la PSP no tiene que volver a pedir para preparar el siguiente.
static BaronessView drawn;
const BaronessView &baroness_drawn() { return drawn; }

void draw_baroness_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    BaronessView &v = drawn;
    if (!baroness_view(&s, &v)) return;
    const float now = smooth(v, s);
    Art a{r, assets.isle2, baroness_art::clips, baroness_art::frames, now};
    a.hit_tint = true;
    a.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de casi todo el nivel
    Art b{r, assets.isle2_bg, baroness_bg::clips, baroness_bg::frames, now};
    b.hit_tint = true;
    b.tint = a.tint;
    b.wash = .5f; // `mat_boss_screen_50`
#ifdef __PSP__
    a.parts = baroness_art::parts, a.first = baroness_art::first;
    b.parts = baroness_bg::parts, b.first = baroness_bg::first;
#endif
    const bool hit = isle2::flash_turn(v.hit_flash) > .083f;
    const bool minion = v.boss_id != B_NONE;
    const BaronessPiece *tower = previous(v, P_BARONESS, 0);
    const Castle castle{b, v, chase_clock(v), hit && !minion, (hit && v.stage == 1) || (tower && tower->lit)};
    const Boss boss{a, v, hit && minion};
    const Scene scene{a, b, v, castle, boss};

    landscape(b, now, v.scroll);
    scene.stage_and_castle();

    draw_player_shadow(r, s, assets.cuphead);
    scene.defaults();
    draw_vfx(r, s, assets, true);
    scene.enemies();
    draw_player(r, s, assets.cuphead);
    castle.left_arm();
    scene.projectiles();
    draw_bullets(r, s, assets.cuphead);
    scene.effects();
    draw_vfx(r, s, assets, false);

    foreground(b, v.scroll);
}
