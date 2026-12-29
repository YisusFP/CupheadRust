use crate::levels::veggies::carrot_minis;
use crate::math::sqrtf;
use crate::types::*;

mod hit;
pub(crate) use self::hit::apply_player_hit;
pub(crate) use self::hit::{PARRY_HIT_CLEAR_ARMED, PARRY_HIT_CLEAR_PENDING};
use self::hit::{check_parry_prepass, circle_intersects_aabb, mini_carrot_hits_player};

fn try_whetstone(state: &mut GameState, parry_cy: f32) -> bool {
    #[cfg(test)]
    if (state.level_id == LEVEL_FOREST && crate::levels::forest::enemies::PARRY_FROM_TRACE.with(|c| c.get()))
        || (state.level_id == LEVEL_TREE && crate::levels::tree::enemies::PARRY_FROM_TRACE.with(|c| c.get()))
    {
        return false;
    }
    if crate::weapons::loadout::charm(state) != CHARM_PARRY_ATTACK
        || crate::weapons::loadout::ws_ref(state).whetstone_used
    {
        return false;
    }
    if crate::weapons::try_whetstone_parry(state, parry_cy) {
        crate::weapons::loadout::ws(state).whetstone_used = true;
        return true;
    }
    false
}

pub fn update_combat(state: &mut GameState, dt: f32) {
    // Niveles de avion: los peligros usan la caja del PlanePlayerColliderManager.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::combat(state, dt);
        return;
    }
    if state.level_id == LEVEL_DJIMMI {
        crate::levels::djimmi::combat(state, dt);
        return;
    }
    if state.level_id == LEVEL_WALLY {
        crate::levels::wally::combat(state, dt);
        return;
    }
    if state.level_id == LEVEL_ROBOT {
        crate::levels::robot::combat(state, dt);
        return;
    }
    if state.level_id == LEVEL_MERMAID {
        crate::levels::mermaid::combat(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE {
        crate::levels::dice_palace::horse::combat(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY {
        crate::levels::dice_palace::memory::combat(state, dt);
        return;
    }
    if crate::levels::custom::flying(state) {
        crate::levels::custom::combat(state, dt);
        return;
    }
    if state.level_id == LEVEL_SHMUP_TUTORIAL {
        crate::levels::shmup_tutorial::combat(state, dt);
        return;
    }
    let super_paused = matches!(crate::weapons::loadout::ws_ref(state).super_state, 1 | 2);
    if !super_paused && state.invuln_timer > 0.0 {
        state.invuln_timer -= dt;
    }

    if state.parry_timer > 0.0 && (crate::weapons::loadout::charm(state) != CHARM_PARRY_PLUS || state.grounded) {
        state.parry_timer -= dt;
    }

    // Golpes: caja del LevelPlayerColliderManager de este tick (forma previa al motor, posicion actual).
    let (player_cy, player_hw, player_hh) = player_combat_box(state);
    // Parry: mismo centro que antes de esta correccion (su geometria se revisa aparte).
    let (parry_cy, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);

    if !super_paused && crate::player::try_parry_heart(state, parry_cy) {
        return;
    }

    if state.level_id == LEVEL_DEVIL {
        if state.level_won {
            crate::levels::devil::step_devil_win_explosions(state, dt);
            return;
        }
        if !super_paused && (crate::levels::devil::check_devil_parry(state, parry_cy) || try_whetstone(state, parry_cy))
        {
            return;
        }
        let player_can_interact = !super_paused && state.hp > 0 && !state.level_won;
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
        if !super_paused && ((h.try_parry)(state, parry_cy) || try_whetstone(state, parry_cy)) {
            return;
        }
        let player_can_interact = !super_paused && state.hp > 0 && !state.level_won;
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
        if !super_paused && (crate::levels::slime::try_parry_qmark(state, parry_cy) || try_whetstone(state, parry_cy)) {
            return;
        }
        // SlimeLevelSlime.OnCollisionPlayer: cuerpo, signos y golpe de la lapida.
        let player_can_interact = !super_paused && state.hp > 0 && !state.level_won;
        if player_can_interact
            && state.invuln_timer <= 0.0
            && crate::levels::slime::contact_hits_player(state, state.x, player_cy, player_hw, player_hh)
        {
            apply_player_hit(state, -state.facing);
        }
        return;
    }

    // Evaluar parry ANTES que cualquier movimiento/daño para congelar todo en hitstop
    if !super_paused && (check_parry_prepass(state, parry_cy) || try_whetstone(state, parry_cy)) {
        return;
    }

    let player_can_interact = !super_paused && state.hp > 0 && !state.level_won;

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
            if carrot_minis::explosion_done(&eb) {
                eb.active = false;
            }
            state.enemy_bullets[i] = eb;
            continue;
        }

        let mut frozen = false;
        if eb.kind == 2 {
            match carrot_minis::step(&mut eb, state.difficulty, state.x, player_cy, &mut state.vfx_rng, dt) {
                carrot_minis::STEP_EXPLODED => {
                    state.enemy_bullets[i] = eb;
                    continue;
                }
                carrot_minis::STEP_FROZEN => frozen = true,
                _ => {}
            }
        }

        if eb.kind == 1 {
            // VeggiesLevelOnionTearProjectile.projectile_cr: easeInQuad durante properties.tearTime
            // (Normal 1.1s | Hard 0.9s)
            let tear_time = crate::levels::veggies::onion::props(state.difficulty).tear_time;
            let u = (eb.anim_time / tear_time).min(1.0);
            eb.y = 420.0 + (GROUND_Y - 420.0) * (u * u);
            if eb.anim_time >= tear_time {
                eb.active = false;
                state.enemy_bullets[i] = eb;
                state.sfx_flags |= SFX_ONION_DROP;
                state.veggies.onion_drops = state.veggies.onion_drops.saturating_add(1);
                let vfx = if eb.parryable { VFX_ONION_PINK_DIE } else { VFX_ONION_TEAR_DIE };
                let facing = tear_die_facing(&mut state.vfx_rng);
                crate::vfx::spawn_vfx(state, vfx, 0, eb.x, GROUND_Y, 0.0, 0.0, 0.0, 0.0, facing);
                continue;
            }
        } else if !frozen {
            eb.x += eb.vx * dt;
            eb.y += eb.vy * dt;
        }

        // OnCollisionGround -> Die() solo si el collider sigue activo
        if eb.kind == 2 && carrot_minis::collider_on(&eb) && eb.y <= GROUND_Y {
            eb.y = GROUND_Y;
            carrot_minis::explode(&mut eb, &mut state.vfx_rng);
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
            // dying_cr deja el collider activo los 0.1s previos a Die()
            2 => {
                carrot_minis::collider_on(&eb) && mini_carrot_hits_player(&eb, state.x, player_cy, player_hw, player_hh)
            }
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
                let facing = tear_die_facing(&mut state.vfx_rng);
                crate::vfx::spawn_vfx(state, vfx, 0, eb.x, eb.y, 0.0, 0.0, 0.0, 0.0, facing);
            } else if eb.kind == 2 {
                // CollisionDeath.OnlyPlayer: HomingProjectile.OnCollisionPlayer -> Die() -> "OnDeath"
                // (explota en el sitio en vez de desaparecer)
                eb.active = true;
                carrot_minis::explode(&mut eb, &mut state.vfx_rng);
                state.enemy_bullets[i] = eb;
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

// VeggiesLevelOnionTearProjectile.Die(): transform.SetScale(MathUtils.RandomBool() ? 1 : -1).
// El Animator de la lagrima siempre arranca en el estado A y A -> Death_A (Steam: solo aparecen
// veggie_onion_tear_drop_a_* y tear_drop_death_a_*), asi que no hay variantes B/C de muerte.
fn tear_die_facing(vfx_rng: &mut u32) -> i8 {
    if crate::rng::next_rand(vfx_rng) & 1 == 0 { 1 } else { -1 }
}
