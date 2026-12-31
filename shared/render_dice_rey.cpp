// El tablero del Rey Dado y su pelea final (LEVEL_KING_DICE), con los sitios, capas y orden de su escena
// (`scene_level_dice_palace_main`): Background, Default, Enemies, Player, Projectiles, Effects, Foreground y Top, y en cada
// capa su sortingOrder.
// Los clips van en dice_rey_atlas.h (tools/pack_dice_rey_atlas.py) y, en PSP, en dice_rey_sheets.h; que toca en cada cuadro
// lo dice `CourtView`.
#include "render_palace.h"
#include "dice_rey_art.h"
#include "explo_atlas.h"
#include "render_isle2.h"
#include "still_grid.h"

namespace
{
using Point = StillPoint;
constexpr Point KING = still({-3.f, 51.f});
// `Space_*`: la casilla (`kd_gb_space_*`) y su premio (`kd_gb_main_odds_*`, en el mismo sitio que `kd_gb_heart_*`).
struct Square { Point at, odds; };
constexpr Square SPACES[9] = {
    {{-364.6f, -4.3f}, {-316.2f, 19.6f}},    {{-322.3f, -58.42f}, {-278.8f, -26.1f}}, {{-266.6f, -104.9f}, {-231.4f, -64.5f}},
    {{-132.6f, -165.5f}, {-115.9f, -116.3f}}, {{-61.f, -181.f}, {-52.2f, -129.2f}},    {{11.1f, -186.6f}, {12.3f, -132.7f}},
    {{151.6f, -161.6f}, {134.7f, -113.1f}},   {{215.1f, -135.6f}, {189.5f, -92.1f}},   {{272.8f, -101.9f}, {239.4f, -64.8f}},
};
constexpr int BIT[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10}; // su bit en `safe` y `hearts` (3, 7 y 11 son casillas libres)
constexpr int START_OVER = 9, FINISH = 10;            // cuadros de `Space` y `Cleared`
constexpr int START_OVER_BIT = 12;
constexpr float FLASH_RATE = .1f; // `endSpaceFlashRate`

// `Arrow_pivot_*`: por donde camina la ficha, de la salida a la meta.
constexpr Point PIVOTS[15] = {
    {-436.4f, 51.9f},   {-406.4f, -19.8f}, {-359.3f, -84.8f}, {-295.f, -138.6f},  {-223.7f, -177.9f},
    {-147.f, -204.2f},  {-67.9f, -216.3f}, {11.9f, -222.f},   {89.4f, -218.9f},   {165.5f, -201.8f},
    {237.8f, -172.8f},  {302.6f, -132.1f}, {354.3f, -81.7f},  {393.9f, -20.1f},   {423.4f, 46.8f},
};
constexpr float HOP_LEN = 18.5f / 60.f; // lo que tarda de una a otra (`HOP_MOVE` de board.rs)

#ifdef __PSP__
void smooth(CourtView &, const GameState &) {} // un paso por cuadro
#else
// Entre dos cuadros de la simulacion: lo que se mueve se dibuja donde toca a esta altura del cuadro.
void smooth(CourtView &v, const GameState &s)
{
    CourtView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !king_dice_view(g_prev_game_state, &was))
        return;
    const float step = s.world_time - g_prev_game_state->world_time;
    if (step <= 0 || step > .05f) return;
    const auto mix = [](float &now, float before) { now = render_lerp_pos(before, now, g_render_alpha, 40.f); };
    mix(v.marker_x, was.marker_x), mix(v.marker_y, was.marker_y), mix(v.marker_rot, was.marker_rot);
    mix(v.die_x, was.die_x), mix(v.die_y, was.die_y);
    for (int i = 0; i < v.n_cards; ++i)
        for (int j = 0; j < was.n_cards; ++j)
        {
            KingCard &now = v.cards[i];
            const KingCard &before = was.cards[j];
            if (before.order != now.order || before.mirror != now.mirror || before.kind != now.kind ||
                std::abs(before.x - now.x) > 40.f)
                continue;
            mix(now.x, before.x);
            break;
        }
}
#endif

// Las hojas de cada plataforma: las de PSP vienen en trozos.
isle2::Art actors(SDL_Renderer *r, const Assets &assets, float clock)
{
    isle2::Art art{r, assets.isle2, dice_rey_art::clips, dice_rey_art::frames, clock};
#ifdef __PSP__
    art.parts = dice_rey_art::parts, art.first = dice_rey_art::first;
#endif
    return art;
}

