// Hilda Berg: fondo y primer plano de scene_level_flying_blimp.
// - Capa Background: ScrollingSprite / FlyingBlimpLevelFadeBackground (cielo, nubes, niebla, colinas,
//   estrellas). Al empezar el Morph de la luna, lo de dia se desvanece en 10 s, lo de noche aparece y
//   las capas de dia aceleran hasta x1.3.
// - Capa Foreground: FlyingBlimpLevelScrollingSpriteSpawnerBase (bosques, suelo y objetos que pasan por
//   abajo, delante del avion), con FlyingBlimpLevelDarken mientras la jefa se transforma.
// Posiciones, velocidades y tamanos salen de la escena y de los prefabs Group1-4, blimp_main_ground000x
// y blimp_foreground_* (tamano = ancho del m_Rect del sprite - offset).
#include "render_blimp_bg.h"
#include "blimp_atlas.h"
#include <cmath>
#include <cstdint>
#ifdef __PSP__
extern int blimp_bg_nat_count(int fidx);
extern const SpriteFrame *blimp_bg_nat_parts(int fidx);
extern const Sprite *blimp_bg_nat_pages();
#else
static inline const SpriteFrame *bbg_frames() { return BLIMP_FRAMES; }
#endif

namespace
{
const float NIGHT_FADE = 10.0f; // FlyingBlimpLevelFade*.fadeTime
const float STAR_FADE = 0.8f;   // FlyingBlimpLevelSparkle.fadeTime

// Los fondos de 2048 px se empaquetan a 2043 px para caber en la pagina (pack_blimp_atlas.py);
// `k` los estira de vuelta a su ancho real para que las copias encajen sin hueco.
const float K2048 = 2048.0f / 2043.0f;

void draw_bbg(SDL_Renderer *r, const Sprite *pages, int anim, float wx, float wy, float alpha, float tint = 1.0f,
              float k = 1.0f, bool seam = false)
{
    if (alpha <= 0.0f || anim < 0 || anim >= BLIMP_ANIM_COUNT || BLIMP_ANIMS[anim].count == 0)
        return;
#ifdef __PSP__
    (void)pages;
    const int fidx = BLIMP_ANIMS[anim].start;
    const int cnt = blimp_bg_nat_count(fidx);
    const SpriteFrame *parts = blimp_bg_nat_parts(fidx);
    const Sprite *bpages = blimp_bg_nat_pages();
    if (!cnt || !parts || !bpages)
        return;
    const float z = g_cam_zoom * k;
    const float bx = to_screen_fx(wx), by = to_screen_fy(wy);
    const Uint8 c = (Uint8)(tint * 255.0f), a = (Uint8)((alpha > 1.0f ? 1.0f : alpha) * 255.0f);
    for (int i = 0; i < cnt; ++i)
    {
        const SpriteFrame &f = parts[i];
        SDL_Texture *tex = bpages[f.page].tex;
        if (!tex)
            continue;
        const float sx = bx + f.ox * z, sy = by + f.oy * z;
        const float w = f.w * z, h = f.h * z;
        if (sx > 1280.0f || sy > 720.0f || sx + w < 0.0f || sy + h < 0.0f)
            continue;
        const int el = (seam && i == 0) ? 4 : 0;
        const int er = (seam && i == cnt - 1) ? 4 : 0;
        const SDL_Rect src = {f.x + el, f.y, f.w - el - er, f.h};
        const SDL_FRect dst = {sx, sy, w, h};
        SDL_SetTextureColorMod(tex, c, c, c);
        SDL_SetTextureAlphaMod(tex, a);
        SDL_RenderCopyF(r, tex, &src, &dst);
        SDL_SetTextureColorMod(tex, 255, 255, 255);
        SDL_SetTextureAlphaMod(tex, 255);
    }
#else
    const SpriteFrame *frames = bbg_frames();
    if (!frames || !pages)
        return;
    const SpriteFrame &f = frames[BLIMP_ANIMS[anim].start];
    SDL_Texture *tex = pages[f.page].tex;
    if (!tex)
        return;
    const float z = g_cam_zoom * k;
    const float sx = to_screen_fx(wx) + f.ox * z, sy = to_screen_fy(wy) + f.oy * z;
    const float w = f.w * z, h = f.h * z;
    if (sx > 1280.0f || sy > 720.0f || sx + w < 0.0f || sy + h < 0.0f)
        return;
    // Las copias se tocan: en posiciones fraccionarias el filtro leia el hueco de la hoja y dejaba una raya vertical.
    const int edge = seam ? 1 : 0;
    const SDL_Rect src = {f.x + edge, f.y, f.w - 2 * edge, f.h};
    const SDL_FRect dst = {sx, sy, w, h};
    const Uint8 c = (Uint8)(tint * 255.0f), a = (Uint8)((alpha > 1.0f ? 1.0f : alpha) * 255.0f);
    SDL_SetTextureColorMod(tex, c, c, c);
    SDL_SetTextureAlphaMod(tex, a);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureColorMod(tex, 255, 255, 255);
    SDL_SetTextureAlphaMod(tex, 255);
#endif
}

float clamp01(float v)
{
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

// Distancia recorrida por una capa de velocidad `speed`. Las de dia (accel) pasan de x1 a x1.3 en los
// 10 s del cambio a noche (change_cr: Mathf.Lerp(startSpeed, endSpeed, t / fadeTime)).
float travelled(float speed, bool accel, float now, float night_t)
{
    float d = speed * now;
    if (accel && night_t > 0.0f)
    {
        const float u = night_t;
        d += speed * 0.3f * (u < NIGHT_FADE ? u * u / (2.0f * NIGHT_FADE) : NIGHT_FADE * 0.5f + (u - NIGHT_FADE));
    }
    return d;
}

enum Fade : uint8_t
{
    KEEP,      // ScrollingSprite normal, o FadeBackground con fadeOriginal = 0
    DAY,       // FadeBackground con fadeOriginal = 1: se desvanece
    NIGHT,     // replacementSprite: aparece en 10 s
    STARS,     // estrellas de FlyingBlimpLevelSparkle: aparecen en 0.8 s
    TWINKLE,   // destellos: parpadean de noche
};

struct Scroll
{
    int anim;
    float parent_x, local_x, y; // y en mundo; x = parent_x + local_x
    float speed, size;
    bool accel;
    Fade fade;
    int follow; // >= 0: hijo de otra capa (se mueve con ella, sin velocidad propia)
    float k = 1.0f;
    float par = 0.05f; // ParallaxLayer.percentage: CloudLayer y Stars 0.05, DarkHills 0.25, LightHills 0.5
};

// Background (281.9, 131.8) + CloudLayer (-272.7, -162.5) = (9.19, -30.76); GroundLayer = (30.97, -110.55);
// Stars = (-466.67, 58.29). Orden de dibujo = sortingOrder de la capa Background.
const Scroll SCROLLS[] = {
    {BBG_LIGHT_HILLS, 30.97f, 34.03f, -383.55f, 300.0f, 2048.0f, true, KEEP, -1, K2048, 0.5f},       // 0  order -100
    {BBG_LIGHT_HILLS_NIGHT, 30.97f, 4.0f, -181.0f, 0.0f, 2048.0f, false, NIGHT, 0, K2048, 0.5f},     // 1  order -100
    {BBG_SKY, 9.19f, -22.72f, 23.75f, 10.0f, 1540.0f, true, KEEP, -1},                  // 2  order 0
    {BBG_SKY_NIGHT, 9.19f, -22.72f, 57.0f, 10.0f, 1783.0f, false, NIGHT, -1},           // 3  order 1
    {BBG_CLOUDS_0001, 9.19f, -944.19f, 213.0f, 30.0f, 3596.0f, true, DAY, -1},          // Cloud3
    {BBG_CLOUDS_0002, 9.19f, 707.0f, 175.24f, 30.0f, 3547.0f, true, DAY, -1},           // Cloud4
    {BBG_CLOUDS_0004, 9.19f, 930.0f, 216.24f, 30.0f, 4336.0f, true, DAY, -1},           // Cloud2
    {BBG_CLOUDS_0005, 9.19f, -1108.0f, 233.24f, 30.0f, 4048.0f, true, DAY, -1, K2048},         // Cloud1
    {BBG_MIST_0001, 9.19f, -1647.19f, -169.76f, 40.0f, 1653.0f, true, DAY, -1},         // Mist1
    {BBG_MIST_0002, 9.19f, 34.81f, -163.76f, 50.0f, 2303.0f, true, DAY, -1},            // Mist2
    {BBG_MIST_0003, 9.19f, 1535.81f, -177.76f, 60.0f, 1954.0f, false, KEEP, -1},        // Mist3
    {BBG_CLOUDS_NIGHT_0003, 9.19f, -944.19f, 237.31f, 70.0f, 1826.0f, false, NIGHT, -1}, // order 2
    {BBG_CLOUDS_NIGHT_0004, 9.19f, 707.0f, 258.02f, 90.0f, 2033.0f, false, NIGHT, -1},
    {BBG_CLOUDS_NIGHT_0002, 9.19f, 930.0f, 241.54f, 50.0f, 1856.0f, false, NIGHT, -1},
    {BBG_CLOUDS_NIGHT_0001, 9.19f, -1108.0f, 243.54f, 30.0f, 2388.0f, false, NIGHT, -1},
    {BBG_MIST_NIGHT_0001, 9.19f, -1647.19f, -179.76f, 40.0f, 2646.0f, false, NIGHT, -1, 2046.0f / 2043.0f},
    {BBG_MIST_NIGHT_0002, 9.19f, 34.81f, -163.76f, 50.0f, 2488.0f, false, NIGHT, -1},
    {BBG_STARS_NIGHT_0001, -466.67f, 466.67f, 33.29f, 30.0f, 1784.0f, false, STARS, -1},
    {BBG_STARS_NIGHT_0002, -466.67f, 466.67f, 53.29f, 40.0f, 1783.9f, false, STARS, -1},
    {BBG_STARS_NIGHT_0003, -466.67f, 466.67f, 24.29f, 50.0f, 1784.0f, false, STARS, -1},
    {BBG_TWINKLE_NIGHT_0001, -466.67f, 466.67f, -70.0f, 30.0f, 1437.9f, false, TWINKLE, -1},
    {BBG_TWINKLE_NIGHT_0002, -466.67f, 466.67f, -50.0f, 40.0f, 1344.0f, false, TWINKLE, -1},
    {BBG_TWINKLE_NIGHT_0003, -466.67f, 466.67f, -79.0f, 50.0f, 1438.0f, false, TWINKLE, -1},
    {BBG_DARK_HILLS, 30.97f, -30.97f, -391.0f, 200.0f, 2048.0f, true, KEEP, -1, K2048, 0.25f},        // 23 order 2
    {BBG_DARK_HILLS_NIGHT, 30.97f, 0.0f, -252.0f, 0.0f, 2048.0f, false, NIGHT, 23, K2048, 0.25f},     // order 3
};
const int N_SCROLLS = (int)(sizeof(SCROLLS) / sizeof(SCROLLS[0]));

// ScrollingSprite.Update: la x local baja con la velocidad y se envuelve cada `size`.
float scroll_local_x(const Scroll &s, float now, float night_t)
{
    float x = s.local_x - travelled(s.speed, s.accel, now, night_t);
    if (x <= -s.size)
        x = std::fmod(x, s.size); // queda en (-size, 0]
    return x;
}

float scroll_alpha(const Scroll &s, int index, float now, float night_t)
{
    const float k = clamp01(night_t / NIGHT_FADE);
    switch (s.fade)
    {
    case DAY:
        return 1.0f - k;
    case NIGHT:
        return night_t > 0.0f ? k : 0.0f;
    case STARS:
        return night_t > 0.0f ? clamp01(night_t / STAR_FADE) : 0.0f;
    case TWINKLE:
    {
        if (night_t <= STAR_FADE)
            return 0.0f;
        // twinkle_cr: aparece y se apaga cada minSecond..maxSecond (1-5, 3-6, 4-9 s)
        const float period = 3.0f + index * 0.9f;
        const float ph = std::fmod(now + index * 1.7f, period) / period;
        return ph < 0.25f ? std::sin(ph * 4.0f * 3.14159265f) : 0.0f;
    }
    default:
        return 1.0f;
    }
}
} // namespace

void draw_blimp_background(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now)
{
    float xs[N_SCROLLS];
    for (int i = 0; i < N_SCROLLS; i++)
    {
        const Scroll &s = SCROLLS[i];
        float x;
        if (s.follow >= 0)
            x = xs[s.follow] + s.local_x; // hijo: se mueve con la capa padre
        else
            x = s.parent_x + scroll_local_x(s, now, v.night_t);
        xs[i] = x;
        const float a = scroll_alpha(s, i, now, v.night_t);
        if (a <= 0.0f)
            continue;
        // UpdateComparative: la capa sigue a la camara en y (la x de la camara no se mueve aqui).
        // El original y sus dos copias (count = 1): a -size, 0 y +size.
        for (int c = -1; c <= 1; c++)
            draw_bbg(r, pages, s.anim, x + c * s.size, s.y + v.cam_y * s.par, a, 1.0f, s.k, true);
    }
}

// ---------------------------------------------------------------------------------------------------
// Primer plano: FlyingBlimpLevelScrollingSpriteSpawnerBase.loop_cr con sus prefabs.
namespace
{
struct Part
{
    int anim, night;
    float dx, dy;
    int order;
};
struct Prefab
{
    float weight, size; // size = sprite.bounds.size.x del SpriteRenderer raiz (0 en los Group)
    int count;
    Part parts[8];
};

const Prefab TREE_PREFABS[] = {
    {1, 0, 4, {{BBG_MEDIUM_FOREST_0001, BBG_MEDIUM_FOREST_NIGHT_0001, -44, 0, 8}, {BBG_MEDIUM_FOREST_0002, BBG_MEDIUM_FOREST_NIGHT_0002, 62, 0, 7}, {BBG_MEDIUM_FOREST_0003, BBG_MEDIUM_FOREST_NIGHT_0003, 0, 0, 6}, {BBG_MEDIUM_FOREST_0004, BBG_MEDIUM_FOREST_NIGHT_0004, 312, 0, 5}}},
    {1, 0, 6, {{BBG_SMALL_FOREST_A_0000, BBG_SMALL_FOREST_A_NIGHT_0000, -357, 0, 10}, {BBG_SMALL_FOREST_A_0001, BBG_SMALL_FOREST_A_NIGHT_0001, -174, 0, 9}, {BBG_SMALL_FOREST_A_0002, BBG_SMALL_FOREST_A_NIGHT_0002, 0, 0, 8}, {BBG_SMALL_FOREST_A_0002B, BBG_SMALL_FOREST_A_NIGHT_0002B, 413, 0, 7}, {BBG_SMALL_FOREST_A_0003, BBG_SMALL_FOREST_A_NIGHT_0003, -160, 0, 6}, {BBG_SMALL_FOREST_A_0004, BBG_SMALL_FOREST_A_NIGHT_0004, -35, 0, 5}}},
    {1, 0, 7, {{BBG_LARGE_FOREST_0000, BBG_LARGE_FOREST_NIGHT_0000, -144, 0, 11}, {BBG_LARGE_FOREST_0001, BBG_LARGE_FOREST_NIGHT_0001, 0, 0, 10}, {BBG_LARGE_FOREST_0002, BBG_LARGE_FOREST_NIGHT_0002, 317, 0, 9}, {BBG_LARGE_FOREST_0002B, BBG_LARGE_FOREST_NIGHT_0002B, 308, 0, 8}, {BBG_LARGE_FOREST_0003, BBG_LARGE_FOREST_NIGHT_0003, 0, 0, 7}, {BBG_LARGE_FOREST_0003B, BBG_LARGE_FOREST_NIGHT_0003B, -267, 0, 6}, {BBG_LARGE_FOREST_0004, BBG_LARGE_FOREST_NIGHT_0004, 0, 0, 5}}},
    {4, 0, 4, {{BBG_SMALL_FOREST_B_0001, BBG_SMALL_FOREST_B_NIGHT_0001, -230, 20, 8}, {BBG_SMALL_FOREST_B_0002, BBG_SMALL_FOREST_B_NIGHT_0002, -11, 20, 7}, {BBG_SMALL_FOREST_B_0003, BBG_SMALL_FOREST_B_NIGHT_0003, -236, 20, 6}, {BBG_SMALL_FOREST_B_0004, BBG_SMALL_FOREST_B_NIGHT_0004, 7, 20, 5}}},
};
const Prefab PROP_PREFABS[] = {
    {10, 115, 1, {{BBG_FOREGROUND_BUNNY, BBG_FOREGROUND_BUNNY_EARS_NIGHT, 0, 0, 15}}},
    {10, 201, 1, {{BBG_FOREGROUND_INSTRUMENT, BBG_FOREGROUND_INSTRUMENT_NIGHT, 0, 0, 15}}},
    {10, 123, 1, {{BBG_FOREGROUND_MIRROR, BBG_FOREGROUND_MIRROR_NIGHT, 0, 0, 15}}},
    {10, 106, 1, {{BBG_FOREGROUND_RECIEVER, BBG_FOREGROUND_RECIEVER_NIGHT, 0, 0, 15}}},
    {10, 178, 1, {{BBG_FOREGROUND_SOCK, BBG_FOREGROUND_SOCK_NIGHT, 0, 0, 15}}},
    {10, 134, 1, {{BBG_FOREGROUND_TOWER, BBG_FOREGROUND_TOWER_NIGHT, 0, 0, 15}}},
};
// El suelo usa sortingOrder 4 en la raiz (el spawner lo pisa) y 6 en su hijo de noche.
const Prefab GROUND_PREFABS[] = {
    {0, 2048, 1, {{BBG_MAIN_GROUND_0001, BBG_MAIN_GROUND_NIGHT_0001, 0, 0, 4}}},
    {10, 2048, 1, {{BBG_MAIN_GROUND_0002, BBG_MAIN_GROUND_NIGHT_0002, 0, 0, 4}}},
};

struct SpawnerDef
{
    float x, y, spawn_y, speed, min_spacing, avg_spacing;
    const Prefab *prefabs;
    int count;
    bool darken; // tiene FlyingBlimpLevelDarken
};
// Posicion en mundo de TreeGroup, FinalForeground y Ground1Or2.
const SpawnerDef SPAWNERS[] = {
    {-50.79f, -400.55f, 0.0f, 400.0f, 100.0f, 400.0f, GROUND_PREFABS, 2, false},
    {6.0f, -390.43f, -10.0f, 700.0f, 3000.0f, 4000.0f, TREE_PREFABS, 4, true},
    {12.8f, -394.43f, 0.0f, 1000.0f, 200.0f, 2000.0f, PROP_PREFABS, 6, true},
};
const int N_SPAWNERS = 3;
const int MAX_ITEMS = 16;

struct Item
{
    float x, speed, night_a;
    int8_t prefab;
};
struct SpawnerState
{
    float lead, spacing, wait, speed;
    int last;
    Item items[MAX_ITEMS];
    int n;
};

struct Foreground
{
    bool init = false;
    float last_now = 0.0f;
    uint32_t rng = 0x9e3779b9u;
    SpawnerState sp[N_SPAWNERS];
    float tint = 1.0f;
    int darken = 0; // 0 normal, 1 oscuro (0.75), 2 aclarando (0.87) hasta que la jefa vuelva a Idle
} g_fg;

float frand(float a, float b)
{
    g_fg.rng ^= g_fg.rng << 13;
    g_fg.rng ^= g_fg.rng >> 17;
    g_fg.rng ^= g_fg.rng << 5;
    return a + (b - a) * ((g_fg.rng >> 8) * (1.0f / 16777216.0f));
}

float exp_random(float mean) // MathUtils.ExpRandom
{
    return -mean * std::log(frand(1e-6f, 1.0f));
}

void spawn(const SpawnerDef &d, SpawnerState &s, float night_t)
{
    float total = 0.0f;
    for (int i = 0; i < d.count; i++)
        total += d.prefabs[i].weight;
    const float max_p = total - (s.last >= 0 ? d.prefabs[s.last].weight : 0.0f);
    const float p = frand(0.0f, max_p);
    float acc = 0.0f;
    int pick = s.last;
    for (int i = 0; i < d.count; i++)
    {
        pick = i;
        if (i != s.last)
        {
            acc += d.prefabs[i].weight;
            if (acc >= p)
                break;
        }
    }
    const Prefab &pf = d.prefabs[pick];
    if (s.n < MAX_ITEMS)
    {
        // El hijo de noche del prefab nace con el alfa que tenga el prefab en ese momento.
        const float na = night_t > 0.0f ? clamp01(night_t / NIGHT_FADE) : 0.0f;
        s.items[s.n++] = {1280.0f - s.lead * s.speed + pf.size * 0.5f, s.speed, na, (int8_t)pick};
    }
    s.spacing = d.min_spacing + exp_random(d.avg_spacing - d.min_spacing) + pf.size;
    s.last = pick;
}

void reset_foreground()
{
    g_fg = Foreground();
    g_fg.init = true;
    for (int i = 0; i < N_SPAWNERS; i++)
    {
        const SpawnerDef &d = SPAWNERS[i];
        SpawnerState &s = g_fg.sp[i];
        s = SpawnerState();
        s.speed = d.speed;
        s.lead = 2560.0f / d.speed;
        s.spacing = frand(0.0f, d.min_spacing) + exp_random(d.avg_spacing - d.min_spacing);
        s.wait = -1.0f;
        s.last = -1;
    }
}

void step_spawner(const SpawnerDef &d, SpawnerState &s, float dt, float night_t)
{
    if (night_t > 0.0f) // change_cr: la velocidad del spawner tambien sube a x1.3
        s.speed = d.speed * (1.0f + 0.3f * clamp01(night_t / NIGHT_FADE));
    for (int i = 0; i < s.n; i++)
        s.items[i].x -= s.items[i].speed * dt;
    // OneTimeScrollingSprite: se destruye al salir por la izquierda.
    int w = 0;
    for (int i = 0; i < s.n; i++)
        if (s.items[i].x > -2560.0f)
            s.items[w++] = s.items[i];
    s.n = w;
    for (int guard = 0; guard < 32; guard++)
    {
        if (s.wait < 0.0f)
        {
            float wait = s.spacing / s.speed;
            if (s.lead > wait)
            {
                s.lead -= wait; // aun rellenando la pantalla al empezar: nace ya
                spawn(d, s, night_t);
                continue;
            }
            if (s.lead > 0.0f)
            {
                wait -= s.lead;
                s.lead = 0.0f;
            }
            s.wait = wait;
        }
        s.wait -= dt;
        dt = 0.0f;
        if (s.wait > 0.0f)
            break;
        // El objeto nace al acabar la espera y ya avanzo el sobrante de este cuadro.
        const float over = -s.wait;
        s.wait = -1.0f;
        spawn(d, s, night_t);
        s.items[s.n - 1].x -= s.speed * over;
    }
}

struct DrawCmd
{
    int anim, order;
    float x, y, alpha, tint, k;
};
} // namespace

void draw_blimp_foreground(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now)
{
    if (!g_fg.init || now < g_fg.last_now - 0.001f || now - g_fg.last_now > 1.0f)
    {
        reset_foreground(); // inicio del nivel o Retry
        g_fg.last_now = now;
    }
    const float dt = now - g_fg.last_now;
    g_fg.last_now = now;
    for (int i = 0; i < N_SPAWNERS; i++)
        step_spawner(SPAWNERS[i], g_fg.sp[i], dt, v.night_t);

    // FlyingBlimpLevelDarken: 0.75 mientras la jefa hace el fade de constelacion, 0.87 al acabar y
    // de vuelta a 1 cuando la jefa vuelve a Idle.
    const bool fading = (v.lady_flags & 2) != 0;
    if (fading)
        g_fg.darken = 1;
    else if (g_fg.darken == 1)
        g_fg.darken = 2;
    else if (g_fg.darken == 2 && v.lady_state == 1)
        g_fg.darken = 0;
    const float dark = g_fg.darken == 1 ? 0.75f : (g_fg.darken == 2 ? 0.87f : 1.0f);

    DrawCmd cmds[N_SPAWNERS * MAX_ITEMS * 16];
    int n = 0;
    for (int i = 0; i < N_SPAWNERS; i++)
    {
        const SpawnerDef &d = SPAWNERS[i];
        const SpawnerState &s = g_fg.sp[i];
        const float tint = d.darken ? dark : 1.0f;
        for (int k = 0; k < s.n; k++)
        {
            const Prefab &pf = d.prefabs[s.items[k].prefab];
            const float bx = d.x + s.items[k].x, by = d.y + d.spawn_y;
            for (int p = 0; p < pf.count; p++)
            {
                const Part &pt = pf.parts[p];
                const float kk = pf.size >= 2048.0f ? K2048 : 1.0f; // suelo de 2048 px
                cmds[n++] = {pt.anim, pt.order, bx + pt.dx, by + pt.dy, 1.0f, tint, kk};
                if (s.items[k].night_a > 0.0f) // el hijo de noche va una orden por encima (6 en el suelo)
                    cmds[n++] = {pt.night, pt.order + (i == 0 ? 2 : 1), bx + pt.dx, by + pt.dy, s.items[k].night_a, tint, kk};
            }
        }
    }
    // Capa Foreground ordenada por sortingOrder (estable: los mas viejos primero).
    for (int i = 1; i < n; i++)
        for (int j = i; j > 0 && cmds[j - 1].order > cmds[j].order; j--)
        {
            const DrawCmd t = cmds[j];
            cmds[j] = cmds[j - 1];
            cmds[j - 1] = t;
        }
    for (int i = 0; i < n; i++)
        draw_bbg(r, pages, cmds[i].anim, cmds[i].x, cmds[i].y, cmds[i].alpha, cmds[i].tint, cmds[i].k);
}
