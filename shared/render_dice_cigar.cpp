// Mr. Wheezy (LEVEL_DICE_CIGAR). El orden de dibujo es el de Unity: capas Background, Default, Enemies, Player, Map,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder (scene_level_dice_palace_cigar.unity).
#include "render_palace.h"
#include "explo_atlas.h"
#include "render_dice_cigar_fx.h"
#include "render_isle2.h"
#include "still_grid.h"
#include <initializer_list>

namespace
{
namespace art = dice_cigar_art;
namespace bg = dice_cigar_bg;
namespace boss = dice_cigar::boss;

// Segundos que lleva la escena cuando `world_time` vale 0. Medido con el fuego del medio, que sale en los 1067 cuadros de las
// tres trazas.
constexpr float SCENE_LEAD = .679f;
// El nucleo suma 1/60 en `f32`: sin esto, un cuadro que empieza justo en un tick puede salir en el siguiente.
constexpr float EDGE = .002f;
constexpr float HIT_FRAME = .083f; // `HitFlash`: los primeros 0,0416 s de los 0,125 del nucleo
#ifdef __PSP__
constexpr float WALL_SCALE = 1; // sus hojas ya lo traen a la medida de la escena
constexpr float WALL_WIDTH = 2074;
#else
constexpr float WALL_SCALE = bg::smokers_scale, WALL_WIDTH = bg::smokers_width;
#endif

// El dibujo puede caer entre dos ticks: `s` ya trae el jugador, la camara y el reloj en ese punto, pero la vista es la del
// ultimo tick.
bool between(const GameState &s)
{
    return g_prev_game_state && g_render_alpha < .999f && g_prev_game_state->level_id == s.level_id;
}

// `world_time` del tick de la vista, sin interpolar.
float tick_clock(const GameState &s)
{
    if (!between(s)) return s.world_time;
    const float before = g_prev_game_state->world_time, passed = s.world_time - before;
    if (passed < 0) return s.world_time;
    return g_render_alpha > .05f ? before + passed / g_render_alpha : before;
}

// Las espirales y los fantasmas, donde tocan entre los dos ticks.
void smooth(CigarView &v, const GameState &s)
{
    CigarView was;
    if (!between(s) || !dice_cigar_view(g_prev_game_state, &was)) return;
    for (int i = 0; i < v.n_pieces; ++i)
        for (int j = 0; j < was.n_pieces; ++j)
        {
            CigarPiece &p = v.pieces[i];
            const CigarPiece &old = was.pieces[j];
            if (p.kind != old.kind || p.t < old.t || p.t - old.t > .05f) continue; // nunca salen dos tan seguidas
            p.x = render_lerp_pos(old.x, p.x, g_render_alpha), p.y = render_lerp_pos(old.y, p.y, g_render_alpha);
            break;
        }
}

struct Stage
{
    SDL_Renderer *r;
    isle2::Art b;
    float t; // reloj de la escena

    void put(int clip, float x, float y) const
    {
        const StillPoint p = still({x, y});
        b.at(clip, p.x, p.y, 1, t);
    }

    // `ParallaxLayer` Comparative: 0,2 de la camara, que en su Start esta en 0
    void parallax(int clip, float x, float y) const { put(clip, x + g_cam_x * .2f, y + g_cam_y * .2f); }

    // `ScrollingSprite`: a la izquierda a 15 px/s, con una copia a cada lado
    void smokers() const
    {
        const float x = 199.319f - std::fmod(t * 15.f, WALL_WIDTH);
        for (float at : {x - WALL_WIDTH, x, x + WALL_WIDTH})
        {
            const StillPoint p = still({at, 132.259f});
            for (int half : {bg::SmokersL, bg::SmokersR}) b.at(half, p.x, p.y, WALL_SCALE, 0);
        }
    }

