#pragma once
#include <cstddef>
#include <cstdint>

const uint8_t LEVEL_VEGGIES = 0;
const uint8_t LEVEL_DEVIL = 1;
const uint8_t LEVEL_SLIME = 2;
const uint8_t LEVEL_FROGS = 3;
const uint8_t LEVEL_FLOWER = 4;
const uint8_t LEVEL_BLIMP = 5;
const uint8_t LEVEL_FOREST = 6; // Forest Follies (primer run and gun)
const uint8_t LEVEL_TREE = 7;   // Treetop Trouble (segundo run and gun)
const uint8_t LEVEL_MAUSOLEUM = 8; // Mausoleo I (Super Art I: Energy Beam)
const uint8_t LEVEL_SHMUP_TUTORIAL = 9; // Tutorial de avion (ShmupTutorialLevel)
const uint8_t LEVEL_DICE_GATE = 10; // Die House Interior (DiceGateLevel)
const uint8_t LEVEL_CUSTOM = 11;    // Nivel custom (.chlvl o SAMPLE_SPEC)
const uint8_t LEVEL_CLOWN = 12;     // Beppi the Clown (Isla 2)
const uint8_t LEVEL_BARONESS = 13;  // Baroness von Bon Bon (Isla 2)
const uint8_t LEVEL_DJIMMI = 14;    // Djimmi the Great (Isla 2, avion)
const uint8_t LEVEL_WALLY = 15;     // Wally Warbles (Isla 2, avion)
const uint8_t LEVEL_GRIM = 16;      // Grim Matchstick (Isla 2)
const uint8_t LEVEL_BEE = 17;       // Rumor Honeybottoms (Isla 3)
const uint8_t LEVEL_PIRATE = 18;    // Captain Brineybeard (Isla 3)
const uint8_t LEVEL_MOUSE = 19;     // Werner Werman (Isla 3)
const uint8_t LEVEL_ROBOT = 20;     // Dr. Kahl's Robot (Isla 3, avion)
const uint8_t LEVEL_SALLY = 21;     // Sally Stageplay (Isla 3)
const uint8_t LEVEL_MERMAID = 22;   // Cala Maria (Isla 3, avion)
const uint8_t LEVEL_TRAIN = 23;     // Phantom Express (Isla 3)
const uint8_t LEVEL_CIRCUS = 24;    // Funfair Fever (run and gun 2_1)
const uint8_t LEVEL_FUNHOUSE = 25;  // Funhouse Frazzle (run and gun 2_2)
const uint8_t LEVEL_MOUNTAIN = 26;  // Rugged Ridge (run and gun 3_2)
const uint8_t LEVEL_HARBOUR = 27;   // Perilous Piers (run and gun 3_1)
// El palacio del Rey Dado (ffi_dice.h): el tablero con la pelea final y los minijefes de sus casillas.
const uint8_t LEVEL_KING_DICE = 28;
const uint8_t LEVEL_DICE_BOOZE = 29;      // Tipsy Troop
const uint8_t LEVEL_DICE_CHIPS = 30;      // Chips Bettigan
const uint8_t LEVEL_DICE_CIGAR = 31;      // Mr. Wheezy
const uint8_t LEVEL_DICE_DOMINO = 32;     // Pip and Dot
const uint8_t LEVEL_DICE_EIGHT_BALL = 33; // Mangosteen
const uint8_t LEVEL_DICE_HORSE = 34;      // Phear Lap (avion)
const uint8_t LEVEL_DICE_MEMORY = 35;     // Mr. Chimes (avion)
const uint8_t LEVEL_DICE_RABBIT = 36;     // Hopus Pocus
const uint8_t LEVEL_DICE_ROULETTE = 37;   // Pirouletta
const uint8_t LEVEL_MAUSOLEUM_2 = 38;     // Mausoleo II (Super Art II: Invincibility)
const uint8_t LEVEL_MAUSOLEUM_3 = 39;     // Mausoleo III (Super Art III: Giant Ghost)
inline bool level_is_mausoleum(uint8_t level)
{
    return level == LEVEL_MAUSOLEUM || level == LEVEL_MAUSOLEUM_2 || level == LEVEL_MAUSOLEUM_3;
}
const uint8_t MAUSOLEUM_LAST_WAVE = 2; // MausoleumView::wave: durante ella se prepara la escena del caliz
inline uint8_t mausoleum_isle(uint8_t level)
{
    return level == LEVEL_MAUSOLEUM_3 ? 3 : level == LEVEL_MAUSOLEUM_2 ? 2 : 1;
}
// Run and guns: cartel RUN 'N GUN!, sin "Ready? Wallop!", monedas en vez de super y nota P.
inline bool level_is_run_and_gun(uint8_t level)
{
    return level == LEVEL_FOREST || level == LEVEL_TREE || (level >= LEVEL_CIRCUS && level <= LEVEL_HARBOUR);
}

const float SUPER_BEAM_INTRO_TIME = 1.5416666f;
const float SUPER_BEAM_TIME = 1.25f;
const float SUPER_BEAM_END_TIME = 0.29166666f;

const uint8_t CHALICE_STATE_NONE = 0;
const uint8_t CHALICE_STATE_SPARKLE = 1;
const uint8_t CHALICE_STATE_LID_POP = 2;
const uint8_t CHALICE_STATE_ARC = 3;
const uint8_t CHALICE_STATE_DIALOGUE = 4;
const uint8_t CHALICE_STATE_MAGIC_BURST = 5;
const uint8_t CHALICE_STATE_DONE = 6;
const uint8_t CHALICE_STATE_NO_CHALICE = 7;

const uint32_t MAUS_SFX_JAR_SHAKE = 1u << 0;
const uint32_t MAUS_SFX_LID_POP = 1u << 1;
const uint32_t MAUS_SFX_JAR_TRAVEL = 1u << 2;
const uint32_t MAUS_SFX_QUEEN_APPEAR = 1u << 3;
const uint32_t MAUS_SFX_POWER_UP = 1u << 4;
const uint32_t MAUS_SFX_JAR_BURST = 1u << 5;
const uint32_t MAUS_SFX_VICTORY = 1u << 6;
const uint32_t MAUS_SFX_GHOST_DEATH = 1u << 7; // En el original suena con volumen 0.
const uint32_t MAUS_SFX_SPEECH = 1u << 8;
const uint32_t MAUS_SFX_CIRCLE_DEATH = 1u << 9; // Tambien con volumen 0.

// MausoleumGhostView.kind
const uint8_t MAUS_GHOST_REGULAR = 0;
const uint8_t MAUS_GHOST_SINE = 1;
const uint8_t MAUS_GHOST_CIRCLE = 2;
const uint8_t MAUS_GHOST_BIG = 3;   // al pararlo se parte en dos MAUS_GHOST_SMALL
const uint8_t MAUS_GHOST_SMALL = 4; // el normal a 0.7

const uint8_t DICE_PROMPT_NONE = 0;
const uint8_t DICE_PROMPT_PREV = 1;
const uint8_t DICE_PROMPT_DICE = 2;
const uint8_t DICE_PROMPT_NEXT = 3;
const uint8_t DICE_ACT_NONE = 0;
const uint8_t DICE_ACT_PREV_WORLD = 1;
const uint8_t DICE_ACT_NEXT_WORLD = 2;
const uint8_t DICE_DLG_FIRST = 0;
const uint8_t DICE_DLG_RETURN = 1;
const uint8_t DICE_DLG_COMPLETE = 2;
const uint8_t DICE_DLG_W2_INCOMPLETE = 3;
const uint8_t DICE_DLG_W2_COMPLETE = 4;

const uint8_t SHOP_STATE_INIT = 0;
const uint8_t SHOP_STATE_SELECTING = 1;
const uint8_t SHOP_STATE_PURCHASING = 3;
const uint8_t SHOP_STATE_EXITING = 4;
const uint8_t SHOP_STATE_EXITED = 5;

const uint8_t PIG_WELCOME = 0;
const uint8_t PIG_IDLE = 1;
const uint8_t PIG_NOD = 2;
const uint8_t PIG_BYE = 3;
const uint8_t PIG_CLOCK = 4;

const uint32_t SHOP_SFX_WELCOME = 1u << 0;
const uint32_t SHOP_SFX_OPEN = 1u << 1;
const uint32_t SHOP_SFX_MOVE = 1u << 2;
const uint32_t SHOP_SFX_BUY = 1u << 3;
const uint32_t SHOP_SFX_CANT_BUY = 1u << 4;
const uint32_t SHOP_SFX_NOD = 1u << 5;
const uint32_t SHOP_SFX_BYE = 1u << 6;
const uint32_t SHOP_SFX_DROP = 1u << 7;

const uint8_t MAP_GATE_VEGGIES = 1u << 0;
const uint8_t MAP_GATE_SLIME = 1u << 1;
const uint8_t MAP_GATE_FOREST = 1u << 2;
const uint8_t MAP_GATE_TREE = 1u << 3;
const uint8_t MAP_GATE_FROGS = 1u << 4;
const uint8_t MAP_GATE_BLIMP = 1u << 5;
const uint8_t MAP_GATE_FLOWER = 1u << 6;
const uint8_t MAP_GATE_SHMUP_TUT = 1u << 7;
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
const uint8_t VFX_SLIME_DUST = 22; // variant: 0 y 1 del pequeno, 2 y 3 del grande
const uint8_t VFX_BLIMP_PIECE = 23; // variant: 0 a 4 piezas del canonero B (a_blimp_enemy_piece_A a E), 5 a 10 del A
const uint8_t VFX_SMOKE_DASH = 24; // variant: 0 = SMOKE_A (inicio), 1 = SMOKE_B (reaparicion)
const float SLIME_BOSS_Y = -247.0f; // Raiz de Goopy en tierra (el piso de Cuphead esta 3 px mas abajo)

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
    bool flash_again;
    int32_t burst_index;
    uint8_t phase;
    float beam_vx;
    float beam_vy;
};

struct EnemyBullet
{
    bool active;
    bool parryable;
    int8_t scale_pct;
    float x;
    float y;
    float vx;
    float vy;
    uint8_t kind;
    float hp;
    float anim_time;
    float death_delay;
};

static_assert(sizeof(EnemyBullet) == 36 && offsetof(EnemyBullet, scale_pct) == 2 && offsetof(EnemyBullet, x) == 4, "EnemyBullet ABI");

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
    uint8_t held;
    uint8_t held_shot;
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
    uint8_t held;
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
    int8_t dust_dir; // DustDirection(): hacia donde miran el polvo y la tierra de la lapida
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
    uint8_t squish_held;
    uint8_t _spad5[2];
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
const int FROGS_MAX_FX = 8; // efectos de un solo uso (core/src/levels/frogs/fx.rs)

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
    uint8_t handle_enabled, damageable, frogs_dead, _pad; // frogs_dead: OnBossDeath antes de Morph (Simple)
    FrogsObj fireballs[FROGS_MAX_FIREBALLS];
    FrogsObj claps[FROGS_MAX_CLAPS];
    FrogsObj fireflies[FROGS_MAX_FIREFLIES];
    FrogsObj coins[FROGS_MAX_COINS];
    FrogsObj slot_bullets[FROGS_MAX_SLOT_BULLETS];
    FrogsObj fx[FROGS_MAX_FX]; // kind: 0-2 chispa a/b/c, 3 destello del aplauso, 4 rebote; flag/flag2 = espejo x/y
    uint32_t hit_flash; // HitFlash: bit 0 baja, 1 alta, 2 maquina, 3 + i luciernaga i
};
static_assert(sizeof(FrogsObj) == 20, "FFI FrogsObj size mismatch");
static_assert(sizeof(FrogsView) == 1196, "FFI FrogsView size mismatch");

