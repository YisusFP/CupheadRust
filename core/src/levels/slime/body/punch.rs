// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(super) fn land(state: &mut GameState, s: &mut SlimeState) {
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

pub(super) fn start_punch(state: &mut GameState, s: &mut SlimeState) {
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
        set_anim(
            s,
            if s.punch_blink {
                if s.punch_turn { A_BIG_PUNCH_BLINK_TURN } else { A_BIG_PUNCH_BLINK }
            } else if s.punch_turn {
                A_BIG_PUNCH_START_TURN
            } else {
                A_BIG_PUNCH_START
            },
        );
    } else {
        // Punch(): Continue -> Jump_Squish_End y luego StartPunch.
        set_anim(s, A_SMALL_SQUISH_END);
    }
}

pub(super) fn update_punch(state: &mut GameState, s: &mut SlimeState, dt: f32) {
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
        if big {
            (PUNCH_START_TURN_BIG, PUNCH_TURN_EVENT_BIG)
        } else {
            (PUNCH_START_TURN_SMALL, PUNCH_TURN_EVENT_SMALL)
        }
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
        set_anim(
            s,
            if blink {
                if s.punch_turn { A_BIG_PUNCH_BLINK_TURN } else { A_BIG_PUNCH_BLINK }
            } else if s.punch_turn {
                anim(big, A_SMALL_PUNCH_START_TURN, A_BIG_PUNCH_START_TURN)
            } else {
                anim(big, A_SMALL_PUNCH_START, A_BIG_PUNCH_START)
            },
        );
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
