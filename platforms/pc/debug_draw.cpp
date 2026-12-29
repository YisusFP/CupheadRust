#include "debug_draw.h"
#include "custom_art.h"
#include "render.h"
#include "greybox.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

static constexpr float DEVIL_PLATFORM_X[MAX_DEVIL_PLATS] = {-697.0f, -372.0f, 7.0f, 350.0f, 640.0f};

static void draw_circle(SDL_Renderer *r, int cx, int cy, float rad_px, Uint8 cr, Uint8 cg, Uint8 cb)
{
    static bool lut_init = false;
    static float cos_lut[29];
    static float sin_lut[29];
    if (!lut_init)
    {
        for (int i = 0; i <= 28; i++)
        {
            float a = (2.0f * 3.14159265f * (float)i) / 28.0f;
            cos_lut[i] = std::cos(a);
            sin_lut[i] = std::sin(a);
        }
        lut_init = true;
    }

    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int i = 0; i < 28; i++)
    {
        SDL_RenderDrawLine(r, cx + (int)(cos_lut[i] * rad_px), cy + (int)(sin_lut[i] * rad_px),
                           cx + (int)(cos_lut[i + 1] * rad_px), cy + (int)(sin_lut[i + 1] * rad_px));
    }
}

static void draw_rotated_box(SDL_Renderer *r, float cx, float cy, float hw, float hh,
                             float fx, float fy, Uint8 cr, Uint8 cg, Uint8 cb)
{
    float rx = -fy, ry = fx;
    float wx[4] = {cx + fx * hw + rx * hh, cx + fx * hw - rx * hh, cx - fx * hw - rx * hh, cx - fx * hw + rx * hh};
    float wy[4] = {cy + fy * hw + ry * hh, cy + fy * hw - ry * hh, cy - fy * hw - ry * hh, cy - fy * hw + ry * hh};
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int i = 0; i < 4; i++)
    {
        int j = (i + 1) & 3;
        SDL_RenderDrawLine(r, to_screen_x(wx[i]), to_screen_y(wy[i]),
                           to_screen_x(wx[j]), to_screen_y(wy[j]));
    }
}

// Formas del core `[tipo, x, y, a, b, angulo]` (blimp_debug_shapes / flower_debug_shapes / slime_debug_shapes):
// 0 circulo / 1 caja del jefe que recibe disparos (amarillo), 2 caja / 3 circulo que dana (rojo),
// 4 circulo de parry (magenta), 5 plataforma (azul, Flower y Ranas: `platforms`; con b > 0 es caja de alto b
// bajo la cara superior y) o circulo sin dano ni
// receptor (gris), 6 caja girada que dana, 7 avion del jugador (verde), 8 caja / 9 circulo de proyectil
// del jugador (cian), 10 caja de parry (magenta) y 11 caja / 12 circulo que frena balas sin recibir dano (gris).
// Un collider que recibe y dana llega dos veces (amarillo y luego rojo encima).
static void draw_core_shapes(SDL_Renderer *r, const float (*sh)[6], uint32_t n, bool platforms)
{
    for (uint32_t i = 0; i < n; ++i)
    {
        const int k = (int)sh[i][0];
        const float x = sh[i][1], y = sh[i][2], a = sh[i][3], b = sh[i][4];
        Uint8 cr = 255, cg = 60, cb = 60; // peligro: rojo
        if (k <= 1)
            cr = 255, cg = 255, cb = 0; // jefe: amarillo
        else if (k == 4 || k == 10)
            cr = 255, cg = 80, cb = 220; // parry: magenta
        else if (k == 11 || k == 12)
            cr = 160, cg = 160, cb = 160; // detiene balas sin recibir dano: gris
        else if (k == 5 && platforms)
            cr = 80, cg = 120, cb = 255; // plataforma: azul
        else if (k == 5)
            cr = 160, cg = 160, cb = 160; // collider sin dano ni receptor: gris
        else if (k == 7)
            cr = 80, cg = 255, cb = 80; // avion jugador: verde
        else if (k == 8 || k == 9)
            cr = 80, cg = 230, cb = 255; // proyectiles / super jugador: cian
        if (k == 0 || k == 3 || k == 4 || k == 9 || k == 12 || (k == 5 && !platforms))
        {
            const int px = to_screen_x(x);
            draw_circle(r, px, to_screen_y(y), (float)(to_screen_x(x + a) - px), cr, cg, cb);
        }
        else if (k == 6 || ((k == 1 || k == 11) && sh[i][5] != 0.0f))
            draw_rotated_box(r, x, y, a, b, std::cos(sh[i][5]), std::sin(sh[i][5]), cr, cg, cb);
        else if (k == 5 && b > 0.0f)
        {
            // plataforma con alto (Flower: BoxCollider2D 140x20): caja de la cara superior hacia abajo
            const int l = to_screen_x(x - a), t = to_screen_y(y);
            draw_box(r, l, t, to_screen_x(x + a) - l, to_screen_y(y - b) - t, cr, cg, cb);
            draw_rect(r, l, t, to_screen_x(x + a) - l, 2, cr, cg, cb);
        }
        else if (k == 5)
        {
            const int l = to_screen_x(x - a), t = to_screen_y(y);
            draw_rect(r, l, t, to_screen_x(x + a) - l, 3, cr, cg, cb);
        }
        else
        {
            const int l = to_screen_x(x - a), t = to_screen_y(y + b);
            draw_box(r, l, t, to_screen_x(x + a) - l, to_screen_y(y - b) - t, cr, cg, cb);
        }
    }
}

