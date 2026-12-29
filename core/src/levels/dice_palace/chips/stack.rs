//! `DicePalaceChipsLevelChips`: la pila de ocho fichas (la primera es la cabeza). `think` es la corrutina `chipAttack_cr`;
//! `spin` y `fly`, las `rotate_chips_cr` y `moveChip_cr` que lanza, que en Unity corren antes que ella en cada cuadro.
use super::anim::{CLOSE, OPEN};
use super::props::{FIRST_DELAY, SPEED, members};
use super::*;
use crate::math::{cosf, sinf};

pub const N: usize = 8;
/// Sitio de cada ficha en la escena: `startPosition`.
pub const HOME: [(f32, f32); N] = [
    (324.0, 148.0),
    (324.0, -42.4),
    (328.0, -82.8),
    (328.1, -118.7),
    (322.5, -151.4),
    (326.6, -185.3),
    (328.0, -222.9),
    (331.0, -259.8),
];
/// Giro con el que estan guardadas en la escena, hasta que la pila se abre por primera vez.
const TILT: [f32; N] = [0.0, 0.0, -5.8244, -7.6204, -7.6214, 0.0, 0.0, 0.0];
/// `leftScreenXPos` y `rightScreenXPos`.
const EDGE: f32 = 540.0;

/// Ancho y alto del sprite sin girar (`_av.jsonl`): los 24 cuadros de la cabeza miden lo mismo, y los 12 de las fichas tambien.
/// `Renderer.bounds.size.y` solo cambia con el giro.
pub const HEAD_SPRITE: (f32, f32) = (535.0, 403.0);
pub const CHIP_SPRITE: (f32, f32) = (200.0, 83.0);

/// Cuadros que tarda en abrirse (1,5 s) y en cerrarse (0,3 s).
const RISE: u16 = 90;
const DROP: u16 = 18;
const DEG: f32 = core::f32::consts::PI / 180.0;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// `initialAttackDelay`.
    First,
    /// Pidio `IsSpread` y espera a que empiece `Spread_Open`.
    AskOpen,
    Rise,
    /// `yield return null` antes de la primera tanda y `chipAttackDelay` entre las demas.
    Launch,
    /// `while (chipInFlight)`.
    Flying,
    Rest,
    /// Quito `IsSpread` y espera a que empiece `Spread_Close`.
    AskClose,
    Hold,
    Drop,
    Turn,
    /// `attackCycleDelay`.
    Cycle,
    /// `StopAllCoroutines`.
    Dead,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Chip {
    pub x: f32,
    pub y: f32,
    /// Giro en grados.
    pub turn: f32,
    /// `rotationSpeed`: el giro maximo, 5 o -5.
    pub sway: f32,
    from: f32,
    to: f32,
    /// Cuadros de vuelo.
    ticks: u8,
    pub flying: bool,
    /// `lastChipOfCycle`.
    last: bool,
}

impl Chip {
    /// Un paso de `moveChip_cr`. Devuelve `true` al llegar.
    fn fly(&mut self, held: bool) -> bool {
        let done = self.ticks as f32 * UNITY_DT * SPEED;
        if done < 1.0 {
            self.x = self.from + (self.to - self.from) * done;
            self.ticks += !held as u8;
            return false;
        }
        (self.x, self.flying) = (self.to, false);
        true
    }

