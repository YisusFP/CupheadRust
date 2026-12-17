// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

// Indices de animacion que coinciden con DevilP1Anim en devil_p1_atlas.h
pub const ANIM_INTRO_WAIT: u8 = 0;
pub const ANIM_INTRO: u8 = 2;
pub const ANIM_IDLE: u8 = 4;
pub const ANIM_RAM_START: u8 = 5;
pub const ANIM_RAM_LOOP: u8 = 6;
pub const ANIM_RAM_END: u8 = 7;
pub const ANIM_ARM_START: u8 = 8;
pub const ANIM_ARM_CLAP: u8 = 9;
pub const ANIM_ARM_END: u8 = 10;
pub const ANIM_SPIDER_START: u8 = 11;
pub const ANIM_SPIDER_LOOP: u8 = 12;
pub const ANIM_SPIDER_END: u8 = 13;
pub const ANIM_SPIDER_FALL: u8 = 14;
pub const ANIM_SPIDER_SPLAT: u8 = 15;
pub const ANIM_SPIDER_UP: u8 = 16;
pub const ANIM_DRAGON_START: u8 = 17;
pub const ANIM_DRAGON_LEFT: u8 = 18;
pub const ANIM_DRAGON_RIGHT: u8 = 19;
pub const ANIM_DRAGON_MID_L: u8 = 20;
pub const ANIM_DRAGON_MID_R: u8 = 21;
pub const ANIM_DRAGON_END: u8 = 23;
pub const ANIM_TRIDENT_START: u8 = 24;
pub const ANIM_TRIDENT_HEAD: u8 = 25;
pub const ANIM_TRIDENT_END: u8 = 28;
pub const ANIM_DEATH_START: u8 = 29;
pub const ANIM_DEATH_SKIN: u8 = 31;
// Pupilas de IntroPupils: agregado al final de DevilP1Anim (tools/add_devil_clip.py). Como body_anim
// significa: cuerpo en INTRO_WAIT + pupilas girando.
pub const ANIM_INTRO_PUPILS: u8 = 62;

// Indices de animacion que coinciden con DevilP3Anim en devil_p3_atlas.h
#[allow(dead_code)] // clip del atlas que el original nunca reproduce (el Animator arranca en Idle)
pub const P3_HEAD_INTRO: u8 = 6;
pub const P3_HEAD_IDLE: u8 = 7;
pub const P3_HEAD_BOMB_L: u8 = 8;
pub const P3_HEAD_BOMB_R: u8 = 9;
pub const P3_HEAD_SPIRAL: u8 = 10;
pub const P3_HEAD_TRANS_A: u8 = 11;
pub const P3_HEAD_GRIMACE: u8 = 12;
pub const P3_HEAD_WHINCE_S: u8 = 13;
pub const P3_HEAD_WHINCE: u8 = 14;
pub const P3_HEAD_WHINCE_E: u8 = 15;
pub const P3_HEAD_TRANS_B: u8 = 16;
pub const P3_HEAD_CRY_START: u8 = 17;
pub const P3_HEAD_CRY: u8 = 18;
pub const P3_HEAD_DEAD: u8 = 20;

pub const P3_HAND_LOOP: u8 = 32;
pub const P3_HAND_REL_START: u8 = 33;
pub const P3_HAND_REL_LOOP: u8 = 34;
pub const P3_FAT_IDLE: u8 = 35;
pub const P3_FAT_ATK: u8 = 36;
pub const P3_FAT_DEATH: u8 = 37;
pub const P3_FAT_DEATH_LOOP: u8 = 38;
pub const P3_FAT_TRANS: u8 = 52;

// Idle -> ataque tiene Has Exit Time = 1 en los Animator originales: el ataque pedido empieza al
// terminar la vuelta de Idle en curso (sitting devil: 36 fotogramas a 24 fps; cabeza: 20 a 24 fps).
pub(super) const P1_IDLE_LOOP: f32 = 36.0 / 24.0;
pub(super) const P3_IDLE_LOOP: f32 = 20.0 / 24.0;

/// True si en este paso el clip en bucle (largo `len`, tiempo `t` desde que empezo) termino una vuelta.
pub(super) fn idle_loop_ended(t: f32, dt: f32, len: f32) -> bool {
    let prev = t - dt;
    t >= len && libm_floor(t / len) > libm_floor(prev.max(0.0) / len)
}

fn libm_floor(x: f32) -> f32 {
    let i = x as i32 as f32;
    if i > x { i - 1.0 } else { i }
}

// Estados globales de The Devil
pub const DEVIL_STATE_INTRO: u8 = 0;
pub const DEVIL_STATE_IDLE: u8 = 1;
pub const DEVIL_STATE_CLAP: u8 = 2;
pub const DEVIL_STATE_SPIDER: u8 = 3;
pub const DEVIL_STATE_DRAGON: u8 = 4;
pub const DEVIL_STATE_PITCHFORK: u8 = 5;
pub const DEVIL_STATE_END_P1: u8 = 6;
pub const DEVIL_STATE_P2_TRANS: u8 = 7;
pub const DEVIL_STATE_P2_GIANT: u8 = 8;
pub const DEVIL_STATE_P3_HANDS: u8 = 9;
pub const DEVIL_STATE_P4_TEARS: u8 = 10;

