use super::{
    DEVIL_STATE_P2_TRANS, DevilFlame, DevilP3Hazard, DevilSwooper, GameState, HAZ_AXE, HAZ_BOMB,
    HAZ_BOMB_EXPLO, HAZ_CHIP, HAZ_SKULL, HAZ_TEAR, MAX_DEVIL_HANDS, MAX_DEVIL_HAZARDS,
    MAX_DEVIL_SWOOPERS, aabb_hits_player, circle_hits_player,
};

#[path = "hazard_cols.rs"]
pub(super) mod hazard_cols;

const EXPLOSION_INTRO: f32 = 6.0 / 24.0;
const EXPLOSION_LOOP: f32 = 0.40;
const EXPLOSION_OUTRO: f32 = 11.0 / 12.0;
const EXPLOSION_OUTRO_CONTACT: f32 = 1.0 / 12.0;
const CONTACT_SLOTS: usize = MAX_DEVIL_HAZARDS + MAX_DEVIL_HANDS + MAX_DEVIL_SWOOPERS;
// Devil_Fireball.prefab: BoxCollider2D offset (0,-58.3) size 230x39.6, y Create() le pone escala
// Fireballs.size / 200 = 1.1 (Normal).
const CHIP_SCALE: f32 = 220.0 / 200.0;
const CHIP_CENTER_OFFSET_Y: f32 = -58.3 * CHIP_SCALE;
const CHIP_HALF_HEIGHT: f32 = 39.6 * 0.5 * CHIP_SCALE;
const CHIP_HALF_WIDTH: f32 = 230.0 * 0.5 * CHIP_SCALE;

pub(super) fn chip_bottom(chip: &DevilP3Hazard) -> f32 {
    chip.y + CHIP_CENTER_OFFSET_Y - CHIP_HALF_HEIGHT
}

enum Contact {
    Circle {
        x: f32,
        y: f32,
        radius: f32,
    },
    Box {
        x: f32,
        y: f32,
        half_w: f32,
        half_h: f32,
    },
}

pub(super) fn update_explosion(hazard: &mut DevilP3Hazard) {
    let outro_start = EXPLOSION_INTRO + EXPLOSION_LOOP;
    let (phase, start) = if hazard.anim_time < EXPLOSION_INTRO {
        (0, 0.0)
    } else if hazard.anim_time < outro_start {
        (1, EXPLOSION_INTRO)
    } else {
        (2, outro_start)
    };
    hazard.sub_state = phase;
    hazard.timer = hazard.anim_time - start;
    if phase == 2 && hazard.timer >= EXPLOSION_OUTRO {
        hazard.active = false;
    }
}

pub(super) fn enabled(state: &GameState) -> bool {
    state.hp > 0
        && !state.level_won
        && !state.devil.plunging_hole
        && state.devil.boss_state != DEVIL_STATE_P2_TRANS
}

/// Circulo con el que el jugador puede hacer parry (la bomba solo se parrea: no daña, solo su explosion).
pub(super) fn projectile_circle(h: &DevilP3Hazard) -> Option<(f32, f32, f32)> {
    match h.kind {
        HAZ_BOMB => Some((h.x + 6.8, h.y - 5.0, 46.5)),
        HAZ_SKULL => Some((h.x - 20.0 * h.vx.signum(), h.y, 35.0)),
        HAZ_TEAR => Some((h.x, h.y - 13.0, 30.0)),
        _ => None,
    }
}

/// Collider de dano de una llama de la fase 1 (prefabs Devil_*_Projectile): circulo o caja animada.
pub(super) enum FlameShape {
    Circle(f32, f32, f32),
    Box(f32, f32, f32, f32),
}

pub(super) fn flame_shape(fl: &DevilFlame) -> FlameShape {
    let dancer = |b: hazard_cols::B| FlameShape::Box(fl.x + b.0, fl.y + b.1, b.2 * 0.5, b.3 * 0.5);
    match fl.kind {
        0 => FlameShape::Circle(fl.x - 0.775, fl.y, 30.0), // Devil_Bouncing_Projectile
        1 => dancer(hazard_cols::FIRE_DANCER_PINK.at(fl.anim_time)), // Devil_Spinner_Projectile
        2 => dancer(hazard_cols::FIRE_DANCER.at(fl.anim_time)), // Devil_Spinner_Orbiting_Projectile
        _ => FlameShape::Circle(fl.x - 3.108, fl.y, 25.0), // Devil_Ring_Projectile
    }
}