// Cagney Carnation: vista plana que rellena flower_view() (core/src/levels/flower/view.rs)
typedef FrogsObj FlowerObj;
struct FlowerPetal { float x, y, age; uint32_t variant; };
struct FlowerPollenFx { float remaining; uint32_t serial; FlowerPetal petals[16]; };
static_assert(sizeof(FlowerPollenFx) == 264, "FlowerPollenFx ABI");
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
const int FLOWER_MAX_PUFFS = 4;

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
    FlowerObj puffs[FLOWER_MAX_PUFFS]; // Flower_Puff: flag = espejo Y, extra = giro (rad)
    float mini_rot;                    // giro z de la mini flor (grados)
};
static_assert(sizeof(FlowerView) == 952, "FFI FlowerView size mismatch");

// Forest Follies: vista plana que rellena forest_view() (core/src/levels/forest/view.rs)
const int FOREST_MOVERS = 6;
const uint8_t FOREST_EXIT_NONE = 0, FOREST_EXIT_WALKING = 1, FOREST_EXIT_DONE = 2;
struct ForestView
{
    float cam_x, cam_y;
    float mover_x[FOREST_MOVERS];
    float mover_y[FOREST_MOVERS];
    float mover_sag[FOREST_MOVERS];
    float down_y; // suelo bajo el jugador (sombra)
    uint8_t coins, coin_events, exit_state, coin_count;
};
static_assert(sizeof(ForestView) == 88, "FFI ForestView size mismatch");

// Forest Follies: enemigos que rellena forest_enemy_view() (core/src/levels/forest/enemies/view.rs). anim = estado del
// Animator en el orden de su controller; render_forest_enemies.cpp lo traduce al clip de forest_enemy_atlas.h.
const uint8_t FOREST_EK_BLOB = 0;
const uint8_t FOREST_EK_GRUNT = 1;
const uint8_t FOREST_EK_CHOMPER = 2;
const uint8_t FOREST_EK_LOBBER = 3;
const uint8_t FOREST_EK_MUSHROOM = 4;
const uint8_t FOREST_EK_ACORN = 5;
const uint8_t FOREST_EK_PROPELLER = 6;
const uint8_t FOREST_EK_MAKER = 7;
const uint8_t FOREST_EK_MAKER_GRUNT = 8;
const uint8_t FOREST_EK_SPIKER = 9;
const uint8_t FOREST_EK_LOBBER_SEED = 10;
const uint8_t FOREST_EK_MUSH_CLOUD = 11;
const uint8_t FOREST_EK_LOBBER_EXPLOSION = 12;
const uint8_t FOREST_EK_BUTTERFLY = 13;
// Sonidos del tick (ForestEnemyView.sfx); fila k de forest_sfx_table.h = bit k
const uint32_t FOREST_SFX_MAKER_IDLE = 1u << 0;
const uint32_t FOREST_SFX_MAKER_GRUNT = 1u << 1;
const uint32_t FOREST_SFX_MAKER_DEATH = 1u << 2;
const uint32_t FOREST_SFX_ACORN_FLY = 1u << 3;
const uint32_t FOREST_SFX_ACORN_FLY_STOP = 1u << 4;
const uint32_t FOREST_SFX_ACORN_DROP = 1u << 5;
const uint32_t FOREST_SFX_ACORN_DROP_STOP = 1u << 6;
const uint32_t FOREST_SFX_DIE_ACORN = 1u << 7;
const uint32_t FOREST_SFX_DIE_GRUNT = 1u << 8;
const uint32_t FOREST_SFX_DIE_LOBBER = 1u << 9;
const uint32_t FOREST_SFX_DIE_MUSH = 1u << 10;
const uint32_t FOREST_SFX_BLOB_MELT = 1u << 11;
const uint32_t FOREST_SFX_BLOB_DEATH = 1u << 12;
const uint32_t FOREST_SFX_BLOB_REFORM = 1u << 13;
const uint32_t FOREST_SFX_GRUNT_FLOAT = 1u << 14;
const uint32_t FOREST_SFX_GRUNT_LAND = 1u << 15;
const uint32_t FOREST_SFX_CHOMPER_UP = 1u << 16;
const uint32_t FOREST_SFX_CHOMPER_BITE = 1u << 17;
const uint32_t FOREST_SFX_MUSH_SHOOT = 1u << 18;
const uint32_t FOREST_SFX_LOBBER_SHOOT = 1u << 19;
const uint32_t FOREST_SFX_LOBBER_EXPLODE = 1u << 20;
const int FOREST_EN_MAX = 80;
struct ForestEnemySprite
{
    float x, y;   // transform.position
    float cx, cy; // collider.bounds.center
    float t;      // tiempo dentro del clip
    float sx, sy, rot; // localScale y rotacion z (grados)
    float hp;     // < 0: no recibe dano
    uint8_t kind, anim;
    uint16_t id;  // kind << 8 | ranura
};
static_assert(sizeof(ForestEnemySprite) == 40, "FFI ForestEnemySprite size mismatch");
struct ForestEnemyView
{
    uint32_t count, sfx;
    ForestEnemySprite items[FOREST_EN_MAX];
};
static_assert(sizeof(ForestEnemyView) == 3208, "FFI ForestEnemyView size mismatch");

// Treetop Trouble: vista plana que rellena tree_view() (core/src/levels/tree/view.rs). Movers: los 18 de
// pingpong_cr y despues la LevelPlatform de cada uno de los 18 mosquitos.
const int TREE_MOVERS = 36;
struct TreeView
{
    float cam_x, cam_y;
    float mover_x[TREE_MOVERS];
    float mover_y[TREE_MOVERS];
    float mover_sag[TREE_MOVERS];
    float down_y; // suelo bajo el jugador (sombra)
    uint8_t coins, coin_events, exit_state, coin_count;
};
static_assert(sizeof(TreeView) == 448, "FFI TreeView size mismatch");

// Enemigos del arbol (tree_enemy_view): mismo ForestEnemySprite, con estos tipos. anim = estado del Animator en el
// orden de su controller salvo: tronco (estado | tipo de Logstacker << 4), mariquita (Type), mosquito (Type | TREE_MQ_*),
// mariposa (color | P << 4), proyectil de tronco (rosa).
const uint8_t TREE_EK_WOODPECKER = 0;
const uint8_t TREE_EK_BEETLE = 1;
const uint8_t TREE_EK_LOG = 2;
const uint8_t TREE_EK_LOG_SHOT = 3;
const uint8_t TREE_EK_LADYBUG = 4;
const uint8_t TREE_EK_MOSQUITO = 5;
const uint8_t TREE_EK_DRAGONFLY = 6;
const uint8_t TREE_EK_DF_SHOT = 7;
const uint8_t TREE_EK_BUTTERFLY = 8;
const uint8_t TREE_MQ_STRUGGLING = 16, TREE_MQ_DYING = 32, TREE_MQ_LETTERS = 64;
const uint8_t TREE_WP_ATTACKING = 128;
const uint8_t TREE_LB_GROUNDED = 16;
// Sonidos del tick (TreeEnemyView.sfx)
const uint32_t TREE_SFX_BIT_WOODPECKER_ATTACK = 1u << 0;
const uint32_t TREE_SFX_BIT_BEETLE_DEATH = 1u << 1;
const int TREE_EN_MAX = 128;
struct TreeEnemyView
{
    uint32_t count, sfx;
    ForestEnemySprite items[TREE_EN_MAX];
};
static_assert(sizeof(TreeEnemyView) == 5128, "FFI TreeEnemyView size mismatch");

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
    float cam_y;         // la camara sigue al avion en y
};
static_assert(sizeof(BlimpView) == 1532, "FFI BlimpView size mismatch");


// bits de FrogsView.sfx / FrogsView.loops: el orden es el de FROGS_ONESHOTS / FROGS_LOOPS (frogs_sfx_table.h)
// y el de core/src/levels/frogs/sfx.rs. El bit i del one-shot o del bucle indexa la tabla.

// Palabras de level_data: `levels::LEVEL_WORDS` en core/src/levels/hooks.rs.
#ifdef __PSP__
const int LEVEL_WORDS = 528;
#else
const int LEVEL_WORDS = 1536;
#endif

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
    alignas(8) uint64_t level_data[LEVEL_WORDS]; // datos opacos del nivel de turno (FrogsGame, FlowerGame...), se leen con frogs_view() etc.
    uint8_t weapon_primary;   // WEAPON_* (Weapon.cs), se configura con game_set_weapon despues del init
    uint8_t weapon_secondary; // WEAPON_* o WEAPON_NONE
    uint8_t weapon_slot;      // 0 = primaria, 1 = secundaria (game_switch_weapon)
    uint8_t _wpad0;
    uint32_t _wpad1;
    alignas(8) uint64_t weapons[900]; // proyectiles opacos de las armas no-Peashooter (weapons::loadout)
};

// Weapon.cs (armas de tierra del juego base)
const uint8_t WEAPON_PEASHOT = 0;
const uint8_t WEAPON_SPREAD = 1;
const uint8_t WEAPON_HOMING = 2;    // Chaser
const uint8_t WEAPON_BOUNCER = 3;   // Lobber
const uint8_t WEAPON_CHARGE = 4;
const uint8_t WEAPON_BOOMERANG = 5; // Roundabout
const uint8_t WEAPON_NONE = 0xFF;

// Amuletos (PlayerData.Loadout.charm, core/src/types/consts.rs)
const uint8_t CHARM_NONE = 0;
const uint8_t CHARM_HEALTH_UP_1 = 1;
const uint8_t CHARM_HEALTH_UP_2 = 2;
const uint8_t CHARM_SUPER_BUILDER = 3;
const uint8_t CHARM_SMOKE_DASH = 4;
const uint8_t CHARM_PARRY_PLUS = 5;
const uint8_t CHARM_PIT_SAVER = 6;
const uint8_t CHARM_PARRY_ATTACK = 7;

// Super Arts (Super.cs, core/src/types/consts.rs)
const uint8_t SUPER_NONE = 0;
const uint8_t SUPER_BEAM = 1;
const uint8_t SUPER_INVINCIBLE = 2;
const uint8_t SUPER_GHOST = 3;

// Tienda (core/src/shop.rs)
const uint8_t SHOP_KIND_WEAPON = 0;
const uint8_t SHOP_KIND_CHARM = 1;

// Mapa NPCs (core/src/worldmap/mod.rs)
const uint8_t MAP_NPC_NONE = 0;
const uint8_t MAP_NPC_APPLE = 1;
const uint8_t MAP_NPC_MONEYMAN = 2;
const uint8_t MAP_NPC_CANTEEN = 3;
const uint8_t MAP_NPC_AXEMAN = 4;
const uint8_t MAP_NPC_FISHGIRL = 5;
const uint8_t MAP_NPC_CIRCUSGIRL = 6;
const uint8_t MAP_NPC_QUARTET = 7;
const uint8_t MAP_NPC_LOSTBARBER = 8;
const uint8_t MAP_NPC_SCHOLAR = 9;
const uint8_t MAP_NPC_QUADRATUS = 10;
const uint8_t MAP_NPC_JUGGLER = 11;
const uint8_t MAP_NPC_CANTEEN_2 = 12;
const uint8_t MAP_NPC_PIRATEGIRL = 13;
const uint8_t MAP_NPC_WOLFGANG = 14;
const uint8_t MAP_NPC_LUDWIG = 15;
const uint8_t MAP_NPC_PROFESSIONAL = 16;
const uint8_t MAP_NPC_PACIFIST = 17;

// game_weapon_sfx (core/src/weapons/sfx.rs): claves de AudioManager
const uint32_t WSFX_BOUNCER = 1u << 0;            // player_weapon_bouncer
const uint32_t WSFX_BOOMERANG = 1u << 1;          // player_weapon_boomerang
const uint32_t WSFX_CHARGE_START = 1u << 2;       // player_weapon_charge_start
const uint32_t WSFX_CHARGE_READY = 1u << 3;       // player_weapon_charge_ready
const uint32_t WSFX_CHARGE_SMALL = 1u << 4;       // player_weapon_charge_fire_small
const uint32_t WSFX_CHARGE_FULL = 1u << 5;        // player_weapon_charge_full_fireball
const uint32_t WSFX_CHARGE_IMPACT = 1u << 6;      // player_weapon_charge_full_impact
const uint32_t WSFX_HOMING_START = 1u << 7;       // player_weapon_homing_fire_start
const uint32_t WSFX_HOMING_IMPACT = 1u << 8;      // player_weapon_homing_impact
const uint32_t WSFX_SPREAD_EX = 1u << 9;          // player_weapon_exploder_fire
const uint32_t WSFX_BOUNCER_EX_EXPLODE = 1u << 10; // player_weapon_bouncer_ex_explosion
const uint32_t WSFX_SHOOT_HIT = 1u << 11;         // player_shoot_hit_cuphead
const uint32_t WSFX_MISS = 1u << 12;              // player_weapon_peashot_miss
const uint32_t WSFX_EX_IMPACT = 1u << 13;         // player_ex_impact_hit
const uint32_t WSFX_LOOP_SPREAD = 1u << 16;       // player_weapon_spread_loop (estado)
const uint32_t WSFX_LOOP_HOMING = 1u << 17;       // player_weapon_homing_loop (estado)

