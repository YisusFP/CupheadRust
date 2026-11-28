//! SlimeLevelSlime.cs — slime pequeno y grande.
//!
//! Secuencia del AnimatorController original (verificada con tools/dump_animator.py):
//! `Intro -> Intro_Loop`; `Intro_Loop --Jump--> Jump_Squish_Start -> Jump_Squish_Loop`;
//! al despegar `Continue -> Jump_Squish_End -> Up -> Apex -> Down`;
//! al aterrizar `Land -> Jump_Squish_Start`; el punetazo entra desde `Jump_Squish_End`
//! y al empezar `Punch_End` se dispara el `Jump` del ciclo siguiente.
use super::*;

const INTRO_LEN: f32 = 3.2083335; // anim_level_slime_small_slime_intro.anim
const SQUISH_START: f32 = 0.125;
const SQUISH_END_SMALL: f32 = 0.16666667;
const SQUISH_END_BIG: f32 = 0.125;
const APEX_LEN: f32 = 0.2083334;
const TURN_LEN: f32 = 0.125; // Up_Turn / Down_Turn
const PUNCH_START: f32 = 0.25;
const PUNCH_START_TURN_SMALL: f32 = 0.625;
const PUNCH_START_TURN_BIG: f32 = 0.3333333;
const PUNCH_TURN_EVENT_SMALL: f32 = 0.25;
const PUNCH_TURN_EVENT_BIG: f32 = 0.29166666;
const BLINK_PRE: f32 = 0.975;          // Punch_Blink_Start: 0.9 * 1.0833
const BLINK_TURN_EVENT: f32 = 0.25;    // Punch_Blink_Start_Turn: PunchTurn @0.25
const PUNCH_CLIP_SMALL: f32 = 0.0833333; // anim_level_slime_small_slime_punch
const PUNCH_CLIP_BIG: f32 = 0.29166666;  // anim_level_slime_big_slime_punch
const PUNCH_END_SMALL: f32 = 0.2083334;
const PUNCH_END_BIG: f32 = 0.4583333;
const MORPH_LEN: f32 = 7.5;
const MORPH_TO_BIG: f32 = 6.5;      // evento TurnBig
const MORPH_QMARK_ON: f32 = 2.5;    // evento QuestionMarksOn
const MORPH_QMARK_OFF: f32 = 6.1666665;
const DEATH_GROUND_LEN: f32 = 0.5416666;
const TOMB_WAIT_AFTER_DEATH: f32 = 3.5;

fn jump_cfg(big: bool) -> (f32, f32, f32, f32, f32, f32, f32) {
    // (groundDelay, highV, highH, highG, lowV, lowH, lowG) — LevelProperties.Slime Normal
    if big {
        (0.3, 2850.0, 820.0, 7500.0, 2250.0, 760.0, 7500.0)
    } else {
        (0.2, 2350.0, 840.0, 6500.0, 2000.0, 780.0, 6500.0)
    }
}

fn max_x(big: bool) -> f32 {
    if big { 500.0 } else { 560.0 } // scene_level_slime.unity (BigSlime / Slime)
}

fn anim(big: bool, small: u8, big_id: u8) -> u8 {
    if big { big_id } else { small }
}

fn set_anim(s: &mut SlimeState, id: u8) {
    if s.anim != id {
        s.anim = id;
        s.anim_time = 0.0;
    }
}

fn squish_start(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_START, A_BIG_SQUISH_START)
}

fn squish_loop(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_LOOP, A_BIG_SQUISH_LOOP)
}

fn squish_end(big: bool) -> u8 {
    anim(big, A_SMALL_SQUISH_END, A_BIG_SQUISH_END)
}

fn jump_up(big: bool) -> u8 {
    anim(big, A_SMALL_JUMP_UP, A_BIG_JUMP_UP)
}

fn air_down(big: bool) -> u8 {
    anim(big, A_SMALL_AIR_DOWN, A_BIG_AIR_DOWN)
}

fn up_turn(big: bool) -> u8 {
    anim(big, A_SMALL_JUMP_UP_TURN, A_BIG_JUMP_UP_TURN)
}

