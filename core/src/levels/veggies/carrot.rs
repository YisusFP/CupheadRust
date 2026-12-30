use crate::levels::veggies::spawn_enemy_bullet;
use crate::math::sqrtf;
use crate::rng::next_rand;
use crate::types::*;

const EYE_X: f32 = -9.0;
const EYE_Y: f32 = 280.3;

// LevelProperties.Veggies.Carrot por Level.Mode (Veggies.GetMode):
// Easy:   Carrot(450, 0f,   MinMax(6f, 7f),   2, 2f,   700f, 1f, 200f, 2.2f, 4, 1.5f, (0,0), 550f, MinMax(3f, 5f))
// Normal: Carrot(475, 0f,   MinMax(6.8f, 8f), 3, 1.5f, 800f, 1f, 250f, 2.3f, 4, 1.2f, (0,0), 550f, MinMax(4f, 6f))
// Hard:   Carrot(475, 1.5f, MinMax(5f, 6f),   2, 1.5f, 850f, 1f, 260f, 2.3f, 4, 0.8f, (0,0), 550f, MinMax(5f, 7f))
pub struct CarrotProps {
    pub hp: f32,
    pub start_idle_time: f32,
    idle_min: f32,
    idle_max: f32,
    pub bullet_count: i32,
    pub bullet_delay: f32,
    pub bullet_speed: f32,
    pub homing_speed: f32,
    pub homing_rotation: f32,
    pub homing_hp: f32,
    pub homing_delay: f32,
    pub homing_bg_speed: f32,
    // homingNumOfCarrots.RandomInt() = Random.Range((int)min, (int)max): max exclusivo
    carrots_min: i32,
    carrots_max: i32,
}

const EASY: CarrotProps = CarrotProps {
    hp: 450.0,
    start_idle_time: 0.0,
    idle_min: 6.0,
    idle_max: 7.0,
    bullet_count: 2,
    bullet_delay: 2.0,
    bullet_speed: 700.0,
    homing_speed: 200.0,
    homing_rotation: 2.2,
    homing_hp: 4.0,
    homing_delay: 1.5,
    homing_bg_speed: 550.0,
    carrots_min: 3,
    carrots_max: 5,
};
const NORMAL: CarrotProps = CarrotProps {
    hp: 475.0,
    start_idle_time: 0.0,
    idle_min: 6.8,
    idle_max: 8.0,
    bullet_count: 3,
    bullet_delay: 1.5,
    bullet_speed: 800.0,
    homing_speed: 250.0,
    homing_rotation: 2.3,
    homing_hp: 4.0,
    homing_delay: 1.2,
    homing_bg_speed: 550.0,
    carrots_min: 4,
    carrots_max: 6,
};
const HARD: CarrotProps = CarrotProps {
    hp: 475.0,
    start_idle_time: 1.5,
    idle_min: 5.0,
    idle_max: 6.0,
    bullet_count: 2,
    bullet_delay: 1.5,
    bullet_speed: 850.0,
    homing_speed: 260.0,
    homing_rotation: 2.3,
    homing_hp: 4.0,
    homing_delay: 0.8,
    homing_bg_speed: 550.0,
    carrots_min: 5,
    carrots_max: 7,
};

pub fn props(difficulty: u8) -> &'static CarrotProps {
    match difficulty {
        DIFF_EASY => &EASY,
        DIFF_HARD => &HARD,
        _ => &NORMAL,
    }
}

// rings_cr(): 5 anillos por grupo separados por 0.1s
const RINGS_PER_GROUP: i32 = 5;
const RING_GAP: f32 = 0.10;

/// `WaitForSeconds(0.1f)` son 6 cuadros justos: con el Delta real de Unity unas veces entran en 6 y otras en 7 (Steam, 15
/// peleas: mitad y mitad, 421 cuadros de media por ataque). Aqui el reloj es exacto, asi que se alternan.
fn ring_gap(shots: i32, dt: f32) -> f32 {
    RING_GAP + (shots & 1) as f32 * 0.5 * dt
}
// anim_level_veggies_carrot_idle.anim (LoopTime=1): 22 frames @ 24fps
const IDLE_LEN: f32 = 22.0 / 24.0;
// anim_level_veggies_carrot_attack_start.anim: 10 frames @ 24fps
const ATTACK_START_LEN: f32 = 10.0 / 24.0;
// anim_level_veggies_carrot_attack_end.anim: 9 frames @ 24fps (Attack_End -> Idle por exit time)
pub const ATTACK_END_LEN: f32 = 9.0 / 24.0;

