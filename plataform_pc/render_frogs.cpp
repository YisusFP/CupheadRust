// Ribby & Croaks (scene_level_frogs.unity): salon de jazz, ranas, proyectiles y la maquina tragamonedas.
// La logica vive en core/src/levels/frogs; aqui solo se dibuja lo que devuelve frogs_view().
#include "render_anim.h"
#include <cmath>

namespace
{
// Posiciones del mundo (origen al centro de la pantalla, y hacia arriba).
const float TALL_Y = -233.0f;
const float MORPH_X = 594.0f, MORPH_Y = -274.0f, MORPH_SCALE = 0.9f;

// SA_* (short.rs + anim.rs) -> FS_*. El core ya resuelve las transiciones automaticas del Animator,
// asi que cada clip se repite en bucle hasta que el core cambie de estado.
const int SHORT_ANIM[19] = {FS_IDLE, FS_RAGE_START, FS_RAGE_ANT_LOOP, FS_RAGE_ANT_END, FS_RAGE_ATTACK_LOOP,
                            FS_RAGE_ATTACK_END, FS_CLAP_START, FS_CLAP_SHOOT, FS_CLAP_END, FS_ROLL_START,
                            FS_ROLL_DELAY, FS_ROLLING_START, FS_ROLLING_LOOP, FS_ROLLING_END, FS_CLAP_DELAY,
                            FS_INTRO_INIT, FS_INTRO_START, FS_INTRO_LOOP, FS_INTRO_END};
// TA_* (tall.rs/sim.rs/anim.rs) -> FT_*
const int TALL_ANIM[16] = {FT_IDLE, FT_FAN_START, FT_FAN_ATTACK, FT_FAN_END, FT_SPIT_START, FT_SPIT_START_BUILDUP,
                           FT_SPIT_DELAY, FT_SPIT_DELAY_END, FT_SPIT_SHOOT, FT_SPIT_REPEAT, FT_SPIT_SHOOT_END,
                           FT_MORPH_START, FT_MORPH_END, FT_MORPH_WAIT, FT_INTRO_START, FT_INTRO_FULL};
// MA_* (morph.rs) -> FM_*
const int MORPH_ANIM[11] = {FM_OPEN, FM_IDLE, FM_ARM_DOWN, FM_ARM_DOWN_LOOP, FM_ARM_UP, FM_IDLE, FM_ATTACK_START,
                            FM_ATTACK_LOOP, FM_ATTACK_END, FM_DEATH_TRANSITION, FM_START_LOOP};
const bool MORPH_LOOPS[11] = {false, true, false, true, false, true, false, true, false, false, true};

int pick(const SpriteAnimDef &a, float t, bool loop)
{
    if (a.count == 0)
        return 0;
    int step = (t > 0.0f) ? (int)(t * a.fps) : 0;
    if (loop)
        return step % a.count;
    return step < a.count ? step : a.count - 1;
}

// Dibuja un fotograma con origen en (wx, wy) del mundo; escala, giro y espejo opcionales.
void draw_f(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f, float wx, float wy, bool flip,
            float scale = 1.0f, double angle = 0.0, Uint8 alpha = 255)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const float x = to_screen_fx(wx), y = to_screen_fy(wy);
    const float fw = f.w * z, fh = f.h * z, fox = f.ox * z, foy = f.oy * z;
    const float dx = flip ? (x - fox - fw) : (x + fox);
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {dx, y + foy, fw, fh};
    const SDL_FPoint pivot = {x - dx, -foy};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

void draw_main(SDL_Renderer *r, const Assets &a, int anim, float t, bool loop, float wx, float wy, bool flip,
               double angle = 0.0)
{
    if (anim < 0 || anim >= FROGS_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FROGS_ANIMS[anim];
    if (d.count == 0)
        return;
    draw_f(r, a.frogs, FROGS_FRAMES[d.start + pick(d, t, loop)], wx, wy, flip, 1.0f, angle);
}

void draw_morph(SDL_Renderer *r, const Assets &a, int anim, float t, bool loop, float wx, float wy, bool flip,
                float scale = 1.0f, double angle = 0.0)
{
    if (anim < 0 || anim >= FROGS_MORPH_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FROGS_MORPH_ANIMS[anim];
    if (d.count == 0)
        return;
    draw_f(r, a.frogs_morph, FROGS_MORPH_FRAMES[d.start + pick(d, t, loop)], wx, wy, flip, scale, angle);
}

void draw_bg(SDL_Renderer *r, const Assets &a, int anim, float t, float wx, float wy)
{
    const SpriteAnimDef &d = FROGS_BG_ANIMS[anim];
    draw_f(r, a.frogs_bg, FROGS_BG_FRAMES[d.start + pick(d, t, true)], wx, wy, false);
}

// Cuadro de una textura que se repite (Material.mainTextureOffset): offset (u, v) en fracciones de la imagen.
void draw_wrapped(SDL_Renderer *r, const Sprite &spr, SDL_FRect quad, float u, float v)
{
    SDL_Texture *tex = spr.tex;
    if (!tex)
        return;
    int tw = 0, th = 0;
    SDL_QueryTexture(tex, nullptr, nullptr, &tw, &th);
    float fu = u - std::floor(u), fv = v - std::floor(v);
    // Mitades en y: arriba [ (1-fv)*H, H ] ocupa fv del cuadro; debajo [0,(1-fv)*H].
    // Mitades en x: el corrimiento u mueve la textura hacia la izquierda (uv = uv0 + u).
    const float xs[2] = {fu * tw, 0.0f};
    const float xw[2] = {tw - fu * tw, fu * tw};
    const float ys[2] = {(1.0f - fv) * th, 0.0f};
    const float yh[2] = {fv * th, (1.0f - fv) * th};
    float qy = quad.y;
    for (int j = 0; j < 2; ++j)
    {
        if (yh[j] <= 0.0f)
            continue;
        const float dh = quad.h * (yh[j] / (float)th);
        float qx = quad.x;
        for (int i = 0; i < 2; ++i)
        {
            if (xw[i] <= 0.0f)
                continue;
            const float dw = quad.w * (xw[i] / (float)tw);
            const SDL_Rect src = {(int)xs[i], (int)ys[j], (int)(xw[i] + 0.5f), (int)(yh[j] + 0.5f)};
            const SDL_FRect dst = {qx, qy, dw, dh};
            SDL_RenderCopyF(r, tex, &src, &dst);
            qx += dw;
        }
        qy += dh;
    }
}

void draw_reels(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    // Rodillos Left/Mid/Right de Frog_Morphed/Slots (centro local y tamano local, escala 0.9).
    static const float CX[3] = {-331.0f, -267.1f, -197.3f};
    static const float CY[3] = {357.0f, 356.6f, 356.9f};
    static const float W[3] = {70.0f, 74.0f, 78.0f};
    static const float H[3] = {210.0f, 218.0f, 240.0f};
    static const float U[3] = {-0.04f, -0.02f, -0.02f};
    for (int i = 0; i < 3; ++i)
    {
        const float s = MORPH_SCALE * g_cam_zoom;
        const float cx = to_screen_fx(MORPH_X + CX[i] * MORPH_SCALE);
        const float cy = to_screen_fy(MORPH_Y + CY[i] * MORPH_SCALE);
        const SDL_FRect quad = {cx - W[i] * s * 0.5f, cy - H[i] * s * 0.5f, W[i] * s, H[i] * s};
        draw_wrapped(r, v.slot_flash[i] ? a.frogs_slot_flash : a.frogs_slot, quad, U[i], v.slot_offset[i]);
    }
}

void draw_backgrounds(SDL_Renderer *r, const Assets &a, float t)
{
    draw_bg(r, a, BG_BOOTHS, t, 0.0f, 0.0f);
    draw_bg(r, a, BG_STAGE, t, 0.0f, 0.0f);
    draw_bg(r, a, BG_CROWD_B, t, -362.0f, 35.0f);
    draw_bg(r, a, BG_CROWD_GIRLS, t, 30.0f, 92.0f);
    draw_bg(r, a, BG_CROWD_WAITER, t, 900.0f, 33.0f);
    draw_bg(r, a, BG_MID, t, 0.0f, 0.0f);
    draw_bg(r, a, BG_CROWD_A, t, 15.0f, 13.0f);
}

void draw_tall(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (v.tall_hidden || !a.frogs[0].tex)
        return;
    const int id = v.tall_anim < 16 ? TALL_ANIM[v.tall_anim] : FT_IDLE;
    float y = TALL_Y;
    if (v.tall_anim == 12) // morph_cr: baja a (631, -314) con easeInOutSine en 1 s
    {
        const float k = v.tall_t < 1.0f ? v.tall_t : 1.0f;
        y = TALL_Y + (-314.0f - TALL_Y) * (0.5f - 0.5f * std::cos(k * 3.14159265f));
    }
    draw_main(r, a, id, v.tall_t, true, v.tall_x, y, false);
}

void draw_short(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (v.short_hidden || !a.frogs[0].tex)
        return;
    const int id = v.short_anim < 19 ? SHORT_ANIM[v.short_anim] : FS_IDLE;
    draw_main(r, a, id, v.short_t, true, v.short_x, v.short_y, v.short_right != 0);
    // PlayIntroEffect (evento a 0.25 s de Intro): polvo de 0.333 s donde esta la rana
    float dust = -1.0f;
    if (v.short_anim == 16 && v.short_t >= 0.25f)
        dust = v.short_t - 0.25f;
    else if (v.short_anim == 17)
        dust = v.short_t + 0.125f;
    if (dust >= 0.0f && dust < 0.3333f)
        draw_main(r, a, FS_INTRO_DUST, dust, false, v.short_x, v.short_y, false);
}

void draw_machine(SDL_Renderer *r, const Assets &a, const FrogsView &v, float world_time)
{
    if (!v.morph_active || !a.frogs_morph[0].tex)
        return;
    const float s = MORPH_SCALE;
    if (v.slots_visible)
        draw_reels(r, a, v);
    int id = v.morph_anim < 11 ? MORPH_ANIM[v.morph_anim] : FM_IDLE;
    bool loop = v.morph_anim < 11 ? MORPH_LOOPS[v.morph_anim] : true;
    float t = v.morph_t;
    if (v.morph_anim == 9 && t >= 0.125f) // Death_Transition -> Death
    {
        id = FM_DEATH;
        t -= 0.125f;
        loop = true;
    }
    draw_morph(r, a, id, t, loop, MORPH_X, MORPH_Y, false, s);
    // Capa "Mouth" del Animator: el hijo Coin_Slot (orden 200) se dibuja ENCIMA del cuerpo solo mientras
    // dura Shoot (0.25 s); en Idle su sprite es nulo. Antes reemplazaba al cuerpo y la maquina parpadeaba.
    if (v.mouth_t > 0.0f)
        draw_morph(r, a, FM_MOUTH_SHOOT, 0.25f - v.mouth_t, false, MORPH_X, MORPH_Y, false, s);
    if (v.morph_anim == 6 || v.morph_anim == 7)
        draw_morph(r, a, FM_ATTACK_TOP, v.morph_t, v.morph_anim == 7, MORPH_X, MORPH_Y, false, s);
    if (!v.morph_dead)
        draw_morph(r, a, FM_DUST, world_time, true, MORPH_X - 143.3f * s, MORPH_Y + 70.0f * s, false, 1.0f);
}

void draw_fireballs(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    for (int i = 0; i < FROGS_MAX_FIREBALLS; ++i)
    {
        const FrogsObj &o = v.fireballs[i];
        if (!o.alive)
            continue;
        const bool pink = o.kind != 0;
        const int intro = pink ? FX_FIREBALL_P : FX_FIREBALL;
        const int loop = pink ? FX_FIREBALL_P_LOOP : FX_FIREBALL_LOOP;
        const double ang = o.flag ? 180.0 : 0.0; // el sprite mira a +x; hacia la izquierda gira 180
        const float intro_len = FROGS_ANIMS[intro].count / FROGS_ANIMS[intro].fps;
        if (o.age < intro_len)
            draw_main(r, a, intro, o.age, false, o.x, o.y, false, ang);
        else
            draw_main(r, a, loop, o.age - intro_len, true, o.x, o.y, false, ang);
    }
}

void draw_claps(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    for (int i = 0; i < FROGS_MAX_CLAPS; ++i)
        if (v.claps[i].alive)
            draw_main(r, a, FX_CLAP_BULLET, v.claps[i].age, true, v.claps[i].x, v.claps[i].y, false);
}

void draw_fireflies(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    for (int i = 0; i < FROGS_MAX_FIREFLIES; ++i)
    {
        const FrogsObj &o = v.fireflies[i];
        if (!o.alive)
            continue;
        const bool right = o.flag != 0;
        if (o.flag2)
            draw_main(r, a, FIREFLY_DEATH, 0.375f - o.extra, false, o.x, o.y, right);
        else if (o.kind == 2)
            draw_main(r, a, FIREFLY_IDLE, o.age, true, o.x, o.y, right);
        else
            draw_main(r, a, FIREFLY_FWD, o.age, true, o.x, o.y, right);
    }
}

void draw_coins(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (!a.frogs_morph[0].tex)
        return;
    for (int i = 0; i < FROGS_MAX_COINS; ++i)
        if (v.coins[i].alive)
            draw_morph(r, a, SLOT_COIN, v.coins[i].age, true, v.coins[i].x, v.coins[i].y, false);
}

void draw_slot_bullets(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (!a.frogs_morph[0].tex)
        return;
    for (int i = 0; i < FROGS_MAX_SLOT_BULLETS; ++i)
    {
        const FrogsObj &o = v.slot_bullets[i];
        if (!o.alive)
            continue;
        const float t = o.age;
        switch (o.kind)
        {
        case 0: // serpiente
            draw_morph(r, a, SLOT_SNAKE_IDLE, t, true, o.x, o.y, false);
            break;
        case 1: // tigre: la bola sube y baja dentro de la plataforma
            draw_morph(r, a, SLOT_TIGER_IDLE, t, true, o.x, o.y, false);
            draw_morph(r, a, SLOT_TIGER_BULLET, t, true, o.x, o.y + o.extra, false);
            draw_morph(r, a, SLOT_TIGER_TOP, t, true, o.x, o.y, false);
            break;
        case 2: // bisonte: llama chica a los 0.1 s y grande al acercarse el jugador
        {
            draw_morph(r, a, SLOT_BISON_IDLE, t, true, o.x, o.y, false);
            const bool big = (o.flag2 & 1) != 0, on = (o.flag2 & 2) != 0;
            if (on)
            {
                const double ang = o.flag ? 0.0 : 180.0;
                const float fy = o.flag ? o.y + 30.0f : o.y + 30.0f - 115.0f;
                const float lg = FROGS_MORPH_ANIMS[SLOT_BISON_LARGE].count / FROGS_MORPH_ANIMS[SLOT_BISON_LARGE].fps;
                if (big && o.extra < lg) // Big: large y luego large_loop
                    draw_morph(r, a, SLOT_BISON_LARGE, o.extra, false, o.x, fy, false, 1.0f, ang);
                else if (big)
                    draw_morph(r, a, SLOT_BISON_LARGE_LOOP, o.extra - lg, true, o.x, fy, false, 1.0f, ang);
                else
                    draw_morph(r, a, SLOT_BISON_SMALL, t, true, o.x, fy, false, 1.0f, ang);
            }
            draw_morph(r, a, SLOT_BISON_TOP, t, true, o.x, o.y, false);
            break;
        }
        default: // oni (demonio): Frog_Oni.prefab no tiene arte; son 3 cuadrados de color
        {
            // Base (sprite placeholder 248x175 amarillo, orden 500), ParryBox rosa (505) y HurtBox verde (510),
            // los dos con sprite_square 32x32 escalado en y por las alturas de la columna.
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
            auto box = [&](float cx, float cy, float w, float h, Uint8 R, Uint8 G, Uint8 B) {
                SDL_SetRenderDrawColor(r, R, G, B, 255);
                const float z = g_cam_zoom;
                SDL_FRect q = {to_screen_fx(cx) - w * z * 0.5f, to_screen_fy(cy) - h * z * 0.5f, w * z, h * z};
                SDL_RenderFillRectF(r, &q);
            };
            box(o.x, o.y, 248.0f, 175.0f, 241, 255, 0);
            box(o.x + 1.0f, o.y + 118.0f + 240.0f, 53.2f, 480.0f, 255, 0, 248);
            box(o.x + 0.7f, o.y + 114.0f + 128.0f, 32.0f, 256.0f, 0, 208, 10);
            break;
        }
        }
    }
}
} // namespace

void draw_frogs_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    // Camara fija (el salon cabe en una pantalla) + temblor.
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawColor(r, 20, 14, 24, 255);
    SDL_RenderClear(r);

    FrogsView v;
    if (!frogs_view(&state, &v))
        return;

    draw_backgrounds(r, assets, state.world_time);
    draw_tall(r, assets, v);          // Frog_Tall, order -100
    draw_machine(r, assets, v, state.world_time); // Frog_Morphed, order -100
    draw_short(r, assets, v);         // Frog_Short, order 0

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);

    draw_slot_bullets(r, assets, v);
    draw_fireballs(r, assets, v);
    draw_claps(r, assets, v);
    draw_fireflies(r, assets, v);
    draw_coins(r, assets, v);
    draw_vfx(r, state, assets, false);

    // Foreground: mesas (order 90) y plantas (order 100)
    draw_bg(r, assets, BG_TABLES, state.world_time, 0.0f, 0.0f);
    draw_bg(r, assets, BG_PLANTS, state.world_time, 0.0f, 0.0f);
}
