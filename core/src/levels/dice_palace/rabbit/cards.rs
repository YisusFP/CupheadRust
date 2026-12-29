//! `DicePalaceRabbitLevelMagic`: las nueve cartas. Aparecen temblando y sin collider; al activarse vuelven a su sitio y cruzan
//! la pantalla de abajo arriba o al reves.
use super::props::CARDS_Y_OFFSET;
use super::*;

/// `CircleCollider2D` de `Rabbit_Magic`: desplazamiento y radio.
const OFFSET: (f32, f32) = (-0.37, 1.76);
pub const CARD_R: f32 = 32.0;
/// Media pantalla: nacen a `yOffset` de un borde y mueren al pasar el otro.
const EDGE: f32 = 360.0;
/// `IdleSpeed` y lo que dura cada temblor.
const SHIVER: (f32, f32) = (10.0, 0.1);
/// Cuadros (24 por segundo) de los clips de espera y de ataque.
const FRAMES: [f32; 2] = [16.0, 6.0];

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub enum Stage {
    #[default]
    Off,
    /// `wait_activation_cr`.
    Shiver,
    /// `move_cr`.
    Fly,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Card {
    pub x: f32,
    pub y: f32,
    home: (f32, f32),
    dir: (f32, f32),
    /// Lo que lleva del temblor en curso.
    progress: f32,
    pub alpha: f32,
    /// `AppearTime`.
    fade: f32,
    /// Segundos en el clip (sin `CycleOffset`).
    pub t: f32,
    pub stage: Stage,
    /// Baja (`isMagicParryTop`).
    down: bool,
    pub pink: bool,
    /// 0 a 2, solo de las que no son rosas.
    pub suit: u8,
    /// Su clip va media vuelta adelantado (`CycleOffset`).
    pub half: bool,
    /// Ya esta en el clip de ataque: cambia al acabar la vuelta.
    pub attacking: bool,
}

impl Card {
    pub fn new(x: f32, top: bool, pink: bool, suit: u8, half: bool, fade: f32) -> Card {
        let y = if top { EDGE - CARDS_Y_OFFSET } else { CARDS_Y_OFFSET - EDGE };
        // las que no son rosas pasan antes un cuadro por `NoParry`
        let t = if pink { -UNITY_DT } else { -2.0 * UNITY_DT };
        Card {
            x,
            y,
            home: (x, y),
            progress: SHIVER.1 + 1.0, // el primer paso ya elige rumbo
            fade,
            t,
            stage: Stage::Shiver,
            down: top,
            pink,
            suit,
            half,
            ..Card::default()
        }
    }

    /// `ActivateOrb` y `Move`; el primer paso lo da `step` en este mismo cuadro.
    pub fn launch(&mut self) {
        if self.stage == Stage::Shiver {
            (self.x, self.y) = self.home;
            (self.stage, self.alpha) = (Stage::Fly, 1.0);
        }
    }

    /// Centro del collider, si esta encendido.
    pub fn center(&self) -> Option<(f32, f32)> {
        (self.stage == Stage::Fly).then_some((self.x + OFFSET.0, self.y + OFFSET.1))
    }

    pub fn step(&mut self, speed: f32, rng: &mut u32, dt: f32) {
        match self.stage {
            Stage::Off => return,
            Stage::Shiver => self.shiver(rng, dt),
            Stage::Fly => {
                let way = if self.down { -1.0 } else { 1.0 };
                if self.y * way >= EDGE {
                    self.stage = Stage::Off;
                    return;
                }
                self.y += way * speed * dt;
            }
        }
        self.alpha = (self.alpha + dt / self.fade).min(1.0);
        let clip = FRAMES[self.attacking as usize] / 24.0;
        if self.t < 0.0 {
            self.t = (self.t + dt).min(0.0);
        } else if let Some(rest) = lap(&mut self.t, dt, clip) {
            if self.stage == Stage::Fly && !self.attacking {
                (self.attacking, self.t) = (true, rest);
            }
        }
    }

    /// Tiembla hacia un `Random.Range(-1, 1)` entero (-1 o 0) por eje; entre un temblor y otro se queda quieta un cuadro.
    fn shiver(&mut self, rng: &mut u32, dt: f32) {
        if self.progress > SHIVER.1 + 0.5 {
            let (dx, dy) = (-(rand_bool(rng) as u8 as f32), -(rand_bool(rng) as u8 as f32));
            let unit = if dx * dy != 0.0 { core::f32::consts::FRAC_1_SQRT_2 } else { 1.0 };
            self.dir = (dx * unit * SHIVER.0, dy * unit * SHIVER.0);
            self.progress = 0.0;
        }
        if self.progress < SHIVER.1 {
            self.x += self.dir.0 * dt;
            self.y += self.dir.1 * dt;
            self.progress += dt;
        } else {
            self.progress = SHIVER.1 + 1.0;
        }
    }
}