    // SmokeTop y SmokeTop2: el mismo humo con medio ciclo de diferencia, uno sube mientras el otro baja. Shader Screen.
    void smoke_top() const
    {
#ifndef __PSP__
        static const SDL_BlendMode screen = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR, SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ZERO,
            SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
#endif
        const SpriteAnimDef &clip = bg::clips[bg::SmokeTopL];
        const float loop = std::fmod(t, float(clip.count) / clip.fps);
        // `m_Color.a`: 0 -> 1 en 3 s y de vuelta en los 2,8333 siguientes, con las tangentes en cero
        const float u = loop < 3.f ? loop / 3.f : std::max(0.f, 1.f - (loop - 3.f) / (34.f / 12.f));
        const float rise = u * u * (3 - 2 * u);
        const int n = int(loop * clip.fps);
        for (int layer = 0; layer < 2; ++layer)
        {
            const Uint8 level = Uint8(255.f * (layer ? 1 - rise : rise) + .5f);
            if (!level) continue;
            const float at = (float((n + (layer ? 35 : 0)) % clip.count) + .5f) / clip.fps;
#ifdef __PSP__ // sus hojas solo llevan humo, un cuadro puede venir repartido en dos y las dos mitades van juntas
            const auto tone = [&](Uint8 v) {
                for (int i = bg::half_pages; i < bg::pages; ++i)
                    if (SDL_Texture *page = b.pages[i].tex) SDL_SetTextureBlendMode(page, SDL_BLENDMODE_SCREEN), SDL_SetTextureColorMod(page, v, v, v);
            };
            const StillPoint p = still({-15, 0});
            tone(level);
            b.at(bg::SmokeTopL, p.x, p.y, 1, at);
            tone(255);
#else
            for (int half : {bg::SmokeTopL, bg::SmokeTopR})
            {
                SDL_Texture *tex = b.pages[b.frame(half, at, false).page].tex;
                if (!tex) continue;
                // sin mezclas a medida (render por software) se suma
                if (SDL_SetTextureBlendMode(tex, screen) != 0) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_ADD);
                SDL_SetTextureColorMod(tex, level, level, level);
                b.at(half, -15, 0, 1, at);
                SDL_SetTextureColorMod(tex, 255, 255, 255);
                SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
            }
#endif
        }
    }
};

struct Cast
{
    isle2::Art a;
    const CigarView &v;
    const cigar_fx::Smoke &smoke;
    bool lit;

    float side() const { return v.flip ? -1.f : 1.f; }
    void own(int clip, bool flash = false) const
    {
        const StillPoint p = still({v.x, v.y});
        a.at(clip, p.x, p.y, side(), v.t + EDGE, flash);
    }

    // Clip de Top o Bottom: el que mueva el estado del Animator o, si ninguno, el sprite de la escena
    static int ash(uint8_t clip, bool top)
    {
        switch (clip)
        {
        case boss::VANISH: return top ? art::VanishTop : art::VanishBottom;
        case boss::HIDDEN: return top ? art::HiddenTop : art::HiddenBottom;
        case boss::APPEAR: return top ? art::AppearTop : art::AppearBottom;
        default: return top ? art::RestTop : art::RestBottom;
        }
    }

    // leftAsh y rightAsh: la que dejo en el otro cenicero, la izquierda en espejo
    void leftover(int clip) const
    {
        const StillPoint p = still({v.on_right ? -398.f : 370.f, 116.f});
        a.at(clip, p.x, p.y, v.on_right ? -1.f : 1.f, 0);
    }

    void body() const { own(art::Intro + v.clip, lit); }

    // Arm y Arm/Flame no se mueven con el jefe (que en la entrada tampoco se mueve)
    void lighter() const
    {
        if (v.clip > boss::WAKE) return;
        const int arm = v.clip == boss::INTRO ? art::IntroArm : art::WakeArm;
        const StillPoint p = still({-1, 286});
        a.at(arm + 1, p.x, p.y, 1, v.t + EDGE);
        a.at(arm, p.x, p.y, 1, v.t + EDGE);
    }

    void pieces(uint8_t kind) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const CigarPiece &p = v.pieces[i];
            if (p.kind != kind) continue;
            // La espiral nace en un evento del Animator, asi que el suyo empieza un cuadro despues que el del fantasma, que
            // sale de una corrutina. Hacia la derecha va girada, no en espejo.
            const bool spit = kind == dice_cigar::piece::Spit;
            const float t = std::max(0.f, p.t - (spit ? cigar_fx::TICK : 0.f)) + EDGE;
            a.at(spit ? art::Spit : art::Ghost, p.x, p.y, 1, t, false, spit && p.flip ? 180.f : 0.f);
        }
    }

    void puffs(bool back) const
    {
        for (int i = 0; i < smoke.count; ++i)
        {
            const cigar_fx::Puff &p = smoke.puffs[i];
            const bool cloud = p.clip == art::SmokeA || p.clip == art::SmokeB;
            if (p.t < 0 || (back && !cloud)) continue;
            a.at(p.clip + back, p.x, p.y + (back ? 2.f : 0.f), p.mirror ? -1.f : 1.f, p.t + EDGE, false, p.angle);
        }
    }
};