fn down_turn(big: bool) -> u8 {
    anim(big, A_SMALL_AIR_DOWN_TURN, A_BIG_AIR_DOWN_TURN)
}

fn in_punch_position(state: &GameState, s: &SlimeState) -> bool {
    let big = s.mode == MODE_BIG;
    let (min_x, max_x_punch) = if big { (-425.0, 200.0) } else { (-1000.0, 200.0) };
    let x = state.enemy.x;
    if state.x > x {
        x > min_x && x < max_x_punch
    } else {
        x > -max_x_punch && x < -min_x
    }
}

pub fn start_jump_cycle(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    let cfg = jump_cfg(big);
    s.ground_delay = cfg.0;
    let pattern = if big { PATTERN_BIG } else { PATTERN_MAIN };
    s.pattern_len = parse_pattern(pattern, &mut s.pattern, &mut s.pattern_delay);
    s.pattern_idx = rand_int(&mut state.rng, 0, s.pattern_len as i32) as u8;
    s.jumps_left = if big && s.first_time {
        s.first_time = false;
        2 // bigSlimeInitialJumpPunchCount
    } else {
        rand_int(&mut state.rng, 5, 8) // MinMax(5, 8).RandomInt() -> 5..7
    };
    s.sub = SUB_SQUISH;
    s.timer = 0.0;
    s.turn_timer = 0.0;
    s.move_dir = s.facing;
    s.queued_jump = false;
    set_anim(s, squish_start(big));
    s.anim_time = 0.0;
}

pub fn begin_big_death(s: &mut SlimeState) {
    if s.sub == SUB_DYING {
        return;
    }
    s.sub = SUB_DYING;
    s.death_timer = 0.0;
    s.punch_damage = false;
    s.wants_transform = false;
    s.speed_x = 0.0;
    s.qmarks_on = false;
    if s.in_air {
        s.die_on_land = true;
        set_anim(s, A_BIG_DEATH_FALLING);
    } else {
        set_anim(s, A_BIG_DEATH_GROUND);
    }
    s.anim_time = 0.0;
}


pub fn update(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.anim_time += dt;
    match s.sub {
        SUB_INTRO => update_intro(state, s, dt),
        SUB_SQUISH => update_squish(state, s, dt),
        SUB_TAKEOFF => update_takeoff(state, s, dt),
        SUB_AIR => update_air(state, s, dt),
        SUB_PUNCH => update_punch(state, s, dt),
        SUB_MORPH => update_morph(state, s, dt),
        SUB_DYING => update_dying(state, s, dt),
        _ => {}
    }
}

fn update_intro(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.timer += dt;
    s.intro_timer += dt;
    // Intro (3.2083s) -> Intro_Loop.
    if s.anim == A_SMALL_INTRO && s.anim_time >= INTRO_LEN {
        set_anim(s, A_SMALL_IDLE);
    }
    // OnLevelStart -> IntroContinue() -> StartJump(): el trigger "Jump" espera al Intro_Loop.
    if state.intro_state != INTRO_STATE_BATTLE {
        s.queued_jump = true;
    }
    if s.queued_jump && s.anim == A_SMALL_IDLE {
        start_jump_cycle(state, s);
    }
}

fn resolve_delay_tokens(s: &mut SlimeState) {
    // El token "D.5" del patternString no salta: solo cambia la espera del salto siguiente.
    for _ in 0..24 {
        let idx = s.pattern_idx as usize;
        if *s.pattern.get(idx).unwrap_or(&b'L') != b'D' {
            break;
        }
        s.ground_delay = *s.pattern_delay.get(idx).unwrap_or(&0.5);
        s.pattern_idx = ((idx + 1) % (s.pattern_len as usize).max(1)) as u8;
    }
}

