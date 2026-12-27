// Baroness von Bon Bon. Aqui solo se decide el orden, el mismo de Unity: capas `Background`, `Default`,
// `Enemies`, `Player`, `Projectiles`, `Effects` y `Foreground`. El estado de cada animacion viene de la vista.
#include "render_baroness_castle.h"
#include "render_baroness_pieces.h"

namespace
{
using namespace bonbon;

// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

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
    const float now = level_clock(s);
    BaronessView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !baroness_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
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
    // Un minijefe suelta varias cajas, pero es un solo sprite.
    bool boss_alive() const { return previous(v, P_MINI, 0) != nullptr; }
    // Los primeros segundos esta detras de las almenas.
    bool emerging() const { return v.boss_age < 3; }

    void stage_and_castle() const
    {
        castle.back();
        floor_layer(b, v.scroll);
        castle.right_arm();
        each([this](const BaronessPiece &p) { if (p.kind == P_PLATFORM) platform(a, v, p); });
        if (boss_alive() && emerging()) boss.draw();
        castle.front();
        castle.defaults();
    }
    void enemies() const
    {
        each([this](const BaronessPiece &p)
        {
            if (p.kind == P_HUSK) boss.husk(p.variant, p.x, p.y, p.t);
        });
        if (boss_alive() && !emerging()) boss.draw();
        each([this](const BaronessPiece &p) { creature(a, p); });
    }
    void projectiles() const
    {
        each([this](const BaronessPiece &p) { projectile(a, v, p); });
    }
    void effects() const
    {
        each([this](const BaronessPiece &p) { if (p.kind == P_FX) effect(a, p); });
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
    Art b{r, assets.isle2_bg, baroness_bg::clips, baroness_bg::frames, now};
    b.hit_tint = true;
#ifdef __PSP__
    a.parts = baroness_art::parts, a.first = baroness_art::first;
    b.parts = baroness_bg::parts, b.first = baroness_bg::first;
#endif
    const bool hit = v.hit_flash > .083f;
    const bool minion = v.boss_id != B_NONE;
    const Castle castle{b, v, chase_clock(v), hit && !minion};
    const Boss boss{a, v, hit && minion};
    const Scene scene{a, b, v, castle, boss};

    landscape(b, now, v.scroll);
    scene.stage_and_castle();

    draw_player_shadow(r, s, assets.cuphead);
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
