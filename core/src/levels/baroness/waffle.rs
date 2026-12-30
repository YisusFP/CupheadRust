//! `BaronessLevelWaffle`: gira alrededor de un pivote que va y viene; cada tanto se parte en dos tandas de cuatro trozos.
use super::anim::{CLIP_FRAME, WaffleClip};
use super::boxes::{BoxList, rect};
use super::*;

/// `loopSize`.
const LOOP: f32 = 200.0;
/// `movementSpeed`: radianes por segundo al girar (y por 300 al entrar).
const SPIN: f32 = 1.8;
/// El ataque, en cuadros desde el ultimo que se mueve (10 ataques en 212724, 212818, 213038 y 213136, todos iguales):
/// los trozos salen con el evento `switchAnimation` de `waffle_explode` (cuadro 66), van 46 cuadros y vuelven en 31.
/// `explodeSpeed` 3 y `explodeReturnSpeed` 4: `t` avanza una vez por trozo, o sea 4 veces por cuadro.
const SPLIT_AT: i32 = 66;
const OUT_FRAMES: i32 = 46;
const BACK_FRAMES: i32 = 31;
const EXPLODE_SECS: f32 = 3.0;
const RETURN_SECS: f32 = 4.0;
/// `anticipation`: desde ahi cuenta `explodeTwoDuration`.
const ANTICIPATION: f32 = 60.0;
/// El cuerpo vuelve a tener caja un cuadro despues que el ultimo trozo, y `waffle_return` dura 40 mas.
const WHOLE_AFTER: i32 = 1;
const RETURN_FRAMES: i32 = 40;

/// `waffle_flap_start` (4 cuadros a 24 por segundo), `waffle_flap` (1) y `waffle_flap_end` (4), en bucle. El giro solo
/// empieza en `waffle_flap`: con el bool `Turn` puesto, el waffle termina de subir las alas y se da la vuelta.
const FLAP_LAP: f32 = 9.0 * CLIP_FRAME;
const FLAP_AT: f32 = 4.0 * CLIP_FRAME;
const FLAP_END_AT: f32 = 5.0 * CLIP_FRAME;
/// `waffle_turn` y su evento `Turn`.
const TURN_LEN: f32 = 10.0 * CLIP_FRAME;
const TURN_FLIP: f32 = 9.0 * CLIP_FRAME;
const FLAP_LEAD: f32 = 0.25 / 60.0;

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

/// El `Animator` mientras vuela.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
struct Wings {
    /// Segundos dentro de la vuelta del aleteo, o del giro si `turning`.
    t: f32,
    turning: bool,
    /// Ya paso el evento `Turn` de este giro.
    flipped: bool,
    /// El bool `Turn`: pidio darse la vuelta y aun no acaba.
    wants: bool,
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
    pub(super) wait: f32,
    /// Cuadros del ataque en curso.
    frame: i32,
    diag_first: bool,
    /// 1 como sale; -1 espejado.
    pub face: f32,
    wings: Wings,
    /// `onBottom`.
    below: bool,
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
            frame: 0,
            diag_first: false,
            face: 1.0,
            wings: Wings { t: FLAP_LEAD, turning: false, flipped: false, wants: false },
            below: false,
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

