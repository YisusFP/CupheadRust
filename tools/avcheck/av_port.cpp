// Lado del port: dibuja el cuadro con la capa real (draw_blimp_world de render_blimp.cpp) contra el SDL
// falso y convierte cada copia en el mismo `bounds` que graba Unity (rect completo del Sprite, con su pivote,
// flip, rotacion y escala), y las formas de blimp_debug_shapes en Collider2D.bounds con su objeto de Unity.
#include "render.h"
#include "av.h"
#include "av_tables_gen.h"
#include <cmath>
#include <cstring>
#include <unordered_map>

void avreal_draw_blimp_background(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now);
void avreal_draw_blimp_foreground(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now);

// render_blimp_bg.cpp se compila con draw_blimp_* renombradas: asi sus copias quedan marcadas como fondo
// (Unity no graba las capas Background/Foreground).
void draw_blimp_background(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now)
{
    av_shim_set_bg(true);
    avreal_draw_blimp_background(r, pages, v, now);
    av_shim_set_bg(false);
}

void draw_blimp_foreground(SDL_Renderer *r, const Sprite *pages, const BlimpView &v, float now)
{
    av_shim_set_bg(true);
    avreal_draw_blimp_foreground(r, pages, v, now);
    av_shim_set_bg(false);
}

namespace
{
Assets *g_assets = nullptr;
std::unordered_map<uint64_t, int> g_lookup[2];
std::vector<int> g_anim_of[2]; // cuadro -> animacion (la ultima que lo usa)

// Animaciones de hijos (pack_blimp_extra_atlas.py CHILD_TRACKS) cuyo sprite comparte familia con el padre:
// se nombran por su objeto de Unity en vez de por la familia (si no, GeminiTop contaria como BlimpLady).
struct ChildKey
{
    const char *prefix, *key;
};
const ChildKey CHILD_KEYS[] = {
    {"BXC_GEMTOP", "BlimpLady/GeminiTop"},
    {"BXC_SAGARROW", "BlimpLady/SagArrow"},
    {"BXC_SAGTOP", "BlimpLady/SagCloudTop"},
    {"BXC_BOTTOM", "MoonLady/BottomLayer"},
    {"BXC_SPARK_A", "FlyingBlimp_EnemyA(Clone)/spark"},
    {"BXC_SPARK_B", "FlyingBlimp_EnemyB(Clone)/spark"},
    {"BXC_BOMB", "PlayerOne/Cuphead"},
    {"BX_SUPER_INTRO", "Plane_Super_Bomb/Cuphead"},
    {"BX_SUPER_EXPLODE", "Plane_Super_Bomb/Explosion"},
    {"BX_SUPER_BOOM", "Plane_Super_Bomb/Boom"},
    {"BX_EX_INTRO", "Plane_Weapon_Peashot_Ex(Clone)/Cuphead"},
    {"BX_EX_LOOP", "Plane_Weapon_Peashot_Ex(Clone)/Cuphead"},
    {"BX_EX_FIRE", "Plane_Weapon_Peashot_Ex(Clone)/Fire"},
};

uint64_t rect_key(int page, int x, int y, int w, int h)
{
    return ((uint64_t)page << 52) | ((uint64_t)(x & 0x1fff) << 39) | ((uint64_t)(y & 0x1fff) << 26) |
           ((uint64_t)(w & 0x1fff) << 13) | (uint64_t)(h & 0x1fff);
}

template <int N, int M>
void index_frames(int atlas, const SpriteFrame (&frames)[N], const SpriteAnimDef (&anims)[M])
{
    for (int i = N - 1; i >= 0; i--)
        g_lookup[atlas][rect_key(frames[i].page, frames[i].x, frames[i].y, frames[i].w, frames[i].h)] = i;
    g_anim_of[atlas].assign(N, -1);
    for (int a = 0; a < M; a++)
        for (int k = 0; k < anims[a].count; k++)
            g_anim_of[atlas][anims[a].start + k] = a;
}

const char *const TAG_NAMES[32] = {
    "?",
    "PlayerOne",
    "PlayerOne/Plane_Parry_Effect",
    "Plane_Super_Bomb",
    "Plane_Weapon_Peashot_Basic(Clone)",
    "Plane_Weapon_Peashot_Shrunk(Clone)",
    "Plane_Weapon_Peashot_Ex(Clone)",
    "BlimpLady",
    "MoonLady",
    "BlimpLady/TaurusCollider",
    "MoonLady/Collider*",
    "FlyingBlimp_EnemyA(Clone)",
    "FlyingBlimp_EnemyB(Clone)",
    "FlyingBlimp_EnemyProjectile(Clone)",
    "FlyingBlimp_ParryableProjectile(Clone)",
    "FlyingBlimp_ShootProjectile(Clone)",
    "FlyingBlimp_GeminiProjectile(Clone)",
    "FlyingBlimp_Sagittarius_Main_Arrow(Clone)",
    "FlyingBlimp_Star_A(Clone)",
    "FlyingBlimp_Star_B(Clone)",
    "FlyingBlimp_Star_C(Clone)",
    "FlyingBlimp_Star_Pink(Clone)",
    "FlyingBlimp_Sagittarius_Arrow(Clone)",
    "FlyingBlimp_Tornado(Clone)",
    "FlyingBlimp_UFO_A(Clone)",
    "FlyingBlimp_UFO_B(Clone)",
    "FlyingBlimp_UFO_A(Clone)/Beam",
    "FlyingBlimp_UFO_B(Clone)/Beam",
    "FlyingBlimp_GeminiShoot(Clone)",
    "?", "?", "?",
};

float to_world_x(float sx) { return (sx - 640.0f) / g_cam_zoom + g_cam_x; }
float to_world_y(float sy) { return (360.0f - sy) / g_cam_zoom + g_cam_y; }

bool draw_to_obj(const AvDraw &d, AvObj &o)
{
    auto it = g_lookup[d.atlas].find(rect_key(d.page, d.sx, d.sy, d.sw, d.sh));
    if (it == g_lookup[d.atlas].end())
        return false;
    const int fi = it->second;
    const float *full = d.atlas == 0 ? AV_MAIN_FULL[fi] : AV_EXTRA_FULL[fi];
    o.sprite = d.atlas == 0 ? AV_MAIN_NAMES[fi] : AV_EXTRA_NAMES[fi];
    const int an = g_anim_of[d.atlas][fi];
    if (d.atlas == 1 && an >= 0)
        for (const ChildKey &c : CHILD_KEYS)
            if (std::strncmp(AV_EXTRA_ANIM_NAMES[an], c.prefix, std::strlen(c.prefix)) == 0)
                o.key = c.key;
    const float s = d.sw > 0 ? d.dw / (float)d.sw : 1.0f;
    const float ax = d.dx + d.px, ay = d.dy + d.py; // pivote en pantalla
    const double rad = d.angle * 3.14159265358979 / 180.0;
    const float c = (float)std::cos(rad), sn = (float)std::sin(rad);
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int k = 0; k < 4; k++)
    {
        float lx = (full[0] + ((k & 1) ? full[2] : 0.0f)) * s;
        float ly = (full[1] + ((k & 2) ? full[3] : 0.0f)) * s;
        if (d.flip_h)
            lx = -lx;
        if (d.flip_v)
            ly = -ly;
        const float sx = ax + lx * c - ly * sn, sy = ay + lx * sn + ly * c;
        x0 = std::fmin(x0, sx);
        x1 = std::fmax(x1, sx);
        y0 = std::fmin(y0, sy);
        y1 = std::fmax(y1, sy);
    }
    const float wx0 = to_world_x(x0), wx1 = to_world_x(x1), wy0 = to_world_y(y1), wy1 = to_world_y(y0);
    o.cx = (wx0 + wx1) * 0.5f;
    o.cy = (wy0 + wy1) * 0.5f;
    o.hx = (wx1 - wx0) * 0.5f;
    o.hy = (wy1 - wy0) * 0.5f;
    o.angle = (float)-d.angle;
    return true;
}
}

