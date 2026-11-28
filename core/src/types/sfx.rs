// Extraido de types/mod.rs (sin cambios de logica).

// sonidos (bitmask)
pub const SFX_JUMP: u32        = 1 << 0;
pub const SFX_DASH: u32        = 1 << 1;
pub const SFX_SHOOT: u32       = 1 << 2;
pub const SFX_PARRY: u32       = 1 << 3;
pub const SFX_HIT: u32         = 1 << 4;
pub const SFX_POTATO_SPIT: u32 = 1 << 5;
pub const SFX_CARROT_BEAM: u32 = 1 << 6;
pub const SFX_KNOCKOUT: u32    = 1 << 7;
pub const SFX_EX_FIRE: u32     = 1 << 8;
pub const SFX_EX_HIT: u32      = 1 << 9;
pub const SFX_PARRY_FULL: u32  = 1 << 10;
pub const SFX_LAND: u32        = 1 << 11;
pub const SFX_PARRY_POWER: u32 = 1 << 12;
pub const SFX_DAMAGE_CRACK: u32 = 1 << 13;
pub const SFX_POTATO_GROUND: u32 = 1 << 14;
pub const SFX_POTATO_WORM: u32 = 1 << 15;
pub const SFX_ONION_RISE: u32  = 1 << 16;
pub const SFX_ONION_CRY: u32   = 1 << 17;
pub const SFX_ONION_DROP: u32  = 1 << 18;
pub const SFX_ONION_DIE: u32   = 1 << 19;
pub const SFX_ONION_BASHFUL: u32 = 1 << 20;
pub const SFX_RADISH_START: u32 = 1 << 21;
pub const SFX_RADISH_DIE: u32  = 1 << 22;
pub const SFX_CARROT_RISE: u32 = 1 << 23;
pub const SFX_CARROT_MIND: u32 = 1 << 24;
pub const SFX_CARROT_DIE: u32  = 1 << 25;
pub const SFX_BOSS_EXPLO: u32  = 1 << 26;
pub const SFX_WORM_EXPLODE: u32 = 1 << 27; // VeggiesLevelSpit.Die(): solo si CanParry
pub const SFX_CARROT_BOMB: u32   = 1 << 28; // level_veggies_carrot_projectile_death
pub const SFX_RADISH_END: u32  = 1 << 29; // level_veggies_raddish_end (al morir el rábano)
pub const SFX_RADISH_VOICE_DIE: u32 = 1 << 30; // veggies_raddish_voice_death (@0.25s)
pub const SFX_PLAYER_DEATH: u32 = 1 << 31; // player_death al quedar hp <= 0

// Sonidos propios de 'Ruse of an Ooze' (bitmask en SlimeState.sfx_flags)
pub const SLIME_SFX_INTRO: u32     = 1 << 0;  // slime_small_intro_anim + slime_tiphat
pub const SLIME_SFX_BLINK: u32     = 1 << 1;  // slime_blink
pub const SLIME_SFX_JUMP: u32      = 1 << 2;  // slime_small_jump / slime_big_jump
pub const SLIME_SFX_LAND: u32      = 1 << 3;  // slime_small_land / slime_big_land
pub const SLIME_SFX_PUNCH: u32     = 1 << 4;  // slime_small_stretch_punch / slime_big_punch(+voice)
pub const SLIME_SFX_TRANSFORM: u32 = 1 << 5;  // slime_small_transform
pub const SLIME_SFX_BIG_DEATH: u32 = 1 << 6;  // slime_big_death(+voice)
pub const SLIME_SFX_TOMB_DROP: u32 = 1 << 7;  // slime_tombstone_drop_onto_slime
pub const SLIME_SFX_TOMB_SLIDE: u32 = 1 << 8; // slime_tombstone_slide
pub const SLIME_SFX_TOMB_SPLAT: u32 = 1 << 9; // slime_tombstone_splat(+start)
pub const SLIME_SFX_TOMB_TAUNT: u32 = 1 << 10;// slime_tombstone_taunts
pub const SLIME_SFX_TOMB_DEATH: u32 = 1 << 11;// slime_tombstone_death
pub const SLIME_SFX_EXPLODE: u32   = 1 << 12; // big_lg_slime_explode (aplanado por la lapida)

// Level.cs + SceneLoader.cs: tras abrir la transicion (0.4s) arranca la voz y la tierra
// de la Papa; a 0.65s Cuphead hace su intro (antes queda en Idle); a 1.9s sale "READY?",
// a 2.8167s ("WALLOP!") se libera al jugador y a 3.8167s inicia el combate (INTRO_STATE_FIGHT).
pub const INTRO_STATE_BATTLE: u8 = 0;
pub const INTRO_STATE_SPAWN: u8 = 1;
pub const INTRO_STATE_FIGHT: u8 = 2;
pub const INTRO_CARD_START: f32 = 1.9;
pub const INTRO_READY_LEN: f32 = 0.9166667;
pub const INTRO_CARD_LEN: f32 = 2.0833333;
pub const INTRO_ANNOUNCE_READY: f32 = 0.4;
pub const INTRO_POTATO_SPAWN: f32 = 0.4;
pub const INTRO_SPAWN_DELAY: f32 = 1.0;
pub const WIN_KO_LEN: f32 = 1.125; // anim_level_win_outro
