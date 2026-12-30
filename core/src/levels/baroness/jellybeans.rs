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
    pub flash: f32,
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

/// `spawnJellybeans_cr`: recorre su lista desde el principio. Mientras no puede soltar ninguna (sin minijefe, o con la
/// puerta abierta) sigue avanzando un lugar por cuadro, asi que cual toca despues depende de cuanto espero.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Spawner {
    pub on: bool,
    /// Lista y lugar.
    line: u8,
    at: u8,
    /// Segundos para la siguiente.
    wait: f32,
    /// `beanSpawnDelay` de la que se espera.
    delay: f32,
    /// Lo que se les ha ido restando a las esperas, y si toca restar mas.
    change: f32,
    pub tighten: bool,
}

impl Spawner {
    pub fn new(p: &props::Jellybeans, rng: &mut u32) -> Self {
        let line = rand_int(rng, 0, p.types.len() as i32) as u8;
        Spawner { on: false, line, at: 0, wait: 0.0, delay: 0.0, change: 0.0, tighten: false }
    }

    pub fn start(&mut self) {
        (self.on, self.at) = (true, 0);
    }

    fn next(&mut self, p: &props::Jellybeans) -> bool {
        let line = p.types[self.line as usize % p.types.len()];
        let pink = line.split(',').nth(self.at as usize) == Some("P");
        self.at = if (self.at as usize + 1) < line.split(',').count() { self.at + 1 } else { 0 };
        pink
    }

    /// `change += beanSpawnDelay * spawnDelayChangePercentage / 100`, una vez por minijefe.
    fn tighten(&mut self, p: &props::Jellybeans) {
        if core::mem::take(&mut self.tighten) {
            self.change += self.delay * p.delay_change_pct / 100.0;
        }
    }

    /// `may` es "hay minijefe con la puerta cerrada, o se vence a la Baronesa asomada".
    pub fn step(&mut self, p: &props::Jellybeans, beans: &mut Pool<Bean, N_BEANS>, may: bool, rng: &mut u32, dt: f32) {
        if !self.on {
            return;
        }
        if self.wait > 0.0 {
            self.wait -= dt;
            if self.wait <= 0.0 {
                self.tighten(p);
            }
            return;
        }
        let pink = self.next(p);
        if !may {
            if self.tighten {
                self.delay = rand_range(rng, p.delay.0, p.delay.1);
                self.tighten(p);
            }
            return;
        }
        let (x, y) = (EMERGE.0, EMERGE.1 - 20.0 + DROP);
        beans.add(Bean { alive: true, pink, x, y, hp: HP, ..Bean::default() });
        self.delay = rand_range(rng, p.delay.0, p.delay.1);
        self.wait = self.delay - self.change;
    }
}

pub fn step_beans(beans: &mut Pool<Bean, N_BEANS>, speed: f32, dt: f32) {
    for b in beans.active_mut().iter_mut().filter(|b| b.alive) {
        b.t += dt;
        b.flash = (b.flash - dt).max(0.0);
        b.x -= speed * dt;
        b.y = (b.y - DROP_SPEED * dt).max(EMERGE.1 - 20.0);
        b.alive = b.x > GONE_X;
    }
    beans.trim();
}