// WeaponShotView.kind (core/src/weapons/view.rs)
const uint8_t SHOT_SPREAD = 1;       // sub 1 = Large
const uint8_t SHOT_SPREAD_EX = 2;
const uint8_t SHOT_CHARGE = 3;       // sub 1 = cargado
const uint8_t SHOT_CHARGE_EX = 4;
const uint8_t SHOT_HOMING = 5;       // sub 1 = escala 0.8
const uint8_t SHOT_HOMING_EX = 6;
const uint8_t SHOT_BOUNCER = 7;
const uint8_t SHOT_BOUNCER_EX = 8;
const uint8_t SHOT_BOOMERANG = 9;
const uint8_t SHOT_BOOMERANG_EX = 10; // sub 1 = muriendo
const uint8_t SHOT_CHARGE_FX = 11;    // efecto de carga en la boca del arma; sub 1 = carga completa
// Efectos (core/src/weapons/fx.rs): t = tiempo desde que nacieron
const uint8_t FX_MUZZLE_SPREAD = 20;
const uint8_t FX_MUZZLE_HOMING = 21;
const uint8_t FX_MUZZLE_BOUNCER = 22;
const uint8_t FX_MUZZLE_CHARGE = 23;
const uint8_t FX_MUZZLE_BOOMERANG = 24;
const uint8_t FX_SPREAD_HIT = 25;
const uint8_t FX_SPREAD_HIT_LARGE = 26;
const uint8_t FX_SPREAD_DIST = 27;
const uint8_t FX_SPREAD_DIST_LARGE = 28;
const uint8_t FX_SPREAD_EX_DIE = 29;
const uint8_t FX_CHARGE_DIE = 30;
const uint8_t FX_CHARGE_DIE_FULL = 31;
const uint8_t FX_HOMING_DIE = 32;
const uint8_t FX_HOMING_EX_DIE = 33;
const uint8_t FX_BOUNCER_DIE = 34;
const uint8_t FX_BOUNCER_EX_EXPLODE = 35; // WeaponArcProjectileExplosion
const uint8_t FX_BOOMERANG_DIE = 36;

struct WeaponShotView
{
    uint8_t kind;
    uint8_t sub;
    uint8_t _pad[2];
    float x, y;
    float rot;   // grados, 0 = derecha, antihorario (Unity)
    float scale;
    float t;     // tiempo de animacion propio (0 = usar el reloj del render)
};
static_assert(sizeof(WeaponShotView) == 24, "FFI WeaponShotView size mismatch");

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
static_assert(sizeof(GameState) == 12488 + LEVEL_WORDS * 8, "FFI GameState size mismatch");
static_assert(offsetof(GameState, weapon_primary) == 5280 + LEVEL_WORDS * 8, "FFI weapon_primary offset mismatch");
static_assert(offsetof(GameState, weapons) == 5288 + LEVEL_WORDS * 8, "FFI weapons offset mismatch");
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

struct SuperBeamView
{
    uint8_t state;
    int8_t facing;
    uint8_t _pad[2];
    float t;
    float x;
    float y;
};
static_assert(sizeof(SuperBeamView) == 16, "FFI SuperBeamView size mismatch");

// Super Arts II y III (core/src/player/super_view.rs).
const uint8_t SUPER_GHOST_OFF = 0;
const uint8_t SUPER_GHOST_START = 1;
const uint8_t SUPER_GHOST_SLOW = 2;
const uint8_t SUPER_GHOST_FAST = 3;
const uint8_t SUPER_GHOST_DIE = 4;
struct SuperArtsView
{
    uint8_t equipped; // SUPER_*
    uint8_t intro;    // SUPER_* mientras el mundo esta en pausa; 0 fuera
    uint8_t clip;     // SUPER_* cuyo clip de entrada se ve; sigue un poco tras la pausa
    uint8_t airborne;
    int8_t facing;
    int8_t scale_y;
    uint8_t gold;  // el jugador va dorado
    uint8_t ghost; // SUPER_GHOST_*
    int8_t heart;  // 0, o hacia donde sube (1 o -1)
    uint8_t _pad[3];
    float clip_t;
    float x, y;
    float fx_t; // segundos desde que la II solto al jugador; 0 si no esta activa
    float ghost_t, ghost_x, ghost_y;
    float ghost_sin, ghost_cos;
    float heart_x, heart_y, heart_t;
};
static_assert(sizeof(SuperArtsView) == 60, "FFI SuperArtsView size mismatch");

struct MausoleumGhostView
{
    float x;
    float y;
    uint8_t kind;
    uint8_t flip_y;
    uint8_t active;
    uint8_t variant;
    float anim_t;
    float angle; // Radianes, hacia la urna.
};
static_assert(sizeof(MausoleumGhostView) == 20, "FFI MausoleumGhostView size mismatch");

// Sombrero que suelta un fantasma ondulado al morir.
struct MausoleumHatView
{
    float x;
    float y;
    float t;
    uint8_t variant;
    uint8_t active;
    uint16_t _pad;
};
static_assert(sizeof(MausoleumHatView) == 16, "FFI MausoleumHatView size mismatch");

struct MausoleumView
{
    uint8_t wave;
    uint8_t urn_state;
    uint8_t ghost_count;
    uint8_t won;
    uint8_t ghosts_left;
    uint8_t chalice_state;
    uint8_t chalice_page;
    uint8_t no_chalice;
    uint8_t urn_shake_kind;
    uint8_t help_sign_out;
    uint8_t talking;
    uint8_t isle; // 1 a 3: decorado, urna y fantasmas
    uint8_t talk; // charla del caliz (0, 1 o 2)
    uint8_t _pad[3];
    uint32_t sfx_flags;
    float chalice_t;
    float chalice_x;
    float chalice_y;
    float urn_x;
    float urn_y;
    float urn_shake_t; // Desde el ultimo temblor de la urna.
    float power_t;     // Power_Up del jugador (< 0: no corre).
    MausoleumGhostView ghosts[24];
    MausoleumHatView hats[4];
};
static_assert(sizeof(MausoleumView) == 592, "FFI MausoleumView size mismatch");

struct DiceGateView
{
    uint8_t contracts_mask;
    uint8_t visited;
    uint8_t king_dice_gone;
    uint8_t king_dice_exiting;
    uint8_t dlg_open;
    uint8_t dlg_variant;
    uint8_t dlg_page;
    uint8_t prompt;
    uint8_t action;
    uint8_t way_open;
    uint8_t world; // isla de la que se viene: 1 o 2
    uint8_t _pad;
    float king_dice_exit_t;
};
static_assert(sizeof(DiceGateView) == 16, "FFI DiceGateView size mismatch");

struct ShopState
{
    uint8_t coins;
    uint8_t owned_weapons;
    uint8_t owned_charms;
    uint8_t cursor;
    uint8_t shelf_count;
    uint8_t sold_out;
    uint8_t state;
    uint8_t pig_state;
    uint8_t shelf_kind[5];
    uint8_t shelf_id[5];
    uint8_t shelf_price[5];
    uint8_t shelf_purchased[5];
    uint8_t shelf_pos_idx[5];
    uint8_t restock_slot;
    uint8_t restock_phase;
    uint8_t pig_loops;
    float state_t;
    float pig_t;
    float door_t;
    float cant_buy_t;
    float restock_t;
    float restock_y;
    float restock_shadow;
    float item_float[5]; // 0 en la mesa, 1 arriba, ya suavizado
    float item_from[5];
    float item_t[5];
    uint8_t item_goal[5];
    uint8_t _pad[3];
    uint32_t sfx_flags;
};
static_assert(sizeof(ShopState) == 136, "FFI ShopState size mismatch");

// Espejo C++ de core/src/levels/custom/{spec_parts.rs,view.rs}
const int CUSTOM_MAX_PLATS = 6;
const int CUSTOM_MAX_BOXES = 17; // MAX_HITBOXES (16) + cuerpo simple
const int CUSTOM_MAX_PROJS = 128;
const int CUSTOM_MAX_BEAMS = 8;
const int CUSTOM_MAX_MINIONS = 32;
const int CUSTOM_MAX_SWITCHES = 6;
const uint8_t CUSTOM_BODY_BOX = 255;

struct CustomArenaView
{
    float min_x;
    float max_x;
    float ground_y;
    float ceiling_y;
    uint8_t hazard_floor;
    uint8_t _pad[3];
};
static_assert(sizeof(CustomArenaView) == 20, "FFI CustomArenaView size mismatch");

struct CustomBossView
{
    float x;
    float y;
    float half_w;
    float half_h;
    float hp;
    float max_hp;
    float hit_flash;
    float transition;
    float phase_t;
    uint8_t phase;
    uint8_t vulnerable;
    uint8_t dead;
    uint8_t _pad;
};
static_assert(sizeof(CustomBossView) == 40, "FFI CustomBossView size mismatch");

struct CustomPlatView
{
    float x;
    float top_y;
    float half_w;
    uint8_t index;
    uint8_t ridden;
    uint8_t _pad[2];
};
static_assert(sizeof(CustomPlatView) == 16, "FFI CustomPlatView size mismatch");

struct CustomBoxView
{
    float x;
    float y;
    float half_w;
    float half_h;
    uint8_t index;
    uint8_t circle;
    uint8_t hurt;
    uint8_t hazard;
    uint8_t open;
    uint8_t _pad[3];
};
static_assert(sizeof(CustomBoxView) == 24, "FFI CustomBoxView size mismatch");

struct CustomProjView
{
    float x;
    float y;
    float vx;
    float vy;
    float r;
    float t;
    uint8_t kind;
    uint8_t index;
    uint8_t _pad[2];
};
static_assert(sizeof(CustomProjView) == 28, "FFI CustomProjView size mismatch");

struct CustomBeamView
{
    float x;
    float y;
    float angle;
    float length;
    float width;
    float progress;
    uint8_t index;
    uint8_t active;
    uint8_t _pad[2];
};
static_assert(sizeof(CustomBeamView) == 28, "FFI CustomBeamView size mismatch");

struct CustomMinionView
{
    float x;
    float y;
    float half_w;
    float half_h;
    float hp;
    float max_hp;
    float hit_flash;
    float t;
    uint8_t index;
    uint8_t parryable;
    uint8_t _pad[2];
};
static_assert(sizeof(CustomMinionView) == 36, "FFI CustomMinionView size mismatch");

struct CustomSwitchView
{
    float x;
    float y;
    float r;
    float cooldown;
    uint8_t index;
    uint8_t ready;
    uint8_t _pad[2];
};
static_assert(sizeof(CustomSwitchView) == 20, "FFI CustomSwitchView size mismatch");

template <typename T, int N>
struct CustomViewList
{
    T items[N];
    uint32_t n;
};

struct CustomView
{
    CustomBossView boss;
    uint8_t difficulty;
    uint8_t _pad[3];
    CustomViewList<CustomPlatView, CUSTOM_MAX_PLATS> plats;
    CustomViewList<CustomBoxView, CUSTOM_MAX_BOXES> boxes;
    CustomViewList<CustomProjView, CUSTOM_MAX_PROJS> projs;
    CustomViewList<CustomBeamView, CUSTOM_MAX_BEAMS> beams;
    CustomViewList<CustomMinionView, CUSTOM_MAX_MINIONS> minions;
    CustomViewList<CustomSwitchView, CUSTOM_MAX_SWITCHES> switches;
};
static_assert(sizeof(CustomView) == 5652, "FFI CustomView size mismatch");

