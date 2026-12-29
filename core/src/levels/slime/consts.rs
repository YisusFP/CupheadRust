// Extraido de mod.rs (sin cambios de logica).

// --- Valores exactos de LevelProperties.Slime.GetMode(Level.Mode.Normal) ---
pub const SLIME_HP: f32 = 1200.0;
pub const SLIME_BIG_TRIGGER: f32 = 0.76; // timeline.Event("BigSlime", 0.76)
pub const SLIME_TOMB_TRIGGER: f32 = 0.31; // timeline.Event("Tombstone", 0.31)

// SlimeLevelSlime.State
pub const SUB_INTRO: u8 = 0;
pub const SUB_SQUISH: u8 = 1;
pub const SUB_AIR: u8 = 2;
pub const SUB_PUNCH: u8 = 3;
pub const SUB_MORPH: u8 = 4;
pub const SUB_DYING: u8 = 5;
pub const SUB_TAKEOFF: u8 = 6;

// SlimeLevelTombstone.State
pub const TOMB_FALL: u8 = 10;
pub const TOMB_MOVE: u8 = 11;
pub const TOMB_CENTER: u8 = 12;
pub const TOMB_SMASH: u8 = 13;

pub const MODE_SMALL: u8 = 0;
pub const MODE_BIG: u8 = 1;
pub const MODE_TOMB: u8 = 2;

// Ids de SLIME_ANIMS. Deben coincidir con el enum generado en shared/slime_atlas.h
// (tools/pack_slime_atlas.py recorre SMALL_CLIPS, BIG_CLIPS, TOMB_CLIPS, QMARK_CLIPS, SHADOW_CLIPS, STATIC_SPRITES).
pub const A_SMALL_SQUISH_START: u8 = 0;
pub const A_SMALL_SQUISH_LOOP: u8 = 1;
pub const A_SMALL_SQUISH_END: u8 = 2;
pub const A_SMALL_JUMP_UP: u8 = 3;
pub const A_SMALL_JUMP_UP_TURN: u8 = 4;
pub const A_SMALL_AIR_DOWN: u8 = 5;
pub const A_SMALL_AIR_DOWN_TURN: u8 = 6;
pub const A_SMALL_APEX: u8 = 7;
pub const A_SMALL_PUNCH_START: u8 = 8;
pub const A_SMALL_PUNCH_START_TURN: u8 = 9;
pub const A_SMALL_PUNCH_PRE: u8 = 10;
pub const A_SMALL_PUNCH_HOLD: u8 = 11;
pub const A_SMALL_PUNCH_CLIP: u8 = 12;
pub const A_SMALL_PUNCH_END: u8 = 13;
pub const A_SMALL_INTRO: u8 = 14;
pub const A_SMALL_IDLE: u8 = 15;
pub const A_SMALL_TRANSFORM: u8 = 16;
pub const A_BIG_SQUISH_START: u8 = 17;
pub const A_BIG_SQUISH_LOOP: u8 = 18;
pub const A_BIG_SQUISH_END: u8 = 19;
pub const A_BIG_JUMP_UP: u8 = 20;
pub const A_BIG_JUMP_UP_TURN: u8 = 21;
pub const A_BIG_AIR_DOWN: u8 = 22;
pub const A_BIG_AIR_DOWN_TURN: u8 = 23;
pub const A_BIG_APEX: u8 = 24;
pub const A_BIG_PUNCH_START: u8 = 25;
pub const A_BIG_PUNCH_START_TURN: u8 = 26;
pub const A_BIG_PUNCH_PRE: u8 = 27;
pub const A_BIG_PUNCH_HOLD: u8 = 28;
pub const A_BIG_PUNCH_END: u8 = 29;
pub const A_BIG_PUNCH_BLINK: u8 = 30;
pub const A_BIG_PUNCH_BLINK_TURN: u8 = 31;
pub const A_BIG_PUNCH: u8 = 32;
pub const A_BIG_DEATH_GROUND: u8 = 33;
pub const A_BIG_DEATH_FALLING: u8 = 34;
pub const A_BIG_DEATH_LOOP: u8 = 35;
pub const A_BIG_EXPLODE: u8 = 36;
pub const A_TOMB_LAND: u8 = 37;
pub const A_TOMB_MOVE_LEFT_START: u8 = 38;
pub const A_TOMB_MOVE_LEFT: u8 = 39;
pub const A_TOMB_MOVE_RIGHT_START: u8 = 40;
pub const A_TOMB_MOVE_RIGHT: u8 = 41;
pub const A_TOMB_TURN_LR: u8 = 42;
pub const A_TOMB_TURN_RL: u8 = 43;
pub const A_TOMB_SMASH_START: u8 = 44;
pub const A_TOMB_SMASH_PRE: u8 = 45;
pub const A_TOMB_SMASH: u8 = 46;
pub const A_TOMB_DEATH: u8 = 47;
pub const A_TOMB_DUST_START: u8 = 48;
pub const A_TOMB_DUST_LOOP: u8 = 49;
pub const A_TOMB_DUST_END: u8 = 50;
pub const A_TOMB_DUST_START_END: u8 = 51;
pub const A_TOMB_DIRT: u8 = 52;
pub const A_TOMB_SLAM_FRONT: u8 = 53;
pub const A_TOMB_SLAM_BACK: u8 = 54;
pub const A_QMARK_A_START: u8 = 55;
pub const A_QMARK_A_LOOP: u8 = 56;
pub const A_QMARK_A_END: u8 = 57;
pub const A_QMARK_B_START: u8 = 58;
pub const A_QMARK_B_LOOP: u8 = 59;
pub const A_QMARK_B_END: u8 = 60;
pub const A_QMARK_C_START: u8 = 61;
pub const A_QMARK_C_LOOP: u8 = 62;
pub const A_QMARK_C_END: u8 = 63;
pub const A_SHADOW: u8 = 64;
// Estado "Fall" del Animator de la lapida: sin clip (m_Motion 0), conserva el sprite de escena
// slime_tomb_fall_0001 hasta Continue -> Land (STATIC_SPRITES de tools/pack_slime_atlas.py).
pub const A_TOMB_FALL: u8 = 65;
// Efectos que en Unity son dos hijos a la vez (tools/slime_fx.py). Solo los usa render_slime.cpp.
pub const A_BIG_EXPLODE_BACK: u8 = 66;
pub const A_TOMB_LAND_DUST_FRONT: u8 = 67;
pub const A_TOMB_LAND_DUST_BACK: u8 = 68;
pub const A_TOMB_DUST2_START_END: u8 = 69;

// Patrones de salto (patternString de cada estado)
pub const PATTERN_MAIN: &str = "HJ,LJ,HJ,LJ,D.5, LJ,RJ,HJ,LJ,HJ,LJ,LJ,HJ,RJ,LJ,LJ";
pub const PATTERN_BIG: &str = "HJ,HJ,LJ,HJ,RJ,LJ,D.5, LJ,HL,LJ,RJ,HJ,LJ,LJ,HJ,LJ,LJ";
