// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub(super) fn trigger_player_parry_success(state: &mut GameState, fx_x: f32, fx_y: f32) {
    state.sfx_flags |= SFX_PARRY;
    state.parry_timer = 0.0;
    state.parry_fx = 0;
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
        let r = if fl.kind == 0 {
            30.0
        } else if fl.kind == 1 {
            32.0
        } else {
            25.0
        };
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

pub(super) fn circle_hits_player(cx: f32, cy: f32, r: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let dx = ((cx - px).abs() - phw).max(0.0);
    let dy = ((cy - py).abs() - phh).max(0.0);
    dx * dx + dy * dy <= r * r
}

#[allow(clippy::too_many_arguments)]
pub(super) fn aabb_hits_player(bx: f32, by: f32, bhw: f32, bhh: f32, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    (px - bx).abs() < (bhw + phw) && (py - by).abs() < (bhh + phh)
}

/// Indice de throne_box para el esqueleto (despues de brazos, muros de fuego y las 11 cajas del dragon).
pub(super) const THRONE_SKELETON_BOX: usize = 4 + DRAGON_BOX_COUNT;

pub(super) fn throne_box(d: &DevilState, index: usize) -> Option<(f32, f32, f32, f32)> {
    match index {
        0 if d.arm_state != 0 => Some((d.arm_left_x - 56.9, -242.27, 471.9, 55.19)),
        1 if d.arm_state != 0 => Some((d.arm_right_x + 56.9, -240.17, 471.9, 53.09)),
        2 if d.hole_open => Some((d.firewall_left_x - 234.57, -1.6962, 258.5, 417.5)),
        3 if d.hole_open => Some((d.firewall_right_x + 234.57, -1.6962, 258.5, 417.5)),
        // La caja alineada que contiene cada tramo del dragon; el choque real usa la caja orientada.
        4..=14 if d.dragon_state != 0 => tables::dragon_obb(d, index - 4).map(|b| b.aabb()),
        15 => skeleton::skeleton_box(d),
        _ => None,
    }
}

/// # Safety
/// `state` must point to an initialized game state and `bounds` must hold four floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_throne_box(state: *const GameState, index: u32, bounds: *mut [f32; 4]) -> bool {
    let (Some(state), Some(bounds)) = (unsafe { state.as_ref() }, unsafe { bounds.as_mut() }) else {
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

/// Esquinas (x0, y0 .. x3, y3) del tramo `index` (0..11) del dragon, que gira con el cuerpo.
///
/// # Safety
/// `state` must point to an initialized game state and `corners` must hold eight floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_dragon_obb(state: *const GameState, index: u32, corners: *mut [f32; 8]) -> bool {
    let (Some(state), Some(corners)) = (unsafe { state.as_ref() }, unsafe { corners.as_mut() }) else {
        return false;
    };
    if state.devil.underground || state.devil.dragon_state == 0 || !contact::enabled(state) {
        return false;
    }
    match tables::dragon_obb(&state.devil, index as usize) {
        Some(b) => {
            *corners = b.corners();
            true
        }
        None => false,
    }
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
    // El diablo sentado no tiene DamageDealer (solo DamageReceiver): tocarlo no hace dano.
    // Al morir, su esqueleto si hace dano (skeleton.rs) pero no recibe.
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
        let hit = match contact::flame_shape(fl) {
            contact::FlameShape::Circle(x, y, r) => circle_hits_player(x, y, r, px, py, phw, phh),
            contact::FlameShape::Box(x, y, hw, hh) => aabb_hits_player(x, y, hw, hh, px, py, phw, phh),
        };
        if hit {
            return true;
        }
    }

    let d = &state.devil;
    let dragon_hit = d.dragon_state != 0
        && (0..DRAGON_BOX_COUNT).filter_map(|i| tables::dragon_obb(d, i)).any(|b| b.hits_aabb(px, py, phw, phh));
    dragon_hit
        || (0..4)
            .chain(core::iter::once(THRONE_SKELETON_BOX))
            .filter_map(|index| throne_box(d, index))
            .any(|(x, y, half_w, half_h)| aabb_hits_player(x, y, half_w, half_h, px, py, phw, phh))
}