// Espejo C++ de core/src/levels/clown/view.rs (Beppi the Clown, Isla 2)
const int CLOWN_MAX_PIECES = 98;

enum ClownPieceKind : uint8_t
{
    CLOWN_PIECE_NONE = 0,
    CLOWN_PIECE_BOSS = 1,
    CLOWN_PIECE_TRAIN_CAR = 2,
    CLOWN_PIECE_TRAIN_RIDER = 3,
    CLOWN_PIECE_TRAIN_ENGINE = 4,
    CLOWN_PIECE_TRAIN_NOSE = 5,
    CLOWN_PIECE_SEAT = 6,
    CLOWN_PIECE_DUCK = 7,
    CLOWN_PIECE_DUCK_HEAD = 8,
    CLOWN_PIECE_BULB = 9,
    CLOWN_PIECE_DOG = 10,
    CLOWN_PIECE_PENGUIN = 11,
    CLOWN_PIECE_GREEN_SHOE = 12,
    CLOWN_PIECE_GOLD_SHOE = 13,
    CLOWN_PIECE_BASEBALL = 14,
    CLOWN_PIECE_BACK_SEAT = 15,
};

struct ClownPiece
{
    float x;
    float y;
    float half_w;
    float half_h;
    float vx;
    float vy;
    float t; // reloj; pato: lo que le queda girando; columpio: grados de la varilla; locomotora: semaforo
    uint8_t kind;
    uint8_t circle;
    uint8_t pink;
    uint8_t flash;
    uint8_t act; // pinguino: 0 salta, 1 rueda, 2 parado, 3 aplaude; dorada: 0 se va, 1 vuelve, 2 espera, 3 cae
};
static_assert(sizeof(ClownPiece) == 36, "FFI ClownPiece size mismatch");

struct ClownView
{
    float x;
    float y;
    float scale;
    float hp;
    float max_hp;
    float hit_flash;
    float phase_t;
    float anim_t;
    float transition;
    float attack_t;  // caballo o cara: segundos atacando; negativo, desde que acabo
    float far_train; // avance por la via del fondo; -1 = no esta
    uint8_t difficulty;
    uint8_t stage;
    uint8_t action;
    uint8_t vulnerable;
    uint8_t dead;
    uint8_t train_lights;
    uint16_t n_pieces;
    uint16_t full_cars; // bit i: el vagon i lleva pasajeros
    ClownPiece pieces[CLOWN_MAX_PIECES];
};
static_assert(sizeof(ClownView) == 56 + 36 * CLOWN_MAX_PIECES, "FFI ClownView size mismatch");

// --- Baroness von Bon Bon (core/src/levels/baroness/view.rs) ---
constexpr size_t BARONESS_MAX_PIECES = 84;
// El clip de un `Animator` y sus segundos. `out`, del minijefe en turno: chicles, 1 mientras escupe; waffle, cuadros que
// llevan fuera los trozos en diagonal y los rectos (0 = dentro). En `lady`, 1 mientras esta asomada.
struct BaronessTrack
{
    float t;
    uint8_t clip;
    uint8_t out[2];
};
static_assert(sizeof(BaronessTrack) == 8, "FFI BaronessTrack size mismatch");
struct BaronessPiece
{
    float x;
    float y;
    float half_w;
    float half_h;
    float t;
    float vx;
    float vy;
    uint8_t kind;
    uint8_t variant;
    uint8_t lit; // encendida por su `HitFlash`
    uint8_t pink;
};
static_assert(sizeof(BaronessPiece) == 32, "FFI BaronessPiece size mismatch");

struct BaronessView
{
    float hp;
    float max_hp;
    float hit_flash;
    float boss_x;
    float boss_y;
    float boss_face; // 1 como el sprite; -1 espejado
    float boss_age;  // segundos desde que salio del castillo
    float clock;     // de pelea (negativo en las tarjetas)
    float scroll;    // de escenario corrido al perseguir
    float ko_t;
    float cane; // -1 = no esta
    float husk_face;
    float husk_turn;
    BaronessTrack castle;
    BaronessTrack lady;
    BaronessTrack mouth;
    BaronessTrack boss;
    float waffle[8][2];
    float marks[3]; // fraccion del avance en la que cae cada minijefe
    uint8_t difficulty;
    uint8_t stage;
    uint8_t gate;
    uint8_t action;
    uint8_t boss_id;
    uint8_t vulnerable;
    uint8_t dead;
    uint8_t order[3]; // los minijefes de esta pelea, en el orden en que salen
    uint16_t n_pieces;
    BaronessPiece pieces[BARONESS_MAX_PIECES];
};
static_assert(sizeof(BaronessView) == 2860, "FFI BaronessView size mismatch");

// --- El avion en los niveles sobre plane::fight (core/src/plane/view.rs). Se dibuja con render_plane.h ---
constexpr size_t PLANE_MAX_SHOTS = 23;
enum PlaneShotKind : uint8_t { PLANE_SHOT_NONE, PLANE_SHOT_EX, PLANE_SHOT_BOMB, PLANE_SHOT_BOOM, PLANE_SHOT_BOMB_EX };
enum PlaneFlag : uint8_t
{
    PLANE_SHRUNK = 1,
    PLANE_INVULNERABLE = 2,
    PLANE_DEAD = 4,
    PLANE_FIRING = 8,
    PLANE_HIDDEN = 16,
};

struct PlaneShot
{
    float x;
    float y;
    float t;
    float rot; // grados, contra reloj
    uint8_t kind;
    uint8_t _pad[3];
};
static_assert(sizeof(PlaneShot) == 20, "FFI PlaneShot size mismatch");

struct PlaneView
{
    float x;
    float y;
    float rot;
    float scale;
    float anim_t;
    float dead_t;
    float super_x;
    float super_y;
    float super_t;
    float super_boom;
    uint32_t pea_shrunk; // bit i: bullets[i] es el peashot encogido
    uint32_t pea_var_lo; // variante de cada peashot: 0 A, 1 B, 2 C
    uint32_t pea_var_hi;
    uint32_t psfx;
    uint8_t anim;
    uint8_t flags;
    uint8_t super_phase; // 0 sin super, 1 entrada, 2 cuenta atras, 3 explosion
    int8_t dir_x;
    int8_t dir_y;
    uint8_t _pad[3];
    PlaneShot shots[PLANE_MAX_SHOTS];
};
static_assert(sizeof(PlaneView) == 64 + 20 * PLANE_MAX_SHOTS, "FFI PlaneView size mismatch");

// --- Tutorial de avion (core/src/levels/shmup_tutorial/view.rs) ---
struct ShmupTutView
{
    PlaneView plane;
    float target_x[2]; // las dos esferas
    float target_y[2];
    float exit_x; // el letrero de salida
    float exit_y;
    float cam_x;
    float cam_y;
    uint8_t pink;       // la esfera rosa encendida
    uint8_t paper;      // cuadro del plano: 0 a 36 mientras se abre y 37 a 45 en bucle (STUT_PAPER)
    uint8_t paper_next; // el que le sigue
    uint8_t in_exit;    // se puede aceptar la salida
};
static_assert(sizeof(ShmupTutView) == sizeof(PlaneView) + 36, "FFI ShmupTutView size mismatch");

// --- Titeres (core/src/rig/mod.rs) ---
struct SpriteDraw
{
    float quad[8]; // esquinas en el mundo: arriba izquierda, arriba derecha, abajo derecha, abajo izquierda
    uint16_t src[4];
    int16_t z; // menor = mas atras; el jugador va en 0
    uint16_t page;
    uint8_t alpha;
    bool flash;
    bool additive;
    uint8_t _pad;
};
static_assert(sizeof(SpriteDraw) == 48, "FFI SpriteDraw size mismatch");

// --- Djimmi the Great (core/src/levels/djimmi/view.rs) ---
constexpr size_t DJIMMI_MAX_PIECES = 67;
constexpr int DJIMMI_COLUMNS = 4, DJIMMI_PYRAMIDS = 3;
enum DjimmiStage : uint8_t
{
    DJIMMI_INTRO, DJIMMI_TREASURE, DJIMMI_TREASURE_EXIT, DJIMMI_PILLARS, DJIMMI_COFFIN, DJIMMI_COFFIN_EXIT,
    DJIMMI_TO_PUPPET, DJIMMI_MORPH, DJIMMI_MARIONETTE, DJIMMI_PUPPET_LEAVE, DJIMMI_GIANT_INTRO, DJIMMI_GIANT, DJIMMI_DEAD
};
// anim::Clip y los clips del sarcofago, el goop, el sombrero y el titere pequeno.
enum DjimmiClip : uint8_t
{
    DJIMMI_HIDDEN, DJIMMI_WAIT, DJIMMI_APPEAR, DJIMMI_APPEAR_END, DJIMMI_IDLE, DJIMMI_CHEST_IN, DJIMMI_CHEST_IDLE,
    DJIMMI_SKULL_SPIT, DJIMMI_CHEST_OUT, DJIMMI_MEDITATE, DJIMMI_HEAD_TURN, DJIMMI_HEAD_ROLL, DJIMMI_MORPHING,
    DJIMMI_PUPPET_IN, DJIMMI_PUPPET_IDLE, DJIMMI_AIM_IN, DJIMMI_AIM, DJIMMI_AIM_OUT, DJIMMI_PUPPET_DEATH,
    DJIMMI_HAND_PUPPET, DJIMMI_HAND_PUPPET_LOOP, DJIMMI_GIANT_IN, DJIMMI_GIANT_SETTLE, DJIMMI_GIANT_IDLE,
    DJIMMI_GIANT_ATTACK, DJIMMI_GIANT_DEATH, DJIMMI_CLIPS
};
enum DjimmiTomb : uint8_t
{
    DJIMMI_TOMB_OFF, DJIMMI_TOMB_FALLING, DJIMMI_TOMB_LAND, DJIMMI_TOMB_OPEN, DJIMMI_TOMB_LOOP, DJIMMI_TOMB_CLOSE,
    DJIMMI_TOMB_CRY
};
enum DjimmiGoop : uint8_t
{
    DJIMMI_GOOP_OFF, DJIMMI_GOOP_IN, DJIMMI_GOOP_IDLE, DJIMMI_GOOP_ATTACK, DJIMMI_GOOP_DEATH
};
enum DjimmiHat : uint8_t { DJIMMI_HAT_IDLE, DJIMMI_HAT_IN, DJIMMI_HAT_ATTACK, DJIMMI_HAT_BOIL, DJIMMI_HAT_OUT };
enum DjimmiTiny : uint8_t
{
    DJIMMI_TINY_IN, DJIMMI_TINY_DANCE, DJIMMI_TINY_WARN_UP, DJIMMI_TINY_WARN_DOWN, DJIMMI_TINY_AIM, DJIMMI_TINY_SHOOT,
    DJIMMI_TINY_TURN_DOWN, DJIMMI_TINY_TURN_UP, DJIMMI_TINY_DEATH, DJIMMI_TINY_DEAD
};
// DjimmiPiece::kind
enum DjimmiKind : uint8_t
{
    DJIMMI_GEM = 1, DJIMMI_GEM_BIG, DJIMMI_CAT, DJIMMI_SKULL, DJIMMI_GHOST, DJIMMI_STREAM, DJIMMI_CHILD, DJIMMI_EYE,
    DJIMMI_TINY_SHOT,
    DJIMMI_SWORD = 16, DJIMMI_SPHINX, DJIMMI_HALF, DJIMMI_MUMMY, DJIMMI_RING,
    DJIMMI_HEAD_POP = 40, DJIMMI_MUMMY_POP, DJIMMI_STREAM_TAIL
};

struct DjimmiPiece
{
    float x;
    float y;
    float vx;
    float vy;
    float angle; // radianes
    float t;
    uint8_t kind;
    uint8_t look;
    uint8_t pink;
    uint8_t flash;
};
static_assert(sizeof(DjimmiPiece) == 28, "FFI DjimmiPiece size mismatch");