fn update_squish(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    if s.anim == squish_start(big) && s.anim_time >= SQUISH_START {
        // Jump_Squish_Start -> Jump_Squish_Loop: aqui suena el salto (SmallJumpAudio/BigJumpAudio)
        set_anim(s, squish_loop(big));
        s.sfx_flags |= SLIME_SFX_JUMP;
        s.timer = 0.0;
        resolve_delay_tokens(s);
    }
    if s.anim != squish_loop(big) || s.timer < s.ground_delay {
        return;
    }
    take_off(state, s);
}

fn take_off(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    let (_, hi_v, hi_h, hi_g, lo_v, lo_h, lo_g) = jump_cfg(big);
    let idx = s.pattern_idx as usize;
    let token = *s.pattern.get(idx).unwrap_or(&b'L');
    let mut high = token == b'H';
    if token == b'R' {
        high = rand_bool(&mut state.rng);
    }
    s.vy = if high { hi_v } else { lo_v };
    s.speed_x = if high { hi_h } else { lo_h };
    s.gravity = if high { hi_g } else { lo_g };
    s.high_jump = high;
    s.timer = 0.0;
    s.sub = SUB_TAKEOFF;
    // Continue -> Jump_Squish_End; la velocidad se aplica al entrar en "Up".
    set_anim(s, squish_end(big));
    s.pattern_idx = ((idx + 1) % (s.pattern_len as usize).max(1)) as u8;
}

fn update_takeoff(_state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    let len = if big { SQUISH_END_BIG } else { SQUISH_END_SMALL };
    if s.timer < len {
        return;
    }
    s.in_air = true;
    s.going_up = true;
    s.sub = SUB_AIR;
    s.timer = 0.0;
    s.move_dir = s.facing;
    set_anim(s, jump_up(big));
}


fn update_air(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    let ground = state.ground_y;

    // Turn(): la direccion de movimiento cambia al instante, el sprite gira al
    // terminar el clip Up_Turn / Down_Turn.
    if s.turn_timer > 0.0 {
        s.turn_timer = (s.turn_timer - dt).max(0.0);
        if s.turn_timer == 0.0 {
            s.facing = s.move_dir;
            set_anim(s, if s.going_up { jump_up(big) } else { air_down(big) });
        }
    }

    if s.going_up || state.enemy.y > ground {
        s.vy -= s.gravity * dt;
        state.enemy.y += s.vy * dt;
        state.enemy.x += (s.move_dir as f32) * s.speed_x * dt;
        if s.vy < 0.0 && s.going_up {
            s.going_up = false;
            if s.turn_timer <= 0.0 {
                set_anim(s, anim(big, A_SMALL_APEX, A_BIG_APEX));
            }
        }
        if s.anim == anim(big, A_SMALL_APEX, A_BIG_APEX) && s.anim_time >= APEX_LEN {
            set_anim(s, air_down(big));
        }
        let limit = max_x(big);
        if (state.enemy.x > limit || state.enemy.x < -limit) && s.turn_timer <= 0.0 {
            state.enemy.x = state.enemy.x.clamp(-limit, limit);
            s.move_dir = -s.move_dir; // moveDir se invierte ya; facing espera al clip Turn
            s.turn_timer = TURN_LEN;
            set_anim(s, if s.going_up { up_turn(big) } else { down_turn(big) });
            if !s.going_up {
                s.speed_x = 0.0; // jump_cr: speedX = 0 al tocar el borde bajando
            }
        }
        if state.enemy.y <= ground && s.vy < 0.0 {
            state.enemy.y = ground;
            land(state, s);
        }
    } else {
        state.enemy.y = ground;
        land(state, s);
    }
}

