// Tipsy Troop (LEVEL_DICE_BOOZE). Aqui van la taberna, las tres bebidas, sus chorros y el orden de dibujo, el mismo de
// Unity: capas Background, Default, Enemies, Player, Projectiles, Effects y Foreground, y dentro de cada una su sortingOrder.
#include "dice_booze_art.h"
#include "explo_atlas.h"
#include "render_isle2.h"
#include "render_palace.h"
#include "still_grid.h"

namespace
{
using namespace dice_booze;

// Segundos que ya lleva la escena cuando empieza la intro del port (`MINI_LEAD` de dice_palace/mod.rs).
const float SCENE_LEAD = 3.525f - INTRO_CARD_START - INTRO_READY_LEN;
// Vaso: evento `EnableSpray`, lo que dura su ataque y lo que dura el chorro.
constexpr float WAVE_AT = .5f, ATTACK_LEN = 19 / 24.f, WAVE_LEN = 19 / 24.f;
constexpr float STEP = 1 / 60.f, FLASH_LEN = .0416f; // el segundo, de HitFlash.flash_cr
constexpr int LAMPS = 4, OLIVES = 3;

bool beside(float ax, float ay, float bx, float by) { return std::abs(ax - bx) < 12 && std::abs(ay - by) < 12; }

// Azar propio del dibujo, de 0 a 1: el mismo para los mismos numeros.
float dice(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t h = a * 0x9E3779B1u ^ b * 0x85EBCA77u ^ c * 0xC2B2AE3Du;
    h = (h ^ h >> 15) * 0x2C1B3C6Du;
    h = (h ^ h >> 12) * 0x297A2D39u;
    return float((h ^ h >> 15) >> 8) / float(1 << 24);
}

// Lo que el dibujo recuerda de un cuadro a otro: en Unity son corrutinas y capas del Animator que el nucleo no lleva.
struct Memory
{
    struct Lamp { float start = -100, speed = 0; bool right = false; };
    struct Olive { float x, y, hp, hit; };

    float clock = -1;
    uint32_t fight = 0, swings = 0; // cambian el azar: peleas y empujones a las lamparas
    float wave = -10;   // cuando empezo el ultimo chorro del vaso
    float ko = 1e9f;    // cuando cayo la ultima bebida
    Lamp lamps[LAMPS];
    Olive olives[OLIVES] = {};
    int n_olives = 0;

    void step(const GameState &s, const BoozeView &v)
    {
        const float now = s.world_time;
        if (now < clock || now > clock + .5f) // pelea nueva, o un salto en modo foto
        {
            const uint32_t next = fight + (now < .1f);
            *this = {};
            fight = next;
        }
        if (now == clock) return;
        clock = now;
        // El chorro va en otra capa del Animator: sigue cuando el vaso ya volvio a reposo, y tambien si cae a medias.
        const BoozePiece &glass = v.pieces[2];
        if (glass.state == drink::ATTACK && glass.t >= WAVE_AT) pour(now, glass.t);
        else if (glass.state == drink::IDLE && v.cues[cue::TumblerAttack]) pour(now, glass.t + ATTACK_LEN);
        if (v.dead) ko = std::min(ko, now);
        shake_lamps(s, now);
        watch_olives(v, now);
    }

    // `t`: segundos desde que empezo el ataque. La capa del chorro arranca un cuadro despues del evento.
    void pour(float now, float t) { wave = now - STEP * (std::floor((t - WAVE_AT) * 60 + .01f) - 1); }

    // `DicePalaceBoozeLevel.lamps_cr`: un empujon con cada temblor de camara, que pierde 0,05 grados por cuadro.
    void shake_lamps(const GameState &s, float now)
    {
        if (s.shake_duration <= 0) return;
        for (Lamp &l : lamps)
        {
            if (l.speed > 3 * (now - l.start)) continue;
            ++swings;
            l = {now, 5 + 10 * dice(fight, swings, 1), dice(fight, swings, 2) < .5f};
        }
    }

    float swing(int i, float now) const // grados
    {
        const float t = now - lamps[i].start, speed = lamps[i].speed - 3 * t;
        return t < 0 || speed <= 0 ? 0 : std::sin(lamps[i].right ? t : -t) * speed;
    }

