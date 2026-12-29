//! `DicePalaceFlyingMemoryLevelStuffedToy`: el mono de la grua. Este archivo lo mueve (rebotes, rumbo y castigo); sus
//! disparos estan en `volley.rs` y su Animator en `anim.rs`.
//!
//! Orden de un cuadro en Unity: la fisica avisa de los choques con el sitio donde acabo el cuadro anterior, `move_cr`
//! avanza, `pick_angle_cr` elige rumbo, corren las demas corrutinas y al final el Animator.
use super::props::{BOUNCES, HALT, PUNISH, Props, RAMP};
use super::volley::Volley;
use super::*;
use crate::levels::proj::{angle_of, rotate};

pub const RADIUS: f32 = 80.0;
/// `intro_cr`: baja hasta `y` = 0 en segundo y medio.
const START: (f32, f32) = (276.0, 943.0);
const DROP: f32 = 1.5;
/// Cuadros que `intro_cr` arranca tarde: en `WALLOP!` el mono lleva 33 cerrado en A y 34 en B.
const LATE: f32 = 2.0 / 60.0;
/// Colliders `Ceiling` y `Ground` de la escena. Las paredes son las de la camara y van con ella.
const CEILING: f32 = 415.0 - 109.32 * 0.5;
const GROUND: f32 = -418.0 + 109.32 * 0.5;
const WALL: f32 = 640.0;
/// `check_boundaries_cr`.
const OUT: (f32, f32) = (1280.0, 720.0);

const ON_CEILING: u8 = 1;
const ON_GROUND: u8 = 2;
const ON_LEFT: u8 = 4;
const ON_RIGHT: u8 = 8;

/// `intro_cr`.
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Entry {
    Drop,
    /// Espera a que acabe el clip `Intro`.
    Wake,
    Playing,
}

/// `pick_angle_cr`.
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Aim {
    Watch,
    /// Fallo tocando un borde: sigue hasta despegarse.
    Clear,
    Halt,
    /// Se le acabo la espera tocando un borde.
    Leave,
}

/// `punishment_cr`.
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Fury {
    Calm,
    Faster,
    Mad,
    Slower,
}

#[derive(Clone, Copy)]
pub struct Toy {
    pub x: f32,
    pub y: f32,
    /// Donde estaba cuando corrio la fisica de este cuadro: ahi toca al avion y a las balas.
    pub body: (f32, f32),
    /// `velocity` y `transform.right`: rumbo unitario.
    pub dir: (f32, f32),
    /// `currentAngle`: rumbo del ultimo rebote.
    pub bearing: f32,
    pub speed: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    /// Triggers `Continue`, `OnNoMatch`, `OnMatch` y `OnAttack`, y el bool `OnClosing`.
    pub(super) go: bool,
    pub(super) no_match: bool,
    pub(super) matched: bool,
    pub(super) attack: bool,
    pub(super) closing: bool,
    pub entry: Entry,
    pub aim: Aim,
    pub fury: Fury,
    pub moving: bool,
    /// `state == State.Open`.
    pub open: bool,
    /// `DamageReceiver.enabled`.
    pub hurts: bool,
    /// `closed_cr` espera a `Idle_Closed` para apagarlo.
    shutting: bool,
    pub wrong: bool,
    /// `currentlyColliding`.
    pub touching: bool,
    edges: u8,
    /// `bounceCounter` y `maxCount`.
    pub bounces: u8,
    pub limit: u8,
    pub(super) limit_i: u8,
    pub angles: u8,
    pub angle_i: u8,
    pub(super) drift_i: u8,
    left: u16,
    pub(super) fury_t: f32,
    drop_t: f32,
    pub volleys: [Volley; volley::N_VOLLEYS],
}

