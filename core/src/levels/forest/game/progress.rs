//! Pozo (OnPitKnockUp, PitMoveTrigger), salida del nivel y monedas (LevelCoin).
use super::*;

/// LevelPit.FixedUpdate corre antes que el FixedUpdate del motor: revisa la y del cuadro anterior y el
/// knock-up se mueve en el mismo cuadro (Steam 135433 f4543 cae a -416.10 bajo el pit de -410.99 y en f4544
/// sube a -383.99 con hp 2). Usa la camara del cuadro anterior.
pub fn check_pit_before_player(state: &mut GameState) {
    let pit = camera::pit_y(&game_ref(state).cam);
    check_pit(state, pit);
}

/// LevelPit.CheckPlayer + LevelPlayerController.OnPitKnockUp.
pub(super) fn check_pit(state: &mut GameState, pit: f32) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    let y = pit + game_ref(state).pit_extra;
    if state.y > y {
        return;
    }
    game(state).pit_hits += 1;
    if state.invuln_timer <= 0.0 {
        // PlayerStatsManager.OnPitKnockUp: TakeDamage(1, DamageSource.Pit)
        crate::combat::apply_player_hit(state, 0);
        if state.hp <= 0 {
            return;
        }
    }
    // LevelPlayerMotor.OnPitKnockUp (hardExitParry = true: el DashComplete y LeaveGround de abajo no fuerzan parry)
    crate::weapons::loadout::ws(state).hard_exit_parry = true;
    state.y = y;
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    // El golpe de arriba con el parry vivo deja parryHit_cr pendiente: su segundo Clear() corre en el Update de
    // este cuadro, despues del knock-up, y lo anula (Steam 150445 f3291 sube 27 y en f3292 cae desde velocidad 0).
    // Sin hitStun (el knock-up lo quita) lo consume motor::before_player.
    state.parry_timer = if state.parry_timer == crate::combat::PARRY_HIT_CLEAR_PENDING {
        crate::combat::PARRY_HIT_CLEAR_ARMED
    } else {
        0.0
    };
    motor::leave_ground(state, false);
    state.y_norm = PIT_KNOCK_UP_POWER * PIT_PLATFORMING_MULT * PIT_FORCE_MULT;
    state.air_dash_used = false;
    state.parry_ready = true;
    game(state).knock_t = 0.0;
}

/// PlatformingLevelPitMoveTrigger.Update: el centro del jugador dentro del rectangulo pone LevelPit.ExtraOffset.
pub(super) fn update_pit_triggers(state: &mut GameState) {
    let (px, py) = player_center(state);
    let g = game(state);
    for t in PIT_TRIGGERS.iter() {
        // Rect.Contains: xMin <= x < xMax y yMin <= y < yMax
        if px >= t.x0 && px < t.x1 && py >= t.y0 && py < t.y1 {
            g.pit_extra = t.offset;
        }
    }
}

/// PlatformingLevelExit.FixedUpdate + on_win_complete_cr.
pub(super) fn update_exit(state: &mut GameState, dt: f32) {
    let cx = player_center(state).0;
    let alive = state.hp > 0;
    let g = game(state);
    let mut won = false;
    match g.exit_state {
        EXIT_NONE => {
            if alive && cx > EXIT_X {
                g.exit_state = EXIT_WALKING;
                g.exit_t = 0.0;
                g.cam.right_wall_extra = 100.0; // OnWinStart: MoveRightCollider
            }
        }
        EXIT_WALKING => {
            g.exit_t += dt;
            if cx > EXIT_X + EXIT_DISTANCE || g.exit_t >= EXIT_WAIT {
                g.exit_state = EXIT_DONE;
                won = true;
            }
        }
        EXIT_DONE => {
            g.exit_t += dt;
        }
        _ => {}
    }
    if won {
        state.level_won = true;
        state.win_timer = WIN_SCREEN_T;
    }
}

/// LevelCoin.Update: se recoge a menos de 100 px del centro del jugador.
pub(super) fn update_coins(state: &mut GameState) {
    let (px, py) = player_center(state);
    let g = game(state);
    g.coin_events = 0;
    for (i, &(x, y)) in COINS.iter().enumerate() {
        let bit = 1u8 << i;
        if g.coins & bit != 0 {
            continue;
        }
        let (dx, dy) = (x - px, y - py);
        if crate::math::sqrtf(dx * dx + dy * dy) < COIN_RANGE {
            g.coins |= bit;
            g.coin_events |= bit;
        }
    }
}
