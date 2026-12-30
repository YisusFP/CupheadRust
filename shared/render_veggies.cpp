#include "render_anim.h"
#ifdef __PSP__
void forecast_pose(const Sprite*,const SpriteFrame&,unsigned);
extern const SpriteFrame *veggies_nat_potato_frames();
extern const SpriteFrame *veggies_nat_onion_frames();
extern const SpriteFrame *veggies_nat_carrot_frames();
extern const SpriteFrame *veggies_nat_radish_frames();
extern const SpriteFrame *veggies_nat_dirt_frames();
extern const Sprite *veggies_nat_potato_pages();
extern const Sprite *veggies_nat_onion_pages();
extern const Sprite *veggies_nat_carrot_pages();
extern const Sprite *veggies_nat_radish_pages();
extern const Sprite *veggies_nat_dirt_pages();
static inline const SpriteFrame *veg_potato_frames() { return veggies_nat_potato_frames(); }
static inline const SpriteFrame *veg_onion_frames()  { return veggies_nat_onion_frames(); }
static inline const SpriteFrame *veg_carrot_frames() { return veggies_nat_carrot_frames(); }
static inline const SpriteFrame *veg_radish_frames() { return veggies_nat_radish_frames(); }
static inline const SpriteFrame *veg_dirt_frames()   { return veggies_nat_dirt_frames(); }
static inline const Sprite *veg_potato_pages(const Assets &) { return veggies_nat_potato_pages(); }
static inline const Sprite *veg_onion_pages(const Assets &)  { return veggies_nat_onion_pages(); }
static inline const Sprite *veg_carrot_pages(const Assets &) { return veggies_nat_carrot_pages(); }
static inline const Sprite *veg_radish_pages(const Assets &) { return veggies_nat_radish_pages(); }
static inline const Sprite *veg_dirt_pages(const Assets &)   { return veggies_nat_dirt_pages(); }
#else
static inline const SpriteFrame *veg_potato_frames() { return POTATO_FRAMES; }
static inline const SpriteFrame *veg_onion_frames()  { return ONION_FRAMES; }
static inline const SpriteFrame *veg_carrot_frames() { return CARROT_FRAMES; }
static inline const SpriteFrame *veg_radish_frames() { return RADISH_FRAMES; }
static inline const SpriteFrame *veg_dirt_frames()   { return DIRT_FRAMES; }
static inline const Sprite *veg_potato_pages(const Assets &a) { return a.potato; }
static inline const Sprite *veg_onion_pages(const Assets &a)  { return a.onion; }
static inline const Sprite *veg_carrot_pages(const Assets &a) { return a.carrot; }
static inline const Sprite *veg_radish_pages(const Assets &a) { return a.radish; }
static inline const Sprite *veg_dirt_pages(const Assets &a)   { return a.dirt; }
#endif

#include "veggies_kf.h"

static const float CARROT_SPARK_LEN = 17.0f / 24.0f; // carrot_spark_timer del core
#include <algorithm>
#include <cmath>

static Uint8 calc_fade_alpha(float t, float start_t, float end_t)
{
    if (t >= end_t)
        return 0;
    if (t <= start_t)
        return 255;
    float frac = (end_t - t) / (end_t - start_t);
    int a = (int)(frac * 255.0f);
    return (Uint8)(a < 0 ? 0 : (a > 255 ? 255 : a));
}

static void draw_onion_streams(SDL_Renderer *r, const Enemy &e, const Assets &assets)
{
    if (e.phase != 1)
        return;
    int aid = -1;
    float st = 0.0f;
    if (e.anim_id == 1)
    {
        constexpr float in_dur = 5.0f / 24.0f;
        if (e.anim_time < in_dur)
        {
            aid = ONION_STREAM_IN;
            st = e.anim_time;
        }
        else
        {
            aid = ONION_STREAM;
            st = e.anim_time - in_dur;
        }
    }
    else if (e.anim_id == 2 && e.anim_time < 7.0f / 24.0f)
    {
        aid = ONION_STREAM_OUT;
        st = e.anim_time;
    }
    if (aid < 0)
        return;

    const SpriteFrame *oframes = veg_onion_frames();
    if (!oframes)
        return;
    const SpriteAnimDef &sa = ONION_ANIMS[aid];
    const SpriteFrame &f = oframes[sa.start + pick_anim_frame(sa, st, false)];
    // Veggies_Onion.prefab: raiz (0,-115) + Roots (0,160) + RightRoot (17.1, 17.6)
    // / LeftRoot (-63.9, 21.8) -> ojos exactos en mundo (17.1, 62.6) y (-63.9, 66.8)
    draw_sprite_frame(r, veg_onion_pages(assets), f, to_screen_fx(17.1f), to_screen_fy(62.6f), false, false);
    draw_sprite_frame(r, veg_onion_pages(assets), f, to_screen_fx(-63.9f), to_screen_fy(66.8f), true, false);
}

