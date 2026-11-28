use crate::math::{atan2f, cosf, sinf, sqrtf};
use crate::rng::next_rand;
use crate::types::*;

mod contact;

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

// Indices de animacion que coinciden con DevilP3Anim en devil_p3_atlas.h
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
pub const DEVIL_P2_END_HP: f32 = 665.0;  // 0.35 * 1900 (570 dmg en Fase 2)
pub const DEVIL_P3_END_HP: f32 = 190.0;  // 0.10 * 1900 (475 dmg en Fase 3; 190 dmg en Fase 4 -> 0)

// Coordenadas exactas de las 5 plataformas de poker (scene_level_devil.unity)
pub const PLAT_X: [f32; MAX_DEVIL_PLATS] = [-697.0, -372.0, 7.0, 350.0, 640.0];
pub const PLAT_BASE_Y: [f32; MAX_DEVIL_PLATS] = [-279.0, -344.0, -369.0, -345.0, -279.0];
pub const PLAT_HALF_W: f32 = 120.0;
pub const PLAT_TOP_OFF: f32 = 33.2;

const PLAT_RISE_SEQ: [u8; 15] = [0, 2, 1, 4, 3, 0, 4, 3, 1, 2, 0, 2, 4, 3, 1];
const SWOOPER_SLOTS_X: [f32; 13] = [
    -600.0, -300.0, 0.0, -400.0, 200.0, 400.0, -100.0, 500.0, -500.0, 300.0, -200.0, 100.0, 600.0,
];
const SWOOPER_SPAWNS: [(f32, f32); 5] = [
    (-331.9, 136.5),
    (-173.9, 249.5),
    (-14.9, 177.5),
    (184.1, 136.5),
    (290.1, 211.5),
];

// Pattern cycle en States.Main (Normal): [Head, Clap, Pitchfork, Clap, Head, Clap, Pitchfork]
const MAIN_PATTERNS: [u8; 7] = [0, 1, 2, 1, 0, 1, 2];

// Pattern cycle en States.GiantHead (Normal): 0 = BombEye, 1 = SkullEye (Golden Axe)
const GIANT_HEAD_PATTERNS: [u8; 18] = [0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1];

const SPIDER_OFFSETS: [f32; 20] = [
    -150.0, 50.0, -50.0, 300.0, -200.0, 50.0, 150.0, -300.0, 0.0, 100.0,
    -50.0, 200.0, 50.0, 0.0, 100.0, -150.0, 50.0, -250.0, 200.0, 0.0,
];

const BOUNCER_ANGLES: [f32; 11] = [55.0, 30.0, 35.0, 60.0, 40.0, 70.0, 20.0, 35.0, 50.0, 100.0, 200.0];
const SPINNER_ANGLES: [f32; 11] = [0.0, 10.0, -10.0, 0.0, 5.0, -5.0, -20.0, 20.0, 0.0, 30.0, -30.0];
const RING_ANGLES: [f32; 11] = [0.0, 10.0, -10.0, 25.0, 5.0, 30.0, -25.0, 15.0, 35.0, 20.0, -20.0];

// Local collision boxes for the dragon neck animation.
const DRAGON_ATTACK_DURATION: f32 = 98.0 / 24.0;
const DRAGON_COLS: [(f32, f32, f32, f32); 9] = [
    (575.0, 16.0, 40.8, 138.0),
    (437.2, 103.2, 60.3, 55.8),
    (337.0, 4.0, 40.8, 138.0),
    (195.2, -97.8, 101.4, 35.0),
    (82.2, -0.8, 37.3, 122.7),
    (-27.8, 95.2, 116.8, 38.1),
    (-195.8, -2.8, 145.9, 38.1),
    (-321.8, -91.8, 93.4, 38.1),
    (-471.8, -1.8, 143.7, 38.9),
];

// Tipos en DevilP3Hazard.kind
pub const HAZ_CHIP: u8 = 0;
pub const HAZ_CHIP_PIECE: u8 = 1;
pub const HAZ_BOMB: u8 = 2;
pub const HAZ_BOMB_EXPLO: u8 = 3;
pub const HAZ_AXE: u8 = 4;
pub const HAZ_SKULL: u8 = 5;
pub const HAZ_TEAR: u8 = 6;

fn rand_float(rng: &mut u32, min: f32, max: f32) -> f32 {
    let u = (next_rand(rng) & 0xFFFF) as f32 / 65535.0;
    min + (max - min) * u
}

fn rand_bool(rng: &mut u32) -> bool {
    (next_rand(rng) & 1) != 0
}

fn ease_out_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * sinf(t * core::f32::consts::FRAC_PI_2)
}

fn ease_in_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * (1.0 - cosf(t * core::f32::consts::FRAC_PI_2))
}

fn ease_in_out_sine(start: f32, end: f32, u: f32) -> f32 {
    let t = u.clamp(0.0, 1.0);
    start + (end - start) * 0.5 * (1.0 - cosf(t * core::f32::consts::PI))
}

pub fn init_devil_state(rng: &mut u32) -> DevilState {
    let spider_next = rand_bool(rng);
    let spider_offset_idx = (next_rand(rng) % (SPIDER_OFFSETS.len() as u32)) as u8;
    let pitchfork_group = (next_rand(rng) % 3) as u8;
    let group_len = if pitchfork_group == 1 { 4 } else { 3 };
    let pitchfork_idx = (next_rand(rng) % group_len) as u8;
    let bouncer_angle_idx = (next_rand(rng) % 11) as u8;
    let spinner_angle_idx = (next_rand(rng) % 11) as u8;
    let ring_angle_idx = (next_rand(rng) % 11) as u8;
    let imp_from_left = rand_bool(rng);
    let pattern_idx = (next_rand(rng) % 7) as u8;
    let plat_seq_idx = (next_rand(rng) % (PLAT_RISE_SEQ.len() as u32)) as u8;
    let chip_from_right = rand_bool(rng);
    let hand_left_turn = rand_bool(rng);
    let hand_pink_idx = (next_rand(rng) % 3) as u8;
    let swoop_slot_cursor = (next_rand(rng) % 13) as u8;

    let mut plats = [DevilPlatform {
        y: 0.0,
        prev_y: 0.0,
        timer: 0.0,
        state_id: 0,
        _pad0: 0,
        _pad1: 0,
        _pad2: 0,
    }; MAX_DEVIL_PLATS];
    for i in 0..MAX_DEVIL_PLATS {
        plats[i].y = PLAT_BASE_Y[i];
        plats[i].prev_y = PLAT_BASE_Y[i];
    }

    DevilState {
        sfx_flags: 0,
        sfx_p3_flags: 0,
        state_timer: 0.0,
        hesitate_timer: 1.0,
        imp_timer: 3.0,
        arm_left_x: -1132.0,
        arm_right_x: 1126.0,
        arm_timer: 0.0,
        spider_x: 6.0,
        spider_y: 507.0,
        spider_timer: 0.0,
        dragon_x: -1639.0,
        dragon_y: -113.0,
        dragon_timer: 0.0,
        trident_timer: 0.0,
        ring_fire_timer: 0.0,
        firewall_left_x: -985.0,
        firewall_right_x: 1002.0,
        death_timer: 0.0,
        trans_timer: 0.0,
        cam_zoom: 1.0,
        cam_y_off: 0.0,
        plat_timer: 1.8,
        chip_timer: 2.0,
        hand_shot_timer: 3.2,
        swoop_spawn_timer: 3.5,
        swoop_atk_timer: 2.2,
        tear_timer: 2.0,
        p3_head_x: -35.0,
        p3_explo_timer: 0.0,
        imps: [DevilImp {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            hp: 0.0,
            hit_flash: 0.0,
            anim_time: 0.0,
            wait_timer: 0.0,
            scale: 1.0,
            active: false,
            foreground: false,
            state_id: 0,
            dir: 1,
        }; MAX_DEVIL_IMPS],
        flames: [DevilFlame {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            old_vx: 0.0,
            old_vy: 0.0,
            timer: 0.0,
            anim_time: 0.0,
            angle: 0.0,
            rot_speed: 0.0,
            bounce_timer: 0.0,
            active: false,
            parryable: false,
            parried_hidden: false,
            kind: 0,
            phase: 0,
            bounces_left: 0,
            order_idx: 0,
            _fpad: 0,
        }; MAX_DEVIL_FLAMES],
        plats,
        hazards: [DevilP3Hazard {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            origin_x: 0.0,
            origin_y: 0.0,
            timer: 0.0,
            anim_time: 0.0,
            active: false,
            parryable: false,
            kind: 0,
            sub_state: 0,
        }; MAX_DEVIL_HAZARDS],
        hands: [
            DevilHand {
                x: -1150.0,
                hand_y: 100.0,
                demon_y: 100.0,
                hp: 42.0,
                hit_flash: 0.0,
                timer: 0.0,
                anim_time: 0.0,
                state_id: 0,
                hand_anim: P3_HAND_LOOP,
                demon_anim: P3_FAT_IDLE,
                dir_up: false,
            },
            DevilHand {
                x: 1150.0,
                hand_y: 100.0,
                demon_y: 100.0,
                hp: 42.0,
                hit_flash: 0.0,
                timer: 0.0,
                anim_time: 0.0,
                state_id: 0,
                hand_anim: P3_HAND_LOOP,
                demon_anim: P3_FAT_IDLE,
                dir_up: false,
            },
        ],
        swoopers: [DevilSwooper {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            hp: 3.5,
            hit_flash: 0.0,
            anim_time: 0.0,
            active: false,
            state_id: 0,
            slot_idx: 0,
            facing_right: false,
        }; MAX_DEVIL_SWOOPERS],
        boss_state: DEVIL_STATE_INTRO,
        sub_phase: 0,
        body_anim: ANIM_INTRO_WAIT,
        pattern_idx,
        spider_next,
        spider_offset_idx,
        spider_attacks_left: 0,
        spider_anim: ANIM_SPIDER_FALL,
        spider_active: false,
        arm_state: 0,
        arm_anim: ANIM_ARM_START,
        dragon_left: true,
        dragon_state: 0,
        pitchfork_group,
        pitchfork_idx,
        bouncer_angle_idx,
        spinner_angle_idx,
        ring_angle_idx,
        ring_next_order: 0,
        trident_parts_on: false,
        imp_from_left,
        hole_open: false,
        go_sign_on: false,
        plunging_hole: false,
        underground: false,
        bgm_p3_started: false,
        grounded_plat: -1,
        plat_seq_idx,
        chip_plat_idx: if chip_from_right { 4 } else { 0 },
        chip_from_right,
        p3_pattern_idx: 0,
        p3_head_anim: P3_HEAD_IDLE,
        bomb_on_left: true,
        hand_left_turn,
        hand_pink_idx,
        swoop_slot_cursor,
        tear_left_next: true,
        whince_active: false,
        _dpad0: 0,
        _dpad1: 0,
    }
}

pub fn devil_head_hurtbox(state: &GameState) -> Option<(f32, f32, f32)> {
    let d = &state.devil;
    if !state.enemy.alive || d.underground || d.boss_state >= DEVIL_STATE_END_P1 {
        return None;
    }
    let (ox, oy, r) = match d.body_anim {
        ANIM_SPIDER_LOOP | ANIM_DRAGON_LEFT | ANIM_DRAGON_RIGHT | ANIM_DRAGON_MID_L | ANIM_DRAGON_MID_R => {
            return None;
        }
        ANIM_SPIDER_START if state.enemy.anim_time >= 0.45 => return None,
        ANIM_SPIDER_END if state.enemy.anim_time < 0.75 => return None,
        ANIM_RAM_START => (-2.0, 165.0, 68.0),
        ANIM_RAM_LOOP => (-2.5, 203.9, 68.0),
        ANIM_RAM_END if state.enemy.anim_time < 0.8 => (-2.0, 185.0, 68.0),
        ANIM_DRAGON_END if state.enemy.anim_time < 0.6 => (-2.0, 210.0, 68.0),
        ANIM_TRIDENT_HEAD => (-5.0, 132.0, 68.0),
        _ => (-24.0, 128.0, 67.4),
    };
    Some((6.0 + ox, 42.0 + oy, r))
}

/// # Safety
/// `state` must reference an initialized game state and `circle` must have room for three floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_head_circle(state: *const GameState, circle: *mut [f32; 3]) -> bool {
    let (Some(state), Some(circle)) = (unsafe { state.as_ref() }, unsafe { circle.as_mut() }) else {
        return false;
    };
    let Some((x, y, radius)) = devil_head_hurtbox(state) else { return false };
    *circle = [x, y, radius];
    true
}

fn circle_vs_aabb(cx: f32, cy: f32, r: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    let dx = ((cx - bx).abs() - bhw).max(0.0);
    let dy = ((cy - by).abs() - bhh).max(0.0);
    dx * dx + dy * dy <= r * r
}

enum SpiderCollider {
    Circle { x: f32, y: f32, radius: f32 },
    Box { x: f32, y: f32, half_w: f32, half_h: f32 },
}

