// Extraido de types/mod.rs (sin cambios de logica).

pub const LEVEL_VEGGIES: u8 = 0;
pub const LEVEL_DEVIL: u8 = 1;
pub const LEVEL_SLIME: u8 = 2;
pub const LEVEL_FROGS: u8 = 3;
pub const LEVEL_FLOWER: u8 = 4;
pub const LEVEL_BLIMP: u8 = 5;
/// Forest Follies (primer nivel de plataformas / run and gun).
pub const LEVEL_FOREST: u8 = 6;
/// Treetop Trouble (segundo run and gun, platforming_level_1_2).
pub const LEVEL_TREE: u8 = 7;
/// Mausoleo I (Super Art I: Energy Beam).
pub const LEVEL_MAUSOLEUM: u8 = 8;
/// Tutorial de avion (ShmupTutorialLevel).
pub const LEVEL_SHMUP_TUTORIAL: u8 = 9;
/// Die House (DiceGateLevel, King Dice entre islas).
pub const LEVEL_DICE_GATE: u8 = 10;
/// Nivel custom cargado desde `.chlvl` (o `SAMPLE_SPEC` si no se pasa archivo).
pub const LEVEL_CUSTOM: u8 = 11;
/// Beppi the Clown (ClownLevel, Isla 2).
pub const LEVEL_CLOWN: u8 = 12;
pub const LEVEL_BARONESS: u8 = 13;
/// Djimmi the Great (FlyingGenieLevel, Isla 2, avion).
pub const LEVEL_DJIMMI: u8 = 14;
/// Wally Warbles (FlyingBirdLevel, Isla 2, avion).
pub const LEVEL_WALLY: u8 = 15;
/// Grim Matchstick (Isla 2), en `levels/grim/`.
pub const LEVEL_GRIM: u8 = 16;
/// Rumor Honeybottoms (Isla 3).
pub const LEVEL_BEE: u8 = 17;
/// Captain Brineybeard (Isla 3).
pub const LEVEL_PIRATE: u8 = 18;
/// Werner Werman (Isla 3).
pub const LEVEL_MOUSE: u8 = 19;
/// Dr. Kahl's Robot (Isla 3, avion).
pub const LEVEL_ROBOT: u8 = 20;
/// Sally Stageplay (Isla 3).
pub const LEVEL_SALLY: u8 = 21;
/// Cala Maria (Isla 3, avion).
pub const LEVEL_MERMAID: u8 = 22;
/// Phantom Express (Isla 3).
pub const LEVEL_TRAIN: u8 = 23;
/// Funfair Fever (run and gun de la Isla 2, platforming_level_2_1).
pub const LEVEL_CIRCUS: u8 = 24;
/// Funhouse Frazzle (run and gun de la Isla 2, platforming_level_2_2).
pub const LEVEL_FUNHOUSE: u8 = 25;

/// Rugged Ridge (run and gun de la Isla 3, platforming_level_3_2).
pub const LEVEL_MOUNTAIN: u8 = 26;
/// Perilous Piers (run and gun de la Isla 3, platforming_level_3_1).
pub const LEVEL_HARBOUR: u8 = 27;
/// Tablero y pelea final del Rey Dado (DicePalaceMainLevel, Isla 3), en `levels/dice_palace/`.
pub const LEVEL_KING_DICE: u8 = 28;
/// Minijefes del palacio, uno por casilla del tablero (`dice_palace::level_of`).
pub const LEVEL_DICE_BOOZE: u8 = 29;
pub const LEVEL_DICE_CHIPS: u8 = 30;
pub const LEVEL_DICE_CIGAR: u8 = 31;
pub const LEVEL_DICE_DOMINO: u8 = 32;
pub const LEVEL_DICE_EIGHT_BALL: u8 = 33;
pub const LEVEL_DICE_HORSE: u8 = 34;
pub const LEVEL_DICE_MEMORY: u8 = 35;
pub const LEVEL_DICE_RABBIT: u8 = 36;
pub const LEVEL_DICE_ROULETTE: u8 = 37;
/// Mausoleo II (Super Art II: Invincibility).
pub const LEVEL_MAUSOLEUM_2: u8 = 38;
/// Mausoleo III (Super Art III: Giant Ghost).
pub const LEVEL_MAUSOLEUM_3: u8 = 39;

