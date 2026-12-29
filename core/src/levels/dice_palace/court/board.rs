//! `check_for_rolled_cr`: el dado mueve la ficha y la casilla en la que cae decide que sigue.
use super::props::{PAUSE_WHEN_ROLLED, REVEAL_DELAY};
use super::*;

/// `Arrow_pivot_*`: (x, y, grados) de la ficha en la salida, las 13 casillas y la meta.
#[rustfmt::skip]
pub const PIVOTS: [(f32, f32, f32); 15] = [
    (-436.4, 51.9, -71.955), (-406.4, -19.8, -65.748), (-359.3, -84.8, -51.728), (-295.0, -138.6, -38.673),
    (-223.7, -177.9, -26.066), (-147.0, -204.2, -18.025), (-67.9, -216.3, -9.3552), (11.9, -222.0, 0.59988),
    (89.4, -218.9, 6.7929), (165.5, -201.8, 16.145), (237.8, -172.8, 27.995), (302.6, -132.1, 41.007),
    (354.3, -81.7, 53.044), (393.9, -20.1, 62.824), (423.4, 46.8, 72.426),
];

/// Cuadros de `MoveMarker` por casilla: arrancar la animacion `Move`, 0,3 s de viaje y 0,1 s parada. Con el `deltaTime` real
/// de Steam cada espera da medio cuadro mas que la cuenta exacta (1 + 18 + 6): 9 tiradas de las trazas dan 26 por casilla.
const HOP: u16 = 26;
const HOP_START: u16 = 1;
const HOP_MOVE: f32 = 18.5;
/// De vuelta a la salida: 1/12 s y 0,1 s.
const REWIND_HOP: u16 = 12;
const REWIND_MOVE: f32 = 5.5;
/// `heart` se ve 1,5 s antes de que el Rey Dado se trague la pantalla.
const HEART_SHOWN: f32 = 1.5;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// `OnIntroEvent` y `revealDelay`.
    Reveal,
    /// Espera a que termine `Dice_Reveal`.
    Shown,
    /// `dice.waitingToRoll`.
    Roll,
    Move,
    Rewind,
    /// Tras volver a la salida, `pauseWhenRolled`.
    Rewound,
    Heart,
    Eat,
    /// Ya se cargo el minijefe.
    Leaving,
    /// `EndBoardGame`.
    Over,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Board {
    pub step: Step,
    /// Cuadros que faltan del paso en curso.
    left: u16,
    /// Casillas que aun faltan de la tirada.
    hops: u8,
    /// Casilla de la que sale la ficha (indice en `PIVOTS`).
    pub from: u8,
    pub to: u8,
    /// `previousSpace`.
    previous: u8,
    /// Casilla en la que cayo (indice en `SPACES`).
    landed: u8,
    /// Nivel que hay que cargar (0 = ninguno).
    pub next: u8,
    /// Segundos que lleva visible el corazon ganado; negativo = no se ve.
    pub heart_t: f32,
}

impl Board {
    pub fn new(moved: u8) -> Board {
        Board {
            step: Step::Reveal,
            left: wait_frames(0.9) + wait_frames(REVEAL_DELAY),
            hops: 0,
            from: moved,
            to: moved,
            previous: 0,
            landed: 0,
            next: 0,
            heart_t: -1.0,
        }
    }

    #[cfg(test)]
    pub fn hurry(&mut self, frames: u16) {
        self.left -= frames;
    }

    /// Sitio de la ficha: entre dos `PIVOTS`, con el avance de `Vector3.Lerp`.
    pub fn marker(&self) -> (f32, f32, f32) {
        let k = match self.step {
            Step::Move => (HOP - self.left) as f32 - HOP_START as f32,
            Step::Rewind => (REWIND_HOP - self.left) as f32,
            _ => f32::MAX,
        };
        let len = if self.step == Step::Rewind { REWIND_MOVE } else { HOP_MOVE };
        let k = (k / len).clamp(0.0, 1.0);
        let (a, b) = (PIVOTS[self.from as usize], PIVOTS[self.to as usize]);
        (a.0 + (b.0 - a.0) * k, a.1 + (b.1 - a.1) * k, a.2 + (b.2 - a.2) * k)
    }

    pub fn landed(&self) -> usize {
        self.landed as usize
    }

    /// La ficha viaja: animacion `Move`.
    pub fn hopping(&self) -> bool {
        self.step == Step::Move && self.left > HOP - HOP_START - HOP_MOVE as u16
    }
}

