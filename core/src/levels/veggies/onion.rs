use crate::levels::veggies::spawn_enemy_bullet;
use crate::rng::next_rand;
use crate::types::*;

// 7 patrones oficiales de LevelProperties.Veggies.Onion (Normal)
const PATTERNS: [[f32; 11]; 7] = [
    [280.0, 630.0, 400.0, 500.0, 335.0, 450.0, 280.0, 635.0, 535.0, 280.0, 525.0],
    [450.0, 280.0, 350.0, 630.0, 280.0, 560.0, 460.0, 335.0, 630.0, 510.0, 360.0],
    [630.0, 280.0, 470.0, 550.0, 320.0, 400.0, 280.0, 630.0, 505.0, 360.0, 280.0],
    [450.0, 550.0, 350.0, 630.0, 280.0, 400.0, 300.0, 500.0, 280.0, 630.0, 315.0],
    [330.0, 630.0, 415.0, 280.0, 520.0, 630.0, 280.0, 450.0, 500.0, 280.0, 570.0],
    [450.0, 630.0, 400.0, 280.0, 330.0, 570.0, 450.0, 350.0, 280.0, 630.0, 500.0],
    [630.0, 400.0, 280.0, 550.0, 630.0, 350.0, 280.0, 450.0, 500.0, 280.0, 400.0],
];

// LevelProperties.Veggies.Onion (modo Normal, LevelProperties.cs:19584)
const TEAR_ANTICIPATE: f32 = 0.2;  // properties.tearAnticipate
const TEAR_COMMA_DELAY: f32 = 0.2; // properties.tearCommaDelay
const PATTERN_LEN: i32 = 11;

fn random_tear_delay(rng: &mut u32) -> f32 {
    0.30 + (next_rand(rng) % 401) as f32 * 0.001
}

// properties.pinkTearRange = MinMax(4f, 6f) -> Unity Random.Range(int 4, int 6) yields 4 or 5
fn random_pink_gap(rng: &mut u32) -> i32 {
    4 + (next_rand(rng) % 2) as i32
}

fn start_cry_cycle(state: &mut GameState) {
    state.enemy.anim_id = 1; // ONION_CRY
    state.enemy.anim_time = 0.0;
    state.sfx_flags |= SFX_ONION_CRY;
    state.veggies.onion_pattern_idx = (next_rand(&mut state.rng) % 7) as u8;
    state.veggies.onion_left_idx = 0;
    state.veggies.onion_right_idx = 0;
    state.veggies.onion_left_pink = random_pink_gap(&mut state.rng);
    state.veggies.onion_right_pink = random_pink_gap(&mut state.rng);
    // tears_cr: primer chorro = tearAnticipate + Random(0.3, 0.7)
    state.enemy_fire_timer = TEAR_ANTICIPATE + random_tear_delay(&mut state.rng);
    state.veggies.onion_right_timer = TEAR_ANTICIPATE + random_tear_delay(&mut state.rng);
}

