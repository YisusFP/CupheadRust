use crate::math::{atan2f, cosf, sinf, sqrtf};
use crate::types::*;
use crate::weapons::explode_mini_carrot;

mod hit;
pub(crate) use self::hit::apply_player_hit;
use self::hit::{check_parry_prepass, circle_intersects_aabb, mini_carrot_hits_player};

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

    // Golpes: caja del LevelPlayerColliderManager de este tick (forma previa al motor, posicion actual).
    let (player_cy, player_hw, player_hh) = player_combat_box(state);
    // Parry: mismo centro que antes de esta correccion (su geometria se revisa aparte).
    let (parry_cy, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    if state.level_id == LEVEL_DEVIL {
        if state.level_won {
            crate::levels::devil::step_devil_win_explosions(state, dt);
            return;
        }
        if crate::levels::devil::check_devil_parry(state, parry_cy) {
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
        if (h.try_parry)(state, parry_cy) {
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
        if crate::levels::slime::try_parry_qmark(state, parry_cy) {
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
    if check_parry_prepass(state, parry_cy) {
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
