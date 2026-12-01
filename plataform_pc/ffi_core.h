#pragma once
#include <cstddef>
#include <cstdint>

const uint8_t LEVEL_VEGGIES = 0;
const uint8_t LEVEL_DEVIL = 1;
const uint8_t LEVEL_SLIME = 2;
const uint8_t LEVEL_FROGS = 3;
const uint8_t LEVEL_FLOWER = 4;
const uint8_t LEVEL_BLIMP = 5;
// 0-3 brazos y muros de fuego, 4-14 tramos del dragon (caja alineada que los contiene), 15 esqueleto.
const uint32_t DEVIL_THRONE_MOVING_BOXES = 16;
const uint32_t DEVIL_DRAGON_BOXES = 11;

const int MAX_BULLETS = 32;
const int MAX_EX_BULLETS = 4;
const int MAX_ENEMY_BULLETS = 32;
const int MAX_BG_CARROTS = 6;
const int MAX_DEVIL_IMPS = 4;
const int MAX_DEVIL_FLAMES = 8;
const int MAX_DEVIL_PLATS = 5;
const int MAX_DEVIL_HAZARDS = 12;
const int MAX_DEVIL_HANDS = 2;
const int MAX_DEVIL_SWOOPERS = 5;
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
const uint8_t VFX_EX_CHARGE = 15;
const uint8_t VFX_EX_DUST = 16;
const uint8_t VFX_CARROT_RING_DIE = 17;
const uint8_t VFX_DEVIL_BOUNCE = 18;
const uint8_t VFX_DEVIL_BOUNCE_PINK = 19;
const uint8_t VFX_DEVIL_SPARKLE = 20;
const uint8_t VFX_DEVIL_SPARKLE_PINK = 21;

const uint32_t DEVIL_SFX_INTRO_PUPILS = 1u << 0;
const uint32_t DEVIL_SFX_RAM_START    = 1u << 1;
const uint32_t DEVIL_SFX_RAM_CLAP     = 1u << 2;
const uint32_t DEVIL_SFX_RAM_END      = 1u << 3;
const uint32_t DEVIL_SFX_SPIDER_INTRO = 1u << 4;
const uint32_t DEVIL_SFX_SPIDER_FALL  = 1u << 5;
const uint32_t DEVIL_SFX_SPIDER_HIT   = 1u << 6;
const uint32_t DEVIL_SFX_SPIDER_END   = 1u << 7;
const uint32_t DEVIL_SFX_DRAGON_START = 1u << 8;
const uint32_t DEVIL_SFX_DRAGON_END   = 1u << 9;
const uint32_t DEVIL_SFX_TRIDENT_START= 1u << 10;
const uint32_t DEVIL_SFX_TRIDENT_HEAD = 1u << 11;
const uint32_t DEVIL_SFX_TRIDENT_ATK  = 1u << 12;
const uint32_t DEVIL_SFX_TRIDENT_END  = 1u << 13;
const uint32_t DEVIL_SFX_PROJ_START   = 1u << 14;
const uint32_t DEVIL_SFX_PROJ_STOP    = 1u << 15;
const uint32_t DEVIL_SFX_BOUNCE       = 1u << 16;
const uint32_t DEVIL_SFX_RING         = 1u << 17;
const uint32_t DEVIL_SFX_IMP_SPAWN    = 1u << 18;
const uint32_t DEVIL_SFX_IMP_DEATH    = 1u << 19;
const uint32_t DEVIL_SFX_P1_DEATH     = 1u << 20;
const uint32_t DEVIL_SFX_FIREWALL     = 1u << 21;
const uint32_t DEVIL_SFX_IMP_STEP     = 1u << 22;
const uint32_t DEVIL_SFX_TRANS_STING  = 1u << 23;
const uint32_t DEVIL_SFX_PLAYER_SCARED = 1u << 24;

