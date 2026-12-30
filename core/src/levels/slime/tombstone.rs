//! SlimeLevelTombstone.cs — lapida que aplasta al slime grande y luego barre la arena.
//!
//! Secuencia del AnimatorController original (tools/dump_animator.py):
//! `Fall --Continue--> Land --MoveLeft/Right--> Move_*_Start -> Move_*`;
//! en el borde `Move_* --MoveX--> Turn_*_To_* -> Move_*`;
//! `Move_* --StartSmash--> Smash_Start -> Smash_Pre_Hold --Continue--> Smash`
//! y en ese mismo instante `StartMove()` pide la siguiente pasada mientras el
//! clip del golpe sigue reproduciendose (eventos de daño incluidos).
use super::*;

const START_Y: f32 = 550.0; // private const float startY
const ON_GROUND_Y: f32 = -80.0; // private const float onGroundY
const MAX_X: f32 = 500.0; // private const float maxX
const FALL_TIME: f32 = 0.2; // private const float fallTime
const CRUSH_Y: f32 = 70.0; // private const float crushSlimeY
const MOVE_START_LEN: f32 = 0.125; // Move_*_Start
const TURN_LEN: f32 = 0.29166666; // Turn_Left_To_Right / Turn_Right_To_Left
const DUST_START_LEN: f32 = 0.25; // Dust_Start
const DUST_START_END_LEN: f32 = 0.29166666; // Dust_Start_End
const DUST_END_LEN: f32 = 0.20833334;
const DUST_TURN_AT: f32 = 0.25; // evento DustDirection de Dust_Start_End (en Dust_Start es @0)
const TAUNT_AT: f32 = 0.083333336; // evento TombstoneTauntsAudio de Dust_Start
const SMASH_CLIP_LEN: f32 = 0.75;
const LAND_LEN: f32 = 1.9166665; // anim_level_slime_tombstone_land.anim (Land -> Move_*_Start con exitTime)
// WaitForAnimationToStart(Smash_Pre_Hold) + WaitForSeconds(anticipationHold) + Continue: Steam 32 cuadros
// quieta entre el centrado y el primer cuadro del clip Smash (122534: 3058-3089 y 3330-3361).
const SMASH_LAG: f32 = 3.0 / 60.0;

fn set_anim(s: &mut SlimeState, id: u8) {
    if s.anim != id {
        s.anim = id;
        s.anim_time = 0.0;
    }
}

fn ease_in_out_sine(t: f32) -> f32 {
    // EaseUtils.Ease(EaseType.easeInOutSine, ...)
    -(crate::math::cosf(core::f32::consts::PI * t.clamp(0.0, 1.0)) - 1.0) * 0.5
}

pub fn start_intro(state: &mut GameState, s: &mut SlimeState) {
    s.mode = MODE_TOMB;
    s.held = 0; // otro objeto
    s.sub = TOMB_FALL;
    s.tomb_y = START_Y;
    s.timer = 0.0;
    s.anim_time = 0.0;
    s.in_air = false;
    s.tomb_landed = false;
    s.tomb_damage = false;
    s.body_exploded = false;
    s.want_smash = false;
    s.tomb_turning = false;
    s.tomb_first_move = true;
    s.tomb_smash_timer = 0.0;
    s.wants_transform = false;
    s.tomb_dust = 0;
    s.fx_dust_t = 0.0;
    s.dust_dir = 0;
    s.land_puff_t = 0.0;
    // Random.Range(0, attackOffsetString.Length) en Unity; el port usa el numero de offsets (6 en Regular).
    let n_offsets = mode_props(state).tomb.offsets.len() as i32;
    s.tomb_offset_idx = rand_int(&mut state.rng, 0, n_offsets) as u8;
    // Fall (estado por defecto, sin clip): slime_tomb_fall_0001 durante la caida (Steam av 122534 f2790-2796).
    set_anim(s, A_TOMB_FALL);
    s.sfx_flags |= SLIME_SFX_TOMB_DROP;
}

