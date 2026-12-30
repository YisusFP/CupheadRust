//! El minijefe que esta en pantalla, y lo que queda de uno vencido (solo para dibujarlo).
use super::boxes::BoxList;
use super::candy_corn::Candy;
use super::cupcake::{Cupcake, DEATH_ROOT};
use super::gumball::{Gumball, Roll};
use super::jawbreaker::{Jaw, MAX_MINIS, MINI_DEATH_GAP};
use super::shots::Shots;
use super::waffle::{Mode, Waffle};
use super::*;

/// Ids de `open.miniBossString`.
pub const GUMBALL: u8 = 1;
pub const WAFFLE: u8 = 2;
pub const CANDY: u8 = 3;
pub const CUPCAKE: u8 = 4;
pub const JAW: u8 = 5;

/// Sin `Box`: el estado vive en `level_data`, sin heap.
#[allow(clippy::large_enum_variant)]
#[repr(C, u8)]
#[derive(Clone, Copy)]
pub enum Mini {
    None,
    Gumball(Gumball),
    Waffle(Waffle),
    Candy(Candy),
    Cupcake(Cupcake),
    Jaw(Jaw),
}

/// El jefecito vencido: sin colliders.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Husk {
    pub id: u8,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// El gumball vencido sigue rodando antes de irse.
    roll: Roll,
    leaving: bool,
    /// 1 como el sprite, -1 espejado, y segundos desde que se dio la vuelta.
    pub face: f32,
    pub turn_t: f32,
    /// Destello de sus explosiones.
    pub flash: f32,
}

impl Husk {
    pub fn step(&mut self, p: &Props, dt: f32) {
        if self.id == 0 {
            return;
        }
        self.t += dt;
        self.turn_t += dt;
        let gone = match self.id {
            GUMBALL => {
                let was = self.x;
                if self.leaving {
                    self.x -= p.gumball.death_speed * dt;
                } else {
                    self.x = self.roll.step(&p.gumball, dt);
                    self.leaving = self.roll.may_leave(&p.gumball);
                }
                let face = if self.x > was { -1.0 } else { 1.0 };
                if face != self.face {
                    (self.face, self.turn_t) = (face, 0.0);
                }
                self.x < -940.0
            }
            CANDY => {
                // `deathMoveSpeed` 600, y 2 mas por cuadro
                if self.t > 0.5 {
                    self.y += (600.0 + 120.0 * (self.t - 0.5)) * dt;
                }
                self.y > 560.0
            }
            WAFFLE => self.t > 2.55,
            CUPCAKE => self.t > 1.875,
            // `death1` entero (156 cuadros a 1.2) y sale el fantasma; la puerta abre 327 despues (212544 f948 -> f1275)
            _ => self.t > 5.45,
        };
        if gone {
            self.id = 0;
        }
    }
}

/// Las bolas chicas que se quedan quietas y van muriendo, de la ultima a la primera.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Stopped {
    pub x: f32,
    pub y: f32,
    /// Segundos que todavia lastima.
    pub left: f32,
    /// Lo que tarda en tocarle y cuanto va desde que cayo el rompemuelas.
    delay: f32,
    age: f32,
    pub face: f32,
    on: bool,
}

/// `dying_cr`: 1 s quieta tras `StartDying`, y la muerte dura otros 1.2 s.
const DIE_AFTER: f32 = 1.0;
const DIE_LEN: f32 = 1.2;

impl Stopped {
    pub fn step(&mut self, dt: f32) {
        self.left = (self.left - dt).max(0.0);
        self.age += dt;
    }

    /// Segundos de su muerte (negativo: aun quieta), mientras se vea.
    pub fn dying(&self) -> Option<f32> {
        let t = self.age - self.delay - DIE_AFTER;
        (self.on && self.left <= 0.0 && t < DIE_LEN).then_some(t)
    }
}

impl Mini {
    /// Sale el minijefe `id` y devuelve su vida.
    pub fn spawn(id: u8, p: &Props, rng: &mut u32) -> (Mini, f32) {
        match id {
            GUMBALL => (Mini::Gumball(Gumball::new(&p.gumball, rng)), p.gumball.hp),
            WAFFLE => (Mini::Waffle(Waffle::new(rng)), p.waffle.hp),
            CANDY => (Mini::Candy(Candy::new()), p.candy.hp),
            CUPCAKE => (Mini::Cupcake(Cupcake::new(&p.cupcake)), p.cupcake.hp),
            _ => (Mini::Jaw(Jaw::new()), p.jaw.hp),
        }
    }