fn spider_collider(d: &DevilState) -> Option<SpiderCollider> {
    if !d.spider_active {
        return None;
    }
    let x = d.spider_x;
    let (offset, radius) = match d.spider_anim {
        ANIM_SPIDER_SPLAT => match (d.spider_timer * 24.0) as u8 {
            // The first two impact frames still show the head above the ground.
            0 => (15.0, 88.0),
            1 => (-95.0, 70.0),
            2..=5 => {
                return Some(SpiderCollider::Box { x, y: d.spider_y - 260.0, half_w: 130.0, half_h: 32.0 });
            }
            frame => {
                // Follow the head as the flattened sprite lifts off the floor.
                let recovery = ((f32::from(frame) - 9.0) / 5.0).clamp(0.0, 1.0);
                (-225.0 + 390.0 * recovery, 90.0)
            }
        },
        ANIM_SPIDER_UP => (165.0, 90.0),
        _ => (63.7, 90.0),
    };
    Some(SpiderCollider::Circle { x, y: d.spider_y + offset, radius })
}

/// # Safety
/// `state` must point to an initialized game state and `bounds` must hold four floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_spider_collider(state: *const GameState, bounds: *mut [f32; 4]) -> u8 {
    let (Some(state), Some(bounds)) = (unsafe { state.as_ref() }, unsafe { bounds.as_mut() }) else {
        return 0;
    };
    match spider_collider(&state.devil) {
        Some(SpiderCollider::Circle { x, y, radius }) => {
            *bounds = [x, y, radius, radius];
            1
        }
        Some(SpiderCollider::Box { x, y, half_w, half_h }) => {
            *bounds = [x, y, half_w, half_h];
            2
        }
        None => 0,
    }
}

pub fn devil_boss_vuln(state: &GameState) -> bool {
    if !state.enemy.alive || state.level_won {
        return false;
    }
    let d = &state.devil;
    if d.boss_state == DEVIL_STATE_END_P1 || d.boss_state == DEVIL_STATE_P2_TRANS {
        return false;
    }
    if d.underground {
        return true;
    }
    devil_head_hurtbox(state).is_some() || d.spider_active || d.dragon_state != 0
}

fn dragon_boxes(d: &DevilState) -> impl Iterator<Item = (f32, f32, f32, f32)> + '_ {
    let facing = if d.dragon_left { 1.0 } else { -1.0 };
    DRAGON_COLS.iter().map(move |&(offset_x, offset_y, half_w, half_h)| {
        (d.dragon_x + offset_x * facing, d.dragon_y + offset_y, half_w, half_h)
    })
}

pub fn devil_boss_hit_circle(cx: f32, cy: f32, rad: f32, state: &GameState) -> bool {
    let d = &state.devil;
    if d.boss_state == DEVIL_STATE_END_P1 || d.boss_state == DEVIL_STATE_P2_TRANS || state.level_won {
        return false;
    }
    if d.underground {
        // devil_giant_head.BoxCollider2D (ojo izquierdo) + CollisionChild (ojo derecho)
        let hx = d.p3_head_x;
        let lx = hx - 166.0;
        let ly = 27.0;
        let rx = hx + 218.2;
        let ry = 23.6;
        return circle_vs_aabb(cx, cy, rad, lx, ly, 50.0, 128.0)
            || circle_vs_aabb(cx, cy, rad, rx, ry, 52.0, 136.0);
    }

    // 1. Cabeza en el trono (Idle, Ram, Trident, inicio/fin de Spider y Dragon)
    if let Some((hx, hy, hr)) = devil_head_hurtbox(state) {
        let dx = cx - hx;
        let dy = cy - hy;
        let r = hr + rad;
        if dx * dx + dy * dy <= r * r {
            return true;
        }
    }

    // 2. Spider_Head (DamageReceiverChild -> Sitting_Devil)
    let spider_hit = match spider_collider(d) {
        Some(SpiderCollider::Circle { x, y, radius }) => {
            let dx = cx - x;
            let dy = cy - y;
            dx * dx + dy * dy <= (radius + rad) * (radius + rad)
        }
        Some(SpiderCollider::Box { x, y, half_w, half_h }) => circle_vs_aabb(cx, cy, rad, x, y, half_w, half_h),
        None => false,
    };
    if spider_hit {
        return true;
    }

    d.dragon_state != 0
        && dragon_boxes(d).any(|(x, y, half_w, half_h)| {
            circle_vs_aabb(cx, cy, rad, x, y, half_w, half_h)
        })
}

pub fn apply_devil_boss_damage(state: &mut GameState, dmg: f32) {
    let d_state = state.devil.boss_state;
    if d_state != DEVIL_STATE_END_P1 && d_state != DEVIL_STATE_P2_TRANS && !state.level_won {
        state.enemy.hp = (state.enemy.hp - dmg).max(0.0);
    }
}

fn phase_change_requested(state: &GameState) -> bool {
    let threshold = match state.devil.boss_state {
        DEVIL_STATE_INTRO..=DEVIL_STATE_PITCHFORK => DEVIL_P1_END_HP,
        DEVIL_STATE_P2_GIANT => DEVIL_P2_END_HP,
        DEVIL_STATE_P3_HANDS => DEVIL_P3_END_HP,
        DEVIL_STATE_P4_TEARS => 0.0,
        _ => return false,
    };
    state.enemy.hp <= threshold
}

fn advance_pending_phase(state: &mut GameState) -> bool {
    if !phase_change_requested(state) {
        return false;
    }

    let d = &state.devil;
    let platforms_settled = d.plats.iter().all(|p| !(1..=3).contains(&p.state_id));
    match d.boss_state {
        DEVIL_STATE_IDLE if d.flames.iter().all(|f| !f.active) => start_phase1_defeat(state),
        DEVIL_STATE_P2_GIANT if d.sub_phase == 0 && platforms_settled => start_phase3_hands(state),
        DEVIL_STATE_P3_HANDS
            if !d.whince_active
                && d.p3_head_anim == P3_HEAD_GRIMACE
                && platforms_settled
                && d.hands.iter().all(|h| {
                    !matches!(h.state_id, 1 | 2 | 4)
                        && !(h.state_id == 3 && h.demon_anim == P3_FAT_ATK)
                })
                && d.swoopers.iter().all(|sw| !sw.active || sw.state_id == 3) =>
        {
            start_phase4_tears(state);
        }
        DEVIL_STATE_P4_TEARS if d.p3_head_anim == P3_HEAD_CRY => on_final_knockout(state),
        _ => return false,
    }
    true
}

pub fn imp_hurtbox(imp: &DevilImp) -> (f32, f32, f32, f32) {
    let cx = imp.x + 120.0 * (imp.dir as f32);
    let cy = imp.y - 70.0;
    (cx, cy, 25.0, 70.0)
}

pub fn check_devil_minion_peashot(state: &mut GameState, bx: f32, by: f32) -> bool {
    // 1. Imps en Fase 1
    if !state.devil.underground {
        for imp_idx in 0..MAX_DEVIL_IMPS {
            let imp = state.devil.imps[imp_idx];
            if imp.active && imp.foreground {
                let (icx, icy, ihw, ihh) = imp_hurtbox(&imp);
                if circle_vs_aabb(bx, by, PEASHOT_RADIUS, icx, icy, ihw, ihh) {
                    state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                    state.devil.imps[imp_idx].hp -= BULLET_DAMAGE;
                    state.devil.imps[imp_idx].hit_flash = 0.125;
                    if state.devil.imps[imp_idx].hp < 0.0 {
                        state.devil.imps[imp_idx].active = false;
                        state.devil.sfx_flags |= DEVIL_SFX_IMP_DEATH;
                        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, icx, icy, 0.0, 0.0, 0.0, 0.0, 1);
                    }
                    return true;
                }
            }
        }
        return false;
    }

    // 2. Demonios murcielago azules de las Manos (Fase 3, 42 HP)
    for h_idx in 0..MAX_DEVIL_HANDS {
        let h = state.devil.hands[h_idx];
        if h.state_id == 2 || h.state_id == 3 {
            let dx = bx - h.x;
            let dy = by - (h.demon_y - 25.0);
            let r = 135.0 + PEASHOT_RADIUS;
            if dx * dx + dy * dy <= r * r {
                state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                state.devil.hands[h_idx].hp -= BULLET_DAMAGE;
                state.devil.hands[h_idx].hit_flash = 0.125;
                if state.devil.hands[h_idx].hp < 0.0 {
                    state.devil.hands[h_idx].state_id = 4; // DyingSink
                    state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
                    state.devil.hands[h_idx].anim_time = 0.0;
                    state.devil.hands[h_idx].timer = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_DIE;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, h.x, h.demon_y, 0.0, 0.0, 0.0, 0.0, 1);
                }
                return true;
            }
        }
    }

    // 3. Swoopers morados voladores (Fase 3, 3.5 HP)
    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw) {
            if circle_vs_aabb(bx, by, PEASHOT_RADIUS, x, y, half_w, half_h) {
                state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                state.devil.swoopers[s_idx].hp -= BULLET_DAMAGE;
                state.devil.swoopers[s_idx].hit_flash = 0.125;
                if state.devil.swoopers[s_idx].hp < 0.0 {
                    state.devil.swoopers[s_idx].active = false;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_DIE;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
                }
                return true;
            }
        }
    }

    false
}

pub fn check_devil_minion_ex(state: &mut GameState, cx: f32, cy: f32) -> bool {
    if !state.devil.underground {
        for imp_idx in 0..MAX_DEVIL_IMPS {
            let imp = state.devil.imps[imp_idx];
            if imp.active && imp.foreground {
                let (icx, icy, ihw, ihh) = imp_hurtbox(&imp);
                if circle_vs_aabb(cx, cy, EX_RADIUS, icx, icy, ihw, ihh) {
                    state.devil.imps[imp_idx].active = false;
                    state.devil.sfx_flags |= DEVIL_SFX_IMP_DEATH;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, icx, icy, 0.0, 0.0, 0.0, 0.0, 1);
                    return true;
                }
            }
        }
        return false;
    }

    for h_idx in 0..MAX_DEVIL_HANDS {
        let h = state.devil.hands[h_idx];
        if h.state_id == 2 || h.state_id == 3 {
            let dx = cx - h.x;
            let dy = cy - (h.demon_y - 25.0);
            let r = 135.0 + EX_RADIUS;
            if dx * dx + dy * dy <= r * r {
                state.devil.hands[h_idx].hp -= EX_DAMAGE;
                state.devil.hands[h_idx].hit_flash = 0.125;
                if state.devil.hands[h_idx].hp < 0.0 {
                    state.devil.hands[h_idx].state_id = 4;
                    state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
                    state.devil.hands[h_idx].anim_time = 0.0;
                    state.devil.hands[h_idx].timer = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_DIE;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, h.x, h.demon_y, 0.0, 0.0, 0.0, 0.0, 1);
                }
                return true;
            }
        }
    }

    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw) {
            if circle_vs_aabb(cx, cy, EX_RADIUS, x, y, half_w, half_h) {
                state.devil.swoopers[s_idx].active = false;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_DIE;
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
                return true;
            }
        }
    }

    false
}

pub fn step_devil_intro(state: &mut GameState, prev_t: f32, cur_t: f32, dt: f32) {
    state.enemy.anim_time += dt;
    if prev_t < 0.25 && cur_t >= 0.25 {
        state.devil.sfx_flags |= DEVIL_SFX_INTRO_PUPILS;
        state.devil.body_anim = ANIM_INTRO;
        state.enemy.anim_time = cur_t - 0.25;
    } else if state.devil.body_anim == ANIM_INTRO && state.enemy.anim_time >= 13.0 / 24.0 {
        state.devil.body_anim = ANIM_IDLE;
        state.devil.boss_state = DEVIL_STATE_IDLE;
        state.enemy.anim_time = 0.0;
    }
    if let Some((hx, hy, hr)) = devil_head_hurtbox(state) {
        state.enemy.x = hx;
        state.enemy.y = hy;
        state.enemy.half_w = hr;
        state.enemy.half_h = hr;
    }
}

fn start_phase1_defeat(state: &mut GameState) {
    if state.devil.boss_state >= DEVIL_STATE_END_P1 {
        return;
    }
    state.devil.boss_state = DEVIL_STATE_END_P1;
    state.devil.sub_phase = 0;
    state.devil.body_anim = ANIM_DEATH_START;
    state.devil.death_timer = 0.0;
    state.enemy.anim_time = 0.0;
    state.devil.trident_parts_on = false;
    state.devil.spider_active = false;
    state.devil.arm_state = 0;
    state.devil.dragon_state = 0;
    state.devil.sfx_flags |= DEVIL_SFX_P1_DEATH;

    for i in 0..MAX_DEVIL_IMPS {
        let imp = state.devil.imps[i];
        if imp.active {
            if imp.foreground {
                let (icx, icy, _, _) = imp_hurtbox(&imp);
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, icx, icy, 0.0, 0.0, 0.0, 0.0, 1);
                state.devil.sfx_flags |= DEVIL_SFX_IMP_DEATH;
            }
            state.devil.imps[i].active = false;
        }
    }
    for fl in &mut state.devil.flames {
        fl.active = false;
    }
}

