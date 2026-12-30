use crate::levels::veggies::spawn_enemy_bullet;
use crate::types::*;

// LevelProperties.Veggies.Potato por Level.Mode (LevelProperties.cs, Veggies.GetMode).
pub struct PotatoProps {
    pub hp: f32,
    pub idle_time: f32,
    pub series_count: u8,
    pub series_delay: f32,
    pub bullet_count: i32,
    // bulletDelay.GetFloatAt(1 - groups / (seriesCount - 1)) precalculado por serie (VeggiesLevelPotato.potato_cr)
    pub delays: [f32; 3],
    pub bullet_speed: f32,
}

// Easy:   Potato(450, 3f,   3, 1.2f, 3, MinMax(0.4f, 0.7f), -600f)
// Normal: Potato(360, 3f,   3, 1f,   4, MinMax(0.2f, 0.6f), -700f)
// Hard:   Potato(400, 2.5f, 3, 1f,   4, MinMax(0.1f, 0.4f), -1000f)
const EASY: PotatoProps = PotatoProps {
    hp: 450.0,
    idle_time: 3.0,
    series_count: 3,
    series_delay: 1.2,
    bullet_count: 3,
    delays: [0.70, 0.55, 0.40],
    bullet_speed: -600.0,
};
const NORMAL: PotatoProps = PotatoProps {
    hp: 360.0,
    idle_time: 3.0,
    series_count: 3,
    series_delay: 1.0,
    bullet_count: 4,
    delays: [0.60, 0.40, 0.20],
    bullet_speed: -700.0,
};
const HARD: PotatoProps = PotatoProps {
    hp: 400.0,
    idle_time: 2.5,
    series_count: 3,
    series_delay: 1.0,
    bullet_count: 4,
    delays: [0.40, 0.25, 0.10],
    bullet_speed: -1000.0,
};

pub fn props(difficulty: u8) -> &'static PotatoProps {
    match difficulty {
        DIFF_EASY => &EASY,
        DIFF_HARD => &HARD,
        _ => &NORMAL,
    }
}

// potato_cr: tras cada serie espera seriesDelay + START_SHOOTING_TIME (0.6f)
const START_SHOOTING_TIME: f32 = 0.6;

// VeggiesLevelPotato.cs + animator_level_veggies_potato.controller (AnyState -> Shoot, hasExit=0)
pub fn update(state: &mut GameState, dt: f32, anim_dt: f32) {
    let p = props(state.difficulty);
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
            state.veggies.held_shot = 0;
            state.enemy_shot_count += 1;
            // projectileParryFlag = shots == bulletCount (ultimo disparo de cada serie)
            let parry = state.enemy_shot_count % p.bullet_count == 0;
            state.sfx_flags |= if parry { SFX_POTATO_WORM } else { SFX_POTATO_SPIT };
            crate::vfx::spawn_vfx(state, VFX_POTATO_SPIT, 0, 180.0, -184.0, 0.0, 0.0, 0.0, 0.0, 1);

            spawn_enemy_bullet(&mut state.enemy_bullets, 0, parry, 0.0, 180.0, -184.0, p.bullet_speed, 0.0);
        }

        // Las esperas de potato_cr corren aunque una super tenga apagado el Animator.
        if state.enemy.shot_fired && anim_dt == 0.0 {
            state.veggies.held_shot += 1;
        }
        let held = state.veggies.held_shot as f32 / 60.0;

        let delay = p.delays[(state.enemy.burst_index.max(0) as usize).min(2)];
        let is_group_end = state.enemy_shot_count % p.bullet_count == 0;

        // Delay corto (< resto del clip): AnyState -> Shoot interrumpe el clip. potato_cr detecta
        // didShoot (evento Shoot @0.375) un frame despues (`while (!didShoot) yield return null`) y
        // recien ahi empieza WaitForSeconds(delay). Steam 203456/215735 (Regular): series 2 y 3 a
        // 48-49 y 36-37 frames = 1 + ceil(delay*60) + 23; sin ese frame salian 47 y 35.
        if !is_group_end && state.enemy.anim_time + held >= 0.375 + dt + delay {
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
            let rest_of_shoot = ANIM_DUR - 0.375 + held;

            if is_group_end {
                // potato_cr: tambien tras el ultimo Shoot se reanuda el while
                // (!didShoot) al tick siguiente, antes de las esperas de serie.
                let delay = delay + dt;
                state.enemy.burst_index += 1;
                if state.enemy.burst_index >= p.series_count as i32 {
                    state.enemy.burst_index = 0;
                    state.enemy_shot_count = 0;
                    state.enemy_fire_timer = (delay + p.idle_time - rest_of_shoot).max(0.05);
                } else {
                    state.enemy_fire_timer = (delay + p.series_delay + START_SHOOTING_TIME - rest_of_shoot).max(0.05);
                }
            } else {
                // potato_cr: tambien tras Shoot no terminal espera 1 frame antes de WaitForSeconds(delay).
                state.enemy_fire_timer = (delay + dt - rest_of_shoot).max(0.0);
            }
        }
    }
}
