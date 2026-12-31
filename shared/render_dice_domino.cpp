// Pip and Dot (LEVEL_DICE_DOMINO). Las capas van en el orden de Unity: Background, Default, Enemies, Player,
// Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder. Sitios de `scene_level_dice_palace_domino` y sus
// prefabs; clips y curvas de los .anim (tools/pack_dice_domino_atlas.py).
#include "dice_domino_art.h"
#include "explo_atlas.h"
#include "render_isle2.h"
#include "render_palace.h"
#include "still_grid.h"

namespace
{
namespace art = dice_domino_art;
namespace bg = dice_domino_bg;
using namespace dice_domino;

constexpr float SWAY = 7.f, TURN = 3.f;               // lo que duran los clips de `MidGround` y `Foreground`
constexpr float FLOOR_START[] = {332.f, 3140.f};      // `DicePalaceDomino_FloorPrefab` y su copia
constexpr float FLOOR_WRAP = 5616.f;                  // `resetPositionX`
constexpr float FLOOR_ON = 4.58f;                     // segundos de escena en que arranca (`tileSpawn_cr`)
constexpr float MELT_X = -410.f, SPIKES_Y = -268.646f;
constexpr float TEETH[] = {0.f, 48.3f, 98.1f};        // `Top`, `Mid` y `Btm`, desde su grupo
constexpr float LAST_GROUP = -1076.f;                 // el grupo mas a la derecha de una mitad, desde ella
constexpr float BOUNCE = 1.f / 6.f;                   // `anim_level_domino_gem_bounce`
// Lo que mide cada dibujo de los que se repiten: en PSP sus hojas traen ademas el principio de la copia que sigue.
constexpr float FAR_TALL = 714.f, CLOSE_TALL = 811.f, MID_WIDE = 1260.f, TEETH_WIDE = 972.f, FLOOR_WIDE = 936.f;

// Lo que tarda cada Animator en llegar a su clip (arrancan en un estado vacio o esperan un trigger), en cuadros de 60 Hz.
// Calibrado con la traza 000959, donde cada valor es el que menos dibujos deja distintos.
constexpr float TICK = 1.f / 60.f;
constexpr float SPIKES_LATE = 3.5f * TICK; // desde que carga la escena
constexpr float FRESH_LATE = 1.5f * TICK;  // desde que su mitad da la vuelta
constexpr float MELT_LATE = TICK, WALL_LATE = TICK, GEM_LATE = 1.5f * TICK, HIT_LATE = TICK;

// Las doce fichas de una mitad del piso, desde ella.
constexpr SDL_FPoint DOTS[] = {
    {-3416.700f, -280.287f}, {-3255.538f, -280.287f}, {-3099.055f, -277.134f}, {-2787.526f, -279.821f},
    {-2627.167f, -281.252f}, {-2317.897f, -281.253f}, {-2167.559f, -279.821f}, {-2002.904f, -276.958f},
    {-1544.730f, -278.390f}, {-1384.368f, -279.822f}, {-911.877f, -281.253f},  {-749.696f, -280.556f},
};

float wrap(float x, float size) { return x - size * std::floor(x / size); }

// `AnimationCurve.Evaluate`.
float curve(int id, float t)
{
    const bg::Key *k = bg::keys + bg::curves[id].first, *last = k + bg::curves[id].count - 1;
    while (k + 1 < last && t >= k[1].t) ++k;
    const float len = k[1].t - k->t, u = std::max(0.f, std::min(1.f, (t - k->t) / len)), u2 = u * u, u3 = u2 * u;
    return (2 * u3 - 3 * u2 + 1) * k->v + (u3 - 2 * u2 + u) * len * k->out + (3 * u2 - 2 * u3) * k[1].v +
           (u3 - u2) * len * k[1].in;
}

// Segundos desde que cargo la escena: los del clip de `MidGround`, mas las vueltas que lleva.
float scene_clock(const GameState &s, const DominoView &v)
{
    const float about = s.world_time + 3.525f - INTRO_CARD_START - INTRO_READY_LEN; // `MINI_LEAD`
    return v.mid_t + SWAY * std::round((about - v.mid_t) / SWAY);
}

// Lo que ha corrido el piso desde que arranco. La vista solo dice donde va cada mitad.
float floor_run(const DominoView &v, float clock)
{
    if (v.floor_speed <= 0) return 0;
    const float seen = wrap(FLOOR_START[0] - v.floor_x[0], FLOOR_WRAP);
    const float about = v.floor_speed * (clock - FLOOR_ON);
    return seen + FLOOR_WRAP * std::max(0.f, std::round((about - seen) / FLOOR_WRAP));
}

// `RandomTile`: uno de los seis dibujos, con la semilla de su mitad.
int dots_look(uint32_t seed, uint32_t i)
{
    uint32_t h = (seed ^ (i + 1) * 0x9e3779b9u) * 0x85ebca6bu;
    h = (h ^ h >> 13) * 0xc2b2ae35u;
    return int((h ^ h >> 16) % 6);
}

// El destello del pajaro (`HitFlash`: 0,0416 s encendido): la vista solo trae la vida que le queda.
struct BirdFlash
{
    float life = 0, at = -1;