pub(super) fn swooper_box(swooper: &DevilSwooper) -> Option<(f32, f32, f32, f32)> {
    let offset_x = if swooper.facing_right { -7.5 } else { 7.5 };
    (swooper.active && swooper.state_id >= 2).then_some((
        swooper.x + offset_x,
        swooper.y - 15.0,
        54.65,
        45.15,
    ))
}

fn hazard_contact(h: &DevilP3Hazard, parrying: bool) -> Option<Contact> {
    if !h.active || (h.parryable && parrying) {
        return None;
    }
    let circle = |x, y, radius| Contact::Circle { x, y, radius };
    match h.kind {
        HAZ_CHIP => Some(Contact::Box {
            x: h.x,
            y: h.y + CHIP_CENTER_OFFSET_Y,
            half_w: CHIP_HALF_WIDTH,
            half_h: CHIP_HALF_HEIGHT,
        }),
        HAZ_BOMB_EXPLO if h.sub_state != 2 || h.timer < EXPLOSION_OUTRO_CONTACT => {
            // CircleCollider2D animado por los clips bomb_explosion_intro / bomb_explosion / _outro.
            let k = match h.sub_state {
                0 => hazard_cols::EXPLO_INTRO.at(h.anim_time),
                1 => hazard_cols::EXPLO_LOOP.at(h.timer),
                _ => hazard_cols::EXPLO_OUTRO.at(h.timer),
            };
            k.0.then(|| circle(h.x + k.1, h.y + k.2, k.3))
        }
        // Devil_Skull.prefab: CircleCollider2D offset (0, 0), radio 40.
        HAZ_AXE => Some(circle(h.x, h.y, 40.0)),
        // Only the live projectile types return a circle here, never chip debris.
        HAZ_BOMB => None,
        _ => projectile_circle(h).map(|(x, y, radius)| circle(x, y, radius)),
    }
}

fn contact_at(state: &GameState, index: usize) -> Option<Contact> {
    let devil = &state.devil;
    if index < MAX_DEVIL_HAZARDS {
        return hazard_contact(&devil.hazards[index], state.parry_timer > 0.0);
    }
    let index = index - MAX_DEVIL_HAZARDS;
    if index < MAX_DEVIL_HANDS {
        let hand = &devil.hands[index];
        // A defeated demon stops receiving shots, but it still has contact while sinking.
        return (2..=4).contains(&hand.state_id).then_some(Contact::Circle {
            x: hand.x,
            y: hand.demon_y - 25.0,
            radius: 120.0,
        });
    }
    let swooper = devil.swoopers.get(index - MAX_DEVIL_HANDS)?;
    swooper_box(swooper).map(|(x, y, half_w, half_h)| Contact::Box {
        x,
        y,
        half_w,
        half_h,
    })
}

pub(super) fn hits_player(state: &GameState, x: f32, y: f32, half_w: f32, half_h: f32) -> bool {
    (0..CONTACT_SLOTS)
        .filter_map(|index| contact_at(state, index))
        .any(|shape| match shape {
            Contact::Circle {
                x: cx,
                y: cy,
                radius,
            } => circle_hits_player(cx, cy, radius, x, y, half_w, half_h),
            Contact::Box {
                x: cx,
                y: cy,
                half_w: cw,
                half_h: ch,
            } => aabb_hits_player(cx, cy, cw, ch, x, y, half_w, half_h),
        })
}

/// # Safety
/// `state` must point to an initialized game state and `bounds` must hold four floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_underground_contact(
    state: *const GameState,
    index: u32,
    bounds: *mut [f32; 4],
) -> u8 {
    let (Some(state), Some(bounds)) = (unsafe { state.as_ref() }, unsafe { bounds.as_mut() })
    else {
        return 0;
    };
    if !state.devil.underground || !enabled(state) {
        return 0;
    }
    match contact_at(state, index as usize) {
        Some(Contact::Circle { x, y, radius }) => {
            *bounds = [x, y, radius, radius];
            1
        }
        Some(Contact::Box {
            x,
            y,
            half_w,
            half_h,
        }) => {
            *bounds = [x, y, half_w, half_h];
            2
        }
        None => 0,
    }
}
