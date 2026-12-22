//! Cambios de fase: Grim se va por la derecha, cruza y vuelve por la izquierda; luego le salen las tres cabezas.
use super::anim::Clip;
use super::dragon::DRAGON;
use super::*;
use crate::math::cosf;

/// `LeftSideDragon` ya colocado (`mainX`) y donde espera fuera de pantalla.
pub const LEFT_DRAGON: (f32, f32) = (-350.0, -62.0);
const LEFT_OUT_X: f32 = -1077.0;
/// `leave_cr`: sale 500 px en 1.5 s; desde ahi no se le puede tocar.
pub const OFFSTAGE: f32 = 1.5;
pub const DASH_AT: f32 = 2.5;
pub const DASH_SECS: f32 = 1.3;
/// `DragonDash` en la escena y hasta donde cruza.
const DASH: (f32, f32, f32) = (1040.0, -1300.0, 21.0);
const ENTER_AT: f32 = DASH_AT + DASH_SECS + 0.75;
const ENTER_SECS: f32 = 1.3;
/// Llego a su sitio y aterriza.
pub const LAND_AT: f32 = ENTER_AT + ENTER_SECS;
/// Fin del clip de entrada: empiezan el aliento y el desfile.
pub const MARCH_AT: f32 = LAND_AT + 0.625;
/// Guarda la lengua y `Three_Intro` (2.625 s); 215844: del ultimo fuego (sale en f3682) al clip (f3741).
pub const FOLD: f32 = 59.0 / 60.0;
pub const HEADS_AT: f32 = FOLD + 2.625;
/// `LevelBossDeathExploder` de `LeftSideDragon`: centro, radio y cada cuanto.
pub const BURST_AT: (f32, f32) = (LEFT_DRAGON.0 - 98.5, LEFT_DRAGON.1 + 45.61);
const BURST_RADIUS: f32 = 347.74;
const BURST_EVERY: f32 = 0.3;

/// La silueta que cruza por detras de la torre, `t` segundos despues de empezar a irse.
pub fn dash(t: f32) -> Option<(f32, f32)> {
    let p = (t - DASH_AT) / DASH_SECS;
    (0.0..1.0).contains(&p).then_some((DASH.0 + (DASH.1 - DASH.0) * p, DASH.2))
}

impl GrimState {
    /// Cruzo un umbral: la fase actual deja de atacar.
    pub(super) fn start_exit(&mut self) {
        let c = self.clouds_props();
        self.clouds.repause(c);
        self.leaving = true;
        self.exit_t = 0.0;
        if self.stage == MARCH_STAGE {
            self.breath = marchers::Breath::default();
            self.burst = 0.0;
            self.play(Clip::SideBurn);
        }
    }

    /// `StartExplosion`: revienta hasta que empieza `Three_Intro`. Usa `vfx_rng`: no cambia la pelea.
    fn step_bursts(&mut self, state: &mut GameState, dt: f32) {
        self.burst -= dt;
        if self.burst > 0.0 {
            return;
        }
        self.burst += uwait(BURST_EVERY);
        // GetRandomPoint: Random.Range(-1, 1) entero solo da -1 y 0
        let rng = &mut state.vfx_rng;
        let (dx, dy) = (-(rand_int(rng, 0, 2) as f32), -(rand_int(rng, 0, 2) as f32));
        let mut reach = 2.0 * BURST_RADIUS * rand_range(rng, 0.0, 1.0);
        if dx * dy != 0.0 {
            reach *= core::f32::consts::FRAC_1_SQRT_2;
        }
        let (x, y) = (BURST_AT.0 + dx * reach, BURST_AT.1 + dy * reach);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x, y, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.4);
        state.enemy.hit_flash = super::super::boss::HIT_FLASH_TIME;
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
                self.play(Clip::SideFly);
            }
        } else if self.stage == MARCH_STAGE {
            if self.exit_t < FOLD {
                self.step_bursts(state, dt);
            }
            // `three_heads_cr` espera a que no quede ningun fuego
            if self.marchers.active().iter().any(|m| m.kind != 0) && self.exit_t == 0.0 {
                return;
            }
            let before = self.exit_t;
            self.exit_t += dt;
            if before < FOLD && self.exit_t >= FOLD {
                self.play(Clip::Grow);
            }
            if self.exit_t >= HEADS_AT {
                self.play(Clip::Heads);
                (self.stage, self.leaving, self.exit_t, self.t) = (HEADS_STAGE, false, 0.0, 0.0);
                self.enter_heads(&mut state.rng);
            }
        }
    }

    /// El dragon de la izquierda terminando de entrar.
    pub(super) fn step_entrance(&mut self, state: &mut GameState, dt: f32) {
        let before = self.exit_t;
        self.exit_t += dt;
        if before < LAND_AT && self.exit_t >= LAND_AT {
            self.play(Clip::SideLand);
        }
        let p = ((self.exit_t - ENTER_AT) / ENTER_SECS).min(1.0);
        self.x = LEFT_OUT_X + (LEFT_DRAGON.0 - LEFT_OUT_X) * (1.0 - cosf(p * core::f32::consts::FRAC_PI_2));
        if self.exit_t >= MARCH_AT {
            (self.entering, self.leaving, self.exit_t, self.t) = (false, false, 0.0, 0.0);
            self.play(Clip::SideMain);
            self.enter_marchers(&mut state.rng);
        }
    }
}