const uint32_t DEVIL_P3_SFX_INTRO_END   = 1u << 0;
const uint32_t DEVIL_P3_SFX_BOMB_APPEAR = 1u << 1;
const uint32_t DEVIL_P3_SFX_BOMB_ATK    = 1u << 2;
const uint32_t DEVIL_P3_SFX_BOMB_EXPLO  = 1u << 3;
const uint32_t DEVIL_P3_SFX_SPIRAL_ATK  = 1u << 4;
const uint32_t DEVIL_P3_SFX_HURT_TRANS  = 1u << 5;
const uint32_t DEVIL_P3_SFX_HAND_REL    = 1u << 6;
const uint32_t DEVIL_P3_SFX_FAT_SPAWN   = 1u << 7;
const uint32_t DEVIL_P3_SFX_FAT_ATK     = 1u << 8;
const uint32_t DEVIL_P3_SFX_FAT_DIE     = 1u << 9;
const uint32_t DEVIL_P3_SFX_SWOOP_ATK   = 1u << 10;
const uint32_t DEVIL_P3_SFX_SWOOP_DIE   = 1u << 11;
const uint32_t DEVIL_P3_SFX_SWOOP_END   = 1u << 12;
const uint32_t DEVIL_P3_SFX_CRY         = 1u << 13;
const uint32_t DEVIL_P3_SFX_DEAD_LOOP   = 1u << 14;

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
const uint32_t SFX_PLAYER_DEATH     = 1u << 31;

// 'Ruse of an Ooze' (bitmask en SlimeState.sfx_flags)
const uint32_t SLIME_SFX_INTRO     = 1u << 0;
const uint32_t SLIME_SFX_BLINK     = 1u << 1;
const uint32_t SLIME_SFX_JUMP      = 1u << 2;
const uint32_t SLIME_SFX_LAND      = 1u << 3;
const uint32_t SLIME_SFX_PUNCH     = 1u << 4;
const uint32_t SLIME_SFX_TRANSFORM = 1u << 5;
const uint32_t SLIME_SFX_BIG_DEATH = 1u << 6;
const uint32_t SLIME_SFX_TOMB_DROP = 1u << 7;
const uint32_t SLIME_SFX_TOMB_SLIDE= 1u << 8;
const uint32_t SLIME_SFX_TOMB_SPLAT= 1u << 9;
const uint32_t SLIME_SFX_TOMB_TAUNT= 1u << 10;
const uint32_t SLIME_SFX_TOMB_DEATH= 1u << 11;
const uint32_t SLIME_SFX_EXPLODE   = 1u << 12;

// SlimeLevelSlime.State / SlimeLevelTombstone.State
const uint8_t SLIME_SUB_INTRO  = 0;
const uint8_t SLIME_SUB_SQUISH = 1;
const uint8_t SLIME_SUB_AIR    = 2;
const uint8_t SLIME_SUB_PUNCH  = 3;
const uint8_t SLIME_SUB_MORPH  = 4;
const uint8_t SLIME_SUB_DYING  = 5;
const uint8_t SLIME_SUB_TAKEOFF = 6;
const uint8_t SLIME_TOMB_FALL  = 10;
const uint8_t SLIME_TOMB_MOVE  = 11;
const uint8_t SLIME_TOMB_CENTER= 12;
const uint8_t SLIME_TOMB_SMASH = 13;
const uint8_t SLIME_MODE_SMALL = 0;
const uint8_t SLIME_MODE_BIG   = 1;
const uint8_t SLIME_MODE_TOMB  = 2;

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
    float rot;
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
    bool carrot_homing_right;
    uint8_t onion_drops;
    uint8_t _vpad0;
    uint8_t _vpad1;
};

struct DevilImp
{
    float x;
    float y;
    float vx;
    float vy;
    float hp;
    float hit_flash;
    float anim_time;
    float wait_timer;
    float scale;
    bool active;
    bool foreground;
    uint8_t state_id;
    int8_t dir;
};

