//! Brazos secundarios (tras romper el pecho): retorcidos que disparan arriba y abajo, e iman
//! (`RobotLevelRobotChest.cs`, `RobotLevelSecondaryArms.cs`; tiempos de la traza 232817).
use super::*;

pub const OFF: u8 = 0;
pub const TWISTY: u8 = 1;
pub const MAGNET: u8 = 2;

/// Pecho roto -> primer ataque, sin sorteo: los brazos nuevos se estiran y pasan 1.5 s (trazas: 239 y 240).
const FIRST: u32 = 240;
/// Iman: `MagnetStartRoot`, `MagnetEndRoot` y 1.8 s de viaje.
const MAG_FROM: (f32, f32) = (-230.0, -834.0);
const MAG_TO: (f32, f32) = (-387.0, -76.0);
const MAG_TRAVEL: u32 = 108;
/// `robot_magnet_arms_start`: no sube hasta que acaba ese sonido.
const MAG_SOUND: u32 = 130;
/// Hacia donde tira, desde su `transform` (hijo 1; ajustado con 166 empujones de las trazas, error medio 0.07 grados).
const MAG_PULL: (f32, f32) = (-75.0, 64.1);
/// Tras tirar, el iman acaba su vuelta de medio segundo antes de bajar.
const MAG_LOOP: i32 = 30;
/// Retorcidos: origen, `warningArmsMoveAmount` y tope del avance (3/4 de su dibujo).
const TW_HOME: f32 = -1248.0;
const TW_WARN_X: f32 = TW_HOME + 210.0;
const TW_MAX_X: f32 = -309.0;
/// Una pareja de balas cada 41 cuadros mientras retrocede; la vuelta empieza donde vaya el reloj del pecho.
const TW_SHOT_FIRST: u32 = 11;
const TW_SHOT_EVERY: u32 = 41;
/// Las balas salen 391 px delante del brazo, a 100 px arriba y abajo de `y - 20`.
const TW_MUZZLE: f32 = 391.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Arms {
    pub kind: u8,
    /// 0 espera, luego los pasos de cada ataque. Iman: 1 abajo, 2 sube, 3 tira, 4 baja, 6 acaba su vuelta para irse.
    pub step: u8,
    pub t: u32,
    pub x: f32,
    pub y: f32,
    /// De donde baja el iman.
    from: (f32, f32),
    /// Cuadros que dura el paso actual, cuando se sortea.
    wait: u32,
    /// Altura de los retorcidos: empieza al azar y va en orden (`twistyArmsPositionIndex`).
    row: u8,
    /// El collider de los retorcidos se enciende al cruzar, no durante el aviso.
    solid: bool,
}

impl Arms {
    /// Caja solida de los brazos, si ahora lastima.
    pub fn hurt_box(&self) -> Option<(f32, f32, f32, f32)> {
        (self.kind == TWISTY && self.solid).then_some((self.x - 18.0, self.y - 22.0, 539.0, 71.0))
    }

    /// Punto hacia el que tira el iman en este cuadro. `magnetArmsIntro_cr` pone la fuerza un cuadro si y otro no.
    pub fn pull(&self, p: &Props) -> Option<(f32, f32)> {
        let on = self.kind == MAGNET && self.step == 3 && self.t < frames(p.magnet_stay) && self.t.is_multiple_of(2);
        on.then_some((self.x + MAG_PULL.0, self.y + MAG_PULL.1))
    }

    /// `ExitCurrentAttacks`: si el ataque ya habia empezado se retiran; si no, ya no salen. `easy`: el K.O. de Simple
    /// (`isPermaDeath`).
    pub fn leave(&mut self, easy: bool, rng: &mut u32) {
        match (self.kind, self.step) {
            (TWISTY, 1..=4) => self.retreat(rng),
            // acaba su vuelta de medio segundo y baja desde arriba aunque aun no hubiera salido (232817: el corazon cae en
            // 2607 con el iman abajo, y en 2629 aparece en su sitio y se va); en Simple, desde donde este
            (MAGNET, 1..=3) => {
                self.from = if easy { (self.x, self.y) } else { MAG_TO };
                self.wait = rand_int(rng, 0, MAG_LOOP) as u32;
                self.goto(6);
            }
            (_, 4 | 5) => {}
            _ => *self = Arms::default(),
        }
    }