pub fn start_underground_transition(state: &mut GameState) {
    if state.devil.boss_state >= DEVIL_STATE_P2_TRANS {
        return;
    }
    state.devil.boss_state = DEVIL_STATE_P2_TRANS;
    state.devil.sub_phase = 0;
    state.devil.trans_timer = 0.0;
    state.devil.hole_open = false;
    state.devil.go_sign_on = false;
    state.devil.plunging_hole = false;
    state.devil.sfx_flags |= DEVIL_SFX_TRANS_STING;
    state.enemy.phase = 1; // Retrato y frase de Fase 2 en Death Card
    state.devil.p3_head_anim = P3_HEAD_INTRO;
    state.enemy.anim_time = 0.0;
    for b in &mut state.bullets {
        b.active = false;
    }
    for ex in &mut state.ex_bullets {
        ex.active = false;
    }
}

pub fn step_player_transition(state: &mut GameState, dt: f32) {
    const REVEAL_TIME: f32 = 1.1;
    const HEAD_INTRO_DURATION: f32 = 28.0 / 12.0; // DEVIL_P3_HEAD_INTRO
    let prev = state.devil.trans_timer;
    state.devil.trans_timer += dt;
    let t = state.devil.trans_timer;

    // 0.0..2.2s: scroll vertical hacia el infierno subterraneo + zoom 1.0 -> 0.811
    let u = (t / 2.2).clamp(0.0, 1.0);
    state.devil.cam_zoom = 1.0 + (0.811 - 1.0) * ease_in_out_sine(0.0, 1.0, u);
    state.devil.cam_y_off = sinf(u * core::f32::consts::PI) * 90.0;

    if prev < REVEAL_TIME && t >= REVEAL_TIME {
        state.devil.underground = true;
        state.devil.bgm_p3_started = true;
        state.enemy.anim_time = 0.0;
        // Phase2P1Spawn = (-363, -254) cayendo sobre Plataforma 1 (-372, top = -310.8)
        state.x = -363.0;
        state.y = 220.0;
        state.facing = 1;
        state.grounded = false;
        state.devil.grounded_plat = -1;
    }

    if state.devil.underground {
        let top1 = state.devil.plats[1].y + PLAT_TOP_OFF;
        if state.y > top1 {
            state.y = (state.y - 780.0 * dt).max(top1);
        }
        state.ground_y = top1;
        if state.y <= top1 {
            state.y = top1;
            state.y_norm = 0.0;
            state.grounded = true;
            state.devil.grounded_plat = 1;
        }
    }

    if t >= 2.35 && state.enemy.anim_time >= HEAD_INTRO_DURATION {
        state.devil.cam_zoom = 0.811;
        state.devil.cam_y_off = 0.0;
        state.devil.boss_state = DEVIL_STATE_P2_GIANT;
        state.devil.sub_phase = 0;
        state.devil.p3_head_anim = P3_HEAD_IDLE;
        state.enemy.anim_time = 0.0;
        state.devil.hesitate_timer = 1.2;
        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_INTRO_END;
    }
}

pub fn step_devil_platforms(state: &mut GameState, dt: f32) {
    // 1. Actualizar movimiento de cada plataforma activa (DevilLevelPlatform.cs)
    for (p, &base_y) in PLAT_BASE_Y.iter().enumerate() {
        let mut pl = state.devil.plats[p];
        pl.prev_y = pl.y;
        match pl.state_id {
            1 => {
                // RaisingUp: 115 px @ 185 px/s = 0.6216s easeInOutSine
                const MOVE_T: f32 = 115.0 / 185.0;
                pl.timer += dt;
                pl.y = ease_in_out_sine(base_y, base_y + 115.0, pl.timer / MOVE_T);
                if pl.timer >= MOVE_T {
                    pl.y = base_y + 115.0;
                    pl.timer = 0.0;
                    pl.state_id = 2;
                }
            }
            2 => {
                // Hold en la cima (holdDelay = 1.0s)
                pl.timer += dt;
                if pl.timer >= 1.0 {
                    pl.timer = 0.0;
                    pl.state_id = 3;
                }
            }
            3 => {
                // Regresando a baseY
                const MOVE_T: f32 = 115.0 / 185.0;
                pl.timer += dt;
                pl.y = ease_in_out_sine(base_y + 115.0, base_y, pl.timer / MOVE_T);
                if pl.timer >= MOVE_T {
                    pl.y = base_y;
                    pl.timer = 0.0;
                    pl.state_id = 0;
                }
            }
            4 => {
                const SINK_T: f32 = 300.0 / 200.0;
                let sink_y = base_y - 300.0;
                let previous_progress = ease_in_sine(0.0, 1.0, pl.timer / SINK_T);
                pl.timer += dt;
                if pl.timer >= SINK_T || previous_progress >= 1.0 {
                    pl.y = sink_y;
                    pl.state_id = 5;
                } else {
                    // Use the remaining distance so a platform can sink from its current height.
                    let progress = ease_in_sine(0.0, 1.0, pl.timer / SINK_T);
                    let step = (progress - previous_progress) / (1.0 - previous_progress);
                    pl.y += (sink_y - pl.y) * step;
                }
            }
            _ => {}
        }
        state.devil.plats[p] = pl;
    }

    // 2. Selector de proxima plataforma que sube (riseDuringTearPhase = false en Fase 4)
    if matches!(state.devil.boss_state, DEVIL_STATE_P2_GIANT | DEVIL_STATE_P3_HANDS)
        && !phase_change_requested(state)
    {
        state.devil.plat_timer -= dt;
        if state.devil.plat_timer <= 0.0 {
            for _ in 0..PLAT_RISE_SEQ.len() {
                state.devil.plat_seq_idx = ((state.devil.plat_seq_idx as usize + 1) % PLAT_RISE_SEQ.len()) as u8;
                let pidx = PLAT_RISE_SEQ[state.devil.plat_seq_idx as usize] as usize;
                if state.devil.plats[pidx].state_id == 0 {
                    state.devil.plats[pidx].state_id = 1;
                    state.devil.plats[pidx].timer = 0.0;
                    break;
                }
            }
            state.devil.plat_timer = rand_float(&mut state.rng, 2.0, 3.5);
        }
    }
}

pub fn sync_grounded_platform(state: &mut GameState) {
    if state.grounded {
        let gp = state.devil.grounded_plat;
        if gp >= 0 && (gp as usize) < MAX_DEVIL_PLATS {
            let p = gp as usize;
            let pl = state.devil.plats[p];
            if pl.state_id != 5 && (state.x - PLAT_X[p]).abs() <= PLAT_HALF_W + 4.0 {
                let top = pl.y + PLAT_TOP_OFF;
                state.y = top;
                state.ground_y = top;
                return;
            }
        }
        // Salio del borde o la plataforma se hundio
        state.grounded = false;
        state.devil.grounded_plat = -1;
        state.y_norm = 0.0;
    }

    // Actualizar ground_y bajo Cuphead para proyectar la sombra sobre la plataforma correcta
    let mut shadow_y = -900.0f32;
    for (p, &px) in PLAT_X.iter().enumerate() {
        let pl = state.devil.plats[p];
        if pl.state_id != 5 && (state.x - px).abs() <= PLAT_HALF_W {
            let top = pl.y + PLAT_TOP_OFF;
            if top <= state.y + 8.0 && top > shadow_y {
                shadow_y = top;
            }
        }
    }
    state.ground_y = shadow_y;
}

pub fn handle_underground_platforms_and_pit(state: &mut GameState, prev_player_y: f32) -> bool {
    if state.grounded {
        return false;
    }

    // 1. Aterrizaje sobre cualquiera de las plataformas vivas
    if state.y_norm >= 0.0 {
        for (p, &px) in PLAT_X.iter().enumerate() {
            let pl = state.devil.plats[p];
            if pl.state_id == 5 {
                continue;
            }
            if (state.x - px).abs() <= PLAT_HALF_W {
                let prev_top = pl.prev_y + PLAT_TOP_OFF;
                let cur_top = pl.y + PLAT_TOP_OFF;
                if prev_player_y >= prev_top - 16.0 && state.y <= cur_top {
                    state.ground_y = cur_top;
                    state.devil.grounded_plat = p as i8;
                    return true;
                }
            }
        }
    }

    sync_grounded_platform(state);

    // 2. Caida al pozo de lava (LevelPit.cs @ y = -560): 1 de dano + gran impulso hacia arriba
    if state.y <= -560.0 {
        if state.invuln_timer <= 0.0 && !state.level_won {
            state.sfx_flags |= SFX_HIT | SFX_DAMAGE_CRACK;
            state.hp -= 1;
            crate::vfx::trigger_shake(state, 18.0, 0.55);
            if state.hp <= 0 {
                state.invuln_timer = 0.0;
                state.hit_stun_timer = 0.0;
                state.is_shooting = false;
                state.parry_timer = 0.0;
                state.sfx_flags |= SFX_PLAYER_DEATH;
                state.anim_id = 41;
                state.anim_time = 0.0;
                state.death_timer = 0.0;
                let dmg_dealt = (DEVIL_NORMAL_HP - state.enemy.hp).max(0.0);
                state.death_progress = (dmg_dealt / DEVIL_NORMAL_HP).clamp(0.0, 1.0);
                state.death_secret = false;
                return false;
            }
            state.invuln_timer = INVINCIBLE_TIME;
        }
        // OnPitKnockUp: impulsa alto para poder volver a una plataforma viva
        state.y = -555.0;
        state.hit_stun_timer = 0.0;
        state.y_norm = -1.22;
        state.jump_holding = false;
        state.air_dash_used = false;
        state.parry_ready = true;
        state.ex_air_able = true;
        state.sfx_flags |= SFX_JUMP;
    }

    false
}

fn spawn_imp(state: &mut GameState) {
    let from_left = state.devil.imp_from_left;
    state.devil.imp_from_left = !from_left;
    let dir: i8 = if from_left { 1 } else { -1 };
    let roll = next_rand(&mut state.rng) % 3;
    let peek_var = (next_rand(&mut state.rng) % 3) as u8;
    let (ix, iy, st) = if roll < 2 {
        // 2/3 de las veces asoma primero detras del trono (DevilLevelDemon.Create: Peek A/B/C)
        let px = if from_left { -124.5 } else { 133.1 };
        (px, -97.1, peek_var) // state_id 0..=2 = Peek A/B/C
    } else {
        let jx = if from_left { -219.0 } else { 219.0 };
        (jx, -49.0, 3) // state_id 3 = JumpOut directo
    };

    for imp in &mut state.devil.imps {
        if !imp.active {
            *imp = DevilImp {
                x: ix,
                y: iy,
                vx: 0.0,
                vy: 0.0,
                hp: 4.5,
                hit_flash: 0.0,
                anim_time: 0.0,
                wait_timer: 0.25, // Devil_Demon.prefab: frontWaitTime = 0.25f
                scale: 0.90,
                active: true,
                foreground: false,
                state_id: st,
                dir,
            };
            state.devil.sfx_flags |= DEVIL_SFX_IMP_SPAWN;
            break;
        }
    }
}

fn update_imps(state: &mut GameState, dt: f32) {
    if state.devil.boss_state < DEVIL_STATE_END_P1 && !phase_change_requested(state) {
        state.devil.imp_timer -= dt;
        if state.devil.imp_timer <= 0.0 {
            state.devil.imp_timer += 4.5;
            spawn_imp(state);
        }
    }

    for i in 0..MAX_DEVIL_IMPS {
        let mut imp = state.devil.imps[i];
        if !imp.active {
            continue;
        }
        let prev_anim_t = imp.anim_time;
        imp.anim_time += dt;
        if imp.hit_flash > 0.0 {
            imp.hit_flash = (imp.hit_flash - dt).max(0.0);
        }
        match imp.state_id {
            0..=2 => {
                // Peek A (27f), B (21f), C (21f) @ 24fps -> pasa a JumpOut
                let dur = if imp.state_id == 0 { 27.0 / 24.0 } else { 21.0 / 24.0 };
                if imp.anim_time >= dur {
                    imp.state_id = 3;
                    imp.anim_time = 0.0;
                    imp.x = if imp.dir > 0 { -219.0 } else { 219.0 };
                    imp.y = -49.0;
                }
            }
            3 => {
                // JumpOut: 10 frames @ 24fps = 0.4167s -> BgRun hacia PillarDestination
                if imp.anim_time >= 10.0 / 24.0 {
                    imp.state_id = 4;
                    imp.anim_time = 0.0;
                    let (px, py) = if imp.dir > 0 { (-893.0, -25.0) } else { (893.0, -25.0) };
                    let dx = px - imp.x;
                    let dy = py - imp.y;
                    let len = sqrtf(dx * dx + dy * dy).max(1.0);
                    imp.vx = (dx / len) * 550.0;
                    imp.vy = (dy / len) * 550.0;
                }
            }
            4 => {
                // Corriendo por el fondo detras de las columnas hacia el borde
                imp.x += imp.vx * dt;
                imp.y += imp.vy * dt;
                imp.scale = (imp.scale - 0.10 * dt).max(0.78);
                if imp.x.abs() > 860.0 {
                    imp.state_id = 5;
                    imp.wait_timer = 0.25;
                }
            }
            5 => {
                // Espera tras el pilar antes de irrumpir en primer plano
                imp.wait_timer -= dt;
                if imp.wait_timer <= 0.0 {
                    imp.state_id = 6;
                    imp.foreground = true;
                    imp.scale = 1.0;
                    imp.anim_time = 0.0;
                    imp.x = if imp.dir > 0 { -849.0 } else { 849.0 };
                    imp.y = -164.9;
                    imp.vx = (imp.dir as f32) * 550.0;
                    imp.vy = 0.0;
                }
            }
            _ => {
                // Corriendo por la arena en primer plano (color morado original completo!)
                imp.x += imp.vx * dt;
                const STEP_CYCLE: f32 = 15.0 / 24.0;
                let a = prev_anim_t % STEP_CYCLE;
                let b = a + dt;
                if (a < 0.042 && b >= 0.042) || (a < 0.333 && b >= 0.333) {
                    state.devil.sfx_flags |= DEVIL_SFX_IMP_STEP;
                }
                if (imp.dir > 0 && imp.x > 880.0) || (imp.dir < 0 && imp.x < -880.0) {
                    imp.active = false;
                }
            }
        }
        state.devil.imps[i] = imp;
    }
}