pub fn update(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.anim_time += dt;
    s.timer += dt;

    // Ventana del clip de golpe: sigue corriendo aunque la lapida ya se desplace.
    if s.tomb_smash_timer > 0.0 {
        s.tomb_smash_timer += dt;
        let st = s.tomb_smash_timer;
        // eventos: EnableDamageDealer @0.1667, DisableDamageDealer @0.4583
        s.tomb_damage = (0.16666667..0.45833334).contains(&st);
        if st >= 0.2083333 && s.fx_slam_t == 0.0 {
            // OnSmash: Shake(30, 0.7) + dust delantero/trasero
            s.fx_slam_t = 0.0001;
            crate::vfx::trigger_shake(state, 30.0, 0.7);
        }
        if st >= SMASH_CLIP_LEN {
            s.tomb_smash_timer = 0.0;
            s.tomb_damage = false;
        }
    }

    match s.sub {
        TOMB_FALL => update_fall(state, s),
        TOMB_MOVE => update_move(state, s, dt),
        TOMB_CENTER => update_center(state, s, dt),
        TOMB_SMASH => update_smash(state, s),
        _ => {}
    }
}

fn update_fall(state: &mut GameState, s: &mut SlimeState) {
    // TweenPositionY(550, -80, 0.2, linear)
    let t = (s.timer / FALL_TIME).min(1.0);
    s.tomb_y = START_Y + (ON_GROUND_Y - START_Y) * t;
    if !s.body_exploded && s.tomb_y <= CRUSH_Y {
        // crush_slime_cr: bigSlime.Explode() + Shake(20, 0.7)
        s.body_exploded = true;
        s.fx_explode_t = 0.0001;
        s.sfx_flags |= SLIME_SFX_EXPLODE;
        crate::vfx::trigger_shake(state, 20.0, 0.7);
    }
    if s.timer >= FALL_TIME {
        // Continue -> Land; dustPrefab.Create(position); StartMove()
        s.tomb_y = ON_GROUND_Y;
        s.tomb_landed = true;
        set_anim(s, A_TOMB_LAND); // Continue -> Land: el clip empieza al tocar el suelo
        s.land_puff_t = 0.0001;
        // move_cr espera a que empiece Move_*: el clip Land (exitTime) y Move_*_Start se ven completos.
        start_move(state, s, LAND_LEN + MOVE_START_LEN);
    }
}

fn pass_end_x(s: &SlimeState) -> f32 {
    if s.tomb_dir > 0 { MAX_X } else { -MAX_X }
}

fn set_pass(state: &GameState, s: &mut SlimeState) {
    s.tomb_from_x = state.enemy.x;
    s.tomb_move_t = 0.0;
    let end_x = pass_end_x(s);
    let move_speed = mode_props(state).tomb.move_speed; // properties.tombstone.moveSpeed (950 / 1050)
    s.tomb_move_time = ((end_x - s.tomb_from_x).abs() / move_speed).max(0.0001);
}

fn start_dust(s: &mut SlimeState) {
    // move_cr: justStarted ? "Dust_Start" : "Dust_Start_End" (la pasada del golpe siempre usa el segundo)
    let just_started = s.tomb_first_move && s.sub != TOMB_CENTER;
    s.tomb_dust = if just_started { 1 } else { 4 };
    s.fx_dust_t = 0.0001; // 0 es "parado": con 0 el polvo se quedaba en su primer cuadro
    if just_started {
        s.dust_dir = s.tomb_dir;
    }
    s.tomb_first_move = false;
}