struct DevilFlame
{
    float x;
    float y;
    float vx;
    float vy;
    float old_vx;
    float old_vy;
    float timer;
    float anim_time;
    float angle;
    float rot_speed;
    float bounce_timer;
    bool active;
    bool parryable;
    bool parried_hidden;
    uint8_t kind;
    uint8_t phase;
    uint8_t bounces_left;
    uint8_t order_idx;
    uint8_t _fpad;
};

struct DevilPlatform
{
    float y;
    float prev_y;
    float timer;
    uint8_t state_id;
    uint8_t _pad0;
    uint8_t _pad1;
    uint8_t _pad2;
};

struct DevilP3Hazard
{
    float x;
    float y;
    float vx;
    float vy;
    float origin_x;
    float origin_y;
    float timer;
    float anim_time;
    bool active;
    bool parryable;
    uint8_t kind;
    uint8_t sub_state;
};

struct DevilHand
{
    float x;
    float hand_y;
    float demon_y;
    float hp;
    float hit_flash;
    float timer;
    float anim_time;
    uint8_t state_id;
    uint8_t hand_anim;
    uint8_t demon_anim;
    bool dir_up;
};

struct DevilSwooper
{
    float x;
    float y;
    float vx;
    float vy;
    float hp;
    float hit_flash;
    float anim_time;
    bool active;
    uint8_t state_id;
    uint8_t slot_idx;
    bool facing_right;
};

struct DevilState
{
    uint32_t sfx_flags;
    uint32_t sfx_p3_flags;
    float state_timer;
    float hesitate_timer;
    float imp_timer;
    float arm_left_x;
    float arm_right_x;
    float arm_timer;
    float spider_x;
    float spider_y;
    float spider_timer;
    float dragon_x;
    float dragon_y;
    float dragon_timer;
    float trident_timer;
    float ring_fire_timer;
    float firewall_left_x;
    float firewall_right_x;
    float death_timer;
    float trans_timer;
    float cam_zoom;
    float cam_y_off;
    float plat_timer;
    float chip_timer;
    float hand_shot_timer;
    float swoop_spawn_timer;
    float swoop_atk_timer;
    float tear_timer;
    float p3_head_x;
    float p3_explo_timer;
    DevilImp imps[MAX_DEVIL_IMPS];
    DevilFlame flames[MAX_DEVIL_FLAMES];
    DevilPlatform plats[MAX_DEVIL_PLATS];
    DevilP3Hazard hazards[MAX_DEVIL_HAZARDS];
    DevilHand hands[MAX_DEVIL_HANDS];
    DevilSwooper swoopers[MAX_DEVIL_SWOOPERS];
    uint8_t boss_state;
    uint8_t sub_phase;
    uint8_t body_anim;
    uint8_t pattern_idx;
    bool spider_next;
    uint8_t spider_offset_idx;
    uint8_t spider_attacks_left;
    uint8_t spider_anim;
    bool spider_active;
    uint8_t arm_state;
    uint8_t arm_anim;
    bool dragon_left;
    uint8_t dragon_state;
    uint8_t pitchfork_group;
    uint8_t pitchfork_idx;
    uint8_t bouncer_angle_idx;
    uint8_t spinner_angle_idx;
    uint8_t ring_angle_idx;
    uint8_t ring_next_order;
    bool trident_parts_on;
    bool imp_from_left;
    bool hole_open;
    bool go_sign_on;
    bool plunging_hole;
    bool underground;
    bool bgm_p3_started;
    int8_t grounded_plat;
    uint8_t plat_seq_idx;
    uint8_t chip_plat_idx;
    bool chip_from_right;
    uint8_t p3_pattern_idx;
    uint8_t p3_head_anim;
    bool bomb_on_left;
    bool hand_left_turn;
    uint8_t hand_pink_idx;
    uint8_t swoop_slot_cursor;
    bool tear_left_next;
    bool whince_active;
    uint8_t _dpad0;
    uint8_t _dpad1;
};

