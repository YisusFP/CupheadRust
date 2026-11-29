// Extraido de types/mod.rs (sin cambios de logica).
use super::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilImp {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub hp: f32,
    pub hit_flash: f32,
    pub anim_time: f32,
    pub wait_timer: f32,
    pub scale: f32,
    pub active: bool,
    pub foreground: bool,
    pub state_id: u8,
    pub dir: i8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilFlame {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub old_vx: f32,
    pub old_vy: f32,
    pub timer: f32,
    pub anim_time: f32,
    pub angle: f32,
    pub rot_speed: f32,
    pub bounce_timer: f32,
    pub active: bool,
    pub parryable: bool,
    pub parried_hidden: bool,
    pub kind: u8,
    pub phase: u8,
    pub bounces_left: u8,
    pub order_idx: u8,
    pub _fpad: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilPlatform {
    pub y: f32,
    pub prev_y: f32,
    pub timer: f32,
    pub state_id: u8,
    pub _pad0: u8,
    pub _pad1: u8,
    pub _pad2: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilP3Hazard {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub origin_x: f32,
    pub origin_y: f32,
    pub timer: f32,
    pub anim_time: f32,
    pub active: bool,
    pub parryable: bool,
    pub kind: u8,
    pub sub_state: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilHand {
    pub x: f32,
    pub hand_y: f32,
    pub demon_y: f32,
    pub hp: f32,
    pub hit_flash: f32,
    pub timer: f32,
    pub anim_time: f32,
    pub state_id: u8,
    pub hand_anim: u8,
    pub demon_anim: u8,
    pub dir_up: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilSwooper {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub hp: f32,
    pub hit_flash: f32,
    pub anim_time: f32,
    pub active: bool,
    pub state_id: u8,
    pub slot_idx: u8,
    pub facing_right: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DevilState {
    pub sfx_flags: u32,
    pub sfx_p3_flags: u32,
    pub state_timer: f32,
    pub hesitate_timer: f32,
    pub imp_timer: f32,
    pub arm_left_x: f32,
    pub arm_right_x: f32,
    pub arm_timer: f32,
    pub spider_x: f32,
    pub spider_y: f32,
    pub spider_timer: f32,
    pub dragon_x: f32,
    pub dragon_y: f32,
    pub dragon_timer: f32,
    pub trident_timer: f32,
    pub ring_fire_timer: f32,
    pub firewall_left_x: f32,
    pub firewall_right_x: f32,
    pub death_timer: f32,
    pub trans_timer: f32,
    pub cam_zoom: f32,
    pub cam_y_off: f32,
    pub plat_timer: f32,
    pub chip_timer: f32,
    pub hand_shot_timer: f32,
    pub swoop_spawn_timer: f32,
    pub swoop_atk_timer: f32,
    pub tear_timer: f32,
    pub p3_head_x: f32,
    pub p3_explo_timer: f32,
    pub imps: [DevilImp; MAX_DEVIL_IMPS],
    pub flames: [DevilFlame; MAX_DEVIL_FLAMES],
    pub plats: [DevilPlatform; MAX_DEVIL_PLATS],
    pub hazards: [DevilP3Hazard; MAX_DEVIL_HAZARDS],
    pub hands: [DevilHand; MAX_DEVIL_HANDS],
    pub swoopers: [DevilSwooper; MAX_DEVIL_SWOOPERS],
    pub boss_state: u8,
    pub sub_phase: u8,
    pub body_anim: u8,
    pub pattern_idx: u8,
    pub spider_next: bool,
    pub spider_offset_idx: u8,
    pub spider_attacks_left: u8,
    pub spider_anim: u8,
    pub spider_active: bool,
    pub arm_state: u8,
    pub arm_anim: u8,
    pub dragon_left: bool,
    pub dragon_state: u8,
    pub pitchfork_group: u8,
    pub pitchfork_idx: u8,
    pub bouncer_angle_idx: u8,
    pub spinner_angle_idx: u8,
    pub ring_angle_idx: u8,
    pub ring_next_order: u8,
    pub trident_parts_on: bool,
    pub imp_from_left: bool,
    pub hole_open: bool,
    pub go_sign_on: bool,
    pub plunging_hole: bool,
    pub underground: bool,
    pub bgm_p3_started: bool,
    pub grounded_plat: i8,
    pub plat_seq_idx: u8,
    pub chip_plat_idx: u8,
    pub chip_from_right: bool,
    pub p3_pattern_idx: u8,
    pub p3_head_anim: u8,
    pub bomb_on_left: bool,
    pub hand_left_turn: bool,
    pub hand_pink_idx: u8,
    pub swoop_slot_cursor: u8,
    pub tear_left_next: bool,
    pub whince_active: bool,
    pub _dpad0: u8,
    pub _dpad1: u8,
}
