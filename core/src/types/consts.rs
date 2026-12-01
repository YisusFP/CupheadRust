// Extraido de types/mod.rs (sin cambios de logica).

pub const LEVEL_VEGGIES: u8 = 0;
pub const LEVEL_DEVIL: u8 = 1;
pub const LEVEL_SLIME: u8 = 2;
pub const LEVEL_FROGS: u8 = 3;
pub const LEVEL_FLOWER: u8 = 4;
pub const LEVEL_BLIMP: u8 = 5;

// Level.Mode del original (Easy = Simple, Normal = Regular, Hard = Expert)
pub const DIFF_EASY: u8 = 0;
pub const DIFF_NORMAL: u8 = 1;
pub const DIFF_HARD: u8 = 2;

//const de movimiento y arena (scene_level_veggies.unity + Level.cs)
pub const MOVE_SPEED: f32 = 490.0; //velocidad de movimiento
pub const GROUND_Y: f32 = -250.0; //altura del piso en Unity
pub const DEVIL_GROUND_Y: f32 = -306.0; //altura del piso en scene_level_devil.unity
pub const SLIME_GROUND_Y: f32 = -247.0; //raiz de BigSlime/Slime en scene_level_slime.unity

pub const ARENA_BOUND_X: f32 = 680.0;
pub const PLAYER_MIN_X: f32 = -655.0;
pub const PLAYER_MAX_X: f32 = 655.0;
/// scene_level_slime.unity: Level.bounds left/right = 658 (menos el semiancho del jugador, 25). Steam: x en [-633, 633].
pub const SLIME_PLAYER_BOUND_X: f32 = 633.0;
pub const MAX_BG_CARROTS: usize = 6;
pub const MAX_DEVIL_IMPS: usize = 4;
pub const MAX_DEVIL_FLAMES: usize = 8;
pub const MAX_DEVIL_PLATS: usize = 5;
pub const MAX_DEVIL_HAZARDS: usize = 12;
pub const MAX_DEVIL_HANDS: usize = 2;
pub const MAX_DEVIL_SWOOPERS: usize = 5;
pub const MAX_VFX: usize = 32;

pub const VFX_PARRY: u8 = 0;
pub const VFX_POTATO_SPIT: u8 = 1;
pub const VFX_RADISH_POOF: u8 = 2;
pub const VFX_RADISH_BIT: u8 = 3;
pub const VFX_EX_HIT: u8 = 4;
pub const VFX_GROUND_DUST: u8 = 5;
pub const VFX_DASH_DUST: u8 = 6;
pub const VFX_RUN_DUST: u8 = 7;
pub const VFX_PEASHOT_MUZZLE: u8 = 8;
pub const VFX_PEASHOT_DIE: u8 = 9;
pub const VFX_BOSS_EXPLO: u8 = 10;
pub const VFX_POTATO_SHOT_DIE: u8 = 11;
pub const VFX_POTATO_PINK_DIE: u8 = 12;
pub const VFX_ONION_TEAR_DIE: u8 = 13;
pub const VFX_ONION_PINK_DIE: u8 = 14;
pub const VFX_EX_CHARGE: u8 = 15;
pub const VFX_EX_DUST: u8 = 16;
pub const VFX_CARROT_RING_DIE: u8 = 17;
pub const VFX_DEVIL_BOUNCE: u8 = 18;
pub const VFX_DEVIL_BOUNCE_PINK: u8 = 19;
pub const VFX_DEVIL_SPARKLE: u8 = 20;
pub const VFX_DEVIL_SPARKLE_PINK: u8 = 21;

// Sonidos propios de The Devil Fase 1 (bitmask en DevilState.sfx_flags)
pub const DEVIL_SFX_INTRO_PUPILS: u32 = 1 << 0;
pub const DEVIL_SFX_RAM_START: u32 = 1 << 1;
pub const DEVIL_SFX_RAM_CLAP: u32 = 1 << 2;
pub const DEVIL_SFX_RAM_END: u32 = 1 << 3;
pub const DEVIL_SFX_SPIDER_INTRO: u32 = 1 << 4;
pub const DEVIL_SFX_SPIDER_FALL: u32 = 1 << 5;
pub const DEVIL_SFX_SPIDER_HIT: u32 = 1 << 6;
pub const DEVIL_SFX_SPIDER_END: u32 = 1 << 7;
pub const DEVIL_SFX_DRAGON_START: u32 = 1 << 8;
pub const DEVIL_SFX_DRAGON_END: u32 = 1 << 9;
pub const DEVIL_SFX_TRIDENT_START: u32 = 1 << 10;
pub const DEVIL_SFX_TRIDENT_HEAD: u32 = 1 << 11;
pub const DEVIL_SFX_TRIDENT_ATK: u32 = 1 << 12;
pub const DEVIL_SFX_TRIDENT_END: u32 = 1 << 13;
pub const DEVIL_SFX_PROJ_START: u32 = 1 << 14;
pub const DEVIL_SFX_PROJ_STOP: u32 = 1 << 15;
pub const DEVIL_SFX_BOUNCE: u32 = 1 << 16;
pub const DEVIL_SFX_RING: u32 = 1 << 17;
pub const DEVIL_SFX_IMP_SPAWN: u32 = 1 << 18;
pub const DEVIL_SFX_IMP_DEATH: u32 = 1 << 19;
pub const DEVIL_SFX_P1_DEATH: u32 = 1 << 20;
pub const DEVIL_SFX_FIREWALL: u32 = 1 << 21;
pub const DEVIL_SFX_IMP_STEP: u32 = 1 << 22;
pub const DEVIL_SFX_TRANS_STING: u32 = 1 << 23;
pub const DEVIL_SFX_PLAYER_SCARED: u32 = 1 << 24; // player_scared_intro (Intro_Scared del jugador)

