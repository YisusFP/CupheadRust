// Ribby & Croaks (scene_level_frogs.unity): salon de jazz, ranas, proyectiles y la maquina tragamonedas.
// La logica vive en core/src/levels/frogs; aqui solo se dibuja lo que devuelve frogs_view().
#include "render_anim.h"
#ifdef __PSP__
void forecast_pose(const Sprite*,const SpriteFrame&,unsigned);
extern const SpriteFrame *frogs_nat_frames();
extern const SpriteFrame *frogs_nat_morph_frames();
extern const Sprite *frogs_nat_pages();
extern const Sprite *frogs_nat_morph_pages();
extern int frogs_bg_nat_count(int fidx);
extern const SpriteFrame *frogs_bg_nat_parts(int fidx);
extern const Sprite *frogs_bg_nat_pages();
static inline const SpriteFrame *fr_frames() { return frogs_nat_frames(); }
static inline const SpriteFrame *fr_morph_frames() { return frogs_nat_morph_frames(); }
static inline const Sprite *fr_pages(const Assets &) { return frogs_nat_pages(); }
static inline const Sprite *fr_morph_pages(const Assets &) { return frogs_nat_morph_pages(); }
#else
static inline const SpriteFrame *fr_frames() { return FROGS_FRAMES; }
static inline const SpriteFrame *fr_morph_frames() { return FROGS_MORPH_FRAMES; }
static inline const Sprite *fr_pages(const Assets &a) { return a.frogs; }
static inline const Sprite *fr_morph_pages(const Assets &a) { return a.frogs_morph; }
#endif

#include <cmath>

namespace
{
// Posiciones del mundo (origen al centro de la pantalla, y hacia arriba).
const float TALL_Y = -233.0f;
const float MORPH_X = 594.0f, MORPH_Y = -274.0f, MORPH_SCALE = 0.9f;

// FrogsLevelWaiter.waiter_cr (Crowd_Waiter en (900, 33)): 8 s de x = 900 a -900, 2 s de espera fuera de la
// pantalla, 8 s de vuelta y otros 2 s.
const float WAITER_X = 900.0f, WAITER_Y = 33.0f, WAITER_WALK = 8.0f, WAITER_WAIT = 2.0f;
// El dibujo mira a la izquierda y Steam lo voltea hacia donde camina. Aqui va al reves A PROPOSITO: Yisus quiso
// conservar el moonwalk (28 dic 2026). No es un bug; con false camina como en Steam.
const bool WAITER_MOONWALK = true;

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
            float scale = 1.0f, double angle = 0.0, Uint8 alpha = 255, bool flip_y = false, int hit_flash = 0)
{
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * scale;
    const float x = to_screen_fx(wx), y = to_screen_fy(wy);
    const float fw = f.w * z, fh = f.h * z, fox = f.ox * z, foy = f.oy * z;
    const float dx = flip ? (x - fox - fw) : (x + fox);
    const float dy = flip_y ? (y - foy - fh) : (y + foy); // escala y -1: refleja alrededor del pivote
    const SDL_Rect src = {f.x, f.y, f.w, f.h};
    const SDL_FRect dst = {dx, dy, fw, fh};
    const SDL_FPoint pivot = {x - dx, y - dy};
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, alpha);
    const int fl = (flip ? SDL_FLIP_HORIZONTAL : 0) | (flip_y ? SDL_FLIP_VERTICAL : 0);
    SDL_RenderCopyExF(r, tex, &src, &dst, angle, &pivot, (SDL_RendererFlip)fl);
    if (hit_flash) // HitFlash.flash_cr: color de dano encima del mismo cuadro y pivote
        draw_hit_screen(r, tex, src, dst, angle, (SDL_RendererFlip)fl, &pivot, hit_flash); // mat_boss_screen_NN
    if (alpha != 255)
        SDL_SetTextureAlphaMod(tex, 255);
}

