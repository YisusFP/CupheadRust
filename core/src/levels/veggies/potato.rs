use crate::levels::veggies::spawn_enemy_bullet;
use crate::types::*;

// VeggiesLevelPotato.cs + animator_level_veggies_potato.controller (AnyState -> Shoot, hasExit=0)
pub fn update(state: &mut GameState, dt: f32) {
    if state.enemy.anim_id == 0 {
        state.enemy_fire_timer -= dt;
        if state.enemy_fire_timer <= 0.0 {
            state.enemy.anim_id = 1;
            state.enemy.anim_time = 0.0;
            state.enemy.shot_fired = false;
        }
        return;
    }

    if state.enemy.anim_id == 1 {
        if state.enemy.anim_time >= 0.375 && !state.enemy.shot_fired {
            state.enemy.shot_fired = true;
            state.enemy_shot_count += 1;
            state.sfx_flags |= if state.enemy_shot_count % 4 == 0 {
                SFX_POTATO_WORM
            } else {
                SFX_POTATO_SPIT
            };
            crate::vfx::spawn_vfx(state, VFX_POTATO_SPIT, 0, 180.0, -184.0, 0.0, 0.0, 0.0, 0.0, 1);

            spawn_enemy_bullet(
                &mut state.enemy_bullets,
                0,
                state.enemy_shot_count % 4 == 0,
                0.0,
                180.0,
                -184.0,
                -700.0,
                0.0,
            );
        }

        let delay = match state.enemy.burst_index {
            0 => 0.60,
            1 => 0.40,
            _ => 0.20,
        };
        let is_group_end = state.enemy_shot_count % 4 == 0;

        // Ronda 3 (delay 0.20s): AnyState -> Shoot interrumpe a los 0.375 + 0.20 = 0.575s
        if !is_group_end && state.enemy.anim_time >= 0.375 + delay {
            state.enemy.anim_id = 1;
            state.enemy.anim_time = 0.0;
            state.enemy.shot_fired = false;
            return;
        }

        // anim_level_veggies_potato_shoot.anim: 22 frames @ 24fps = 0.9166667s
        const ANIM_DUR: f32 = 22.0 / 24.0;
        if state.enemy.anim_time >= ANIM_DUR {
            state.enemy.anim_id = 0;
            state.enemy.anim_time = 0.0;
            let rest_of_shoot = ANIM_DUR - 0.375;

            if is_group_end {
                state.enemy.burst_index += 1;
                if state.enemy.burst_index >= 3 {
                    state.enemy.burst_index = 0;
                    state.enemy_shot_count = 0;
                    state.enemy_fire_timer = (delay + 3.0 - rest_of_shoot).max(0.05);
                } else {
                    state.enemy_fire_timer = (delay + 1.0 + 0.6 - rest_of_shoot).max(0.05);
                }
            } else {
                state.enemy_fire_timer = (delay - rest_of_shoot).max(0.0);
            }
        }
    }
}