/// StartMove(). `hold`: segundos hasta que el Animator entra en Move_* (move_cr no mueve antes).
pub fn start_move(state: &mut GameState, s: &mut SlimeState, hold: f32) {
    s.sub = TOMB_MOVE;
    s.timer = 0.0;
    s.tomb_damage = false;
    s.want_smash = false;
    s.tomb_first_move = true; // justStarted es local de move_cr: vuelve a true despues de cada golpe
    s.tomb_dir = if rand_bool(&mut state.rng) { -1 } else { 1 };
    let tomb = &mode_props(state).tomb;
    s.tomb_offset_idx = (s.tomb_offset_idx + 1) % tomb.offsets.len() as u8;
    #[cfg(test)]
    {
        // Golden Master: RandomBool() y el offsetIndex inicial (Random.Range) de Steam.
        if let Some(d) = super::sync::forced_tomb_dir(hold * 60.0) {
            s.tomb_dir = d;
        }
        if let Some(o) = super::sync::forced_tomb_offset() {
            let n = tomb.offsets.len();
            let cur = s.tomb_offset_idx as usize;
            let order = (0..n).map(|k| (cur + k) % n);
            if let Some(k) = order.min_by(|&a, &b| (tomb.offsets[a] - o).abs().total_cmp(&(tomb.offsets[b] - o).abs()))
            {
                s.tomb_offset_idx = k as u8;
            }
        }
    }
    s.tomb_turning = false;
    s.anim_hold = hold;
    s.tomb_attack_timer = 0.0;
    // attackDelay.RandomFloat(): MinMax(2,4) Regular, MinMax(1.5,4) Experto
    s.tomb_attack_delay = rand_range(&mut state.rng, tomb.attack_min, tomb.attack_max);
}

fn update_dust(s: &mut SlimeState, dt: f32) {
    // fx_dust_t ya avanzo este cuadro (logic.rs): `crossed` es verdadero solo en el que pasa por el evento.
    let crossed = |at: f32| s.fx_dust_t >= at && s.fx_dust_t - dt < at;
    if s.tomb_dust == 1 && crossed(TAUNT_AT) {
        s.sfx_flags |= SLIME_SFX_TOMB_TAUNT;
    }
    if s.tomb_dust == 4 && s.fx_dust_t >= DUST_TURN_AT {
        s.dust_dir = s.tomb_dir;
    }
    match s.tomb_dust {
        1 if s.fx_dust_t >= DUST_START_LEN => s.tomb_dust = 2,
        4 if s.fx_dust_t >= DUST_START_END_LEN => s.tomb_dust = 2,
        3 if s.fx_dust_t >= DUST_END_LEN => s.tomb_dust = 0,
        _ => {}
    }
}

fn move_anim(s: &SlimeState) -> u8 {
    if s.tomb_dir > 0 { A_TOMB_MOVE_RIGHT } else { A_TOMB_MOVE_LEFT }
}

/// Espera de move_cr a WaitForAnimationToStart("Move_*"): la lapida no se mueve mientras el Animator
/// termina Land, Smash o Turn_*_To_* (y Move_*_Start). Devuelve true mientras siga esperando.
fn wait_for_move(state: &GameState, s: &mut SlimeState, dt: f32) -> bool {
    if s.anim_hold <= 0.0 {
        return false;
    }
    s.anim_hold -= dt;
    if s.tomb_smash_timer > 0.0 {
        set_anim(s, A_TOMB_SMASH); // el clip del golpe sigue reproduciendose
    } else if s.tomb_turning {
        set_anim(s, if s.tomb_dir > 0 { A_TOMB_TURN_LR } else { A_TOMB_TURN_RL });
    } else if s.anim_hold < MOVE_START_LEN {
        set_anim(s, if s.tomb_dir > 0 { A_TOMB_MOVE_RIGHT_START } else { A_TOMB_MOVE_LEFT_START });
    }
    if s.anim_hold > 0.0 {
        return true;
    }
    // Move_* empezo: Dirt + Dust_Start(_End), slime_tombstone_slide y la tween desde la x actual.
    s.tomb_turning = false;
    set_anim(s, move_anim(s));
    set_pass(state, s);
    start_dust(s);
    s.sfx_flags |= SLIME_SFX_TOMB_SLIDE;
    false
}

/// Fin de una pasada en el borde: Move_* --MoveX--> Turn_*_To_* (sin exitTime) -> Move_* con exitTime.
fn turn_at_edge(state: &mut GameState, s: &mut SlimeState, end_x: f32) {
    state.enemy.x = end_x;
    s.tomb_dir = -s.tomb_dir;
    s.tomb_turning = true;
    s.anim_hold = TURN_LEN;
    set_anim(s, if s.tomb_dir > 0 { A_TOMB_TURN_LR } else { A_TOMB_TURN_RL });
    s.anim_time = 0.0;
}