    pub fn hp_of(id: u8, p: &Props) -> f32 {
        match id {
            GUMBALL => p.gumball.hp,
            WAFFLE => p.waffle.hp,
            CANDY => p.candy.hp,
            CUPCAKE => p.cupcake.hp,
            _ => p.jaw.hp,
        }
    }

    pub fn id(&self) -> u8 {
        match self {
            Mini::None => 0,
            Mini::Gumball(_) => GUMBALL,
            Mini::Waffle(_) => WAFFLE,
            Mini::Candy(_) => CANDY,
            Mini::Cupcake(_) => CUPCAKE,
            Mini::Jaw(_) => JAW,
        }
    }

    pub fn pos(&self) -> (f32, f32) {
        match self {
            Mini::None => (0.0, 0.0),
            Mini::Gumball(m) => (m.x, m.y),
            Mini::Waffle(m) => (m.x, m.y),
            Mini::Candy(m) => (m.x, m.y),
            Mini::Cupcake(m) => (m.x, m.y),
            Mini::Jaw(m) => (m.x, m.y),
        }
    }

    pub fn boxes(&self, p: &Props, out: &mut BoxList) {
        match self {
            Mini::None => {}
            Mini::Gumball(m) => m.boxes(out),
            Mini::Waffle(m) => m.boxes(&p.waffle, out),
            Mini::Candy(m) => m.boxes(out),
            Mini::Cupcake(m) => m.boxes(out),
            Mini::Jaw(m) => m.boxes(out),
        }
    }

    #[allow(clippy::too_many_arguments)]
    pub fn step(
        &mut self,
        p: &Props,
        shots: &mut Shots,
        corn: &mut Pool<Minion, { candy_corn::N_CORN }>,
        player: (f32, f32),
        held: bool,
        rng: &mut u32,
        dt: f32,
    ) {
        match self {
            Mini::None => {}
            Mini::Gumball(m) => m.step(&p.gumball, shots, held, rng, dt),
            Mini::Waffle(m) => m.step(&p.waffle, held, rng, dt),
            Mini::Candy(m) => m.step(&p.candy, corn, held, rng, dt),
            Mini::Cupcake(m) => m.step(&p.cupcake, shots, held, dt),
            Mini::Jaw(m) => m.step(&p.jaw, player, held, dt),
        }
    }

    /// Cada jefecito muere al bajar de 0 (el candy corn, al llegar); el waffle solo mientras gira.
    pub fn dies_with(&self, hp: f32) -> bool {
        match self {
            Mini::None => false,
            Mini::Candy(_) => hp <= 0.0,
            Mini::Waffle(w) => hp < 0.0 && w.mode == Mode::Move,
            _ => hp < 0.0,
        }
    }

    /// Lo que queda al vencerlo.
    pub fn husk(&self, stopped: &mut [Stopped; MAX_MINIS]) -> Husk {
        let (mut x, mut y) = self.pos();
        if let Mini::Cupcake(c) = self {
            (x, y) = (x + DEATH_ROOT.0 * c.scale(), y + DEATH_ROOT.1);
        }
        if let Mini::Jaw(j) = self {
            let n = j.minis().count();
            for (i, ((sx, sy), s)) in j.minis().zip(stopped.iter_mut()).enumerate() {
                let left = MINI_DEATH_GAP * (n - 1 - i) as f32;
                *s = Stopped { x: sx, y: sy, left, delay: left, age: 0.0, face: j.facing[i].face, on: true };
            }
        }
        let roll = match self {
            Mini::Gumball(g) => g.roll,
            _ => Roll::default(),
        };
        let face = match self {
            Mini::Gumball(g) => g.anim.face,
            Mini::Waffle(w) => w.face,
            Mini::Cupcake(c) => c.scale(),
            Mini::Jaw(j) => j.body.face,
            _ => 1.0,
        };
        Husk { id: self.id(), x, y, t: 0.0, roll, leaving: false, face, turn_t: f32::MAX, flash: 0.0 }
    }
}