void draw_debug_overlay(SDL_Renderer *r, const GameState &state)
{
    if (state.level_id == LEVEL_BLIMP)
    {
        float sh[96][6];
        const uint32_t n = blimp_debug_shapes(&state, sh, 96);
        draw_core_shapes(r, sh, n, false);
        if (state.enemy.hp > 0.0f && state.enemy.max_hp > 0.0f)
        {
            const int left = to_screen_x(-100.0f), w = 200;
            draw_rect(r, left, 12, w, 5, 40, 40, 40);
            draw_rect(r, left, 12, (int)(w * (state.enemy.hp / state.enemy.max_hp)), 5, 80, 220, 80);
        }
        return;
    }

    if (level_is_palace(state.level_id))
    {
        float sh[DICE_MAX_SHAPES][6];
        draw_core_shapes(r, sh, dice_debug_shapes(&state, sh, DICE_MAX_SHAPES), true);
        if (level_is_palace_plane(state.level_id))
            return; // el avion ya va entre las formas
    }

    if (state.level_id == LEVEL_CUSTOM && draw_custom_boxes(r, state))
        return; // en avion no hay caja de Cuphead a pie

    if (state.level_id >= LEVEL_CIRCUS && state.level_id <= LEVEL_HARBOUR)
    {
        // Suelo y plataformas (azul), paredes y techos (gris), dano (rojo) y campanas, blancos y trampolin (verde).
        float sh[256][6];
        const uint32_t n = state.level_id == LEVEL_MOUNTAIN ? mountain_debug_shapes(&state, sh, 256)
                           : state.level_id == LEVEL_FUNHOUSE ? funhouse_debug_shapes(&state, sh, 256)
                           : state.level_id == LEVEL_HARBOUR ? harbour_debug_shapes(&state, sh, 256)
                                                             : circus_debug_shapes(&state, sh, 256);
        for (uint32_t i = 0; i < n; ++i)
        {
            const int kind = (int)sh[i][0];
            const bool ground = kind == 5, hurt = kind == 12, other = kind == 13;
            draw_rotated_box(r, sh[i][1], sh[i][2], sh[i][3], sh[i][4], std::cos(sh[i][5]), std::sin(sh[i][5]),
                             ground || other ? 80 : hurt ? 255 : 160, other ? 220 : ground ? 120 : hurt ? 70 : 160,
                             ground ? 255 : hurt || other ? 70 : 160);
        }
    }

    if (state.level_id == LEVEL_FOREST || state.level_id == LEVEL_TREE)
    {
        // Geometria del nivel: suelo y plataformas (azul), paredes y techos (gris); cajas giradas.
        float sh[224][6];
        const uint32_t n = state.level_id == LEVEL_FUNHOUSE ? funhouse_debug_shapes(&state, sh, 224)
                         : state.level_id == LEVEL_TREE     ? tree_debug_shapes(&state, sh, 224)
                                                            : forest_debug_shapes(&state, sh, 160);
        for (uint32_t i = 0; i < n; ++i)
        {
            const bool ground = sh[i][0] == 5.0f;
            if (sh[i][0] == 12.0f) // enemigo de Funhouse Frazzle
            {
                draw_rotated_box(r, sh[i][1], sh[i][2], sh[i][3], sh[i][4], 1.0f, 0.0f, 255, 60, 60);
                continue;
            }
            draw_rotated_box(r, sh[i][1], sh[i][2], sh[i][3], sh[i][4], std::cos(sh[i][5]), std::sin(sh[i][5]),
                             ground ? 80 : 160, ground ? 120 : 160, ground ? 255 : 160);
        }
    }

    // Hitbox exacta de Cuphead (verde) y círculo de parry (magenta)
    float pcy, phh;
    if (state.dash_timer > 0.0f || state.ducking)
    {
        pcy = state.y + 25.0f;
        phh = 17.5f;
    }
    else if (!state.grounded)
    {
        pcy = state.y + 57.0f;
        phh = 25.0f;
    }
    else
    {
        pcy = state.y + 62.0f;
        phh = 52.5f;
    }
    FunhouseView fun;
    if (state.level_id == LEVEL_FUNHOUSE && funhouse_view(&state, &fun) && fun.gravity_reversed)
        pcy = 2.0f * state.y - pcy; // colgado del techo
    int pl = to_screen_x(state.x - 25.0f), pt = to_screen_y(pcy + phh);
    int pw = to_screen_x(state.x + 25.0f) - pl, ph = to_screen_y(pcy - phh) - pt;
    draw_box(r, pl, pt, pw, ph, 80, 255, 80);

    if (state.parry_timer > 0.0f)
    {
        int pcx = to_screen_x(state.x);
        int pcy_px = to_screen_y(pcy);
        float pr_px = (float)(to_screen_x(state.x + 70.0f) - pcx);
        draw_circle(r, pcx, pcy_px, pr_px, 255, 80, 220);
    }

    if (state.level_id == LEVEL_SLIME)
    {
        // Posicion de la barra de vida: encima del cuerpo segun la forma actual.
        const SlimeState &s = state.slime;
        float cx = state.enemy.x;
        float cy, rad;
        if (s.mode == SLIME_MODE_TOMB)
        {
            cy = s.tomb_y + 170.0f;
            rad = 100.0f;
        }
        else if (s.mode == SLIME_MODE_BIG)
        {
            cy = state.enemy.y + 130.0f;
            rad = 160.0f;
        }
        else
        {
            cy = state.enemy.y + 75.0f;
            rad = 80.0f;
        }
        // Colliders reales del core este cuadro (anim_cols + hitboxes.rs): circulos del cuerpo que viajan con el
        // puno, caja raiz del Goopy grande, ArmCollider (amarillo: solo recibe disparos), cuerpo aplastado r 160,
        // signos `?` (magenta) y lapida (TOMB_CLIPS[2] al golpear; roja solo con tomb_damage, gris sin receptor).
        float sh[16][6];
        const uint32_t n = slime_debug_shapes(&state, sh, 16);
        draw_core_shapes(r, sh, n, false);
        if (state.enemy.hp > 0.0f && state.enemy.max_hp > 0.0f)
        {
            int left = to_screen_x(cx - rad);
            int top = std::max(8, to_screen_y(cy + rad) - 10);
            int w = to_screen_x(cx + rad) - left;
            draw_rect(r, left, top, w, 5, 40, 40, 40);
            int hp_w = std::max(0, (int)(w * (state.enemy.hp / state.enemy.max_hp)));
            draw_rect(r, left, top, hp_w, 5, 80, 220, 80);
        }
        return;
    }

    if (state.level_id == LEVEL_DEVIL)
    {
        const DevilState &d = state.devil;
        const Enemy &e = state.enemy;
        if (d.underground)
        {
            for (int p = 0; p < MAX_DEVIL_PLATS; p++)
            {
                if (d.plats[p].state_id == 5)
                    continue;
                // BoxCollider2D de Devil_Platform > Sprite: offset (7.8, 0), 240 x 66.43 centrada en plats[p].y
                const float cx = DEVIL_PLATFORM_X[p] + 7.8f;
                int l = to_screen_x(cx - 120.0f), r_x = to_screen_x(cx + 120.0f);
                int ty = to_screen_y(d.plats[p].y + 33.215f);
                draw_box(r, l, ty, r_x - l, to_screen_y(d.plats[p].y - 33.215f) - ty, 80, 120, 255);
            }
            // Cajas de las pupilas (BoxCollider2D + CollisionChild): siguen el clip de la cabeza.
            for (uint32_t i = 0; i < 2; ++i)
            {
                float box[4];
                if (!devil_debug_giant_box(&state, i, &box))
                    continue;
                const int left = to_screen_x(box[0] - box[2]);
                const int top = to_screen_y(box[1] + box[3]);
                draw_box(r, left, top, to_screen_x(box[0] + box[2]) - left,
                         to_screen_y(box[1] - box[3]) - top, 255, 255, 0);
            }
            constexpr uint32_t contact_slots = MAX_DEVIL_HAZARDS + MAX_DEVIL_HANDS + MAX_DEVIL_SWOOPERS;
            for (uint32_t i = 0; i < contact_slots; ++i)
            {
                float bounds[4];
                const uint8_t shape = devil_debug_underground_contact(&state, i, &bounds);
                if (shape == 1)
                {
                    const int x = to_screen_x(bounds[0]);
                    const float radius = static_cast<float>(to_screen_x(bounds[0] + bounds[2]) - x);
                    draw_circle(r, x, to_screen_y(bounds[1]), radius, 255, 96, 56);
                }
                else if (shape == 2)
                {
                    const int left = to_screen_x(bounds[0] - bounds[2]);
                    const int top = to_screen_y(bounds[1] + bounds[3]);
                    draw_box(r, left, top, to_screen_x(bounds[0] + bounds[2]) - left,
                             to_screen_y(bounds[1] - bounds[3]) - top, 255, 96, 56);
                }
            }

            int hb_l = to_screen_x(-200.0f), hb_t = to_screen_y(280.0f);
            int hb_w = to_screen_x(200.0f) - hb_l;
            draw_rect(r, hb_l, hb_t, hb_w, 6, 40, 40, 40);
            int hp_w = (int)(hb_w * (e.hp / e.max_hp));
            draw_rect(r, hb_l, hb_t, hp_w < 0 ? 0 : hp_w, 6, 240, 80, 80);
            return;
        }
        // Dragon: cajas giradas que siguen al cuerpo (las alineadas 4..14 solo sirven al greybox).
        for (uint32_t i = 0; i < DEVIL_DRAGON_BOXES; ++i)
        {
            float c[8];
            if (!devil_debug_dragon_obb(&state, i, &c))
                continue;
            SDL_SetRenderDrawColor(r, 255, 120, 60, 255);
            for (int k = 0; k < 4; ++k)
            {
                const int j = (k + 1) & 3;
                SDL_RenderDrawLine(r, to_screen_x(c[k * 2]), to_screen_y(c[k * 2 + 1]),
                                   to_screen_x(c[j * 2]), to_screen_y(c[j * 2 + 1]));
            }
        }
        for (uint32_t i = 0; i < DEVIL_THRONE_MOVING_BOXES; ++i)
        {
            if (i >= 4 && i < 4 + DEVIL_DRAGON_BOXES)
                continue;
            float box[4];
            if (!devil_debug_throne_box(&state, i, &box))
                continue;
            const int left = to_screen_x(box[0] - box[2]);
            const int top = to_screen_y(box[1] + box[3]);
            draw_box(r, left, top, to_screen_x(box[0] + box[2]) - left,
                     to_screen_y(box[1] - box[3]) - top, 255, 120, 60);
        }
        float head[3];
        if (devil_debug_head_circle(&state, &head))
        {
            float r_px = (float)(to_screen_x(head[0] + head[2]) - to_screen_x(head[0]));
            draw_circle(r, to_screen_x(head[0]), to_screen_y(head[1]), r_px, 255, 255, 0);
            int left = to_screen_x(head[0] - 80.0f);
            int top = to_screen_y(head[1] + 80.0f);
            int w = to_screen_x(head[0] + 80.0f) - left;
            draw_rect(r, left, top - 10, w, 5, 40, 40, 40);
            int hp_w = (int)(w * (e.hp / e.max_hp));
            draw_rect(r, left, top - 10, hp_w < 0 ? 0 : hp_w, 5, 240, 80, 80);
        }
        float spider[4];
        const uint8_t spider_shape = devil_debug_spider_collider(&state, &spider);
        if (spider_shape == 1)
        {
            const int x = to_screen_x(spider[0]);
            const float radius = static_cast<float>(to_screen_x(spider[0] + spider[2]) - x);
            draw_circle(r, x, to_screen_y(spider[1]), radius, 255, 220, 0);
        }
        else if (spider_shape == 2)
        {
            const int left = to_screen_x(spider[0] - spider[2]);
            const int top = to_screen_y(spider[1] + spider[3]);
            draw_box(r, left, top, to_screen_x(spider[0] + spider[2]) - left,
                     to_screen_y(spider[1] - spider[3]) - top, 255, 220, 0);
        }
        for (int i = 0; i < MAX_DEVIL_IMPS; i++)
        {
            const DevilImp &imp = state.devil.imps[i];
            if (imp.active && imp.foreground)
            {
                float icx = imp.x + 120.0f * (float)imp.dir;
                float icy = imp.y - 70.0f;
                int il = to_screen_x(icx - 25.0f), it = to_screen_y(icy + 70.0f);
                draw_box(r, il, it, to_screen_x(icx + 25.0f) - il, to_screen_y(icy - 70.0f) - it, 255, 140, 0);
            }
        }
        for (int i = 0; i < MAX_DEVIL_FLAMES; i++)
        {
            const DevilFlame &fl = state.devil.flames[i];
            if (fl.active && !fl.parried_hidden && fl.phase > 0)
            {
                float rad = (fl.kind == 0) ? 28.0f : 24.0f;
                float r_px = (float)(to_screen_x(fl.x + rad) - to_screen_x(fl.x));
                draw_circle(r, to_screen_x(fl.x), to_screen_y(fl.y), r_px,
                            fl.parryable ? 255 : 255, fl.parryable ? 80 : 120, fl.parryable ? 220 : 40);
            }
        }
        return;
    }

    if (state.level_id == LEVEL_FROGS)
    {
        // Ribby & Croaks: ranas (amarillo si reciben dano, gris si solo frenan balas), contacto y proyectiles
        // (rojo), bolas rosas / palanca / ParryBox del oni (magenta) y tapas de las plataformas (azul).
        float sh[96][6];
        const uint32_t n = frogs_debug_shapes(&state, sh, 96);
        draw_core_shapes(r, sh, n, true);
        const Enemy &fe = state.enemy;
        if (fe.hp > 0.0f && fe.max_hp > 0.0f)
        {
            const int left = to_screen_x(-100.0f), w = 200;
            draw_rect(r, left, 12, w, 5, 40, 40, 40);
            draw_rect(r, left, 12, (int)(w * (fe.hp / fe.max_hp)), 5, 80, 220, 80);
        }
        return;
    }

    if (state.level_id == LEVEL_FLOWER)
    {
        // Cagney Carnation: formas reales del core (tipo 0/1 jefe, 2/3 danan, 4 parry, 5 plataforma, 6 caja girada)
        float sh[64][6];
        const uint32_t n = flower_debug_shapes(&state, sh, 64);
        draw_core_shapes(r, sh, n, true);
        const Enemy &fe = state.enemy;
        if (fe.hp > 0.0f && fe.max_hp > 0.0f)
        {
            const int left = to_screen_x(-100.0f), w = 200;
            draw_rect(r, left, 12, w, 5, 40, 40, 40);
            draw_rect(r, left, 12, (int)(w * (fe.hp / fe.max_hp)), 5, 80, 220, 80);
        }
        return;
    }

    // Hitbox y barra de vida del jefe (solo visibles en modo debug F1 / H)
    bool carrot_in_ready = (state.enemy.phase == 2 && state.enemy.anim_id == 4 && state.enemy.anim_time >= 0.9583333f);
    bool boss_vuln = state.enemy.alive && (state.enemy.anim_id != 4 || carrot_in_ready) && state.enemy.anim_id != 5 && state.enemy.anim_id != 7;
    if (boss_vuln)
    {
        const Enemy &e = state.enemy;
        if (e.phase >= 1)
        {
            float r_px = (float)(to_screen_x(e.x + e.half_w) - to_screen_x(e.x));
            draw_circle(r, to_screen_x(e.x), to_screen_y(e.y), r_px, 255, 255, 0);
        }
        else
        {
            int el = to_screen_x(e.x - e.half_w), et = to_screen_y(e.y + e.half_h);
            int ew = to_screen_x(e.x + e.half_w) - el, eh = to_screen_y(e.y - e.half_h) - et;
            draw_box(r, el, et, ew, eh, 255, 255, 0);
        }

        if (e.hp > 0.0f && e.max_hp > 0.0f)
        {
            int left = to_screen_x(e.x - e.half_w);
            int top = to_screen_y(e.y + e.half_h);
            int w = to_screen_x(e.x + e.half_w) - left;
            draw_rect(r, left, top - 10, w, 5, 40, 40, 40);
            int hp_w = (int)(w * (e.hp / e.max_hp));
            if (hp_w < 0)
                hp_w = 0;
            draw_rect(r, left, top - 10, hp_w, 5, 80, 220, 80);
        }
    }

    if (state.veggies.radish.active && !state.veggies.radish.dead)
    {
        float off_x = (state.veggies.radish.facing < 0) ? -0.3f : 0.3f;
        float rcx = state.veggies.radish.x + off_x;
        float rcy = state.veggies.radish.y - 24.8f;
        int rl = to_screen_x(rcx - 53.05f), rt = to_screen_y(rcy + 58.585f);
        int rw = to_screen_x(rcx + 53.05f) - rl, rh = to_screen_y(rcy - 58.585f) - rt;
        draw_box(r, rl, rt, rw, rh, 255, 200, 0);
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active || eb.kind == 4)
            continue;
        Uint8 cr = 255, cg = eb.parryable ? 80 : 60, cb = eb.parryable ? 220 : 60;
        if (eb.kind == 2)
        {
            float spd = std::sqrt(eb.vx * eb.vx + eb.vy * eb.vy);
            float fx = (spd > 1.0f) ? (eb.vx / spd) : 0.0f;
            float fy = (spd > 1.0f) ? (eb.vy / spd) : -1.0f;
            draw_rotated_box(r, eb.x + 15.0f * fx, eb.y + 15.0f * fy, 50.0f, 25.0f, fx, fy, cr, cg, cb);
        }
        else
        {
            bool intro_ring = (eb.kind == 3 && eb.anim_time < 0.25f);
            float cx = (eb.kind == 3 && !intro_ring) ? (eb.x - 5.0f) : eb.x;
            float cy = (eb.kind == 1) ? (eb.y - 13.0f) : (eb.kind == 3 && !intro_ring) ? (eb.y + 3.0f) : eb.y;
            float rad = (eb.kind == 0) ? 50.0f
                      : (eb.kind == 1) ? 20.0f
                                       : (intro_ring ? (10.0f + 120.0f * eb.anim_time) : 60.0f);
            int px = to_screen_x(cx);
            draw_circle(r, px, to_screen_y(cy), (float)(to_screen_x(cx + rad) - px), cr, cg, cb);
        }
    }
}