pub const fn is_mausoleum(level_id: u8) -> bool {
    matches!(level_id, LEVEL_MAUSOLEUM | LEVEL_MAUSOLEUM_2 | LEVEL_MAUSOLEUM_3)
}

/// Niveles de las islas 2 y 3 (y los custom) conectados al motor. En PSP se dejan fuera porque aun
/// no tienen graficos ahi y su codigo quita 1.3 MB a la cache de texturas de la PSP-1000. Al portar
/// uno, compilar el core con `--features psp_islas_2_3` o quitar su guarda, como ya se hizo con Beppi (`LEVEL_CLOWN`), la
/// Baronesa (`LEVEL_BARONESS`), Djimmi (`LEVEL_DJIMMI`), Wally (`LEVEL_WALLY`), Grim (`LEVEL_GRIM`), la abeja (`LEVEL_BEE`),
/// Brineybeard (`LEVEL_PIRATE`), Werner (`LEVEL_MOUSE`), el Dr. Kahl (`LEVEL_ROBOT`), Sally Stageplay (`LEVEL_SALLY`),
/// Cala Maria (`LEVEL_MERMAID`), Phantom Express (`LEVEL_TRAIN`), Funfair Fever (`LEVEL_CIRCUS`), Funhouse Frazzle
/// (`LEVEL_FUNHOUSE`), Rugged Ridge (`LEVEL_MOUNTAIN`), Perilous Piers (`LEVEL_HARBOUR`) y el tablero y la pelea final del
/// Rey Dado (`LEVEL_KING_DICE`), con Tipsy Troop (`LEVEL_DICE_BOOZE`), Chips Bettigan (`LEVEL_DICE_CHIPS`),
/// Mr. Wheezy (`LEVEL_DICE_CIGAR`), Pip and Dot (`LEVEL_DICE_DOMINO`), Hopus Pocus (`LEVEL_DICE_RABBIT`),
/// Phear Lap (`LEVEL_DICE_HORSE`), Pirouletta (`LEVEL_DICE_ROULETTE`), Mangosteen (`LEVEL_DICE_EIGHT_BALL`) y
/// Mr. Chimes (`LEVEL_DICE_MEMORY`): los nueve minijefes.
/// No cambia PC ni Android.
pub const ISLAS_2_3: bool = cfg!(any(not(target_os = "psp"), feature = "psp_islas_2_3"));

// Amuletos (PlayerData.Loadout.charm; solo los que cambian la simulacion, el resto queda en CHARM_NONE)
pub const CHARM_NONE: u8 = 0;
pub const CHARM_HEALTH_UP_1: u8 = 1;
pub const CHARM_HEALTH_UP_2: u8 = 2;
pub const CHARM_SUPER_BUILDER: u8 = 3;
pub const CHARM_SMOKE_DASH: u8 = 4;
/// P. Sugar: LeaveGround (sin dash) y DashComplete hacen ForceParry.
pub const CHARM_PARRY_PLUS: u8 = 5;
pub const CHARM_PIT_SAVER: u8 = 6;
/// Whetstone: el parry pega a enemigos (parryAttackBounce).
pub const CHARM_PARRY_ATTACK: u8 = 7;