    /// Alto de una caja de `(w, h)` con el giro de la ficha.
    pub fn tall(&self, (w, h): (f32, f32)) -> f32 {
        let a = self.turn * DEG;
        w * sinf(a).abs() + h * cosf(a).abs()
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Stack {
    pub chips: [Chip; N],
    pub step: Step,
    left: u16,
    /// Vueltas del bucle en curso.
    tick: u16,
    /// Cuadros desde que empezo a abrirse: el reloj del balanceo.
    sway_t: u16,
    /// `mainStringIndex` y la tanda que toca.
    pub set: u8,
    pub wave: u8,
    /// Hacia la derecha (`dir == 1`).
    pub right: bool,
    /// `currentlyFloating`, y si las corrutinas del balanceo siguen vivas.
    floating: bool,
    swaying: bool,
    in_flight: bool,
    /// `firstTimeMoving`: la primera pasada sale de donde esta la pila en la escena.
    first: bool,
    /// Parametro `IsSpread` del Animator.
    pub spread: bool,
}

fn lerp(a: f32, b: f32, t: f32) -> f32 {
    a + (b - a) * t
}

impl Stack {
    pub fn new(set: u8) -> Stack {
        let mut chips = [Chip::default(); N];
        for (i, c) in chips.iter_mut().enumerate() {
            (c.x, c.y, c.turn) = (HOME[i].0, HOME[i].1, TILT[i]);
        }
        Stack {
            chips,
            step: Step::First,
            left: wait_frames(FIRST_DELAY),
            tick: 0,
            sway_t: 0,
            set,
            wave: 0,
            right: false,
            floating: false,
            swaying: false,
            in_flight: false,
            first: true,
            spread: false,
        }
    }

    fn wait(&mut self, step: Step, secs: f32) {
        (self.step, self.left) = (step, wait_frames(secs));
    }

    /// `rotate_chips_cr`: sigue aunque haya pausa de golpe.
    fn sway(&mut self) {
        if !self.swaying {
            return;
        }
        self.sway_t += 1;
        let phase = sinf(self.sway_t as f32 * UNITY_DT / 0.7);
        for c in &mut self.chips {
            c.turn = if self.floating { phase * c.sway } else { 0.0 };
        }
        self.swaying = self.floating;
    }

    fn fly(&mut self, held: bool) {
        for c in self.chips.iter_mut().filter(|c| c.flying) {
            if c.fly(held) {
                // la primera que llega apaga la bandera, aunque sea de una tanda anterior y las ultimas sigan en el aire
                self.in_flight = false;
                self.first &= !c.last;
            }
        }
    }

    /// Las corrutinas de un cuadro. `held` = pausa de golpe (`animator.speed` y `hitPauseCoefficient` en 0). Devuelve `true` si
    /// sale una tanda.
    pub fn think(&mut self, p: &Props, rng: &mut u32, clip: u8, held: bool) -> bool {
        self.sway();
        self.fly(held);
        self.left = self.left.saturating_sub(1);
        let ready = self.left == 0;
        match self.step {
            Step::First if ready => self.open(rng),
            Step::AskOpen if clip == OPEN => {
                (self.step, self.tick) = (Step::Rise, 0);
                self.rise(held);
            }
            Step::Rise => self.rise(held),
            Step::Launch if ready => {
                self.launch(p);
                return true;
            }
            Step::Flying if !self.in_flight => self.wait(Step::Rest, 1.0),
            Step::Rest if ready => (self.step, self.spread) = (Step::AskClose, false),
            Step::AskClose if clip == CLOSE => self.wait(Step::Hold, 0.4),
            Step::Hold if ready => {
                (self.step, self.tick, self.floating) = (Step::Drop, 0, false);
                self.drop();
            }
            Step::Drop => self.drop(),
            Step::Turn => {
                self.set = (self.set + 1) % p.waves.len() as u8;
                (self.step, self.tick) = (Step::Cycle, 0);
                self.cycle(p, rng, held);
            }
            Step::Cycle => self.cycle(p, rng, held),
            _ => {}
        }
        false
    }

    fn open(&mut self, rng: &mut u32) {
        for c in &mut self.chips {
            c.sway = if rand_bool(rng) { 5.0 } else { -5.0 };
        }
        (self.step, self.spread) = (Step::AskOpen, true);
    }

    /// La pila se abre: cada 1/24 s las fichas se acercan a su altura desde donde esten, no desde donde empezaron.
    fn rise(&mut self, held: bool) {
        if self.tick >= RISE {
            (self.floating, self.swaying, self.sway_t) = (true, true, self.tick);
            self.sway();
            (self.step, self.wave, self.left) = (Step::Launch, 0, 1);
            return;
        }
        if held {
            return;
        }
        let near = self.tick as f32 / RISE as f32;
        let before = self.tick * 2 / 5;
        self.tick += 1;
        if self.tick * 2 / 5 == before {
            return;
        }
        // la ficha de abajo no se mueve de su sitio, asi que hace de `startPos`
        let base = self.chips[N - 1].y;
        let phase = sinf(self.tick as f32 * UNITY_DT / 0.7);
        for (i, c) in self.chips.iter_mut().enumerate() {
            let gap = if i == 0 { c.tall(HEAD_SPRITE) / 5.5 } else { c.tall(CHIP_SPRITE) / 1.7 };
            c.y = lerp(c.y, base + (N - 1 - i) as f32 * gap, near);
            c.turn = phase * c.sway;
        }
    }

    fn launch(&mut self, p: &Props) {
        let waves = p.waves[self.set as usize];
        let last = self.wave as usize + 1 >= waves.len();
        let to = if self.right { EDGE } else { -EDGE };
        let from = if self.first { HOME[0].0 } else { -to };
        for i in members(waves[self.wave as usize]) {
            let c = &mut self.chips[i];
            (c.from, c.to, c.ticks, c.flying, c.last) = (from, to, 0, true, last);
            c.fly(false);
        }
        self.in_flight = last;
        self.wave += 1;
        // `attackIndex` se sortea aqui, pero el original lo vuelve a poner en 0 antes de usarlo
        if last { self.step = Step::Flying } else { self.wait(Step::Launch, p.delay) }
    }

    /// La pila se cierra (sin escalones y sin pararse en la pausa de golpe), cada ficha 10 px mas abajo que la anterior.
    fn drop(&mut self) {
        if self.tick >= DROP {
            (self.step, self.right) = (Step::Turn, !self.right);
            return;
        }
        let near = self.tick as f32 / DROP as f32;
        self.tick += 1;
        for (i, c) in self.chips.iter_mut().enumerate() {
            c.y = lerp(c.y, HOME[i].1 - (N - 1 - i) as f32 * 10.0, near);
        }
    }

    /// `attackCycleDelay` es un `MinMax`: el original lo sortea otra vez en cada cuadro, asi que dura poco mas que el minimo.
    fn cycle(&mut self, p: &Props, rng: &mut u32, held: bool) {
        if self.tick as f32 * UNITY_DT < rand_range(rng, p.rest.0, p.rest.1) {
            self.tick += !held as u16;
        } else {
            self.open(rng);
        }
    }

    /// `FlipSprite`: deja la pila en sus alturas.
    pub fn settle(&mut self) {
        self.chips.iter_mut().zip(HOME).for_each(|(c, home)| c.y = home.1);
    }

    pub fn stop(&mut self) {
        (self.step, self.floating, self.swaying, self.spread) = (Step::Dead, false, false, true);
        self.chips.iter_mut().for_each(|c| c.flying = false);
    }

    /// Lo que Steam sorteo al abrirse.
    #[cfg(test)]
    pub fn replay_sway(&mut self, sway: [f32; N]) {
        self.chips.iter_mut().zip(sway).for_each(|(c, s)| c.sway = s);
    }
}