struct Court
{
    isle2::Art art, set;
    const CourtView &v;
    float clock;
    float ahead; // ventaja del Animator de cartas y corazon
    bool lit;    // destello de `HitFlash`

    // --- Background -------------------------------------------------------------------------------------------------
    void place(int clip, int frame, Point at) const
    {
        const SpriteFrame &f = set.frames[set.clips[clip].start + frame];
        at = still(at);
        set.draw(f, at.x + f.ox, at.y - f.oy, f.w, f.h, false, 0, false, 0, 0);
    }

    void board() const
    {
        using namespace dice_rey_bg;
        place(Painting, 0, {7.4f, 147.55f});
        place(Table, 0, {-5.f, -142.f});
        // orden 8 las casillas y sus premios; 9 las ganadas y los corazones
        for (int i = 0; i < 9; ++i)
        {
            if (!(v.safe >> BIT[i] & 1)) place(Space, i, SPACES[i].at);
            if (!(v.hearts >> BIT[i] & 1)) place(Odds, i, SPACES[i].odds);
        }
        const bool again = v.safe >> START_OVER_BIT & 1;
        const bool blinks = v.battle && int(v.battle_t / FLASH_RATE) % 2 == 0; // `flashEnd_cr`
        if (!again) place(Space, START_OVER, {357.6f, -2.8f});
        if (!blinks) place(Space, FINISH, {387.6f, 59.f});
        for (int i = 0; i < 9; ++i)
        {
            if (v.safe >> BIT[i] & 1) place(Cleared, i, SPACES[i].at);
            if (v.hearts >> BIT[i] & 1) place(SpaceHeart, i, SPACES[i].odds);
        }
        if (again) place(Cleared, START_OVER, {357.6f, -2.8f});
        if (blinks) place(Cleared, FINISH, {387.6f, 59.5f});
    }

    // Segundos de la animacion `Move`: salen de lo que lleva andado entre las dos casillas.
    float hop_time() const
    {
        float best = 1e9f, at = 0;
        for (int i = 0; i + 1 < 15; ++i)
        {
            const Point a = PIVOTS[i], b = PIVOTS[i + 1];
            const float dx = b.x - a.x, dy = b.y - a.y, px = v.marker_x - a.x, py = v.marker_y - a.y;
            const float k = std::max(0.f, std::min(1.f, (px * dx + py * dy) / (dx * dx + dy * dy)));
            const float far = std::hypot(px - k * dx, py - k * dy);
            if (far < best + .01f) best = far, at = k; // en la casilla justa manda el salto que empieza
        }
        return at * HOP_LEN;
    }

    // Curva de posicion de `anim_dice_palace_main_marker`: la ficha parada sube y baja 3 unidades cada 0,4 s.
    static float bob(float t)
    {
        const auto curve = [](float u, float p, float m, float q, float n) {
            const float a = u * u, b = a * u;
            return (2 * b - 3 * a + 1) * p + (b - 2 * a + u) * m + (3 * a - 2 * b) * q + (b - a) * n;
        };
        t = std::fmod(t, .4f);
        if (t < .1f) return curve(t / .1f, 0, 4.7435204f, 3, 0);
        if (t < .3f) return curve((t - .1f) / .2f, 3, 0, -3, 0);
        return curve((t - .3f) / .1f, -3, 0, 0, 4.364036f);
    }

    void marker() const
    {
        using namespace dice_rey_art;
        if (v.marker_moves)
        {
            art.at(MarkerMove, v.marker_x, v.marker_y, 1, hop_time(), false, -v.marker_rot);
            return;
        }
        const float up = bob(clock), turn = v.marker_rot * 3.14159265f / 180.f;
        art.at(Marker, v.marker_x - std::sin(turn) * up, v.marker_y + std::cos(turn) * up, 1, clock, false, -v.marker_rot);
    }

    void die() const
    {
        using namespace dice_rey_art;
        if (v.die == dice_rey::die::HIDDEN || v.die_t < 0) return; // al empezar pasa tres cuadros por estados vacios
        const int face = std::max(1, std::min(3, int(v.die_face))) - 1;
        if (v.die == dice_rey::die::SPIN)
        {
            constexpr float FACE = 8.f / 30.f;
            art.at((v.die_reverse ? Back1 : Spin1) + face, v.die_x, v.die_y, 1, std::fmod(v.die_t, FACE));
        }
        else art.at(v.die == dice_rey::die::CHOICE ? Choice1 + face : DieGone, v.die_x, v.die_y, 1, v.die_t);
    }