namespace {

void greybox_rect(SDL_Renderer *r, float x, float y, float half_w, float half_h, SDL_Color color)
{
    const int left = to_screen_x(x - half_w);
    const int top = to_screen_y(y + half_h);
    draw_rect(r, left, top, to_screen_x(x + half_w) - left,
              to_screen_y(y - half_h) - top, color.r, color.g, color.b);
}

void draw_greybox(SDL_Renderer *r, const GameState &state, bool hitboxes)
{
    const DevilState &boss = state.devil;
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = boss.cam_y_off + state.shake_y;
    g_cam_zoom = boss.cam_zoom;
    const SDL_Color surface = {68, 82, 99, 255};
    const SDL_Color neutral = {126, 142, 160, 255};
    const SDL_Color player = {54, 181, 210, 255};
    const SDL_Color shot = {154, 226, 242, 255};
    const SDL_Color danger = {194, 94, 63, 255};
    const SDL_Color pink = {222, 100, 178, 255};

    SDL_SetRenderDrawColor(r, 24, 28, 36, 255);
    SDL_RenderClear(r);
    if (boss.underground)
    {
        for (int i = 0; i < MAX_DEVIL_PLATS; ++i)
            if (boss.plats[i].state_id != 5)
                greybox_rect(r, DEVIL_PLATFORM_X[i], boss.plats[i].y + 18.2f, 120, 15, surface);
        greybox_rect(r, 0, -640, 2000, 80, {91, 48, 42, 255});

        greybox_rect(r, boss.p3_head_x + 26, 25, 245, 132, {45, 52, 65, 255});
        for (const DevilHand &hand : boss.hands)
        {
            if (hand.state_id == 1 || hand.state_id == 2)
                greybox_rect(r, hand.x, hand.hand_y, 72, 28, neutral);
            if (hand.state_id >= 2 && hand.state_id <= 4)
                greybox_rect(r, hand.x, hand.demon_y - 25, 47, 47, danger);
        }
        for (const DevilSwooper &sw : boss.swoopers)
            if (sw.active)
                greybox_rect(r, sw.x, sw.y - 15, 38, 27, sw.state_id < 2 ? neutral : danger);
        for (uint32_t i = 0; i < MAX_DEVIL_HAZARDS; ++i)
        {
            const DevilP3Hazard &item = boss.hazards[i];
            if (!item.active)
                continue;
            float box[4];
            const uint8_t shape = devil_debug_underground_contact(&state, i, &box);
            const float x = shape ? box[0] : item.x;
            const float y = shape ? box[1] : item.y;
            greybox_rect(r, x, y, shape == 2 ? box[2] : 15.0f, shape == 2 ? box[3] : 15.0f,
                         item.parryable ? pink : shape ? danger : neutral);
        }
    }
    else
    {
        if (boss.hole_open || boss.plunging_hole)
        {
            greybox_rect(r, -1045, state.ground_y - 25, 955, 25, surface);
            greybox_rect(r, 1045, state.ground_y - 25, 955, 25, surface);
            greybox_rect(r, 0, state.ground_y - 55, 5, 32, neutral);
        }
        else
            greybox_rect(r, 0, state.ground_y - 25, 2000, 25, surface);
        float head[3];
        if (devil_debug_head_circle(&state, &head))
            greybox_rect(r, head[0], head[1], head[2] * 0.7f, head[2] * 0.7f, neutral);
        if (boss.spider_active)
            greybox_rect(r, boss.spider_x, boss.spider_y + 55, 28, 28, danger);
        for (uint32_t i = 0; i < DEVIL_THRONE_MOVING_BOXES; ++i)
        {
            float box[4];
            if (devil_debug_throne_box(&state, i, &box))
                greybox_rect(r, box[0], box[1], box[2], box[3], danger);
        }
        for (const DevilImp &imp : boss.imps)
            if (imp.active)
            {
                const float x = imp.foreground ? imp.x + 120.0f * imp.dir : imp.x;
                const float y = imp.foreground ? imp.y - 70.0f : imp.y;
                greybox_rect(r, x, y, 20, imp.foreground ? 50.0f : 20.0f, imp.foreground ? danger : neutral);
            }
        for (const DevilFlame &flame : boss.flames)
            if (flame.active && !flame.parried_hidden)
                greybox_rect(r, flame.x, flame.y, 12, 12, flame.parryable ? pink : flame.phase ? danger : neutral);
    }

    for (const Bullet &bullet : state.bullets)
        if (bullet.active)
            greybox_rect(r, bullet.x, bullet.y, 11, 4, shot);
    for (const ExBullet &bullet : state.ex_bullets)
        if (bullet.active && !bullet.dead)
            greybox_rect(r, bullet.x, bullet.y, 19, 13, shot);
    if (state.hp > 0)
    {
        const bool low = state.ducking || state.dash_timer > 0;
        const float y = state.y + (low ? 25.0f : state.grounded ? 62.0f : 57.0f);
        const float height = low ? 17.5f : state.grounded ? 52.5f : 25.0f;
        greybox_rect(r, state.x, y, 22, height, state.parry_timer > 0 ? pink : player);
        greybox_rect(r, state.x + 16.0f * state.facing, y + 3, 7, 3, shot);
    }
    if (hitboxes)
        draw_debug_overlay(r, state);

    for (int i = 0; i < 3; ++i)
    {
        const SDL_Color color = i < state.hp ? player : surface;
        draw_rect(r, 26 + i * 32, 25, 24, 16, color.r, color.g, color.b);
    }
    draw_rect(r, 470, 25, 340, 10, surface.r, surface.g, surface.b);
    const float life = std::max(0.0f, std::min(1.0f, state.enemy.hp / state.enemy.max_hp));
    const SDL_Color bar = devil_debug_phase_pending(&state) ? neutral : danger;
    if (life > 0.0f)
        draw_rect(r, 470, 25, static_cast<int>(340 * life), 10, bar.r, bar.g, bar.b);
}

void update_greybox_title(SDL_Window *window, const GameState &state, bool hitboxes)
{
    const char *status = state.level_won ? "Victoria" : state.hp <= 0 ? "Derrota"
        : devil_debug_phase_pending(&state) ? "Cambio pendiente" : "En combate";
    char title[144];
    std::snprintf(title, sizeof(title), "Greybox | Fase %u | Vida %d | %s | F1: hitboxes %s | R: reiniciar",
                  static_cast<unsigned>(state.enemy.phase) + 1, static_cast<int>(state.hp),
                  status, hitboxes ? "SI" : "NO");
    SDL_SetWindowTitle(window, title);
}

} // namespace

int run_devil_greybox(SDL_Window *window, SDL_Renderer *renderer)
{
    const GreyboxScene scene{game_init_devil, draw_greybox, update_greybox_title, true, false};
    return run_greybox(window, renderer, scene);
}