fn update_move(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    // waitForSmash_cr: attackDelay.RandomFloat() en [2,4), cuenta desde StartMove()
    s.tomb_attack_timer += dt;
    if s.tomb_attack_timer >= s.tomb_attack_delay {
        s.want_smash = true;
    }
    if wait_for_move(state, s, dt) {
        update_dust(s, dt);
        return;
    }
    s.tomb_move_t += dt;
    let progress = (s.tomb_move_t / s.tomb_move_time).min(1.0);
    let end_x = pass_end_x(s);
    state.enemy.x = s.tomb_from_x + (end_x - s.tomb_from_x) * ease_in_out_sine(progress);
    if s.tomb_smash_timer > 0.0 {
        set_anim(s, A_TOMB_SMASH);
    } else {
        set_anim(s, move_anim(s));
    }
    update_dust(s, dt);
    if progress >= 1.0 {
        // while (!wantsToSmash): la ultima pasada tambien gira y sale en la direccion nueva.
        turn_at_edge(state, s, end_x);
        #[cfg(test)]
        if let Some(w) = super::sync::forced_smash() {
            s.want_smash = w; // Golden Master: attackDelay.RandomFloat() de Steam
        }
        if s.want_smash {
            s.sub = TOMB_CENTER;
            s.timer = 0.0;
        }
    }
}

fn update_center(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    if wait_for_move(state, s, dt) {
        update_dust(s, dt);
        return;
    }
    s.tomb_move_t += dt;
    let progress = (s.tomb_move_t / s.tomb_move_time).min(1.0);
    let end_x = pass_end_x(s);
    let x = s.tomb_from_x + (end_x - s.tomb_from_x) * ease_in_out_sine(progress);
    state.enemy.x = x;
    if s.tomb_smash_timer > 0.0 {
        set_anim(s, A_TOMB_SMASH);
    } else {
        set_anim(s, move_anim(s));
    }
    update_dust(s, dt);
    let offsets = mode_props(state).tomb.offsets; // attackOffsetString
    let offset = offsets[(s.tomb_offset_idx as usize) % offsets.len()];
    let target = state.x + offset;
    s.tomb_target_x = target.clamp(-MAX_X, MAX_X);
    let reached = (s.tomb_dir > 0 && x > target) || (s.tomb_dir < 0 && x < target);
    if reached || progress >= 1.0 {
        // SetPosition(Mathf.Clamp(targetX, -500, 500)) + Dust_End + Dirt_Off + StartSmash()
        state.enemy.x = s.tomb_target_x;
        s.tomb_dust = 3; // Dust_End
        s.fx_dust_t = 0.0001;
        start_smash(state, s);
    }
}

fn start_smash(_state: &mut GameState, s: &mut SlimeState) {
    s.sub = TOMB_SMASH;
    s.timer = 0.0;
    s.tomb_damage = false;
    s.want_smash = false;
    set_anim(s, A_TOMB_SMASH_START);
}

fn update_smash(state: &mut GameState, s: &mut SlimeState) {
    let t = s.timer;
    let smash_start = 0.125 + mode_props(state).tomb.anticipation_hold + SMASH_LAG;
    if t < 0.125 {
        set_anim(s, A_TOMB_SMASH_START);
        return;
    }
    if t < smash_start {
        if s.anim != A_TOMB_SMASH_PRE {
            // Smash_Pre_Hold: splat + splat_start + AudioManager.Stop("slime_tombstone_slide")
            s.sfx_flags |= SLIME_SFX_TOMB_SPLAT;
        }
        set_anim(s, A_TOMB_SMASH_PRE);
        return;
    }
    // Continue -> Smash; smash_cr llama StartMove() en este instante, pero el clip
    // del golpe sigue su ventana de dano (tomb_smash_timer) mientras la lapida se mueve.
    s.tomb_smash_timer = 0.0001;
    set_anim(s, A_TOMB_SMASH);
    // move_cr espera Move_*: Smash -> Move_*_Start tiene exitTime (clip completo) + Move_*_Start.
    start_move(state, s, SMASH_CLIP_LEN + MOVE_START_LEN);
}