struct SlimeState
{
    uint32_t sfx_flags;
    uint8_t mode;
    uint8_t sub;
    uint8_t anim;
    int8_t facing;
    int8_t move_dir;
    bool in_air;
    bool going_up;
    bool wants_transform;
    bool die_on_land;
    bool first_punch;
    bool first_time;
    bool tomb_damage;
    bool tomb_landed;
    bool qmarks_on;
    bool punch_damage;
    bool high_jump;
    bool punch_turn;
    bool queued_jump;
    bool punch_blink;
    bool tomb_first_move;
    uint8_t qmark_gone;
    bool tomb_turning;
    uint8_t jump_state; // CurrentPropertyState capturado por jump_cr (solo lo usa el core)
    uint8_t _spad3;
    float timer;
    float anim_time;
    float vy;
    float speed_x;
    float gravity;
    float ground_delay;
    float punch_pre_hold;
    float punch_main_hold;
    int32_t jumps_left;
    int32_t jumps_before_punch;
    uint8_t pattern[24];
    float pattern_delay[24];
    uint8_t pattern_len;
    uint8_t pattern_idx;
    int8_t punch_dir;
    uint8_t _spad4;
    float death_timer;
    float morph_timer;
    float tomb_y;
    float tomb_target_x;
    float tomb_from_x;
    float tomb_move_t;
    float tomb_move_time;
    int8_t tomb_dir;
    uint8_t tomb_offset_idx;
    uint8_t tomb_dust;
    bool body_exploded;
    bool want_smash;
    uint8_t _spad5[3];
    float tomb_attack_timer;
    float tomb_attack_delay;
    float tomb_smash_timer;
    float turn_timer;
    float anim_hold;
    float land_puff_t;
    float qmark_timer;
    float intro_timer;
    float hit_flash;
    float ko_timer;
    int32_t ko_burst;
    float fx_explode_t;
    float fx_slam_t;
    float fx_dust_t;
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
    bool dash_held; // avion: encogerse mientras se mantiene el dash
};

// 'Ribby & Croaks': vista plana que rellena frogs_view() (core/src/levels/frogs/view.rs)
struct FrogsObj
{
    uint8_t alive, kind, flag, flag2;
    float x, y, age, extra;
};

const int FROGS_MAX_FIREBALLS = 16;
const int FROGS_MAX_CLAPS = 8;
const int FROGS_MAX_FIREFLIES = 10;
const int FROGS_MAX_COINS = 6;
const int FROGS_MAX_SLOT_BULLETS = 8;

struct FrogsView
{
    uint32_t sfx;
    uint32_t loops;
    uint8_t state, short_anim, short_hidden, short_right;
    float short_x, short_y, short_t;
    uint8_t tall_anim, tall_hidden, demon_alive, morph_active;
    float tall_x, tall_t;
    uint8_t morph_anim, morph_dead, morph_demon, slots_visible;
    float morph_t, mouth_t;
    float slot_offset[3];
    uint8_t slot_flash[4];
    float fan_force;
    uint8_t handle_enabled, damageable, _pad[2];
    FrogsObj fireballs[FROGS_MAX_FIREBALLS];
    FrogsObj claps[FROGS_MAX_CLAPS];
    FrogsObj fireflies[FROGS_MAX_FIREFLIES];
    FrogsObj coins[FROGS_MAX_COINS];
    FrogsObj slot_bullets[FROGS_MAX_SLOT_BULLETS];
};
static_assert(sizeof(FrogsObj) == 20, "FFI FrogsObj size mismatch");
static_assert(sizeof(FrogsView) == 1032, "FFI FrogsView size mismatch");

