//! Lo que solo se ve: el fondo que se desplaza (`BeeLevelBackground`), las explosiones, estelas y humos, y el reloj
//! del K.O. Nada de esto toca la pelea: usa su propio azar para no mover el de los ataques.
use super::airplane::{Bolt, Flight};
use super::queen::Act;
use super::*;

pub const N_FX: usize = 32;
pub const HIVE_GROUPS: usize = 4;
/// Variantes de cada familia de panal (1A..1C, 2A/2B, 3A/3B, 4A/4B), numeradas seguidas.
const HIVES: [(u8, u8); HIVE_GROUPS] = [(0, 3), (3, 2), (5, 2), (7, 2)];
/// Alto del sprite de cada columna central (`bee_background_hive_center_a..d`).
const COLUMN_H: [f32; 4] = [644.0, 1351.0, 947.0, 949.0];
/// La estela se deja cada 0.25 s.
const TRAIL_EVERY: u16 = 15;
/// Humos de la zambullida: cuadro de la transformacion (222556 f4018..f4050) y raiz.
const PUFF_AT: u16 = 626;
const PUFFS: [(f32, f32); 5] = [(-272.7, 322.1), (247.3, 191.1), (-272.7, 22.1), (247.3, -188.9), (-272.7, -353.9)];

#[derive(Clone, Copy, PartialEq, Eq, Debug, Default)]
#[repr(u8)]
pub enum FxKind {
    #[default]
    None,
    /// Explosion de la bomba.
    Blast,
    /// Obrera reventada (`variant` = giro y espejo).
    Pop,
    SpitTrail,
    BoltTrail,
    /// Humo que deja la reina al caer.
    Puff,
}

impl FxKind {
    /// Cuadros que dura (su clip a 24 fps).
    pub const fn life(self) -> u16 {
        match self {
            FxKind::None => 0,
            FxKind::Blast => 28,
            FxKind::Pop => 30,
            FxKind::SpitTrail | FxKind::BoltTrail => 35,
            FxKind::Puff => 58,
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Fx {
    pub x: f32,
    pub y: f32,
    pub t: u16,
    pub kind: FxKind,
    pub variant: u8,
}

impl Slot for Fx {
    fn is_free(&self) -> bool {
        self.kind == FxKind::None
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Scenery {
    rng: u32,
    /// Cuanto se ha desplazado el escenario (negativo = hacia abajo).
    pub travel: f32,
    /// Columna central: altura, cual y si va en espejo.
    pub mid_y: f32,
    pub mid: u8,
    pub mid_flip: u8,
    /// Variante de panal de cada grupo y vueltas que lleva dadas.
    pub hive: [u8; HIVE_GROUPS],
    family: [u8; HIVE_GROUPS],
    turns: [u8; HIVE_GROUPS],
    /// Cuadros desde el K.O.
    pub ko: u16,
    pub fx: Pool<Fx, N_FX>,
}

impl Scenery {
    pub fn new(seed: u32) -> Self {
        let mut s = Scenery {
            rng: seed ^ 0x9e37_79b9,
            travel: 0.0,
            mid_y: 0.0,
            mid: 0,
            mid_flip: 0,
            hive: [0; HIVE_GROUPS],
            family: [0, 1, 2, 3],
            turns: [0; HIVE_GROUPS],
            ko: 0,
            fx: Pool::default(),
        };
        // `LevelInit`: las cuatro familias se reparten al azar
        for i in (1..HIVE_GROUPS).rev() {
            let j = rand_int(&mut s.rng, 0, i as i32 + 1) as usize;
            s.family.swap(i, j);
        }
        for g in 0..HIVE_GROUPS {
            s.pick_hive(g);
        }
        s.mid_flip = rand_int(&mut s.rng, 0, 2) as u8;
        s.pick_column();
        s
    }

    fn pick_hive(&mut self, group: usize) {
        let (first, n) = HIVES[self.family[group] as usize];
        self.hive[group] = first + rand_int(&mut self.rng, 0, i32::from(n)) as u8;
    }

    fn pick_column(&mut self) {
        self.mid = rand_int(&mut self.rng, 0, COLUMN_H.len() as i32) as u8;
        self.mid_y = (720.0 + COLUMN_H[self.mid as usize]) / 2.0;
    }

    pub fn add(&mut self, kind: FxKind, x: f32, y: f32) {
        let variant = (next_rand(&mut self.rng) >> 8) as u8;
        self.fx.add(Fx { x, y, t: 0, kind, variant });
    }

    /// `turns` = vueltas de cada grupo de plataformas (al dar una, su panal cambia).
    pub fn step(&mut self, dy: f32, turns: [u8; HIVE_GROUPS]) {
        self.travel += dy;
        // el fondo lejano se repite cada 670 px a 0.35: se recorta sin que se note
        const WRAP: f32 = 670.0 / 0.35;
        self.travel %= WRAP;
        self.mid_y += dy * 0.75;
        if self.mid_y < -(720.0 + COLUMN_H[self.mid as usize]) / 2.0 {
            self.pick_column();
        }
        for (g, &turn) in turns.iter().enumerate() {
            if self.turns[g] != turn {
                self.turns[g] = turn;
                self.pick_hive(g);
            }
        }
        for f in self.fx.active_mut().iter_mut().filter(|f| f.kind != FxKind::None) {
            f.t += 1;
            if f.t >= f.kind.life() {
                f.kind = FxKind::None;
            }
        }
        self.fx.trim();
    }
}

impl BeeState {
    /// Estelas, humos y relojes de lo que no afecta a la pelea; va al final de cada cuadro.
    pub(super) fn step_scenery(&mut self) {
        let turns = self.platforms.turns;
        self.scenery.step(self.platforms.dy, turns);
        if self.life.dead {
            self.scenery.ko = self.scenery.ko.saturating_add(1);
            return;
        }
        for i in 0..self.spits.used() {
            let s = self.spits[i];
            if s.alive && s.t % TRAIL_EVERY == 1 {
                self.scenery.add(FxKind::SpitTrail, s.x, s.y);
            }
        }
        for i in 0..self.bolts.used() {
            let b: Bolt = self.bolts[i];
            if b.alive && u16::from(b.age) % TRAIL_EVERY == 1 {
                self.scenery.add(FxKind::BoltTrail, b.x, b.y);
            }
        }
        let (q, flying) = (&self.queen, self.plane.flight != Flight::Away);
        if q.act == Act::Morph && !flying {
            let k = q.t.wrapping_sub(PUFF_AT);
            if k % 8 == 0 && usize::from(k / 8) < PUFFS.len() {
                let (x, y) = PUFFS[usize::from(k / 8)];
                self.scenery.add(FxKind::Puff, x, y);
            }
        }
    }
}