struct DjimmiColumn
{
    float x;
    float saw_x;
    float saw_y;
    uint8_t on;
    uint8_t saw;
    uint8_t heads; // bit i: el bloque i (0 = arriba) es una cabeza
    uint8_t alive;
    uint8_t look;
    uint8_t _pad[3];
};
static_assert(sizeof(DjimmiColumn) == 20, "FFI DjimmiColumn size mismatch");

struct DjimmiPyramid
{
    float x;
    float y;
    float beam_t; // < 0 = ojo cerrado
};

struct DjimmiView
{
    float x;
    float y;
    float clip_t;
    float alpha;
    float carpet_x;
    float carpet_y;
    float carpet_alpha;
    float smoke_t;
    float spiral_t;
    float spiral_out;
    float hands_t;
    float orbit_t;
    float beam_warning;
    float beam_time;
    float hiero_y;
    float brick_y;
    float wall_speed;
    float tomb_x;
    float tomb_y;
    float tomb_t;
    float goop_x;
    float goop_y;
    float goop_t;
    float hat_x;
    float hat_y;
    float hat_t;
    float tiny_x;
    float tiny_y;
    float tiny_t;
    float hp;
    float max_hp;
    float hit_flash;
    float thresholds[3];
    float stage_t;
    uint8_t stage;
    uint8_t clip;
    uint8_t tomb;
    uint8_t goop;
    uint8_t hat_on;
    uint8_t hat;
    uint8_t tiny_on;
    uint8_t tiny;
    uint8_t tiny_look;
    uint8_t tiny_flip;
    uint8_t tiny_flash;
    uint8_t skipped;
    uint8_t died_in;
    uint8_t dead;
    uint8_t n_pieces;
    uint8_t _pad;
    DjimmiPyramid pyramids[DJIMMI_PYRAMIDS];
    DjimmiColumn columns[DJIMMI_COLUMNS];
    PlaneView plane;
    DjimmiPiece pieces[DJIMMI_MAX_PIECES];
};
static_assert(sizeof(DjimmiView) == 276 + sizeof(PlaneView) + 28 * DJIMMI_MAX_PIECES, "FFI DjimmiView size mismatch");

// --- Wally Warbles (core/src/levels/wally/view.rs) ---
constexpr size_t WALLY_MAX_PIECES = 80;

// anim::Clip
enum WallyClip : uint8_t
{
    WALLY_INTRO_LOOP, WALLY_INTRO, WALLY_IDLE, WALLY_BLINK, WALLY_SPIT, WALLY_LASERS, WALLY_WHISTLE, WALLY_FEATHERS_IN,
    WALLY_FEATHERS, WALLY_FEATHERS_OUT, WALLY_PANT, WALLY_PANT_OUT, WALLY_DEATH, WALLY_BED_IDLE, WALLY_BED_NINE,
    WALLY_BED_MIDDLE, WALLY_BED_END, WALLY_DUMP_IN, WALLY_DUMP, WALLY_DUMP_POST, WALLY_DUMP_OUT, WALLY_HEART_IN,
    WALLY_HEART_LOOP, WALLY_HEART_OUT, WALLY_BED_DEATH, WALLY_CLIPS
};
enum WallyForm : uint8_t { WALLY_HOUSE, WALLY_FALLING, WALLY_GONE, WALLY_REVIVING, WALLY_STRETCHER };
enum WallySon : uint8_t { WALLY_SON_OFF, WALLY_SON_ALIVE, WALLY_SON_DYING, WALLY_SON_LEAVING };
enum WallySonClip : uint8_t { WALLY_SON_FLY, WALLY_SON_TURN, WALLY_SON_SHOOT, WALLY_SON_DIE };

// shots::Kind, los de view.rs y fx::FxKind
enum WallyPieceKind : uint8_t
{
    WALLY_EGG = 1, WALLY_SHELL, WALLY_FEATHER, WALLY_LASER, WALLY_SON_LASER, WALLY_PILL, WALLY_PINK_PILL, WALLY_HALF_A,
    WALLY_HALF_B, WALLY_APPLE, WALLY_BOOT, WALLY_FISH, WALLY_PINK_BOOT, WALLY_HEART_SHOT,
    WALLY_BIRD = 32, WALLY_ORBIT_EGG, WALLY_ORBIT_POP,
    WALLY_EGG_BREAK = 40, WALLY_CANNON, WALLY_HEART_PUFF, WALLY_BIRD_POP, WALLY_PINK_POP,
    WALLY_SMOKE_BACK, WALLY_SMOKE_FRONT
};

struct WallyPiece
{
    float x; // transform: el pivote del sprite
    float y;
    float vx;
    float vy;
    float t;
    uint8_t kind;
    uint8_t look; // numero fijo de la pieza, para elegir dibujo o giro
    uint8_t pink;
    uint8_t flash;
};
static_assert(sizeof(WallyPiece) == 24, "FFI WallyPiece size mismatch");

struct WallyView
{
    float x;
    float y;
    float clip_t;
    float nurse_t[2];
    float nurse_lift;
    float son_x;
    float son_y;
    float son_clip_t;
    float heart_x;
    float heart_y;
    float heart_scale;
    float heart_t;
    float mouth_t; // segundos desde que el corazon abrio la boca; < 0 = cerrada
    float hp;
    float max_hp;
    float hit_flash;
    uint8_t difficulty;
    uint8_t stage;
    uint8_t form;
    uint8_t clip;
    uint8_t nurse_throws; // bit 0 la izquierda, bit 1 la derecha
    uint8_t son;
    uint8_t son_clip;
    uint8_t son_faces_right;
    uint8_t heart_on;
    uint8_t heart_faces_right;
    uint8_t dead;
    uint8_t n_pieces;
    PlaneView plane;
    WallyPiece pieces[WALLY_MAX_PIECES];
};
static_assert(sizeof(WallyView) == 80 + sizeof(PlaneView) + 24 * WALLY_MAX_PIECES, "FFI WallyView size mismatch");

// --- Grim Matchstick (core/src/levels/grim/view.rs) ---
constexpr size_t GRIM_MAX_PIECES = 83;

// anim::Clip
enum GrimClip : uint8_t
{
    GRIM_INTRO, GRIM_IDLE, GRIM_PEASHOT_IN, GRIM_PEASHOT_IDLE, GRIM_PEASHOT_OUT, GRIM_METEOR_START, GRIM_METEOR_LOOP,
    GRIM_METEOR_END, GRIM_METEOR_ATTACK, GRIM_METEOR_BACK, GRIM_METEOR_OUT, GRIM_SIDE_FLY, GRIM_SIDE_LAND,
    GRIM_SIDE_MAIN, GRIM_SIDE_BURN, GRIM_HEADS, GRIM_HEADS_BURN, GRIM_GROW
};
enum GrimTongue : uint8_t { GRIM_TONGUE_HIDDEN, GRIM_TONGUE_OUT, GRIM_TONGUE_HELD, GRIM_TONGUE_BACK };
// marchers::BREATH_* y SMOKE_*
enum GrimBreath : uint8_t
{
    GRIM_BREATH_IDLE, GRIM_BREATH_START, GRIM_BREATH_FIRE, GRIM_BREATH_FADE, GRIM_BREATH_END,
    GRIM_SMOKE_START, GRIM_SMOKE_LOOP, GRIM_SMOKE_FADE, GRIM_SMOKE_END
};
enum GrimShot : uint8_t { GRIM_NO_SHOT, GRIM_LOW_SHOT_UP, GRIM_LOW_SHOT_DOWN, GRIM_TOP_SHOT_UP, GRIM_TOP_SHOT_DOWN };
enum GrimFlame : uint8_t { GRIM_FLAME_OFF, GRIM_FLAME_ON, GRIM_FLAME_OUT };
enum GrimPieceKind : uint8_t
{
    GRIM_CLOUD = 1, GRIM_METEOR, GRIM_RING, GRIM_TAIL, GRIM_MARCHER, GRIM_FIREBALL, GRIM_SPARK
};

struct GrimPiece
{
    float x, y; // transform del prefab
    float vx, vy;
    float t;     // segundos dentro de su clip
    float scale; // en x; negativa = volteado
    uint8_t kind;
    uint8_t state; // nube: dibujo * 4 + (arriba, se hunde, abajo, vuelve); fuego: su clip; bola: 1 = revienta
    uint8_t pink;
    uint8_t _pad;
};
static_assert(sizeof(GrimPiece) == 28, "FFI GrimPiece size mismatch");

struct GrimView
{
    float x, y;
    float hp, max_hp;
    float hit_flash;
    float clip_t;               // negativo: aun no aparece
    float eyes_t;               // rayos de los ojos; negativo = apagados
    float dash_x, dash_y, dash_t; // silueta que cruza al fondo; dash_t negativo = no esta
    float tongue_t;
    float breath_t;
    float heads_t;
    float shot_t;
    float torch_t;
    float flame_t;
    float spit_x, spit_y, spit_t; // saliva; spit_t negativo = no hay
    float storm;                // segundos de tormenta; negativo = de dia
    float scroll;               // integral de DragonLevel.SPEED
    uint8_t difficulty;
    uint8_t stage; // 0 derecha, 1 desfile, 2 tres cabezas
    uint8_t dead;
    uint8_t clip;
    uint8_t tongue;
    uint8_t breath;
    uint8_t shot;
    uint8_t torch; // heads::TorchStep: 0 espera, 1..9 los clips de la cabeza de en medio
    uint8_t flame;
    uint8_t n_pieces;
    GrimPiece pieces[GRIM_MAX_PIECES];
};
static_assert(sizeof(GrimView) == 2420, "FFI GrimView size mismatch");

// --- Rumor Honeybottoms (core/src/levels/bee/view.rs) ---
constexpr size_t BEE_MAX_PLATFORMS = 48;
constexpr size_t BEE_MAX_PIECES = 80;
constexpr size_t BEE_MAX_FX = 32;
constexpr size_t BEE_HIVE_GROUPS = 4;
enum BeePieceKind : uint8_t
{
    BEE_BOMB, BEE_BOMB_BIT, BEE_GRUNT, BEE_BRIEFCASE, BEE_TRIANGLE, BEE_SEED, BEE_FOLLOWER, BEE_SPIT, BEE_BOLT,
    BEE_SAW,
};
struct BeePiece
{
    float x;
    float y;
    float r;
    float h;
    float angle;
    uint16_t t;
    uint8_t kind;
    uint8_t pink;
    uint8_t facing;
    uint8_t flash;
    uint8_t _pad[2];
};
static_assert(sizeof(BeePiece) == 28, "FFI BeePiece size mismatch");

struct BeePlatform
{
    float x;
    float y;
    float half_w;
};
static_assert(sizeof(BeePlatform) == 12, "FFI BeePlatform size mismatch");

// Explosion, estela o humo (`kind`: 1 bomba, 2 obrera, 3 estela de cadena, 4 de turbina, 5 humo).
struct BeeFx
{
    float x;
    float y;
    uint16_t t;
    uint8_t kind;
    uint8_t variant;
};
static_assert(sizeof(BeeFx) == 12, "FFI BeeFx size mismatch");

struct BeeView
{
    uint8_t phase;
    uint8_t n_platforms;
    uint8_t n_pieces;
    uint8_t dead;
    float cam_x;
    float scroll_speed;
    float guard_x;
    float guard_y;
    float guard_side;
    uint16_t guard_t;
    uint8_t guard_step;
    uint8_t queen_act;
    float queen_x;
    float queen_y;
    float queen_side;
    uint16_t queen_t;
    uint8_t queen_attack;
    uint8_t body_on;
    float body_y;
    uint8_t head_on;
    uint8_t plane_flight;
    uint8_t plane_right;
    uint8_t pylons; // alas que disparan: bit 0 izquierda, bit 1 derecha
    float plane_x;
    float plane_y;
    float head_y;
    uint16_t plane_t;
    uint16_t ko_t;
    uint16_t head_t;
    uint8_t head_clip; // chain::HeadClip
    uint8_t spits_left; // veces que aun va a escupir (255 = sin fin)
    float travel;
    float mid_y;
    uint8_t mid;
    uint8_t mid_flip;
    uint8_t n_fx;
    uint8_t _pad;
    float hive_y[BEE_HIVE_GROUPS];
    uint8_t hive[BEE_HIVE_GROUPS];
    BeePlatform platforms[BEE_MAX_PLATFORMS];
    BeePiece pieces[BEE_MAX_PIECES];
    BeeFx fx[BEE_MAX_FX];
};
static_assert(sizeof(BeeView) == 104 + 12 * (BEE_MAX_PLATFORMS + BEE_MAX_FX) + 28 * BEE_MAX_PIECES,
              "FFI BeeView size mismatch");

