#include "render_plane.h"
#include "render_djimmi_boss.h"
#include "render_djimmi_props.h"
#ifndef __PSP__
#include "djimmi_bg_atlas.h"
#endif

namespace
{
using namespace genie;
namespace bg = djimmi_bg;

constexpr plane_art::Clips PLANE = {PuffA, ShrinkFx, GrowFx, HitDust, HitSpark, ParrySpark,
                                    Bomb, Blast, BlastDust, Magnet, MagnetZap, MagnetPop, MagnetTrailA};

// Primer clip de cada capa y en cuantos trozos va: las hojas de PSP son mas estrechas.
#ifdef __PSP__
constexpr int SKY = bg::SkyA0, SKY_PARTS = 4, MOUNTS = bg::MountA0, MOUNT_PARTS = 4, FOREST = bg::Forest0, FOREST_PARTS = 2;
#else
constexpr int SKY = bg::SkyA, SKY_PARTS = 2, MOUNTS = bg::MountA, MOUNT_PARTS = 2, FOREST = bg::Forest, FOREST_PARTS = 1;
#endif

struct Scenery
{
    const Art &b;
    const DjimmiView &v;
    const Sprite &dunes;
    float shade;

    // ScrollingSprite: `clip` partido en `parts` trozos y, si `dark`, su version en sombra por encima.
    void scroll(int clip, int parts, bool dark, float x, float y, float speed, float width) const
    {
        const float left = x + std::fmod(b.clock * speed, width);
        for (int copy = -2; copy <= 2; ++copy)
#ifdef __PSP__
            for (int part = clip; part < clip + parts; ++part)
            {
                const SpriteFrame &f = b.frame(part, 0, false);
                const float at = left + copy * width + f.ox;
                if (at > 640 || at + f.w < -640) continue;
                if (dark) lamp_sprite(b, part, bg::lamps[bg::lamp_of(part)], shade, at - f.ox, y, 0);
                else b.draw(f, at, y - f.oy, f.w + 2.f, f.h, false, 0, false, 0, 0);
            }
#else
            for (int part = 0; part < parts * (dark ? 2 : 1); ++part)
            {
                const SpriteFrame &f = b.frame(clip + part, 0, false);
                const float at = left + copy * width + f.ox;
                if (at > 700 || at + f.w < -700) continue;
                if (part >= parts) blend(b, clip + part, shade);
                // dos pixeles de solape: sin ellos el filtrado deja ver una raya donde se unen las copias
                b.draw(f, at, y - f.oy, f.w + 2.f, f.h, false, 0, false, 0, 0);
                if (part >= parts) blend(b, clip + part, 1);
            }
#endif
    }

    // Background, de -10 a 3. La camara rodea el oasis: lo lejano va hacia la derecha.
    void far() const
    {
        scroll(SKY, SKY_PARTS, false, 616, 186, 325, 3900);
        scroll(MOUNTS, MOUNT_PARTS, true, 0, 95, 300, 2775);
        scroll(FOREST, FOREST_PARTS, true, 0, 69, 275, 1470);
#ifdef __PSP__
        gu_dunes(.3f + .52f * shade); // dune_film.h: el desierto con el BG_Gradient ya aplicado
#else
        if (dunes.tex)
        {
            const SDL_FRect dst{to_screen_fx(-662), to_screen_fy(180), float(dunes.w), float(dunes.h)};
            SDL_RenderCopyF(b.r, dunes.tex, nullptr, &dst);
        }
        // BG_Gradient multiplica: su color y su opacidad bajan juntos
        const SpriteFrame &f = b.frame(bg::Shade, 0, false);
        SDL_Texture *tex = b.pages[f.page].tex;
        if (!tex) return;
        const Uint8 level = Uint8(255 * (.3f + .52f * shade));
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_MUL);
        SDL_SetTextureColorMod(tex, level, level, level);
        SDL_SetTextureAlphaMod(tex, level);
        b.at(bg::Shade, -5.41f, -130, 1, 0);
        SDL_SetTextureAlphaMod(tex, 255);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
#endif
    }

    void bricks() const { scroll(bg::Bricks, 1, true, -3, v.brick_y, -v.wall_speed, 1304); }
    void hieroglyphs() const { scroll(bg::Hiero, 1, true, 1, v.hiero_y, -v.wall_speed, 1271); }

    // Foreground: TreeSpawner alterna dos palmeras a 1000 px/s, con 1000 px entre una y otra y algo mas al azar.
    void trees() const
    {
        const float gone = b.clock * 1000;
        float x = 1280 - 598;
        for (uint32_t k = 0; x - gone < 1000; ++k)
        {
            const SpriteFrame &f = b.frame(bg::Trees, (k % 2 + .5f) / 12, false);
            x += f.w / 2.f;
            if (x - gone > -1000)
            {
                const float t = (k % 2 + .5f) / 12;
#ifdef __PSP__
                lamp_sprite(b, bg::Trees, bg::lamps[bg::lamp_of(bg::Trees)], shade, x - gone, -364, t);
#else
                b.at(bg::Trees, x - gone, -364, 1, t);
                faded(b, bg::TreesDark, x - gone, -364, shade, t);
#endif
            }
            x += f.w / 2.f + 1000 - 400 * std::log(1 - .98f * dice(k, 77));
        }
    }
};

// Tras el K.O. el reloj del nivel ya no avanza, pero al acabar la tarjeta todo sigue moviendose.
float level_clock(const GameState &s) { return s.world_time + std::max(0.f, s.win_timer - WIN_KO_LEN); }

// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro. Devuelve el reloj.
float smooth(DjimmiView &v, const GameState &s)
{
    const float now = level_clock(s);
    DjimmiView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !djimmi_view(g_prev_game_state, &was))
        return now;
    const float before = level_clock(*g_prev_game_state);
    if (now <= before || now - before > .05f) return now;
    const float k = g_render_alpha, behind = (1 - k) / 60;
    const auto mix = [k](float &now, float before) { now = render_lerp_pos(before, now, k); };
    mix(v.x, was.x), mix(v.y, was.y);
    mix(v.hiero_y, was.hiero_y), mix(v.brick_y, was.brick_y);
    if (v.tomb && was.tomb) mix(v.tomb_x, was.tomb_x), mix(v.tomb_y, was.tomb_y);
    if (v.goop && was.goop) mix(v.goop_x, was.goop_x), mix(v.goop_y, was.goop_y);
    if (v.hat_on && was.hat_on) mix(v.hat_x, was.hat_x), mix(v.hat_y, was.hat_y);
    if (v.tiny_on && was.tiny_on) mix(v.tiny_x, was.tiny_x), mix(v.tiny_y, was.tiny_y);
    if (v.hands_t > 0 && was.hands_t > 0) mix(v.hands_t, was.hands_t);
    mix(v.plane.x, was.plane.x);
    mix(v.plane.y, was.plane.y);
    for (int i = 0; i < DJIMMI_PYRAMIDS; ++i)
        mix(v.pyramids[i].x, was.pyramids[i].x), mix(v.pyramids[i].y, was.pyramids[i].y);
    for (int i = 0; i < DJIMMI_COLUMNS; ++i)
    {
        DjimmiColumn &c = v.columns[i];
        const DjimmiColumn &q = was.columns[i];
        if (!c.on || !q.on) continue;
        mix(c.x, q.x), mix(c.saw_x, q.saw_x), mix(c.saw_y, q.saw_y);
    }
    for (size_t i = 0; i < PLANE_MAX_SHOTS; ++i)
    {
        PlaneShot &p = v.plane.shots[i];
        const PlaneShot &q = was.plane.shots[i];
        if (p.kind == q.kind && p.t >= q.t) mix(p.x, q.x), mix(p.y, q.y);
    }
    // las joyas suben del cofre antes de coger su velocidad, y los ojos ondulan aparte
    for (int i = 0; i < v.n_pieces; ++i)
    {
        DjimmiPiece &p = v.pieces[i];
        const bool gem = p.kind == DJIMMI_GEM || p.kind == DJIMMI_GEM_BIG;
        if (gem && p.t < .25f) continue;
        p.x -= p.vx * behind;
        if (p.kind != DJIMMI_EYE) p.y -= p.vy * behind;
    }
    return before + (now - before) * k;
}
}

// Djimmi the Great. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Enemies, Player,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_djimmi_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    DjimmiView v = {};
    if (!djimmi_view(&s, &v)) return;
    const float now = smooth(v, s);
    Art art{r, assets.isle2, clips, frames, now};
    art.hit_tint = true;
#ifdef __PSP__
    const Art backdrop{r, assets.isle2, bg::clips, bg::frames, now}; // el fondo va en las mismas hojas
#else
    const Art backdrop{r, assets.isle2_bg, bg::clips, bg::frames, now};
#endif

    static plane_art::Trail trail(PLANE);
    static float last_parry = 1;
    trail.update(art, s, v.plane, now);
    float parry = 1;
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_PARRY)
        {
            parry = fx.anim_time;
            if (parry < last_parry) trail.parried(art, fx.x, fx.y);
        }
    last_parry = parry;

    // BackgroundShade: de sol a sombra y vuelta cada 12 s
    const float shade = (std::sin((now + AWAKE + 9.25f) * 6.2831853f / 12) + 1) / 2;
    const bool lit = v.hit_flash > .083f;
    const Scenery scenery{backdrop, v, assets.isle2_loop, shade};
    const Boss boss{art, v, lit};
    const Props props{art, v, shade};
    plane_art::Plane plane{art, assets, s, v.plane, PLANE, trail};
#ifdef __PSP__
    plane.main = {assets.isle2, djimmi_plane::main_clips, gu_mugman() ? djimmi_plane::mug_frames : djimmi_plane::main_frames, int(sizeof djimmi_plane::main_clips / sizeof(SpriteAnimDef))};
    plane.extra = {assets.isle2, djimmi_plane::extra_clips, djimmi_plane::extra_frames, int(sizeof djimmi_plane::extra_clips / sizeof(SpriteAnimDef))};
    plane.parry = {assets.isle2, djimmi_plane::parry_clips, djimmi_plane::parry_frames, int(sizeof djimmi_plane::parry_clips / sizeof(SpriteAnimDef))};
#endif

    // Background
    scenery.far();
    scenery.bricks();
    props.saws();
    boss.hand(HandBack);

    // Default
    props.low_shots();
    props.tomb();
    props.pyramids();
    props.columns();
    scenery.hieroglyphs();
    plane.small_shots();

    // Enemies
    boss.tiny();
    boss.body();
    props.mummies();
    props.goop(lit);
    boss.chest_box();
    props.rising();
    boss.chest_lid();
    boss.smoke();
    boss.spiral();

    // Player
    plane.body();
    boss.hand(HandFront);

    // Projectiles
    props.shots();
    props.hat();
    plane.shots();

    // Effects
    boss.effects();
    props.effects();
    plane.effects();

    // Foreground
    scenery.trees();
}
