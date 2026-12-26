// Captain Brineybeard (LEVEL_PIRATE) en PC. Aqui van el escenario y el orden de dibujo, el mismo de Unity: capas
// Background, Default, Enemies, Player, Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
#include "explo_atlas.h"
#include "pirate_bg_atlas.h"
#include "render_pirate_cast.h"

namespace
{
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
float smooth(PirateView &v, const GameState &s)
{
    const float now = level_clock(s);
    PirateView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !pirate_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha;
    // un salto grande es otra cosa (un hueco que se vuelve a usar): no se mezcla
    const auto mix = [k](float &value, float old) {
        if (std::abs(value - old) < 40) value = render_lerp_pos(old, value, k);
    };
    mix(v.bob, was.bob), mix(v.pirate_lift, was.pirate_lift);
    mix(v.barrel_x, was.barrel_x), mix(v.barrel_y, was.barrel_y);
    mix(v.shark_fin_x, was.shark_fin_x), mix(v.shark_root, was.shark_root);
    mix(v.squid_y, was.squid_y);
    for (size_t i = 0; i < PIRATE_N_DOGS; ++i)
        mix(v.dogs[i].x, was.dogs[i].x), mix(v.dogs[i].y, was.dogs[i].y);
    const auto shots = [&](PirateShot *a, const PirateShot *b, size_t n) {
        for (size_t i = 0; i < n; ++i)
            if (a[i].kind && b[i].kind) mix(a[i].x, b[i].x), mix(a[i].y, b[i].y);
    };
    shots(v.bullets, was.bullets, PIRATE_N_BULLETS), shots(v.balls, was.balls, PIRATE_N_BALLS);
    shots(v.shots, was.shots, PIRATE_N_SHOTS), shots(v.blobs, was.blobs, PIRATE_N_BLOBS);
    return before + (now - before) * k;
}

struct Stage
{
    isle2::Art art;
    float clock;

    void draw(int clip, float x, float y, float t) const { art.at(clip, x, y, pirate_bg::clip_scale[clip], t); }
    void loop(int clip, float x, float y) const { draw(clip, x, y, clock); }

    // `ScrollingSprite`: corre a la izquierda y se repite con su propio ancho.
    void cloud(int clip, float y, float speed) const
    {
        const SpriteFrame &f = art.frames[art.clips[clip].start];
        const float width = f.w * pirate_bg::clip_scale[clip] - 1.f;
        for (float x = -640.f - std::fmod(clock * speed, width); x < 640.f; x += width) loop(clip, x, y);
    }

    void behind() const
    {
        using namespace pirate_bg;
        cloud(CloudD, -110.f, 10.f);
        cloud(CloudC, -130.f, 60.f);
        cloud(CloudB, -160.f, 125.f);
        cloud(CloudA, -210.f, 200.f);
    }

    // `PirateLevelBoatSail`: unas vueltas normales y otras rapidas.
    void sail(float y) const
    {
        const float t = std::fmod(clock, 3.6f);
        if (t < 3.f) draw(pirate_bg::Sail, 602.f, y, t);
        else draw(pirate_bg::SailFast, 602.f, y, t - 3.f);
    }
};

// `PirateLevelPirateDead`: tres segundos despues de salir volando cae al mar, al fondo.
void falling_pirate(const pirate_cast::Cast &c)
{
    using namespace pirate_art;
    if (!c.v.fly_t) return;
    const float t = pirate_cast::secs(float(c.v.fly_t) - pirate_cast::LAUNCH_AT) - 3.f;
    constexpr float FALL = .7f, TOP = 430.f, END = -250.f, SURFACE = -25.f;
    const float hit = FALL * (TOP - SURFACE) / (TOP - END);
    if (t >= 0 && t < FALL) c.draw(Fall, -60.f, TOP + (END - TOP) * t / FALL, t);
    if (t >= hit && t < hit + 11.f / 24.f) c.draw(FallSplash, -60.f, SURFACE + 20.f, t - hit);
}

// Las explosiones del K.O. que suelta el nucleo alrededor del jefe.
void explosions(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    for (const Vfx &fx : s.vfx)
    {
        if (!fx.active || fx.kind != VFX_BOSS_EXPLO) continue;
        const SpriteAnimDef &anim = EXPLO_ANIMS[BOSS_EXPLO];
        const SpriteFrame &f = EXPLO_FRAMES[anim.start + pick_anim_frame(anim, fx.anim_time, false)];
        SDL_Texture *tex = assets.explo[f.page].tex;
        if (!tex) continue;
        const float zoom = (fx.variant == 1 ? .55f : 1.f) * g_cam_zoom;
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox * zoom, to_screen_fy(fx.y) + f.oy * zoom, f.w * zoom,
                            f.h * zoom};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}
}

void draw_pirate_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    PirateView v = {};
    if (!pirate_view(&s, &v)) return;
    const float now = smooth(v, s);

    isle2::Art art{r, assets.isle2, pirate_art::clips, pirate_art::frames, now};
    art.hit_tint = true;
    const Stage stage{isle2::Art{r, assets.isle2_bg, pirate_bg::clips, pirate_bg::frames, now}, now};
    const pirate_cast::Cast cast{art, s, v, now, s.enemy.hit_flash > .083f};
    using namespace pirate_bg;

    // Background
    stage.behind();
    falling_pirate(cast);
    stage.loop(WaterD, 0, -195.5f);
    stage.loop(WaterC, 0, -261.7f);
    cast.fin();
    stage.loop(WaterB, 0, -416.5f);
    cast.squid();
    stage.loop(DockBack, -876.f, -390.f);

    // Default
    draw_player_shadow(r, s, assets.cuphead);
    cast.shark();

    // Enemies (el mastil, la vela y la baranda desaparecen con el pirata)
    const bool rigged = v.pirate_present != 0;
    if (rigged)
    {
        stage.loop(Mast, 650.f, 140.1f + cast.mast_lift());
        stage.sail(264.1f + cast.mast_lift());
    }
    cast.pirate();
    if (rigged) stage.loop(Rail, 607.f, 19.1f + cast.mast_lift());
    cast.boat();
    cast.transform_splash();
    cast.beam();

    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);

    // Projectiles
    cast.gun_top();
    cast.dogs();
    cast.barrel();
    cast.shots();
    draw_bullets(r, s, assets.cuphead);

    // Effects
    cast.shark_splash();
    cast.effects();
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);

    // Foreground
    stage.loop(DockFront, -876.f, -390.f);
    if (v.scope_t && v.scope_t < 125)
        cast.draw(pirate_art::Scope, 440.f, -347.f, pirate_cast::secs(float(v.scope_t - 1)));
    stage.loop(WaterA, 0, -395.5f);
    // la tinta: la pantalla entera manchada, con la opacidad que lleve
    if (v.ink > .01f)
    {
        const int clip = pirate_art::InkScreen;
        SDL_Texture *tex = assets.isle2[pirate_art::frames[pirate_art::clips[clip].start].page].tex;
        if (tex)
        {
            SDL_SetTextureAlphaMod(tex, Uint8(255.f * std::min(1.f, v.ink)));
            cast.draw(clip, 0, 0, 0);
            SDL_SetTextureAlphaMod(tex, 255);
        }
    }
}