// --- Captain Brineybeard (core/src/levels/pirate/view.rs) ---
constexpr size_t PIRATE_N_DOGS = 6;
constexpr size_t PIRATE_N_BULLETS = 8;
constexpr size_t PIRATE_N_BALLS = 4;
constexpr size_t PIRATE_N_SHOTS = 6;
constexpr size_t PIRATE_N_BLOBS = 24;
constexpr size_t PIRATE_N_FX = 40;
// PirateFxView::kind
constexpr uint32_t PIRATE_FX_MUZZLE = 1;
constexpr uint32_t PIRATE_FX_WHISTLE = 2;
constexpr uint32_t PIRATE_FX_CANNON_SMOKE = 3;
constexpr uint32_t PIRATE_FX_BULLET_DIE = 4;
constexpr uint32_t PIRATE_FX_PINK_DIE = 5;
constexpr uint32_t PIRATE_FX_BUBBLE_DIE = 6;
constexpr uint32_t PIRATE_FX_INK_DIE = 7;
constexpr uint32_t PIRATE_FX_DOG_SPLASH = 8;
constexpr uint32_t PIRATE_FX_DOG_BOOM = 9;
constexpr uint32_t PIRATE_FX_BARREL_DUST = 10;
constexpr uint32_t PIRATE_FX_SPLAT_SMALL = 11;
constexpr uint32_t PIRATE_FX_SPLAT_LARGE = 12;
struct PirateShot
{
    float x;
    float y;
    uint32_t kind;
    uint32_t skin; // cual de los tres dibujos lleva
    float angle;   // angulo fijo de la velocidad en grados (balas de la pistola)
};
static_assert(sizeof(PirateShot) == 20, "FFI PirateShot size mismatch");

struct PirateDog
{
    float x;
    float y;
    uint32_t stage;
    uint32_t t;
    uint32_t lit; // `HitFlash` encendido en este cuadro
};
static_assert(sizeof(PirateDog) == 20, "FFI PirateDog size mismatch");

struct PirateFxView
{
    float x;
    float y;
    uint32_t kind;
    uint32_t variant;
    int32_t t;
};
static_assert(sizeof(PirateFxView) == 20, "FFI PirateFxView size mismatch");

struct PirateView
{
    float bob;
    float pirate_lift;
    uint32_t pirate_present;
    uint32_t pirate_clip; // `P_*` de render_pirate_cast.h
    uint32_t pirate_clip_t;
    uint32_t boat_stage;
    uint32_t boat_t;
    uint32_t cannon_t;
    uint8_t uvula_on;
    bool squid_lit; // `HitFlash` encendido en este cuadro
    bool shark_lit;
    uint8_t _pad;
    float uvula_x;
    float uvula_y;
    float beam_half;
    float barrel_x;
    float barrel_y;
    uint32_t barrel_stage;
    uint32_t barrel_t;
    uint32_t shark_stage;
    uint32_t shark_t;
    float shark_fin_x;
    float shark_x;
    uint32_t squid_stage;
    uint32_t squid_t;
    float squid_x;
    float squid_y;
    float ink;
    uint32_t scope_t;
    uint32_t ko;
    uint32_t fly_t;
    uint32_t uvula_t;
    uint32_t beam_t;
    uint32_t beam_end_t;
    uint32_t shark_hurry;
    float shark_root;
    uint32_t coming; // 1 pulpo, 2 tiburon, 3 perros, 4 el barco, 5 la risa (en las tarjetas), 0 nada
    PirateDog dogs[PIRATE_N_DOGS];
    PirateShot bullets[PIRATE_N_BULLETS];
    PirateShot balls[PIRATE_N_BALLS];
    PirateShot shots[PIRATE_N_SHOTS];
    PirateShot blobs[PIRATE_N_BLOBS];
    PirateFxView fx[PIRATE_N_FX];
};
static_assert(sizeof(PirateView) == 1896, "FFI PirateView size mismatch");

// --- Werner Werman (core/src/levels/mouse/view.rs) ---
constexpr size_t MOUSE_MAX_SPRITES = 90;
constexpr uint16_t MOUSE_NEVER = 0xFFFF; // reloj de algo que no pasa
enum MouseSpriteKind : uint8_t
{
    MOUSE_NONE, MOUSE_SAW, MOUSE_GHOST, MOUSE_SPRING, MOUSE_CHERRY, MOUSE_CATAPULT_BALL, MOUSE_GHOST_BALL, MOUSE_DEBRIS,
    MOUSE_FX,
};
struct MouseSprite
{
    float x;
    float y;
    float angle; // grados
    uint16_t t;  // cuadros en su clip
    uint8_t kind;
    uint8_t state;
    uint8_t variant;
    uint8_t pink;
    uint8_t flash;
    uint8_t _pad;
};
static_assert(sizeof(MouseSprite) == 20, "FFI MouseSprite size mismatch");

struct MouseView
{
    float hp;
    float max_hp;
    float hit_flash;
    float thresholds[2];
    float can_x;
    float can_y;
    float can_scale;
    float catapult_y;
    float broken_x;
    float broken_scale;
    float rat_y;
    float flame_x[2];
    float flame_y[2];
    float flame_scale;
    float head_x; // dentro de HeadRoot, cuyo scale.x es head_flip
    float head_y;
    float head_angle;
    float head_flip;
    float paw_x;
    float peek_angle;
    uint16_t can_t;
    uint16_t top_t;
    uint16_t scissor_t;
    uint16_t rat_t;
    uint16_t flame_t;
    uint16_t cat_t;
    uint16_t head_t;
    uint16_t paw_t;
    uint16_t tail_t;
    uint16_t hop_t;
    uint16_t shelf_t;
    uint16_t peek_t;
    uint16_t ko_t;
    uint16_t clock;
    uint8_t difficulty;
    uint8_t stage; // 0 lata, 1 revienta, 2 lata rota, 3 la van a comer, 4 gato
    uint8_t dead;
    uint8_t can_clip;
    uint8_t top_clip;
    uint8_t wheel;
    uint8_t scissor_up;
    uint8_t parked;
    uint8_t rat_clip;
    uint8_t flame_step;
    uint8_t head_clip;
    uint8_t blinking;
    uint8_t paw_clip;
    uint8_t paw_left;
    uint8_t tail;
    uint8_t peek_side;
    uint8_t n_sprites;
    uint8_t _pad[3];
    MouseSprite sprites[MOUSE_MAX_SPRITES];
};
static_assert(sizeof(MouseView) == 140 + 20 * MOUSE_MAX_SPRITES, "FFI MouseView size mismatch");

// --- Dr. Kahl's Robot (core/src/levels/robot/view.rs) ---
enum RobotPieceKind : uint8_t
{
    ROBOT_PIECE_NONE, ROBOT_BOLT, ROBOT_NUT, ROBOT_TWISTY_SHOT, ROBOT_BOMB, ROBOT_BLAST, ROBOT_SHOTBOT, ROBOT_ORB,
    ROBOT_ORB_LASER, ROBOT_GEM, ROBOT_BLOCK
};
enum RobotStage : uint8_t { ROBOT_GIANT, ROBOT_FALLING, ROBOT_HELI, ROBOT_INVENTOR };
constexpr size_t ROBOT_MAX_PIECES = 200;
struct RobotPiece
{
    uint8_t kind;
    uint8_t pink;
    uint8_t variant;
    uint8_t extra;
    float x;
    float y;
    float deg;
    uint32_t age;
};
static_assert(sizeof(RobotPiece) == 20, "FFI RobotPiece size mismatch");

struct RobotView
{
    uint8_t stage;
    uint8_t head_alive;
    uint8_t chest_alive;
    uint8_t hatch_alive;
    uint8_t heart_out;
    uint8_t arms;
    uint8_t laser_warn;
    uint8_t laser_on;
    uint8_t heli_on;
    uint8_t inventor_step;
    uint8_t gem_color;
    uint8_t n_pieces;
    uint8_t arms_step;
    uint8_t target;
    uint8_t wave_left;
    uint8_t heart_broken;
    uint32_t t;
    uint32_t frame;
    uint32_t dead_t;
    uint32_t laser_t;
    uint32_t cannon_t;
    uint32_t head_dead_t;
    uint32_t chest_dead_t;
    uint32_t hatch_dead_t;
    uint32_t hatch_open_t;
    uint32_t hatch_close_t;
    uint32_t orb_in;
    uint32_t hatch_in;
    uint32_t heart_t;
    uint32_t arms_t;
    uint32_t inv_t;
    float root_x;
    float head_x;
    float head_y;
    float heart_x;
    float heart_y;
    float laser_deg;
    float arms_x;
    float arms_y;
    float heli_x;
    float heli_y;
    float heli_dir;
    float cam_y;
    PlaneView plane;
    RobotPiece pieces[ROBOT_MAX_PIECES];
};
static_assert(sizeof(RobotView) == 124 + sizeof(PlaneView) + 20 * ROBOT_MAX_PIECES, "FFI RobotView size mismatch");

// --- Sally Stageplay (core/src/levels/sally/view.rs) ---
constexpr size_t SALLY_MAX_PIECES = 49;
struct SallyPiece
{
    float x;
    float y;
    float half_w;
    float half_h;
    float vx;
    float vy;
    float t;
    uint8_t kind;
    uint8_t state;
    uint8_t pink;
    uint8_t warning;
};
static_assert(sizeof(SallyPiece) == 32, "FFI SallyPiece size mismatch");

struct SallyView
{
    float x;
    float y;
    float face;
    float clip_t;
    float hp;
    float max_hp;
    float hit_flash;
    float angel_x;
    float angel_y;
    float angel_t;
    float husband_x;
    float husband_y;
    float groom_x;
    float cupid_y[2];
    float chandelier_t;
    float curtain;
    float stage_t;
    float attack_t;
    float husband_wait;
    float sign_drop;
    float opening;      // segundos desde que sube el telon del acto 1 (bajo cero = cerrado)
    float groom_t, warn_t;
    float thresholds[3];
    uint8_t difficulty;
    uint8_t stage;
    uint8_t secret;
    uint8_t vulnerable;
    uint8_t dead;
    uint8_t sally_visible;
    uint8_t clip;
    uint8_t angel_phase;
    uint8_t angel_attack;
    uint8_t husband_on;
    uint8_t groom;
    uint8_t moved;
    uint8_t sign;
    uint16_t n_pieces;
    SallyPiece pieces[SALLY_MAX_PIECES];
};
static_assert(sizeof(SallyView) == 124 + 32 * SALLY_MAX_PIECES, "FFI SallyView size mismatch");

// --- Cala Maria (core/src/levels/mermaid/view.rs) ---
constexpr size_t MERMAID_MAX_PIECES = 70;
struct MermaidPiece
{
    float x;
    float y;
    float half_w;
    float half_h;
    float vx;
    float vy;
    float t;
    uint8_t kind;
    uint8_t pink;
    uint8_t flash;
    uint8_t variant;
};
static_assert(sizeof(MermaidPiece) == 32, "FFI MermaidPiece size mismatch");