    /// `held`: un golpe de super lo tiene parado (`hitPauseCoefficient` y el Animator).
    pub fn step(&mut self, p: &props::Waffle, held: bool, rng: &mut u32, dt: f32) {
        self.t += dt;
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
                if !held {
                    self.step_pivot(p, dt);
                    self.angle += self.spin * dt;
                    (self.x, self.y) = self.orbit();
                }
                self.check_turn();
                if self.t >= self.wait {
                    self.mode = Mode::Attack;
                    (self.t, self.frame) = (0.0, 0);
                    self.diag_first = rand_bool(rng);
                    // `Play("Waffle_Tuck_Start")` corta el giro: si no llego al evento, se queda como estaba
                    self.wings = Wings { t: 0.0, turning: false, flipped: false, wants: false };
                }
            }
            Mode::Attack => self.step_attack(p, held, rng, dt),
        }
        // el Animator avanza despues de las corrutinas
        if self.mode != Mode::Attack && !held {
            self.flap(dt);
        }
    }

    /// `MovePivot`: al llegar a un extremo se queda ahi un cuadro antes de volver.
    fn step_pivot(&mut self, p: &props::Waffle, dt: f32) {
        let goal = PIVOT.0 + if self.pivot_left { -p.pivot_move } else { p.pivot_move };
        if self.pivot_x == goal {
            self.pivot_left = !self.pivot_left;
            return;
        }
        let step = p.x_speed * dt;
        self.pivot_x += (goal - self.pivot_x).clamp(-step, step);
        if (goal - self.pivot_x).abs() < 1e-3 {
            self.pivot_x = goal;
        }
    }

    fn flap(&mut self, dt: f32) {
        let w = &mut self.wings;
        let before = w.t;
        w.t += dt;
        if w.turning {
            if !w.flipped && w.t >= TURN_FLIP {
                (self.face, w.flipped) = (-self.face, true);
            }
            if w.t >= TURN_LEN {
                // sale a `waffle_flap`
                *w = Wings { t: FLAP_AT + (w.t - TURN_LEN), turning: false, flipped: false, wants: false };
            }
            return;
        }
        if w.wants && (FLAP_AT..FLAP_END_AT).contains(&before) {
            *w = Wings { t: 0.0, turning: true, ..*w };
        } else if w.t >= FLAP_LAP {
            w.t -= FLAP_LAP;
        }
    }

    /// `CheckIfTurn`: pide el giro al cruzar la altura del pivote; mientras gira no mira.
    fn check_turn(&mut self) {
        if self.wings.wants {
            return;
        }
        let below = self.y < PIVOT.1;
        self.wings.wants = below != self.below;
        self.below = below;
    }

    /// Cuando sale la segunda tanda: `explodeTwoDuration` despues de `anticipation`, nunca antes que la primera.
    fn second_at(p: &props::Waffle) -> i32 {
        SPLIT_AT.max((ANTICIPATION + p.explode_two * 60.0) as i32 + 1)
    }

    /// Cuadro del ataque en el que se junta todo.
    fn whole_at(p: &props::Waffle) -> i32 {
        Self::second_at(p) + OUT_FRAMES + BACK_FRAMES + WHOLE_AFTER
    }

    /// Los trozos ya volvieron y el cuerpo vuelve a tener caja.
    fn whole(&self, p: &props::Waffle) -> bool {
        self.mode != Mode::Attack || self.frame >= Self::whole_at(p)
    }

    fn step_attack(&mut self, p: &props::Waffle, held: bool, rng: &mut u32, dt: f32) {
        self.frame += 1;
        self.active = 0;
        let first = if self.diag_first { 0 } else { 4 };
        for (set, from) in [(first, SPLIT_AT), (4 - first, Self::second_at(p))] {
            let n = self.frame - from;
            if !(0..OUT_FRAMES + BACK_FRAMES).contains(&n) {
                for l in &mut self.local[set..set + 4] {
                    *l = (0.0, 0.0);
                }
                continue;
            }
            self.active |= 1 << (set / 4);
            for (j, i) in (set..set + 4).enumerate() {
                let (dx, dy) = DIRS[i];
                let sub = |n: i32| (4 * n + j as i32 + 1) as f32 * dt;
                if n < OUT_FRAMES {
                    // `Lerp(..., num * pauseValue)`: con la pausa vuelven al centro
                    let k = if held { 0.0 } else { Ease::OutSine.apply((sub(n) / EXPLODE_SECS).min(1.0)) * p.distance };
                    self.local[i] = (dx * k, dy * k);
                } else if !held {
                    let k = 1.0 - cosf(sub(n - OUT_FRAMES) / RETURN_SECS * core::f32::consts::FRAC_PI_2);
                    let (lx, ly) = self.local[i];
                    self.local[i] = (lx * (1.0 - k), ly * (1.0 - k));
                }
            }
        }
        if self.frame >= Self::whole_at(p) + RETURN_FRAMES - 1 {
            self.rest(p, rng);
            // `waffle_return` sale a `waffle_flap`
            self.wings.t = FLAP_AT;
        }
    }

    /// Cuadros que lleva fuera cada tanda (diagonales y rectos); 0 = dentro.
    pub fn away(&self, p: &props::Waffle) -> [u8; 2] {
        let first = if self.diag_first { 0 } else { 1 };
        core::array::from_fn(|set| {
            let from = if set == first { SPLIT_AT } else { Self::second_at(p) };
            if self.active & (1 << set) != 0 { (self.frame - from + 1) as u8 } else { 0 }
        })
    }

    #[cfg(test)]
    pub(super) fn pivot_x(&self) -> f32 {
        self.pivot_x
    }

    /// El clip en curso y sus segundos. Los trozos (`local`) solo se dibujan sueltos en `Apart`.
    pub fn anim(&self, p: &props::Waffle) -> (WaffleClip, f32) {
        let since = |f: i32| (self.frame - f) as f32 / 60.0;
        match self.mode {
            Mode::Attack if self.frame < SPLIT_AT => (WaffleClip::Tuck, since(0)),
            Mode::Attack if self.frame < Self::whole_at(p) => (WaffleClip::Apart, since(SPLIT_AT)),
            Mode::Attack => (WaffleClip::Return, since(Self::whole_at(p))),
            _ if self.wings.turning => (WaffleClip::Turn, self.wings.t),
            _ => (WaffleClip::Flap, self.wings.t),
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
