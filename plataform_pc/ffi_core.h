#pragma once
#include <cstddef>
#include <cstdint>

const int MAX_BULLETS = 32;
const int MAX_EX_BULLETS = 4;
const int MAX_ENEMY_BULLETS = 32;
const int MAX_BG_CARROTS = 6;
const int MAX_VFX = 32;

const uint8_t VFX_PARRY = 0;
const uint8_t VFX_POTATO_SPIT = 1;
const uint8_t VFX_RADISH_POOF = 2;
const uint8_t VFX_RADISH_BIT = 3;
const uint8_t VFX_EX_HIT = 4;
const uint8_t VFX_GROUND_DUST = 5;
const uint8_t VFX_DASH_DUST = 6;
const uint8_t VFX_RUN_DUST = 7;
const uint8_t VFX_PEASHOT_MUZZLE = 8;
const uint8_t VFX_PEASHOT_DIE = 9;
const uint8_t VFX_BOSS_EXPLO = 10;
const uint8_t VFX_POTATO_SHOT_DIE = 11;
const uint8_t VFX_POTATO_PINK_DIE = 12;
const uint8_t VFX_ONION_TEAR_DIE = 13;
const uint8_t VFX_ONION_PINK_DIE = 14;

// Banderas de sonido (bitmask en GameState.sfx_flags). Deben coincidir con core/src/types.rs;
// el test `ffi_header_matches_rust_constants` falla si dejan de coincidir.
const uint32_t SFX_JUMP             = 1u << 0;
const uint32_t SFX_DASH             = 1u << 1;
const uint32_t SFX_SHOOT            = 1u << 2;
const uint32_t SFX_PARRY            = 1u << 3;
const uint32_t SFX_HIT              = 1u << 4;
const uint32_t SFX_POTATO_SPIT      = 1u << 5;
const uint32_t SFX_CARROT_BEAM      = 1u << 6;
const uint32_t SFX_KNOCKOUT         = 1u << 7;
const uint32_t SFX_EX_FIRE          = 1u << 8;
const uint32_t SFX_EX_HIT           = 1u << 9;
const uint32_t SFX_PARRY_FULL       = 1u << 10;
const uint32_t SFX_LAND             = 1u << 11;
const uint32_t SFX_PARRY_POWER      = 1u << 12;
const uint32_t SFX_DAMAGE_CRACK     = 1u << 13;
const uint32_t SFX_POTATO_GROUND    = 1u << 14;
const uint32_t SFX_POTATO_WORM      = 1u << 15;
const uint32_t SFX_ONION_RISE       = 1u << 16;
const uint32_t SFX_ONION_CRY        = 1u << 17;
const uint32_t SFX_ONION_DROP       = 1u << 18;
const uint32_t SFX_ONION_DIE        = 1u << 19;
const uint32_t SFX_ONION_BASHFUL    = 1u << 20;
const uint32_t SFX_RADISH_START     = 1u << 21;
const uint32_t SFX_RADISH_DIE       = 1u << 22;
const uint32_t SFX_CARROT_RISE      = 1u << 23;
const uint32_t SFX_CARROT_MIND      = 1u << 24;
const uint32_t SFX_CARROT_DIE       = 1u << 25;
const uint32_t SFX_BOSS_EXPLO       = 1u << 26;
const uint32_t SFX_WORM_EXPLODE     = 1u << 27;
const uint32_t SFX_CARROT_BOMB      = 1u << 28;
const uint32_t SFX_RADISH_END       = 1u << 29;
const uint32_t SFX_RADISH_VOICE_DIE = 1u << 30;

struct Bullet
{
    bool active;
    float x;
    float y;
    float vx;
    float vy;
};

struct ExBullet
{
    float x;
    float y;
    float vx;
    float vy;
    float anim_time;
    float total_damage;
    float boss_cd;
    float radish_cd;
    float freeze_timer;
    bool active;
    bool dead;
    uint8_t _pad0;
    uint8_t _pad1;
};

struct Enemy
{
    bool alive;
    float x;
    float y;
    float half_w;
    float half_h;
    float hp;
    float max_hp;
    float hit_flash;
    uint8_t anim_id;
    float anim_time;
    bool shot_fired;
    int32_t burst_index;
    uint8_t phase;
    float beam_vx;
    float beam_vy;
};

struct EnemyBullet
{
    bool active;
    bool parryable;
    float x;
    float y;
    float vx;
    float vy;
    uint8_t kind;
    float hp;
    float anim_time;
    float death_delay;
};

struct Radish
{
    bool active;
    bool dead;
    uint8_t anim_id;
    int8_t facing;
    float x;
    float y;
    float vx;
    float hp;
    float max_hp;
    float timer;
    float anim_time;
    float hit_flash;
};

struct BgCarrot
{
    bool active;
    float x;
    float y;
};

struct Vfx
{
    float x;
    float y;
    float vx;
    float vy;
    float anim_time;
    float gravity;
    float rot;
    float rot_speed;
    uint8_t kind;
    uint8_t variant;
    bool active;
    int8_t facing;
};