struct MermaidView
{
    float x;
    float y;
    float act_t;
    float merdusa_x;
    float merdusa_y;
    float merdusa_t;
    float head_x;
    float head_y;
    float head_t;
    float body_x;
    float body_y;
    float seahorse_x;
    float seahorse_y;
    float seahorse_t;
    float turtle_x;
    float turtle_y;
    float turtle_t;
    float coral_scroll;
    float queen_pt;
    float turtle_wait;
    float body_t;
    float stone;
    float hp;
    float max_hp;
    float hit_flash;
    float cam_y;
    uint8_t difficulty;
    uint8_t stage;
    uint8_t queen_act;
    uint8_t fish;
    uint8_t merdusa_act;
    uint8_t head_act;
    uint8_t head_attack;
    uint8_t body_on;
    uint8_t seahorse_st;
    uint8_t spray_on;
    uint8_t turtle_st;
    uint8_t turtle_shooting;
    uint8_t zapping;
    uint8_t dead;
    uint8_t n_pieces;
    uint8_t queen_phase;
    uint8_t seahorse_flash;
    uint8_t turtle_flash;
    uint8_t _pad[2];
    PlaneView plane;
    MermaidPiece pieces[MERMAID_MAX_PIECES];
};
static_assert(sizeof(MermaidView) == 648 + MERMAID_MAX_PIECES * sizeof(MermaidPiece), "FFI MermaidView size mismatch");

// --- Phantom Express (core/src/levels/train/view.rs) ---
constexpr size_t TRAIN_MAX_PIECES = 79;
struct TrainPiece
{
    float x;
    float y;
    float half_w;
    float half_h;
    float vx;
    float vy;
    float t;
    uint8_t kind;
    uint8_t state;
    uint8_t flags; // TRAIN_PINK..TRAIN_LIT
    uint8_t _pad;
};
enum : uint8_t { TRAIN_PINK = 1, TRAIN_WARNING = 2, TRAIN_MIRROR = 4, TRAIN_LIT = 8 };
static_assert(sizeof(TrainPiece) == 32, "FFI TrainPiece size mismatch");

constexpr size_t TRAIN_N_FX = 12;
struct TrainFx
{
    float x;
    float y;
    float t;
    uint8_t kind; // `FxKind` de core/src/levels/train/fx.rs
    uint8_t flags; // TRAIN_FX_FLIP_X
    uint8_t _pad[2];
};
enum : uint8_t { TRAIN_FX_FLIP_X = 1 };
static_assert(sizeof(TrainFx) == 16, "FFI TrainFx size mismatch");

struct TrainView
{
    float cart_x;
    float cart_y;
    float engine_x;
    float hp;
    float max_hp;
    float hit_flash;
    float clock;
    float between_t;
    float train_x;
    float attack_t;
    float cannon_t;
    float cart_t;
    float since_hit;
    uint8_t stage;
    uint8_t difficulty;
    uint8_t between;
    uint8_t valves_on;
    uint8_t engine_on;
    uint8_t dead;
    uint8_t n_pieces;
    uint8_t cannon;
    uint8_t _pad[3];
    TrainFx fx[TRAIN_N_FX];
    TrainPiece pieces[TRAIN_MAX_PIECES];
};
static_assert(sizeof(TrainView) == 64 + 16 * TRAIN_N_FX + 32 * TRAIN_MAX_PIECES, "FFI TrainView size mismatch");

// --- Funfair Fever (core/src/levels/circus/view.rs) ---
constexpr size_t CIRCUS_MOVERS = 14;
constexpr size_t CIRCUS_DUNKS = 12;
constexpr size_t CIRCUS_EN_MAX = 100;
// ForestEnemySprite.kind (CK_*) y lo que lleva `anim` en cada uno; sin nota, el estado del Animator.
enum CircusKind : uint8_t
{
    CIRCUS_BELL,         // 1 = suena
    CIRCUS_RUNNER,
    CIRCUS_BALL,
    CIRCUS_BALLOON,      // 0 nino, 1 nina, 2 rosa + CIRCUS_BALLOON_DYING
    CIRCUS_MAGICIAN,     // CIRCUS_MAGICIAN_DEAD: murio a la vista
    CIRCUS_CANNON,       // 0 quieto, 1..3 boca que dispara, 4 muerto
    CIRCUS_POLE_BOT,
    CIRCUS_PRETZEL,
    CIRCUS_ARCADE,
    CIRCUS_ARCADE_INTRO, // bala de adorno que sube
    CIRCUS_HOTDOG,       // 0 esperando, 1 baila, 2 muere
    CIRCUS_BALLOON_SHOT,
    CIRCUS_CANNON_SHOT,  // 0 rosa, 1 verde, 2 naranja + 16 si es el dibujo B
    CIRCUS_MAGIC_SHOT,
    CIRCUS_ARCADE_SHOT,  // 1 = se rompe
    CIRCUS_HOTDOG_SHOT,  // 0 ketchup, 1 mostaza, 2 pepinillo + 16 si sale por la derecha
    CIRCUS_KINDS
};
constexpr uint8_t CIRCUS_BALLOON_DYING = 16, CIRCUS_MAGICIAN_DEAD = 4;
enum CircusDunkState : uint8_t { CIRCUS_DUNK_UP, CIRCUS_DUNK_HIT, CIRCUS_DUNK_DOWN, CIRCUS_DUNK_RAISE };
constexpr float CIRCUS_DUNK_SPIN = 1.0f;              // CircusPlatformingLevelDunkPlatform.targetSpin
constexpr uint32_t CIRCUS_SFX_BLAST = 1u << 21;       // CircusEnemyView.sfx: explosion del canon (<< 1 maquina, << 2 puesto)
struct CircusView
{
    float cam_x, cam_y;
    float mover_x[CIRCUS_MOVERS]; // la ultima es la trampolin
    float mover_y[CIRCUS_MOVERS];
    float dunk_t[CIRCUS_DUNKS];    // tiempo en el estado
    float dunk_spin[CIRCUS_DUNKS]; // tiempo desde el golpe al blanco
    uint8_t dunk_state[CIRCUS_DUNKS];
    float tramp_bounce;            // tiempo del rebote (< 0: ninguno)
    float down_y;                  // suelo bajo el jugador (sombra)
    float clock;                   // tiempo de juego sin pausas desde que cargo la escena
    uint8_t tramp_sleep, coins, coin_events, exit_state, coin_count;
    uint8_t _pad[3];
};
static_assert(sizeof(CircusView) == 248, "FFI CircusView size mismatch");
struct CircusEnemyView
{
    uint32_t count, sfx;
    ForestEnemySprite items[CIRCUS_EN_MAX];
};
static_assert(sizeof(CircusEnemyView) == 8 + 40 * CIRCUS_EN_MAX, "FFI CircusEnemyView size mismatch");

// --- Funhouse Frazzle (core/src/levels/funhouse/view.rs y pieces.rs) ---
constexpr size_t FUNHOUSE_MAX_PIECES = 128;
// `act` de cada tipo esta explicado en pieces.rs, y los de FH_FX en enemies/fx.rs.
enum FunhouseKind : uint8_t
{
    FH_SWITCH = 1, FH_COIN, FH_DUCK, FH_CAR, FH_ROCKET, FH_JACK, FH_BOX, FH_BOX_EYE, FH_BOX_HEAD, FH_BOX_HAT, FH_BOX_SHOT,
    FH_CANNON, FH_CANNON_FACE, FH_STAR, FH_TUBA, FH_TUBA_FX, FH_NOTE, FH_WALL, FH_WALL_EYE, FH_WALL_HORN, FH_WALL_SIGN,
    FH_TONGUE, FH_KISS, FH_FX
};
struct FunhousePiece
{
    float x, y, t;     // transform en mundo y segundos en ese estado del Animator
    float sx, sy, rot; // escala con signo y grados antihorarios
    uint8_t kind, act, var, lit;
    uint16_t id, _pad; // `id` no cambia mientras sea el mismo objeto
};
static_assert(sizeof(FunhousePiece) == 32, "FFI FunhousePiece size mismatch");
struct FunhouseView
{
    float cam_x, cam_y, down_y;
    uint8_t gravity_reversed, wall_groups, coins, coin_events, exit_state, coin_count;
};
static_assert(sizeof(FunhouseView) == 20, "FFI FunhouseView size mismatch");
struct FunhouseEnemyView
{
    uint32_t count, sfx;
    FunhousePiece items[FUNHOUSE_MAX_PIECES];
};
static_assert(sizeof(FunhouseEnemyView) == 8 + 32 * FUNHOUSE_MAX_PIECES, "FFI FunhouseEnemyView size mismatch");

// --- Rugged Ridge (core/src/levels/mountain/view.rs) ---
constexpr size_t MOUNTAIN_MOVERS = 10;
constexpr size_t MOUNTAIN_COINS = 5;
constexpr size_t MOUNTAIN_SCALES = 3;
constexpr size_t MOUNTAIN_EN_MAX = 80;
// ForestEnemySprite.kind (MK_*) y lo que lleva `anim` en cada uno; sin nota, el estado del Animator (orden del core).
enum MountainKind : uint8_t
{
    MOUNTAIN_MINER,     // | MOUNTAIN_LOOK_*
    MOUNTAIN_ROPE,
    MOUNTAIN_PICKAXE,
    MOUNTAIN_SATYR,     // | MOUNTAIN_BIT en la capa Background
    MOUNTAIN_MUDMAN,    // | MOUNTAIN_BIT el grande
    MOUNTAIN_DRAGON,    // | MOUNTAIN_BIT el del costado
    MOUNTAIN_FIRE,      // 1 rosa
    MOUNTAIN_FLAMER,    // 0 Flame_Appear_Loop, 1 Flame_Appear, 2 Flame_Face
    MOUNTAIN_FAN,       // | MOUNTAIN_BIT con el viento encendido
    MOUNTAIN_WALL,
    MOUNTAIN_WALL_HEAD, // 0 nada, 1 Face_Idle, 2 Face_Attack, 3 Face_Death
    MOUNTAIN_OIL,       // 1 rosa; t = tiempo en Hit (< 0 volando)
    MOUNTAIN_CYCLOPS,   // 0 corre, 1 cae
    MOUNTAIN_SHADOW,    // sombra de un satiro: t = altura / 150
    MOUNTAIN_KINDS
};
constexpr uint8_t MOUNTAIN_BIT = 16, MOUNTAIN_LOOK_UP = 16, MOUNTAIN_LOOK_DOWN = 32;
// MountainView.lift_phase (machines::EL_*)
enum MountainLift : uint8_t { MOUNTAIN_LIFT_INIT, MOUNTAIN_LIFT_WAIT, MOUNTAIN_LIFT_SHAKE, MOUNTAIN_LIFT_UP, MOUNTAIN_LIFT_LOOP,
                              MOUNTAIN_LIFT_EASE, MOUNTAIN_LIFT_OFFSET, MOUNTAIN_LIFT_UNLOCK, MOUNTAIN_LIFT_DONE };
struct MountainView
{
    float cam_x, cam_y;
    float mover_x[MOUNTAIN_MOVERS];
    float mover_y[MOUNTAIN_MOVERS];
    float scroll_x, scroll_y, lift_speed, down_y;
    float coin_x[MOUNTAIN_COINS];
    float coin_y[MOUNTAIN_COINS];
    uint32_t giant_gone[2];
    uint32_t giant_events[2];
    uint8_t scale_state[MOUNTAIN_SCALES];
    uint8_t lift_phase, coins, coin_events, exit_state, coin_count;
};
static_assert(sizeof(MountainView) == 168, "FFI MountainView size mismatch");
struct MountainEnemyView
{
    uint32_t count, sfx;
    ForestEnemySprite items[MOUNTAIN_EN_MAX];
};
static_assert(sizeof(MountainEnemyView) == 8 + 40 * MOUNTAIN_EN_MAX, "FFI MountainEnemyView size mismatch");