// Sonidos propios de The Devil Fases 2-4 (bitmask en DevilState.sfx_p3_flags)
pub const DEVIL_P3_SFX_INTRO_END: u32 = 1 << 0;
pub const DEVIL_P3_SFX_BOMB_APPEAR: u32 = 1 << 1;
pub const DEVIL_P3_SFX_BOMB_ATK: u32 = 1 << 2;
pub const DEVIL_P3_SFX_BOMB_EXPLO: u32 = 1 << 3;
pub const DEVIL_P3_SFX_SPIRAL_ATK: u32 = 1 << 4;
pub const DEVIL_P3_SFX_HURT_TRANS: u32 = 1 << 5;
pub const DEVIL_P3_SFX_HAND_REL: u32 = 1 << 6;
pub const DEVIL_P3_SFX_FAT_SPAWN: u32 = 1 << 7;
pub const DEVIL_P3_SFX_FAT_ATK: u32 = 1 << 8;
pub const DEVIL_P3_SFX_FAT_DIE: u32 = 1 << 9;
pub const DEVIL_P3_SFX_SWOOP_ATK: u32 = 1 << 10;
pub const DEVIL_P3_SFX_SWOOP_DIE: u32 = 1 << 11;
pub const DEVIL_P3_SFX_SWOOP_END: u32 = 1 << 12;
pub const DEVIL_P3_SFX_CRY: u32 = 1 << 13;
pub const DEVIL_P3_SFX_DEAD_LOOP: u32 = 1 << 14;

//const de salto
pub const MAX_SPEED_Y: f32 = 1620.0; //velocidad de caida maxima
pub const GRAVITY_RATE: f32 = 1620.0 / (7.3 * 60.0); //fuerza de gravedad 
pub const JUMP_POWER: f32 = -0.755; //fuerza de salto (negativo = subir)
pub const JUMP_HOLD_MIN: f32 = 0.01;
pub const JUMP_HOLD_MAX: f32 = 0.16;

//const del dash
pub const DASH_SPEED: f32 = 1100.0;
pub const DASH_TIME: f32 = 0.3;
pub const DASH_COOLDOWN: f32 = 0.1;

//disparar
pub const MAX_BULLETS: usize = 32;
pub const BULLET_SPEED: f32 = 2250.0;
pub const FIRE_RATE: f32 = 0.11;
pub const BULLET_DAMAGE: f32 = 4.0;
pub const PEASHOT_RADIUS: f32 = 5.0; // Level_Weapon_Peashot_Basic.prefab

// Super Meter & Peashot EX (PlayerStatsManager.cs + WeaponProperties.cs + WeaponPeashotExProjectile.cs)
pub const MAX_EX_BULLETS: usize = 4;
pub const SUPER_METER_MAX: f32 = 50.0;
pub const EX_COST: f32 = 10.0;
pub const EX_SPEED: f32 = 1500.0;
pub const EX_DAMAGE: f32 = 8.334;
pub const EX_MAX_DAMAGE: f32 = 25.0;
pub const EX_HIT_FREEZE: f32 = 0.05;
pub const EX_DAMAGE_RATE: f32 = 0.05 + 80.0 / 1500.0;
pub const EX_RADIUS: f32 = 70.0; // Level_Weapon_Peashot_Ex.prefab
pub const EX_KNOCKBACK: f32 = 230.0; // LevelPlayerMotor.cs
pub const EX_DURATION: f32 = 0.5416667; // anim_player_ex_*.anim _WeaponEndEx

//daño
pub const MAX_ENEMY_BULLETS: usize = 32;
pub const HIT_STUN_TIME: f32 = 0.3;
pub const HIT_JUMP_POWER: f32 = -0.6;
pub const HIT_KNOCKBACK: f32 = 300.0;
pub const INVINCIBLE_TIME: f32 = 2.0; // PlayerDamageReceiver.cs TIME_HIT = 2f

//parry & input buffer
pub const PARRY_POWER: f32 = -1.0;
pub const PARRY_DURATION: f32 = 0.2;
pub const PARRY_RADIUS: f32 = 70.0; // Player_Parry_Effect.prefab
pub const HITSTOP_TIME: f32 = 0.185; // AbstractParryEffect.cs PAUSE_TIME = 0.185f
pub const INPUT_BUFFER_TIME: f32 = 0.134; // LevelPlayerMotor.cs HasBufferedInput = 0.134f
