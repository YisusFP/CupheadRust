// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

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

pub(super) fn circle_vs_aabb(cx: f32, cy: f32, r: f32, bx: f32, by: f32, bhw: f32, bhh: f32) -> bool {
    let dx = ((cx - bx).abs() - bhw).max(0.0);
    let dy = ((cy - by).abs() - bhh).max(0.0);
    dx * dx + dy * dy <= r * r
}

pub(super) enum SpiderCollider {
    Circle { x: f32, y: f32, radius: f32 },
    Box { x: f32, y: f32, half_w: f32, half_h: f32 },
}

pub(super) fn spider_collider(d: &DevilState) -> Option<SpiderCollider> {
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

pub(super) fn dragon_boxes(d: &DevilState) -> impl Iterator<Item = (f32, f32, f32, f32)> + '_ {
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

pub(super) fn phase_change_requested(state: &GameState) -> bool {
    let threshold = match state.devil.boss_state {
        DEVIL_STATE_INTRO..=DEVIL_STATE_PITCHFORK => DEVIL_P1_END_HP,
        DEVIL_STATE_P2_GIANT => DEVIL_P2_END_HP,
        DEVIL_STATE_P3_HANDS => DEVIL_P3_END_HP,
        DEVIL_STATE_P4_TEARS => 0.0,
        _ => return false,
    };
    state.enemy.hp <= threshold
}

pub(super) fn advance_pending_phase(state: &mut GameState, dt: f32) -> bool {
    if !phase_change_requested(state) {
        return false;
    }

    let d = &state.devil;
    let platforms_settled = d.plats.iter().all(|p| !(1..=3).contains(&p.state_id));
    match d.boss_state {
        // OnPhase2: Idle -> Death_Start tiene Has Exit Time: espera el final de la vuelta de Idle
        DEVIL_STATE_IDLE
            if d.flames.iter().all(|f| !f.active)
                && idle_loop_ended(state.enemy.anim_time + dt, dt, P1_IDLE_LOOP) =>
        {
            start_phase1_defeat(state)
        }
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
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw)
            && circle_vs_aabb(bx, by, PEASHOT_RADIUS, x, y, half_w, half_h) {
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
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw)
            && circle_vs_aabb(cx, cy, EX_RADIUS, x, y, half_w, half_h) {
                state.devil.swoopers[s_idx].active = false;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_DIE;
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
                return true;
            }
    }

    false
}
