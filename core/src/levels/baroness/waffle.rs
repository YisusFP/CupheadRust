//! `BaronessLevelWaffle`: gira alrededor de un pivote que va y viene; cada tanto se parte en dos tandas de cuatro trozos.
use super::anim::{CLIP_FRAME, WaffleClip};
use super::boxes::{BoxList, rect};
use super::*;

/// `loopSize`.
const LOOP: f32 = 200.0;
/// `movementSpeed`: radianes por segundo al girar (y por 300 al entrar).
const SPIN: f32 = 1.8;
/// `anticipation` mas el evento `switchAnimation` de `waffle_explode`.
const WINDUP: f32 = 1.1;
/// `explodeSpeed` 3 y `explodeReturnSpeed` 4: `t` avanza una vez por trozo, o sea 4 veces por cuadro.
const EXPLODE_SECS: f32 = 3.0;
const RETURN_SECS: f32 = 4.0;
const OUT_SECS: f32 = EXPLODE_SECS / 4.0;
const BACK_SECS: f32 = RETURN_SECS / 2.0 / 4.0;
/// Tras juntarse se queda quieto (`waffle_return`; 212724 y 213038: 39 cuadros).
const RECOVER: f32 = 39.0 / 60.0;
/// Clip `waffle_turn`: el espejo llega 23 cuadros despues de cruzar la altura del pivote (213136 f212 -> f235).
const FLIP_DELAY: f32 = 23.0 / 60.0;

/// Clip `waffle_turn`.
const TURN_LEN: f32 = 10.0 * CLIP_FRAME;

/// Direccion de cada trozo (4 en diagonal y 4 rectos) y su caja: (desplazamiento, tamano).
const DIRS: [(f32, f32); 8] =
    [(-1.0, 1.0), (1.0, 1.0), (-1.0, -1.0), (1.0, -1.0), (0.0, 1.0), (-1.0, 0.0), (1.0, 0.0), (0.0, -1.0)];