void av_port_init()
{
    static Assets assets{};
    for (int i = 0; i < BLIMP_ATLAS_PAGES; i++)
        assets.blimp[i].tex = av_shim_texture(0, i);
    for (int i = 0; i < BLIMP_EXTRA_ATLAS_PAGES; i++)
        assets.blimp_extra[i].tex = av_shim_texture(1, i);
    g_assets = &assets;
    index_frames(0, BLIMP_FRAMES, BLIMP_ANIMS);
    index_frames(1, BLIMP_EXTRA_FRAMES, BLIMP_EXTRA_ANIMS);
}

void av_port_snapshot(const GameState &state, AvFrame &out)
{
    av_shim_begin();
    static SDL_Renderer *fake = reinterpret_cast<SDL_Renderer *>(&fake);
    draw_blimp_world(fake, state, *g_assets);
    // Todos los cuadros (no solo los snapshots): el modelo de la cache de AvCapture sigue cada objeto.
    for (const AvDraw &d : av_shim_draws())
    {
        if (d.bg)
            continue;
        AvObj o;
        if (draw_to_obj(d, o))
            out.sp.push_back(o);
        else
        {
            o.sprite = "?atlas" + std::to_string(d.atlas) + "_p" + std::to_string(d.page);
            out.sp.push_back(o);
        }
    }
    static float shapes[512][6];
    static uint8_t tags[512];
    const uint32_t n = av_blimp_shapes_tagged(&state, shapes, tags, 512);
    for (uint32_t i = 0; i < n; i++)
    {
        const float *s = shapes[i];
        const int kind = (int)s[0];
        AvObj o;
        o.key = TAG_NAMES[tags[i] < 32 ? tags[i] : 0];
        o.cx = s[1];
        o.cy = s[2];
        if (kind == 0 || kind == 3 || kind == 4 || kind == 5 || kind == 9)
        {
            o.shape = 'C';
            o.hx = o.hy = s[3];
        }
        else if (kind == 6)
        {
            o.shape = 'B';
            o.angle = s[5] * 57.29578f;
            o.lw = s[3];
            o.lh = s[4];
            const float c = std::fabs(std::cos(s[5])), sn = std::fabs(std::sin(s[5]));
            o.hx = s[3] * c + s[4] * sn;
            o.hy = s[3] * sn + s[4] * c;
        }
        else
        {
            o.shape = 'B';
            o.hx = s[3];
            o.hy = s[4];
        }
        out.bx.push_back(o);
    }
}
