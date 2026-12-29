// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub fn update_player_bullets(state: &mut GameState, dt: f32) {
    // Niveles de avion: proyectiles propios (PlaneWeapon*), ver levels/blimp/pweapons.rs.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::pweapons::update(state, dt);
        return;
    }
    if state.level_id == LEVEL_DJIMMI {
        crate::levels::djimmi::update_bullets(state, dt);
        return;
    }
    if state.level_id == LEVEL_WALLY {
        crate::levels::wally::update_bullets(state, dt);
        return;
    }
    if state.level_id == LEVEL_ROBOT {
        crate::levels::robot::update_bullets(state, dt);
        return;
    }
    if state.level_id == LEVEL_MERMAID {
        crate::levels::mermaid::update_bullets(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_HORSE {
        crate::levels::dice_palace::horse::update_bullets(state, dt);
        return;
    }
    if ISLAS_2_3 && state.level_id == LEVEL_DICE_MEMORY {
        crate::levels::dice_palace::memory::update_bullets(state, dt);
        return;
    }
    if crate::levels::custom::flying(state) {
        crate::levels::custom::update_bullets(state, dt);
        return;
    }
    if state.level_id == LEVEL_SHMUP_TUTORIAL {
        crate::levels::shmup_tutorial::update_bullets(state, dt);
        return;
    }
    super::update_loadout(state, dt);
    let can_damage_enemies = state.hp > 0 && !state.level_won;

    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        let (x_lim, y_min, y_max) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
            (980.0, -620.0, 820.0)
        } else {
            (790.0, -510.0, 510.0)
        };
        let pre_x = state.bullets[i].x;
        let pre_y = state.bullets[i].y;
        let off = if crate::levels::is_platforming(state.level_id) {
            !crate::levels::platforming_on_screen(state, pre_x, pre_y, (150.0, 150.0, 150.0))
        } else {
            !(-x_lim..=x_lim).contains(&pre_x) || !(y_min..=y_max).contains(&pre_y)
        };
        if off {
            state.bullets[i].active = false;
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let bx = state.bullets[i].x;
        let by = state.bullets[i].y;
        if crate::levels::is_platforming(state.level_id)
            && crate::levels::platforming_hits_solid(state, bx, by, PEASHOT_RADIUS)
        {
            state.bullets[i].active = false;
            super::sfx::emit(state, super::sfx::WSFX_MISS);
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            super::loadout_step::record_death(state, 4, bx, by);
            continue;
        }

        if can_damage_enemies && enemy_hit_circle(bx, by, PEASHOT_RADIUS, state) && boss_hitbox_active(state) {
            damage_boss(state, BULLET_DAMAGE, true, true);
            state.bullets[i].active = false;
            super::sfx::emit(state, super::sfx::WSFX_SHOOT_HIT);
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            super::loadout_step::record_death(state, 4, bx, by);
            continue;
        }

        if can_damage_enemies
            && state.level_id == LEVEL_DEVIL
            && crate::levels::devil::check_devil_minion_peashot(state, bx, by)
        {
            state.bullets[i].active = false;
            super::sfx::emit(state, super::sfx::WSFX_SHOOT_HIT);
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            super::loadout_step::record_death(state, 4, bx, by);
            continue;
        }

        // Hurtbox del Rábano secreto compartida en radish_hurtbox (activa desde t=0 en Intro)
        if can_damage_enemies && state.veggies.radish.active && !state.veggies.radish.dead {
            let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
            if (bx - rcx).abs() < (rhw + PEASHOT_RADIUS) && (by - rcy).abs() < (rhh + PEASHOT_RADIUS) {
                state.bullets[i].active = false;
                damage_radish(state, BULLET_DAMAGE, true, true);
                super::sfx::emit(state, super::sfx::WSFX_SHOOT_HIT);
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                super::loadout_step::record_death(state, 4, bx, by);
                continue;
            }
        }

        if can_damage_enemies {
            for idx in 0..MAX_ENEMY_BULLETS {
                let eb = state.enemy_bullets[idx];
                if eb.active
                    && crate::levels::veggies::carrot_minis::collider_on(&eb)
                    && mini_carrot_hurtbox_hit(bx, by, PEASHOT_RADIUS, &eb, mini_scale(idx))
                {
                    state.bullets[i].active = false;
                    super::sfx::emit(state, super::sfx::WSFX_SHOOT_HIT);
                    let dmg = BULLET_DAMAGE * super::loadout::charm_damage_mult(state);
                    state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                    // hitBox activo tambien durante dying_cr (absorbe la bala; health ya <= 0)
                    state.enemy_bullets[idx].hp -= dmg;
                    if eb.hp > 0.0 && state.enemy_bullets[idx].hp <= 0.0 {
                        state.enemy_bullets[idx].death_delay = 0.10;
                        state.sfx_flags |= SFX_CARROT_BOMB;
                    }
                    crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                    super::loadout_step::record_death(state, 4, bx, by);
                    break;
                }
            }
        }
    }

    if state.fire_timer > 0.0 {
        state.fire_timer -= dt;
    }
}