    bool lit(const DominoPiece &p, float clock)
    {
        if (p.life < life && p.life > 0) at = clock;
        if (p.life > life || clock < at) at = -1;
        life = p.life;
        return at >= 0 && clock - at < .0416f;
    }
} g_bird_flash[2];

struct Scene
{
    SDL_Renderer *r;
    const GameState &s;
    isle2::Art actors, back;
    DominoView v;
    float clock; // de este dibujo
    float run;   // `floor_run`
    float shift; // lo que le falta al piso para llegar a su sitio de este cuadro
    float tick;  // `scene_clock` del cuadro de la simulacion

    // Lo que no gira cae en un pixel entero (`still_grid.h`, solo en PSP), tambien lo que corre: a medio pixel se emborrona.
    void actor(int clip, float x, float y, float t, bool flash = false, float turn = 0) const
    {
        const StillPoint p = turn ? StillPoint{x, y} : ::still({x, y});
        actors.at(clip, p.x, p.y, 1, std::max(0.f, t), flash, -turn);
    }
    void still(int clip, float x, float y, float turn = 0) const
    {
        const StillPoint p = turn ? StillPoint{x, y} : ::still({x, y});
        back.at(clip, p.x, p.y, 1, 0, false, -turn);
    }

    // `ScrollingSprite`: el dibujo y sus copias, hasta tapar la pantalla.
    void row(int clip, float w, float x, float y) const
    {
        for (x = wrap(x + 660 + w / 2, w) - 660 - w / 2; x - w / 2 < 660; x += w) still(clip, x, y);
    }
    void column(int clip, float h, float x, float y) const
    {
        for (y = wrap(y + 380 + h / 2, h) - 380 - h / 2; y - h / 2 < 380; y += h) still(clip, x, y);
    }

    void background() const
    {
        still(bg::White, -45, -6);
        column(bg::Far, FAR_TALL, 143, 63.011f + 50 * clock);
        row(bg::Mid, MID_WIDE, -152 - 75 * clock, 92);
        column(bg::Close, CLOSE_TALL, -15, -.395f - 100 * clock);
        const float turn = wrap(clock, TURN), left = curve(bg::TurnLeft, turn), right = curve(bg::TurnRight, turn);
        still(bg::Cog4, -600.446f, -129.983f, right);
        still(bg::Cog3, -621.753f, -212.286f, left);
        still(bg::Casing, -619.815f, 67, left);
        still(bg::Cog2, -619.846f, 66.417f, right);
        still(bg::Cog1, -616, 187, right);
        still(bg::Under, -125, -389.513f);
        row(bg::Teeth, TEETH_WIDE, -78.591f - run - shift, -363.143f);
        row(bg::Floor, FLOOR_WIDE, FLOOR_START[0] - run - shift - 3067.261f, -288.789f);
        const float sway = wrap(clock, SWAY), mid = curve(bg::MidX, sway), press = mid + curve(bg::HydraulicX, sway);
        still(bg::WallShadow, mid + curve(bg::WallShadowX, sway), -269.974f);
        still(bg::FloorShadow, 589, -285);
        still(bg::Back1, press + curve(bg::Back1X, sway), 186.7f);
        still(bg::Tube1, press + curve(bg::Tube1X, sway), 176);
        still(bg::Top1, press + curve(bg::Top1X, sway), 185);
        still(bg::Back2, press - 206.4f, -67.1f);
        still(bg::Tube2, press + curve(bg::Tube2X, sway), -60);
        still(bg::Top2, press - 267.4f, -64.1f);
    }

    void dots() const
    {
        for (int half = 0; half < 2; ++half)
            for (int i = 0; i < 12; ++i)
            {
                const float x = v.floor_x[half] - shift + DOTS[i].x;
                if (std::abs(x) < 780)
                    actor(art::Dots, x, DOTS[i].y, (dots_look(v.floor_look[half], i) + .5f) / art::clips[art::Dots].fps);
            }
    }