fn next_pitchfork_attack_type(state: &mut GameState) -> u8 {
    const P0: [u8; 3] = [4, 6, 5];
    const P1: [u8; 4] = [5, 4, 6, 4];
    const P2: [u8; 3] = [4, 5, 6];
    let seq: &[u8] = match state.devil.pitchfork_group {
        0 => &P0,
        1 => &P1,
        _ => &P2,
    };
    state.devil.pitchfork_idx = (state.devil.pitchfork_idx + 1) % (seq.len() as u8);
    seq[state.devil.pitchfork_idx as usize]
}

fn spawn_pitchfork_flames(state: &mut GameState) -> f32 {
    for fl in &mut state.devil.flames {
        fl.active = false;
    }
    let atk = next_pitchfork_attack_type(state);
    let center_y = 50.0f32;
    let radius = 300.0f32;
    let dormant = 1.0f32;

    state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_HEAD | DEVIL_SFX_PROJ_START;

    if atk == 4 {
        state.devil.bouncer_angle_idx = ((state.devil.bouncer_angle_idx as usize + 1) % BOUNCER_ANGLES.len()) as u8;
        let offset = BOUNCER_ANGLES[state.devil.bouncer_angle_idx as usize];
        let atk_delay = rand_float(&mut state.rng, 1.0, 1.5);
        let pink_idx = (next_rand(&mut state.rng) % 4) as usize;
        for i in 0..4 {
            let deg = (i as f32) * 90.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            let dx = cosf(rad);
            let dy = sinf(rad);
            let var = (next_rand(&mut state.rng) % 3) as u8;
            state.devil.flames[i] = DevilFlame {
                x: dx * radius,
                y: center_y + dy * radius,
                vx: dx * 725.0,
                vy: dy * 725.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant + atk_delay,
                anim_time: 0.0,
                angle: 0.0, // reutilizado como sparkle_timer
                rot_speed: 0.0,
                bounce_timer: 0.0,
                active: true,
                parryable: i == pink_idx,
                parried_hidden: false,
                kind: 0,
                phase: 0,
                bounces_left: 6,
                order_idx: i as u8,
                _fpad: var, // bits 0..1 = variacion orb A/B/C; bits 2..3 = eje de rebote
            };
        }
        0.0
    } else if atk == 5 {
        state.devil.spinner_angle_idx = ((state.devil.spinner_angle_idx as usize + 1) % SPINNER_ANGLES.len()) as u8;
        let offset = SPINNER_ANGLES[state.devil.spinner_angle_idx as usize];
        let rot_dir = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
        let rot_speed = rot_dir * 85.0;

        state.devil.flames[0] = DevilFlame {
            x: 0.0,
            y: center_y,
            vx: 0.0,
            vy: 0.0,
            old_vx: 0.0,
            old_vy: 0.0,
            timer: dormant + 5.0,
            anim_time: 0.0,
            angle: 0.0,
            rot_speed: 0.0,
            bounce_timer: 0.0,
            active: true,
            parryable: true,
            parried_hidden: false,
            kind: 1,
            phase: 0,
            bounces_left: 0,
            order_idx: 0,
            _fpad: 0,
        };
        for i in 0..4 {
            let deg = (i as f32) * 90.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            state.devil.flames[1 + i] = DevilFlame {
                x: cosf(rad) * radius,
                y: center_y + sinf(rad) * radius,
                vx: 0.0,
                vy: 0.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant,
                anim_time: 0.0,
                angle: deg,
                rot_speed,
                bounce_timer: 0.0,
                active: true,
                parryable: false,
                parried_hidden: false,
                kind: 2,
                phase: 0,
                bounces_left: 0,
                order_idx: i as u8,
                _fpad: 0,
            };
        }
        5.0 + 1.5
    } else {
        state.devil.ring_angle_idx = ((state.devil.ring_angle_idx as usize + 1) % RING_ANGLES.len()) as u8;
        let offset = RING_ANGLES[state.devil.ring_angle_idx as usize];
        let pink_idx = (next_rand(&mut state.rng) % 6) as usize;
        let reverse = rand_bool(&mut state.rng);
        let init_delay = rand_float(&mut state.rng, 1.0, 1.5);
        state.devil.ring_fire_timer = init_delay;
        state.devil.ring_next_order = 0;

        for i in 0..6 {
            let deg = (i as f32) * 60.0 + offset + 90.0;
            let rad = deg * core::f32::consts::PI / 180.0;
            let order = if i == 0 {
                0
            } else if reverse {
                (6 - i) as u8
            } else {
                i as u8
            };
            let var = (next_rand(&mut state.rng) % 3) as u8;
            state.devil.flames[i] = DevilFlame {
                x: cosf(rad) * radius,
                y: center_y + sinf(rad) * radius,
                vx: 0.0,
                vy: 0.0,
                old_vx: 0.0,
                old_vy: 0.0,
                timer: dormant,
                anim_time: 0.0,
                angle: deg,
                rot_speed: 0.0,
                bounce_timer: 0.0,
                active: true,
                parryable: i == pink_idx,
                parried_hidden: false,
                kind: 3,
                phase: 0,
                bounces_left: 0,
                order_idx: order,
                _fpad: var,
            };
        }
        init_delay + 5.0 * 0.7 + 1.5
    }
}

fn update_flames(state: &mut GameState, dt: f32) {
    let (player_cy, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    if state.devil.ring_next_order < 6 {
        let any_ring = state.devil.flames.iter().any(|f| f.active && f.kind == 3);
        if any_ring {
            state.devil.ring_fire_timer -= dt;
            if state.devil.ring_fire_timer <= 0.0 {
                let target_ord = state.devil.ring_next_order;
                state.devil.ring_next_order += 1;
                state.devil.ring_fire_timer = 0.70;
                for fl in &mut state.devil.flames {
                    if fl.active && fl.kind == 3 && fl.order_idx == target_ord {
                        let dx = state.x - fl.x;
                        let dy = player_cy - fl.y;
                        let len = sqrtf(dx * dx + dy * dy);
                        (fl.vx, fl.vy) = if len > 0.001 {
                            (dx / len * 565.0, dy / len * 565.0)
                        } else {
                            (0.0, -565.0)
                        };
                        fl.phase = 2;
                        state.devil.sfx_flags |= DEVIL_SFX_RING;
                        break;
                    }
                }
            }
        }
    }

    let mut center_pos = (0.0f32, 50.0f32);
    let mut center_alive = false;

    for i in 0..MAX_DEVIL_FLAMES {
        let mut fl = state.devil.flames[i];
        if !fl.active {
            continue;
        }
        fl.anim_time += dt;

        if fl.phase == 0 && fl.anim_time >= 1.0 {
            fl.phase = 1;
        }

        match fl.kind {
            0 => {
                // FourFlameBouncer (mantiene sprite Fire_Orb A/B/C al moverse + estela de chispas cada 0.10s!)
                if fl.phase >= 1 && fl.anim_time >= fl.timer {
                    fl.phase = 2;
                }
                if fl.phase == 2 {
                    fl.angle += dt;
                    if fl.angle >= 0.10 {
                        fl.angle -= 0.10;
                        let sk = if fl.parryable { VFX_DEVIL_SPARKLE_PINK } else { VFX_DEVIL_SPARKLE };
                        // Start behind the moving orb so the sparkle is visible as it leaves.
                        let trail_x = fl.x - fl.vx * 0.035;
                        let trail_y = fl.y - fl.vy * 0.035;
                        crate::vfx::spawn_vfx(state, sk, 0, trail_x, trail_y, 0.0, 0.0, 0.0, 0.0, 1);
                    }
                    if fl.bounce_timer > 0.0 {
                        fl.bounce_timer += dt;
                        if fl.bounce_timer > 1.0 / 12.0 {
                            fl.vx = fl.old_vx;
                            fl.vy = fl.old_vy;
                            fl.bounce_timer = 0.0;
                            fl._fpad &= 0x03;
                        }
                    } else {
                        fl.x += fl.vx * dt;
                        fl.y += fl.vy * dt;
                        let r = 30.0;
                        if fl.bounces_left > 0 {
                            if (fl.vx < 0.0 && fl.x < -700.0 + r) || (fl.vx > 0.0 && fl.x > 700.0 - r) {
                                fl.x = fl.x.clamp(-700.0 + r, 700.0 - r);
                                fl.old_vx = -fl.vx;
                                fl.old_vy = fl.vy;
                                fl.vx = 0.0;
                                fl.vy = 0.0;
                                fl.bounce_timer = dt;
                                fl._fpad = (fl._fpad & 0x03) | (1 << 2); // wall squash
                                fl.bounces_left -= 1;
                                state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            } else if fl.vy > 0.0 && fl.y > 360.0 - r {
                                fl.y = 360.0 - r;
                                fl.old_vx = fl.vx;
                                fl.old_vy = -fl.vy;
                                fl.vx = 0.0;
                                fl.vy = 0.0;
                                fl.bounce_timer = dt;
                                fl._fpad = (fl._fpad & 0x03) | (2 << 2); // ceiling squash
                                fl.bounces_left -= 1;
                                state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            }
                        }
                        if fl.vy < 0.0 && fl.y < DEVIL_GROUND_Y + r {
                            fl.y = DEVIL_GROUND_Y + r;
                            fl.old_vx = fl.vx;
                            fl.old_vy = -fl.vy;
                            fl.vx = 0.0;
                            fl.vy = 0.0;
                            fl.bounce_timer = dt;
                            fl._fpad = (fl._fpad & 0x03) | (2 << 2); // ground squash
                            fl.bounces_left = fl.bounces_left.saturating_sub(1);
                            state.devil.sfx_flags |= DEVIL_SFX_BOUNCE;
                            let vkind = if fl.parryable { VFX_DEVIL_BOUNCE_PINK } else { VFX_DEVIL_BOUNCE };
                            crate::vfx::spawn_vfx(state, vkind, 0, fl.x, DEVIL_GROUND_Y + 12.0, 0.0, 0.0, 0.0, 0.0, 1);
                        }
                        if fl.bounces_left == 0 && (fl.x.abs() > 780.0 || fl.y > 440.0 || fl.y < -400.0) {
                            fl.active = false;
                        }
                    }
                }
            }
            1 => {
                if fl.phase >= 1 {
                    fl.phase = 2;
                    let t_act = fl.anim_time - 1.0;
                    if fl.anim_time < fl.timer {
                        if state.x > fl.x {
                            fl.vx = (fl.vx + 350.0 * dt).min(275.0);
                        } else {
                            fl.vx = (fl.vx - 350.0 * dt).max(-275.0);
                        }
                        fl.angle = if state.x > fl.x { 1.0 } else { -1.0 };
                    } else {
                        let dir = if fl.angle >= 0.0 { 1.0 } else { -1.0 };
                        fl.vx = (fl.vx + dir * 350.0 * dt).clamp(-275.0, 275.0);
                    }
                    fl.x += fl.vx * dt;
                    fl.y = 50.0 + sinf(t_act * core::f32::consts::TAU / 1.5) * 10.0;
                    if fl.x.abs() > 1200.0 {
                        fl.active = false;
                    }
                }
                if fl.active {
                    center_pos = (fl.x, fl.y);
                    center_alive = true;
                }
            }
            2 => {
                if !center_alive {
                    fl.active = false;
                } else {
                    if fl.phase >= 1 {
                        fl.phase = 2;
                        fl.angle += fl.rot_speed * dt;
                    }
                    let rad = fl.angle * core::f32::consts::PI / 180.0;
                    fl.x = center_pos.0 + cosf(rad) * 300.0;
                    fl.y = center_pos.1 + sinf(rad) * 300.0;
                }
            }
            _ => {
                if fl.phase == 2 {
                    fl.x += fl.vx * dt;
                    fl.y += fl.vy * dt;
                    if fl.x.abs() > 800.0 || fl.y.abs() > 500.0 {
                        fl.active = false;
                    }
                }
            }
        }
        state.devil.flames[i] = fl;
    }
}

fn start_next_pattern(state: &mut GameState) {
    let pat = MAIN_PATTERNS[(state.devil.pattern_idx as usize) % MAIN_PATTERNS.len()];
    state.devil.pattern_idx = (state.devil.pattern_idx + 1) % (MAIN_PATTERNS.len() as u8);
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.enemy.anim_time = 0.0;

    match pat {
        0 => {
            if state.devil.spider_next {
                state.devil.spider_next = false;
                state.devil.boss_state = DEVIL_STATE_SPIDER;
                state.devil.body_anim = ANIM_SPIDER_START;
                state.devil.spider_attacks_left = 3 + (next_rand(&mut state.rng) % 4) as u8;
                state.devil.sfx_flags |= DEVIL_SFX_SPIDER_INTRO;
            } else {
                state.devil.spider_next = true;
                state.devil.boss_state = DEVIL_STATE_DRAGON;
                state.devil.body_anim = ANIM_DRAGON_START;
                state.devil.dragon_left = rand_bool(&mut state.rng);
                state.devil.dragon_state = 0;
                state.devil.sfx_flags |= DEVIL_SFX_DRAGON_START;
            }
        }
        1 => {
            state.devil.boss_state = DEVIL_STATE_CLAP;
            state.devil.body_anim = ANIM_RAM_START;
            state.devil.sfx_flags |= DEVIL_SFX_RAM_START;
        }
        _ => {
            state.devil.boss_state = DEVIL_STATE_PITCHFORK;
            state.devil.body_anim = ANIM_TRIDENT_START;
            state.devil.trident_parts_on = false;
        }
    }
}

// ======================= FASES 2, 3 Y 4 SUBTERRANEAS =======================

fn spawn_p3_hazard(state: &mut GameState, h: DevilP3Hazard) {
    for slot in &mut state.devil.hazards {
        if !slot.active {
            *slot = h;
            return;
        }
    }
}

fn start_phase3_hands(state: &mut GameState) {
    state.devil.boss_state = DEVIL_STATE_P3_HANDS;
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.devil.p3_head_x = -35.0;
    state.devil.p3_head_anim = P3_HEAD_TRANS_A;
    state.enemy.anim_time = 0.0;
    state.enemy.phase = 2; // Retrato y frase de Fase 3
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HURT_TRANS;

    // Hundir plataformas exteriores 0 (-697) y 4 (+640): quedan 3 plataformas!
    for &pidx in &[0usize, 4usize] {
        if state.devil.plats[pidx].state_id != 5 {
            state.devil.plats[pidx].state_id = 4;
            state.devil.plats[pidx].timer = 0.0;
        }
    }

    // Iniciar aparicion escalonada de las dos manos gigantes (initialSpawnDelay = 1.0..2.0s)
    let d0 = rand_float(&mut state.rng, 1.0, 1.8);
    let d1 = d0 + rand_float(&mut state.rng, 1.0, 1.8);
    state.devil.hands[0] = DevilHand {
        x: -1150.0,
        hand_y: 100.0,
        demon_y: 100.0,
        hp: 42.0,
        hit_flash: 0.0,
        timer: d0,
        anim_time: 0.0,
        state_id: 5, // esperando spawn inicial
        hand_anim: P3_HAND_LOOP,
        demon_anim: P3_FAT_IDLE,
        dir_up: false,
    };
    state.devil.hands[1] = DevilHand {
        x: 1150.0,
        hand_y: 100.0,
        demon_y: 100.0,
        hp: 42.0,
        hit_flash: 0.0,
        timer: d1,
        anim_time: 0.0,
        state_id: 5,
        hand_anim: P3_HAND_LOOP,
        demon_anim: P3_FAT_IDLE,
        dir_up: false,
    };
    state.devil.hand_shot_timer = 3.2;
    state.devil.swoop_spawn_timer = rand_float(&mut state.rng, 3.0, 4.0);
    state.devil.swoop_atk_timer = rand_float(&mut state.rng, 2.0, 2.9);
}

fn start_phase4_tears(state: &mut GameState) {
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.devil.sub_phase = 0;
    state.devil.state_timer = 0.0;
    state.devil.p3_head_x = -35.0;
    state.devil.p3_head_anim = P3_HEAD_TRANS_B;
    state.enemy.anim_time = 0.0;
    state.enemy.phase = 3;
    state.devil.whince_active = false;
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HURT_TRANS;

    // Hundir plataformas 1 (-372) y 3 (+350) (y 0,4 si seguian vivas): queda SOLO la central (2: x=7)!
    for pidx in [0usize, 1, 3, 4] {
        if state.devil.plats[pidx].state_id < 4 {
            state.devil.plats[pidx].state_id = 4;
            state.devil.plats[pidx].timer = 0.0;
        }
    }

    // Matar manos y swoopers activos igual que DevilLevelGiantHead.tears_cr
    for h_idx in 0..MAX_DEVIL_HANDS {
        let h = state.devil.hands[h_idx];
        if h.state_id != 0 && h.state_id != 5 {
            state.devil.hands[h_idx].state_id = 4;
            state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
            state.devil.hands[h_idx].timer = 0.0;
            state.devil.hands[h_idx].anim_time = 0.0;
        } else {
            state.devil.hands[h_idx].state_id = 0;
        }
    }
    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if sw.active {
            crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
            state.devil.swoopers[s_idx].active = false;
        }
    }
    state.devil.tear_timer = 2.0;
}

