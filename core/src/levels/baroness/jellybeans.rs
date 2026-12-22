//! `BaronessLevelJellybeans`: gomitas que salen de la puerta y corren hacia la izquierda; las rosas se parrean.
//!
//! El C# tiene `StartJump`, pero ningun clip ni codigo lo llama: en el juego no saltan.
use super::boxes::rect;
use super::*;

const HP: f32 = 7.0;
/// Salen 20 px bajo la puerta y 40 px arriba de su linea, a la que bajan a 100 px/s.
const DROP: f32 = 40.0;
const DROP_SPEED: f32 = 100.0;
const GONE_X: f32 = -840.0;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Bean {
    pub alive: bool,
    pub pink: bool,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub t: f32,
}

impl Slot for Bean {
    fn is_free(&self) -> bool {
        !self.alive
    }
}

impl Bean {
    pub fn shape(&self) -> PlacedBox {
        rect(self.x - 55.6, self.y - 46.0, 45.7, 55.3, HitRole::Both)
    }

    /// Devuelve si murio (`health < 0`).
    pub fn damage(&mut self, dmg: f32) {
        self.hp -= dmg;
        if self.hp < 0.0 {
            self.alive = false;
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Spawner {
    pub on: bool,
    /// Segundos para la siguiente (0 = hay que calcularlos).
    wait: f32,
    /// Lo que se les ha ido restando a las esperas, y si toca restar mas.
    change: f32,
    pub tighten: bool,
    types: Cue,
}

impl Spawner {
    pub fn new(p: &props::Jellybeans, rng: &mut u32) -> Self {
        Spawner { on: false, wait: 0.0, change: 0.0, tighten: false, types: Cue::start(p.types, rng) }
    }

    /// `may` es "hay minijefe con la puerta cerrada, o se vence a la Baronesa asomada".
    pub fn step(&mut self, p: &props::Jellybeans, beans: &mut Pool<Bean, N_BEANS>, may: bool, rng: &mut u32, dt: f32) {
        if !self.on {
            return;
        }
        if self.wait > 0.0 {
            self.wait -= dt;
            return;
        }
        if !may {
            return;
        }
        let pink = self.types.next(p.types) == "P";
        let (x, y) = (EMERGE.0, EMERGE.1 - 20.0 + DROP);
        beans.add(Bean { alive: true, pink, x, y, hp: HP, t: 0.0 });
        let delay = rand_range(rng, p.delay.0, p.delay.1) - self.change;
        if core::mem::take(&mut self.tighten) {
            self.change += delay * p.delay_change_pct / 100.0;
        }
        self.wait = delay;
    }
}

pub fn step_beans(beans: &mut Pool<Bean, N_BEANS>, speed: f32, dt: f32) {
    for b in beans.active_mut().iter_mut().filter(|b| b.alive) {
        b.t += dt;
        b.x -= speed * dt;
        b.y = (b.y - DROP_SPEED * dt).max(EMERGE.1 - 20.0);
        b.alive = b.x > GONE_X;
    }
    beans.trim();
}