// --- Perilous Piers (core/src/levels/harbour/view.rs) ---
constexpr size_t HARBOUR_SAG = 4;
constexpr size_t HARBOUR_EN_MAX = 80;
// ForestEnemySprite.kind (HK_*) y lo que lleva `anim` en cada uno; sin nota, el estado del Animator.
enum HarbourKind : uint8_t
{
    HARBOUR_BARNACLE,
    HARBOUR_URCHIN,   // estado + 16 si es de tipo B
    HARBOUR_CRAB,
    HARBOUR_FISH,     // letra A..D + 16 si Is1
    HARBOUR_KRILL,    // letra A..D + 16 * animacion (0 lenta, 1 rapida)
    HARBOUR_STAR,     // letra A..D
    HARBOUR_LOBSTER,
    HARBOUR_CLAM,
    HARBOUR_OCTOPUS,  // estado + HARBOUR_OCTOPUS_*
    HARBOUR_TENTACLE, // tipo A..C
    HARBOUR_BUOY,
    HARBOUR_ICEBERG,  // dibujo 1..3 (desde 0)
    HARBOUR_SHOT,     // 0 percebe, 1 almeja, 2 langosta
    HARBOUR_OCTO_SHOT,
    HARBOUR_KINDS
};
constexpr uint8_t HARBOUR_OCTOPUS_GEM = 16, HARBOUR_OCTOPUS_HIT = 32, HARBOUR_OCTOPUS_RIDE = 64, HARBOUR_OCTOPUS_END = 128;
constexpr uint8_t HARBOUR_RIDE_ON = 1, HARBOUR_RIDE_STRUCK = 2;    // HarbourView.ride
constexpr uint32_t HARBOUR_SFX_LOBSTER_BLAST = 1u << 17;           // HarbourEnemyView.sfx
struct HarbourView
{
    float cam_x, cam_y;
    float sag[HARBOUR_SAG]; // hundimiento de las cajas de x 13406, 14941, 3443 y 10893
    float down_y;           // suelo bajo el jugador (sombra)
    float clock;            // tiempo de juego sin pausas (agua, boyas, monedas...)
    float ride_speed;       // animator.speed del pulpo en "Idle"
    uint8_t coins, coin_events, exit_state, coin_count;
    uint8_t ride, pad[3];
};
static_assert(sizeof(HarbourView) == 44, "FFI HarbourView size mismatch");
struct HarbourEnemyView
{
    uint32_t count, sfx;
    ForestEnemySprite items[HARBOUR_EN_MAX];
};
static_assert(sizeof(HarbourEnemyView) == 8 + 40 * HARBOUR_EN_MAX, "FFI HarbourEnemyView size mismatch");

extern "C"
{
    void game_init(GameState *state, uint32_t seed);
    void game_init_devil(GameState *state, uint32_t seed);
    void game_init_slime(GameState *state, uint32_t seed);
    void game_init_frogs(GameState *state, uint32_t seed);
    int32_t frogs_view(const GameState *state, FrogsView *out);
    void game_init_flower(GameState *state, uint32_t seed);
    void game_init_blimp(GameState *state, uint32_t seed);
    void game_init_forest(GameState *state, uint32_t seed);
    int32_t forest_view(const GameState *state, ForestView *out);
    int32_t forest_enemy_view(const GameState *state, ForestEnemyView *out);
    void forest_camera(const GameState *state, float *out_x, float *out_y);
    uint32_t forest_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    void game_init_tree(GameState *state, uint32_t seed);
    int32_t tree_view(const GameState *state, TreeView *out);
    int32_t tree_enemy_view(const GameState *state, TreeEnemyView *out);
    uint32_t tree_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    void game_init_mausoleum(GameState *state, uint32_t seed);
    void game_init_mausoleum_2(GameState *state, uint32_t seed); // el de la isla 2
    void game_init_mausoleum_3(GameState *state, uint32_t seed); // el de la isla 3
    void mausoleum_set_already_cleared(GameState *state, uint8_t cleared);
    void mausoleum_set_talk(GameState *state, uint8_t won_before); // mausoleos ganados antes: elige lo que dice el caliz
    void mausoleum_confirm(GameState *state);
    int32_t mausoleum_view(const GameState *state, MausoleumView *out);
    void game_init_shmup_tutorial(GameState *state, uint32_t seed);
    void shmup_tutorial_confirm(GameState *state);
    int32_t shmup_tutorial_view(const GameState *state, ShmupTutView *out);
    void game_init_dice_gate(GameState *state, uint32_t seed);
    void dice_gate_set_state(GameState *state, uint8_t contracts_mask, uint8_t visited, uint8_t king_dice_gone);
    void dice_gate_set_world(GameState *state, uint8_t world);
    void dice_gate_confirm(GameState *state);
    int32_t dice_gate_view(const GameState *state, DiceGateView *out);
    // Forest Follies / Treetop Trouble: monedas ya guardadas (bit i = LevelCoin i), justo despues de game_init_*
    void platforming_set_saved_coins(GameState *state, uint8_t bits);
    int32_t platforming_is_pacifist(const GameState *state);
    int32_t platforming_intro_frame(const GameState *state); // -1 fuera del rotulo Run & Gun
    float platforming_exit_time(const GameState *state);
    void game_set_difficulty(GameState *state, uint8_t difficulty);
    void game_set_weapon(GameState *state, uint8_t primary, uint8_t secondary); // despues del init
    void game_set_charm(GameState *state, uint8_t charm);
    void game_set_one_hp(GameState *state); // modo 1 HP: una sola vida; despues de game_set_charm
    void game_bench_keep_alive(GameState *state); // solo CupheadLive: evita muerte en replay de benchmark
    void game_set_super(GameState *state, uint8_t super_art);
    int32_t game_super_beam_view(const GameState *state, SuperBeamView *out);
    int32_t game_super_arts_view(const GameState *state, SuperArtsView *out); // 1: hay algo que dibujar
    void game_set_plane_bomb(GameState *state, uint8_t unlocked);
    void game_switch_weapon(GameState *state);
    // Avion: (cambios << 8) | arma elegida (0 peashot, 1 bombas). -1 en los demas niveles.
    int32_t game_plane_weapon(const GameState *state);
    // Proyectiles activos de las armas no-Peashooter (core/src/weapons/view.rs), solo lectura. Devuelve cuantos escribio.
    int game_weapon_shots(const GameState *state, struct WeaponShotView *out, int max_out);
    // Eventos de sonido de las armas en este cuadro + loops activos (WSFX_*, core/src/weapons/sfx.rs). Solo lectura.
    uint32_t game_weapon_sfx(const GameState *state);
    const FlowerPollenFx *flower_pollen_fx(const GameState *state);
    int32_t flower_view(const GameState *state, FlowerView *out);
    int32_t blimp_view(const GameState *state, BlimpView *out);
    int32_t blimp_plane_shots(const GameState *state, struct PlaneShot *out, int32_t max_out);
    void blimp_debug_set_hp(GameState *state, float hp);
    uint32_t blimp_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    uint32_t flower_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap); // [tipo, x, y, a, b, angulo]
    uint32_t slime_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);  // [tipo, x, y, a, b, angulo]
    uint32_t slime_qmark_centers(const GameState *state, float (*out)[2]); // centros de los 3 signos `?` (parry y dibujo)
    uint32_t frogs_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);  // [tipo, x, y, a, b, angulo]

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

    // World Map NPCs, moneda oculta y Tienda de Porkrind
    uint8_t map_npc_at(const struct MapState *state, uint16_t unlocked_gates);
    bool map_in_secret_passage(const struct MapState *state);
    bool map_at_hidden_coin(const struct MapState *state);
    void shop_init(ShopState *st, uint8_t coins, uint8_t owned_weapons, uint8_t owned_charms);
    void shop_tick(ShopState *st, float dt);
    void shop_move(ShopState *st, int8_t dir);
    uint8_t shop_buy(ShopState *st);
    void shop_exit(ShopState *st);

    // Nivel custom (.chlvl o SAMPLE_SPEC)
    int32_t game_init_custom_bytes(GameState *state, const uint8_t *bytes, size_t len, uint32_t seed);
    int32_t custom_view(const GameState *state, CustomView *out);
    int32_t custom_arena(const GameState *state, CustomArenaView *out);
    int32_t custom_is_flight(const uint8_t *bytes, size_t len);
    int32_t custom_plane(const GameState *state, PlaneView *out); // 0 = nivel de tierra
    int32_t custom_plane_box(const GameState *state, float *out); // centro y semiejes de la caja que recibe golpes
    // Arte (.charte, core/src/rig/). El core lee `bytes` sin copiarlo: tiene que seguir ahi hasta la siguiente llamada.
    // Devuelve cuantas paginas trae, o un error negativo; sin bytes, quita el arte.
    int32_t custom_load_art(const uint8_t *bytes, size_t len);
    int32_t custom_art_layers();
    int32_t custom_scene(const GameState *state, const GameState *prev, float k, SpriteDraw *out, uint32_t cap);
    int32_t custom_view_undressed(const GameState *state, CustomView *out); // sin lo que ya sale en custom_scene
    // Titeres sueltos, para un jefe escrito a mano (shared/rig_art.h).
    int32_t rig_check(const uint8_t *bytes, size_t len);
    size_t rig_page(const uint8_t *bytes, size_t len, uint32_t i, const uint8_t **png);
    int32_t rig_draw(const uint8_t *bytes, size_t len, uint16_t rig, uint16_t clip, float t, float x, float y,
                     float deg, float sx, float sy, bool flash, SpriteDraw *out, uint32_t cap);

    // Beppi the Clown (Isla 2)
    void game_init_clown(GameState *state, uint32_t seed);
    int32_t clown_view(const GameState *state, ClownView *out);

    // Isla 2 (Baroness, Djimmi, Wally, Grim)
    void game_init_baroness(GameState *state, uint32_t seed);
    int32_t baroness_view(const GameState *state, BaronessView *out);
    void game_init_djimmi(GameState *state, uint32_t seed);
    int32_t djimmi_view(const GameState *state, DjimmiView *out);
    void game_init_wally(GameState *state, uint32_t seed);
    int32_t wally_view(const GameState *state, WallyView *out);
    void game_init_grim(GameState *state, uint32_t seed);
    int32_t grim_view(const GameState *state, GrimView *out);

    // Isla 3 (Bee, Pirate, Mouse, Robot, Sally, Mermaid, Train)
    void game_init_bee(GameState *state, uint32_t seed);
    int32_t bee_view(const GameState *state, BeeView *out);
    void game_init_pirate(GameState *state, uint32_t seed);
    int32_t pirate_view(const GameState *state, PirateView *out);
    void game_init_mouse(GameState *state, uint32_t seed);
    int32_t mouse_view(const GameState *state, MouseView *out);
    void game_init_robot(GameState *state, uint32_t seed);
    int32_t robot_view(const GameState *state, RobotView *out);
    void game_init_sally(GameState *state, uint32_t seed);
    int32_t sally_view(const GameState *state, SallyView *out);
    void game_init_mermaid(GameState *state, uint32_t seed);
    int32_t mermaid_view(const GameState *state, MermaidView *out);
    void game_init_train(GameState *state, uint32_t seed);
    int32_t train_view(const GameState *state, TrainView *out);

    // Run & Gun Isla 2 y Isla 3 (Circus, Funhouse, Mountain, Harbour)
    void game_init_circus(GameState *state, uint32_t seed);
    int32_t circus_view(const GameState *state, CircusView *out);
    int32_t circus_enemy_view(const GameState *state, CircusEnemyView *out);
    uint32_t circus_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);
    void circus_set_saved_coins(GameState *state, uint8_t bits);

    void game_init_funhouse(GameState *state, uint32_t seed);
    int32_t funhouse_view(const GameState *state, FunhouseView *out);
    int32_t funhouse_enemy_view(const GameState *state, FunhouseEnemyView *out);
    uint32_t funhouse_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);
    void funhouse_set_saved_coins(GameState *state, uint8_t bits);

    void game_init_mountain(GameState *state, uint32_t seed);
    int32_t mountain_view(const GameState *state, MountainView *out);
    int32_t mountain_enemy_view(const GameState *state, MountainEnemyView *out);
    uint32_t mountain_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);

    void game_init_harbour(GameState *state, uint32_t seed);
    int32_t harbour_view(const GameState *state, HarbourView *out);
    int32_t harbour_enemy_view(const GameState *state, HarbourEnemyView *out);
    uint32_t harbour_debug_shapes(const GameState *state, float (*out)[6], uint32_t cap);
}

#include "ffi_dice.h" // el palacio del Rey Dado