// Cagney Carnation: vista plana que rellena flower_view() (core/src/levels/flower/view.rs)
typedef FrogsObj FlowerObj;
const int FLOWER_MAX_SEEDS = 8;
const int FLOWER_MAX_BOOMS = 2;
const int FLOWER_MAX_BULS = 6;
const int FLOWER_MAX_CLOUDS = 3;
const int FLOWER_MAX_POLLEN = 4;
const int FLOWER_MAX_MBULS = 4;
const int FLOWER_MAX_VENUS = 3;
const int FLOWER_MAX_CHOMPS = 3;
const int FLOWER_MAX_HANDS = 4;
const int FLOWER_MAX_SPROUTS = 4;

struct FlowerView
{
    uint32_t sfx;
    uint8_t man_state, vine_state, twinkle_state, phase2, dead, mini_state, mini_friendly, mini_alive;
    float man_t, vine_t, twinkle_t, mini_t, mini_x, mini_y;
    float plat_y[3];
    FlowerObj seeds[FLOWER_MAX_SEEDS];
    FlowerObj booms[FLOWER_MAX_BOOMS];
    FlowerObj buls[FLOWER_MAX_BULS];
    FlowerObj clouds[FLOWER_MAX_CLOUDS];
    FlowerObj pollen[FLOWER_MAX_POLLEN];
    FlowerObj mbuls[FLOWER_MAX_MBULS];
    FlowerObj venus[FLOWER_MAX_VENUS];
    FlowerObj chomps[FLOWER_MAX_CHOMPS];
    FlowerObj hands[FLOWER_MAX_HANDS];
    FlowerObj sprouts[FLOWER_MAX_SPROUTS];
};
static_assert(sizeof(FlowerView) == 868, "FFI FlowerView size mismatch");

// Hilda Berg: vista plana que rellena blimp_view() (core/src/levels/blimp/view.rs)
struct BlimpObj
{
    float x, y, rot, age;
    uint8_t kind, variant, flag, anim;
};
static_assert(sizeof(BlimpObj) == 20, "FFI BlimpObj size mismatch");

const int BLIMP_MAX_ENEMIES = 10;
const int BLIMP_MAX_SHOTS = 20;
const int BLIMP_MAX_STARS = 14;
const int BLIMP_MAX_ARROWS = 6;
const int BLIMP_MAX_UFO = 6;
const int BLIMP_MAX_CLOUDS = 8;

struct BlimpView
{
    uint32_t sfx, loops;
    float lady_x, lady_y, lady_anim_t, l1_t, l2_t, l3_t, cst_t, cst_alpha, dim, hp, max_hp;
    uint8_t lady_anim, l1, l2, l3, cst, constellation, lady_state, lady_flags;
    float moon_x, moon_y, moon_t, moon_l1_t;
    uint8_t moon_anim, moon_l1, moon_state, moon_started;
    float gemini_x, gemini_y, gemini_rot, gemini_t;
    uint8_t gemini_anim, gemini_on;
    float tornado_x, tornado_y, tornado_t, night_t;
    uint8_t tornado_on, tornado_moving;
    float plane_x, plane_y, plane_t, plane_dead_t;
    uint8_t plane_anim, plane_flags;
    BlimpObj enemies[BLIMP_MAX_ENEMIES];
    BlimpObj shots[BLIMP_MAX_SHOTS];
    BlimpObj stars[BLIMP_MAX_STARS];
    BlimpObj arrows[BLIMP_MAX_ARROWS];
    BlimpObj ufos[BLIMP_MAX_UFO];
    BlimpObj clouds[BLIMP_MAX_CLOUDS];
    float plane_scale, super_x, super_y, super_t, super_r;
    uint8_t super_phase, plane_hidden, ex_count, portrait; // portrait: 0 Main/Generic, 1 constelaciones, 2 luna
    BlimpObj ex_shots[3];
    uint32_t pea_shrunk; // bit i: GameState.bullets[i] es el peashot encogido
    uint32_t pea_var_lo, pea_var_hi; // bits del Variant (0 A, 1 B, 2 C) de cada peashot
    float super_boom;    // escala del hijo Boom de Plane_Super_Bomb (boomScale_cr)
    uint32_t psfx;       // sonidos del jugador: bit i = BLIMP_PLAYER_SFX[i] (core/src/plane/sfx.rs)
    uint32_t ploops;     // 1 = player_plane_weapon_fire_loop_cuphead sonando (al apagarse suena el _end)
};
static_assert(sizeof(BlimpView) == 1528, "FFI BlimpView size mismatch");


