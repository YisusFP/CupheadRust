//! `BaronessLevelCastle`: la puerta, el turno de los minijefes y las gomitas.
use super::head::MAD_SECS;
use super::*;

/// `start_intro_cr`: 0.6 s, la presentacion, 2 s, abrir (0.417 s) y 1.5 s.
pub const INTRO_SECS: f32 = 0.6 + 2.0 + 0.417 + 1.5;
pub const OPEN_SECS: f32 = 0.417;
/// Espera con la Baronesa enojada antes de sacar al siguiente.
const PAUSE_SECS: f32 = 1.5;
/// Minijefes por pelea (`miniBossAmount`).
pub const N_MINIS: usize = 3;

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Gate {
    Intro,
    Shut,
    /// Rabieta, puerta abriendose y la pausa (solo a partir del segundo).
    Opening,
    /// Abierta, con el minijefe saliendo.
    Out,
    Closing,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Castle {
    pub gate: Gate,
    pub t: f32,
    hold: f32,
    /// Cuantos han salido y en que orden.
    pub released: u8,
    pub order: [u8; N_MINIS],
}

/// `pickminibosses_cr`: una lista al azar y, de ella, tres sin repetir.
pub fn pick_order(open: &[&str], rng: &mut u32) -> [u8; N_MINIS] {
    let line = open[rand_int(rng, 0, open.len() as i32) as usize];
    let mut deck = PatternDeck::new(line.split(',').count() as u8, DeckMode::Bag);
    core::array::from_fn(|_| {
        let at = deck.next(rng) as usize;
        script::num(line.split(',').nth(at).unwrap_or("1")) as u8
    })
}

impl Castle {
    pub fn new(open: &[&str], rng: &mut u32) -> Self {
        Castle { gate: Gate::Intro, t: 0.0, hold: 0.0, released: 0, order: pick_order(open, rng) }
    }

    fn set(&mut self, gate: Gate) {
        self.gate = gate;
        self.t = 0.0;
    }
}

impl BaronessState {
    pub(super) fn step_castle(&mut self, state: &mut GameState, dt: f32) {
        self.castle.t += dt;
        match self.castle.gate {
            Gate::Intro if self.castle.t >= INTRO_SECS => self.castle.set(Gate::Shut),
            Gate::Shut if matches!(self.boss, Mini::None) => {
                if (self.castle.released as usize) < N_MINIS {
                    if self.baroness.popped() {
                        self.baroness.leave(); // `open_cr` espera a que se esconda
                    } else {
                        if self.castle.released > 0 {
                            self.beans_spawner.tighten = true;
                            self.baroness.mad();
                        }
                        self.castle.set(Gate::Opening);
                    }
                } else if self.props().chase {
                    self.start_chase_intro();
                } else {
                    self.stage = Stage::LastStand;
                    self.baroness.last_stand();
                }
            }
            Gate::Opening => {
                let need = if self.castle.released > 0 { MAD_SECS + OPEN_SECS + PAUSE_SECS } else { 0.0 };
                if self.castle.t >= need {
                    self.release(&mut state.rng);
                }
            }
            Gate::Out if self.castle.t >= self.castle.hold => self.castle.set(Gate::Closing),
            Gate::Closing if self.castle.t >= OPEN_SECS => self.castle.set(Gate::Shut),
            _ => {}
        }
    }

    fn release(&mut self, rng: &mut u32) {
        let p = self.props();
        let id = self.castle.order[self.castle.released as usize % N_MINIS];
        (self.boss, self.boss_hp) = Mini::spawn(id, p, rng);
        self.castle.hold = if id == mini::JAW { 3.0 + 0.5 * p.jaw.minis as f32 } else { 1.0 };
        self.castle.released += 1;
        if p.beans.start == self.castle.released {
            self.beans_spawner.on = true;
        }
        if p.head.mini_boss_start == self.castle.released {
            self.baroness.start(&p.head);
        }
        self.castle.set(Gate::Out);
    }

    /// Resta vida al minijefe y lo retira si con eso cae.
    pub(super) fn hurt_mini(&mut self, state: &mut GameState, dmg: f32) {
        if matches!(self.boss, Mini::None) {
            return;
        }
        state.enemy.hit_flash = HIT_FLASH_TIME;
        let counted = dmg.min(self.boss_hp.max(0.0));
        self.mini_dealt += counted;
        self.boss_hp -= dmg;
        if self.boss.dies_with(self.boss_hp) {
            let p = self.props();
            let (x, y) = self.boss.pos();
            state.sfx_flags |= SFX_BOSS_EXPLO;
            boom(state, x, y);
            self.husk = self.boss.husk(p, &mut self.stopped);
            self.boss = Mini::None;
        }
    }
}
