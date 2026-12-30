pub mod carrot;
pub mod carrot_minis;
pub mod onion;
pub mod potato;

use crate::math::sqrtf;
use crate::rng::next_rand;
use crate::types::*;

#[allow(clippy::too_many_arguments)]
pub fn spawn_enemy_bullet(
    bullets: &mut [EnemyBullet; MAX_ENEMY_BULLETS],
    kind: u8,
    parryable: bool,
    hp: f32,
    x: f32,
    y: f32,
    vx: f32,
    vy: f32,
) -> Option<&mut EnemyBullet> {
    for eb in bullets.iter_mut() {
        if !eb.active {
            eb.active = true;
            eb.parryable = parryable;
            eb.hp = hp;
            eb.x = x;
            eb.y = y;
            eb.vx = vx;
            eb.vy = vy;
            eb.anim_time = 0.0;
            eb.death_delay = 0.0;
            eb.kind = kind;
            eb.scale_pct = 0;
            return Some(eb);
        }
    }
    None
}

fn enter_carrot_phase(state: &mut GameState) {
    // Veggies_Carrot.prefab: root (0, -181), CircleCollider2D offset (-9.31, 388.69), r = 70
    state.sfx_flags |= SFX_CARROT_RISE;
    state.enemy.phase = 2;
    state.veggies.held = 0;
    state.enemy.x = -9.31;
    state.enemy.y = 207.69;
    state.enemy.half_w = 70.0;
    state.enemy.half_h = 70.0;
    // LevelProperties.Veggies.Carrot.hp: Easy 450 | Normal 475 | Hard 475
    let carrot_hp = carrot::props(state.difficulty).hp;
    state.enemy.hp = carrot_hp;
    state.enemy.max_hp = carrot_hp;
    state.enemy.hit_flash = 0.0;
    state.enemy.anim_id = 4; // CARROT_INTRO (OnInAnimComplete@0.958s)
    state.enemy.anim_time = 0.0;
    state.enemy.shot_fired = false;
    state.enemy.burst_index = 0;
    state.enemy.beam_vx = 0.0;
    state.enemy.beam_vy = 0.0;
    state.enemy_fire_timer = 0.0;
    state.enemy_shot_count = 0;
    state.veggies.carrot_spark_timer = 0.0;
    state.veggies.carrot_beam_timer = 0.0;
    state.veggies.carrot_beam_state = 0;
    state.veggies.carrot_bg_count = 0;
    state.veggies.carrot_bg_target = 0;
    state.veggies.carrot_homing_right = false;
}

fn rand01(rng: &mut u32) -> f32 {
    (next_rand(rng) & 0xFFFF) as f32 / 65535.0
}

fn rand_pm1(rng: &mut u32) -> f32 {
    rand01(rng) * 2.0 - 1.0
}

fn step_boss_death_explosions(state: &mut GameState, dt: f32) {
    let max_bursts = match state.enemy.phase {
        0 => 12i32, // anim_level_veggies_potato_death dura 3.5417s (1 explosion cada 0.3s)
        1 => 7i32,  // VeggiesLevelOnion.die_cr: StartExplosions ... 2s ... StopExplosions
        _ => 9i32,  // KO de la zanahoria
    };
    if state.enemy.burst_index >= max_bursts {
        return;
    }
    state.enemy_fire_timer -= dt;
    if state.enemy_fire_timer <= 0.0 {
        state.enemy_fire_timer += 0.30;
        state.enemy.burst_index += 1;
        // LevelBossDeathExploder.GetRandomPoint(): raiz + offset + direccion_normalizada *
        // radius * Random.value * 2. Valores de offset/radius de cada prefab.
        let (cx, cy, radius) = match state.enemy.phase {
            0 => (245.0 + 178.67, -90.0 + 72.29, 278.7), // Veggies_Potato.prefab
            1 => (0.0, -115.0, 200.0),                   // Veggies_Onion.prefab
            _ => (0.0, -181.0 + 313.6, 166.22),          // Veggies_Carrot.prefab
        };
        let ux = rand_pm1(&mut state.rng);
        let uy = rand_pm1(&mut state.rng);
        let len = sqrtf(ux * ux + uy * uy).max(0.0001);
        let mag = radius * rand01(&mut state.rng) * 2.0;
        let ox = ux / len * mag;
        let oy = uy / len * mag;
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, cx + ox, cy + oy, 0.0, 0.0, 0.0, 0.0, 1);
        // LevelBossDeathExploder.go_cr: por cada explosion sacude la camara y hace
        // HitFlash al jefe; el sonido suena UNA sola vez (StartExplosion -> sfx_level_knockout_boom_01).
        crate::vfx::trigger_shake(state, 10.0, 0.40);
        crate::levels::hit_flash::hit(&mut state.enemy);
        if state.enemy.burst_index == 1 {
            state.sfx_flags |= SFX_BOSS_EXPLO;
        }
    }
}

