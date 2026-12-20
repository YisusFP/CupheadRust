// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub fn devil_head_hurtbox(state: &GameState) -> Option<(f32, f32, f32)> {
    let d = &state.devil;
    if !state.enemy.alive || d.underground || d.boss_state >= DEVIL_STATE_P2_TRANS {
        return None;
    }
    if d.boss_state == DEVIL_STATE_END_P1 && (d.body_anim != ANIM_DEATH_START || d.death_timer >= 0.50) {
        return None;
    }
    tables::sitting_circle(d.body_anim, state.enemy.anim_time)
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

/// # Safety
/// `state` must reference an initialized game state and `bounds` must hold four floats.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn devil_debug_giant_box(state: *const GameState, index: u32, bounds: *mut [f32; 4]) -> bool {
    let (Some(state), Some(bounds)) = (unsafe { state.as_ref() }, unsafe { bounds.as_mut() }) else {
        return false;
    };
    if !state.devil.underground || !state.enemy.alive {
        return false;
    }
    match tables::giant_boxes(&state.devil, state.enemy.anim_time).get(index as usize).copied().flatten() {
        Some((x, y, half_w, half_h)) => {
            *bounds = [x, y, half_w, half_h];
            true
        }
        None => false,
    }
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
    use contact::hazard_cols::{SPIDER_FALL, SPIDER_SPLAT, SPIDER_UP};
    if !d.spider_active {
        return None;
    }
    // Spider_Head: CircleCollider2D + BoxCollider2D (apagada por defecto) animados por los clips de la arana.
    let clip = match d.spider_anim {
        ANIM_SPIDER_SPLAT => &SPIDER_SPLAT,
        ANIM_SPIDER_UP => &SPIDER_UP,
        _ => &SPIDER_FALL,
    };
    let row = clip.at(d.spider_timer);
    let x = d.spider_x;
    if row.1 {
        let b = row.2;
        return Some(SpiderCollider::Box { x: x + b.0, y: d.spider_y + b.1, half_w: b.2 * 0.5, half_h: b.3 * 0.5 });
    }
    row.0.0.then_some(SpiderCollider::Circle { x: x + row.0.1, y: d.spider_y + row.0.2, radius: row.0.3 })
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
    if d.boss_state == DEVIL_STATE_P2_TRANS {
        return false;
    }
    if d.boss_state == DEVIL_STATE_END_P1 {
        return d.body_anim == ANIM_DEATH_START && d.death_timer < 0.50 && devil_head_hurtbox(state).is_some();
    }
    if d.underground {
        return true;
    }
    devil_head_hurtbox(state).is_some() || d.spider_active || d.dragon_state != 0
}

pub(super) fn dragon_boxes(d: &DevilState) -> impl Iterator<Item = tables::Obb> + '_ {
    (0..DRAGON_BOX_COUNT).filter_map(move |i| tables::dragon_obb(d, i))
}