void draw_main(SDL_Renderer *r, const Assets &a, int anim, float t, bool loop, float wx, float wy, bool flip,
               double angle = 0.0, bool flip_y = false, int hit_flash = 0)
{
    const SpriteFrame *ff = fr_frames();
    const Sprite *fp = fr_pages(a);
    if (!ff || anim < 0 || anim >= FROGS_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FROGS_ANIMS[anim];
    if (d.count == 0)
        return;
#ifdef __PSP__
    if(d.fps>0 && d.count>1){
        for(int ahead=1;ahead<=2;++ahead){
            int k=pick(d,t+ahead/d.fps,loop);
            forecast_pose(fp,ff[d.start+k],3-ahead);
        }
    }
#endif
    draw_f(r, fp, ff[d.start + pick(d, t, loop)], wx, wy, flip, 1.0f, angle, 255, flip_y, hit_flash);
}

void draw_morph(SDL_Renderer *r, const Assets &a, int anim, float t, bool loop, float wx, float wy, bool flip,
                float scale = 1.0f, double angle = 0.0, int hit_flash = 0)
{
    const SpriteFrame *mf = fr_morph_frames();
    const Sprite *mp = fr_morph_pages(a);
    if (!mf || anim < 0 || anim >= FROGS_MORPH_ANIM_COUNT)
        return;
    const SpriteAnimDef &d = FROGS_MORPH_ANIMS[anim];
    if (d.count == 0)
        return;
#ifdef __PSP__
    if(d.fps>0 && d.count>1){
        for(int ahead=1;ahead<=2;++ahead){
            int k=pick(d,t+ahead/d.fps,loop);
            forecast_pose(mp,mf[d.start+k],3-ahead);
        }
    }
#endif
    draw_f(r, mp, mf[d.start + pick(d, t, loop)], wx, wy, flip, scale, angle, 255, false,
           hit_flash);
}

void draw_bg(SDL_Renderer *r, const Assets &a, int anim, float t, float wx, float wy)
{
    const SpriteAnimDef &d = FROGS_BG_ANIMS[anim];
    const int fidx = d.start + pick(d, t, true);
#ifdef __PSP__
    const int cnt = frogs_bg_nat_count(fidx);
    const SpriteFrame *parts = frogs_bg_nat_parts(fidx);
    const Sprite *bpages = frogs_bg_nat_pages();
    for (int k = 0; k < cnt; ++k)
        draw_f(r, bpages, parts[k], wx, wy, false);
#else
    draw_f(r, a.frogs_bg, FROGS_BG_FRAMES[fidx], wx, wy, false);
#endif
}

// Tira de un rodillo (Material.mainTextureOffset): offset (u, v) en fracciones de la imagen. En x se repite. En y
// la textura es Clamp (tallfrog_slotman_slot_TEMP, wrapV 1): fuera de la tira sigue su fila del borde, en blanco;
// si se repite, arriba de la serpiente asoma la barba del demonio.
void draw_reel_strip(SDL_Renderer *r, const Sprite &spr, SDL_FRect quad, float u, float v)
{
    SDL_Texture *tex = spr.tex;
    if (!tex)
        return;
    int tw = 0, th = 0;
    SDL_QueryTexture(tex, nullptr, nullptr, &tw, &th);
    const float fu = u - std::floor(u);
    // Mitades en x: el corrimiento u mueve la textura hacia la izquierda (uv = uv0 + u).
    const float xs[2] = {fu * tw, 0.0f};
    const float xw[2] = {tw - fu * tw, fu * tw};
    // Trozos en y, de arriba (v + 1) a abajo (v). `out` es la parte del cuadro que cae fuera de la tira.
    const float out = v < -1.0f ? 1.0f : (v > 1.0f ? 1.0f : std::fabs(v));
    const float in_h = (1.0f - out) * th;
    const bool above = v >= 0.0f;
    const float ys[2] = {above ? 0.0f : th - in_h, above ? 0.0f : th - 1.0f};
    const float yh[2] = {above ? 1.0f : in_h, above ? in_h : 1.0f};
    const float yd[2] = {above ? out : 1.0f - out, above ? 1.0f - out : out}; // alto en pantalla
    float qy = quad.y;
    for (int j = 0; j < 2; ++j)
    {
        if (yd[j] <= 0.0f)
            continue;
        const float dh = quad.h * yd[j];
        float qx = quad.x;
        for (int i = 0; i < 2; ++i)
        {
            if (xw[i] <= 0.0f)
                continue;
            const float dw = quad.w * (xw[i] / (float)tw);
            const SDL_Rect src = {(int)xs[i], (int)ys[j], (int)(xw[i] + 0.5f), (int)(yh[j] + 0.5f)};
            const SDL_FRect dst = {qx, qy, dw, dh};
            if (src.w > 0 && src.h > 0 && dw >= 0.5f && dh >= 0.5f)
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
        draw_reel_strip(r, v.slot_flash[i] ? a.frogs_slot_flash : a.frogs_slot, quad, U[i], v.slot_offset[i]);
    }
}

// ParallaxLayer Comparative con la camara de `state.cam_x` (+-40): Booths 0.4, Stage y su publico 0.2, Tables -0.2,
// Plants -0.4. Hall (BG_MID) y Crowd_A van con el mundo.
const float PAR_BOOTHS = 0.4f, PAR_STAGE = 0.2f, PAR_TABLES = -0.2f, PAR_PLANTS = -0.4f;

void draw_backgrounds(SDL_Renderer *r, const Assets &a, float t, float cam)
{
    const float stage = cam * PAR_STAGE;
    draw_bg(r, a, BG_BOOTHS, t, cam * PAR_BOOTHS, 0.0f);
    draw_bg(r, a, BG_STAGE, t, stage, 0.0f);
    draw_bg(r, a, BG_CROWD_B, t, stage - 362.0f, 35.0f);
    draw_bg(r, a, BG_CROWD_GIRLS, t, stage + 30.0f, 92.0f);
    {
        const float leg = WAITER_WALK + WAITER_WAIT;
        const float wc = std::fmod(t, 2.0f * leg);
        const bool w_back = wc >= leg; // de vuelta: de izquierda a derecha
        const float wk = std::fmin((w_back ? wc - leg : wc) / WAITER_WALK, 1.0f);
        const float wx = stage + (w_back ? -WAITER_X : WAITER_X) * (1.0f - 2.0f * wk);
        const bool w_flip = w_back != WAITER_MOONWALK;
        const SpriteAnimDef &wd = FROGS_BG_ANIMS[BG_CROWD_WAITER];
        const int wfidx = wd.start + pick(wd, t, true);
#ifdef __PSP__
        const int wcnt = frogs_bg_nat_count(wfidx);
        const SpriteFrame *wparts = frogs_bg_nat_parts(wfidx);
        const Sprite *wbpages = frogs_bg_nat_pages();
        for (int k = 0; k < wcnt; ++k)
            draw_f(r, wbpages, wparts[k], wx, WAITER_Y, w_flip);
#else
        draw_f(r, a.frogs_bg, FROGS_BG_FRAMES[wfidx], wx, WAITER_Y, w_flip);
#endif
    }
    draw_bg(r, a, BG_MID, t, 0.0f, 0.0f);
    draw_bg(r, a, BG_CROWD_A, t, 15.0f, 13.0f);
}

void draw_tall(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (v.tall_hidden || !fr_frames() || !fr_pages(a)[0].tex)
        return;
    int id = v.tall_anim < 16 ? TALL_ANIM[v.tall_anim] : FT_IDLE;
    // OnBossDeath (Simple): SetTrigger("OnDeath") -> clip Death en bucle (hijo Death horneado en el cuadro);
    // con frogs_dead el core manda en tall_t los segundos desde OnDeath.
    const float tt = v.tall_t;
    if (v.frogs_dead)
        id = FT_DEATH;
    float y = TALL_Y;
    if (v.tall_anim == 12) // morph_cr: baja a (631, -314) con easeInOutSine en 1 s
    {
        const float k = v.tall_t < 1.0f ? v.tall_t : 1.0f;
        y = TALL_Y + (-314.0f - TALL_Y) * (0.5f - 0.5f * std::cos(k * 3.14159265f));
    }
    draw_main(r, a, id, tt, true, v.tall_x, y, false, 0.0, false, (v.hit_flash & 2u) ? 30 : 0);
}

void draw_short(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (v.short_hidden || !fr_frames() || !fr_pages(a)[0].tex)
        return;
    int id = v.short_anim < 19 ? SHORT_ANIM[v.short_anim] : FS_IDLE;
    if (v.frogs_dead) // OnDeath: clip Death en bucle (hijo Death con escala x -1, ya reflejado en el cuadro)
        id = FS_DEATH;
    draw_main(r, a, id, v.short_t, true, v.short_x, v.short_y, v.short_right != 0, 0.0, false,
              (v.hit_flash & 1u) ? 30 : 0);
    // PlayIntroEffect (evento a 0.25 s de Intro): polvo de 0.333 s donde esta la rana
    float dust = -1.0f;
    if (v.short_anim == 16 && v.short_t >= 0.25f)
        dust = v.short_t - 0.25f;
    else if (v.short_anim == 17)
        dust = v.short_t + 0.125f;
    if (dust >= 0.0f && dust < 0.3333f)
        draw_main(r, a, FS_INTRO_DUST, dust, false, v.short_x, v.short_y, false);
}

// Capa Enemies: pasada 0 = polvo de atras (-1000), rodillos, cuerpo (-100) y Coin_Slot (200); pasada 1 = Top
// (1000) y polvo de delante (2000). Entre las dos van las plataformas de la tragamonedas (orden 500).
void draw_machine(SDL_Renderer *r, const Assets &a, const FrogsView &v, int pass)
{
    const SpriteFrame *mf = fr_morph_frames();
    const Sprite *mp = fr_morph_pages(a);
    if (!v.morph_active || !mf || !mp[0].tex)
        return;
    const float s = MORPH_SCALE;
    // Dust_Effect: el polvo de atras (orden -1000) va detras de la maquina y el de delante (2000) encima
    const float dust_x = MORPH_X - 143.3f * s, dust_y = MORPH_Y + 70.0f * s;
    if (pass == 1)
    {
#ifdef __PSP__
        // The reels turn before MA_ATTACK. Give current poses
        // priority, then predict the transition, the overlay and the loop.
        if (!v.morph_dead && v.morph_anim >= 4 && v.morph_anim <= 6)
        {
            auto predict = [&](int clip, int local) {
                const auto &d = FROGS_MORPH_ANIMS[clip];
                if (local < d.count)
                    forecast_pose(mp, mf[d.start + local], 1);
            };
            if (v.morph_anim != 6)
            {
                predict(FM_ATTACK_START, 0);
                predict(FM_ATTACK_START, 2);
            }
            predict(FM_ATTACK_TOP, 0);
            predict(FM_ATTACK_LOOP, 0);
            predict(FM_ATTACK_LOOP, 2);
            if (v.morph_anim == 6)
            {
                // Match the stopped reel only. Never draw or change RNG here.
                const float off = v.slot_offset[0];
                if (std::fabs(off - 0.4f) < 0.01f)
                    predict(SLOT_SNAKE_IDLE, 0);
                else if (std::fabs(off + 0.095f) < 0.01f)
                {
                    predict(SLOT_TIGER_IDLE, 0);
                    predict(SLOT_TIGER_BULLET, 0);
                    predict(SLOT_TIGER_TOP, 0);
                }
                else if (std::fabs(off - 0.095f) < 0.01f)
                {
                    predict(SLOT_BISON_IDLE, 0);
                    predict(SLOT_BISON_LARGE, 0);
                    predict(SLOT_BISON_TOP, 0);
                }
            }
        }
#endif
        // Top solo tiene curva en attack_loop: en la transicion su sprite es nulo (Steam: 2448 muestras con Top, todas
        // en attack_loop con el mismo numero de cuadro que el cuerpo). Va en otherRenderers del HitFlash de la maquina.
        if (v.morph_anim == 7)
            draw_morph(r, a, FM_ATTACK_TOP, v.morph_t, true, MORPH_X, MORPH_Y, false, s, 0.0, (v.hit_flash & 4u) ? 30 : 0);
        if (!v.morph_dead && v.morph_anim == 0 && v.morph_t < FROGS_MORPH_ANIMS[FM_DUST].count / FROGS_MORPH_ANIMS[FM_DUST].fps)
            draw_morph(r, a, FM_DUST, v.morph_t, false, dust_x, dust_y, false, 1.0f);
        return;
    }
    if (!v.morph_dead && v.morph_anim == 0 && v.morph_t < FROGS_MORPH_ANIMS[FM_DUST_BACK].count / FROGS_MORPH_ANIMS[FM_DUST_BACK].fps)
        draw_morph(r, a, FM_DUST_BACK, v.morph_t, false, dust_x, dust_y, false, 1.0f);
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
    // HitFlash de Frog_Morphed tinta el cuerpo (includeSelf) y Top (otherRenderers, en la pasada 1)
    draw_morph(r, a, id, t, loop, MORPH_X, MORPH_Y, false, s, 0.0, (v.hit_flash & 4u) ? 30 : 0);
    // Capa "Mouth" del Animator: el hijo Coin_Slot (orden 200) se dibuja ENCIMA del cuerpo solo mientras
    // dura Shoot (0.25 s); en Idle su sprite es nulo. Antes reemplazaba al cuerpo y la maquina parpadeaba.
    if (v.mouth_t > 0.0f)
        draw_morph(r, a, FM_MOUTH_SHOOT, 0.25f - v.mouth_t, false, MORPH_X, MORPH_Y, false, s);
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
    // FrogsLevelShortClapBullet.go_cr: LookAt2D hacia la velocidad (extra = grados antihorario de Unity)
    for (int i = 0; i < FROGS_MAX_CLAPS; ++i)
        if (v.claps[i].alive)
            draw_main(r, a, FX_CLAP_BULLET, v.claps[i].age, true, v.claps[i].x, v.claps[i].y, false,
                      -v.claps[i].extra);
}

void draw_fireflies(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    for (int i = 0; i < FROGS_MAX_FIREFLIES; ++i)
    {
        const FrogsObj &o = v.fireflies[i];
        if (!o.alive)
            continue;
        const bool right = o.flag != 0;
        const int hf = ((v.hit_flash >> (3 + i)) & 1u) ? 90 : 0; // HitFlash del prefab Frogs_Tall_Firefly
        if (o.flag2)
            draw_main(r, a, FIREFLY_DEATH, 0.375f - o.extra, false, o.x, o.y, right, 0.0, false, hf);
        else if (o.kind == 2)
            draw_main(r, a, FIREFLY_IDLE, o.age, true, o.x, o.y, right, 0.0, false, hf);
        else if (o.kind == 4) // SetMovementPose: destino mas de lado que de alto y por debajo
            draw_main(r, a, FIREFLY_DOWN, o.age, true, o.x, o.y, right, 0.0, false, hf);
        else
            draw_main(r, a, FIREFLY_FWD, o.age, true, o.x, o.y, right, 0.0, false, hf);
    }
}

// Capa Effects (sobre proyectiles, bajo el Foreground): viento del abanico (hijo Wind de Frog_Tall, animado por
// Fan / Fan_Attack / Fan_End con el mismo reloj que la rana) y los efectos de fx.rs.
void draw_effects(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (!v.tall_hidden && !v.frogs_dead && v.tall_anim >= 1 && v.tall_anim <= 3)
    {
        static const int WIND[3] = {FT_WIND_START, FT_WIND_LOOP, FT_WIND_END};
        draw_main(r, a, WIND[v.tall_anim - 1], v.tall_t, v.tall_anim == 2, v.tall_x, TALL_Y, false);
    }
    static const int FX[5] = {FX_SPARK_A, FX_SPARK_B, FX_SPARK_C, FX_CLAP_EFFECT, FX_CLAP_BOUNCE};
    for (int i = 0; i < FROGS_MAX_FX; ++i)
    {
        const FrogsObj &o = v.fx[i];
        if (o.alive && o.kind < 5)
            draw_main(r, a, FX[o.kind], o.age, false, o.x, o.y, o.flag != 0, 0.0, o.flag2 != 0);
    }
}

void draw_coins(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    if (!fr_morph_frames() || !fr_morph_pages(a)[0].tex)
        return;
    for (int i = 0; i < FROGS_MAX_COINS; ++i)
        if (v.coins[i].alive)
            draw_morph(r, a, SLOT_COIN, v.coins[i].age, true, v.coins[i].x, v.coins[i].y, false);
}

void draw_slot_bullets(SDL_Renderer *r, const Assets &a, const FrogsView &v)
{
    const SpriteFrame *mf = fr_morph_frames();
    const Sprite *mp = fr_morph_pages(a);
    if (!mf || !mp[0].tex)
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
        {
            draw_morph(r, a, SLOT_TIGER_IDLE, t, true, o.x, o.y, false);
            // anim_level_frogs_slots_tiger_idle (10 cuadros a 24 fps) anima tambien el hijo Bullet con la secuencia
            // 1,2,3,1,2,3,1,2,3,2 (no un bucle de 3)
            static const int BALL[10] = {0, 1, 2, 0, 1, 2, 0, 1, 2, 1};
            const SpriteAnimDef &bd = FROGS_MORPH_ANIMS[SLOT_TIGER_BULLET];
            const int k = BALL[(t > 0.0f ? (int)(t * 24.0f) : 0) % 10];
            if (bd.count > k)
                draw_f(r, mp, mf[bd.start + k], o.x, o.y + o.extra, false);
            draw_morph(r, a, SLOT_TIGER_TOP, t, true, o.x, o.y, false);
            break;
        }
        case 2: // bisonte: llama chica a los 0.1 s y grande al acercarse el jugador
        {
            const bool big = (o.flag2 & 1) != 0, on = (o.flag2 & 2) != 0;
            const double ang = o.flag ? 0.0 : 180.0;
            const float fy = o.flag ? o.y + 30.0f : o.y + 30.0f - 115.0f;
            const float lg = FROGS_MORPH_ANIMS[SLOT_BISON_LARGE].count / FROGS_MORPH_ANIMS[SLOT_BISON_LARGE].fps;
            auto draw_flame = [&]() {
                if (!on)
                    return;
                if (big && o.extra < lg) // Big: large y luego large_loop
                    draw_morph(r, a, SLOT_BISON_LARGE, o.extra, false, o.x, fy, false, 1.0f, ang);
                else if (big)
                    draw_morph(r, a, SLOT_BISON_LARGE_LOOP, o.extra - lg, true, o.x, fy, false, 1.0f, ang);
                else
                    draw_morph(r, a, SLOT_BISON_SMALL, t, true, o.x, fy, false, 1.0f, ang);
            };
            // FrogsLevelBisonBullet.cs: la llama hacia abajo (!o.flag) va detras del cuerpo.
            if (!o.flag)
                draw_flame();
            draw_morph(r, a, SLOT_BISON_IDLE, t, true, o.x, o.y, false);
            if (o.flag)
                draw_flame();
            draw_morph(r, a, SLOT_BISON_TOP, t, true, o.x, o.y, false);
            break;
        }
        default: // oni (demonio): Frog_Oni.prefab no trae arte propio
        {
            // Raiz: tallfrog_slotman_platform_tiger_0001 tenido de amarillo (m_Color 0.945, 1, 0; orden 500).
            // ParryBox (505, rosa) y HurtBox (510, verde): sprite_square 32x32 con pivote al centro, escalado por
            // FrogsLevelOniBullet.SetSize (y = demonParryHeight / demonFlameHeight), centrado en (1, 118) y
            // (0.7, 114): el mismo rectangulo que usan hits.rs::oni_parry / oni_flame.
            const SpriteFrame &base = mf[FROGS_MORPH_ANIMS[SLOT_TIGER_IDLE].start];
            SDL_Texture *tex = mp[base.page].tex;
            if (tex)
            {
                SDL_SetTextureColorMod(tex, 241, 255, 0);
                draw_f(r, mp, base, o.x, o.y, false);
                SDL_SetTextureColorMod(tex, 255, 255, 255);
            }
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
            auto box = [&](float cx, float cy, float w, float h, Uint8 R, Uint8 G, Uint8 B) {
                SDL_SetRenderDrawColor(r, R, G, B, 255);
                const float z = g_cam_zoom;
                SDL_FRect q = {to_screen_fx(cx) - w * z * 0.5f, to_screen_fy(cy) - h * z * 0.5f, w * z, h * z};
                SDL_RenderFillRectF(r, &q);
            };
            // demonParryHeight = 15 y demonFlameHeight = 8 en Normal y Experto
            box(o.x + 1.0f, o.y + 118.0f, 32.0f * 1.6624894f, 32.0f * 15.0f, 255, 0, 248);
            box(o.x + 0.7f, o.y + 114.0f, 32.0f, 32.0f * 8.0f, 0, 208, 10);
            break;
        }
        }
    }
}
} // namespace