    // `HitFlash` de las aceitunas: el destello empieza cuando baja su vida.
    void watch_olives(const BoozeView &v, float now)
    {
        Olive seen[OLIVES];
        int n = 0;
        for (int i = 0; i < v.n_pieces && n < OLIVES; ++i)
        {
            const BoozePiece &p = v.pieces[i];
            if (p.kind != piece::Olive) continue;
            const Olive *was = olive(p);
            const bool hit = was && p.hp < was->hp;
            seen[n++] = {p.x, p.y, p.hp, hit ? now : was ? was->hit : -10};
        }
        std::copy(seen, seen + n, olives);
        n_olives = n;
    }

    const Olive *olive(const BoozePiece &p) const
    {
        for (int i = 0; i < n_olives; ++i)
            if (beside(olives[i].x, olives[i].y, p.x, p.y)) return &olives[i];
        return nullptr;
    }
};
Memory g_memory;

// Entre dos cuadros de la simulacion: lo que vuela se dibuja donde toca a esta altura del cuadro.
float smooth(BoozeView &v, const GameState &s)
{
    const float now = s.world_time;
    BoozeView was;
    if (!g_prev_game_state || g_render_alpha >= .999f || g_prev_game_state->level_id != s.level_id ||
        !dice_booze_view(g_prev_game_state, &was))
        return now;
    const float before = g_prev_game_state->world_time;
    if (now <= before || now - before > .05f) return now;
    for (int i = 0; i < v.n_pieces; ++i)
    {
        BoozePiece &p = v.pieces[i];
        if (p.kind != piece::Olive && p.kind != piece::Pimento) continue;
        for (int k = 0; k < was.n_pieces; ++k) // las piezas cambian de lugar en la lista
        {
            const BoozePiece &old = was.pieces[k];
            if (old.kind != p.kind || old.pink != p.pink || !beside(old.x, old.y, p.x, p.y)) continue;
            p.x = render_lerp_pos(old.x, p.x, g_render_alpha);
            p.y = render_lerp_pos(old.y, p.y, g_render_alpha);
            break;
        }
    }
    return before + (now - before) * g_render_alpha;
}

struct Tavern
{
    isle2::Art art;
    float now;

    void put(int clip, float x, float y) const
    {
        const StillPoint p = still({x, y});
        art.at(clip, p.x, p.y, 1, 0);
    }
    void lamp(int i, int clip, float x, float y) const { art.at(clip, x, y, 1, 0, false, -g_memory.swing(i, now)); }

    // `DicePalaceBoozeLevelCharacterFader`: los clientes van y vienen cada 3 a 6 s, en medio segundo.
    void guest(uint32_t who, int clip, float x, float y) const
    {
        constexpr float FADE = .5f, LAST = 29 / 30.f; // el ultimo paso de la corrutina no llega a 1
        const float t = now + SCENE_LEAD;
        float at = 0, alpha = 0;
        for (uint32_t turn = 0;; ++turn)
        {
            const bool leaves = turn & 1;
            alpha = leaves ? LAST : turn ? 1 - LAST : 0;
            at += 3 + 3 * dice(g_memory.fight * 16 + who, turn, 3);
            if (t < at) break;
            if (t < at + FADE)
            {
                const float k = std::min((t - at) / FADE, LAST);
                alpha = leaves ? 1 - k : k;
                break;
            }
            at += FADE;
        }
        if (alpha > 0) art.glow(clip, x, y, alpha);
    }

    // `anim_level_dice_palace_booze_floating_demon`: sube 11 px y baja, cada 3 s.
    float demon_y() const
    {
        float u = std::fmod(now + SCENE_LEAD, 3.f) / 1.5f;
        if (u > 1) u = 2 - u;
        return 21.829f + 11 * u * (1 + u - u * u);
    }

