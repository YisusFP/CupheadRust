//! `BaronessLevelCastle`: la puerta, el turno de los minijefes y las gomitas.
use super::*;

/// Steam: el primer minijefe sale en el cuadro 65 (212544 f66, 212818 f67, puerta cerrada en 212724 f125).
/// Dos cuadros los gastan los cambios `Intro` -> `Shut` -> `Opening`.
pub const INTRO_SECS: f32 = 62.5 / 60.0;
/// `castle_close`: 10 cuadros, y el `WaitForAnimationToEnd` lo nota en el 27 (212818 f1237 -> f1264).
pub const CLOSE_SECS: f32 = 26.5 / 60.0;
/// Puerta abierta -> sale el siguiente (abrir, rabieta y 1.5 s). Steam: 226 cuadros (212724 f747 -> f973).
pub const NEXT_SECS: f32 = 225.5 / 60.0;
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
            // la puerta espera a que desaparezca el vencido (en Simple la fase final empieza ya)
            Gate::Shut if matches!(self.boss, Mini::None) && self.husk_gone() => {
                if (self.castle.released as usize) < N_MINIS {
                    self.beans_spawner.tighten = true;
                    if self.castle.released > 0 {
                        self.baroness.mad();
                    }
                    self.castle.set(Gate::Opening);
                } else if self.props().chase {
                    self.start_chase_intro();
                } else {
                    self.stage = Stage::LastStand;
                    self.baroness.last_stand();
                }
            }
            Gate::Opening => {
                let need = if self.castle.released > 0 { NEXT_SECS } else { 0.0 };
                if self.castle.t >= need {
                    self.release(&mut state.rng);
                }
            }
            Gate::Out if self.castle.t >= self.castle.hold => {
                self.castle.set(Gate::Closing);
                if self.props().beans.start == self.castle.released {
                    self.beans_spawner.start();
                }
            }
            Gate::Closing if self.castle.t >= CLOSE_SECS => {
                self.castle.set(Gate::Shut);
                // `shoot_cr` empieza con la puerta ya cerrada
                let head = &self.props().head;
                if head.mini_boss_start == self.castle.released {
                    self.baroness.start(head);
                }
            }
            _ => {}
        }
    }

    fn husk_gone(&self) -> bool {
        self.husk.id == 0 || ((self.castle.released as usize) >= N_MINIS && !self.props().chase)
    }

    fn release(&mut self, rng: &mut u32) {
        let p = self.props();
        let id = self.castle.order[self.castle.released as usize % N_MINIS];
        (self.boss, self.boss_hp) = Mini::spawn(id, p, rng);
        self.castle.hold = if id == mini::JAW { 3.0 + 0.5 * p.jaw.minis as f32 } else { 1.0 };
        self.castle.released += 1;
        self.boss_age = 0.0;
        self.castle.set(Gate::Out);
    }

    /// Resta vida al minijefe y lo retira si con eso cae.
    pub(super) fn hurt_mini(&mut self, state: &mut GameState, dmg: f32) {
        if matches!(self.boss, Mini::None) {
            return;
        }
        state.enemy.hit_flash = flash_again(state.enemy.hit_flash);
        let counted = dmg.min(self.boss_hp.max(0.0));
        self.mini_dealt += counted;
        self.boss_hp -= dmg;
        if self.boss.dies_with(self.boss_hp) {
            state.sfx_flags |= SFX_BOSS_EXPLO;
            self.husk = self.boss.husk(&mut self.stopped);
            self.boss = Mini::None;
            self.start_bursts();
        }
    }
}