fn on_final_knockout(state: &mut GameState) {
    state.enemy.hp = 0.0;
    state.level_won = true;
    state.is_shooting = false;
    state.sfx_flags |= SFX_KNOCKOUT;
    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_DEAD_LOOP;
    state.devil.p3_head_anim = P3_HEAD_DEAD;
    state.devil.p3_head_x = -35.0;
    state.enemy.anim_time = 0.0;
    state.devil.p3_explo_timer = 0.15;
    for h in &mut state.devil.hazards {
        h.active = false;
    }
    for sw in &mut state.devil.swoopers {
        sw.active = false;
    }
    for hd in &mut state.devil.hands {
        hd.state_id = 0;
    }
}

pub fn step_devil_win_explosions(state: &mut GameState, dt: f32) {
    state.enemy.anim_time += dt;
    state.devil.p3_explo_timer -= dt;
    if state.devil.p3_explo_timer <= 0.0 && state.win_timer < 4.5 {
        state.devil.p3_explo_timer = 0.22;
        let rx = rand_float(&mut state.vfx_rng, -240.0, 200.0);
        let ry = rand_float(&mut state.vfx_rng, -90.0, 220.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, rx, ry, 0.0, 0.0, 0.0, 0.0, 1);
        state.sfx_flags |= SFX_BOSS_EXPLO;
    }
}

fn update_p3_chips_and_hazards(state: &mut GameState, dt: f32) {
    // 1. Spawner continuo de fichas de poker en llamas (DevilLevelGiantHead.fireballs_cr: delay=3.5s)
    state.devil.chip_timer -= dt;
    if state.devil.chip_timer <= 0.0 {
        let mut found_plat = None;
        for _ in 0..MAX_DEVIL_PLATS {
            let idx = state.devil.chip_plat_idx as usize;
            state.devil.chip_plat_idx = if state.devil.chip_from_right {
                ((idx + MAX_DEVIL_PLATS - 1) % MAX_DEVIL_PLATS) as u8
            } else {
                ((idx + 1) % MAX_DEVIL_PLATS) as u8
            };
            if state.devil.plats[idx].state_id != 5 {
                found_plat = Some(idx);
                break;
            }
        }
        if let Some(pidx) = found_plat {
            spawn_p3_hazard(
                state,
                DevilP3Hazard {
                    x: PLAT_X[pidx],
                    y: 520.0,
                    vx: 0.0,
                    vy: -215.0, // fallSpeed = 215, fallAcceleration = 515
                    origin_x: pidx as f32,
                    origin_y: 0.0,
                    timer: 0.0,
                    anim_time: 0.0,
                    active: true,
                    parryable: false,
                    kind: HAZ_CHIP,
                    sub_state: 0,
                },
            );
            state.devil.chip_timer = 3.5;
        } else {
            state.devil.chip_timer = 0.5;
        }
    }

    // 2. Actualizar todos los proyectiles y peligros de Fases 2-4
    for i in 0..MAX_DEVIL_HAZARDS {
        let mut h = state.devil.hazards[i];
        if !h.active {
            continue;
        }
        h.anim_time += dt;

        match h.kind {
            HAZ_CHIP => {
                h.vy -= 515.0 * dt;
                h.y += h.vy * dt;
                // Romperse en pedazos al chocar con su plataforma o caer al fondo
                let pidx = (h.origin_x as usize).min(MAX_DEVIL_PLATS - 1);
                let pl = state.devil.plats[pidx];
                let hit_plat = pl.state_id != 5 && contact::chip_bottom(&h) <= pl.y + PLAT_TOP_OFF;
                if hit_plat || h.y < -560.0 {
                    h.active = false;
                    state.devil.hazards[i] = h;
                    if hit_plat {
                        let py = pl.y + PLAT_TOP_OFF + 12.0;
                        crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, h.x, py, 0.0, 0.0, 0.0, 0.0, 1);
                        for s in 0..2u8 {
                            let sx = if s == 0 { -210.0 } else { 210.0 };
                            spawn_p3_hazard(
                                state,
                                DevilP3Hazard {
                                    x: h.x,
                                    y: py,
                                    vx: sx,
                                    vy: 420.0,
                                    origin_x: 0.0,
                                    origin_y: 0.0,
                                    timer: 0.0,
                                    anim_time: 0.0,
                                    active: true,
                                    parryable: false,
                                    kind: HAZ_CHIP_PIECE,
                                    sub_state: s,
                                },
                            );
                        }
                    }
                    continue;
                }
            }
            HAZ_CHIP_PIECE => {
                h.vy -= 1450.0 * dt;
                h.x += h.vx * dt;
                h.y += h.vy * dt;
                if h.y < -600.0 || h.anim_time > 1.2 {
                    h.active = false;
                }
            }
            HAZ_BOMB => {
                // DevilLevelBomb: 0.5s saliendo +-300px -> 2.2s Lissajous (200*sin(2t), 100*sin(5t)) -> Explode!
                if h.sub_state == 0 {
                    h.timer += dt;
                    let u = (h.timer / 0.50).clamp(0.0, 1.0);
                    let target_x = h.origin_x + h.vx * 300.0;
                    h.x = h.origin_x + (target_x - h.origin_x) * u;
                    if h.timer >= 0.50 {
                        h.origin_x = target_x;
                        h.timer = 0.0;
                        h.sub_state = 1;
                    }
                } else {
                    h.timer += dt;
                    let sx = if h.vx >= 0.0 { 1.0 } else { -1.0 };
                    let sy = if h.vy >= 0.0 { 1.0 } else { -1.0 };
                    h.x = h.origin_x + sinf(h.timer * 2.0 * sx) * 200.0;
                    h.y = h.origin_y + sinf(h.timer * 5.0 * sy) * 100.0;
                    if h.timer >= 2.20 {
                        let ex = h.x;
                        let ey = h.y;
                        h.active = false;
                        state.devil.hazards[i] = h;
                        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_EXPLO;
                        crate::vfx::trigger_shake(state, 22.0, 0.65);
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: ex,
                                y: ey,
                                vx: 0.0,
                                vy: 0.0,
                                origin_x: 0.0,
                                origin_y: 0.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: false,
                                kind: HAZ_BOMB_EXPLO,
                                sub_state: 0,
                            },
                        );
                        continue;
                    }
                }
            }
            HAZ_BOMB_EXPLO => {
                contact::update_explosion(&mut h);
            }
            HAZ_AXE => {
                // DevilLevelSkull (Golden Axe): Start (13/24=0.542s) -> 0.75s hacia jugador @ 315 px/s -> espiral @ 165 deg/s, 198 px/s
                if h.sub_state == 0 {
                    if h.anim_time >= 13.0 / 24.0 {
                        let dx = state.x - h.x;
                        let dy = (state.y + 45.0) - h.y;
                        let len = sqrtf(dx * dx + dy * dy).max(1.0);
                        h.vx = (dx / len) * 315.0;
                        h.vy = (dy / len) * 315.0;
                        h.origin_x = atan2f(dy, dx);
                        h.origin_y = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
                        h.timer = 0.0;
                        h.sub_state = 1;
                    }
                } else if h.sub_state == 1 {
                    h.timer += dt;
                    h.x += h.vx * dt;
                    h.y += h.vy * dt;
                    if h.timer >= 0.75 {
                        h.vx = h.x; // spiralOrigin.x
                        h.vy = h.y; // spiralOrigin.y
                        h.timer = 0.0;
                        h.sub_state = 2;
                    }
                } else {
                    h.timer += dt;
                    let rot_rad = h.origin_x + h.origin_y * (165.0 * core::f32::consts::PI / 180.0) * h.timer;
                    let dist = 198.0 * h.timer;
                    h.x = h.vx + cosf(rot_rad) * dist;
                    h.y = h.vy + sinf(rot_rad) * dist;
                    if h.x.abs() > 1350.0 || h.y.abs() > 950.0 {
                        h.active = false;
                    }
                }
            }
            HAZ_SKULL => {
                h.x += h.vx * dt;
                if h.x.abs() > 1100.0 {
                    h.active = false;
                }
            }
            _ => {
                // HAZ_TEAR: cae a speed = 465 px/s, rosa parreable!
                h.y -= 465.0 * dt;
                if h.y < -620.0 {
                    h.active = false;
                }
            }
        }

        state.devil.hazards[i] = h;
    }
}