impl Toy {
    pub fn new(p: &Props, rng: &mut u32) -> Toy {
        let mut pick = |n: usize| rand_int(rng, 0, n as i32) as u8;
        let mut toy = Toy {
            x: START.0,
            y: START.1,
            body: START,
            dir: (1.0, 0.0),
            bearing: 0.0,
            speed: p.speed,
            t: MINI_LEAD,
            clip: anim::INTRO_LOOP,
            go: false,
            no_match: false,
            matched: false,
            attack: false,
            closing: false,
            entry: Entry::Drop,
            aim: Aim::Watch,
            fury: Fury::Calm,
            moving: false,
            open: false,
            hurts: false,
            shutting: false,
            wrong: false,
            touching: false,
            edges: 0,
            bounces: 0,
            limit: 0,
            limit_i: pick(BOUNCES.len()),
            angles: pick(p.angles.len()),
            angle_i: pick(12),
            drift_i: pick(p.drift.len()),
            left: 0,
            fury_t: 0.0,
            drop_t: MINI_LEAD - LATE,
            volleys: [Volley::default(); volley::N_VOLLEYS],
        };
        toy.aim_at(p.angles[toy.angles as usize][toy.angle_i as usize]);
        toy.bearing = p.angles[toy.angles as usize][toy.angle_i as usize];
        toy
    }

    pub fn aim_at(&mut self, deg: f32) {
        self.dir = rotate(1.0, 0.0, deg);
    }

    /// `ChangeDir`.
    fn bounce(&mut self, dir: (f32, f32)) {
        if !self.open {
            self.bounces = self.bounces.saturating_add(1);
        }
        self.dir = dir;
        self.bearing = angle_of(dir.0, dir.1);
    }

    /// Choques con techo, suelo y las paredes de la camara. Cada cuadro de contacto cuenta como otro rebote.
    pub fn collide(&mut self, cam_x: f32) {
        if self.entry != Entry::Playing {
            return;
        }
        let (x, y) = (self.x, self.y);
        let bit = |hit: bool, edge: u8| if hit { edge } else { 0 };
        let now = bit(y >= CEILING - RADIUS, ON_CEILING)
            | bit(y <= GROUND + RADIUS, ON_GROUND)
            | bit(x - cam_x <= RADIUS - WALL, ON_LEFT)
            | bit(x - cam_x >= WALL - RADIUS, ON_RIGHT);
        if self.edges & !now != 0 {
            self.touching = false;
        }
        self.edges = now;
        for edge in [ON_CEILING, ON_GROUND, ON_LEFT, ON_RIGHT].into_iter().filter(|e| now & e != 0) {
            self.touching = true;
            let (dx, dy) = self.dir;
            self.bounce(match edge {
                ON_CEILING => (dx, -dy.abs()),
                ON_GROUND => (dx, dy.abs()),
                // `OnCollisionWalls` no mira que pared es, sino en que mitad de la pantalla esta
                _ if x > 0.0 => (-dx.abs(), dy),
                _ => (dx.abs(), dy),
            });
        }
    }

    /// Fin de una vuelta de `pick_angle_cr`: rumbo nuevo tras un fallo; si no, el que lleva mas `angleAdditionString`.
    fn turn(&mut self, p: &Props) {
        let list = &p.angles[self.angles as usize];
        if self.wrong {
            self.angle_i = (self.angle_i + 1) % list.len() as u8;
        }
        self.drift_i = (self.drift_i + 1) % p.drift.len() as u8;
        self.limit_i = (self.limit_i + 1) % BOUNCES.len() as u8;
        self.limit = BOUNCES[self.limit_i as usize];
        let deg = if self.wrong { list[self.angle_i as usize] } else { self.bearing + p.drift[self.drift_i as usize] };
        (self.bounces, self.wrong, self.aim) = (0, false, Aim::Watch);
        self.aim_at(deg);
    }

