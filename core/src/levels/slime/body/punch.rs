// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(super) fn land(state: &mut GameState, s: &mut SlimeState) {
    let big = s.mode == MODE_BIG;
    s.in_air = false;
    s.going_up = false;
    if s.turn_timer > 0.0 {
        s.facing = s.move_dir;
        s.turn_timer = 0.0;
    }
    let shake = if s.high_jump { 1.5 } else { 1.0 };
    let shake = shake * if big { 2.0 } else { 1.0 };
    crate::vfx::trigger_shake(state, 5.0 * shake, 0.2 * shake);
    spawn_dust(state, big);
    s.sfx_flags |= SLIME_SFX_LAND; // evento SmallLandAudio/BigLandAudio de Jump_Squish_Start
    set_anim(s, squish_start(big));
    s.anim_time = 0.0;
    s.timer = 0.0;

    if s.die_on_land {
        // jump_cr: LandingDeath lleva directo a Death_Loop (Death_Ground es la muerte que empieza en tierra).
        s.die_on_land = false;
        begin_big_death(s);
        s.death_timer = 0.0;
        set_anim(s, A_BIG_DEATH_LOOP);
        s.sfx_flags = s.sfx_flags & !SLIME_SFX_LAND | SLIME_SFX_BIG_DEATH; // BigLandAudio es de Jump_Squish_Start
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
    s.ground_delay = jump_cfg(state, s).ground_delay;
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
    // punch_turn marca la variante del clip de apertura durante todo el punetazo (Punch_*_Turn);
    // el evento PunchTurn solo voltea el sprite (facing), no cambia de clip.
    s.punch_turn = dir != s.facing;
    s.sub = SUB_PUNCH;
    s.timer = 0.0;
    s.punch_damage = false;
    // Punch(): punch_cr lee CurrentPropertyState.punch en vivo (Normal/Hard 0.65/0.4; Simple chico 0.85/0.4)
    let (pre_hold, main_hold) = punch_props(state, current_jump_state(state, s));
    s.punch_pre_hold = pre_hold;
    s.punch_main_hold = main_hold;
    // Land -> Jump_Squish_Start (land() ya lo puso); el clip de apertura espera al bucle.
    set_anim(s, squish_start(big));
}

/// punch_cr esta en un `WaitForSeconds` (preHold o mainHold): cuenta aunque el Animator este apagado.
pub fn punch_waits(s: &SlimeState) -> bool {
    matches!(s.anim, A_SMALL_PUNCH_PRE | A_BIG_PUNCH_PRE | A_SMALL_PUNCH_HOLD | A_BIG_PUNCH_HOLD)
}

pub(super) fn update_punch(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    let big = s.mode == MODE_BIG;
    s.timer += dt;
    // Jump_Squish_Start y un ciclo de Jump_Squish_Loop se reproducen completos (las salidas tienen exitTime):
    // el chico pide Continue y pasa por Jump_Squish_End (Punch()); el grande sale del bucle directo al clip
    // de apertura. Steam: aterrizaje -> Punch_Start_Turn 23 cuadros (chico), -> Punch_Blink_Start 13 (grande).
    let loop_end = SQUISH_START + SQUISH_LOOP;
    let prep = if big { loop_end } else { loop_end + SQUISH_END_SMALL };
    if s.timer < prep {
        let id = if s.timer < SQUISH_START {
            squish_start(big)
        } else if s.timer < loop_end {
            squish_loop(big)
        } else {
            squish_end(big)
        };
        set_anim(s, id);
        return;
    }
    let prev = s.timer - dt - prep;
    let t = s.timer - prep;
    let blink = big && s.punch_blink;
    // (duracion del clip de apertura, evento PunchTurn, fundido antes de que punch_cr vea Punch_Pre_Hold)
    let (start_len, turn_event, fade) = if blink {
        if s.punch_turn { (BLINK_TURN_LEN, BLINK_TURN_EVENT, 0.0) } else { (BLINK_PRE, BLINK_PRE, BLINK_FADE) }
    } else if s.punch_turn {
        if big {
            // Punch_Start_Turn -> Pre_Hold sin exitTime: sale con el Continue de PunchTurn.
            (PUNCH_TURN_EVENT_BIG, PUNCH_TURN_EVENT_BIG, 0.0)
        } else {
            // Punch_Start_Turn -> Pre_Hold con exitTime 1: el clip termina aunque Continue llegue en 0.25.
            (PUNCH_START_TURN_SMALL, PUNCH_TURN_EVENT_SMALL, 0.0)
        }
    } else {
        (PUNCH_START, PUNCH_START, 0.0)
    };
    let clip = if big { PUNCH_CLIP_BIG } else { PUNCH_CLIP_SMALL };
    let end_len = if big { PUNCH_END_BIG } else { PUNCH_END_SMALL };
    let t1 = start_len;
    let t2 = t1 + fade + s.punch_pre_hold + CR_LAG;
    let t3 = t2 + clip;
    let t4 = t3 + s.punch_main_hold + CR_LAG;
    let t5 = t4 + end_len;

    // En BigSlime Punch_Start_Turn, turn_event == start_len (PunchTurn dispara Continue sin exitTime),
    // asi que debe evaluarse antes del `if t < t1` para voltear `facing` al salir hacia Pre_Hold.
    if s.punch_turn && s.facing != s.punch_dir && t >= turn_event {
        s.facing = s.punch_dir;
    }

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
        if blink && s.punch_turn && prev < 1.0833334 && t >= 1.0833334 {
            s.sfx_flags |= SLIME_SFX_PUNCH; // BigPunchAudio de Punch_Blink_Start_Turn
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
        return;
    }
    if t < t2 {
        if s.anim != anim(big, A_SMALL_PUNCH_PRE, A_BIG_PUNCH_PRE) && !blink {
            // SmallStretchPunchAudio / BigPunchAudio (el del parpadeo ya sono dentro de su clip)
            s.sfx_flags |= SLIME_SFX_PUNCH;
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
    if t < t5 {
        // Punch_End: punch_cr llama StartJump() al empezar, pero Punch_End -> Jump_Squish_Start tiene
        // exitTime: el clip se ve completo (Steam: 13 cuadros el chico, 27 el grande).
        s.punch_damage = false;
        set_anim(s, anim(big, A_SMALL_PUNCH_END, A_BIG_PUNCH_END));
        return;
    }
    s.punch_damage = false;
    s.punch_blink = false;
    start_jump_cycle(state, s);
}