fn update_hands_and_swoopers(state: &mut GameState, dt: f32) {
    let in_p3 = state.devil.boss_state == DEVIL_STATE_P3_HANDS;
    let can_start_action = in_p3
        && state.devil.p3_head_anim != P3_HEAD_TRANS_A
        && !phase_change_requested(state);

    // 1. Manos Gigantes + Demonios Murcielago Azules
    for i in 0..MAX_DEVIL_HANDS {
        let mut h = state.devil.hands[i];
        let on_left = i == 0;
        let target_x = if on_left { -560.0 } else { 560.0 };
        let off_x = if on_left { -1150.0 } else { 1150.0 };
        h.anim_time += dt;
        if h.hit_flash > 0.0 {
            h.hit_flash = (h.hit_flash - dt).max(0.0);
        }

        match h.state_id {
            1 => {
                // Mano entrando 1.0s hacia x = +-560, y = 100
                h.timer += dt;
                let u = (h.timer / 1.0).clamp(0.0, 1.0);
                h.x = off_x + (target_x - off_x) * u;
                h.hand_y = 100.0;
                h.demon_y = 100.0;
                if h.timer >= 1.0 {
                    h.x = target_x;
                    h.state_id = 2;
                    h.timer = 0.0;
                    h.anim_time = 0.0;
                    h.hand_anim = P3_HAND_REL_START;
                    h.demon_anim = P3_FAT_IDLE;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_HAND_REL | DEVIL_P3_SFX_FAT_SPAWN;
                }
            }
            2 => {
                // Soltando al demonio azul (0.25s) y subiendo la mano a y = 860 en 0.50s
                h.timer += dt;
                if h.timer >= 0.25 {
                    h.hand_anim = P3_HAND_REL_LOOP;
                    let u = ((h.timer - 0.25) / 0.50).clamp(0.0, 1.0);
                    h.hand_y = 100.0 + (860.0 - 100.0) * u;
                }
                if h.timer >= 0.75 {
                    h.hand_y = 860.0;
                    h.state_id = 3;
                    h.timer = 0.0;
                    h.dir_up = false;
                }
            }
            3 => {
                // Demonio azul deslizando entre y = -180..+100 @ 175 px/s y disparando calaveras
                if h.dir_up {
                    h.demon_y += 175.0 * dt;
                    if h.demon_y >= 100.0 {
                        h.demon_y = 100.0;
                        h.dir_up = false;
                    }
                } else {
                    h.demon_y -= 175.0 * dt;
                    if h.demon_y <= -180.0 {
                        h.demon_y = -180.0;
                        h.dir_up = true;
                    }
                }

                if h.demon_anim == P3_FAT_ATK {
                    let prev_a = h.anim_time - dt;
                    if prev_a < 0.25 && h.anim_time >= 0.25 {
                        // Evento Fire(): patron "R,R,P" @ bulletSpeed = 415
                        let is_pink = state.devil.hand_pink_idx % 3 == 2;
                        state.devil.hand_pink_idx = (state.devil.hand_pink_idx + 1) % 3;
                        let bx = if on_left { h.x + 115.0 } else { h.x - 115.0 };
                        let bvx = if on_left { 415.0 } else { -415.0 };
                        spawn_p3_hazard(
                            state,
                            DevilP3Hazard {
                                x: bx,
                                y: h.demon_y - 10.0,
                                vx: bvx,
                                vy: 0.0,
                                origin_x: 0.0,
                                origin_y: 0.0,
                                timer: 0.0,
                                anim_time: 0.0,
                                active: true,
                                parryable: is_pink,
                                kind: HAZ_SKULL,
                                sub_state: if on_left { 0 } else { 1 },
                            },
                        );
                    }
                    if h.anim_time >= 1.583 {
                        h.demon_anim = P3_FAT_IDLE;
                        h.anim_time = 0.0;
                    }
                }
            }
            4 => {
                const SINK_DURATION: f32 = 1.0;
                const SINK_TARGET_Y: f32 = -860.0;
                let remaining = (SINK_DURATION - h.timer).max(dt);
                h.timer += dt;
                if h.timer >= 4.0 / 24.0 {
                    h.demon_anim = P3_FAT_DEATH_LOOP;
                }
                if remaining > 0.0 {
                    h.demon_y += (SINK_TARGET_Y - h.demon_y) * (dt / remaining);
                }
                if h.timer >= SINK_DURATION {
                    if in_p3 {
                        h.state_id = 5;
                        h.timer = rand_float(&mut state.rng, 6.5, 7.8);
                    } else {
                        h.state_id = 0;
                    }
                }
            }
            5 if can_start_action => {
                h.timer -= dt;
                if h.timer <= 0.0 {
                    h.state_id = 1;
                    h.hp = 42.0;
                    h.x = off_x;
                    h.hand_y = 100.0;
                    h.demon_y = 100.0;
                    h.hand_anim = P3_HAND_LOOP;
                    h.demon_anim = P3_FAT_IDLE;
                    h.timer = 0.0;
                    h.anim_time = 0.0;
                }
            }
            _ => {}
        }

        state.devil.hands[i] = h;
    }

    if can_start_action {
        schedule_hand_and_swooper_attacks(state, dt);
    }

    for i in 0..MAX_DEVIL_SWOOPERS {
        let mut sw = state.devil.swoopers[i];
        if !sw.active {
            continue;
        }
        sw.anim_time += dt;
        if sw.hit_flash > 0.0 {
            sw.hit_flash = (sw.hit_flash - dt).max(0.0);
        }
        match sw.state_id {
            0 => {
                // Spawn (18/24 = 0.75s) -> sube hacia el techo
                if sw.anim_time >= 0.75 {
                    sw.state_id = 1;
                    sw.anim_time = 0.0;
                }
            }
            1 => {
                sw.y += 260.0 * dt;
                if sw.y >= 470.0 {
                    sw.state_id = 2;
                    sw.anim_time = 0.0;
                }
            }
            2 => {
                // Baja hacia su slot (vx = target_x, vy = target_y) en 1.4s
                let tx = sw.vx;
                let ty = sw.vy;
                sw.x += (tx - sw.x) * (dt * 3.0).min(1.0);
                sw.y += (ty - sw.y) * (dt * 3.0).min(1.0);
                if (sw.x - tx).abs() < 8.0 && (sw.y - ty).abs() < 8.0 {
                    sw.x = tx;
                    sw.y = ty;
                    sw.state_id = 3; // Idle
                    sw.anim_time = 0.0;
                }
            }
            3 => {
                // Flotando en espera
            }
            4 => {
                // Giro breve (0.25s) y calculo de arco parabolico hacia Cuphead (gravity = 1000)
                if sw.anim_time >= 0.25 {
                    let tx = state.x;
                    let ty = state.y + 40.0;
                    let flight_t = 1.05f32;
                    let dx = tx - sw.x;
                    let dy = ty - sw.y;
                    sw.vx = (dx / flight_t).clamp(-780.0, 780.0);
                    sw.vy = (dy - 0.5 * 1000.0 * flight_t * flight_t) / flight_t;
                    sw.state_id = 5; // Swooping!
                    sw.anim_time = 0.0;
                }
            }
            5 => {
                // Picada parabolica con gravedad hacia arriba (gravity = +1000)
                sw.vy += 1000.0 * dt;
                sw.x += sw.vx * dt;
                sw.y += sw.vy * dt;
                if sw.y >= 510.0 {
                    sw.x = SWOOPER_SLOTS_X[sw.slot_idx as usize];
                    sw.vy = rand_float(&mut state.rng, 220.0, 300.0);
                    sw.state_id = 6;
                    sw.anim_time = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_END;
                }
            }
            _ => {
                // Regresando suave desde el techo a su slot
                let ty = sw.vy;
                sw.y += (ty - sw.y) * (dt * 3.2).min(1.0);
                if (sw.y - ty).abs() < 6.0 {
                    sw.y = ty;
                    sw.state_id = 3;
                    sw.anim_time = 0.0;
                }
            }
        }
        state.devil.swoopers[i] = sw;
    }
}

fn schedule_hand_and_swooper_attacks(state: &mut GameState, dt: f32) {
    // Cadencia de disparo alternada entre mano izquierda y derecha (shotDelay = 2.75..4.25s)
    state.devil.hand_shot_timer -= dt;
    if state.devil.hand_shot_timer <= 0.0 {
        let h_idx = if state.devil.hand_left_turn { 0 } else { 1 };
        state.devil.hand_left_turn = !state.devil.hand_left_turn;
        if state.devil.hands[h_idx].state_id == 3 && state.devil.hands[h_idx].demon_anim == P3_FAT_IDLE {
            state.devil.hands[h_idx].demon_anim = P3_FAT_ATK;
            state.devil.hands[h_idx].anim_time = 0.0;
            state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_ATK;
        }
        state.devil.hand_shot_timer = rand_float(&mut state.rng, 2.75, 4.25);
    }

    // 2. Spawner de Swoopers morados (maxCount = 5, spawnCount = 2..3, spawnDelay = 6..8s)
    let active_swoopers = state.devil.swoopers.iter().filter(|s| s.active).count();
    state.devil.swoop_spawn_timer -= dt;
    if state.devil.swoop_spawn_timer <= 0.0 {
        state.devil.swoop_spawn_timer = rand_float(&mut state.rng, 6.0, 8.0);
        if active_swoopers < MAX_DEVIL_SWOOPERS {
            let want = (2 + (next_rand(&mut state.rng) % 2) as usize).min(MAX_DEVIL_SWOOPERS - active_swoopers);
            state.devil.whince_active = true;
            state.devil.p3_head_anim = P3_HEAD_WHINCE_S;
            state.enemy.anim_time = 0.0;
            state.devil.state_timer = 0.0;
            let mut spawned = 0;
            for _ in 0..13 {
                if spawned >= want {
                    break;
                }
                state.devil.swoop_slot_cursor = ((state.devil.swoop_slot_cursor as usize + 1) % SWOOPER_SLOTS_X.len()) as u8;
                let sl = state.devil.swoop_slot_cursor;
                let slot_taken = state.devil.swoopers.iter().any(|s| s.active && s.slot_idx == sl);
                if slot_taken {
                    continue;
                }
                if let Some(free_idx) = state.devil.swoopers.iter().position(|s| !s.active) {
                    let (spx, spy) = SWOOPER_SPAWNS[(sl as usize) % SWOOPER_SPAWNS.len()];
                    let idle_y = rand_float(&mut state.rng, 220.0, 300.0);
                    state.devil.swoopers[free_idx] = DevilSwooper {
                        x: spx,
                        y: spy,
                        vx: SWOOPER_SLOTS_X[sl as usize],
                        vy: idle_y,
                        hp: 3.5,
                        hit_flash: 0.0,
                        anim_time: 0.0,
                        active: true,
                        state_id: 0, // Spawning
                        slot_idx: sl,
                        facing_right: false,
                    };
                    spawned += 1;
                }
            }
        }
    }

    // Ataques en picada de los Swoopers (attackDelay = 1.8..2.9s)
    state.devil.swoop_atk_timer -= dt;
    if state.devil.swoop_atk_timer <= 0.0 {
        state.devil.swoop_atk_timer = rand_float(&mut state.rng, 1.8, 2.9);
        let start = (next_rand(&mut state.rng) as usize) % MAX_DEVIL_SWOOPERS;
        for k in 0..MAX_DEVIL_SWOOPERS {
            let idx = (start + k) % MAX_DEVIL_SWOOPERS;
            if state.devil.swoopers[idx].active && state.devil.swoopers[idx].state_id == 3 {
                let sw = &mut state.devil.swoopers[idx];
                sw.facing_right = state.x > sw.x;
                sw.state_id = 4; // Turning / Spin prep
                sw.anim_time = 0.0;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_ATK;
                break;
            }
        }
    }
}