    void background() const
    {
        using namespace dice_booze_bg;
        put(Backdrop, -6.8428f, 66.163f);
        guest(0, DemonPair, -29.891f, 221.83f);
        put(Table4, -66.891f, 141.83f);
        lamp(3, Spotlight4, -65.891f, 374.83f);
        put(Table3, -369.65f, .99935f);
        guest(1, TiredDemon, -358.24f, 145.93f);
        put(CigarAshtray, -344.29f, 89.529f);
        lamp(2, Spotlight3, -289.89f, 417.83f);
        put(LeftPlant, -575.73f, 151.81f);
        put(PottedPlant, 514.27f, 130.81f);
        put(Ghost, 315.11f, 112.83f);
        put(Table2, 270.08f, -79.465f);
        guest(2, MobCouple, 171.81f, 141.63f);
        put(Drinks2, 274.11f, 50.829f);
        guest(3, HorseSkeleton, 412.11f, 130.83f);
        lamp(1, Spotlight2, 253.11f, 383.83f);
        guest(4, FloatingDemon, 26.109f, demon_y());
        put(Table1, -333.52f, -139.11f);
        guest(5, BeastLady, -475.21f, 105.83f);
        guest(6, DemonLord, -144.21f, 54.829f);
        put(Drinks1, -321.11f, -48.571f);
        lamp(0, Spotlight1, -321.21f, 406.83f);
        guest(7, FurStoleWoman, -381.21f, 47.829f);
        guest(6, DemonLordArm, -144.11f, 54.829f); // va delante de la mesa, pero aparece con su dueno
    }

    // Capa Default: la pareja y la mesa en la que se pelea.
    void table() const
    {
        guest(8, dice_booze_bg::FancyCouple, 495.11f, 42.485f);
        put(dice_booze_bg::Ground, -17.f, -301.f);
    }
};

// `HitFlash` se enciende con cada explosion: la de la bebida que esta cayendo y, en el K.O., las de las tres.
bool blasting(const GameState &s)
{
    for (const Vfx &fx : s.vfx)
        if (fx.active && fx.kind == VFX_BOSS_EXPLO && fx.anim_time < FLASH_LEN) return true;
    return false;
}

struct Troop
{
    isle2::Art art;
    const BoozeView &v;
    float now;
    bool blast; // acaba de salir una explosion

    void sprays() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == piece::Spray) art.at(dice_booze_art::Spray, v.pieces[i].x, v.pieces[i].y, 1, v.pieces[i].t);
    }

    void drinks() const
    {
        using namespace dice_booze_art;
        // Por `drink::`; la licorera y el martini no usan START ni HOLD. La muerte se repite sin parar, como en Steam.
        constexpr int CLIPS[3][6] = {
            {DecanterIntro, DecanterIdle, DecanterIdle, DecanterIdle, DecanterAttack, DecanterDeath},
            {MartiniIntro, MartiniIdle, MartiniIdle, MartiniIdle, MartiniAttack, MartiniDeath},
            {TumblerIntro, TumblerIdle, TumblerStart, TumblerHold, TumblerAttack, TumblerDeath},
        };
        for (int i = 0; i < 3; ++i)
        {
            const BoozePiece &p = v.pieces[i];
            const StillPoint at = still({p.x, p.y});
            const bool falls = p.state == drink::DEATH && (v.dead || p.t < 1.6f); // dying_cr: estalla 1,5 s
            art.at(CLIPS[i][p.state], at.x, at.y, 1, p.t, p.lit || (falls && blast));
        }
        // En el cuadro del evento se ve el sprite que trae puesto `tumbler_attack`: el segundo del chorro.
        const float t = now - g_memory.wave + 1e-4f;
        if (t >= -STEP && t < WAVE_LEN) art.at(Wave, v.pieces[2].x, v.pieces[2].y, 1, t < 0 ? 1.5f / 24 : t);
    }

    void olives(float clock) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const BoozePiece &p = v.pieces[i];
            if (p.kind != piece::Olive) continue;
            const Memory::Olive *was = g_memory.olive(p);
            art.at(dice_booze_art::OliveAppear + p.state, p.x, p.y, 1, p.t, was && clock - was->hit < FLASH_LEN);
        }
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == piece::Pimento) pimento(v.pieces[i], clock);
    }

    // Unos giran al derecho y otros al reves (`Reverse`, al azar en cada uno), desde el cuadro siguiente al que salen.
    void pimento(const BoozePiece &p, float clock) const
    {
        constexpr float LEN = 8 / 24.f;
        const float age = p.t - STEP + 1e-4f, t = age > 0 ? std::fmod(age, LEN) : 0;
        const bool reverse = dice(g_memory.fight, uint32_t((clock - p.t) * 60 + .5f), 4) < .5f;
        art.at(p.pink ? dice_booze_art::PimentoPink : dice_booze_art::Pimento, p.x, p.y, 1, reverse && age > 0 ? LEN - t : t);
    }
};