// bits de FrogsView.sfx / FrogsView.loops: el orden es el de FROGS_ONESHOTS / FROGS_LOOPS (frogs_sfx_table.h)
// y el de core/src/levels/frogs/sfx.rs. El bit i del one-shot o del bucle indexa la tabla.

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
    uint8_t parries_count;
    uint8_t super_used;
    uint8_t death_secret;
    float intro_timer;
    float win_timer;
    float fight_time;
    float death_timer;
    float death_progress;
    uint32_t vfx_rng; // RNG solo para efectos visuales (no toca el de los jefes)
    uint8_t level_id;
    uint8_t difficulty; // 0 Simple, 1 Regular, 2 Expert (Level.Mode)
    uint8_t _lpad1;
    uint8_t _lpad2;
    float ground_y;
    DevilState devil;
    SlimeState slime; // 'Ruse of an Ooze' (agregado al final para no mover offsets)
    alignas(8) uint64_t level_data[464]; // datos opacos del nivel de turno (FrogsGame, FlowerGame...), se leen con frogs_view() etc.
};

const float INTRO_CARD_START = 1.9f;      // 0.4 + 0.25 + 0.25 + LevelIntroTime(1.0)
const float INTRO_READY_LEN = 0.9166667f; // evento StartLevel dentro de anim_level_intro_play
const float INTRO_CARD_LEN = 2.0833333f;  // duracion completa de anim_level_intro_play
const float INTRO_ANNOUNCE_READY = 0.4f;  // 0.4s tras iniciar el iris para voz y tierra
const float INTRO_POTATO_SPAWN = 0.4f;    // inicio de anim_level_veggies_potato_in (0.875s tierra + salida)
const float INTRO_SPAWN_DELAY = 1.0f;     // veggiesPattern_cr espera 1s tras WALLOP!
const float WIN_KO_LEN = 1.125f;          // anim_level_win_outro
const uint8_t INTRO_STATE_BATTLE = 0;     // intro jugador + aviso READY?
const uint8_t INTRO_STATE_SPAWN = 1;      // jugador libre con WALLOP! 1s hasta que aparece el jefe
const uint8_t INTRO_STATE_FIGHT = 2;      // pelea

static_assert(sizeof(Bullet) == 20, "FFI Bullet size mismatch");
static_assert(sizeof(ExBullet) == 40, "FFI ExBullet size mismatch");
static_assert(sizeof(Enemy) == 60, "FFI Enemy size mismatch");
static_assert(sizeof(EnemyBullet) == 36, "FFI EnemyBullet size mismatch");
static_assert(sizeof(Radish) == 40, "FFI Radish size mismatch");
static_assert(sizeof(BgCarrot) == 12, "FFI BgCarrot size mismatch");
static_assert(sizeof(Vfx) == 36, "FFI Vfx size mismatch");
static_assert(sizeof(VeggiesState) == 164, "FFI VeggiesState size mismatch");
static_assert(sizeof(DevilImp) == 40, "FFI DevilImp size mismatch");
static_assert(sizeof(DevilFlame) == 52, "FFI DevilFlame size mismatch");
static_assert(sizeof(DevilPlatform) == 16, "FFI DevilPlatform size mismatch");
static_assert(sizeof(DevilP3Hazard) == 36, "FFI DevilP3Hazard size mismatch");
static_assert(sizeof(DevilHand) == 32, "FFI DevilHand size mismatch");
static_assert(sizeof(DevilSwooper) == 32, "FFI DevilSwooper size mismatch");
static_assert(sizeof(DevilState) == 1472, "FFI DevilState size mismatch");
static_assert(sizeof(SlimeState) == 284, "FFI SlimeState size mismatch");
static_assert(sizeof(InputState) == 9, "FFI InputState size mismatch");
static_assert(sizeof(GameState) == 8992, "FFI GameState size mismatch");
static_assert(offsetof(GameState, level_data) == 5280, "FFI level_data offset mismatch");
static_assert(offsetof(GameState, slime) == 4996, "FFI slime offset mismatch");
static_assert(offsetof(GameState, vfx_rng) == 3512, "FFI vfx_rng offset mismatch");
static_assert(offsetof(GameState, devil) == 3524, "FFI devil offset mismatch");
static_assert(offsetof(GameState, bullets) == 48, "FFI bullets offset mismatch");
static_assert(offsetof(GameState, enemy) == 688, "FFI enemy offset mismatch");
static_assert(offsetof(GameState, enemy_Bullets) == 772, "FFI enemy_Bullets offset mismatch");
static_assert(offsetof(GameState, rng) == 1944, "FFI rng offset mismatch");
static_assert(offsetof(GameState, veggies) == 1968, "FFI veggies offset mismatch");