    // --- Rey Dado ---------------------------------------------------------------------------------------------------
    struct Pose { int king, body; }; // `body`: `KingDice/Body`, -1 si va vacio

    Pose pose() const
    {
        using namespace dice_rey_art;
        namespace clip = dice_rey::king;
        const bool left = v.king_left;
        switch (v.king)
        {
        case clip::INTRO: return {Intro, -1};
        case clip::REVEAL: return {Reveal, -1};
        case clip::REVEAL_2: return {Reveal2, -1};
        case clip::EAGER_START: return {EagerStart, -1};
        case clip::EAGER_LEFT: return {EagerLeft, EagerLeftBody};
        case clip::TO_RIGHT: return {ToRight, ToRightBody};
        case clip::EAGER_RIGHT: return {EagerRight, EagerRightBody};
        case clip::TO_LEFT: return {ToLeft, ToLeftBody};
        case clip::EAGER_TO_REVEAL: return {EagerToReveal, EagerToRevealBody};
        case clip::EAT: return {Eat, -1};
        case clip::EAT_END: return {EatEnd, -1};
        case clip::ATTACK: return left ? Pose{AttackLeft, AttackLeftBody} : Pose{AttackRight, AttackRightBody};
        case clip::ATTACK_LOOP: return left ? Pose{LoopLeft, LoopLeftBody} : Pose{LoopRight, LoopRightBody};
        case clip::ATTACK_END: return {left ? EndLeft : EndRight, -1};
        case clip::DEATH: return {Death, -1};
        default: return {Idle, -1};
        }
    }

    // `start_mini_boss_cr` lo pasa a la capa del jugador un cuadro despues de empezar `Eat_Screen`.
    bool swallows() const
    {
        return (v.king == dice_rey::king::EAT && v.king_t > .5f / 60.f) || v.king == dice_rey::king::EAT_END;
    }

    void king() const
    {
        const Pose p = pose();
        if (p.body >= 0) art.at(p.body, KING.x, KING.y, 1, v.king_t);
        inside();
        art.at(p.king, KING.x, KING.y, 1, v.king_t, lit); // solo destella el, no `Body`
    }

    // El fondo negro de la boca: en PC va en el dibujo; en PSP es un rectangulo sin textura, debajo de el.
    void inside() const
    {
#ifdef __PSP__
        using namespace dice_rey_art;
        const int last = clips[Eat].count - 1;
        const int frame = v.king == dice_rey::king::EAT ? std::min(last, int(v.king_t * clips[Eat].fps))
                        : v.king == dice_rey::king::EAT_END ? last : -1;
        if (frame < 0 || !dark[frame].w) return;
        const Dark &d = dark[frame];
        const SDL_FRect box{to_screen_fx(KING.x + d.x), to_screen_fy(KING.y - d.y), float(d.w), float(d.h)};
        SDL_SetRenderDrawBlendMode(art.r, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(art.r, 0, 0, 0, 255);
        SDL_RenderFillRectF(art.r, &box);
        SDL_SetRenderDrawBlendMode(art.r, SDL_BLENDMODE_BLEND);
#endif
    }

    // `EatScreen` ya se ve.
    bool gapes() const
    {
        return v.king == dice_rey::king::EAT_END || (v.king == dice_rey::king::EAT && art.frame(dice_rey_art::EatMouth, v.king_t, false).w > 1);
    }

    // `EatScreen`: desde el cuadro 21, la misma boca otra vez en la capa `Top`, que tapa el HUD.
    void mouth() const
    {
        using namespace dice_rey_art;
        if (gapes()) inside();
        if (v.king == dice_rey::king::EAT) art.at(EatMouth, KING.x, KING.y, 1, v.king_t);
        else if (v.king == dice_rey::king::EAT_END) art.at(EatEnd, KING.x, KING.y, 1, v.king_t);
    }

    // --- Cartas y corazon -------------------------------------------------------------------------------------------
    void cards() const
    {
        using namespace dice_rey_art;
        constexpr float INTRO_LEN = 5.f / 24.f;
        constexpr float PICK = .1f; // los treboles esperan sin dibujo: el estado `Pick`, sin clip, sale en `exitTime` 0,1
        for (int order = 0; order < 256; ++order) // `sortingOrder` = su lugar en la tanda
        {
            bool more = false;
            for (int i = 0; i < v.n_cards; ++i)
            {
                const KingCard &c = v.cards[i];
                more |= c.order > order;
                if (c.order != order) continue;
                const bool pink = c.kind == dice_rey::card::HEART;
                const float t = c.t + ahead - (pink ? 0 : PICK);
                if (t < 0) continue;
                const bool enters = t < INTRO_LEN;
                const int clip = pink ? (enters ? PinkIn : PinkWalk) : enters ? ClubIn : ClubWalk;
                art.at(clip, c.x, c.y, c.mirror ? -1.f : 1.f, enters ? t : t - INTRO_LEN);
            }
            if (!more) break;
        }
    }

    void heart() const
    {
        if (v.heart_t >= 0) art.at(dice_rey_art::Heart, v.heart_x, v.heart_y, 1, v.heart_t + ahead);
    }

    // --- Foreground -------------------------------------------------------------------------------------------------
    // Las fichas se corren un decimo de la camara (`ParallaxLayer.Comparative`); la vineta esta fija en el mundo.
    void front() const
    {
        using namespace dice_rey_bg;
        place(ChipsLeft, 0, {-607.92f + g_cam_x * .1f, -357.05f + g_cam_y * .1f});
        place(ChipsRight, 0, {585.15f - g_cam_x * .1f, -326.93f - g_cam_y * .1f});
        place(Vignette, 0, {-17.176f, 80.793f});
    }
};

// Las explosiones del K.O. que suelta el nucleo alrededor del jefe.
void explosions(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    const isle2::Art art{r, assets.explo, EXPLO_ANIMS, EXPLO_FRAMES, 0};
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_BOSS_EXPLO)
            art.at(BOSS_EXPLO, fx.x, fx.y, fx.variant == 1 ? .55f : 1.f, std::max(0.f, fx.anim_time));
}
}

