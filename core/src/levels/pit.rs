//! Suelo de peligro (`LevelPit`): tocarlo quita un golpe y lanza al jugador hacia arriba, como el pozo del Diablo.
//!
//! Un nivel con foso llama a `before_player` una vez por cuadro, antes del motor del jugador, y le deja `no_floor` como
//! `ground_y` cuando no hay plataforma debajo, para que el motor nunca aterrice en el foso. Mismas reglas que
//! `devil::step_underground_pit` y `forest::check_pit`, que tienen su propia copia validada con trazas.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use crate::combat::{PARRY_HIT_CLEAR_ARMED, PARRY_HIT_CLEAR_PENDING, apply_player_hit};
use crate::types::GameState;

/// `LevelPlayerMotor.Properties.pitKnockUpPower` (el motor recorta la subida a su velocidad maxima).
pub const PIT_KNOCK_UP: f32 = -1.5;

/// `ground_y` para el motor cuando debajo solo hay foso: tan abajo que nunca aterriza antes de tocarlo.
pub fn no_floor(pit_y: f32) -> f32 {
    pit_y - 1000.0
}

/// `LevelPit.FixedUpdate`: revisa los pies del cuadro anterior y, si tocaron el foso, golpea y lanza (true). Parado
/// sobre una plataforma no cuenta. Invulnerable, o con el jefe ya caido, lo lanza sin quitarle vida.
pub fn before_player(state: &mut GameState, pit_y: f32) -> bool {
    // parryHit_cr pendiente del golpe anterior: frena la subida un cuadro despues
    if state.parry_timer == PARRY_HIT_CLEAR_ARMED && state.hit_stun_timer <= 0.0 {
        state.y_norm = 0.0;
        state.parry_timer = 0.0;
    }
    if state.hp <= 0 || state.grounded || state.y > pit_y {
        return false;
    }
    if state.invuln_timer <= 0.0 && !state.level_won {
        apply_player_hit(state, 0);
        if state.hp <= 0 {
            return true;
        }
    }
    knock_up(state, pit_y);
    true
}

/// `LevelPlayerMotor.OnPitKnockUp`: sale disparado desde el foso, sin aturdir y con dash y parry disponibles.
pub fn knock_up(state: &mut GameState, pit_y: f32) {
    crate::player::reset_super_and_ex(state);
    crate::weapons::loadout::ws(state).hard_exit_parry = true;
    state.y = pit_y;
    state.y_norm = PIT_KNOCK_UP;
    state.grounded = false;
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    state.jump_holding = false;
    state.jump_timer = 0.0;
    state.air_dash_used = false;
    state.parry_ready = true;
    state.ex_air_able = true;
    state.parry_timer = if state.parry_timer == PARRY_HIT_CLEAR_PENDING { PARRY_HIT_CLEAR_ARMED } else { 0.0 };
}

#[cfg(test)]
mod tests {
    use super::super::boss::test_state;
    use super::*;

    const PIT: f32 = -300.0;

    fn falling(y: f32) -> std::boxed::Box<GameState> {
        let mut s = test_state(3);
        (s.hp, s.y, s.y_norm, s.grounded, s.invuln_timer) = (3, y, 0.8, false, 0.0);
        s
    }

    #[test]
    fn touching_the_pit_costs_one_hit_and_launches_without_stun() {
        let mut s = falling(PIT + 0.1);
        assert!(!before_player(&mut s, PIT) && s.hp == 3, "todavia no lo toca");
        let mut s = falling(PIT - 20.0);
        (s.air_dash_used, s.parry_ready, s.dash_timer) = (true, false, 0.1);
        assert!(before_player(&mut s, PIT));
        assert_eq!((s.hp, s.y, s.y_norm, s.hit_stun_timer, s.dash_timer), (2, PIT, PIT_KNOCK_UP, 0.0, 0.0));
        assert!(s.invuln_timer > 1.9 && !s.air_dash_used && s.parry_ready && !s.grounded);
        // aun invulnerable: lo vuelve a lanzar gratis
        (s.y, s.y_norm) = (PIT - 5.0, 1.0);
        assert!(before_player(&mut s, PIT));
        assert_eq!((s.hp, s.y_norm), (2, PIT_KNOCK_UP));
    }

    #[test]
    fn pit_kills_at_the_last_hit_and_spares_riders_and_winners() {
        let mut s = falling(PIT);
        s.hp = 1;
        assert!(before_player(&mut s, PIT));
        assert!(s.hp == 0 && s.y_norm != PIT_KNOCK_UP, "muerto ya no sale disparado");
        assert!(!before_player(&mut s, PIT));
        let mut s = falling(PIT - 40.0);
        s.grounded = true; // sobre una plataforma que bajo mas que el foso
        assert!(!before_player(&mut s, PIT) && s.hp == 3);
        let mut s = falling(PIT);
        s.level_won = true;
        assert!(before_player(&mut s, PIT));
        assert_eq!((s.hp, s.y_norm), (3, PIT_KNOCK_UP), "ganada la pelea solo rebota");
    }

    #[test]
    fn a_live_parry_brakes_the_launch_on_the_next_frame() {
        let mut s = falling(PIT);
        s.parry_timer = 0.1;
        assert!(before_player(&mut s, PIT));
        assert_eq!((s.y_norm, s.parry_timer), (PIT_KNOCK_UP, PARRY_HIT_CLEAR_ARMED));
        s.y = PIT + 27.0;
        assert!(!before_player(&mut s, PIT));
        assert_eq!((s.y_norm, s.parry_timer), (0.0, 0.0));
    }
}