fn land(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    s.in_air = false;
    s.going_up = false;
    s.turn_timer = 0.0;
    let shake = if s.high_jump { 1.5 } else { 1.0 };
    let shake = shake * if big { 2.0 } else { 1.0 };
    crate::vfx::trigger_shake(state, 5.0 * shake, 0.2 * shake);
    crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, state.enemy.x, state.ground_y, 0.0, 0.0, 0.0, 0.0, 1);
    s.sfx_flags |= SLIME_SFX_LAND; // evento SmallLandAudio/BigLandAudio de Jump_Squish_Start
    set_anim(s, squish_start(big));
    s.anim_time = 0.0;
    s.timer = 0.0;

    if s.die_on_land {
        s.die_on_land = false;
        begin_big_death(s);
        return;
    }
    if s.wants_transform {
        if big {
            begin_big_death(s);
            return;
        }
        if state.enemy.x > -350.0 && state.enemy.x < 350.0 {
            // TRANSFORM_MAX_X = 350f
            s.sub = SUB_MORPH;
            s.qmarks_on = false;
            set_anim(s, A_SMALL_TRANSFORM);
            s.morph_timer = 0.0;
            s.timer = 0.0;
            s.sfx_flags |= SLIME_SFX_TRANSFORM;
            return;
        }
    }
    s.ground_delay = jump_cfg(big).0;
    if big && !s.first_punch {
        s.jumps_before_punch -= 1;
        if s.jumps_before_punch == 0 {
            s.first_punch = true;
            start_punch(state, s);
            return;
        }
    } else {
        s.jumps_left -= 1;
        if s.jumps_left <= 0 && in_punch_position(state, s) {
            start_punch(state, s);
            return;
        }
    }
    s.sub = SUB_SQUISH;
}

fn start_punch(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    let dir = if state.x > state.enemy.x { 1 } else { -1 };
    s.punch_dir = dir;
    s.punch_turn = dir != s.facing;
    s.sub = SUB_PUNCH;
    s.timer = 0.0;
    s.punch_damage = false;
    // LevelProperties.Slime.Punch(0.65, 0.4)
    s.punch_pre_hold = 0.65;
    s.punch_main_hold = 0.4;
    if big {
        // El primer punetazo del grande usa Punch_Blink_Start(_Turn) (bool FirstPunch).
        set_anim(s, if s.punch_blink {
            if s.punch_turn { A_BIG_PUNCH_BLINK_TURN } else { A_BIG_PUNCH_BLINK }
        } else if s.punch_turn {
            A_BIG_PUNCH_START_TURN
        } else {
            A_BIG_PUNCH_START
        });
    } else {
        // Punch(): Continue -> Jump_Squish_End y luego StartPunch.
        set_anim(s, A_SMALL_SQUISH_END);
    }
}

fn update_punch(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    let prep = if big { 0.0 } else { SQUISH_END_SMALL };
    if s.timer < prep {
        set_anim(s, A_SMALL_SQUISH_END);
        return;
    }
    let prev = s.timer - dt - prep;
    let t = s.timer - prep;
    let blink = big && s.punch_blink;
    let (start_len, turn_event) = if blink {
        if s.punch_turn { (BLINK_TURN_EVENT, BLINK_TURN_EVENT) } else { (BLINK_PRE, BLINK_PRE) }
    } else if s.punch_turn {
        if big { (PUNCH_START_TURN_BIG, PUNCH_TURN_EVENT_BIG) } else { (PUNCH_START_TURN_SMALL, PUNCH_TURN_EVENT_SMALL) }
    } else {
        (PUNCH_START, PUNCH_START)
    };
    let clip = if big { PUNCH_CLIP_BIG } else { PUNCH_CLIP_SMALL };
    let t1 = start_len;
    let t2 = t1 + s.punch_pre_hold;
    let t3 = t2 + clip;
    let t4 = t3 + s.punch_main_hold;

    if t < t1 {
        // Eventos del clip de apertura (BlinkAudio / BigPunchAudio).
        if blink && !s.punch_turn {
            for &ev in &[0.20833333f32, 0.45833334, 0.7083334] {
                if prev < ev && t >= ev {
                    s.sfx_flags |= SLIME_SFX_BLINK;
                }
            }
            for &ev in &[0.9166667f32, 1.0416666] {
                if prev < ev && t >= ev {
                    s.sfx_flags |= SLIME_SFX_PUNCH;
                }
            }
        }
        set_anim(s, if blink {
            if s.punch_turn { A_BIG_PUNCH_BLINK_TURN } else { A_BIG_PUNCH_BLINK }
        } else if s.punch_turn {
            anim(big, A_SMALL_PUNCH_START_TURN, A_BIG_PUNCH_START_TURN)
        } else {
            anim(big, A_SMALL_PUNCH_START, A_BIG_PUNCH_START)
        });
        if s.punch_turn && t >= turn_event {
            // evento PunchTurn: voltea el sprite y quita la variante de giro
            s.punch_turn = false;
            s.facing = s.punch_dir;
        }
        return;
    }
    if t < t2 {
        if s.anim != anim(big, A_SMALL_PUNCH_PRE, A_BIG_PUNCH_PRE) {
            s.sfx_flags |= SLIME_SFX_PUNCH; // SmallStretchPunchAudio / BigPunchAudio
        }
        set_anim(s, anim(big, A_SMALL_PUNCH_PRE, A_BIG_PUNCH_PRE));
        return;
    }
    if t < t3 {
        set_anim(s, anim(big, A_SMALL_PUNCH_CLIP, A_BIG_PUNCH));
        return;
    }
    if t < t4 {
        set_anim(s, anim(big, A_SMALL_PUNCH_HOLD, A_BIG_PUNCH_HOLD));
        s.punch_damage = true;
        return;
    }
    // Punch_End dispara el trigger Jump (exitTime 0): el ciclo siguiente arranca ya.
    s.punch_damage = false;
    s.punch_blink = false;
    start_jump_cycle(state, s);
}

