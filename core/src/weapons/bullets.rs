// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub fn update_player_bullets(state: &mut GameState, dt: f32) {
    // Niveles de avion: proyectiles propios (PlaneWeapon*), ver levels/blimp/pweapons.rs.
    if state.level_id == LEVEL_BLIMP {
        crate::levels::blimp::pweapons::update(state, dt);
        return;
    }
    let can_damage_enemies = state.hp > 0 && !state.level_won;

    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let bx = state.bullets[i].x;
        let by = state.bullets[i].y;

        if can_damage_enemies
            && enemy_hit_circle(bx, by, PEASHOT_RADIUS, state)
            && damage_boss(state, BULLET_DAMAGE, true)
        {
            state.bullets[i].active = false;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            continue;
        }

        if can_damage_enemies
            && state.level_id == LEVEL_DEVIL
            && crate::levels::devil::check_devil_minion_peashot(state, bx, by)
        {
            state.bullets[i].active = false;
            crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
            continue;
        }

        // Hurtbox del Rábano secreto compartida en radish_hurtbox (activa desde t=0 en Intro)
        if can_damage_enemies && state.veggies.radish.active && !state.veggies.radish.dead {
            let (rcx, rcy, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
            if (bx - rcx).abs() < (rhw + PEASHOT_RADIUS) && (by - rcy).abs() < (rhh + PEASHOT_RADIUS) {
                state.bullets[i].active = false;
                damage_radish(state, BULLET_DAMAGE, true);
                crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                continue;
            }
        }

        if can_damage_enemies {
            for idx in 0..MAX_ENEMY_BULLETS {
                let eb = state.enemy_bullets[idx];
                if eb.active
                    && crate::levels::veggies::carrot_minis::collider_on(&eb)
                    && mini_carrot_hurtbox_hit(bx, by, PEASHOT_RADIUS, &eb)
                {
                    state.bullets[i].active = false;
                    state.super_meter = (state.super_meter + 0.0625 * BULLET_DAMAGE).min(SUPER_METER_MAX);
                    // hitBox activo tambien durante dying_cr (absorbe la bala; health ya <= 0)
                    state.enemy_bullets[idx].hp -= BULLET_DAMAGE;
                    if eb.hp > 0.0 && state.enemy_bullets[idx].hp <= 0.0 {
                        state.enemy_bullets[idx].death_delay = 0.10;
                        state.sfx_flags |= SFX_CARROT_BOMB;
                    }
                    crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, 0, bx, by, 0.0, 0.0, 0.0, 0.0, 1);
                    break;
                }
            }
        }

        let (x_lim, y_min, y_max) = if state.level_id == LEVEL_DEVIL && state.devil.underground {
            (980.0, -620.0, 820.0)
        } else {
            (740.0, -420.0, 700.0)
        };
        if !(-x_lim..=x_lim).contains(&bx) || !(y_min..=y_max).contains(&by) {
            state.bullets[i].active = false;
        }
    }

    if state.fire_timer > 0.0 {
        state.fire_timer -= dt;
    }
}
