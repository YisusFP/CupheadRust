use crate::math::{atan2f, cosf, sinf, sqrtf};
use crate::types::*;
use crate::weapons::explode_mini_carrot;

fn circle_intersects_aabb(cx: f32, cy: f32, r: f32, rx: f32, ry: f32, rhw: f32, rhh: f32) -> bool {
    let dx = ((cx - rx).abs() - rhw).max(0.0);
    let dy = ((cy - ry).abs() - rhh).max(0.0);
    dx * dx + dy * dy <= r * r
}

fn mini_carrot_hits_player(eb: &EnemyBullet, px: f32, py: f32, phw: f32, phh: f32) -> bool {
    let speed = sqrtf(eb.vx * eb.vx + eb.vy * eb.vy);
    let (fx, fy) = if speed > 1.0 {
        (eb.vx / speed, eb.vy / speed)
    } else {
        (0.0, -1.0)
    };
    let cx = eb.x + 15.0 * fx;
    let cy = eb.y + 15.0 * fy;
    let dx = px - cx;
    let dy = py - cy;

    let obb_hw_on_x = 50.0 * fx.abs() + 25.0 * fy.abs();
    let obb_hh_on_y = 50.0 * fy.abs() + 25.0 * fx.abs();
    if dx.abs() >= (phw + obb_hw_on_x) || dy.abs() >= (phh + obb_hh_on_y) {
        return false;
    }

    let proj_f = (dx * fx + dy * fy).abs();
    let proj_r = (dx * -fy + dy * fx).abs();
    let p_on_f = phw * fx.abs() + phh * fy.abs();
    let p_on_r = phw * fy.abs() + phh * fx.abs();
    proj_f < (50.0 + p_on_f) && proj_r < (25.0 + p_on_r)
}

fn apply_player_hit(state: &mut GameState, hit_dir: i8) {
    state.sfx_flags |= SFX_HIT | SFX_DAMAGE_CRACK;
    state.hp -= 1;
    state.hit_dir = hit_dir;
    state.dash_timer = 0.0;
    state.ducking = false;
    state.locked = false;
    state.is_shooting = false;
    state.parry_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.grounded = false;
    state.jump_holding = false;
    state.y_norm = HIT_JUMP_POWER;
    crate::vfx::trigger_shake(state, 20.0, 0.60);

    if state.hp > 0 {
        state.invuln_timer = INVINCIBLE_TIME;
        state.hit_stun_timer = HIT_STUN_TIME;
    } else {
        state.invuln_timer = 0.0;
        state.hit_stun_timer = 0.0;
        state.anim_id = 9;
        state.anim_time = 0.0;
    }
}

fn check_parry_prepass(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    for i in 0..MAX_ENEMY_BULLETS {
        let eb = state.enemy_bullets[i];
        if !eb.active || !eb.parryable || eb.kind == 4 {
            continue;
        }
        let (parry_cx, parry_cy, parry_eb_r) = match eb.kind {
            0 => (eb.x, eb.y, 50.0),
            1 => (eb.x, eb.y - 13.0, 20.0),
            _ => (eb.x, eb.y, 24.0),
        };
        let pdx = parry_cx - state.x;
        let pdy = parry_cy - player_cy;
        let parry_reach = PARRY_RADIUS + parry_eb_r;
        if (pdx * pdx + pdy * pdy) <= (parry_reach * parry_reach) {
            state.sfx_flags |= SFX_PARRY;
            if eb.kind == 0 && eb.parryable {
                // VeggiesLevelSpit.Die(): la lombriz rosa explota al morir
                state.sfx_flags |= SFX_WORM_EXPLODE;
            }
            state.enemy_bullets[i].active = false;
            state.parry_timer = 0.0;
            state.parry_ready = true;
            state.grounded = false;
            state.jump_holding = false;
            state.y_norm = PARRY_POWER;
            state.hitstop_timer = HITSTOP_TIME;
            state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
            if state.super_meter >= SUPER_METER_MAX {
                state.sfx_flags |= SFX_PARRY_FULL;
            } else {
                state.sfx_flags |= SFX_PARRY_POWER;
            }
            crate::vfx::spawn_vfx(state, VFX_PARRY, 0, parry_cx, parry_cy, 0.0, 0.0, 0.0, 0.0, 1);
            return true;
        }
    }
    false
}