// The Devil: animaciones que van a hacer falta pronto (para cargar solo eso)
struct DevilUpcoming
{
    uint8_t p1[4]; // DevilP1Anim
    uint8_t p3[4]; // DevilP3Anim
    uint8_t n1, n3;
};
static_assert(sizeof(DevilUpcoming) == 10, "FFI DevilUpcoming size mismatch");

// The Devil: estado de la transicion de Fase 1 a 2 (core/src/levels/devil/transition.rs)
struct DevilTransView
{
    float scroll;   // cuanto subio "Phase1" (0..3685)
    float fg_alpha; // suelo del trono
    float p2_alpha; // fondo del infierno (0 = apagado)
    float p2_time;  // segundos con el fondo del infierno activo (ScrollingSprite)
    float head_dy;  // desplazamiento vertical de la cabeza mientras sube con Phase1
    uint8_t phase1_on;
    uint8_t _pad[3];
};
static_assert(sizeof(DevilTransView) == 24, "FFI DevilTransView size mismatch");

extern "C"
{
    void game_init(GameState *state, uint32_t seed);
    void game_init_devil(GameState *state, uint32_t seed);
    void game_init_slime(GameState *state, uint32_t seed);
    void game_init_frogs(GameState *state, uint32_t seed);
    int32_t frogs_view(const GameState *state, FrogsView *out);
    void game_init_flower(GameState *state, uint32_t seed);
    void game_init_blimp(GameState *state, uint32_t seed);
    void game_set_difficulty(GameState *state, uint8_t difficulty);
    int32_t flower_view(const GameState *state, FlowerView *out);
    int32_t blimp_view(const GameState *state, BlimpView *out);
    void blimp_debug_set_hp(GameState *state, float hp);
    uint32_t blimp_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    uint32_t flower_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    uint32_t slime_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);  // [tipo, x, y, a, b, angulo]

    int32_t devil_upcoming(const GameState *state, DevilUpcoming *out); // core/src/levels/devil/upcoming.rs
    int32_t devil_transition_view(const GameState *state, DevilTransView *out);
    void game_update(GameState *state, const InputState *input, float dt);
    bool devil_debug_throne_box(const GameState *state, uint32_t index, float (*bounds)[4]);
    bool devil_debug_dragon_obb(const GameState *state, uint32_t index, float (*corners)[8]); // tramos girados del dragon
    bool devil_debug_phase_pending(const GameState *state);
    bool devil_debug_giant_box(const GameState *state, uint32_t index, float (*bounds)[4]);
    bool devil_debug_head_circle(const GameState *state, float (*circle)[3]);
    uint8_t devil_debug_spider_collider(const GameState *state, float (*bounds)[4]);
    uint8_t devil_debug_underground_contact(const GameState *state, uint32_t index, float (*bounds)[4]);
}