pub fn update_ai(state: &mut GameState, dt: f32) {
    if state.hp <= 0 || state.level_won {
        return;
    }

    if advance_pending_phase(state) {
        return;
    }
    let phase_pending = phase_change_requested(state);

    state.enemy.anim_time += dt;

    if state.devil.boss_state == DEVIL_STATE_P2_TRANS {
        return;
    }

    if state.devil.underground {
        update_p3_chips_and_hazards(state, dt);
        update_hands_and_swoopers(state, dt);

        match state.devil.boss_state {
            DEVIL_STATE_P2_GIANT => {
                match state.devil.sub_phase {
                    0 => {
                        state.devil.p3_head_anim = P3_HEAD_IDLE;
                        state.devil.p3_head_x = -35.0;
                        state.devil.hesitate_timer -= dt;
                        if !phase_pending && state.devil.hesitate_timer <= 0.0 {
                            let pat = GIANT_HEAD_PATTERNS[(state.devil.p3_pattern_idx as usize) % GIANT_HEAD_PATTERNS.len()];
                            state.devil.p3_pattern_idx = (state.devil.p3_pattern_idx + 1) % (GIANT_HEAD_PATTERNS.len() as u8);
                            state.devil.state_timer = 0.0;
                            state.enemy.anim_time = 0.0;
                            if pat == 0 {
                                // BombEye (6.5..8.0s ciclo total)
                                state.devil.sub_phase = 1;
                                state.devil.bomb_on_left = rand_bool(&mut state.rng);
                                state.devil.p3_head_anim = if state.devil.bomb_on_left { P3_HEAD_BOMB_L } else { P3_HEAD_BOMB_R };
                                state.devil.hesitate_timer = rand_float(&mut state.rng, 6.5, 8.0);
                                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_ATK;
                            } else {
                                // SkullEye / Golden Axe (5.0..6.5s ciclo total)
                                state.devil.sub_phase = 2;
                                state.devil.p3_head_anim = P3_HEAD_SPIRAL;
                                state.devil.hesitate_timer = rand_float(&mut state.rng, 5.0, 6.5);
                                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SPIRAL_ATK;
                            }
                        }
                    }
                    1 => {
                        // BombEye: SpawnBomb en 1.50s (izq) o 1.625s (der), fin anim en 2.917s
                        let prev = state.devil.state_timer;
                        state.devil.state_timer += dt;
                        state.devil.hesitate_timer -= dt;
                        let spawn_t = if state.devil.bomb_on_left { 1.50 } else { 1.625 };
                        if !state.devil.bomb_on_left {
                            if prev < 0.0833 && state.devil.state_timer >= 0.0833 {
                                state.devil.p3_head_x = 25.0;
                            } else if prev < 2.79 && state.devil.state_timer >= 2.79 {
                                state.devil.p3_head_x = -35.0;
                            }
                        }
                        if prev < spawn_t && state.devil.state_timer >= spawn_t {
                            let bx = if state.devil.bomb_on_left { -215.0 } else { 195.0 };
                            let dir_x = if state.devil.bomb_on_left { 1.0 } else { -1.0 };
                            let dir_y = if rand_bool(&mut state.rng) { 1.0 } else { -1.0 };
                            state.devil.sfx_p3_flags |= DEVIL_P3_SFX_BOMB_APPEAR;
                            spawn_p3_hazard(
                                state,
                                DevilP3Hazard {
                                    x: bx,
                                    y: 15.0,
                                    vx: dir_x,
                                    vy: dir_y,
                                    origin_x: bx,
                                    origin_y: 15.0,
                                    timer: 0.0,
                                    anim_time: 0.0,
                                    active: true,
                                    parryable: true, // Bat-Bomb rosa parreable!
                                    kind: HAZ_BOMB,
                                    sub_state: 0,
                                },
                            );
                        }
                        if state.devil.state_timer >= 2.917 && state.devil.p3_head_anim != P3_HEAD_IDLE {
                            state.devil.p3_head_anim = P3_HEAD_IDLE;
                            state.devil.p3_head_x = -35.0;
                            state.enemy.anim_time = 0.0;
                        }
                        if state.devil.hesitate_timer <= 0.0 {
                            state.devil.sub_phase = 0;
                            state.devil.hesitate_timer = 0.2;
                        }
                    }
                    _ => {
                        // SkullEye (Golden Axe): SpawnSpiral en 0.8333s, fin anim en 2.333s
                        let prev = state.devil.state_timer;
                        state.devil.state_timer += dt;
                        state.devil.hesitate_timer -= dt;
                        if prev < 0.8333 && state.devil.state_timer >= 0.8333 {
                            spawn_p3_hazard(
                                state,
                                DevilP3Hazard {
                                    x: -9.0,
                                    y: 77.0,
                                    vx: 0.0,
                                    vy: 0.0,
                                    origin_x: 0.0,
                                    origin_y: 1.0,
                                    timer: 0.0,
                                    anim_time: 0.0,
                                    active: true,
                                    parryable: false,
                                    kind: HAZ_AXE,
                                    sub_state: 0,
                                },
                            );
                        }
                        if state.devil.state_timer >= 2.333 && state.devil.p3_head_anim != P3_HEAD_IDLE {
                            state.devil.p3_head_anim = P3_HEAD_IDLE;
                            state.enemy.anim_time = 0.0;
                        }
                        if state.devil.hesitate_timer <= 0.0 {
                            state.devil.sub_phase = 0;
                            state.devil.hesitate_timer = 0.2;
                        }
                    }
                }
            }
            DEVIL_STATE_P3_HANDS => {
                state.devil.state_timer += dt;
                if state.devil.whince_active {
                    if state.devil.p3_head_anim == P3_HEAD_WHINCE_S && state.devil.state_timer >= 1.05 {
                        state.devil.p3_head_anim = P3_HEAD_WHINCE;
                        state.enemy.anim_time = 0.0;
                    } else if state.devil.p3_head_anim == P3_HEAD_WHINCE && state.devil.state_timer >= 2.30 {
                        state.devil.p3_head_anim = P3_HEAD_WHINCE_E;
                        state.enemy.anim_time = 0.0;
                    } else if state.devil.p3_head_anim == P3_HEAD_WHINCE_E && state.devil.state_timer >= 3.10 {
                        state.devil.whince_active = false;
                        state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                        state.enemy.anim_time = 0.0;
                    }
                } else if state.devil.p3_head_anim == P3_HEAD_TRANS_A && state.devil.state_timer >= 2.08 {
                    state.devil.p3_head_anim = P3_HEAD_GRIMACE;
                    state.enemy.anim_time = 0.0;
                }
            }
            _ => {
                // DEVIL_STATE_P4_TEARS: hurt_trans_b (1.92s) -> cry_start (2.75s) -> cry_idle + lagrimas rosas cada 1.0s!
                state.devil.state_timer += dt;
                if state.devil.p3_head_anim == P3_HEAD_TRANS_B && state.devil.state_timer >= 1.92 {
                    state.devil.p3_head_anim = P3_HEAD_CRY_START;
                    state.enemy.anim_time = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
                } else if state.devil.p3_head_anim == P3_HEAD_CRY_START && state.enemy.anim_time >= 2.70 {
                    state.devil.p3_head_anim = P3_HEAD_CRY;
                    state.enemy.anim_time = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_CRY;
                }

                // The countdown begins with the crying animation, after the transformation.
                if state.devil.p3_head_anim == P3_HEAD_TRANS_B || phase_pending {
                    return;
                }
                state.devil.tear_timer -= dt;
                if state.devil.tear_timer <= 0.0 {
                    state.devil.tear_timer = 1.0; // Normal Tears(465f, 1f)
                    let from_left = state.devil.tear_left_next;
                    state.devil.tear_left_next = !from_left;
                    let (tx, ty) = if from_left { (-159.0, 199.0) } else { (95.0, 187.0) };
                    let var = (next_rand(&mut state.rng) % 2) as u8;
                    spawn_p3_hazard(
                        state,
                        DevilP3Hazard {
                            x: tx,
                            y: ty,
                            vx: 0.0,
                            vy: -465.0,
                            origin_x: 0.0,
                            origin_y: 0.0,
                            timer: 0.0,
                            anim_time: 0.0,
                            active: true,
                            parryable: true, // Lagrimas rosas parreables!
                            kind: HAZ_TEAR,
                            sub_state: var,
                        },
                    );
                }
            }
        }
        return;
    }

    // ======================= FASE 1: SALA DEL TRONO =======================
    update_imps(state, dt);
    update_flames(state, dt);

    match state.devil.boss_state {
        DEVIL_STATE_INTRO => {
            state.devil.body_anim = ANIM_IDLE;
            state.devil.boss_state = DEVIL_STATE_IDLE;
            state.enemy.anim_time = 0.0;
        }
        DEVIL_STATE_IDLE => {
            state.devil.body_anim = ANIM_IDLE;
            state.devil.hesitate_timer -= dt;
            if !phase_pending && state.devil.hesitate_timer <= 0.0 {
                start_next_pattern(state);
            }
        }
        DEVIL_STATE_CLAP => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 28.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_RAM_LOOP;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = rand_float(&mut state.rng, 0.10, 0.50);
                    }
                }
                1 => {
                    state.devil.state_timer -= 2.0 * dt;
                    if state.devil.state_timer <= 0.0 {
                        state.devil.sub_phase = 2;
                        state.devil.arm_state = 1;
                        state.devil.arm_anim = ANIM_ARM_START;
                        state.devil.arm_timer = 0.0;
                        state.devil.arm_left_x = -1132.0;
                        state.devil.arm_right_x = 1126.0;
                    }
                }
                2 => {
                    state.devil.arm_timer += dt;
                    let u = (state.devil.arm_timer / 0.20).clamp(0.0, 1.0);
                    state.devil.arm_left_x = -1132.0 + (-416.0 - (-1132.0)) * u;
                    state.devil.arm_right_x = 1126.0 + (447.0 - 1126.0) * u;
                    if u > 0.85 && state.devil.arm_anim != ANIM_ARM_CLAP {
                        state.devil.arm_anim = ANIM_ARM_CLAP;
                    }
                    if state.devil.arm_timer >= 0.20 {
                        state.devil.sub_phase = 3;
                        state.devil.arm_state = 2;
                        state.devil.arm_anim = ANIM_ARM_CLAP;
                        state.devil.arm_timer = 0.0;
                        crate::vfx::trigger_shake(state, 20.0, 0.70);
                        state.devil.sfx_flags |= DEVIL_SFX_RAM_CLAP;
                    }
                }
                3 => {
                    state.devil.arm_timer += dt;
                    if state.devil.arm_timer >= 0.375 {
                        state.devil.sub_phase = 4;
                        state.devil.arm_state = 3;
                        state.devil.arm_anim = ANIM_ARM_END;
                        state.devil.arm_timer = 0.0;
                    }
                }
                4 => {
                    state.devil.arm_timer += dt;
                    let u = (state.devil.arm_timer / 0.20).clamp(0.0, 1.0);
                    state.devil.arm_left_x = -416.0 + (-1132.0 - (-416.0)) * u;
                    state.devil.arm_right_x = 447.0 + (1126.0 - 447.0) * u;
                    if state.devil.arm_timer >= 0.20 {
                        state.devil.arm_state = 0;
                        state.devil.sub_phase = 5;
                        state.devil.body_anim = ANIM_RAM_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_RAM_END;
                    }
                }
                _ => {
                    if state.devil.state_timer >= 50.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 0.15;
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_SPIDER => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 60.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_SPIDER_LOOP;
                        state.enemy.anim_time = 0.0;
                        state.devil.spider_timer = rand_float(&mut state.rng, 0.30, 0.70);
                    }
                }
                1 => {
                    state.devil.spider_timer -= dt;
                    if state.devil.spider_timer <= 0.0 {
                        state.devil.spider_offset_idx =
                            ((state.devil.spider_offset_idx as usize + 1) % SPIDER_OFFSETS.len()) as u8;
                        let off = SPIDER_OFFSETS[state.devil.spider_offset_idx as usize];
                        state.devil.spider_x = (state.x + off).clamp(-620.0, 620.0);
                        state.devil.spider_y = 507.0;
                        state.devil.spider_active = true;
                        state.devil.spider_anim = ANIM_SPIDER_FALL;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 2;
                        state.devil.sfx_flags |= DEVIL_SFX_SPIDER_FALL;
                    }
                }
                2 => {
                    const DOWN_TIME: f32 = 520.0 / 805.0;
                    state.devil.spider_timer += dt;
                    state.devil.spider_y = ease_out_sine(507.0, -13.0, state.devil.spider_timer / DOWN_TIME);
                    if state.devil.spider_timer >= DOWN_TIME {
                        state.devil.spider_y = -13.0;
                        state.devil.spider_anim = ANIM_SPIDER_SPLAT;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 3;
                        state.devil.sfx_flags |= DEVIL_SFX_SPIDER_HIT;
                    }
                }
                3 => {
                    state.devil.spider_timer += dt;
                    if state.devil.spider_timer >= 14.0 / 24.0 {
                        state.devil.spider_anim = ANIM_SPIDER_UP;
                        state.devil.spider_timer = 0.0;
                        state.devil.sub_phase = 4;
                    }
                }
                4 => {
                    const UP_TIME: f32 = 520.0 / 1050.0;
                    state.devil.spider_timer += dt;
                    state.devil.spider_y = ease_in_sine(-13.0, 507.0, state.devil.spider_timer / UP_TIME);
                    if state.devil.spider_timer >= UP_TIME {
                        state.devil.spider_y = 507.0;
                        state.devil.spider_active = false;
                        state.devil.spider_attacks_left = state.devil.spider_attacks_left.saturating_sub(1);
                        if state.devil.spider_attacks_left > 0 {
                            state.devil.sub_phase = 1;
                            state.devil.spider_timer = rand_float(&mut state.rng, 0.30, 0.70);
                        } else {
                            state.devil.sub_phase = 5;
                            state.devil.body_anim = ANIM_SPIDER_END;
                            state.enemy.anim_time = 0.0;
                            state.devil.state_timer = 0.0;
                            state.devil.sfx_flags |= DEVIL_SFX_SPIDER_END;
                        }
                    }
                }
                _ => {
                    if state.devil.state_timer >= 40.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 1.5;
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_DRAGON => {
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if state.devil.state_timer >= 46.0 / 24.0 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = if state.devil.dragon_left {
                            ANIM_DRAGON_LEFT
                        } else {
                            ANIM_DRAGON_RIGHT
                        };
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                    }
                }
                1 => {
                    if state.devil.state_timer >= 5.0 / 24.0 {
                        state.devil.sub_phase = 2;
                        state.devil.body_anim = if state.devil.dragon_left {
                            ANIM_DRAGON_MID_L
                        } else {
                            ANIM_DRAGON_MID_R
                        };
                        state.enemy.anim_time = 0.0;
                        state.devil.dragon_state = 1;
                        state.devil.dragon_timer = 0.0;
                        state.devil.dragon_x = if state.devil.dragon_left { -1639.0 } else { 1651.0 };
                        state.devil.dragon_y = -113.0;
                    }
                }
                2 => {
                    state.devil.dragon_timer += dt;
                    if state.devil.dragon_timer < 3.0 {
                        let dir = if state.devil.dragon_left { 1.0 } else { -1.0 };
                        state.devil.dragon_x += dir * 490.0 * dt;
                    } else {
                        state.devil.dragon_state = 2;
                    }
                    if state.devil.dragon_timer >= DRAGON_ATTACK_DURATION {
                        state.devil.dragon_state = 0;
                        state.devil.sub_phase = 3;
                        state.devil.body_anim = ANIM_DRAGON_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.state_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_DRAGON_END;
                    }
                }
                _ => {
                    if state.devil.state_timer >= 49.0 / 24.0 {
                        state.devil.body_anim = ANIM_IDLE;
                        state.devil.boss_state = DEVIL_STATE_IDLE;
                        state.devil.hesitate_timer = 1.5;
                        state.enemy.anim_time = 0.0;
                    }
                }
            }
        }
        DEVIL_STATE_PITCHFORK => {
            let prev_t = state.devil.state_timer;
            state.devil.state_timer += dt;
            match state.devil.sub_phase {
                0 => {
                    if prev_t < 0.8333333 && state.devil.state_timer >= 0.8333333 {
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_START;
                    }
                    if state.devil.state_timer >= 1.125 {
                        state.devil.sub_phase = 1;
                        state.devil.body_anim = ANIM_TRIDENT_HEAD;
                        state.devil.trident_parts_on = true;
                        state.devil.trident_timer = 0.0;
                        state.enemy.anim_time = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_ATK;
                        state.devil.hesitate_timer = spawn_pitchfork_flames(state);
                    }
                }
                1 => {
                    state.devil.trident_timer += dt;
                    if state.devil.hesitate_timer > 0.0 {
                        state.devil.hesitate_timer = (state.devil.hesitate_timer - dt).max(0.0);
                    }
                    if state.devil.trident_timer >= 1.375 {
                        state.devil.trident_parts_on = false;
                        state.devil.sub_phase = 2;
                        state.devil.body_anim = ANIM_TRIDENT_END;
                        state.enemy.anim_time = 0.0;
                        state.devil.trident_timer = 0.0;
                        state.devil.sfx_flags |= DEVIL_SFX_TRIDENT_END;
                    }
                }
                2 => {
                    state.devil.trident_timer += dt;
                    if state.devil.hesitate_timer > 0.0 {
                        state.devil.hesitate_timer = (state.devil.hesitate_timer - dt).max(0.0);
                    }
                    if state.devil.trident_timer >= 22.0 / 24.0 {
                        state.devil.sub_phase = 3;
                        state.devil.body_anim = ANIM_IDLE;
                        state.enemy.anim_time = 0.0;
                    }
                }
                _ => {
                    let bouncers_busy = state
                        .devil
                        .flames
                        .iter()
                        .any(|f| f.active && f.kind == 0 && f.bounces_left > 0);
                    if !bouncers_busy {
                        if state.devil.hesitate_timer > 0.0 {
                            state.devil.hesitate_timer -= dt;
                        } else {
                            state.devil.sfx_flags |= DEVIL_SFX_PROJ_STOP;
                            state.devil.boss_state = DEVIL_STATE_IDLE;
                            state.devil.hesitate_timer = 1.5;
                        }
                    }
                }
            }
        }
        _ => {
            let prev_d = state.devil.death_timer;
            state.devil.death_timer += dt;
            if prev_d < 2.625 && state.devil.death_timer >= 2.625 {
                state.devil.body_anim = ANIM_DEATH_SKIN;
                state.enemy.anim_time = 0.0;
                state.devil.hole_open = true;
                state.devil.sfx_flags |= DEVIL_SFX_FIREWALL;
            }
            if state.devil.death_timer >= 3.8333333 {
                state.devil.go_sign_on = true;
            }
            if state.devil.hole_open && !state.level_won {
                if state.devil.firewall_left_x < -200.0 {
                    state.devil.firewall_left_x = (state.devil.firewall_left_x + 300.0 * dt).min(-200.0);
                }
                if state.devil.firewall_right_x > 200.0 {
                    state.devil.firewall_right_x = (state.devil.firewall_right_x - 300.0 * dt).max(200.0);
                }
            }
        }
    }

    if let Some((hx, hy, hr)) = devil_head_hurtbox(state) {
        state.enemy.x = hx;
        state.enemy.y = hy;
        state.enemy.half_w = hr;
        state.enemy.half_h = hr;
    }
}

