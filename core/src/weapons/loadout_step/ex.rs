//! Paso de los proyectiles EX de cada arma (Homing, Bouncer, Charge y Boomerang EX).
use super::*;

pub(super) fn step_homing_ex(state: &mut GameState, dt: f32) {
    let (pcy, _, _) = player_collider_box(state.y, state.p_collider);
    let center = (state.x, pcy);
    let target = if boss_hitbox_active(state) { Some((state.enemy.x, state.enemy.y)) } else { None };
    let cam = (state.cam_x, 0.0, 360.0);
    for i in 0..super::super::loadout::MAX_HOMING_EX {
        let mut h = ws(state).homing_ex[i];
        if !h.active {
            continue;
        }
        if state.hp <= 0 && h.state == HomingState::Swirling {
            homing_ex::stop_swirling(&mut h, &[], cam);
        }
        match h.state {
            HomingState::Swirling => homing_ex::step_swirl(&mut h, center, dt),
            HomingState::Homing => {
                let tc = if h.target.is_some() { target } else { None };
                homing_ex::step_homing(&mut h, tc, cam, dt)
            }
        }
        if h.active && hit_boss(state, h.x, h.y, HOMING_EX_RADIUS, homing_ex::DAMAGE, true) {
            state.super_used = state.super_used.saturating_add(1);
            h.active = false;
            super::super::fx::push(state, super::super::fx::FX_HOMING_EX_DIE, h.x, h.y, h.rotation);
            super::super::sfx::emit(state, super::super::sfx::WSFX_EX_IMPACT | super::super::sfx::WSFX_MISS);
        }
        ws(state).homing_ex[i] = h;
    }
}

pub(super) fn step_bouncer_ex(state: &mut GameState, dt: f32) {
    let is_plat = crate::levels::is_platforming(state.level_id);
    let floor_y = if is_plat { -10000.0 } else { arena_floor_y(state) };
    for i in 0..super::super::loadout::MAX_BOUNCER_EX {
        let mut b = ws(state).bouncer_ex[i];
        if !b.active {
            continue;
        }
        let mut ground = bouncer_ex::update(&mut b, floor_y, dt);
        if is_plat && b.active && crate::levels::platforming_hits_solid(state, b.x, b.y, bouncer_ex::RADIUS) {
            b.active = false;
            ground = true;
        }
        let touch = b.active && hit_test_boss(state, b.x, b.y, bouncer_ex::RADIUS);
        if ground || touch {
            // Die(): WeaponArcProjectileExplosion alcanza a cada receptor en el area en cualquier nivel.
            b.active = false;
            let radius = BOUNCER_EX_EXPLOSION_RADIUS;
            let mut ex_hit = false;
            if enemy_hit_circle(b.x, b.y, radius, state) && damage_boss(state, bouncer_ex::DAMAGE, false, true) {
                ex_hit = true;
            }
            if hit_area_secondary(state, b.x, b.y, radius, bouncer_ex::DAMAGE) {
                ex_hit = true;
            }
            if ex_hit {
                state.super_used = state.super_used.saturating_add(1);
            }
            super::super::fx::push(state, super::super::fx::FX_BOUNCER_EX_EXPLODE, b.x, b.y, 0.0);
            super::super::sfx::emit(state, super::super::sfx::WSFX_BOUNCER_EX_EXPLODE);
        }
        ws(state).bouncer_ex[i] = b;
    }
}

pub(super) fn hit_test_boss(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    state.hp > 0 && !state.level_won && enemy_hit_circle(x, y, r, state) && boss_hitbox_active(state)
}

pub(super) fn step_charge_ex(state: &mut GameState, dt: f32) {
    for i in 0..super::super::loadout::MAX_CHARGE_EX {
        let mut b = ws(state).charge_ex[i];
        if !b.active {
            continue;
        }
        charge_ex::step(&mut b, dt);
        let cx = b.x + charge_ex::COLLIDER_OFFSET_X;
        if b.active
            && !ws(state).charge_ex_hit[i]
            && hit_all_targets_ex(state, cx, b.y, charge_ex::RADIUS, charge_ex::DAMAGE)
        {
            state.super_used = state.super_used.saturating_add(1);
            ws(state).charge_ex_hit[i] = true;
        }
        ws(state).charge_ex[i] = b;
    }
}

pub(super) fn step_boomerang_ex(state: &mut GameState, dt: f32) {
    let (pcy, phw, _) = player_collider_box(state.y, state.p_collider);
    for i in 0..super::super::loadout::MAX_BOOMERANG_EX {
        let mut b = ws(state).boomerang_ex[i];
        if !b.active {
            continue;
        }
        if b.dead {
            b.t += dt;
            if b.t >= 8.0 / 24.0 {
                b.active = false;
            }
            ws(state).boomerang_ex[i] = b;
            continue;
        }
        boomerang_ex::fixed_update(&mut b, (state.x, pcy), phw);
        if b.dead {
            b.t = 0.0;
        }
        let cd = (ws(state).boomerang_ex_cd[i] - dt).max(0.0);
        ws(state).boomerang_ex_cd[i] = cd;
        if !b.dead && cd <= 0.0 && hit_boss(state, b.x, b.y, boomerang_ex::RADIUS, boomerang_ex::DAMAGE, true) {
            if ws_ref(state).boomerang_ex_dmg[i] == 0.0 {
                state.super_used = state.super_used.saturating_add(1);
            }
            let w = ws(state);
            w.boomerang_ex_cd[i] = boomerang_ex::DAMAGE_RATE + boomerang_ex::HIT_FREEZE;
            w.boomerang_ex_dmg[i] += boomerang_ex::DAMAGE;
            boomerang_ex::on_hit(&mut b);
            w.sfx |= super::super::sfx::WSFX_EX_IMPACT; // OnCollisionEnemy con num > 0
            if w.boomerang_ex_dmg[i] > boomerang_ex::MAX_DAMAGE {
                b.dead = true;
                b.t = 0.0;
            }
        }
        boomerang_ex::step_move(&mut b, (state.x, state.y), dt);
        ws(state).boomerang_ex[i] = b;
    }
}