#[allow(clippy::too_many_arguments)]
fn step_tear_side(
    bullets: &mut [EnemyBullet; MAX_ENEMY_BULLETS],
    rng: &mut u32,
    pat: usize,
    side: f32,
    timer: &mut f32,
    idx: &mut i32,
    pink_left: &mut i32,
    dt: f32,
) {
    *timer -= dt;
    if *timer <= 0.0 {
        let offset = PATTERNS[pat][(*idx as usize) % (PATTERN_LEN as usize)];
        *idx += 1;
        *pink_left -= 1;
        let is_pink = *pink_left <= 0;
        if is_pink {
            *pink_left = random_pink_gap(rng);
        }
        spawn_enemy_bullet(bullets, 1, is_pink, 0.0, side * offset, 420.0, 0.0, 0.0);
        // VeggiesLevelOnion.tears_cr: en Normal los 7 patrones separan cada posicion con ',',
        // asi que tearCommaDelay (0.2s) corre tras CADA lagrima ademas de tearDelay (0.3..0.7s).
        *timer = random_tear_delay(rng) + TEAR_COMMA_DELAY;
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    // In_Idle (anim_level_veggies_onion_in_idle.anim: 1.5833s, una sola vez).
    // El trigger SadStart/HappyExit espera a que el clip termine (HasExitTime=1).
    if state.enemy.anim_id == 3 {
        if state.veggies.onion_passive {
            state.veggies.onion_happy_timer += dt;
        }
        if state.enemy.anim_time >= 1.5833333 {
            if state.veggies.onion_sad_pending {
                state.veggies.onion_sad_pending = false;
                state.enemy.anim_id = 6; // SAD_START
                state.enemy.anim_time = 0.0;
            } else if state.veggies.onion_passive && state.veggies.onion_happy_timer >= 6.0 {
                state.veggies.onion_passive = false;
                state.enemy.anim_id = 7; // ONION_BASHFUL (SFX en t=0.375s)
                state.enemy.anim_time = 0.0;
            } else {
                state.enemy.anim_id = 0; // In_Idle terminado: se queda en Idle
                state.enemy.anim_time = 0.0;
            }
        }
        return;
    }

    if state.enemy.anim_id == 0 {
        if state.veggies.onion_passive {
            state.veggies.onion_happy_timer += dt;
            if state.veggies.onion_happy_timer >= 6.0 {
                state.veggies.onion_passive = false;
                state.enemy.anim_id = 7; // ONION_BASHFUL (SFX en t=0.375s)
                state.enemy.anim_time = 0.0;
            }
        }
        return;
    }

    if state.enemy.anim_id == 6 {
        if state.enemy.anim_time >= 1.25 {
            start_cry_cycle(state);
        }
        return;
    }

    if state.enemy.anim_id == 2 {
        if state.enemy.anim_time >= 0.875 {
            state.veggies.onion_cry_target = 38;
            start_cry_cycle(state);
        }
        return;
    }

    let pat = (state.veggies.onion_pattern_idx as usize) % 7;
    step_tear_side(
        &mut state.enemy_bullets,
        &mut state.rng,
        pat,
        -1.0,
        &mut state.enemy_fire_timer,
        &mut state.veggies.onion_left_idx,
        &mut state.veggies.onion_left_pink,
        dt,
    );
    step_tear_side(
        &mut state.enemy_bullets,
        &mut state.rng,
        pat,
        1.0,
        &mut state.veggies.onion_right_timer,
        &mut state.veggies.onion_right_idx,
        &mut state.veggies.onion_right_pink,
        dt,
    );

    let cry_dur = (state.veggies.onion_cry_target.max(1) as f32) * (1.0 / 6.0);
    if state.enemy.anim_time >= cry_dur {
        state.enemy.anim_id = 2;
        state.enemy.anim_time = 0.0;
    }
}

pub fn spawn_radish(state: &mut GameState) {
    let on_left = state.x <= state.enemy.x;
    state.veggies.radish = Radish {
        active: true,
        dead: false,
        anim_id: 0,
        facing: if on_left { -1 } else { 1 },
        x: if on_left { -333.0 } else { 304.0 },
        y: -186.0,
        vx: 0.0,
        hp: 230.0,
        max_hp: 230.0,
        timer: 2.917,
        anim_time: 0.0,
        hit_flash: 0.0,
        rot: 0.0,
    };
}

pub fn update_radish(state: &mut GameState, dt: f32) {
    if !state.veggies.radish.active {
        return;
    }
    let prev_t = state.veggies.radish.anim_time;
    state.veggies.radish.anim_time += dt;
    let new_t = state.veggies.radish.anim_time;
    if state.veggies.radish.hit_flash > 0.0 {
        state.veggies.radish.hit_flash = (state.veggies.radish.hit_flash - dt).max(0.0);
    }

    if state.veggies.radish.dead {
        let rx = state.veggies.radish.x;
        let ry = state.veggies.radish.y;
        // anim_level_veggies_radish_death.anim: CreateEffect@0s, RaddishVoiceDeathSFX@0.25s,
        // CreateEffect@0.7917s, RaddishDeathSFX@1.9167s, CreatePieces@2.0s, Destroy@2.583s
        if prev_t == 0.0 || (prev_t < 0.791667 && new_t >= 0.791667) {
            crate::vfx::spawn_vfx(state, VFX_RADISH_POOF, 0, rx, ry, 0.0, 0.0, 0.0, 0.0, 1);
        }
        if !state.level_won && prev_t < 0.25 && new_t >= 0.25 {
            state.sfx_flags |= SFX_RADISH_VOICE_DIE;
        }
        if !state.level_won && prev_t < 1.917 && new_t >= 1.917 {
            state.sfx_flags |= SFX_RADISH_DIE;
        }
        if prev_t < 2.0 && new_t >= 2.0 {
            crate::vfx::spawn_radish_pieces(state, rx, ry);
        }
        if new_t >= 2.583 {
            state.veggies.radish.active = false;
        }
        return;
    }

    let r = &mut state.veggies.radish;
    // anim_level_veggies_radish_intro.anim: evento RaddishLoopStartSFX @ 1.6667s
    if r.anim_id == 0 && prev_t < 1.6666666 && new_t >= 1.6666666 {
        state.sfx_flags |= SFX_RADISH_START;
    }
    if r.timer > 0.0 {
        r.timer -= dt;
        if r.anim_id == 0 && r.timer <= 1.0 {
            r.anim_id = 1;
            r.anim_time = 0.0;
        }
        if r.timer > 0.0 {
            return;
        }
    }

    // GroundHomingMovement.cs: inclina radishRot.z gradualmente (±0.01/frame = ±0.6/s) hasta ±pi/60
    const MAX_RADISH_ROT: f32 = core::f32::consts::PI / 60.0;
    if state.x > r.x {
        r.vx += 850.0 * dt;
        r.rot = (r.rot + 0.60 * dt).min(MAX_RADISH_ROT);
    } else {
        r.vx -= 850.0 * dt;
        r.rot = (r.rot - 0.60 * dt).max(-MAX_RADISH_ROT);
    }
    r.vx = r.vx.clamp(-750.0, 750.0);
    r.x += r.vx * dt;
    if r.x < -ARENA_BOUND_X {
        r.x = -ARENA_BOUND_X;
        r.vx *= -0.5;
    } else if r.x > ARENA_BOUND_X {
        r.x = ARENA_BOUND_X;
        r.vx *= -0.5;
    }
}