// VeggiesLevel.OnionHappyLeave(): happyTimer_cr llega a happyTime con noSecret=true. El
// timeline suma la vida de la Cebolla en ese instante, antes de que empiece Happy_Exit.
pub fn onion_happy_left(state: &GameState) -> bool {
    state.enemy.phase == 1 && (state.enemy.anim_id == 7 || state.veggies.onion_happy_timer >= onion::HAPPY_TIME)
}

// VeggiesLevel.Start(): timeline.health = potato.hp + (onion.hp si no es Easy) + carrot.hp
// (Easy 450 + 450 = 900 | Normal 360 + 400 + 475 = 1235 | Hard 400 + 425 + 475 = 1300).
pub fn death_progress(state: &GameState) -> f32 {
    let d = state.difficulty.min(DIFF_HARD);
    let potato_hp = potato::props(d).hp;
    let onion_hp = if d == DIFF_EASY { 0.0 } else { onion::props(d).hp };
    let carrot_hp = carrot::props(d).hp;
    let total = potato_hp + onion_hp + carrot_hp;
    let dmg_dealt = match state.enemy.phase {
        0 => potato_hp - state.enemy.hp,
        1 if onion_happy_left(state) => potato_hp + onion_hp,
        1 => potato_hp + (onion_hp - state.enemy.hp),
        _ => potato_hp + onion_hp + (carrot_hp - state.enemy.hp),
    };
    (dmg_dealt / total).clamp(0.0, 1.0)
}

