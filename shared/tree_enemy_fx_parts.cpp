// Ayudantes de tree_enemy_fx.cpp (efectos, piezas, flash y Animator del mosquito); ver el encabezado de ese archivo
// para las referencias C# (HitFlash, PlatformingLevelGenericExplosion, TreePlatformingLevelLog.SpawnPieces, Mosquito).
#include "tree_enemy_fx_parts.h"
#include "render.h"
#include "tree_enemy_atlas.h"
#include "tree_sfx_table.h"
#include <cmath>
#include <cstdlib>

namespace tree_fx
{

float frand(float a, float b) { return a + (b - a) * (float)std::rand() / (float)RAND_MAX; }
float rsign() { return (std::rand() & 1) ? 1.0f : -1.0f; }

bool cam_contains(const TreeView &v, float x, float y, float px, float py)
{
    return std::fabs(x - v.cam_x) < HALF_W + px && std::fabs(y - v.cam_y) < ORTHO + py;
}

TreeFx *spawn_fx(int clip, float x, float y, bool rnd_rot, bool mirror_x, bool mirror_y, float scale)
{
    for (TreeFx &f : g_tree_fx)
        if (!f.on)
        {
            f = {};
            f.on = true;
            f.clip = (uint16_t)clip;
            f.order = 0x7fff;
            f.x = x;
            f.y = y;
            f.rot = rnd_rot ? frand(0.0f, 360.0f) : 0.0f;
            f.sx = (mirror_x ? rsign() : 1.0f) * scale;
            f.sy = (mirror_y ? rsign() : 1.0f) * scale;
            return &f;
        }
    return nullptr;
}

// PlatformingLevelGenericExplosion.Create (SmallExplosion o BigExplosion), todo con giro y espejo aleatorios.
void explode(bool big, float x, float y, float scale)
{
    const float c = big ? 0.25f : 0.3f;
    const float n = frand(0.0f, 1.0f);
    if (n < 3.0f * c)
    {
        if (n < c || n > 2.0f * c)
            spawn_fx(big ? TEN_BIG_LIGHTNING : TEN_SMALL_LIGHTNING, x, y, true, true, true, scale);
        if (n > c)
            spawn_fx((big ? TEN_BIG_STARS_A : TEN_SMALL_STARS_A) + (std::rand() & 1), x, y, true, true, true, scale);
    }
    spawn_fx((big ? TEN_BIG_EXPLOSION_A : TEN_SMALL_EXPLOSION_A) + std::rand() % 3, x, y, true, true, true, scale);
}

// TreePlatformingLevelLog.SpawnPieces: un SpriteDeathParts por pieza (Log_Piece_1..5 de la letra del tronco), con
// velocidad Random(-1000, 1000) x Random(500, 1000) y GRAVITY -100 acumulada por cuadro.
void spawn_pieces(int log_type, float x, float y)
{
    // Logstacker_A/E: piezas A; B: B; C/F: C; D: D
    static const int LETTER[6] = {0, 1, 2, 3, 0, 2};
    for (int n = 0; n < 5; ++n)
    {
        TreeFx *f = spawn_fx(TEN_LOG_PIECE_1_A_BASE + n * 4 + LETTER[log_type], x, y, false, false, false);
        if (!f)
            return;
        f->part = true;
        f->vx = frand(-1000.0f, 1000.0f);
        f->vy = frand(500.0f, 1000.0f);
    }
}

void step_flash(TreeObjFx &o, float hp)
{
    if (hp >= 0.0f && hp < o.hp)
    {
        o.flash_time = 0.1f;
        if (!o.flashing)
        {
            o.flashing = o.flash_on = true;
            o.flash_frames = 0;
        }
    }
    if (!o.flashing)
        return;
    o.flash_time -= DT;
    ++o.flash_frames;
    if (o.flash_on && o.flash_frames >= 3)
    {
        o.flash_on = false;
        o.flash_frames = 0;
    }
    else if (!o.flash_on && o.flash_frames >= 5)
    {
        o.flash_frames = 0;
        o.flash_on = o.flash_time > 0.0f;
        o.flashing = o.flash_on;
    }
}

// Mosquito.controller: Idle -> (Struggling) Trans -> al acabar Struggle; (no Struggling) Trans -> al acabar Idle.
void step_mosquito(TreeObjFx &o, uint8_t anim, uint32_t &sfx)
{
    const bool strug = anim & TREE_MQ_STRUGGLING, dying = anim & TREE_MQ_DYING, letters = anim & TREE_MQ_LETTERS;
    const uint8_t prev = o.anim;
    if (strug && !(prev & TREE_MQ_STRUGGLING))
        sfx |= 1u << TREE_SFX_MOSQ_STEP_ON;
    o.t += DT;
    if (dying)
    {
        if (o.vis != MQV_DEATH)
        {
            o.vis = MQV_DEATH;
            o.t = 0.0f;
        }
        return;
    }
    if (!letters)
    {
        o.vis = MQV_PICK;
        return;
    }
    const float trans_len = 0.0416667f; // <Tipo>_Trans (2 cuadros a 24 fps) con exit time 1
    switch (o.vis)
    {
    case MQV_PICK:
    case MQV_DEATH:
        // activate_cr: Play("Pick_Type") y, con las letras puestas, su transicion al Idle del tipo
        o.vis = MQV_IDLE;
        o.t = 0.0f;
        break;
    case MQV_IDLE:
        if (strug)
        {
            o.vis = MQV_TRANS_IN;
            o.t = 0.0f;
        }
        break;
    case MQV_TRANS_IN:
    case MQV_TRANS_OUT:
        if (o.t >= trans_len)
        {
            o.vis = strug ? MQV_STRUGGLE : MQV_IDLE;
            o.t = 0.0f;
        }
        break;
    case MQV_STRUGGLE:
        if (!strug)
        {
            o.vis = MQV_TRANS_OUT;
            o.t = 0.0f;
        }
        break;
    }
}

bool log_attack_state(int type, int st)
{
    switch (type)
    {
    case 0: return st == TEN_LOG_A_A_ATTACK_LEGS - TEN_LOG_A_BASE || st == TEN_LOG_A_A_ATTACK - TEN_LOG_A_BASE;
    case 1: return st == TEN_LOG_B_B_ATTACK - TEN_LOG_B_BASE || st == TEN_LOG_B_B_LEGS_ATTACK - TEN_LOG_B_BASE;
    case 2: return st == TEN_LOG_C_C_ATTACK - TEN_LOG_C_BASE || st == TEN_LOG_C_C_LEGS_ATTACK - TEN_LOG_C_BASE;
    default: return false;
    }
}

void init_obj(TreeObjFx &o, const ForestEnemySprite &it)
{
    o = {};
    o.seen = true;
    o.hp = it.hp;
    o.anim = it.anim;
    o.var = it.kind == TREE_EK_BUTTERFLY ? (it.anim >> 4) : 0; // Setup: "P" + Random.Range(1, 5) (core)
    if (o.var < 1 || o.var > 4)
        o.var = 1;
    o.max_loops = 4 + std::rand() % 3; // Start: Random.Range(4, 7)
    o.t = it.kind == TREE_EK_DF_SHOT ? frand(0.16f, 0.2f) : 0.0f;
}

} // namespace tree_fx
