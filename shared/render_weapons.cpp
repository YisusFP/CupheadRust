#include "render_weapons.h"
#include "render_anim.h"
#include "weapons_atlas.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

// Clips de los Animator originales (ver tools/pack_weapons_atlas.py). La rotacion es la del transform en Unity
// (antihorario); SDL rota en sentido horario, por eso el signo. Si el proyectil va hacia la izquierda se voltea en Y
// como hace GetBulletScale (1, lookDirection.x) con los disparos.

namespace
{
Sprite g_pages[WEAPONS_ATLAS_PAGES];
bool g_tried = false;
// LevelHUDWeapon, assets/hud_weapon_N.png: las WEAPON_* y luego las dos del avion.
const uint8_t ICON_PLANE = WEAPON_BOOMERANG + 1, ICONS = ICON_PLANE + 2;
Sprite g_icons[ICONS];
unsigned g_icons_tried = 0;

void ensure_loaded(SDL_Renderer *r)
{
    if (g_tried)
        return;
    g_tried = true;
    for (int i = 0; i < WEAPONS_ATLAS_PAGES; ++i)
    {
        char path[64];
        std::snprintf(path, sizeof(path), "assets/weapons_atlas_%d.png", i);
        g_pages[i] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
}

void draw_frame(SDL_Renderer *r, const SpriteFrame &f, float x, float y, double angle, float scale, bool flip_y)
{
    SDL_Texture *tex = g_pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FPoint pivot = {(float)-f.ox * z, (flip_y ? (float)(f.h + f.oy) : (float)-f.oy) * z};
    const SDL_FRect dst = {x - pivot.x, y - pivot.y, (float)f.w * z, (float)f.h * z};
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, flip_y ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
}
} // namespace

void shade_weapon_shots(Uint8 level)
{
    for (const Sprite &page : g_pages)
        if (page.tex) SDL_SetTextureColorMod(page.tex, level, level, level);
}

#ifdef __PSP__
// Behind by default, in front only for vertical downward fire.
// Sprite playback uses the clip's actual key times and holds its final key.
static void draw_spark(SDL_Renderer *r,const WeaponShotView& s){
    const int clips[]={WA_MUZZLE_SPREAD,WA_MUZZLE_HOMING,WA_MUZZLE_BOUNCER,WA_MUZZLE_CHARGE,WA_MUZZLE_BOOMERANG};
    const auto& a=WEAPONS_ANIMS[clips[s.kind-FX_MUZZLE_SPREAD]];
    int index=int(s.t*(s.kind==FX_MUZZLE_HOMING?24.f:20.f)+0.0001f);
    if(index>=a.count)index=a.count-1;
    const float rad = s.rot * 3.14159265f / 180.0f;
    const bool left = std::cos(rad) < -0.01f;
    draw_frame(r,WEAPONS_FRAMES[a.start+index],to_screen_fx(s.x),to_screen_fy(s.y),-(double)s.rot,1.f,left);
}
static bool muzzle(const WeaponShotView& s){
    return s.kind>=FX_MUZZLE_SPREAD && s.kind<=FX_MUZZLE_BOOMERANG;
}
#ifdef CUPHEAD_PSP_OPT
// The tree draws sparks and bullets in two passes, with no simulation
// step in between. The first pass always refreshes the snapshot.
static WeaponShotView treeShots[96];
static const GameState* sparkOwner;
static int treeShotCount;
#endif
void draw_psp_sparks(SDL_Renderer *r,const GameState& state){
#ifdef CUPHEAD_PSP_OPT
    auto& shots=treeShots;
    sparkOwner=state.level_id==LEVEL_TREE ? &state : nullptr;
    const int n=treeShotCount=game_weapon_shots(&state,shots,96);
#else
    WeaponShotView shots[96];
    const int n=game_weapon_shots(&state,shots,96);
#endif
    for(int i=0;i<n;++i)if(muzzle(shots[i]) && !(shots[i].sub&4)){
        ensure_loaded(r);
        draw_spark(r,shots[i]);
    }
}
#endif
void draw_weapon_shots(SDL_Renderer *r, const GameState &state)
{
#ifdef CUPHEAD_PSP_OPT
    auto& shots=treeShots;
    const int n = sparkOwner==&state && state.level_id==LEVEL_TREE
        ? treeShotCount : game_weapon_shots(&state, shots, 96);
    sparkOwner=nullptr;
#else
    WeaponShotView shots[96];
    const int n = game_weapon_shots(&state, shots, 96);
#endif
    if (n <= 0)
        return;
    ensure_loaded(r);
    for (int i = 0; i < n; ++i)
    {
        WeaponShotView s = shots[i];
#ifdef __PSP__
        if(muzzle(s)){
            if(s.sub&4)draw_spark(r,s);
            continue;
        }
#endif
        if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
        {
            static WeaponShotView pshots[96];
            static const GameState *cached_prev = nullptr;
            static int pn = 0;
            if (cached_prev != g_prev_game_state || i == 0)
            {
                cached_prev = g_prev_game_state;
                pn = game_weapon_shots(g_prev_game_state, pshots, 96);
            }
            float best_d2 = 100.0f * 100.0f;
            int best_j = -1;
            for (int j = 0; j < pn; ++j)
            {
                if (pshots[j].kind == s.kind && pshots[j].sub == s.sub)
                {
                    const float dx = s.x - pshots[j].x;
                    const float dy = s.y - pshots[j].y;
                    const float d2 = dx * dx + dy * dy;
                    if (d2 < best_d2)
                    {
                        best_d2 = d2;
                        best_j = j;
                    }
                }
            }
            if (best_j >= 0)
            {
                s.x = pshots[best_j].x + (s.x - pshots[best_j].x) * g_render_alpha;
                s.y = pshots[best_j].y + (s.y - pshots[best_j].y) * g_render_alpha;
            }
        }
        int anim = -1;
        bool rotates = true;
        // The packed view changes indices when an unrelated projectile dies.
        // Keep a stable clock for loops without their own age.
        float t = s.t;
        if (s.kind == SHOT_CHARGE || s.kind == SHOT_BOUNCER || s.kind == SHOT_BOUNCER_EX ||
            s.kind == SHOT_BOOMERANG || s.kind == SHOT_SPREAD_EX)
            t = state.world_time;
        switch (s.kind)
        {
#ifdef __PSP__
            // Use the centre projectile's existing clip for the whole fan.
            // Age is derived from travel distance; snap to simulation ticks
            // so small float differences cannot split one volley across frames.
            case SHOT_SPREAD:
                anim = WA_SPREAD_LARGE;
                t = (float)(int)(s.t * 60.0f + 0.5f) / 60.0f;
                break;
#else
            case SHOT_SPREAD: anim = s.sub ? WA_SPREAD_LARGE : WA_SPREAD_SMALL; break;
#endif
            case SHOT_SPREAD_EX: anim = WA_SPREAD_EX; break;
            case SHOT_CHARGE: anim = s.sub ? WA_CHARGE_FULL : WA_CHARGE_SMALL; break;
            case SHOT_CHARGE_EX: anim = WA_CHARGE_EX; rotates = false; break;
            case SHOT_HOMING:
                // anim_homing_basic_loop corre a velocidad 0: cada bala conserva su cuadro de spawn sin cambiar al morir vecinas
                anim = WA_HOMING;
                {
                    const int spawn_seed = (int)std::lround((state.world_time - s.t) * 60.0f);
                    const int hidx = ((spawn_seed % 8) + 8) % 8;
                    t = (float)hidx / WEAPONS_ANIMS[WA_HOMING].fps;
                }
                break;
            case SHOT_HOMING_EX: anim = WA_HOMING_EX; break;
            case SHOT_BOUNCER: anim = WA_BOUNCER; break;
            case SHOT_BOUNCER_EX: anim = WA_BOUNCER_EX; break;
            case SHOT_BOOMERANG: anim = WA_BOOMERANG; break;
            case SHOT_BOOMERANG_EX: anim = s.sub ? WA_BOOMERANG_EX_DIE : WA_BOOMERANG_EX; rotates = false; break;
            case SHOT_CHARGE_FX: anim = s.sub ? WA_CHARGE_FX_FULL : WA_CHARGE_FX; rotates = false; break;
            // Efectos (core/src/weapons/fx.rs): t es el tiempo desde que nacieron
            case FX_MUZZLE_SPREAD: anim = WA_MUZZLE_SPREAD; t = s.t; break;
            case FX_MUZZLE_HOMING: anim = WA_MUZZLE_HOMING; t = s.t; break;
            case FX_MUZZLE_BOUNCER: anim = WA_MUZZLE_BOUNCER; t = s.t; break;
            case FX_MUZZLE_CHARGE: anim = WA_MUZZLE_CHARGE; t = s.t; break;
            case FX_MUZZLE_BOOMERANG: anim = WA_MUZZLE_BOOMERANG; t = s.t; break;
#ifdef __PSP__
            case FX_SPREAD_HIT:
            case FX_SPREAD_HIT_LARGE: anim = WA_SPREAD_HIT_LARGE; t = s.t; break;
            case FX_SPREAD_DIST:
            case FX_SPREAD_DIST_LARGE: anim = WA_SPREAD_DIST_LARGE; t = s.t; break;
#else
            case FX_SPREAD_HIT: anim = WA_SPREAD_HIT; t = s.t; break;
            case FX_SPREAD_HIT_LARGE: anim = WA_SPREAD_HIT_LARGE; t = s.t; break;
            case FX_SPREAD_DIST: anim = WA_SPREAD_DIST; t = s.t; break;
            case FX_SPREAD_DIST_LARGE: anim = WA_SPREAD_DIST_LARGE; t = s.t; break;
#endif
            case FX_SPREAD_EX_DIE: anim = WA_SPREAD_EX_DIE; t = s.t; break;
            case FX_CHARGE_DIE: anim = WA_CHARGE_DIE; t = s.t; break;
            case FX_CHARGE_DIE_FULL: anim = WA_CHARGE_DIE_FULL; t = s.t; break;
            case FX_HOMING_DIE: anim = WA_HOMING_DIE; t = s.t; break;
            case FX_HOMING_EX_DIE: anim = WA_HOMING_EX_DIE; t = s.t; break;
            case FX_BOUNCER_DIE: anim = WA_BOUNCER_DIE; t = s.t; rotates = false; break;
            case FX_BOUNCER_EX_EXPLODE: anim = WA_BOUNCER_EX_EXPLODE; t = s.t; rotates = false; break;
            case FX_BOOMERANG_DIE: anim = WA_BOOMERANG_DIE; t = s.t; rotates = false; break;
            default: break;
        }
        if (anim < 0)
            continue;
        const SpriteAnimDef &a = WEAPONS_ANIMS[anim];
        const SpriteFrame &f = WEAPONS_FRAMES[a.start + pick_anim_frame(a, t, false)];
        const float rad = s.rot * 3.14159265f / 180.0f;
        const bool left = rotates && std::cos(rad) < -0.01f;
        draw_frame(r, f, to_screen_fx(s.x), to_screen_fy(s.y), rotates ? -(double)s.rot : 0.0, s.scale, left);
        if (s.kind == SHOT_CHARGE_FX)
        {
            // segunda capa del Charging_Effect: chispas
            const SpriteAnimDef &z = WEAPONS_ANIMS[s.sub ? WA_CHARGE_ZAPS_FULL : WA_CHARGE_ZAPS];
            draw_frame(r, WEAPONS_FRAMES[z.start + pick_anim_frame(z, t, false)], to_screen_fx(s.x), to_screen_fy(s.y), 0.0,
                       s.scale, false);
        }
    }
}

static Sprite &weapon_icon(SDL_Renderer *r, uint8_t w)
{
    if (!(g_icons_tried & (1u << w)))
    {
        g_icons_tried |= 1u << w;
        char path[32];
        std::snprintf(path, sizeof(path), "assets/hud_weapon_%d.png", w);
        g_icons[w] = load_sprite(r, path, SDL_BLENDMODE_BLEND);
    }
    return g_icons[w];
}

#ifdef __PSP__
// En la pantalla de carga: que el primer cambio de arma no lea la tarjeta en plena pelea.
void warm_weapon_icons(SDL_Renderer *r, const GameState &state)
{
    extern void warm_page(Sprite);
    if (game_plane_weapon(&state) >= 0)
    {
        warm_page(weapon_icon(r, ICON_PLANE));
        warm_page(weapon_icon(r, ICON_PLANE + 1));
        return;
    }
    if (state.weapon_secondary > WEAPON_BOOMERANG || state.weapon_primary > WEAPON_BOOMERANG)
        return; // sin segunda arma no hay cambio
    warm_page(weapon_icon(r, state.weapon_primary));
    warm_page(weapon_icon(r, state.weapon_secondary));
}
#endif

namespace
{
struct WeaponIcon
{
    uint8_t w = 0;
    float born = -100.0f, out = 1e9f; // out: cuando lo echa el siguiente (LevelHUDWeapon.Out)
};

// weaponRoot (Level_HUD.prefab) esta 1 px bajo el centro de la tarjeta y su Mask esconde lo que queda por debajo.
void draw_icon(SDL_Renderer *r, const WeaponIcon &icon, float now, float card_cx, float card_top, float scale)
{
    const float e = now - icon.born, fast = now - icon.out;
    if (e < 0.0f || e > 2.4f || fast > 0.05f)
        return;
    float y; // localPosition.y de LevelHUDWeapon
    if (fast >= 0.0f)
        y = -10.0f - 70.0f * (1.0f - std::cos(fast / 0.05f * 1.5707963f));
    else if (e < 0.2f)
        y = -80.0f + 70.0f * std::sin(e / 0.2f * 1.5707963f);
    else if (e < 2.2f)
        y = -10.0f;
    else
        y = -10.0f - 70.0f * (1.0f - std::cos((e - 2.2f) / 0.2f * 1.5707963f));
    SDL_Texture *tex = weapon_icon(r, icon.w).tex;
    if (!tex)
        return;
    const float top = card_top - (y + 63.0f) * scale; // 80x80 con el pivote abajo; en reposo asoma 53 px
    const int shown = std::min(80, (int)((card_top + 17.0f * scale - top) / scale + 0.5f));
    if (shown <= 0)
        return;
    const SDL_Rect src = {80 * ((int)(e * 12.0f) % 3), 0, 80, shown};
    const SDL_FRect dst = {card_cx - 40.0f * scale, top, 80.0f * scale, (float)shown * scale};
    SDL_RenderCopyF(r, tex, &src, &dst);
}
} // namespace

// LevelHUDWeapon: al cambiar de arma el icono sube detras de la tarjeta de vida (-80 -> -10 en 0.2 s, easeOutSine),
// espera 2 s y baja en 0.2 s (easeInSine). Si llega otro, el anterior baja en 0.05 s. scale: tamano del marcador
// respecto a 1280x720.
void draw_weapon_switch_icon(SDL_Renderer *r, const GameState &state, float card_cx, float card_top, float scale)
{
    static int last = -1;
    static WeaponIcon now, before;
    static float last_time = 0.0f;
    const int plane = game_plane_weapon(&state); // en avion cuentan los cambios: encogerse cambia de arma sin avisar
    const uint8_t w = plane >= 0 ? ICON_PLANE + (plane & 1)
                                 : state.weapon_slot ? state.weapon_secondary : state.weapon_primary;
    const int key = plane >= 0 ? 256 + plane : w;
    const float t = state.world_time;
    if (t < last_time || last < 0)
    {
        last = key; // reinicio de nivel: sin animacion
        now = before = WeaponIcon();
    }
    last_time = t;
    if (key != last)
    {
        before = now;
        if (t - before.born < 2.2f)
            before.out = t; // el que ya iba de salida sigue a su paso
        now = WeaponIcon();
        now.w = w;
        if (w < ICONS)
            now.born = t;
        last = key;
    }
    draw_icon(r, before, t, card_cx, card_top, scale);
    draw_icon(r, now, t, card_cx, card_top, scale);
}

void render_weapons_free()
{
    for (Sprite &p : g_pages)
        free_sprite(p);
    for (Sprite &p : g_icons)
        free_sprite(p);
    g_icons_tried = 0;
    g_tried = false;
}