// carrot_cr(): mindmeld_start + startIdleTime + homingNumOfCarrots.RandomInt() zanahorias de fondo
fn reset_bg_wave(state: &mut GameState) {
    let p = props(state.difficulty);
    let span = (p.carrots_max - p.carrots_min) as u32;
    state.veggies.carrot_bg_target = p.carrots_min + (next_rand(&mut state.rng) % span) as i32;
    state.veggies.carrot_bg_count = 0;
    state.enemy_fire_timer = p.start_idle_time;
    state.sfx_flags |= SFX_CARROT_MIND;
}

// idleRange.RandomFloat(): Normal 6.8 + Random(0, 1.2s)
fn next_beam_delay(state: &mut GameState) -> f32 {
    let p = props(state.difficulty);
    let steps = ((p.idle_max - p.idle_min) * 1000.0 + 0.5) as u32 + 1;
    p.idle_min + (next_rand(&mut state.rng) % steps) as f32 * 0.001
}

// rings_cr(): StartCoroutine(carrot_cr()) + WaitForSeconds(idleRange) en paralelo, tanto en
// OnInAnimComplete como justo despues de cada Trigger("AttackEnd").
fn start_cycle(state: &mut GameState) {
    state.veggies.carrot_beam_state = 0;
    state.veggies.carrot_beam_timer = next_beam_delay(state);
    state.enemy_shot_count = 0;
    reset_bg_wave(state);
}

pub fn start_fight(state: &mut GameState) {
    start_cycle(state);
}

fn spawn_bg_carrot(state: &mut GameState, side: f32) {
    let rx = 150.0 + (next_rand(&mut state.rng) % 451) as f32;
    for bg in &mut state.veggies.bg_carrots {
        if !bg.active {
            bg.active = true;
            bg.x = side * rx;
            bg.y = -360.0;
            break;
        }
    }
}

// VeggiesLevelCarrotBgCarrot.float_cr: sube a homingBgSpeed y al pasar y > 720 llama a ShootHoming().
// Su corrutina no depende de la Zanahoria: sigue viva despues del KO.
fn move_bg_carrots(state: &mut GameState, dt: f32) {
    const HOMING_X: [f32; 4] = [300.0, 400.0, 500.0, 600.0];
    let p = props(state.difficulty);
    for i in 0..MAX_BG_CARROTS {
        if !state.veggies.bg_carrots[i].active {
            continue;
        }
        state.veggies.bg_carrots[i].y += p.homing_bg_speed * dt;
        if state.veggies.bg_carrots[i].y > 720.0 {
            state.veggies.bg_carrots[i].active = false;
            // VeggiesLevelCarrot.GetHomingRoot(): alterna izquierda/derecha en cada lanzamiento
            // de forma persistente entre tandas (empieza a la izquierda).
            let side = if state.veggies.carrot_homing_right { 1.0 } else { -1.0 };
            state.veggies.carrot_homing_right = !state.veggies.carrot_homing_right;
            let rx = HOMING_X[(next_rand(&mut state.rng) % 4) as usize];
            let hp = p.homing_hp;
            if let Some(eb) =
                spawn_enemy_bullet(&mut state.enemy_bullets, 2, false, hp, side * rx, 611.0, 0.0, -p.homing_speed)
            {
                // VeggiesLevelCarrotHomingProjectile.Init: localScale +/-10%, once per spawn.
                eb.scale_pct = (next_rand(&mut state.vfx_rng) % 21) as i8 - 10;
            }
        }
    }
}

fn update_bg_carrots(state: &mut GameState, dt: f32) {
    if state.veggies.carrot_bg_count < state.veggies.carrot_bg_target {
        state.enemy_fire_timer -= dt;
        if state.enemy_fire_timer <= 0.0 {
            let side = if state.veggies.carrot_bg_count % 2 == 0 { -1.0 } else { 1.0 };
            spawn_bg_carrot(state, side);
            state.veggies.carrot_bg_count += 1;
            state.enemy_fire_timer = props(state.difficulty).homing_delay;
        }
    }
    move_bg_carrots(state, dt);
}

// Tras el KO (die_cr -> StopAllCoroutines) ya no nacen zanahorias de fondo, pero las que estaban
// subiendo siguen y lanzan mini-zanahorias (Steam 203456/215735/215912: aparecen mini-zanahorias
// nuevas despues de level_veggies_carrot_die). LevelEnd.win_cr llama OnLevelEnd() a los proyectiles.
pub fn update_after_ko(state: &mut GameState, dt: f32) {
    move_bg_carrots(state, dt);
    crate::levels::veggies::carrot_minis::level_end_projectiles(state, dt);
}