fn update_morph(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.morph_timer += dt;
    s.timer += dt;
    let on = s.morph_timer >= MORPH_QMARK_ON && s.morph_timer < MORPH_QMARK_OFF;
    if on && !s.qmarks_on {
        s.qmark_timer = 0.0; // QuestionMarksOn: los signos arrancan su propio reloj
    }
    s.qmarks_on = on;
    if s.qmarks_on {
        s.qmark_timer += dt;
    }
    if s.morph_timer >= MORPH_TO_BIG {
        // evento TurnBig: desaparece el pequeno y arranca el grande en su sitio
        s.mode = MODE_BIG;
        s.first_time = true;
        s.first_punch = false;
        s.punch_blink = true; // FirstPunch = true hasta el primer punetazo
        s.jumps_before_punch = 2;
        s.wants_transform = false;
        s.qmarks_on = false;
        s.in_air = false;
        s.vy = 0.0;
        s.turn_timer = 0.0;
        s.move_dir = s.facing;
        state.enemy.y = state.ground_y;
        if state.enemy.hp / SLIME_HP <= SLIME_TOMB_TRIGGER {
            // Un golpe grande pudo cruzar ambos umbrales del timeline antes del morph.
            begin_big_death(s);
        } else {
            start_jump_cycle(state, s);
        }
    }
}

fn update_dying(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    if s.die_on_land {
        // AirDeath: cae hasta el suelo y luego reproduce la muerte en tierra
        s.vy = s.vy.min(0.0);
        s.vy -= s.gravity.max(6500.0) * dt;
        state.enemy.y += s.vy * dt;
        set_anim(s, A_BIG_DEATH_FALLING);
        if state.enemy.y <= state.ground_y {
            state.enemy.y = state.ground_y;
            s.in_air = false;
            s.die_on_land = false;
            crate::vfx::trigger_shake(state, 12.5, 0.5); // 5 * 2.5 / 0.2 * 2.5
            s.death_timer = 0.0;
            set_anim(s, A_BIG_DEATH_GROUND);
        }
        return;
    }
    s.death_timer += dt;
    if s.anim == A_BIG_DEATH_GROUND && s.death_timer >= DEATH_GROUND_LEN {
        set_anim(s, A_BIG_DEATH_LOOP);
        s.sfx_flags |= SLIME_SFX_BIG_DEATH;
    }
    // transformToTombstone_cr: espera Death_Loop y luego 3.5s
    if s.anim == A_BIG_DEATH_LOOP && s.death_timer >= DEATH_GROUND_LEN + TOMB_WAIT_AFTER_DEATH {
        tombstone::start_intro(state, s);
    }
}