    // `RandomSpike`. Mientras tiemblan, los tres estan en el sitio de su grupo y por eso se derriten a la vez; al
    // derretirse, cada uno vuelve al suyo (los clips de `Mid` y `Btm` traen una curva de posicion; el otro no).
    void spikes() const
    {
        for (int i = 0; i < v.n_groups; ++i)
        {
            const SpikeGroup &g = v.groups[i];
            const int half = g.x > v.floor_x[0] + LAST_GROUP + 1 || g.x < v.floor_x[0] - 3000;
            const bool fresh = run >= FLOOR_START[half]; // ya dio una vuelta: su clip empezo de nuevo
            const float shake = fresh ? (FLOOR_WRAP - v.floor_x[half]) / v.floor_speed - FRESH_LATE : clock - SPIKES_LATE;
            const float melt = !fresh && g.x + run <= MELT_X ? -1 : g.melt[0] - MELT_LATE; // los que nacen pasados, no
            for (int tooth = 0; tooth < 3; ++tooth)
            {
                const float x = g.x - shift;
                if (melt < 0) actor(art::Top1 + 2 * tooth + g.look[tooth], x, SPIKES_Y, shake);
                else if (melt < .25f) actor(art::MeltStart, x + TEETH[tooth], SPIKES_Y, melt);
                else actor(art::Melt, x + TEETH[tooth], SPIKES_Y, melt - .25f);
            }
        }
    }

    // `Bounce` aplasta el objeto entero mientras sus dibujos giran: el cuadro sale inclinado y SDL_RenderCopyEx no basta.
    void squashed(int clip, const DominoPiece &p) const
    {
        const SpriteFrame &f = actors.frame(clip, p.life - GEM_LATE, true);
        const float half = p.t < BOUNCE / 2 ? p.t : BOUNCE - p.t, u = half / (BOUNCE / 2), k = .2f * u * u * (3 - 2 * u);
        const float a = -p.rot * float(M_PI) / 180, c = std::cos(a), n = std::sin(a);
        const SpritePart whole{f.page, 0, f.x, f.y, f.w, f.h, 0, 0};
        for (const SpritePart *q = actors.first ? actors.parts + actors.first[&f - actors.frames] : &whole;; ++q)
        {
            const Sprite &page = actors.pages[q->page];
            if (!page.tex) return;
            SDL_Vertex quad[4];
            for (int i = 0; i < 4; ++i)
            {
                const int right = i == 1 || i == 2, low = i >= 2;
                const float x = f.ox + q->dx + right * q->w, y = f.oy + q->dy + low * q->h;
                quad[i].position = {to_screen_fx(p.x) + (x * c - y * n) * (1 + k) * g_cam_zoom,
                                    to_screen_fy(p.y) + (x * n + y * c) * (1 - k) * g_cam_zoom};
                quad[i].color = {255, 255, 255, 255};
                quad[i].tex_coord = {float(q->x + right * q->w) / page.w, float(q->y + low * q->h) / page.h};
            }
#ifdef __PSP__ // sin indices
            const SDL_Vertex two[] = {quad[0], quad[1], quad[2], quad[0], quad[2], quad[3]};
            SDL_RenderGeometry(r, page.tex, two, 6, nullptr, 0);
#else
            static const int CORNERS[] = {0, 1, 2, 0, 2, 3};
            SDL_RenderGeometry(r, page.tex, quad, 4, CORNERS, 6);
#endif
            if (!q->more) return;
        }
    }

    void gem(const DominoPiece &p) const
    {
        for (int clip : {art::GemBlue + p.state - ball::BLUE, int(art::GemLines)})
        {
            if (p.t < BOUNCE) squashed(clip, p);
            else actor(clip, p.x, p.y, p.life - GEM_LATE, false, p.rot);
        }
    }

    void effect(int clip, const DominoPiece &p, float late = 0) const
    {
        const SpriteFrame &f = actors.frame(clip, p.t - late, false);
        const SDL_FPoint pivot{(p.flip_x ? f.w + f.ox : -f.ox) * g_cam_zoom, (p.flip_y ? f.h + f.oy : -f.oy) * g_cam_zoom};
        const int flip = (p.flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE) | (p.flip_y ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
        actors.copy(f, {to_screen_fx(p.x) - pivot.x, to_screen_fy(p.y) - pivot.y, f.w * g_cam_zoom, f.h * g_cam_zoom},
                    SDL_RendererFlip(flip), -p.rot, false, pivot);
    }

    template <class F> void each(uint8_t kind, F draw) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == kind) draw(v.pieces[i]);
    }

