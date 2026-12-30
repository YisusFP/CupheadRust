// Extraido de types/mod.rs (sin cambios de logica).
use super::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ExBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub total_damage: f32,
    pub boss_cd: f32,
    pub radish_cd: f32,
    pub freeze_timer: f32,
    pub active: bool,
    pub dead: bool,
    pub _pad0: u8,
    pub _pad1: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Bullet {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Enemy {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    pub anim_id: u8,
    pub anim_time: f32,
    pub shot_fired: bool,
    /// Otro golpe durante el destello: al acabar la vuelta empieza otra (levels/hit_flash.rs). Cabe en el relleno.
    pub flash_again: bool,
    pub burst_index: i32,
    pub phase: u8,
    pub beam_vx: f32,
    pub beam_vy: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct EnemyBullet {
    pub active: bool,
    pub parryable: bool,
    pub scale_pct: i8, // Variacion visual en el espacio de alineacion de la FFI.
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub kind: u8, // 0 = Papa, 1 = lágrima Cebolla, 2 = mini-zanahoria, 3 = anillo, 4 = explosión mini-zanahoria
    pub hp: f32,
    pub anim_time: f32,
    pub death_delay: f32,
}
const _: () = assert!(core::mem::size_of::<EnemyBullet>() == 36 && core::mem::offset_of!(EnemyBullet, scale_pct) == 2);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Radish {
    pub active: bool,
    pub dead: bool,
    pub anim_id: u8, // 0 = Intro, 1 = Move, 2 = Death
    pub facing: i8,  // -1 = entra por izquierda, +1 = entra por derecha
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub timer: f32,
    pub anim_time: f32,
    pub hit_flash: f32,
    pub rot: f32, // GroundHomingMovement.cs: radishRot.z en [-pi/60, +pi/60]
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct BgCarrot {
    pub active: bool,
    pub x: f32,
    pub y: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Vfx {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub gravity: f32,
    pub rot: f32,
    pub rot_speed: f32,
    pub kind: u8,
    pub variant: u8,
    pub active: bool,
    pub facing: i8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct VeggiesState {
    pub carrot_beam_state: u8,
    pub onion_pattern_idx: u8,
    pub onion_passive: bool,
    pub onion_sad_pending: bool, // primer golpe durante In_Idle: SadStart espera a que termine
    pub carrot_spark_timer: f32,
    pub carrot_beam_timer: f32,
    pub onion_happy_timer: f32,
    pub onion_right_timer: f32,
    pub onion_left_idx: i32,
    pub onion_right_idx: i32,
    pub onion_left_pink: i32,
    pub onion_right_pink: i32,
    pub onion_cry_target: i32,
    pub carrot_bg_count: i32,
    pub carrot_bg_target: i32,
    pub radish: Radish,
    pub bg_carrots: [BgCarrot; MAX_BG_CARROTS],
    pub carrot_homing_right: bool, // VeggiesLevelCarrot.GetHomingRoot(): alterna persistente entre tandas
    pub onion_drops: u8,           // numero de salpicaduras de lagrima en este tick
    pub held: u8,      // cuadros de hit_pause.rs que le quedan al Animator de la verdura
    pub held_shot: u8, // los que paso apagado desde el ultimo disparo de la papa
}