// `LevelBossDeathExploder` de cada bebida: centro y radio.
constexpr float BLAST[3][3] = {{536, -32.7f, 146.17f}, {251.7f, -15.1f, 80.53f}, {334.16f, -195, 100}};

struct Blast
{
    SDL_Renderer *r;
    const Sprite *pages;
    float t;
    uint32_t id; // cuadro en que salio

    // `Effect`: cada una sale girada y volteada al azar.
    void draw(float x, float y, uint32_t who) const
    {
        const SpriteAnimDef &anim = EXPLO_ANIMS[BOSS_EXPLO];
        const SpriteFrame &f = EXPLO_FRAMES[anim.start + pick_anim_frame(anim, t, false)];
        if (!pages[f.page].tex) return;
        const SDL_Rect src{f.x, f.y, f.w, f.h};
        const SDL_FRect dst{to_screen_fx(x) + f.ox, to_screen_fy(y) + f.oy, float(f.w), float(f.h)};
        const SDL_FPoint pivot{float(-f.ox), float(-f.oy)};
        SDL_RenderCopyExF(r, pages[f.page].tex, &src, &dst, 360 * dice(id, who, 5), &pivot,
                          dice(id, who, 6) < .5f ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    }

    // `GetRandomPoint`: Random.Range(-1, 1) entero solo da -1 y 0, asi que siempre cae abajo o a la izquierda.
    void around(uint32_t who) const
    {
        const float dx = dice(id, who, 7) < .5f, dy = dice(id, who, 8) < .5f;
        const float reach = 2 * BLAST[who][2] * dice(id, who, 9) * (dx * dy > 0 ? .7071f : 1.f);
        draw(BLAST[who][0] - dx * reach, BLAST[who][1] - dy * reach, who);
    }
};

// Las que suelta el nucleo. En el K.O. solo marca el momento: en Steam estallan las tres bebidas a la vez.
void explosions(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    const float clock = s.world_time;
    for (const Vfx &fx : s.vfx)
    {
        if (!fx.active || fx.kind != VFX_BOSS_EXPLO) continue;
        const float born = clock - fx.anim_time;
        const Blast blast{r, assets.explo, fx.anim_time, uint32_t(std::max(0.f, born) * 60 + .5f)};
        if (born < g_memory.ko + .1f) blast.draw(fx.x, fx.y, 3);
        else blast.around(0), blast.around(1), blast.around(2);
    }
}
}

void draw_dice_booze(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    isle2::begin(r, s);
    still_camera();
    BoozeView v;
    if (!dice_booze_view(&s, &v)) return;
    g_memory.step(s, v);
    const float now = smooth(v, s);
    isle2::Art art{r, assets.isle2, dice_booze_art::clips, dice_booze_art::frames, now};
    art.hit_tint = true;
    isle2::Art set{r, assets.isle2_bg, dice_booze_bg::clips, dice_booze_bg::frames, now};
#ifdef __PSP__ // sus hojas vienen en trozos
    art.parts = dice_booze_art::parts, art.first = dice_booze_art::first;
    set.parts = dice_booze_bg::parts, set.first = dice_booze_bg::first;
#endif
    const Tavern tavern{set, now};
    const Troop troop{art, v, now, blasting(s)};

    tavern.background();
    tavern.table();
    draw_player_shadow(r, s, assets.cuphead);
    troop.sprays();
    troop.drinks();
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    draw_bullets(r, s, assets.cuphead);
    troop.olives(s.world_time);
    draw_vfx(r, s, assets, false);
    explosions(r, s, assets);
    tavern.put(dice_booze_bg::Front, -19.f, -161.f);
}
