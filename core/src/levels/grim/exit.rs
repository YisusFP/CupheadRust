//! Cambios de fase: Grim se va por la derecha, cruza y vuelve por la izquierda; luego le salen las tres cabezas.
use super::dragon::DRAGON;
use super::*;
use crate::math::cosf;

/// `LeftSideDragon` ya colocado (`mainX`) y donde espera fuera de pantalla.
pub const LEFT_DRAGON: (f32, f32) = (-350.0, -62.0);
const LEFT_OUT_X: f32 = -1077.0;
/// `leave_cr`: sale 500 px en 1.5 s; desde ahi no se le puede tocar.
pub const OFFSTAGE: f32 = 1.5;
const DASH_AT: f32 = 2.5;
const DASH_SECS: f32 = 1.3;
const ENTER_AT: f32 = DASH_AT + DASH_SECS + 0.75;
const ENTER_SECS: f32 = 1.3;
/// Llego a su sitio y aterriza.
pub const LAND_AT: f32 = ENTER_AT + ENTER_SECS;
/// Fin del clip de entrada: empiezan el aliento y el desfile.
pub const MARCH_AT: f32 = LAND_AT + 0.625;
/// Guarda la lengua y `Three_Intro` (2.625 s); 215844: del ultimo fuego (f3678) al clip (f3741).
pub const FOLD: f32 = 1.05;
pub const HEADS_AT: f32 = FOLD + 2.625;

impl GrimState {
    /// Cruzo un umbral: la fase actual deja de atacar.
    pub(super) fn start_exit(&mut self, state: &mut GameState) {
        let c = self.clouds_props();
        self.clouds.repause(c);
        self.leaving = true;
        self.exit_t = 0.0;
        if self.stage == MARCH_STAGE {
            self.breath = marchers::Breath::default();
            crate::vfx::trigger_shake(state, 10.0, 0.4);
        }
    }

    pub(super) fn step_exit(&mut self, state: &mut GameState, dt: f32) {
        if self.stage == DRAGON_STAGE {
            // `leave_cr` espera a que termine el ataque en curso
            if self.script.running() && self.exit_t == 0.0 {
                return;
            }
            self.script.clear();
            self.exit_t += dt;
            let t = self.exit_t;
            if t < ENTER_AT {
                let p = (t / OFFSTAGE).min(1.0);
                self.x = DRAGON.0 + 500.0 * (1.0 - cosf(p * core::f32::consts::FRAC_PI_2));
                self.away_t = t;
            } else {
                let p = ((t - ENTER_AT) / ENTER_SECS).min(1.0);
                (self.stage, self.away_t) = (MARCH_STAGE, 0.0);
                self.x = LEFT_OUT_X + (LEFT_DRAGON.0 - LEFT_OUT_X) * (1.0 - cosf(p * core::f32::consts::FRAC_PI_2));
                self.y = LEFT_DRAGON.1;
                self.entering = true;
            }
        } else if self.stage == MARCH_STAGE {
            // `three_heads_cr` espera a que no quede ningun fuego
            if self.marchers.active().iter().any(|m| m.kind != 0) && self.exit_t == 0.0 {
                return;
            }
            self.exit_t += dt;
            if self.exit_t >= HEADS_AT {
                (self.stage, self.leaving, self.exit_t, self.t) = (HEADS_STAGE, false, 0.0, 0.0);
                self.enter_heads(&mut state.rng);
            }
        }
    }

    /// El dragon de la izquierda terminando de entrar.
    pub(super) fn step_entrance(&mut self, state: &mut GameState, dt: f32) {
        self.exit_t += dt;
        let p = ((self.exit_t - ENTER_AT) / ENTER_SECS).min(1.0);
        self.x = LEFT_OUT_X + (LEFT_DRAGON.0 - LEFT_OUT_X) * (1.0 - cosf(p * core::f32::consts::FRAC_PI_2));
        if self.exit_t >= MARCH_AT {
            (self.entering, self.leaving, self.exit_t, self.t) = (false, false, 0.0, 0.0);
            self.enter_marchers(&mut state.rng);
        }
    }
}
