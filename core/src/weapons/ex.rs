// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub fn fire_peashot_ex(state: &mut GameState) {
    let mut dx = state.ex_aim_x as f32;
    let mut dy = state.ex_aim_y as f32;
    if dx == 0.0 && dy == 0.0 {
        dx = state.facing as f32;
    }
    if dx != 0.0 && dy != 0.0 {
        dx *= core::f32::consts::FRAC_1_SQRT_2;
        dy *= core::f32::consts::FRAC_1_SQRT_2;
    }
    // Player.prefab ExRoot localPosition=(0,70), escalado por la plataforma padre en Run & Gun (Steam Tree 150445/150719: sy=0.94 -> 65.8).
    let ex_root_y = 70.0
        * if crate::levels::is_platforming(state.level_id) {
            crate::levels::platforming_parent_scale(state).1
        } else {
            1.0
        };
    // LevelPlayerWeaponManager.CreateExDust: detras de ExRoot (-15 adelante) y rotado al disparo
    crate::vfx::spawn_vfx(
        state,
        VFX_EX_DUST,
        0,
        state.x - dx * 15.0,
        state.y + ex_root_y - dy * 15.0,
        dx,
        dy,
        0.0,
        0.0,
        state.facing,
    );
    for ex in &mut state.ex_bullets {
        if !ex.active {
            *ex = ExBullet {
                x: state.x,
                y: state.y + ex_root_y,
                vx: dx * EX_SPEED,
                vy: dy * EX_SPEED,
                anim_time: 0.0,
                total_damage: 0.0,
                boss_cd: 0.0,
                radish_cd: 0.0,
                freeze_timer: 0.0,
                active: true,
                dead: false,
                _pad0: 0,
                _pad1: 0,
            };
            break;
        }
    }
}

pub(super) fn record_ex_impact(state: &mut GameState, i: usize, hx: f32, hy: f32) -> bool {
    if state.ex_bullets[i].total_damage == 0.0 {
        state.super_used = state.super_used.saturating_add(1);
    }
    state.ex_bullets[i].freeze_timer = EX_HIT_FREEZE;
    state.ex_bullets[i].total_damage += EX_DAMAGE;
    state.sfx_flags |= SFX_EX_HIT;
    crate::vfx::spawn_vfx(state, VFX_EX_HIT, 0, hx, hy, 0.0, 0.0, 0.0, 0.0, 1);
    if state.ex_bullets[i].total_damage > EX_MAX_DAMAGE {
        state.ex_bullets[i].dead = true;
        state.ex_bullets[i].anim_time = 0.0;
        return true;
    }
    false
}

pub fn update_ex_bullets(state: &mut GameState, dt: f32) {
    let can_damage = state.hp > 0 && !state.level_won;
    for i in 0..MAX_EX_BULLETS {
        let b = &mut state.ex_bullets[i];
        if !b.active {
            continue;
        }
        b.anim_time += dt;
        if b.dead {
            if b.anim_time >= 9.0 / 24.0 {
                b.active = false;
            }
            continue;
        }
        b.boss_cd = (b.boss_cd - dt).max(0.0);
        b.radish_cd = (b.radish_cd - dt).max(0.0);
        if b.freeze_timer > 0.0 {
            b.freeze_timer = (b.freeze_timer - dt).max(0.0);
        } else {
            b.x += b.vx * dt;
            b.y += b.vy * dt;
        }

        let ex = *b;
        let (nx, ny) = (ex.vx / EX_SPEED, ex.vy / EX_SPEED);
        let y_sign = if nx < -0.1 { -1.0 } else { 1.0 };
        let cx = ex.x + 120.0 * nx - 5.0 * y_sign * (-ny);
        let cy = ex.y + 120.0 * ny - 5.0 * y_sign * nx;
        let hx = ex.x + 188.0 * nx;
        let hy = ex.y + 188.0 * ny;

        if can_damage
            && ex.boss_cd <= 0.0
            && enemy_hit_circle(cx, cy, EX_RADIUS, state)
            && damage_boss(state, EX_DAMAGE, false, true)
        {
            state.ex_bullets[i].boss_cd = EX_DAMAGE_RATE;
            if record_ex_impact(state, i, hx, hy) {
                continue;
            }
        }

        // This level uses the secondary-target cooldown for its minions.
        if can_damage
            && !state.ex_bullets[i].dead
            && state.level_id == LEVEL_DEVIL
            && ex.radish_cd <= 0.0
            && crate::levels::devil::check_devil_minion_ex(state, cx, cy)
        {
            state.ex_bullets[i].radish_cd = EX_DAMAGE_RATE;
            if record_ex_impact(state, i, hx, hy) {
                continue;
            }
        }

        if can_damage
            && !state.ex_bullets[i].dead
            && state.ex_bullets[i].radish_cd <= 0.0
            && state.veggies.radish.active
            && !state.veggies.radish.dead
        {
            let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
            if (cx - rcx).abs() < (rhw + EX_RADIUS) && (cy - rcy).abs() < (rhh + EX_RADIUS) {
                state.ex_bullets[i].radish_cd = EX_DAMAGE_RATE;
                damage_radish(state, EX_DAMAGE, false, true);
                if record_ex_impact(state, i, hx, hy) {
                    continue;
                }
            }
        }

        if can_damage && !state.ex_bullets[i].dead && state.ex_bullets[i].freeze_timer <= 0.0 {
            let eff_dmg = EX_DAMAGE * super::loadout::charm_damage_mult(state);
            for idx in 0..MAX_ENEMY_BULLETS {
                let eb = state.enemy_bullets[idx];
                if eb.active
                    && crate::levels::veggies::carrot_minis::collider_on(&eb)
                    && mini_carrot_hurtbox_hit(cx, cy, EX_RADIUS, &eb, mini_scale(idx))
                {
                    // hitBox activo tambien durante dying_cr (absorbe la bala; health ya <= 0)
                    state.enemy_bullets[idx].hp -= eff_dmg;
                    if eb.hp > 0.0 && state.enemy_bullets[idx].hp <= 0.0 {
                        state.enemy_bullets[idx].death_delay = 0.10;
                        state.sfx_flags |= SFX_CARROT_BOMB;
                    }
                    if record_ex_impact(state, i, hx, hy) {
                        break;
                    }
                }
            }
        }

        let (ex_lim, ey_min, ey_max) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
            (1050.0, -650.0, 900.0)
        } else {
            (820.0, -460.0, 760.0)
        };
        let off = if crate::levels::is_platforming(state.level_id) {
            // mismos margenes que en las arenas (820 = 640 + 180, -460 = -360 - 100, 760 = 360 + 400) sobre la camara
            !crate::levels::platforming_on_screen(state, ex.x, ex.y, (180.0, 100.0, 400.0))
        } else {
            ex.x < -ex_lim || ex.x > ex_lim || ex.y < ey_min || ex.y > ey_max
        };
        if off {
            state.ex_bullets[i].active = false;
        }
    }
}
