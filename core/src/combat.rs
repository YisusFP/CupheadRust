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
    let (fx, fy) = if speed > 1.0 { (eb.vx / speed, eb.vy / speed) } else { (0.0, -1.0) };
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
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.anim_id = 41; // ANIM_PLAYER_GHOST
        state.anim_time = 0.0;
        state.death_timer = 0.0;
        if state.level_id == LEVEL_DEVIL {
            let dmg_dealt = (crate::levels::devil::DEVIL_NORMAL_HP - state.enemy.hp).max(0.0);
            state.death_progress = (dmg_dealt / crate::levels::devil::DEVIL_NORMAL_HP).clamp(0.0, 1.0);
            state.death_secret = false;
        } else if let Some(h) = crate::levels::hooks(state.level_id) {
            state.death_progress = (h.death_progress)(state);
            state.death_secret = false;
        } else if state.level_id == LEVEL_SLIME {
            let dmg_dealt = (crate::levels::slime::SLIME_HP - state.enemy.hp).max(0.0);
            state.death_progress = (dmg_dealt / crate::levels::slime::SLIME_HP).clamp(0.0, 1.0);
            state.death_secret = false;
        } else {
            // VeggiesLevel.cs: la linea de tiempo suma Papa(360) + Cebolla(400) + Zanahoria(475) = 1235
            // OnionHappyLeave(): al activar el secreto suma los 400 HP de la Cebolla inmediatamente
            let dmg_dealt = match state.enemy.phase {
                0 => 360.0 - state.enemy.hp,
                1 if state.enemy.anim_id == 7 => 360.0 + 400.0,
                1 => 360.0 + (400.0 - state.enemy.hp),
                _ => 360.0 + 400.0 + (475.0 - state.enemy.hp),
            };
            state.death_progress = (dmg_dealt / 1235.0).clamp(0.0, 1.0);
            state.death_secret = state.veggies.radish.active
                || state.veggies.radish.dead
                || (state.enemy.phase == 1 && state.enemy.anim_id == 7);
        }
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
            if eb.kind == 0 {
                // VeggiesLevelSpit.Die(): la lombriz rosa explota al morir
                state.sfx_flags |= SFX_WORM_EXPLODE;
            }
            state.enemy_bullets[i].active = false;
            state.parry_timer = 0.0;
            state.parry_ready = true;
            state.parries_count = state.parries_count.saturating_add(1);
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
    // Niveles de avion: los peligros usan la caja del PlanePlayerColliderManager.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::combat(state, dt);
        return;
    }
    if state.invuln_timer > 0.0 {
        state.invuln_timer -= dt;
    }

    if state.parry_timer > 0.0 {
        state.parry_timer -= dt;
    }

    let (player_cy, player_hw, player_hh) =
        player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    if state.level_id == LEVEL_DEVIL {
        if state.level_won {
            crate::levels::devil::step_devil_win_explosions(state, dt);
            return;
        }
        if crate::levels::devil::check_devil_parry(state, player_cy) {
            return;
        }
        let player_can_interact = state.hp > 0 && !state.level_won;
        if player_can_interact
            && state.invuln_timer <= 0.0
            && crate::levels::devil::check_devil_hazards_hit_player(state, state.x, player_cy, player_hw, player_hh)
        {
            apply_player_hit(state, -state.facing);
        }
        if state.enemy.hit_flash > 0.0 {
            state.enemy.hit_flash -= dt;
        }
        return;
    }

    if let Some(h) = crate::levels::hooks(state.level_id) {
        if (h.try_parry)(state, player_cy) {
            return;
        }
        let player_can_interact = state.hp > 0 && !state.level_won;
        if player_can_interact
            && state.invuln_timer <= 0.0
            && (h.hits_player)(state, state.x, player_cy, player_hw, player_hh)
        {
            apply_player_hit(state, -state.facing);
        }
        return;
    }

    if state.level_id == LEVEL_SLIME {
        // Parry de los signos de interrogacion (Spiker con _canParry=1) antes del daño.
        if crate::levels::slime::try_parry_qmark(state, player_cy) {
            return;
        }
        // SlimeLevelSlime.OnCollisionPlayer: cuerpo, signos y golpe de la lapida.
        let player_can_interact = state.hp > 0 && !state.level_won;
        if player_can_interact
            && state.invuln_timer <= 0.0
            && crate::levels::slime::contact_hits_player(state, state.x, player_cy, player_hw, player_hh)
        {
            apply_player_hit(state, -state.facing);
        }
        return;
    }

    // Evaluar parry ANTES que cualquier movimiento/daño para congelar todo en hitstop
    if check_parry_prepass(state, player_cy) {
        return;
    }

    let player_can_interact = state.hp > 0 && !state.level_won;

    let (ex, ey, ehw, ehh) = boss_hurtbox(&state.enemy);
    let body_hit = if state.enemy.phase == 1 {
        circle_intersects_aabb(ex, ey, ehw, state.x, player_cy, player_hw, player_hh)
    } else {
        (state.x - ex).abs() < (ehw + player_hw) && (player_cy - ey).abs() < (ehh + player_hh)
    };

    // Papa: collider off en tierra (<0.875s); Cebolla: collider off en tierra (<0.9167s)
    // y en Bashful Exit (anim_id == 7); ambos off al morir (anim_id == 5).
    let potato_underground = state.enemy.phase == 0
        && ((state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < INTRO_POTATO_SPAWN)
            || (state.enemy.anim_id == 4 && state.enemy.anim_time < 0.875));
    let onion_no_col = state.enemy.phase == 1
        && (state.enemy.anim_id == 7 || (state.enemy.anim_id == 4 && state.enemy.anim_time < 0.9166667));
    let enemy_can_touch =
        state.enemy.alive && state.enemy.phase < 2 && state.enemy.anim_id != 5 && !potato_underground && !onion_no_col;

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
                state.veggies.onion_drops = state.veggies.onion_drops.saturating_add(1);
                let vfx = if eb.parryable { VFX_ONION_PINK_DIE } else { VFX_ONION_TEAR_DIE };
                let var = (crate::rng::next_rand(&mut state.vfx_rng) % 3) as u8;
                crate::vfx::spawn_vfx(state, vfx, var, eb.x, GROUND_Y, 0.0, 0.0, 0.0, 0.0, 1);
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

        // Veggies_Carrot_Hypno_Ring.prefab: CollisionDeath.Ground = 1 -> anim_level_veggies_carrot_hypno_ring_die
        if eb.kind == 3 && eb.y <= GROUND_Y {
            eb.active = false;
            state.enemy_bullets[i] = eb;
            crate::vfx::spawn_vfx(state, VFX_CARROT_RING_DIE, 0, eb.x, GROUND_Y, 0.0, 0.0, 0.0, 0.0, 1);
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
                // anim_level_veggies_carrot_hypno_ring_intro: r 10->40 lineal en 0.2083s (pendiente 144), offset (0, 0);
                // despues (Idle) vuelve al prefab: offset (-5, +3), r=60
                if eb.anim_time < 0.25 {
                    let r = (10.0 + 144.0 * eb.anim_time).min(40.0);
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
                let var = (crate::rng::next_rand(&mut state.vfx_rng) % 3) as u8;
                crate::vfx::spawn_vfx(state, vfx, var, eb.x, eb.y, 0.0, 0.0, 0.0, 0.0, 1);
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