pub fn update_ai(state: &mut GameState, dt: f32) {
    if !state.enemy.alive {
        return;
    }

    if state.veggies.radish.active && state.veggies.radish.dead {
        onion::update_radish(state, dt);
    }

    // Una super apaga el Animator (`anim_time`); las corrutinas siguen con `dt`.
    let anim_dt = if crate::levels::hit_pause::step(&mut state.veggies.held) { 0.0 } else { dt };

    if state.level_won && state.enemy.phase == 2 && state.enemy.anim_id == 5 {
        step_boss_death_explosions(state, dt);
        carrot::update_after_ko(state, dt);
        state.enemy.anim_time += anim_dt;
        // anim_level_veggies_carrot_death.anim (LoopTime=1, sin salida): 35 frames @24fps en bucle
        if state.enemy.anim_time >= 35.0 / 24.0 {
            state.enemy.anim_time -= 35.0 / 24.0;
        }
        return;
    }

    if state.hp <= 0 || state.level_won {
        return;
    }

    let prev_t = state.enemy.anim_time;
    state.enemy.anim_time += anim_dt;

    if state.veggies.carrot_spark_timer > 0.0 {
        state.veggies.carrot_spark_timer = (state.veggies.carrot_spark_timer - dt).max(0.0);
    }

    if state.veggies.radish.active && !state.veggies.radish.dead {
        onion::update_radish(state, dt);
    }

    if state.enemy.anim_id == 4 {
        if state.enemy.phase == 0 && prev_t == 0.0 {
            state.sfx_flags |= SFX_POTATO_GROUND;
        }
        // VeggiesLevelOnion.cs: happyTimer_cr arranca desde Start() incluyendo el intro
        if state.enemy.phase == 1 && state.veggies.onion_passive {
            state.veggies.onion_happy_timer += dt;
        }
        // VeggiesLevelCarrot.cs: OnInAnimComplete se dispara a 0.9583s (habilita collider y
        // arranca rings_cr/carrot_cr mientras el clip termina visualmente en 1.9583s).
        if state.enemy.phase == 2 {
            if prev_t < 0.9583333 && state.enemy.anim_time >= 0.9583333 {
                carrot::start_fight(state);
            } else if prev_t >= 0.9583333 {
                carrot::update(state, dt, anim_dt);
            }
        }
        let intro_dur = match state.enemy.phase {
            0 => 0.875,     // anim_level_veggies_potato_in: 1.3333s total (0.875 + Idle 0.458)
            1 => 2.7916667, // anim_level_veggies_onion_in: sprite nulo hasta 0.9167s y luego
            // 24 sprites hasta 2.7917s (la cebolla se sacude la tierra de la nariz)
            _ => 1.9583333, // anim_level_veggies_carrot_in: nulo hasta 0.9167s, luego 25 sprites
                            // a 24fps; el 1er estiron falla y sale al 2do
        };
        if state.enemy.anim_time >= intro_dur {
            // La cebolla entra en In_Idle (1.5833s): el SadStart/HappyExit solo se aplican al
            // terminar ese clip (transiciones con HasExitTime=1 en el AnimatorController).
            state.enemy.anim_id = if state.enemy.phase == 1 { 3 } else { 0 };
            // In -> In_Idle de la cebolla es por exit time: el Animator arrastra el sobrante del
            // frame al siguiente estado (Steam 215912: rise -> bashful SFX = 475 frames exactos).
            state.enemy.anim_time = if state.enemy.phase == 1 { state.enemy.anim_time - intro_dur } else { 0.0 };
            if state.enemy.phase == 0 {
                // Resto de anim_level_veggies_potato_in.anim (1.333 - 0.875 = 0.458s)
                state.enemy_fire_timer = 0.458;
            } else if state.enemy.phase == 1 {
                state.veggies.onion_cry_target = 8;
            }
        }
        return;
    }

    if state.enemy.anim_id == 7 && state.enemy.phase == 1 {
        // anim_level_veggies_onion_bashful_exit.anim: evento OnionVoiceExisBashfulSFX @ 0.375s
        if prev_t < 0.375 && state.enemy.anim_time >= 0.375 {
            state.sfx_flags |= SFX_ONION_BASHFUL;
        }
        if state.enemy.anim_time >= 3.708 {
            onion::spawn_radish(state);
            enter_carrot_phase(state);
        }
        return;
    }

    if state.enemy.anim_id == 5 {
        step_boss_death_explosions(state, dt);
        // Papa: Sad_Die (3.542) + 1.0s = 4.542s | Cebolla: Sad_Die (2.583) + Die_Dirt (0.833) = 3.417s
        if state.enemy.phase == 0 && state.enemy.anim_time >= 4.542 && state.difficulty == DIFF_EASY {
            // En Simple el Root Pack no tiene cebolla: de la papa pasa directo a la zanahoria.
            enter_carrot_phase(state);
        } else if state.enemy.phase == 0 && state.enemy.anim_time >= 4.542 {
            state.sfx_flags |= SFX_ONION_RISE;
            state.enemy.phase = 1;
            state.veggies.held = 0;
            state.enemy.x = 0.0;
            state.enemy.y = -115.0;
            state.enemy.half_w = 220.0;
            state.enemy.half_h = 220.0;
            // LevelProperties.Veggies.Onion.hp: Normal 400 | Hard 425
            let onion_hp = onion::props(state.difficulty).hp;
            state.enemy.hp = onion_hp;
            state.enemy.max_hp = onion_hp;
            state.enemy.hit_flash = 0.0;
            state.enemy.anim_id = 4;
            state.enemy.anim_time = 0.0;
            state.enemy.shot_fired = false;
            state.enemy.burst_index = 0;
            state.enemy.beam_vx = 0.0;
            state.enemy.beam_vy = 0.0;
            state.enemy_fire_timer = 0.0;
            state.enemy_shot_count = 0;
            state.veggies.onion_passive = true;
            state.veggies.onion_happy_timer = 0.0;
            state.veggies.onion_cry_target = 8;
        } else if state.enemy.phase == 1 && state.enemy.anim_time >= 3.417 {
            enter_carrot_phase(state);
        }
        return;
    }

    match state.enemy.phase {
        0 => potato::update(state, dt, anim_dt),
        1 => onion::update(state, dt),
        _ => carrot::update(state, dt, anim_dt),
    }
}