fn trigger_player_parry_success(state: &mut GameState, fx_x: f32, fx_y: f32) {
    state.sfx_flags |= SFX_PARRY;
    state.parry_timer = 0.0;
    state.parry_ready = true;
    state.parries_count = state.parries_count.saturating_add(1);
    state.grounded = false;
    state.devil.grounded_plat = -1;
    state.jump_holding = false;
    state.y_norm = PARRY_POWER;
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    if state.super_meter >= SUPER_METER_MAX {
        state.sfx_flags |= SFX_PARRY_FULL;
    } else {
        state.sfx_flags |= SFX_PARRY_POWER;
    }
    crate::vfx::spawn_vfx(state, VFX_PARRY, 0, fx_x, fx_y, 0.0, 0.0, 0.0, 0.0, 1);
}

pub fn check_devil_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !contact::enabled(state) || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }

    if state.devil.underground {
        for i in 0..MAX_DEVIL_HAZARDS {
            let h = state.devil.hazards[i];
            if !h.active || !h.parryable {
                continue;
            }
            let Some((cx, cy, r)) = contact::projectile_circle(&h) else { continue };
            let pdx = cx - state.x;
            let pdy = cy - player_cy;
            let reach = PARRY_RADIUS + r;
            if pdx * pdx + pdy * pdy <= reach * reach {
                state.devil.hazards[i].active = false;
                trigger_player_parry_success(state, h.x, h.y);
                return true;
            }
        }
        return false;
    }

    for i in 0..MAX_DEVIL_FLAMES {
        let fl = state.devil.flames[i];
        if !fl.active || !fl.parryable || fl.parried_hidden || fl.phase == 0 {
            continue;
        }
        let r = if fl.kind == 0 { 30.0 } else if fl.kind == 1 { 32.0 } else { 25.0 };
        let pdx = fl.x - state.x;
        let pdy = fl.y - player_cy;
        let reach = PARRY_RADIUS + r;
        if pdx * pdx + pdy * pdy <= reach * reach {
            if fl.kind == 1 {
                state.devil.flames[i].parried_hidden = true;
                state.devil.flames[i].parryable = false;
            } else {
                state.devil.flames[i].active = false;
                state.devil.flames[i].bounces_left = 0;
            }
            trigger_player_parry_success(state, fl.x, fl.y);
            return true;
        }
    }
    false
}

fn circle_hits_player(cx: f32, cy: f32, r: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let dx = ((cx - px).abs() - phw).max(0.0);
    let dy = ((cy - py).abs() - phh).max(0.0);
    dx * dx + dy * dy <= r * r
}

#[allow(clippy::too_many_arguments)]
fn aabb_hits_player(bx: f32, by: f32, bhw: f32, bhh: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    (px - bx).abs() < (bhw + phw) && (py - by).abs() < (bhh + phh)
}

fn throne_box(d: &DevilState, index: usize) -> Option<(f32, f32, f32, f32)> {
    match index {
        0 if d.arm_state != 0 => Some((d.arm_left_x - 56.9, -241.0, 471.9, 54.0)),
        1 if d.arm_state != 0 => Some((d.arm_right_x + 56.9, -241.0, 471.9, 54.0)),
        2 if d.hole_open => Some((d.firewall_left_x - 234.57, 0.0, 258.5, 417.5)),
        3 if d.hole_open => Some((d.firewall_right_x + 234.57, 0.0, 258.5, 417.5)),
        4.. if d.dragon_state != 0 => dragon_boxes(d).nth(index - 4),
        _ => None,
    }
}

/// # Safety
/// `state` must point to an initialized game state and `bounds` must hold four floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_throne_box(
    state: *const GameState,
    index: u32,
    bounds: *mut [f32; 4],
) -> bool {
    let (Some(state), Some(bounds)) = (unsafe { state.as_ref() }, unsafe { bounds.as_mut() })
    else {
        return false;
    };
    if state.devil.underground || !contact::enabled(state) {
        return false;
    }
    if let Some((x, y, half_w, half_h)) = throne_box(&state.devil, index as usize) {
        *bounds = [x, y, half_w, half_h];
        return true;
    }
    false
}

/// # Safety
/// `state` must point to an initialized game state.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_phase_pending(state: *const GameState) -> bool {
    unsafe { state.as_ref() }.is_some_and(|s| !s.level_won && phase_change_requested(s))
}

pub fn check_devil_hazards_hit_player(state: &GameState, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    if !contact::enabled(state) {
        return false;
    }

    if state.devil.underground {
        return contact::hits_player(state, px, py, phw, phh);
    }

    // ======================= COLISIONES FASE 1 =======================
    if let Some((hx, hy, hr)) = devil_head_hurtbox(state)
        && circle_hits_player(hx, hy, hr, px, py, phw, phh)
    {
        return true;
    }

    for imp in &state.devil.imps {
        if imp.active && imp.foreground {
            let (icx, icy, ihw, ihh) = imp_hurtbox(imp);
            if aabb_hits_player(icx, icy, ihw, ihh, px, py, phw, phh) {
                return true;
            }
        }
    }

    let spider_hit = match spider_collider(&state.devil) {
        Some(SpiderCollider::Circle { x, y, radius }) => circle_hits_player(x, y, radius, px, py, phw, phh),
        Some(SpiderCollider::Box { x, y, half_w, half_h }) => aabb_hits_player(x, y, half_w, half_h, px, py, phw, phh),
        None => false,
    };
    if spider_hit {
        return true;
    }

    for fl in &state.devil.flames {
        if !fl.active || fl.parried_hidden || fl.phase == 0 {
            continue;
        }
        if fl.parryable && state.parry_timer > 0.0 {
            continue;
        }
        let r = if fl.kind == 0 { 28.0 } else { 24.0 };
        if circle_hits_player(fl.x, fl.y, r, px, py, phw, phh) {
            return true;
        }
    }

    (0..(4 + DRAGON_COLS.len()))
        .filter_map(|index| throne_box(&state.devil, index))
        .any(|(x, y, half_w, half_h)| aabb_hits_player(x, y, half_w, half_h, px, py, phw, phh))
}


#[cfg(test)]
mod collision_tests {
    use super::*;
    use core::mem::MaybeUninit;

    fn boss_state() -> GameState {
        let mut state = MaybeUninit::uninit();
        crate::game_init_devil(state.as_mut_ptr(), 42);
        unsafe { state.assume_init() }
    }

    #[test]
    fn falling_chip_breaks_when_its_damage_box_reaches_the_deck() {
        let mut state = boss_state();
        state.devil.underground = true;
        state.devil.boss_state = DEVIL_STATE_P2_GIANT;
        state.devil.chip_timer = 10.0;
        let top = state.devil.plats[2].y + PLAT_TOP_OFF;
        let chip = &mut state.devil.hazards[0];
        chip.active = true;
        chip.kind = HAZ_CHIP;
        chip.origin_x = 2.0;
        chip.x = PLAT_X[2];
        chip.y = top + 90.0;
        chip.vy = -215.0;

        update_p3_chips_and_hazards(&mut state, 1.0 / 60.0);

        assert!(state.devil.hazards.iter().all(|h| !h.active || h.kind != HAZ_CHIP));
        assert_eq!(
            state.devil.hazards.iter().filter(|h| h.active && h.kind == HAZ_CHIP_PIECE).count(),
            2,
        );
    }

    #[test]
    fn dragon_boxes_keep_the_render_origin_until_the_attack_clip_ends() {
        let mut state = boss_state();
        state.devil.boss_state = DEVIL_STATE_DRAGON;
        state.devil.body_anim = ANIM_DRAGON_MID_L;
        state.devil.sub_phase = 2;
        state.devil.dragon_left = true;
        state.devil.dragon_state = 2;
        state.devil.dragon_timer = 3.90;
        state.devil.dragon_x = -150.0;
        state.devil.dragon_y = -113.0;

        update_ai(&mut state, 0.10);

        let mut bounds = [0.0; 4];
        assert!(unsafe { devil_debug_throne_box(&state, 4, &mut bounds) });
        let [x, y, _, _] = bounds;
        assert_eq!(x, state.devil.dragon_x + DRAGON_COLS[0].0);
        assert!(devil_boss_hit_circle(x, y, 1.0, &state));
        assert!(check_devil_hazards_hit_player(&state, x, y, 1.0, 1.0));

        update_ai(&mut state, 0.10);

        assert!(!unsafe { devil_debug_throne_box(&state, 4, &mut bounds) });
        assert_eq!(state.devil.body_anim, ANIM_DRAGON_END);
    }
}