    fn step_aim(&mut self, p: &Props) {
        match self.aim {
            Aim::Watch if self.wrong => {
                if self.fury == Fury::Calm {
                    (self.fury, self.no_match) = (Fury::Faster, true);
                }
                self.fury_t = 0.0;
                if self.touching { self.aim = Aim::Clear } else { self.halt() }
            }
            Aim::Watch if self.bounces >= self.limit && !self.open => self.turn(p),
            Aim::Halt => {
                self.left -= 1;
                if self.left == 0 {
                    self.moving = true;
                    if self.touching { self.aim = Aim::Leave } else { self.turn(p) }
                }
            }
            _ => {}
        }
    }

    fn halt(&mut self) {
        (self.moving, self.aim, self.left) = (false, Aim::Halt, wait_frames(HALT));
    }

    /// Lo que `pick_angle_cr` hace en `WaitForEndOfFrame`.
    pub fn end_frame(&mut self, p: &Props) {
        match self.aim {
            Aim::Clear if !self.touching => self.halt(),
            Aim::Leave if !self.touching => self.turn(p),
            _ => {}
        }
    }

    /// Corrutinas que esperan a `WaitForFixedUpdate`: corren tras la fisica.
    pub fn step_fixed(&mut self, p: &Props, dt: f32) {
        if self.entry != Entry::Playing {
            return;
        }
        if self.moving {
            self.advance(dt);
        }
        self.step_aim(p);
    }

    fn advance(&mut self, dt: f32) {
        self.x += self.dir.0 * self.speed * dt;
        self.y += self.dir.1 * self.speed * dt;
    }

    /// `intro_cr`. Devuelve `true` cuando arranca el clip `Intro`.
    pub fn step_entry(&mut self, dt: f32) -> bool {
        match self.entry {
            Entry::Drop if self.drop_t < DROP => {
                let k = 0.5 - 0.5 * crate::math::cosf(core::f32::consts::PI * self.drop_t / DROP);
                self.y = START.1 * (1.0 - k);
                self.drop_t += dt;
            }
            Entry::Drop => {
                (self.y, self.go, self.entry) = (0.0, true, Entry::Wake);
                return true;
            }
            Entry::Wake if self.clip == anim::CLOSED => {
                // `move_cr` da su primer paso al arrancar
                (self.entry, self.moving) = (Entry::Playing, true);
                self.advance(dt);
            }
            _ => {}
        }
        false
    }

    /// `punishment_cr`: sube a `punishSpeed`, aguanta 6 s (o hasta que se abra) y vuelve a bajar.
    pub fn step_fury(&mut self, p: &Props, dt: f32) {
        if self.fury == Fury::Faster {
            if self.speed < p.rush {
                self.speed += RAMP;
                return;
            }
            (self.speed, self.fury) = (p.rush, Fury::Mad);
        }
        if self.fury == Fury::Mad {
            if self.fury_t < PUNISH && !self.open {
                self.fury_t += dt;
                return;
            }
            (self.go, self.fury) = (true, Fury::Slower);
        }
        if self.fury == Fury::Slower {
            if self.speed > p.speed {
                self.speed -= RAMP;
                return;
            }
            (self.speed, self.fury) = (p.speed, Fury::Calm);
        }
    }

    /// `Open`.
    pub fn open_up(&mut self) {
        (self.open, self.matched, self.closing) = (true, true, false);
        self.start_volley();
    }

    /// `Closed`.
    pub fn shut(&mut self) {
        (self.open, self.closing, self.shutting) = (false, true, true);
    }

    /// `closed_cr`.
    pub fn step_shut(&mut self) {
        if self.shutting && self.clip == anim::CLOSED {
            (self.shutting, self.hurts) = (false, false);
        }
    }

    pub fn lost(&self) -> bool {
        self.entry == Entry::Playing && (self.x.abs() > OUT.0 || self.y.abs() > OUT.1)
    }

    pub fn die(&mut self) {
        (self.clip, self.t, self.moving, self.hurts) = (anim::DEATH, 0.0, false, false);
    }
}