const PIECES: [(f32, f32, f32, f32); 8] = [
    (-86.6, 73.4, 60.0, 64.5),
    (104.9, 67.5, 58.5, 72.2),
    (-92.8, -106.4, 68.0, 66.0),
    (100.9, -116.9, 64.0, 59.0),
    (8.6, 75.5, 66.0, 70.0),
    (-97.2, -19.9, 73.5, 73.0),
    (107.4, -25.6, 71.6, 68.0),
    (1.15, -114.4, 70.0, 69.0),
];

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Mode {
    Enter,
    Move,
    Attack,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Waffle {
    pub x: f32,
    pub y: f32,
    pub mode: Mode,
    pub t: f32,
    angle: f32,
    spin: f32,
    pivot_x: f32,
    pivot_left: bool,
    wait: f32,
    diag_first: bool,
    /// 1 como sale; -1 espejado. `flip` es lo que falta para espejarse (0 = nada).
    pub face: f32,
    flip: f32,
    /// Segundos desde que empezo a darse la vuelta.
    turn_t: f32,
    /// Segundos desde que salio.
    age: f32,
    below: bool,
    /// La ruta que sale por abajo ignora su primer cruce.
    skip_turn: bool,
    /// Posicion local de cada trozo y cuales estan activos (un bit por tanda).
    pub local: [(f32, f32); 8],
    pub active: u8,
}

impl Waffle {
    pub fn new(rng: &mut u32) -> Self {
        let path_a = rand_bool(rng);
        let (angle, spin) = if path_a { (-core::f32::consts::FRAC_PI_2, SPIN) } else { (core::f32::consts::PI, -SPIN) };
        Waffle {
            x: EMERGE.0,
            y: EMERGE.1,
            mode: Mode::Enter,
            t: 0.0,
            angle,
            spin,
            pivot_x: PIVOT.0,
            pivot_left: false,
            wait: 0.0,
            diag_first: false,
            face: 1.0,
            flip: 0.0,
            turn_t: TURN_LEN,
            age: 0.0,
            below: !path_a,
            skip_turn: !path_a,
            local: [(0.0, 0.0); 8],
            active: 0,
        }
    }

    fn orbit(&self) -> (f32, f32) {
        (self.pivot_x - sinf(self.angle) * LOOP, PIVOT.1 + cosf(self.angle) * LOOP)
    }

    fn rest(&mut self, p: &props::Waffle, rng: &mut u32) {
        self.mode = Mode::Move;
        self.t = 0.0;
        self.wait = rand_range(rng, p.attack_delay.0, p.attack_delay.1);
    }

    pub fn step(&mut self, p: &props::Waffle, rng: &mut u32, dt: f32) {
        self.t += dt;
        self.age += dt;
        self.turn_t += dt;
        if self.flip > 0.0 {
            self.flip -= dt;
            if self.flip <= 0.001 {
                (self.face, self.flip) = (-self.face, 0.0);
            }
        }
        match self.mode {
            Mode::Enter => {
                let (tx, ty) = self.orbit();
                let (dx, dy) = (tx - self.x, ty - self.y);
                let step = SPIN * 300.0 * dt;
                if dx * dx + dy * dy <= step * step {
                    (self.x, self.y) = (tx, ty);
                    self.rest(p, rng);
                } else {
                    let (ux, uy) = unit_to(self.x, self.y, tx, ty);
                    self.x += ux * step;
                    self.y += uy * step;
                }
            }
            Mode::Move => {
                let goal = PIVOT.0 + if self.pivot_left { -p.pivot_move } else { p.pivot_move };
                let step = p.x_speed * dt;
                if (goal - self.pivot_x).abs() <= step {
                    self.pivot_x = goal;
                    self.pivot_left = !self.pivot_left;
                } else {
                    self.pivot_x += if goal > self.pivot_x { step } else { -step };
                }
                self.angle += self.spin * dt;
                (self.x, self.y) = self.orbit();
                self.check_turn();
                if self.t >= self.wait {
                    self.mode = Mode::Attack;
                    self.t = 0.0;
                    self.diag_first = rand_bool(rng);
                }
            }
            Mode::Attack => self.step_attack(p, rng, dt),
        }
    }

    fn check_turn(&mut self) {
        let below = match self.y - PIVOT.1 {
            d if d < -1.0 => true,
            d if d > 1.0 => false,
            _ => self.below,
        };
        if below != self.below && !core::mem::take(&mut self.skip_turn) {
            self.flip = FLIP_DELAY;
            self.turn_t = 0.0;
        }
        self.below = below;
    }

    /// Los trozos ya volvieron y el cuerpo vuelve a tener caja.
    fn whole(&self, p: &props::Waffle) -> bool {
        self.mode != Mode::Attack || self.t >= WINDUP + p.explode_two + OUT_SECS + BACK_SECS
    }

    fn step_attack(&mut self, p: &props::Waffle, rng: &mut u32, dt: f32) {
        self.active = 0;
        let first = if self.diag_first { 0 } else { 4 };
        for (set, delay) in [(first, 0.0), (4 - first, p.explode_two)] {
            let t = self.t - WINDUP - delay;
            if !(0.0..OUT_SECS + BACK_SECS).contains(&t) {
                for l in &mut self.local[set..set + 4] {
                    *l = (0.0, 0.0);
                }
                continue;
            }
            self.active |= 1 << (set / 4);
            for (j, i) in (set..set + 4).enumerate() {
                let (dx, dy) = DIRS[i];
                if t < OUT_SECS {
                    let sub = (t * 4.0 + j as f32 * dt).min(EXPLODE_SECS);
                    let k = Ease::OutSine.apply(sub / EXPLODE_SECS) * p.distance;
                    self.local[i] = (dx * k, dy * k);
                } else {
                    let sub = ((t - OUT_SECS) * 4.0 + j as f32 * dt).min(RETURN_SECS);
                    let k = 1.0 - cosf(sub / RETURN_SECS * core::f32::consts::FRAC_PI_2);
                    let (lx, ly) = self.local[i];
                    self.local[i] = (lx * (1.0 - k), ly * (1.0 - k));
                }
            }
        }
        if self.t >= WINDUP + p.explode_two + OUT_SECS + BACK_SECS + RECOVER {
            self.rest(p, rng);
        }
    }

    #[cfg(test)]
    pub(super) fn pivot_x(&self) -> f32 {
        self.pivot_x
    }

    /// El clip en curso y sus segundos. Los trozos (`local`) solo se dibujan sueltos en `Apart`.
    pub fn anim(&self, p: &props::Waffle) -> (WaffleClip, f32) {
        let apart = WINDUP + p.explode_two + OUT_SECS + BACK_SECS;
        match self.mode {
            Mode::Attack if self.t < WINDUP => (WaffleClip::Tuck, self.t),
            Mode::Attack if self.t < apart => (WaffleClip::Apart, self.t - WINDUP),
            Mode::Attack => (WaffleClip::Return, self.t - apart),
            _ if self.turn_t < TURN_LEN => (WaffleClip::Turn, self.turn_t),
            _ => (WaffleClip::Flap, self.age),
        }
    }

    /// Los trozos que ahora mismo estan fuera: (indice, caja).
    pub fn pieces(&self) -> impl Iterator<Item = (usize, super::super::hitbox::PlacedBox)> + '_ {
        (0..8).filter(|i| self.active & (1 << (i / 4)) != 0).map(|i| {
            let (ox, oy, w, h) = PIECES[i];
            let (lx, ly) = self.local[i];
            (i, rect(self.x + (lx + ox) * self.face, self.y + ly + oy, w, h, HitRole::Both))
        })
    }

    pub fn boxes(&self, p: &props::Waffle, out: &mut BoxList) {
        if self.whole(p) {
            out.push(rect(self.x - 10.3 * self.face, self.y - 23.56, 157.9, 186.6, HitRole::Both));
        }
        out.push(rect(self.x, self.y - 29.0, 97.0, 80.4, HitRole::Hurt));
        for (_, b) in self.pieces() {
            out.push(b);
        }
    }
}