template <int N>
void lerp_frogs_objs(FrogsObj (&cur)[N], const FrogsObj (&prev)[N], float t)
{
    for (int i = 0; i < N; ++i)
    {
        if (cur[i].alive && prev[i].alive && cur[i].kind == prev[i].kind)
        {
            cur[i].x = render_lerp_pos(prev[i].x, cur[i].x, t);
            cur[i].y = render_lerp_pos(prev[i].y, cur[i].y, t);
        }
    }
}

void draw_frogs_world(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    // La camara sigue a Cuphead +-40 (frogs::camera_target) + temblor.
    g_cam_x = state.cam_x + state.shake_x;
    g_cam_y = state.shake_y;
    g_cam_zoom = 1.0f;
    SDL_SetRenderDrawColor(r, 20, 14, 24, 255);
    SDL_RenderClear(r);

    FrogsView v;
    if (!frogs_view(&state, &v))
        return;
    if (g_prev_game_state && g_render_alpha < 0.999f && g_prev_game_state->level_id == state.level_id)
    {
        FrogsView pv;
        if (frogs_view(g_prev_game_state, &pv))
        {
            const float t = g_render_alpha;
            v.short_x = render_lerp_pos(pv.short_x, v.short_x, t);
            v.short_y = render_lerp_pos(pv.short_y, v.short_y, t);
            v.tall_x = render_lerp_pos(pv.tall_x, v.tall_x, t);
            for (int i = 0; i < 3; ++i)
                v.slot_offset[i] = render_lerp_pos(pv.slot_offset[i], v.slot_offset[i], t, 0.5f); // salvo el 1 -> 0 del giro
            lerp_frogs_objs(v.fireballs, pv.fireballs, t);
            lerp_frogs_objs(v.claps, pv.claps, t);
            lerp_frogs_objs(v.fireflies, pv.fireflies, t);
            lerp_frogs_objs(v.coins, pv.coins, t);
            lerp_frogs_objs(v.slot_bullets, pv.slot_bullets, t);
            lerp_frogs_objs(v.fx, pv.fx, t);
        }
    }

    draw_backgrounds(r, assets, state.world_time, state.cam_x);
    draw_fireflies(r, assets, v);  // Frogs_Tall_Firefly: Default, detras de las ranas y de Cuphead
    draw_tall(r, assets, v);       // Enemies: Frog_Tall, order -100
    draw_machine(r, assets, v, 0); // Frog_Morphed, order -100 (y Coin_Slot 200)
    draw_fireballs(r, assets, v);  // Frogs_Short_Fireball, order -10: entre las dos ranas
    draw_short(r, assets, v);         // Frog_Short, order 0
    draw_slot_bullets(r, assets, v);  // Frog_Snake / Frogs_Tiger / Frogs_Bison / Frog_Oni: Enemies, order 500
    draw_machine(r, assets, v, 1); // Top 1000 y polvo de delante 2000

    draw_player_shadow(r, state, assets.cuphead);
    draw_vfx(r, state, assets, true);
    draw_player(r, state, assets.cuphead);
    draw_bullets(r, state, assets.cuphead);

    draw_claps(r, assets, v); // capa Projectiles
    draw_coins(r, assets, v);
    draw_effects(r, assets, v);
    draw_vfx(r, state, assets, false);

    // Foreground: mesas (order 90) y plantas (order 100)
    draw_bg(r, assets, BG_TABLES, state.world_time, state.cam_x * PAR_TABLES, 0.0f);
    draw_bg(r, assets, BG_PLANTS, state.world_time, state.cam_x * PAR_PLANTS, 0.0f);
}