    void foreground() const
    {
        const float t = wrap(clock, TURN), left = curve(bg::TurnLeft, t), right = curve(bg::TurnRight, t);
        constexpr float X = 116.264f, Y = -37.861f; // `Foreground`
        still(bg::Tile4, X + curve(bg::Tile4X, t), -324.861f);
        still(bg::Tile5, 380.264f, Y + curve(bg::Tile5Y, t));
        still(bg::GearSmall, 339.164f, -406.861f, right);
        still(bg::GearMid, 550.264f, -381.861f, left);
        still(bg::GearBig, -176.736f, -413.861f, left);
        still(bg::Wheel, -534.736f, -384.861f, right);
        still(bg::Tile1, X + curve(bg::Tile1X, t), -418.861f);
        still(bg::Tile2, -23.736f, Y + curve(bg::Tile2Y, t));
        still(bg::Tile3, 598.264f, Y + curve(bg::Tile3Y, t));
        still(bg::Vignette, 0, 0);
    }
};

#ifndef __PSP__ // ahi se dibuja un cuadro por paso
// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
void smooth(Scene &d)
{
    const GameState *prev = g_prev_game_state;
    DominoView was;
    if (!prev || g_render_alpha >= .999f || prev->level_id != d.s.level_id || !dice_domino_view(prev, &was)) return;
    const float before = scene_clock(*prev, was), step = d.tick - before;
    if (step <= 0 || step > .05f) return;
    const float k = g_render_alpha, back = 1 - k;
    d.clock = before + step * k;
    d.shift = -(d.run - floor_run(was, before)) * back;
    const auto mix = [k](float &now, float old) { now = render_lerp_pos(old, now, k, 40); };
    mix(d.v.x, was.x), mix(d.v.y, was.y), mix(d.v.wall_x, was.wall_x);
    for (int i = 0; i < d.v.n_pieces; ++i)
    {
        DominoPiece &p = d.v.pieces[i];
        if (p.kind == piece::Fx) continue;
        for (int j = 0; j < was.n_pieces; ++j) // al desaparecer una, las demas cambian de lugar en la lista
        {
            const DominoPiece &old = was.pieces[j];
            if (old.kind != p.kind || std::abs(old.x - p.x) > 40 || std::abs(old.y - p.y) > 40) continue;
            mix(p.x, old.x), mix(p.y, old.y);
            if (p.kind == piece::Ball) p.rot -= 180 * step * back;
            break;
        }
    }
}
#endif

// Las explosiones del K.O. que suelta el nucleo alrededor de la pareja.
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
        const SDL_FRect dst{to_screen_fx(fx.x) + f.ox * zoom, to_screen_fy(fx.y) + f.oy * zoom, f.w * zoom, f.h * zoom};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}
}

void draw_dice_domino(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    DominoView v;
    if (!dice_domino_view(&s, &v)) return;
    const float tick = scene_clock(s, v);
    Scene d{r, s, {r, assets.isle2, art::clips, art::frames, tick, true}, {r, assets.isle2_bg, bg::clips, bg::frames, tick},
            v, tick, floor_run(v, tick), 0, tick};
#ifdef __PSP__
    d.actors.parts = art::parts, d.actors.first = art::first;
    d.back.parts = bg::parts, d.back.first = bg::first;
#else
    smooth(d);
#endif

    d.background();

    // Default
    d.dots();
    draw_player_shadow(r, s, assets.cuphead);
    d.spikes();
    d.each(piece::Bird, [&](const DominoPiece &p) {
        if (p.state == bird::DEATH) d.actor(art::BirdDeath, p.x - 21.8f, p.y - 34.4f, p.t);
    });

    // Enemies
    d.actor(art::IntroStart + v.clip, d.v.x, d.v.y, v.t, s.enemy.hit_flash > .083f);
    d.still(bg::Wall, d.v.wall_x, 25.306f);
    const StillPoint spikes = ::still({d.v.wall_x + 29.86f, 39.306f});
    d.back.at(bg::BackWall, spikes.x, spikes.y, 1, d.clock - WALL_LATE);

    // Player
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);

    // Projectiles
    int birds = 0;
    d.each(piece::Bird, [&](const DominoPiece &p) {
        const bool lit = birds < 2 && g_bird_flash[birds++].lit(p, tick);
        if (p.state != bird::DEATH && !p.off) d.actor(art::BirdLeft + p.state, p.x, p.y, p.t, lit);
    });
    d.each(piece::Ball, [&](const DominoPiece &p) { d.gem(p); });
    d.each(piece::Fx, [&](const DominoPiece &p) {
        if (p.state < fx::BLAST) d.effect(art::HitA + p.state - fx::HIT, p, HIT_LATE);
    });
    draw_bullets(r, s, assets.cuphead);

    // Effects
    d.each(piece::Fx, [&](const DominoPiece &p) {
        if (p.state >= fx::BLAST) d.effect(p.state == fx::POOF ? art::Poof : art::Blast, p);
    });
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);

    d.foreground();
}