void draw_dice_rey(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    CourtView v;
    if (!king_dice_view(&s, &v)) return;
    smooth(v, s);
    isle2::begin(r, s);
    still_camera();
    const float clock = s.world_time;
    isle2::Art art = actors(r, assets, clock);
    art.hit_tint = true;
    art.tint = {125, 208, 255, 80}; // `mat_boss_screen_20`: la mitad que los jefes con `mat_boss_screen_40`
    isle2::Art set{r, assets.isle2_bg, dice_rey_bg::clips, dice_rey_bg::frames, clock};
#ifdef __PSP__
    set.parts = dice_rey_bg::parts, set.first = dice_rey_bg::first;
#endif
    // Medido en las 121 cartas y los 87 corazones de las trazas: el Animator de lo que nace va un cuadro por delante de su
    // sitio, salvo en la pausa del parry, donde la carta alcanza a dar un paso mas y el dibujo no.
    const float ahead = (s.hitstop_timer > 0 ? -.25f : .75f) / 60.f;
    const Court court{art, set, v, clock, ahead, v.battle && !v.dead && v.hit_flash > .083f};
#ifdef __PSP__
    if (v.king == dice_rey::king::EAT_END) return; // la boca ya tapa toda la pantalla (`draw_dice_rey_top`)
#endif

    // Background (`OnDeath` pasa al Rey Dado a esta capa)
    court.board();
    court.marker();
    court.die();
    if (v.dead) court.king();

    // Default
    draw_player_shadow(r, s, assets.cuphead);
    court.cards();

    // Enemies
    if (!v.dead && !court.swallows()) court.king();

    // Player (al tragarse la pantalla, el Rey Dado va delante del jugador)
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
#ifdef __PSP__
    if (court.swallows() && !court.gapes()) court.king(); // la capa `Top` dibuja la misma boca otra vez: con esa basta
#else
    if (court.swallows()) court.king();
#endif

    // Projectiles y Effects
    draw_bullets(r, s, assets.cuphead);
    draw_vfx(r, s, assets, false);
    court.heart();
    explosions(r, s, assets);

    court.front();
}

void draw_dice_rey_top(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    CourtView v;
    if (!king_dice_view(&s, &v)) return;
    g_cam_x = s.cam_x + s.shake_x;
    g_cam_y = s.shake_y;
    still_camera();
    const isle2::Art art = actors(r, assets, s.world_time);
    Court{art, art, v, s.world_time, 0, false}.mouth();
}