pub fn update(state: &mut GameState, dt: f32, anim_dt: f32) {
    update_bg_carrots(state, dt);

    // Attack_End -> Idle por exit time (el ciclo siguiente ya empezo en paralelo)
    if state.enemy.anim_id == 6 && state.enemy.anim_time >= ATTACK_END_LEN {
        state.enemy.anim_id = 0;
        state.enemy.anim_time -= ATTACK_END_LEN;
    }

    // Attack_Start es un clip: se para con el Animator.
    state.veggies.carrot_beam_timer -= if state.veggies.carrot_beam_state == 1 { anim_dt } else { dt };
    if state.veggies.carrot_beam_timer > 0.0 {
        return;
    }

    let p = props(state.difficulty);
    let half_delay = p.bullet_delay * 0.5;
    match state.veggies.carrot_beam_state {
        0 => {
            // AnyState -> Attack_Start tiene HasExitTime=1 @1.0: el trigger AttackStart solo entra
            // al final de una vuelta de Idle (Steam: los 6 primeros anillos medidos caen a +-1 frame
            // del final de vuelta de Idle + 0.4167 + bulletDelay).
            let loops_now = (state.enemy.anim_time / IDLE_LEN) as i32;
            let loops_prev = ((state.enemy.anim_time - anim_dt).max(0.0) / IDLE_LEN) as i32;
            if state.enemy.anim_id != 0 || loops_now == loops_prev {
                state.veggies.carrot_beam_timer = 0.0;
                return;
            }
            let carry = state.enemy.anim_time - loops_now as f32 * IDLE_LEN;
            state.enemy.anim_id = 3; // CARROT_ATTACK_START
            state.enemy.anim_time = carry;
            state.veggies.carrot_beam_state = 1;
            state.veggies.carrot_beam_timer = ATTACK_START_LEN - carry;
            state.enemy_shot_count = 0;
        }
        1 => {
            // WaitForAnimationToEnd("Attack_Start") -> Attack_Idle; WaitForSeconds(bulletDelay * 0.5)
            state.enemy.anim_id = 1; // CARROT_SHOOT (Attack_Idle)
            state.enemy.anim_time = 0.0;
            state.veggies.carrot_beam_state = 2;
            state.veggies.carrot_beam_timer = half_delay;
        }
        2 => {
            // ringEffectPrefab.Create + WaitForSeconds(bulletDelay * 0.5)
            // anim_level_veggies_carrot_hypno_effect_a: OnEffectComplete @0.7083s
            state.veggies.carrot_spark_timer = 17.0 / 24.0;
            state.veggies.carrot_beam_state = 3;
            state.veggies.carrot_beam_timer = half_delay;
        }
        3 => {
            // straightRoot.LookAt2D(PlayerManager.GetNext().center) al empezar cada grupo
            let (player_cy, _, _) = player_hurtbox(state.y, state.grounded, state.ducking, state.dash_timer > 0.0);
            let dx = state.x - EYE_X;
            let dy = player_cy - EYE_Y;
            let dist = sqrtf(dx * dx + dy * dy).max(1.0);
            state.enemy.beam_vx = (dx / dist) * p.bullet_speed;
            state.enemy.beam_vy = (dy / dist) * p.bullet_speed;
            state.veggies.carrot_beam_state = 4;
            state.veggies.carrot_beam_timer = 0.0;
            fire_ring(state, dt, half_delay, p.bullet_count * RINGS_PER_GROUP);
        }
        _ => {
            fire_ring(state, dt, half_delay, p.bullet_count * RINGS_PER_GROUP);
        }
    }
}

fn fire_ring(state: &mut GameState, dt: f32, half_delay: f32, total: i32) {
    if state.enemy_shot_count >= total {
        // 0.1s tras el ultimo anillo: Trigger("AttackEnd") y rings_cr vuelve al inicio del while
        // sin esperar el clip (Steam: ultimo beam -> mindmeld_start = 6-7 frames en los 7 ciclos).
        state.enemy.anim_id = 6; // CARROT_ATTACK_END (0.375s, luego Idle)
        state.enemy.anim_time = 0.0;
        start_cycle(state);
        return;
    }

    state.sfx_flags |= SFX_CARROT_BEAM;
    state.enemy_shot_count += 1;
    spawn_enemy_bullet(&mut state.enemy_bullets, 3, false, 0.0, EYE_X, EYE_Y, state.enemy.beam_vx, state.enemy.beam_vy);

    if state.enemy_shot_count % RINGS_PER_GROUP == 0 && state.enemy_shot_count < total {
        // 0.10s tras el 5.o anillo + bulletDelay * 0.5 hasta el ringEffect del grupo siguiente
        state.veggies.carrot_beam_state = 2;
        state.veggies.carrot_beam_timer = ring_gap(state.enemy_shot_count, dt) + half_delay;
    } else {
        state.veggies.carrot_beam_timer = ring_gap(state.enemy_shot_count, dt);
    }
}