// Super Arts (Super.cs + PlayerSuperBeam.cs + anim_super_beam_*.anim + Player_Super_Beam.prefab)
pub const SUPER_NONE: u8 = 0;
pub const SUPER_BEAM: u8 = 1;
pub const SUPER_INVINCIBLE: u8 = 2;
pub const SUPER_GHOST: u8 = 3;
pub const SUPER_BEAM_INTRO_TIME: f32 = 1.5416666; // anim_super_beam_start.anim m_StopTime
pub const SUPER_BEAM_TIME: f32 = 1.25; // WeaponProperties.LevelSuperBeam.time
pub const SUPER_BEAM_DAMAGE: f32 = 14.5; // WeaponProperties.LevelSuperBeam.damage
pub const SUPER_BEAM_RATE: f32 = 0.25; // WeaponProperties.LevelSuperBeam.damageRate
pub const SUPER_BEAM_END_TIME: f32 = 0.29166666; // anim_super_beam_end.anim m_StopTime
pub const SUPER_KNOCK_UP: f32 = -0.6; // LevelPlayerMotor.Properties.superKnockUp
pub const SUPER_BEAM_BOX_OFF_X: f32 = 812.0; // Player_Super_Beam.prefab Super (46) + BoxCollider offset (766)
pub const SUPER_BEAM_BOX_OFF_Y: f32 = 76.0;
pub const SUPER_BEAM_BOX_HW: f32 = 766.0;
pub const SUPER_BEAM_BOX_HH: f32 = 230.0;
pub const SUPER_INVINCIBLE_INTRO: f32 = 1.333_333_4; // anim_super_invincible_start.anim EndPlayerAnimation
pub const SUPER_INVINCIBLE_TIME: f32 = 4.85; // WeaponProperties.LevelSuperInvincibility.durationInvincible
pub const SUPER_INVINCIBLE_FX_TIME: f32 = 4.55; // WeaponProperties.LevelSuperInvincibility.durationFX
pub const SUPER_INVINCIBLE_KNOCK_UP: f32 = -1.2; // LevelPlayerMotor.Properties.superInvincibleKnockUp
pub const SUPER_GHOST_INTRO: f32 = 2.625; // anim_super_ghost_start.anim EndPlayerAnimation
pub const SUPER_GHOST_DAMAGE: f32 = 5.1; // WeaponProperties.LevelSuperGhost.damage
pub const SUPER_GHOST_RATE: f32 = 0.22; // WeaponProperties.LevelSuperGhost.damageRate

// Level.Mode del original (Easy = Simple, Normal = Regular, Hard = Expert)
pub const DIFF_EASY: u8 = 0;
pub const DIFF_NORMAL: u8 = 1;
pub const DIFF_HARD: u8 = 2;

//const de movimiento y arena (scene_level_veggies.unity + Level.cs)
pub const MOVE_SPEED: f32 = 490.0; //velocidad de movimiento
pub const GROUND_Y: f32 = -250.0; //altura del piso en Unity
pub const DEVIL_GROUND_Y: f32 = -303.9711; //altura del piso en scene_level_devil.unity (Left/Middle/RightGround top = -303.9736, Steam -303.9711)
pub const SLIME_GROUND_Y: f32 = -250.0; //piso del jugador en scene_level_slime.unity (Level.bounds.bottom); Goopy tiene su raiz en SLIME_BOSS_Y
pub const SLIME_BOSS_Y: f32 = -247.0; //onGroundY: raiz de BigSlime/Slime en scene_level_slime.unity

pub const ARENA_BOUND_X: f32 = 680.0;
pub const PLAYER_MIN_X: f32 = -655.0;
pub const PLAYER_MAX_X: f32 = 655.0;
/// scene_level_slime.unity: Level.bounds left/right = 658 (menos el semiancho del jugador, 25). Steam: x en [-633, 633].
pub const SLIME_PLAYER_BOUND_X: f32 = 633.0;
pub const SLIME_BOUND_X: f32 = 658.0;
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
pub const VFX_SLIME_DUST: u8 = 22; // variant: 0 y 1 del pequeno, 2 y 3 del grande
pub const VFX_BLIMP_PIECE: u8 = 23; // variant: 0 a 4 piezas del canonero B de Hilda, 5 a 10 del A
pub const VFX_SMOKE_DASH: u8 = 24; // variant: 0 = SMOKE_A (inicio), 1 = SMOKE_B (reaparicion)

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

// Weapon.cs (armas de tierra del juego base). GameState.weapon_primary / weapon_secondary.
pub const WEAPON_PEASHOT: u8 = 0;
pub const WEAPON_SPREAD: u8 = 1;
pub const WEAPON_HOMING: u8 = 2; // Chaser
pub const WEAPON_BOUNCER: u8 = 3; // Lobber
pub const WEAPON_CHARGE: u8 = 4;
pub const WEAPON_BOOMERANG: u8 = 5; // Roundabout
pub const WEAPON_NONE: u8 = 0xFF;
/// u64 de GameState.weapons (WeaponsState).
pub const WEAPON_WORDS: usize = 900;
