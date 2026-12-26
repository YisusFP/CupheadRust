//! Brazos secundarios (tras romper el pecho): retorcidos que disparan arriba y abajo, e iman
//! (`RobotLevelRobotChest.cs`, `RobotLevelSecondaryArms.cs`; tiempos de la traza 232817).
use super::*;

pub const OFF: u8 = 0;
pub const TWISTY: u8 = 1;
pub const MAGNET: u8 = 2;

/// Pecho roto -> aparece el objeto de los brazos.
const APPEAR: u32 = 72;
/// Iman: `MagnetStartRoot`, `MagnetEndRoot` y 1.8 s de viaje.
const MAG_FROM: (f32, f32) = (-230.0, -834.0);
const MAG_TO: (f32, f32) = (-387.0, -76.0);
const MAG_TRAVEL: u32 = 108;
/// Retorcidos: origen, tope del aviso y tope del avance.
const TW_HOME: f32 = -1248.0;
const TW_WARN_X: f32 = -1032.0;
const TW_MAX_X: f32 = -309.0;
const TW_ENTER_STEP: f32 = 4.3;
/// Una pareja de balas cada 41 cuadros mientras retrocede (traza: 2111, 2151).
const TW_SHOT_FIRST: u32 = 11;
const TW_SHOT_EVERY: u32 = 41;
/// Las balas salen 391 px delante del brazo, a 100 px arriba y abajo de `y - 20`.
const TW_MUZZLE: f32 = 391.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Arms {
    pub kind: u8,
    /// 0 espera, luego los pasos de cada ataque.
    pub step: u8,
    pub t: u32,
    pub x: f32,
    pub y: f32,
    next: u8,
}

impl Arms {
    /// Caja solida de los brazos, si ahora lastima.
    pub fn hurt_box(&self) -> Option<(f32, f32, f32, f32)> {
        (self.kind == TWISTY && self.step > 0).then_some((self.x - 18.0, self.y - 22.0, 539.0, 71.0))
    }

    /// El iman tira mientras esta quieto arriba.
    #[allow(dead_code)] // lo usa `plane::step_plane`
    pub fn pulling(&self) -> bool {
        self.kind == MAGNET && self.step == 3
    }

    /// `ExitCurrentAttacks`: si estaban fuera se retiran; si no, ya no salen.
    pub fn leave(&mut self) {
        match (self.kind, self.step) {
            (TWISTY, 1..=4) => self.goto(5),
            (MAGNET, 2 | 3) => {
                (self.x, self.y) = MAG_TO;
                self.goto(4);
            }
            (_, 4 | 5) => {}
            _ => *self = Arms::default(),
        }
    }

    fn goto(&mut self, step: u8) {
        self.step = step;
        self.t = 0;
    }
}

impl RobotState {
    pub(super) fn step_arms(&mut self, state: &mut GameState) {
        if self.giant.chest_hp > 0.0 || self.frame < self.giant.chest_dead_at + APPEAR {
            return;
        }
        if self.stage != GIANT && self.arms.kind == OFF {
            return;
        }
        let p = self.props();
        if self.arms.t == 0 && self.arms.kind == OFF {
            // tipo inicial al azar; la cadena alterna ("T,M" o "M,T"; Simple solo iman)
            self.arms.next =
                if self.difficulty == DIFF_EASY { MAGNET } else { TWISTY + rand_int(&mut state.rng, 0, 2) as u8 };
            self.arms.kind = self.arms.next;
            self.arms.t = 1;
            self.arms.y = frames_in(&mut state.rng, p.arms_delay) as f32;
            return;
        }
        self.arms.t += 1;
        match (self.arms.kind, self.arms.step) {
            // espera; `y` guarda cuanto dura
            (_, 0) if self.arms.t as f32 >= self.arms.y => {
                if self.arms.kind == MAGNET {
                    (self.arms.x, self.arms.y) = MAG_FROM;
                } else {
                    let i = rand_int(&mut state.rng, 0, 3) as usize;
                    (self.arms.x, self.arms.y) = (TW_HOME + 35.0, LEVEL_GROUND + p.twisty_y[i]);
                }
                self.arms.goto(1);
            }
            (MAGNET, _) => self.step_magnet(state),
            (TWISTY, _) => self.step_twisty(state),
            _ => {}
        }
    }

    fn step_magnet(&mut self, state: &mut GameState) {
        let p = self.props();
        let a = &mut self.arms;
        let k = (a.t as f32 / MAG_TRAVEL as f32).min(1.0);
        let lerp = |a: (f32, f32), b: (f32, f32)| (a.0 + (b.0 - a.0) * k, a.1 + (b.1 - a.1) * k);
        match a.step {
            // quieto abajo: `magnetStartDelay` + la animacion de entrada
            1 if a.t >= frames(p.magnet_start) + 143 => a.goto(2),
            2 => {
                (a.x, a.y) = lerp(MAG_FROM, MAG_TO);
                if a.t >= MAG_TRAVEL {
                    a.goto(3);
                }
            }
            3 if a.t >= frames(p.magnet_stay) + 23 => a.goto(4),
            4 => {
                (a.x, a.y) = lerp(MAG_TO, MAG_FROM);
                if a.t >= MAG_TRAVEL {
                    self.next_arms(state);
                }
            }
            _ => {}
        }
    }

    fn step_twisty(&mut self, state: &mut GameState) {
        let p = self.props();
        let speed = p.twisty_speed / 60.0;
        let dead = self.giant.parts_broken();
        let a = &mut self.arms;
        match a.step {
            1 => {
                a.x = (a.x + TW_ENTER_STEP).min(TW_WARN_X);
                if a.x >= TW_WARN_X {
                    a.goto(2);
                }
            }
            2 if a.t >= frames(p.twisty_warning) => a.goto(3),
            3 => {
                a.x = (a.x + speed).min(TW_MAX_X);
                if a.x >= TW_MAX_X {
                    a.goto(4);
                }
            }
            4 if a.t >= frames(p.twisty_stay) => a.goto(5),
            5 => {
                a.x -= speed * if dead { 2.0 } else { 1.0 };
                let (x, y, t) = (a.x, a.y - 20.0, a.t);
                if x <= TW_HOME {
                    self.next_arms(state);
                } else if t >= TW_SHOT_FIRST && (t - TW_SHOT_FIRST).is_multiple_of(TW_SHOT_EVERY) {
                    self.spawn_shot(foes::TWISTY_SHOT, x + TW_MUZZLE, y + 100.0, 90.0, p.twisty_bullet);
                    self.spawn_shot(foes::TWISTY_SHOT, x + TW_MUZZLE, y - 100.0, -90.0, p.twisty_bullet);
                }
            }
            _ => {}
        }
    }

    fn next_arms(&mut self, state: &mut GameState) {
        if self.stage != GIANT {
            self.arms = Arms::default();
            return;
        }
        let p = self.props();
        self.arms.next = if self.difficulty == DIFF_EASY || self.arms.next == TWISTY { MAGNET } else { TWISTY };
        self.arms.kind = self.arms.next;
        self.arms.goto(0);
        self.arms.t = 1;
        self.arms.y = frames_in(&mut state.rng, p.arms_delay) as f32;
    }
}