pub fn update_combat(state: &mut GameState, dt: f32) {
    if state.invuln_timer > 0.0 {
        state.invuln_timer -= dt;
    }

    if state.parry_timer > 0.0 {
        state.parry_timer -= dt;
    }

    let (player_cy, player_hw, player_hh) =
        player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    // Evaluar parry ANTES que cualquier movimiento/daño para congelar todo en hitstop
    if check_parry_prepass(state, player_cy) {
        return;
    }

    let player_can_interact = state.hp > 0 && !state.level_won;

    let body_hit = if state.enemy.phase == 1 {
        circle_intersects_aabb(
            state.enemy.x,
            state.enemy.y,
            state.enemy.half_w,
            state.x,
            player_cy,
            player_hw,
            player_hh,
        )
    } else {
        (state.x - state.enemy.x).abs() < (state.enemy.half_w + player_hw)
            && (player_cy - state.enemy.y).abs() < (state.enemy.half_h + player_hh)
    };

    let enemy_can_touch = state.enemy.alive
        && state.enemy.anim_id != 4
        && state.enemy.anim_id != 5
        && state.enemy.anim_id != 7
        && state.enemy.phase < 2;

    let radish_hit = if state.veggies.radish.active && !state.veggies.radish.dead {
        let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
        (state.x - rcx).abs() < (rhw + player_hw) && (player_cy - rcy).abs() < (rhh + player_hh)
    } else {
        false
    };

    if player_can_interact && state.invuln_timer <= 0.0 && ((enemy_can_touch && body_hit) || radish_hit) {
        apply_player_hit(state, -state.facing);
    }

    for i in 0..MAX_ENEMY_BULLETS {
        let mut eb = state.enemy_bullets[i];
        if !eb.active {
            continue;
        }

        eb.anim_time += dt;

        if eb.kind == 4 {
            if eb.anim_time >= 0.38 {
                eb.active = false;
            }
            state.enemy_bullets[i] = eb;
            continue;
        }

        if eb.kind == 2 && eb.death_delay > 0.0 {
            eb.death_delay -= dt;
            if eb.death_delay <= 0.0 {
                explode_mini_carrot(&mut eb);
                state.enemy_bullets[i] = eb;
                continue;
            }
        }

        if eb.kind == 2 && eb.death_delay <= 0.0 {
            let cur_a = atan2f(eb.vy, eb.vx);
            let tgt_a = atan2f(player_cy - eb.y, state.x - eb.x);
            let mut diff = tgt_a - cur_a;
            while diff > core::f32::consts::PI {
                diff -= core::f32::consts::TAU;
            }
            while diff < -core::f32::consts::PI {
                diff += core::f32::consts::TAU;
            }
            let new_a = cur_a + diff * (dt * 2.3).min(1.0);
            eb.vx = cosf(new_a) * 250.0;
            eb.vy = sinf(new_a) * 250.0;
        }

        if eb.kind == 1 {
            let u = (eb.anim_time / 1.1).min(1.0);
            eb.y = 420.0 + (GROUND_Y - 420.0) * (u * u);
            if eb.anim_time >= 1.1 {
                eb.active = false;
                state.enemy_bullets[i] = eb;
                state.sfx_flags |= SFX_ONION_DROP;
                let vfx = if eb.parryable { VFX_ONION_PINK_DIE } else { VFX_ONION_TEAR_DIE };
                crate::vfx::spawn_vfx(state, vfx, 0, eb.x, GROUND_Y, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
        } else {
            eb.x += eb.vx * dt;
            eb.y += eb.vy * dt;
        }

        if eb.kind == 2 && eb.y <= GROUND_Y {
            eb.y = GROUND_Y;
            explode_mini_carrot(&mut eb);
            state.enemy_bullets[i] = eb;
            continue;
        }

        // Veggies_Carrot_Hypno_Ring.prefab: CollisionDeath.Ground = 1
        if eb.kind == 3 && eb.y <= GROUND_Y {
            eb.active = false;
            state.enemy_bullets[i] = eb;
            continue;
        }

        if eb.x < -760.0 || eb.x > 760.0 || eb.y < -420.0 || eb.y > 720.0 {
            eb.active = false;
            state.enemy_bullets[i] = eb;
            continue;
        }

        let bullet_hit = match eb.kind {
            0 => circle_intersects_aabb(eb.x, eb.y, 50.0, state.x, player_cy, player_hw, player_hh),
            1 => circle_intersects_aabb(eb.x, eb.y - 13.0, 20.0, state.x, player_cy, player_hw, player_hh),
            2 => eb.death_delay <= 0.0 && mini_carrot_hits_player(&eb, state.x, player_cy, player_hw, player_hh),
            _ => {
                // Intro (0..0.25s): offset (0, 0), r: 10->40; Idle (>=0.25s): offset (-5, +3), r=60
                if eb.anim_time < 0.25 {
                    let r = 10.0 + 120.0 * eb.anim_time;
                    circle_intersects_aabb(eb.x, eb.y, r, state.x, player_cy, player_hw, player_hh)
                } else {
                    circle_intersects_aabb(eb.x - 5.0, eb.y + 3.0, 60.0, state.x, player_cy, player_hw, player_hh)
                }
            }
        };

        if player_can_interact && state.hp > 0 && state.invuln_timer <= 0.0 && bullet_hit {
            eb.active = false;
            state.enemy_bullets[i] = eb;
            if eb.kind == 0 {
                if eb.parryable {
                    state.sfx_flags |= SFX_WORM_EXPLODE;
                }
                let vfx = if eb.parryable { VFX_POTATO_PINK_DIE } else { VFX_POTATO_SHOT_DIE };
                crate::vfx::spawn_vfx(state, vfx, 0, eb.x, eb.y, 0.0, 0.0, 0.0, 0.0, 1);
            } else if eb.kind == 1 {
                let vfx = if eb.parryable { VFX_ONION_PINK_DIE } else { VFX_ONION_TEAR_DIE };
                crate::vfx::spawn_vfx(state, vfx, 0, eb.x, eb.y, 0.0, 0.0, 0.0, 0.0, 1);
            }
            apply_player_hit(state, -state.facing);
            continue;
        }

        state.enemy_bullets[i] = eb;
    }

    if state.enemy.hit_flash > 0.0 {
        state.enemy.hit_flash -= dt;
    }
}