// Las explosiones del K.O. que suelta el nucleo. En el cuadro en que sale cada una, el jefe destella.
bool explosions(SDL_Renderer *r, const GameState &s, const Assets &assets, bool draw)
{
    bool fresh = false;
    for (const Vfx &fx : s.vfx)
    {
        if (!fx.active || fx.kind != VFX_BOSS_EXPLO) continue;
        fresh |= fx.anim_time < .0416f;
        if (!draw) continue;
        const SpriteAnimDef &anim = EXPLO_ANIMS[BOSS_EXPLO];
        const SpriteFrame &f = EXPLO_FRAMES[anim.start + pick_anim_frame(anim, fx.anim_time, false)];
        SDL_Texture *tex = assets.explo[f.page].tex;
        if (!tex) continue;
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox, to_screen_fy(fx.y) + f.oy, float(f.w), float(f.h)};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
    return fresh;
}
}

void draw_dice_cigar(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    CigarView v;
    if (!dice_cigar_view(&s, &v)) return;
    static cigar_fx::Smoke smoke;
    smoke.watch(v, tick_clock(s));
    smooth(v, s);

    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    g_cam_zoom = 1.f;
    still_camera();
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    const float now = s.world_time + SCENE_LEAD;
    isle2::Art scenery{r, assets.isle2_bg, bg::clips, bg::frames, now};
    isle2::Art actors{r, assets.isle2, art::clips, art::frames, now};
    actors.hit_tint = true;
    actors.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de Cigar
#ifdef __PSP__ // sus hojas vienen en trozos
    actors.parts = art::parts, actors.first = art::first;
    scenery.parts = bg::parts, scenery.first = bg::first;
#endif
    const Stage stage{r, scenery, now};
    const bool lit = v.hit_flash > HIT_FRAME || explosions(r, s, assets, false);
    const Cast cast{actors, v, smoke, lit};
    const bool fallen = v.clip >= boss::DEATH && (v.clip > boss::DEATH || v.t >= .125f); // `SwitchLayer`

    // Background
    stage.smokers();
    stage.put(bg::SmokeBottom, -17.f, -109.741f);
    stage.parallax(bg::SmokeLeft, -515.649f, 317.62f);
    stage.parallax(bg::SmokeRight, 390.826f, 276.f);
    stage.put(bg::FireFar, -2.649f, -79.741f);

    // Default (la sombra del jugador va en el 0 y la mitad de atras de los ceniceros, en el 1)
    stage.put(bg::FireMid, 22.701f, -143.741f);
    draw_player_shadow(r, s, assets.cuphead);
    cast.puffs(true);
    stage.put(bg::LeftTray, -444.f, -216.f);
    stage.put(bg::RightTray, 418.f, -216.f);

    // Enemies
    cast.leftover(art::LeftoverBottom);
    cast.own(Cast::ash(v.clip, false));
    if (!fallen) cast.body();
    cast.lighter();

    // Player (la ceniza de arriba va en el 100: tapa al jugador)
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    cast.leftover(art::LeftoverTop);
    cast.own(Cast::ash(v.clip, true));

    // Map
    stage.put(bg::LeftTrayFront, -450.f, -252.f);
    stage.put(bg::RightTrayFront, 421.f, -216.f);
    if (fallen) cast.body();

    // Projectiles
    cast.pieces(dice_cigar::piece::Ghost);
    draw_bullets(r, s, assets.cuphead);

    // Effects
    cast.puffs(false);
    cast.pieces(dice_cigar::piece::Spit);
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets, true);

    // Foreground
    stage.put(bg::FireNear, -10.649f, -181.741f);
    stage.parallax(bg::SmokeFront, 524.523f, -251.028f);
    stage.smoke_top();
}