// LevelProperties.Devil Normal mode constants (1900 HP totales en 4 fases)
pub const DEVIL_NORMAL_HP: f32 = 1900.0;
pub const DEVIL_P1_END_HP: f32 = 1235.0; // 0.65 * 1900 (665 dmg en Fase 1)
pub const DEVIL_P2_END_HP: f32 = 665.0; // 0.35 * 1900 (570 dmg en Fase 2)
pub const DEVIL_P3_END_HP: f32 = 190.0; // 0.10 * 1900 (475 dmg en Fase 3; 190 dmg en Fase 4 -> 0)

// Coordenadas exactas de las 5 plataformas de poker (scene_level_devil.unity)
pub const PLAT_X: [f32; MAX_DEVIL_PLATS] = [-697.0, -372.0, 7.0, 350.0, 640.0];
pub const PLAT_BASE_Y: [f32; MAX_DEVIL_PLATS] = [-279.0, -344.0, -369.0, -345.0, -279.0];
pub const PLAT_HALF_W: f32 = 120.0;
// Devil_Platform > Sprite: BoxCollider2D offset (7.8, 0), tamano 240 x 66.43 (centrado en pl.y).
pub const PLAT_COLL_OFF_X: f32 = 7.8;
// Sin uso todavia: se conserva el valor del prefab para el repulido de The Devil con Golden Master.
#[allow(dead_code)]
pub const PLAT_HALF_H: f32 = 33.215;
pub const PLAT_TOP_OFF: f32 = 33.215;

/// GiantHeadPlatforms (Normal): riseSpeed 115, maxHeight 165, holdDelay 1, exitSpeed 185.
pub const PLAT_RISE_H: f32 = 165.0;
pub const PLAT_MOVE_T: f32 = 165.0 / 115.0;
pub(super) const PLAT_RISE_SEQ: [u8; 15] = [0, 2, 1, 4, 3, 0, 4, 3, 1, 2, 0, 2, 4, 3, 1];
pub(super) const SWOOPER_SLOTS_X: [f32; 13] =
    [-600.0, -300.0, 0.0, -400.0, 200.0, 400.0, -100.0, 500.0, -500.0, 300.0, -200.0, 100.0, 600.0];
pub(super) const SWOOPER_SPAWNS: [(f32, f32); 5] =
    [(-331.9, 136.5), (-173.9, 249.5), (-14.9, 177.5), (184.1, 136.5), (290.1, 211.5)];

// Pattern cycle en States.Main (Normal): [Head, Clap, Pitchfork, Clap, Head, Clap, Pitchfork]
pub(super) const MAIN_PATTERNS: [u8; 7] = [0, 1, 2, 1, 0, 1, 2];

// Pattern cycle en States.GiantHead (Normal, LevelProperties.cs:5526-5545): 0 = BombEye, 1 = SkullEye
pub(super) const GIANT_HEAD_PATTERNS: [u8; 18] = [0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1];

pub(super) const SPIDER_OFFSETS: [f32; 20] = [
    -150.0, 50.0, -50.0, 300.0, -200.0, 50.0, 150.0, -300.0, 0.0, 100.0, -50.0, 200.0, 50.0, 0.0, 100.0, -150.0, 50.0,
    -250.0, 200.0, 0.0,
];

pub(super) const BOUNCER_ANGLES: [f32; 11] = [55.0, 30.0, 35.0, 60.0, 40.0, 70.0, 20.0, 35.0, 50.0, 100.0, 200.0];
pub(super) const SPINNER_ANGLES: [f32; 11] = [0.0, 10.0, -10.0, 0.0, 5.0, -5.0, -20.0, 20.0, 0.0, 30.0, -30.0];
pub(super) const RING_ANGLES: [f32; 11] = [0.0, 10.0, -10.0, 25.0, 5.0, 30.0, -25.0, 15.0, 35.0, 20.0, -20.0];

// Local collision boxes for the dragon neck animation (Steam: 248 frames = 99/24 = 4.125s).
pub(super) const DRAGON_ATTACK_DURATION: f32 = 99.0 / 24.0;
pub(super) const DRAGON_BOX_COUNT: usize = 11;

// Tipos en DevilP3Hazard.kind
pub const HAZ_CHIP: u8 = 0;
pub const HAZ_CHIP_PIECE: u8 = 1;
pub const HAZ_BOMB: u8 = 2;
pub const HAZ_BOMB_EXPLO: u8 = 3;
pub const HAZ_AXE: u8 = 4;
pub const HAZ_SKULL: u8 = 5;
pub const HAZ_TEAR: u8 = 6;

pub(super) fn rand_float(rng: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(rng) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

pub(super) fn rand_bool(rng: &mut u32) -> bool {
    (next_rand(rng) & 1) != 0
}

pub(super) fn ease_out_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * sinf(t * core::f32::consts::FRAC_PI_2)
}

pub(super) fn ease_in_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * (1.0 - cosf(t * core::f32::consts::FRAC_PI_2))
}

pub(super) fn ease_in_out_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * 0.5 * (1.0 - cosf(t * core::f32::consts::PI))
}

/// Animacion del jugador para Intro_Scared (inicio del nivel y llegada a Fase 2).
pub const PLAYER_ANIM_SCARED: u8 = 44; // ANIM_PLAYER_SCARED de shared/player_scared_atlas.h
