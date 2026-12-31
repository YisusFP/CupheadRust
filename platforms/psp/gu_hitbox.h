#pragma once
// Hitboxes en PSP (solo edicion Dev, activables en AJUSTES PSP con L + R + START).
// Mismo codigo de formas y colores que platforms/pc/debug_draw.cpp, dibujado con GU_LINES.
#ifdef CUPHEAD_PSP_DEV

static bool g_show_hitboxes = false;
bool gu_hitboxes() { return g_show_hitboxes; }
void gu_toggle_hitboxes() { g_show_hitboxes = !g_show_hitboxes; }

namespace hitbox {

static constexpr float DEVIL_PLATFORM_X[MAX_DEVIL_PLATS] = {-697.0f, -372.0f, 7.0f, 350.0f, 640.0f};

inline void line(SDL_Renderer *r, float x0, float y0, float x1, float y1, Uint8 cr, Uint8 cg, Uint8 cb)
{
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    SDL_RenderDrawLineF(r, x0, y0, x1, y1);
}

inline void rect(SDL_Renderer *r, float x, float y, float w, float h, Uint8 cr, Uint8 cg, Uint8 cb)
{
    SDL_FRect q{x, y, w, h};
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    SDL_RenderFillRectF(r, &q);
}

inline void box(SDL_Renderer *r, float x, float y, float w, float h, Uint8 cr, Uint8 cg, Uint8 cb)
{
    line(r, x, y, x + w, y, cr, cg, cb);
    line(r, x + w, y, x + w, y + h, cr, cg, cb);
    line(r, x + w, y + h, x, y + h, cr, cg, cb);
    line(r, x, y + h, x, y, cr, cg, cb);
}

inline void circle(SDL_Renderer *r, float cx, float cy, float rad, Uint8 cr, Uint8 cg, Uint8 cb)
{
    constexpr int segs = 24;
    static bool init = false;
    static float cos_lut[segs + 1];
    static float sin_lut[segs + 1];
    if (!init)
    {
        for (int i = 0; i <= segs; ++i)
        {
            const float a = (2.0f * 3.14159265f * float(i)) / float(segs);
            cos_lut[i] = std::cos(a);
            sin_lut[i] = std::sin(a);
        }
        init = true;
    }
    SDL_SetRenderDrawColor(r, cr, cg, cb, 255);
    for (int i = 0; i < segs; ++i)
        SDL_RenderDrawLineF(r, cx + cos_lut[i] * rad, cy + sin_lut[i] * rad,
                            cx + cos_lut[i + 1] * rad, cy + sin_lut[i + 1] * rad);
}

inline void rotated_box(SDL_Renderer *r, float cx, float cy, float hw, float hh,
                        float fx, float fy, Uint8 cr, Uint8 cg, Uint8 cb)
{
    const float rx = -fy, ry = fx;
    const float wx[4] = {cx + fx * hw + rx * hh, cx + fx * hw - rx * hh,
                         cx - fx * hw - rx * hh, cx - fx * hw + rx * hh};
    const float wy[4] = {cy + fy * hw + ry * hh, cy + fy * hw - ry * hh,
                         cy - fy * hw - ry * hh, cy - fy * hw + ry * hh};
    for (int i = 0; i < 4; ++i)
    {
        const int j = (i + 1) & 3;
        line(r, to_screen_fx(wx[i]), to_screen_fy(wy[i]),
             to_screen_fx(wx[j]), to_screen_fy(wy[j]), cr, cg, cb);
    }
}

// Formas del core `[tipo, x, y, a, b, angulo]`:
// 0/1 jefe (amarillo), 2/3/6 dano (rojo), 4/10 parry (magenta),
// 5 plataforma (azul si platforms) o sin dano (gris), 7 jugador avion (verde),
// 8/9 proyectiles jugador (cian), 11 detiene balas sin dano (gris).
inline void core_shapes(SDL_Renderer *r, const float (*sh)[6], uint32_t n, bool platforms)
{
    for (uint32_t i = 0; i < n; ++i)
    {
        const int k = int(sh[i][0]);
        const float x = sh[i][1], y = sh[i][2], a = sh[i][3], b = sh[i][4];
        Uint8 cr = 255, cg = 60, cb = 60;
        if (k <= 1)
            cr = 255, cg = 255, cb = 0;
        else if (k == 4 || k == 10)
            cr = 255, cg = 80, cb = 220;
        else if (k == 11)
            cr = 160, cg = 160, cb = 160;
        else if (k == 5 && platforms)
            cr = 80, cg = 120, cb = 255;
        else if (k == 5)
            cr = 160, cg = 160, cb = 160;
        else if (k == 7)
            cr = 80, cg = 255, cb = 80;
        else if (k == 8 || k == 9)
            cr = 80, cg = 230, cb = 255;

        if (k == 0 || k == 3 || k == 4 || k == 9 || (k == 5 && !platforms))
        {
            const float px = to_screen_fx(x);
            circle(r, px, to_screen_fy(y), to_screen_fx(x + a) - px, cr, cg, cb);
        }
        else if (k == 6 || (k == 1 && sh[i][5] != 0.0f))
        {
            rotated_box(r, x, y, a, b, std::cos(sh[i][5]), std::sin(sh[i][5]), cr, cg, cb);
        }
        else if (k == 5 && b > 0.0f)
        {
            const float l = to_screen_fx(x - a), t = to_screen_fy(y);
            const float w = to_screen_fx(x + a) - l;
            box(r, l, t, w, to_screen_fy(y - b) - t, cr, cg, cb);
            rect(r, l, t, w, 3.0f, cr, cg, cb);
        }
        else if (k == 5)
        {
            const float l = to_screen_fx(x - a), t = to_screen_fy(y);
            rect(r, l, t, to_screen_fx(x + a) - l, 4.0f, cr, cg, cb);
        }
        else
        {
            const float l = to_screen_fx(x - a), t = to_screen_fy(y + b);
            box(r, l, t, to_screen_fx(x + a) - l, to_screen_fy(y - b) - t, cr, cg, cb);
        }
    }
}

inline void hp_bar(SDL_Renderer *r, float left, float top, float w, float hp, float max_hp,
                   Uint8 cr = 80, Uint8 cg = 220, Uint8 cb = 80)
{
    if (hp <= 0.0f || max_hp <= 0.0f)
        return;
    const float frac = hp > max_hp ? 1.0f : hp / max_hp;
    rect(r, left, top, w, 6.0f, 40, 40, 40);
    rect(r, left, top, w * frac, 6.0f, cr, cg, cb);
}

inline void player_box(SDL_Renderer *r, const GameState &state)
{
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
    const float pl = to_screen_fx(state.x - 25.0f), pt = to_screen_fy(pcy + phh);
    box(r, pl, pt, to_screen_fx(state.x + 25.0f) - pl, to_screen_fy(pcy - phh) - pt, 80, 255, 80);
    if (state.parry_timer > 0.0f)
    {
        const float pcx = to_screen_fx(state.x);
        circle(r, pcx, to_screen_fy(pcy), to_screen_fx(state.x + 70.0f) - pcx, 255, 80, 220);
    }
}

inline void draw(SDL_Renderer *r, const GameState &state)
{
    if (!g_show_hitboxes)
        return;
    const SDL_BlendMode prev = r->mode;
    r->mode = SDL_BLENDMODE_NONE;

    if (state.level_id == LEVEL_BLIMP)
    {
        float sh[96][6];
        const uint32_t n = blimp_debug_shapes(&state, sh, 96);
        core_shapes(r, sh, n, false);
        hp_bar(r, to_screen_fx(-100.0f), 16.0f, 200.0f, state.enemy.hp, state.enemy.max_hp);
        r->mode = prev;
        return;
    }
    // Jefes/tutorial de avion sin *_debug_shapes todavia: no dibujar caja de suelo.
    if (state.level_id == LEVEL_DJIMMI || state.level_id == LEVEL_WALLY ||
        state.level_id == LEVEL_MERMAID || state.level_id == LEVEL_ROBOT ||
        state.level_id == LEVEL_SHMUP_TUTORIAL || state.level_id == LEVEL_DICE_HORSE ||
        state.level_id == LEVEL_DICE_MEMORY)
    {
        r->mode = prev;
        return;
    }

    if (state.level_id == LEVEL_FOREST || state.level_id == LEVEL_TREE || state.level_id == LEVEL_CIRCUS || state.level_id == LEVEL_FUNHOUSE || state.level_id == LEVEL_MOUNTAIN || state.level_id == LEVEL_HARBOUR)
    {
        float sh[224][6];
        const uint32_t n = state.level_id == LEVEL_TREE
            ? tree_debug_shapes(&state, sh, 224)
            : state.level_id == LEVEL_CIRCUS
            ? circus_debug_shapes(&state, sh, 224)
            : state.level_id == LEVEL_FUNHOUSE
            ? funhouse_debug_shapes(&state, sh, 224)
            : state.level_id == LEVEL_MOUNTAIN
            ? mountain_debug_shapes(&state, sh, 224)
            : state.level_id == LEVEL_HARBOUR
            ? harbour_debug_shapes(&state, sh, 224)
            : forest_debug_shapes(&state, sh, 160);
        for (uint32_t i = 0; i < n; ++i)
        {
            const bool ground = sh[i][0] == 5.0f;
            if (sh[i][0] == 12.0f || sh[i][0] == 13.0f) // Funfair Fever: lo que dana y lo que se golpea
            {
                const bool hurt = sh[i][0] == 12.0f;
                rotated_box(r, sh[i][1], sh[i][2], sh[i][3], sh[i][4], std::cos(sh[i][5]), std::sin(sh[i][5]),
                            hurt ? 255 : 80, hurt ? 70 : 220, 70);
                continue;
            }
            rotated_box(r, sh[i][1], sh[i][2], sh[i][3], sh[i][4],
                        std::cos(sh[i][5]), std::sin(sh[i][5]),
                        ground ? 80 : 160, ground ? 120 : 160, ground ? 255 : 160);
        }
        player_box(r, state);
        r->mode = prev;
        return;
    }

    player_box(r, state);

    if (state.level_id == LEVEL_SLIME)
    {
        const SlimeState &s = state.slime;
        const float cx = state.enemy.x;
        const float cy = s.mode == SLIME_MODE_TOMB ? s.tomb_y + 170.0f
                       : s.mode == SLIME_MODE_BIG ? state.enemy.y + 130.0f
                       : state.enemy.y + 75.0f;
        const float rad = s.mode == SLIME_MODE_TOMB ? 100.0f
                        : s.mode == SLIME_MODE_BIG ? 160.0f : 80.0f;
        float sh[16][6];
        core_shapes(r, sh, slime_debug_shapes(&state, sh, 16), false);
        const float left = to_screen_fx(cx - rad);
        const float top = to_screen_fy(cy + rad) - 12.0f;
        hp_bar(r, left, top < 12.0f ? 12.0f : top, to_screen_fx(cx + rad) - left,
               state.enemy.hp, state.enemy.max_hp);
    }
    else if (state.level_id == LEVEL_FROGS)
    {
        float sh[96][6];
        core_shapes(r, sh, frogs_debug_shapes(&state, sh, 96), true);
        hp_bar(r, to_screen_fx(-100.0f), 16.0f, 200.0f, state.enemy.hp, state.enemy.max_hp);
    }
    else if (state.level_id == LEVEL_FLOWER)
    {
        float sh[64][6];
        core_shapes(r, sh, flower_debug_shapes(&state, sh, 64), true);
        hp_bar(r, to_screen_fx(-100.0f), 16.0f, 200.0f, state.enemy.hp, state.enemy.max_hp);
    }
    else if (state.level_id == LEVEL_DEVIL)
    {
        const DevilState &d = state.devil;
        const Enemy &e = state.enemy;
        if (d.underground)
        {
            for (int p = 0; p < MAX_DEVIL_PLATS; ++p)
            {
                if (d.plats[p].state_id == 5)
                    continue;
                const float cx = DEVIL_PLATFORM_X[p] + 7.8f;
                const float l = to_screen_fx(cx - 120.0f), ty = to_screen_fy(d.plats[p].y + 33.215f);
                box(r, l, ty, to_screen_fx(cx + 120.0f) - l, to_screen_fy(d.plats[p].y - 33.215f) - ty, 80, 120, 255);
            }
            for (uint32_t i = 0; i < 2; ++i)
            {
                float b[4];
                if (!devil_debug_giant_box(&state, i, &b))
                    continue;
                const float l = to_screen_fx(b[0] - b[2]), t = to_screen_fy(b[1] + b[3]);
                box(r, l, t, to_screen_fx(b[0] + b[2]) - l, to_screen_fy(b[1] - b[3]) - t, 255, 255, 0);
            }
            constexpr uint32_t slots = MAX_DEVIL_HAZARDS + MAX_DEVIL_HANDS + MAX_DEVIL_SWOOPERS;
            for (uint32_t i = 0; i < slots; ++i)
            {
                float b[4];
                const uint8_t shape = devil_debug_underground_contact(&state, i, &b);
                if (shape == 1)
                {
                    const float x = to_screen_fx(b[0]);
                    circle(r, x, to_screen_fy(b[1]), to_screen_fx(b[0] + b[2]) - x, 255, 96, 56);
                }
                else if (shape == 2)
                {
                    const float l = to_screen_fx(b[0] - b[2]), t = to_screen_fy(b[1] + b[3]);
                    box(r, l, t, to_screen_fx(b[0] + b[2]) - l, to_screen_fy(b[1] - b[3]) - t, 255, 96, 56);
                }
            }
            const float l = to_screen_fx(-200.0f);
            hp_bar(r, l, to_screen_fy(280.0f), to_screen_fx(200.0f) - l, e.hp, e.max_hp, 240, 80, 80);
        }
        else
        {
            for (uint32_t i = 0; i < DEVIL_DRAGON_BOXES; ++i)
            {
                float c[8];
                if (!devil_debug_dragon_obb(&state, i, &c))
                    continue;
                for (int k = 0; k < 4; ++k)
                {
                    const int j = (k + 1) & 3;
                    line(r, to_screen_fx(c[k * 2]), to_screen_fy(c[k * 2 + 1]),
                         to_screen_fx(c[j * 2]), to_screen_fy(c[j * 2 + 1]), 255, 120, 60);
                }
            }
            for (uint32_t i = 0; i < DEVIL_THRONE_MOVING_BOXES; ++i)
            {
                if (i >= 4 && i < 4 + DEVIL_DRAGON_BOXES)
                    continue;
                float b[4];
                if (!devil_debug_throne_box(&state, i, &b))
                    continue;
                const float l = to_screen_fx(b[0] - b[2]), t = to_screen_fy(b[1] + b[3]);
                box(r, l, t, to_screen_fx(b[0] + b[2]) - l, to_screen_fy(b[1] - b[3]) - t, 255, 120, 60);
            }
            float head[3];
            if (devil_debug_head_circle(&state, &head))
            {
                const float hx = to_screen_fx(head[0]);
                circle(r, hx, to_screen_fy(head[1]), to_screen_fx(head[0] + head[2]) - hx, 255, 255, 0);
                const float l = to_screen_fx(head[0] - 80.0f);
                hp_bar(r, l, to_screen_fy(head[1] + 80.0f) - 12.0f,
                       to_screen_fx(head[0] + 80.0f) - l, e.hp, e.max_hp, 240, 80, 80);
            }
            float spider[4];
            const uint8_t ss = devil_debug_spider_collider(&state, &spider);
            if (ss == 1)
            {
                const float x = to_screen_fx(spider[0]);
                circle(r, x, to_screen_fy(spider[1]), to_screen_fx(spider[0] + spider[2]) - x, 255, 220, 0);
            }
            else if (ss == 2)
            {
                const float l = to_screen_fx(spider[0] - spider[2]), t = to_screen_fy(spider[1] + spider[3]);
                box(r, l, t, to_screen_fx(spider[0] + spider[2]) - l, to_screen_fy(spider[1] - spider[3]) - t, 255, 220, 0);
            }
            for (int i = 0; i < MAX_DEVIL_IMPS; ++i)
            {
                const DevilImp &imp = d.imps[i];
                if (imp.active && imp.foreground)
                {
                    const float icx = imp.x + 120.0f * float(imp.dir), icy = imp.y - 70.0f;
                    const float l = to_screen_fx(icx - 25.0f), t = to_screen_fy(icy + 70.0f);
                    box(r, l, t, to_screen_fx(icx + 25.0f) - l, to_screen_fy(icy - 70.0f) - t, 255, 140, 0);
                }
            }
            for (int i = 0; i < MAX_DEVIL_FLAMES; ++i)
            {
                const DevilFlame &fl = d.flames[i];
                if (fl.active && !fl.parried_hidden && fl.phase > 0)
                {
                    const float rad = fl.kind == 0 ? 28.0f : 24.0f;
                    const float x = to_screen_fx(fl.x);
                    circle(r, x, to_screen_fy(fl.y), to_screen_fx(fl.x + rad) - x,
                           255, fl.parryable ? 80 : 120, fl.parryable ? 220 : 40);
                }
            }
        }
    }
    else if (state.level_id == LEVEL_VEGGIES)
    {
        const Enemy &e = state.enemy;
        const bool carrot_ready = (e.phase == 2 && e.anim_id == 4 && e.anim_time >= 0.9583333f);
        const bool boss_vuln = e.alive && (e.anim_id != 4 || carrot_ready) && e.anim_id != 5 && e.anim_id != 7;
        if (boss_vuln)
        {
            if (e.phase >= 1)
            {
                const float x = to_screen_fx(e.x);
                circle(r, x, to_screen_fy(e.y), to_screen_fx(e.x + e.half_w) - x, 255, 255, 0);
            }
            else
            {
                const float l = to_screen_fx(e.x - e.half_w), t = to_screen_fy(e.y + e.half_h);
                box(r, l, t, to_screen_fx(e.x + e.half_w) - l, to_screen_fy(e.y - e.half_h) - t, 255, 255, 0);
            }
            const float l = to_screen_fx(e.x - e.half_w);
            hp_bar(r, l, to_screen_fy(e.y + e.half_h) - 12.0f, to_screen_fx(e.x + e.half_w) - l, e.hp, e.max_hp);
        }
        if (state.veggies.radish.active && !state.veggies.radish.dead)
        {
            const float off_x = state.veggies.radish.facing < 0 ? -0.3f : 0.3f;
            const float rcx = state.veggies.radish.x + off_x;
            const float rcy = state.veggies.radish.y - 24.8f;
            const float l = to_screen_fx(rcx - 53.05f), t = to_screen_fy(rcy + 58.585f);
            box(r, l, t, to_screen_fx(rcx + 53.05f) - l, to_screen_fy(rcy - 58.585f) - t, 255, 200, 0);
        }
        for (int i = 0; i < MAX_ENEMY_BULLETS; ++i)
        {
            const EnemyBullet &eb = state.enemy_Bullets[i];
            if (!eb.active || eb.kind == 4)
                continue;
            const Uint8 cg = eb.parryable ? 80 : 60, cb = eb.parryable ? 220 : 60;
            if (eb.kind == 2)
            {
                const float spd = std::sqrt(eb.vx * eb.vx + eb.vy * eb.vy);
                const float fx = spd > 1.0f ? eb.vx / spd : 0.0f;
                const float fy = spd > 1.0f ? eb.vy / spd : -1.0f;
                rotated_box(r, eb.x + 15.0f * fx, eb.y + 15.0f * fy, 50.0f, 25.0f, fx, fy, 255, cg, cb);
            }
            else
            {
                const bool intro_ring = eb.kind == 3 && eb.anim_time < 0.25f;
                const float cx = (eb.kind == 3 && !intro_ring) ? eb.x - 5.0f : eb.x;
                const float cy = eb.kind == 1 ? eb.y - 13.0f : (eb.kind == 3 && !intro_ring) ? eb.y + 3.0f : eb.y;
                const float rad = eb.kind == 0 ? 50.0f : eb.kind == 1 ? 20.0f
                                : intro_ring ? (10.0f + 120.0f * eb.anim_time) : 60.0f;
                const float px = to_screen_fx(cx);
                circle(r, px, to_screen_fy(cy), to_screen_fx(cx + rad) - px, 255, cg, cb);
            }
        }
    }

    r->mode = prev;
}

} // namespace hitbox

#endif