pub fn devil_boss_hit_circle(cx: f32, cy: f32, rad: f32, state: &GameState) -> bool {
    let d = &state.devil;
    if d.boss_state == DEVIL_STATE_P2_TRANS || state.level_won {
        return false;
    }
    if d.boss_state == DEVIL_STATE_END_P1 && (d.body_anim != ANIM_DEATH_START || d.death_timer >= 0.50) {
        return false;
    }
    if d.underground {
        // BoxCollider2D raiz + CollisionChild, animados por fotograma (HEAD_CLIPS).
        return tables::giant_boxes(d, state.enemy.anim_time)
            .into_iter()
            .flatten()
            .any(|(x, y, half_w, half_h)| circle_vs_aabb(cx, cy, rad, x, y, half_w, half_h));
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

    d.dragon_state != 0 && dragon_boxes(d).any(|b| b.hits_circle(cx, cy, rad))
}

pub fn apply_devil_boss_damage(state: &mut GameState, dmg: f32) {
    let d = &state.devil;
    let p1_death_vuln = d.boss_state == DEVIL_STATE_END_P1 && d.body_anim == ANIM_DEATH_START && d.death_timer < 0.50;
    if d.boss_state != DEVIL_STATE_P2_TRANS && (d.boss_state != DEVIL_STATE_END_P1 || p1_death_vuln) && !state.level_won
    {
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
    #[cfg(test)]
    if super::trace_assist::is_on() {
        // Replay asistido: el arnes abre el foso y cambia de fase en el cuadro de Steam; solo la caida del
        // trono (Idle -> P1_Death_Start al final de la vuelta) sale de la simulacion (233025 f1690).
        if phase_change_requested(state)
            && state.devil.boss_state == DEVIL_STATE_IDLE
            && idle_loop_ended(state.enemy.anim_time + dt, dt, P1_IDLE_LOOP)
        {
            start_phase1_defeat(state);
            return true;
        }
        return false;
    }
    if !phase_change_requested(state) {
        return false;
    }

    let d = &state.devil;
    let platforms_settled = d.plats.iter().all(|p| !(1..=3).contains(&p.state_id));
    match d.boss_state {
        // OnPhase2: Idle -> Death_Start tiene Has Exit Time: espera el final de la vuelta de Idle
        DEVIL_STATE_IDLE if idle_loop_ended(state.enemy.anim_time + dt, dt, P1_IDLE_LOOP) => {
            start_phase1_defeat(state)
        }
        // StartHands: OnTransA sale de Idle al final de su vuelta; hands_cr espera el resto (ver start_phase3_hands)
        DEVIL_STATE_P2_GIANT
            if d.p3_head_anim == P3_HEAD_IDLE
                && d.sub_phase <= 2
                && idle_loop_ended(state.enemy.anim_time + dt, dt, P3_IDLE_LOOP) =>
        {
            start_phase3_hands(state)
        }
        DEVIL_STATE_P3_HANDS if !d.whince_active && d.p3_head_anim == P3_HEAD_GRIMACE && platforms_settled => {
            start_phase4_tears(state);
        }
        DEVIL_STATE_P4_TEARS => on_final_knockout(state),
        _ => return false,
    }
    true
}

pub fn imp_hurtbox(imp: &DevilImp) -> (f32, f32, f32, f32) {
    let cx = imp.x + 120.0 * (imp.dir as f32);
    let cy = imp.y - 70.0;
    (cx, cy, 25.0, 70.0)
}

pub fn check_devil_minion_hit(
    state: &mut GameState,
    bx: f32,
    by: f32,
    radius: f32,
    dmg: f32,
    give_meter: bool,
    use_charm: bool,
) -> bool {
    let eff_dmg = if use_charm { dmg * crate::weapons::loadout::charm_damage_mult(state) } else { dmg };
    // 1. Imps en Fase 1
    if !state.devil.underground {
        for imp_idx in 0..MAX_DEVIL_IMPS {
            let imp = state.devil.imps[imp_idx];
            if imp.active && imp.foreground {
                let (icx, icy, ihw, ihh) = imp_hurtbox(&imp);
                if circle_vs_aabb(bx, by, radius, icx, icy, ihw, ihh) {
                    if give_meter {
                        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
                    }
                    state.devil.imps[imp_idx].hp -= eff_dmg;
                    state.devil.imps[imp_idx].hit_flash = 0.125;
                    if state.devil.imps[imp_idx].hp <= 0.0 {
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
            let (cx, cy) = hands::hand_collider_center(h_idx, &h);
            let dx = bx - cx;
            let dy = by - cy;
            let r = 207.0 + radius;
            if dx * dx + dy * dy <= r * r {
                if give_meter {
                    state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
                }
                state.devil.hands[h_idx].hp -= eff_dmg;
                state.devil.hands[h_idx].hit_flash = 0.125;
                if state.devil.hands[h_idx].hp <= 0.0 {
                    state.devil.hands[h_idx].state_id = 4; // DyingSink
                    state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
                    state.devil.hands[h_idx].anim_time = 0.0;
                    state.devil.hands[h_idx].timer = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_DIE;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, cx, cy, 0.0, 0.0, 0.0, 0.0, 1);
                }
                return true;
            }
        }
    }

    // 3. Swoopers morados voladores (Fase 3, 3.5 HP)
    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw)
            && circle_vs_aabb(bx, by, radius, x, y, half_w, half_h)
        {
            if give_meter {
                state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
            }
            state.devil.swoopers[s_idx].hp -= eff_dmg;
            state.devil.swoopers[s_idx].hit_flash = 0.125;
            if state.devil.swoopers[s_idx].hp <= 0.0 {
                state.devil.swoopers[s_idx].active = false;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_DIE;
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
            }
            return true;
        }
    }

    false
}

/// Impacto en area (Super Art I / explosion Lobber EX) contra todos los esbirros del Diablo solapados.
pub fn check_devil_minion_beam(
    state: &mut GameState,
    cx: f32,
    cy: f32,
    hw: f32,
    hh: f32,
    dmg: f32,
) -> bool {
    let mut hit = false;
    let aabb_hit = |ax: f32, ay: f32, ahw: f32, ahh: f32| (cx - ax).abs() < hw + ahw && (cy - ay).abs() < hh + ahh;
    if !state.devil.underground {
        for imp_idx in 0..MAX_DEVIL_IMPS {
            let imp = state.devil.imps[imp_idx];
            if imp.active && imp.foreground {
                let (icx, icy, ihw, ihh) = imp_hurtbox(&imp);
                if aabb_hit(icx, icy, ihw, ihh) {
                    state.devil.imps[imp_idx].hp -= dmg;
                    state.devil.imps[imp_idx].hit_flash = 0.125;
                    if state.devil.imps[imp_idx].hp <= 0.0 {
                        state.devil.imps[imp_idx].active = false;
                        state.devil.sfx_flags |= DEVIL_SFX_IMP_DEATH;
                        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, icx, icy, 0.0, 0.0, 0.0, 0.0, 1);
                    }
                    hit = true;
                }
            }
        }
        return hit;
    }
    for h_idx in 0..MAX_DEVIL_HANDS {
        let h = state.devil.hands[h_idx];
        if h.state_id == 2 || h.state_id == 3 {
            let (hc_x, hc_y) = hands::hand_collider_center(h_idx, &h);
            if circle_vs_aabb(hc_x, hc_y, 207.0, cx, cy, hw, hh) {
                state.devil.hands[h_idx].hp -= dmg;
                state.devil.hands[h_idx].hit_flash = 0.125;
                if state.devil.hands[h_idx].hp <= 0.0 {
                    state.devil.hands[h_idx].state_id = 4;
                    state.devil.hands[h_idx].demon_anim = P3_FAT_DEATH;
                    state.devil.hands[h_idx].anim_time = 0.0;
                    state.devil.hands[h_idx].timer = 0.0;
                    state.devil.sfx_p3_flags |= DEVIL_P3_SFX_FAT_DIE;
                    crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, hc_x, hc_y, 0.0, 0.0, 0.0, 0.0, 1);
                }
                hit = true;
            }
        }
    }
    for s_idx in 0..MAX_DEVIL_SWOOPERS {
        let sw = state.devil.swoopers[s_idx];
        if let Some((x, y, half_w, half_h)) = contact::swooper_box(&sw)
            && aabb_hit(x, y, half_w, half_h)
        {
            state.devil.swoopers[s_idx].hp -= dmg;
            state.devil.swoopers[s_idx].hit_flash = 0.125;
            if state.devil.swoopers[s_idx].hp <= 0.0 {
                state.devil.swoopers[s_idx].active = false;
                state.devil.sfx_p3_flags |= DEVIL_P3_SFX_SWOOP_DIE;
                crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 1, sw.x, sw.y, 0.0, 0.0, 0.0, 0.0, 1);
            }
            hit = true;
        }
    }
    hit
}

pub fn check_devil_minion_peashot(state: &mut GameState, bx: f32, by: f32) -> bool {
    check_devil_minion_hit(state, bx, by, PEASHOT_RADIUS, BULLET_DAMAGE, true, true)
}

pub fn check_devil_minion_ex(state: &mut GameState, cx: f32, cy: f32) -> bool {
    check_devil_minion_hit(state, cx, cy, EX_RADIUS, EX_DAMAGE, false, true)
}