impl CourtState {
    /// Un cuadro de la corrutina del tablero.
    pub(super) fn step_board(&mut self, state: &mut GameState) {
        if self.board.heart_t >= 0.0 {
            self.board.heart_t += DT;
        }
        self.board.left = self.board.left.saturating_sub(1);
        match self.board.step {
            Step::Reveal if self.board.left == 0 => {
                self.hub.entered = true;
                self.king.reveal = true;
                self.board.step = Step::Shown;
            }
            Step::Shown if self.king.clip == king::REVEAL_2 => self.board.step = Step::Roll,
            Step::Roll if !self.die.waiting => self.rolled(),
            Step::Move if self.board.left == 0 => {
                self.cue(Cue::Counter);
                self.board.hops -= 1;
                self.board.from = self.board.to;
                if self.board.hops > 0 && self.board.to as usize + 1 < PIVOTS.len() {
                    self.board.to += 1;
                    self.board.left = HOP;
                } else {
                    self.landed(state);
                }
            }
            Step::Rewind if self.board.left == 0 => {
                self.cue(Cue::Counter);
                self.board.from = self.board.to;
                if self.board.to > 0 {
                    self.board.to -= 1;
                    self.board.left = REWIND_HOP;
                } else {
                    self.king.safe = true;
                    self.hub.moved = 0;
                    (self.board.step, self.board.left) = (Step::Rewound, wait_frames(PAUSE_WHEN_ROLLED));
                }
            }
            Step::Rewound if self.board.left == 0 => self.roll_again(),
            Step::Heart if self.board.left == 0 => {
                self.board.heart_t = -1.0;
                self.swallow();
            }
            Step::Eat if self.king.clip == king::EAT_END => {
                self.board.next = level_of(SPACES[self.board.landed as usize]);
                self.board.step = Step::Leaving;
            }
            _ => {}
        }
    }

    fn roll_again(&mut self) {
        self.die.waiting = true;
        self.board.step = Step::Roll;
    }

    /// Salio un numero: el Rey Dado se rie si la ficha va a caer en un minijefe sin corazon.
    fn rolled(&mut self) {
        let roll = self.die.roll;
        self.hub.turns = self.hub.turns.saturating_add(1);
        let i = (self.hub.moved + roll - 1) as usize;
        if i < SPACES.len() && level_of(self.hub.space(i)) != 0 && !self.hub.has_heart(i) {
            self.cue(Cue::Laugh);
        }
        self.board.landed = i.min(SPACES.len() - 1) as u8;
        (self.board.step, self.board.hops) = (Step::Move, roll);
        (self.board.from, self.board.to) = (self.hub.moved, (self.hub.moved + 1).min(PIVOTS.len() as u8 - 1));
        self.board.left = HOP;
        self.hub.moved += roll;
    }

    fn landed(&mut self, state: &mut GameState) {
        if self.hub.moved as usize > SPACES.len() {
            self.hub.moved = SPACES.len() as u8;
            self.king.safe = true;
            self.start_battle(state);
            return;
        }
        let i = self.board.landed as usize;
        self.king.eager = true;
        match self.hub.space(i) {
            _ if self.hub.moved == self.board.previous => self.stay(),
            Space::Free => self.stay(),
            Space::StartOver => {
                self.cue(Cue::StartOver);
                self.hub.safe |= 1 << i;
                self.cleared = self.hub.safe;
                (self.board.step, self.board.left, self.board.to) = (Step::Rewind, REWIND_HOP, self.board.from - 1);
            }
            _ => {
                self.board.previous = self.hub.moved;
                self.king.safe = false;
                self.hub.safe |= 1 << i;
                match self.hub.hearts.iter_mut().find(|h| **h == i as i8) {
                    Some(heart) => {
                        *heart = -1;
                        if state.hp > 0 {
                            self.hub.bonus_hp += 1;
                            state.hp = (state.hp + 1).min(9);
                        }
                        self.cue(Cue::Heart);
                        self.board.heart_t = 0.0;
                        (self.board.step, self.board.left) = (Step::Heart, wait_frames(HEART_SHOWN));
                    }
                    None => self.swallow(),
                }
            }
        }
    }

    fn stay(&mut self) {
        self.cue(Cue::Curious);
        self.king.safe = true;
        self.roll_again();
    }

    /// `start_mini_boss_cr`.
    fn swallow(&mut self) {
        self.king.eat = true;
        self.board.step = Step::Eat;
    }
}