// anim_level_veggies_carrot_in.anim: curvas de sprites 'Dirt_Front' (29 claves) y 'Dirt'
// (10 claves). front_0001..0018 son contiguos desde CARROT_DIRT_SHAKE.start y
// back_0009..0018 desde CARROT_DIRT_BACK.start.
static int carrot_in_dirt_index(float t, bool front)
{
    static const float T_FRONT[29] = {0.0f, 0.0416667f, 0.0833333f, 0.125f, 0.1666667f, 0.25f,
        0.2916667f, 0.3333333f, 0.375f, 0.5f, 0.5416667f, 0.5833333f, 0.625f, 0.6666667f, 0.7083333f,
        0.75f, 0.7916667f, 0.8333333f, 0.875f, 0.9166667f, 0.9583333f, 1.0f, 1.0416667f, 1.0833333f,
        1.125f, 1.1666667f, 1.2083333f, 1.25f, 1.3333333f};
    static const uint8_t F_FRONT[29] = {1, 2, 3, 4, 5, 4, 3, 2, 1, 2, 4, 3, 5, 4, 6,
        5, 7, 6, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    static const float T_BACK[10] = {0.9166667f, 0.9583333f, 1.0f, 1.0416667f, 1.0833333f,
        1.125f, 1.1666667f, 1.2083333f, 1.25f, 1.3333333f};
    if (front)
    {
        int idx = 0;
        for (int i = 0; i < 29 && t >= T_FRONT[i]; i++)
            idx = F_FRONT[i] - 1;
        return idx;
    }
    if (t < T_BACK[0])
        return -1;
    int idx = 9;
    for (int i = 0; i < 10 && t >= T_BACK[i]; i++)
        idx = i;
    return idx;
}

// anim_level_veggies_potato_in.anim: curva exacta de Dirt_Front antes de salir (0..0.875s);
// front_0001..0018 son contiguos desde DIRT_FRAMES[0]..DIRT_FRAMES[17].
static int potato_shake_dirt_index(float t)
{
    static const float T[18] = {0.0f, 0.0416667f, 0.0833333f, 0.125f, 0.1666667f, 0.25f,
        0.2916667f, 0.3333333f, 0.375f, 0.5f, 0.5416667f, 0.5833333f, 0.625f, 0.6666667f,
        0.7083333f, 0.75f, 0.7916667f, 0.8333333f};
    static const uint8_t F[18] = {1, 2, 3, 4, 5, 4, 3, 2, 1, 2, 4, 3, 5, 4, 6, 5, 7, 6};
    int idx = 0;
    for (int i = 0; i < 18 && t >= T[i]; i++)
        idx = F[i] - 1;
    return idx;
}

void draw_enemy(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const Enemy &e = state.enemy;
    // La Papa emerge en potatoStart_cr (t=1.0s), junto con Cuphead y el locutor
    if (!e.alive || (state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < INTRO_POTATO_SPAWN))
        return;
    const int screen = e.phase == 0 ? 30 : 40; // mat_boss_screen_30 la Papa y _40 la Cebolla y la Zanahoria
    const SpriteFrame *pframes = veg_potato_frames();
    const SpriteFrame *oframes = veg_onion_frames();
    const SpriteFrame *cframes = veg_carrot_frames();
    const SpriteFrame *dtframes = veg_dirt_frames();
    if (!pframes || !oframes || !cframes || !dtframes)
        return;

    // Raices de Veggies_Potato, _Onion y _Carrot: los cuadros llevan el pivote de Unity (tools/add_isle1_art.py)
    float base_x = to_screen_fx(e.phase == 0 ? 245.0f : 0.0f);
    float base_y = to_screen_fy(e.phase == 0 ? -90.0f : (e.phase == 1 ? -115.0f : -181.0f));

    // Zanahoria en In: la tierra frontal (hijo Dirt_Front en (0,0) sobre la raiz (0,-181))
    // la mantiene tapada durante el primer estiron y se abre al salir en el segundo.
    if (e.phase == 2 && e.anim_id == 4)
    {
        float dx = to_screen_fx(0.0f);
        float dy = to_screen_fy(-181.0f);
        int back = carrot_in_dirt_index(e.anim_time, false);
        if (back >= 0)
            draw_sprite_frame(r, veg_carrot_pages(assets), cframes[CARROT_ANIMS[CARROT_DIRT_BACK].start + back], dx, dy, false, false);
        // anim_level_veggies_carrot_in: sprite nulo hasta 0.9167s y luego intro_0001..0025 a 24 fps
        const int in_f = veggies_kf_frame(CARROT_KF_IN, e.anim_time);
        if (in_f >= 0)
            draw_sprite_frame(r, veg_carrot_pages(assets), cframes[in_f], base_x, base_y, false, e.hit_flash > 0.083f, 255, 40);
        int front = carrot_in_dirt_index(e.anim_time, true);
        draw_sprite_frame(r, veg_carrot_pages(assets), cframes[CARROT_ANIMS[CARROT_DIRT_SHAKE].start + front], dx, dy, false, false);
        return;
    }

    // Dirt layers: Potato at (245,-90), Onion at (-170,+12) -> (-170,-103), Carrot at root
    float dirt_x = (e.phase == 0) ? to_screen_fx(245.0f) : (e.phase == 1) ? to_screen_fx(-170.0f) : to_screen_fx(0.0f);
    float dirt_y = (e.phase == 0) ? to_screen_fy(-90.0f) : (e.phase == 1) ? to_screen_fy(-103.0f) : to_screen_fy(-181.0f);
    const SpriteAnimDef *danims = (e.phase < 2) ? DIRT_ANIMS : CARROT_ANIMS;
    const SpriteFrame *dframes = (e.phase < 2) ? dtframes : cframes;
    const Sprite *dpages = (e.phase < 2) ? veg_dirt_pages(assets) : veg_carrot_pages(assets);
    int id_shake = (e.phase < 2) ? (int)DIRT_SHAKE : (int)CARROT_DIRT_SHAKE;
    int id_front = (e.phase < 2) ? (int)DIRT_FRONT : (int)CARROT_DIRT_FRONT;
    int id_back = (e.phase < 2) ? (int)DIRT_BACK : (int)CARROT_DIRT_BACK;

    bool use_shake = (e.anim_id == 4 && e.anim_time < 0.875f);
    float dirt_t = (e.anim_id == 4)
                 ? (use_shake ? e.anim_time : (e.anim_time - 0.875f))
                 : 99.0f;
    Uint8 dirt_alpha = 255;
    if (e.phase == 0 && e.anim_id == 5)
        dirt_alpha = calc_fade_alpha(e.anim_time, 3.375f, 3.500f);
    else if (e.phase == 1 && e.anim_id == 5)
        dirt_alpha = calc_fade_alpha(e.anim_time, 2.583f, 3.417f);

    if (!use_shake && dirt_alpha > 0)
    {
        const SpriteAnimDef &dba = danims[id_back];
        int fidx = dba.start + pick_anim_frame(dba, dirt_t, false);
        draw_sprite_frame(r, dpages, dframes[fidx], dirt_x, dirt_y, false, false, dirt_alpha);
    }
    // anim_level_veggies_potato_shoot: al escupir (cuadro 6) el monton de delante se queda solo con su borde y el resto
    // pasa atras (hijo Dirt_Shit, orden -10)
    const bool spitting = e.phase == 0 && e.anim_id == 1 && e.anim_time >= 6.0f / 24.0f;
    if (spitting)
        draw_sprite_frame(r, dpages, dframes[DIRT_KF_SHOOT.f[0]], dirt_x, dirt_y, false, false);

    bool show_boss = !use_shake;
    if (e.phase == 0 && e.anim_id == 5 && e.anim_time >= 3.333f)
        show_boss = false;
    else if (e.phase == 1 && e.anim_id == 4 && e.anim_time < 0.9166667f)
        show_boss = false; // anim_level_veggies_onion_in: sprite nulo hasta 0.9167s (solo tierra)
    else if (e.phase == 1 && e.anim_id == 5 && e.anim_time >= 2.583f)
        show_boss = false;
    else if (e.phase == 1 && e.anim_id == 7 && e.anim_time >= 3.708f)
        show_boss = false;

    // Clips de Papa/Cebolla reproducidos con la curva de sprites exacta de Unity (veggies_kf.h):
    // >= 0 indice en POTATO_FRAMES/ONION_FRAMES, -1 sprite nulo, -2 sin tabla (ruta antigua).
    const auto pose_at = [&](float pose_time) {
        int kf_frame = -2;
        if (show_boss && e.phase == 0)
        {
            if (e.anim_id == 0)
                kf_frame = veggies_kf_frame(POTATO_KF_IDLE, pose_time);
            else if (e.anim_id == 5)
                kf_frame = veggies_kf_frame(POTATO_KF_DEATH, pose_time);
        }
        else if (show_boss && e.phase == 1)
        {
            if (e.anim_id == 0 || e.anim_id == 3)
                kf_frame = veggies_kf_frame(ONION_KF_IN_IDLE, pose_time);
            else if (e.anim_id == 4)
                kf_frame = veggies_kf_frame(ONION_KF_IN, pose_time);
            else if (e.anim_id == 6)
                kf_frame = veggies_kf_frame(ONION_KF_SAD_START, pose_time);
            else if (e.anim_id == 1)
            {
                // StartCrying llega 1/24s antes del final de Sad_Start / Sad_Cry_Break (ambos acaban en
                // veggie_onion_cry_0018); Sad_Cry_Attack empieza cuando termina ese ultimo frame.
                const float attack_start = 1.0f / 24.0f;
                kf_frame = (pose_time < attack_start)
                         ? ONION_KF_SAD_START.f[ONION_KF_SAD_START.len - 1]
                         : veggies_kf_frame(ONION_KF_CRY_ATTACK, pose_time - attack_start);
            }
            else if (e.anim_id == 2)
                kf_frame = veggies_kf_frame(ONION_KF_CRY_BREAK, pose_time);
            else if (e.anim_id == 5)
                kf_frame = veggies_kf_frame(ONION_KF_DIE, pose_time);
            else if (e.anim_id == 7)
                kf_frame = veggies_kf_frame(ONION_KF_BASHFUL, pose_time);
        }
        else if (show_boss && e.phase == 2)
        {
            // Idle 0.9167s, Attack_Start, Attack_Idle (12 fps, cuerpo + Eyes), Attack_End y Death
            // (1.4583s en bucle: el estado Death no tiene salida)
            if (e.anim_id == 0)
                kf_frame = veggies_kf_frame(CARROT_KF_IDLE, pose_time);
            else if (e.anim_id == 3)
                kf_frame = veggies_kf_frame(CARROT_KF_ATTACK_START, pose_time);
            else if (e.anim_id == 1)
                kf_frame = veggies_kf_frame(CARROT_KF_ATTACK_IDLE, pose_time);
            else if (e.anim_id == 6)
                kf_frame = veggies_kf_frame(CARROT_KF_ATTACK_END, pose_time);
            else if (e.anim_id == 5)
                kf_frame = veggies_kf_frame(CARROT_KF_DEATH, pose_time);
        }
        return kf_frame;
    };
    const int kf_frame = pose_at(e.anim_time);
    if (kf_frame >= 0)
    {
        const SpriteFrame *kfr = (e.phase == 0) ? pframes : (e.phase == 1) ? oframes : cframes;
        const Sprite *kpg = (e.phase == 0) ? veg_potato_pages(assets) : (e.phase == 1) ? veg_onion_pages(assets) : veg_carrot_pages(assets);
#ifdef __PSP__
        for (int i=1; i<=2; ++i) {
            const int next=pose_at(e.anim_time+i/24.f);
            if(next>=0 && next!=kf_frame)forecast_pose(kpg,kfr[next],3-i);
        }
#endif
        draw_sprite_frame(r, kpg, kfr[kf_frame], base_x, base_y, false, e.hit_flash > 0.083f, 255, screen);
    }
    else if (show_boss && kf_frame == -2)
    {
        int aid = 0;
        float anim_t = e.anim_time;
        const SpriteAnimDef *anims;
        const SpriteFrame *frames;
        const Sprite *pages;
        if (e.phase == 0)
        {
            anims = POTATO_ANIMS;
            frames = pframes;
            pages = veg_potato_pages(assets);
            if (e.anim_id == 5 && e.anim_time >= 1.875f)
            {
                aid = POTATO_LEAVE;
                anim_t = e.anim_time - 1.875f;
            }
            else
            {
                aid = (e.anim_id < POTATO_ANIM_COUNT) ? e.anim_id : (int)POTATO_IDLE;
                if (e.anim_id == 4)
                    anim_t = e.anim_time - 0.875f;
            }
        }
        else if (e.phase == 1)
        {
            anims = ONION_ANIMS;
            frames = oframes;
            pages = veg_onion_pages(assets);
            if (e.anim_id == 1) aid = ONION_CRY;
            else if (e.anim_id == 2) aid = ONION_CRY_BREAK;
            else if (e.anim_id == 4)
            {
                // anim_level_veggies_onion_in: primer sprite a los 0.9167s
                aid = ONION_INTRO;
                anim_t = (e.anim_time > 0.9166667f) ? (e.anim_time - 0.9166667f) : 0.0f;
            }
            else if (e.anim_id == 5)
            {
                if (e.anim_time >= 1.250f) { aid = ONION_LEAVE; anim_t = e.anim_time - 1.250f; }
                else aid = ONION_DEATH;
            }
            else if (e.anim_id == 6) aid = ONION_SAD_START;
            else if (e.anim_id == 7) aid = ONION_BASHFUL;
            else aid = ONION_IDLE;
        }
        else
        {
            anims = CARROT_ANIMS;
            frames = cframes;
            pages = veg_carrot_pages(assets);
            if (e.anim_id == 1) aid = CARROT_SHOOT;
            else if (e.anim_id == 3) aid = CARROT_ATTACK_START;
            else if (e.anim_id == 6) aid = CARROT_ATTACK_END;
            else if (e.anim_id == 4)
            {
                // anim_level_veggies_carrot_in: sprite nulo hasta 0.9167s
                aid = CARROT_INTRO;
                anim_t = (e.anim_time > 0.9166667f) ? (e.anim_time - 0.9166667f) : 0.0f;
            }
            else if (e.anim_id == 5) aid = CARROT_DEATH;
            else aid = CARROT_IDLE;
        }

        const SpriteAnimDef &anim = anims[aid];
        int local_frame = pick_anim_frame(anim, anim_t, aid == 0 && e.phase < 2);
#ifdef __PSP__
        if(local_frame+1<anim.count)forecast_pose(pages,frames[anim.start+local_frame+1],2);
#endif
        draw_sprite_frame(r, pages, frames[anim.start + local_frame], base_x, base_y, false, e.hit_flash > 0.083f, 255, screen);
    }

    if (e.phase == 2 && state.veggies.carrot_spark_timer > 0.0f)
    {
        // anim_level_veggies_carrot_hypno_effect_a: 18 sprites a 24 fps, OnEffectComplete @0.7083s
        const int sf = veggies_kf_frame(CARROT_KF_SPARK, CARROT_SPARK_LEN - state.veggies.carrot_spark_timer);
        draw_sprite_frame(r, veg_carrot_pages(assets), cframes[sf], to_screen_fx(-9.0f), to_screen_fy(280.3f), false, false);
    }

    // anim_level_veggies_onion_in: tierra que se le cae a la Cebolla (hijo Dirt, orden 1), cuadros 36 a 48
    if (e.phase == 1 && e.anim_id == 4)
    {
        const int crumbs = veggies_kf_frame(ONION_KF_DIRT_IN, e.anim_time);
        if (crumbs >= 0)
            draw_sprite_frame(r, veg_onion_pages(assets), oframes[crumbs], base_x, base_y, false, false);
    }

    if (dirt_alpha > 0)
    {
        int fidx;
        if (spitting)
            fidx = DIRT_KF_SHOOT.f[6];
        else if (e.phase <= 1 && use_shake)
            fidx = potato_shake_dirt_index(dirt_t);
        else if (e.phase <= 1 && e.anim_id == 4)
            fidx = danims[id_front].start + 2 + std::min(10, (int)(dirt_t * 24.0f));
        else
        {
            const SpriteAnimDef &dfa = danims[use_shake ? id_shake : id_front];
            fidx = dfa.start + pick_anim_frame(dfa, dirt_t, false);
        }
        draw_sprite_frame(r, dpages, dframes[fidx], dirt_x, dirt_y, false, false, dirt_alpha);
    }

    // Veggies_Onion.prefab: capa Arms (order 3) se dibuja POR DELANTE de Dirt_Front (order 2), con el cuadro del cuerpo.
    if (e.phase == 1 && show_boss)
    {
        int arm_kf = -1;
        if (e.anim_id == 0 || e.anim_id == 3)
            arm_kf = veggies_kf_frame(ONION_KF_ARMS_IDLE, e.anim_time);
        else if (e.anim_id == 7)
            arm_kf = veggies_kf_frame(ONION_KF_ARMS_BASHFUL, e.anim_time);
        else if (e.anim_id == 4)
            arm_kf = veggies_kf_frame(ONION_KF_ARMS_IN, e.anim_time);
        if (arm_kf >= 0)
            draw_sprite_frame(r, veg_onion_pages(assets), oframes[arm_kf], base_x, base_y, false, e.hit_flash > 0.083f, 255, screen);
    }

    // Los chorros van en la capa Map (orden 4) del original, por encima del jefe y de la tierra
    draw_onion_streams(r, e, assets);
}

void draw_bg_carrots(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const SpriteFrame *cframes = veg_carrot_frames();
    if (!cframes)
        return;
    const SpriteAnimDef &anim = CARROT_ANIMS[CARROT_BG];
    int fidx = anim.start + pick_anim_frame(anim, state.world_time, false);
    const SpriteFrame &f = cframes[fidx];
    SDL_Texture *tex = veg_carrot_pages(assets)[f.page].tex;
    if (!tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    for (int i = 0; i < MAX_BG_CARROTS; i++)
    {
        const BgCarrot &bg = state.veggies.bg_carrots[i];
        if (!bg.active)
            continue;
        SDL_FRect dst = {to_screen_fx(bg.x) + (float)f.ox, to_screen_fy(bg.y) + (float)f.oy, (float)f.w, (float)f.h};
        SDL_RenderCopyF(r, tex, &src, &dst);
    }
}

void draw_radish(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const Radish &rad = state.veggies.radish;
    const SpriteFrame *rframes = veg_radish_frames();
    if (!rad.active || !rframes)
        return;
    if (rad.anim_id == 2) // hijo Leaves (capa Default): sus hojas vuelan mientras el cuerpo ya es humo
    {
        const int leaves = veggies_kf_frame(RADISH_KF_DEATH_LEAVES, rad.anim_time);
        if (leaves >= 0)
            draw_sprite_frame(r, veg_radish_pages(assets), rframes[leaves], to_screen_fx(rad.x), to_screen_fy(rad.y),
                              rad.facing < 0, false);
    }
    const int fidx = veggies_kf_frame(rad.anim_id == 0 ? RADISH_KF_INTRO : rad.anim_id == 1 ? RADISH_KF_MOVE : RADISH_KF_DEATH,
                                      rad.anim_time);
    if (fidx < 0)
        return;
    const SpriteFrame &f = rframes[fidx];
    SDL_Texture *tex = veg_radish_pages(assets)[f.page].tex;
    if (!tex)
        return;
    float sx = to_screen_fx(rad.x);
    float sy = to_screen_fy(rad.y);
    bool flip_x = (rad.facing < 0);
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float draw_x = flip_x ? (sx - (float)f.ox - (float)f.w) : (sx + (float)f.ox);
    SDL_FRect dst = {draw_x, sy + (float)f.oy, (float)f.w, (float)f.h};
    SDL_RendererFlip flip = flip_x ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    SDL_FPoint pivot = {sx - draw_x, -((float)f.oy)};
    double rot = (rad.anim_id == 1) ? (double)(-rad.rot * (360.0f / 3.14159265f)) : 0.0;
    SDL_RenderCopyExF(r, tex, &src, &dst, rot, &pivot, flip);
    if (rad.hit_flash > 0.083f)
        draw_hit_screen(r, tex, src, dst, rot, flip, &pivot, 70); // mat_boss_screen_70
}

void draw_enemy_bullet(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    const SpriteFrame *pframes = veg_potato_frames();
    const SpriteFrame *oframes = veg_onion_frames();
    const SpriteFrame *cframes = veg_carrot_frames();
    if (!pframes || !oframes || !cframes)
        return;
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        const EnemyBullet &eb = state.enemy_Bullets[i];
        if (!eb.active)
            continue;
        const SpriteAnimDef *anims;
        const SpriteFrame *frames;
        const Sprite *pages;
        int aid;
        if (eb.kind == 0)
        {
            anims = POTATO_ANIMS; frames = pframes; pages = veg_potato_pages(assets);
            aid = eb.parryable ? POTATO_PINK : POTATO_SHOT;
        }
        else if (eb.kind == 1)
        {
            anims = ONION_ANIMS; frames = oframes; pages = veg_onion_pages(assets);
            aid = eb.parryable ? ONION_PINK : ONION_TEAR;
        }
        else
        {
            anims = CARROT_ANIMS; frames = cframes; pages = veg_carrot_pages(assets);
            aid = CARROT_RING;
        }
        if (eb.kind == 2 || eb.kind == 4)
        {
            // projectile_in (6 sprites a 24 fps en bucle) y Dead_A / Dead_B: la variante la elige el
            // core al azar (RandomizeVariant) y la guarda en hp (0 = A, 1 = B)
            const VeggiesKf &bk = (eb.kind == 2) ? CARROT_KF_BOMB : (eb.hp >= 0.5f) ? CARROT_KF_BOMB_DEATH_B : CARROT_KF_BOMB_DEATH_A;
            const SpriteFrame &bf = cframes[veggies_kf_frame(bk, eb.anim_time)];
            const float scale = 1.0f + 0.01f * eb.scale_pct;
            if (eb.kind == 2)
            {
                double angle = (double)(std::atan2(-eb.vy, eb.vx) * (180.0f / 3.14159265f) - 90.0f);
                draw_rotated_sprite_frame(r, veg_carrot_pages(assets), bf, to_screen_fx(eb.x), to_screen_fy(eb.y), angle, false, scale);
            }
            else
                draw_rotated_sprite_frame(r, veg_carrot_pages(assets), bf, to_screen_fx(eb.x), to_screen_fy(eb.y), 0.0, false, scale);
            continue;
        }
        if (eb.kind == 1)
        {
            // anim_level_veggies_onion_tear_projectile_a (12 fps, loop) / _pink (12 fps, LoopTime=0:
            // se queda en tear_drop_pink_0003, como en las trazas de Steam)
            const int tf = veggies_kf_frame(eb.parryable ? ONION_KF_PINK : ONION_KF_TEAR, eb.anim_time);
            draw_sprite_frame(r, veg_onion_pages(assets), oframes[tf], to_screen_fx(eb.x), to_screen_fy(eb.y), false, false);
            continue;
        }
        const SpriteAnimDef &anim = anims[aid];
        // anim_level_veggies_potato_projectile_a / _parryable: 8 y 4 sprites a 24 fps (el atlas
        // empaquetado trae 18 y 14 fps)
        const float fps = (eb.kind == 0) ? 24.0f : anim.fps;
        int s = (eb.anim_time > 0.0f) ? (int)(eb.anim_time * fps) : 0;
        int local_frame;
        if (eb.kind == 3 && anim.count > 6)
            local_frame = (s < 6) ? s : (6 + ((s - 6) % (anim.count - 6)));
        else if (!anim.loop)
            local_frame = (s < anim.count) ? s : (anim.count - 1);
        else
            local_frame = s % anim.count;

        const SpriteFrame &f = frames[anim.start + local_frame];
        const float x = to_screen_fx(eb.x);
        const float y = to_screen_fy(eb.y);
        draw_sprite_frame(r, pages, f, x, y, false, false);
    }
}

static void draw_atlas_vfx(SDL_Renderer *r, const Sprite *pages, const SpriteAnimDef *anims,
                           const SpriteFrame *frames, int aid, float t, float sx, float sy, bool flip_x = false)
{
    const SpriteAnimDef &anim = anims[aid];
    int fidx = anim.start + pick_anim_frame(anim, t, false);
    draw_sprite_frame(r, pages, frames[fidx], sx, sy, flip_x, false);
}

void draw_vfx(SDL_Renderer *r, const GameState &state, const Assets &assets, bool behind_player)
{
#ifdef __PSP__
    if(behind_player){
        extern void draw_psp_sparks(SDL_Renderer*,const GameState&);
        draw_psp_sparks(r,state);
    }
#endif
    for (int i = 0; i < MAX_VFX; i++)
    {
        const Vfx &v = state.vfx[i];
        if (!v.active)
            continue;
        bool is_behind = (v.kind == VFX_PEASHOT_MUZZLE || v.kind == VFX_EX_CHARGE || v.kind == VFX_EX_DUST || v.kind == VFX_DASH_DUST);
#ifdef __PSP__
        if(v.kind==VFX_PEASHOT_MUZZLE)is_behind=(v.variant&4)==0;
#endif
        if (is_behind != behind_player)
            continue;
        float sx = to_screen_fx(v.x);
        float sy = to_screen_fy(v.y);
#ifdef __PSP__
        if(v.kind==VFX_PEASHOT_MUZZLE){
            static Sprite blue=load_sprite(r,"assets/psp_blue_flash.gu",SDL_BLENDMODE_BLEND);
            if(blue.tex){
                int index=std::min(3,int(v.anim_time*20.f+0.0001f));
                const SDL_Rect src={32*index,0,32,64};
                const float d=120.f*g_cam_zoom;
                const SDL_FRect dst={sx-d*.5f,sy-d*.5f,d,d};
                SDL_RenderCopyExF(r,blue.tex,&src,&dst,0,nullptr,v.facing<0?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
                continue;
            }
        }
#endif
        if (v.kind == VFX_PARRY)
        {
            int step = (v.anim_time > 0.0f) ? (int)(v.anim_time * 24.0f) : 0;
            int aid = (step % 2 == 0) ? ANIM_PARRY_FX_B : ANIM_PARRY_FX;
            draw_atlas_vfx(r, assets.cuphead, CUPHEAD_ANIMS, CUPHEAD_FRAMES, aid, v.anim_time * 0.5f, sx, sy);
        }
        else if (v.kind == VFX_POTATO_SPIT)
        {
            if (const SpriteFrame *pf = veg_potato_frames())
                draw_sprite_frame(r, veg_potato_pages(assets), pf[veggies_kf_frame(POTATO_KF_SPIT_FX, v.anim_time)], sx, sy, false, false);
        }
        else if (v.kind == VFX_POTATO_SHOT_DIE)
        {
            if (const SpriteFrame *pf = veg_potato_frames())
                draw_sprite_frame(r, veg_potato_pages(assets), pf[veggies_kf_frame(POTATO_KF_SHOT_DIE, v.anim_time)], sx, sy, false, false);
        }
        else if (v.kind == VFX_POTATO_PINK_DIE)
        {
            if (const SpriteFrame *pf = veg_potato_frames())
                draw_atlas_vfx(r, veg_potato_pages(assets), POTATO_ANIMS, pf, POTATO_PINK_DIE, v.anim_time, sx, sy);
        }
        else if (v.kind == VFX_ONION_TEAR_DIE)
        {
            // Siempre Death_A (A -> Death_A en el Animator); Die() voltea al azar con scale.x = +-1
            if (const SpriteFrame *of = veg_onion_frames())
            {
                const int tf = veggies_kf_frame(ONION_KF_TEAR_DIE, v.anim_time);
                draw_sprite_frame(r, veg_onion_pages(assets), of[tf], sx, sy, v.facing < 0, false);
            }
        }
        else if (v.kind == VFX_ONION_PINK_DIE)
        {
            if (const SpriteFrame *of = veg_onion_frames())
                draw_atlas_vfx(r, veg_onion_pages(assets), ONION_ANIMS, of, ONION_PINK_DIE, v.anim_time, sx, sy, v.facing < 0);
        }
        else if (v.kind == VFX_CARROT_RING_DIE)
        {
            if (const SpriteFrame *cf = veg_carrot_frames())
                draw_atlas_vfx(r, veg_carrot_pages(assets), CARROT_ANIMS, cf, CARROT_RING_DIE, v.anim_time, sx, sy);
        }
        else if (v.kind == VFX_DEVIL_BOUNCE || v.kind == VFX_DEVIL_BOUNCE_PINK)
        {
            int daid = (v.kind == VFX_DEVIL_BOUNCE_PINK) ? DEVIL_FLAME_BOUNCE_PINK : DEVIL_FLAME_BOUNCE;
            const SpriteAnimDef &da = DEVIL_P1_ANIMS[daid];
            int df = da.start + pick_anim_frame(da, v.anim_time, false);
            draw_devil_frame(r, assets.devil_p1, DEVIL_P1_FRAMES[df], sx, sy, false, false);
        }
        else if (v.kind == VFX_DEVIL_SPARKLE || v.kind == VFX_DEVIL_SPARKLE_PINK)
        {
            const int daid = (v.kind == VFX_DEVIL_SPARKLE_PINK) ? DEVIL_FLAME_ZAP_CORE_PINK : DEVIL_FLAME_ZAP_CORE;
            const SpriteAnimDef &da = DEVIL_P1_ANIMS[daid];
            const int frame = std::min(static_cast<int>(v.anim_time * da.fps), da.count - 1);
            const Uint8 alpha = static_cast<Uint8>(std::min(255, (da.count - frame) * 100));
            draw_devil_frame(r, assets.devil_p1, DEVIL_P1_FRAMES[da.start + frame], sx, sy,
                             false, false, 0.90f, 255, 255, 255, alpha);
        }
        else if (v.kind == VFX_BOSS_EXPLO)
        {
            if (v.variant == 1)
            {
                const SpriteAnimDef &ea = EXPLO_ANIMS[BOSS_EXPLO];
                const SpriteFrame &ef = EXPLO_FRAMES[ea.start + pick_anim_frame(ea, v.anim_time, false)];
                SDL_Texture *etex = assets.explo[ef.page].tex;
                if (etex)
                {
                    float es = 0.55f * g_cam_zoom;
                    SDL_Rect esrc = {ef.x, ef.y, ef.w, ef.h};
                    SDL_FRect edst = {sx + ef.ox * es, sy + ef.oy * es, ef.w * es, ef.h * es};
                    SDL_RenderCopyF(r, etex, &esrc, &edst);
                }
            }
            else
            {
                draw_atlas_vfx(r, assets.explo, EXPLO_ANIMS, EXPLO_FRAMES, BOSS_EXPLO, v.anim_time, sx, sy);
            }
        }
        else if (v.kind == VFX_RADISH_POOF)
        {
            if (const SpriteFrame *rf = veg_radish_frames())
                draw_atlas_vfx(r, veg_radish_pages(assets), RADISH_ANIMS, rf, RADISH_POOF, v.anim_time, sx, sy);
        }
        else if (v.kind == VFX_RADISH_BIT)
        {
            const SpriteFrame *rf = veg_radish_frames();
            if (!rf)
                continue;
            const SpriteAnimDef &anim = RADISH_ANIMS[RADISH_BIT_A + (v.variant & 3)];
            const SpriteFrame &f = rf[anim.start + pick_anim_frame(anim, v.anim_time, false)];
            SDL_Texture *tex = veg_radish_pages(assets)[f.page].tex;
            if (!tex)
                continue;
            SDL_Rect src = {f.x, f.y, f.w, f.h};
            SDL_FRect dst = {sx + (float)f.ox, sy + (float)f.oy, (float)f.w, (float)f.h};
            SDL_FPoint pivot = {(float)-f.ox, (float)-f.oy};
            SDL_RenderCopyExF(r, tex, &src, &dst, (double)v.rot, &pivot, SDL_FLIP_NONE);
        }
        else if (v.kind == VFX_SMOKE_DASH)
        {
            extern void draw_smoke_dash_vfx(SDL_Renderer *, float, float, float, uint8_t, bool);
            draw_smoke_dash_vfx(r, sx, sy, v.anim_time, v.variant, v.facing < 0);
        }
        else if (v.kind == VFX_EX_DUST)
        {
            const SpriteAnimDef &anim = CUPHEAD_ANIMS[ANIM_EX_DUST];
            const SpriteFrame &f = CUPHEAD_FRAMES[anim.start + pick_anim_frame(anim, v.anim_time, false)];
            double angle = (double)(std::atan2(-v.vy, v.vx) * 57.2957795f);
            draw_rotated_sprite_frame(r, assets.cuphead, f, sx, sy, angle, v.vx < -0.1f);
        }
        else
        {
            int aid = -1;
            if (v.kind == VFX_EX_HIT) aid = ANIM_PEASHOT_EX_DIE;
            else if (v.kind == VFX_EX_CHARGE) aid = ANIM_EX_CHARGE;
            else if (v.kind == VFX_GROUND_DUST) aid = ANIM_GROUND_DUST;
            else if (v.kind == VFX_DASH_DUST) aid = ANIM_DASH_DUST;
            else if (v.kind == VFX_RUN_DUST) aid = ANIM_RUN_DUST;
            else if (v.kind == VFX_PEASHOT_MUZZLE) aid = ANIM_PEASHOT_MUZZLE;
            else if (v.kind == VFX_PEASHOT_DIE) aid = ANIM_PEASHOT_DIE;
            if (aid >= 0)
                draw_atlas_vfx(r, assets.cuphead, CUPHEAD_ANIMS, CUPHEAD_FRAMES, aid, v.anim_time, sx, sy, v.facing < 0);
        }
    }
}