struct VeggiesState
{
    uint8_t carrot_beam_state;
    uint8_t onion_pattern_idx;
    bool onion_passive;
    bool onion_sad_pending;
    float carrot_spark_timer;
    float carrot_beam_timer;
    float onion_happy_timer;
    float onion_right_timer;
    int32_t onion_left_idx;
    int32_t onion_right_idx;
    int32_t onion_left_pink;
    int32_t onion_right_pink;
    int32_t onion_cry_target;
    int32_t carrot_bg_count;
    int32_t carrot_bg_target;
    Radish radish;
    BgCarrot bg_carrots[MAX_BG_CARROTS];
};

struct InputState
{
    int8_t move_x;
    bool jump_pressed;
    bool jump_held;
    bool dash_pressed;
    int8_t move_y;
    bool lock_held;
    bool shoot_held;
    bool ex_pressed;
};

struct GameState
{
    float x;
    float y;

    float y_norm;
    bool grounded;
    bool jump_holding;
    float jump_timer;

    int8_t facing;
    float dash_timer;
    int8_t dash_dir;
    float dash_cooldown;
    bool air_dash_used;

    bool locked;
    bool ducking;
    int8_t aim_x;
    int8_t aim_y;

    float fire_timer;
    Bullet bullets[MAX_BULLETS];

    Enemy enemy;

    int32_t hp;
    float hit_stun_timer;
    int8_t hit_dir;
    float invuln_timer;
    float enemy_fire_timer;
    int32_t enemy_shot_count;
    EnemyBullet enemy_Bullets[MAX_ENEMY_BULLETS];

    bool parry_ready;
    float parry_timer;

    uint8_t anim_id;
    float anim_time;

    uint32_t sfx_flags;

    uint32_t rng;
    uint8_t shot_wave_idx;
    bool is_shooting;
    bool level_won;
    float world_time;
    float hitstop_timer;
    float buffer_timer;
    uint8_t buffered_input;
    VeggiesState veggies;
    float shake_x;
    float shake_y;
    float shake_timer;
    float shake_duration;
    float shake_amount;
    float cam_x;
    Vfx vfx[MAX_VFX];
    float super_meter;
    float ex_timer;
    bool ex_fired;
    bool ex_air_able;
    int8_t ex_aim_x;
    int8_t ex_aim_y;
    ExBullet ex_bullets[MAX_EX_BULLETS];
    float turn_timer;
    float duck_trans_timer;
    uint8_t intro_state;
    uint8_t _intro_pad[3];
    float intro_timer;
    float win_timer;
    uint32_t vfx_rng; // RNG solo para efectos visuales (no toca el de los jefes)
};

const float INTRO_CARD_START = 1.9f;      // 0.4 + 0.25 + 0.25 + LevelIntroTime(1s)
const float INTRO_READY_LEN = 0.9166667f; // evento StartLevel dentro de anim_level_intro_play
const float WIN_KO_LEN = 1.125f;          // anim_level_win_outro
const uint8_t INTRO_STATE_BATTLE = 0;     // aviso READY?/WALLOP!
const uint8_t INTRO_STATE_SPAWN = 1;      // 1s hasta que aparece el jefe
const uint8_t INTRO_STATE_FIGHT = 2;      // pelea

static_assert(sizeof(Bullet) == 20, "FFI Bullet size mismatch");
static_assert(sizeof(ExBullet) == 40, "FFI ExBullet size mismatch");
static_assert(sizeof(Enemy) == 60, "FFI Enemy size mismatch");
static_assert(sizeof(EnemyBullet) == 36, "FFI EnemyBullet size mismatch");
static_assert(sizeof(Radish) == 36, "FFI Radish size mismatch");
static_assert(sizeof(BgCarrot) == 12, "FFI BgCarrot size mismatch");
static_assert(sizeof(Vfx) == 36, "FFI Vfx size mismatch");
static_assert(sizeof(VeggiesState) == 156, "FFI VeggiesState size mismatch");
static_assert(sizeof(InputState) == 8, "FFI InputState size mismatch");
static_assert(sizeof(GameState) == 3496, "FFI GameState size mismatch");
static_assert(offsetof(GameState, vfx_rng) == 3492, "FFI vfx_rng offset mismatch");
static_assert(offsetof(GameState, bullets) == 48, "FFI bullets offset mismatch");
static_assert(offsetof(GameState, enemy) == 688, "FFI enemy offset mismatch");
static_assert(offsetof(GameState, enemy_Bullets) == 772, "FFI enemy_Bullets offset mismatch");
static_assert(offsetof(GameState, rng) == 1944, "FFI rng offset mismatch");
static_assert(offsetof(GameState, veggies) == 1968, "FFI veggies offset mismatch");

extern "C"
{
    void game_init(GameState *state, uint32_t seed);
    void game_update(GameState *state, const InputState *input, float dt);
}