    fn retreat(&mut self, rng: &mut u32) {
        self.goto(5);
        self.t = rand_int(rng, 0, TW_SHOT_EVERY as i32) as u32;
    }

    #[cfg(test)]
    pub fn hold_for_test(&mut self, wait: u32) {
        self.wait = wait;
    }

    fn goto(&mut self, step: u8) {
        self.step = step;
        self.t = 0;
    }
}

impl RobotState {
    pub(super) fn step_arms(&mut self, state: &mut GameState) {
        if self.giant.chest_hp > 0.0 || ((self.stage != GIANT || self.life.dead) && self.arms.kind == OFF) {
            return;
        }
        let p = self.props();
        if self.arms.kind == OFF {
            // tipo inicial al azar; la cadena alterna ("T,M" o "M,T"; Simple solo iman)
            self.arms.kind =
                if self.difficulty == DIFF_EASY { MAGNET } else { TWISTY + rand_int(&mut state.rng, 0, 2) as u8 };
            self.arms.row = rand_int(&mut state.rng, 0, p.twisty_y.len() as i32) as u8;
            self.arms.wait = FIRST;
        }
        self.arms.t += 1;
        match (self.arms.kind, self.arms.step) {
            (_, 0) => {
                if self.arms.t >= self.arms.wait {
                    let row = self.arms.row as usize;
                    (self.arms.x, self.arms.y) =
                        if self.arms.kind == MAGNET { MAG_FROM } else { (TW_HOME, LEVEL_GROUND + p.twisty_y[row]) };
                    self.arms.goto(1);
                }
            }
            (MAGNET, _) => self.step_magnet(state),
            _ => self.step_twisty(state),
        }
    }

    fn step_magnet(&mut self, state: &mut GameState) {
        let p = self.props();
        let a = &mut self.arms;
        let k = (a.t as f32 / MAG_TRAVEL as f32).min(1.0);
        let lerp = |a: (f32, f32), b: (f32, f32)| (a.0 + (b.0 - a.0) * k, a.1 + (b.1 - a.1) * k);
        match a.step {
            // quieto abajo: `magnetStartDelay` y lo que dura el sonido
            1 if a.t >= frames(p.magnet_start) + MAG_SOUND => a.goto(2),
            2 => {
                (a.x, a.y) = lerp(MAG_FROM, MAG_TO);
                if a.t >= MAG_TRAVEL {
                    a.goto(3);
                    a.wait = frames(p.magnet_stay) + 1 + rand_int(&mut state.rng, 0, MAG_LOOP) as u32;
                }
            }
            3 if a.t >= a.wait => {
                a.from = MAG_TO;
                a.goto(4);
            }
            6 if a.t >= a.wait => {
                (a.x, a.y) = a.from;
                a.goto(4);
            }
            4 => {
                (a.x, a.y) = lerp(a.from, MAG_FROM);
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
        let a = &mut self.arms;
        match a.step {
            1 => {
                a.x += speed;
                if a.x >= TW_WARN_X {
                    a.goto(2);
                }
            }
            2 if a.t >= frames(p.twisty_warning) => {
                a.solid = true;
                a.goto(3);
            }
            3 => {
                a.x = (a.x + speed).min(TW_MAX_X);
                if a.x >= TW_MAX_X {
                    a.goto(4);
                }
            }
            4 if a.t >= frames(p.twisty_stay) => a.retreat(&mut state.rng),
            5 => {
                a.x -= speed; // el doble solo con `isPermaDeath`, en Simple, que no los tiene
                let (x, y, t) = (a.x, a.y - 20.0, a.t);
                if x <= TW_HOME {
                    a.solid = false;
                    a.row = (a.row + 1) % p.twisty_y.len() as u8;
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
        if self.stage != GIANT || self.life.dead {
            self.arms = Arms::default();
            return;
        }
        let p = self.props();
        self.arms.kind = if self.difficulty == DIFF_EASY || self.arms.kind == TWISTY { MAGNET } else { TWISTY };
        self.arms.goto(0);
        self.arms.wait = frames_in(&mut state.rng, p.arms_delay);
    }
}
