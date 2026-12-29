//! `DicePalaceRabbitLevelRabbit`: su Animator y los turnos de ataque (`dicepalacerabbitPattern_cr`, `magicwand_cr` y
//! `magicparry_cr` como una sola maquina de estados).
use super::props::{CARDS_X, PARRY_DELAY, PATTERN, SAFE_ZONES, WAND_DELAY};
use super::*;

pub const INTRO: u8 = 0;
pub const INTRO_CONTINUE: u8 = 1;
pub const IDLE_START: u8 = 2;
pub const IDLE: u8 = 3;
pub const ATTACK_START: u8 = 4;
pub const ATTACK: u8 = 5;
pub const ATTACK_END: u8 = 6;
pub const DEATH: u8 = 7;

/// Cuadros (24 por segundo) de cada clip. `Idle_Start` sale a `Idle` en su `exitTime` (0,727 de 22).
const FRAMES: [f32; 8] = [3.0, 32.0, 16.0, 22.0, 20.0, 8.0, 18.0, 74.0];
/// `intro_cr`: espera antes de `Continue`.
const INTRO_WAIT: f32 = 1.0;
/// `dicepalacerabbitPattern_cr`: espera desde `WALLOP!`.
const FIRST_WAIT: f32 = 1.0;
/// `idle_voice_sfx_cr`.
const VOX: (f32, f32) = (1.0, 4.0);

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// Le toca pedir el siguiente ataque.
    Next,
    /// `initialAttackDelay`, `attackDelayRange` y `hesitate` de las calaveras.
    WandDelay,
    WandSpin,
    WandRest,
    /// Lo mismo de las cartas.
    CardsDelay,
    CardsCharge,
    CardsRest,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Boss {
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    pub step: Step,
    left: u16,
    /// Lo que falta para `Continue` y para su siguiente frase (0 = no espera).
    intro: u16,
    vox: u16,
    /// Turno en `PATTERN`, `SAFE_ZONES` y `pinkString`.
    pub pattern: u8,
    pub zone: u8,
    pub pink: u8,
    /// `isMagicParryTop`.
    pub top: bool,
    /// Mientras dure, las calaveras giran.
    pub attacking: bool,
    /// Triggers `OnAttack` y `OnAttackEnd`.
    attack: bool,
    end: bool,
    /// `stick_twirl` esta sonando.
    twirl: bool,
}

impl Boss {
    pub fn new(rng: &mut u32) -> Boss {
        Boss {
            t: 0.0,
            clip: INTRO,
            step: Step::Next,
            left: wait_frames(FIRST_WAIT),
            intro: wait_frames(INTRO_WAIT),
            vox: 0,
            pattern: rand_int(rng, 0, PATTERN.len() as i32) as u8,
            zone: rand_int(rng, 0, SAFE_ZONES.len() as i32) as u8,
            pink: 0,
            top: rand_bool(rng),
            attacking: false,
            attack: false,
            end: false,
            twirl: false,
        }
    }

    fn wait(&mut self, step: Step, secs: f32) {
        // `WaitForSeconds(0)` tambien cede un cuadro
        (self.step, self.left) = (step, wait_frames(secs).max(1));
    }

    #[cfg(test)]
    pub fn left(&self) -> u16 {
        self.left
    }

    /// Fija lo que falta de la espera en curso.
    #[cfg(test)]
    pub fn hold_for(&mut self, frames: u16) {
        self.left = frames;
    }

    pub fn die(&mut self) {
        (self.clip, self.t, self.twirl) = (DEATH, 0.0, false);
    }
}

impl RabbitState {
    /// Las corrutinas del nivel y del conejo, desde `WALLOP!`.
    pub(super) fn think(&mut self, rng: &mut u32, vfx_rng: &mut u32, player: (f32, f32)) {
        self.boss.left = self.boss.left.saturating_sub(1);
        if self.boss.left > 0 {
            return;
        }
        let p = self.props();
        match self.boss.step {
            Step::Next => {
                self.boss.pattern = (self.boss.pattern + 1) % PATTERN.len() as u8;
                self.boss.attacking = true;
                if PATTERN[self.boss.pattern as usize] {
                    self.boss.wait(Step::CardsDelay, PARRY_DELAY);
                } else {
                    self.boss.wait(Step::WandDelay, WAND_DELAY);
                }
            }
            Step::WandDelay => {
                self.boss.attack = true;
                self.ring = Ring::new(SAFE_ZONES[self.boss.zone as usize], rand_int(rng, 0, 350) as f32, player);
                self.boss.zone = (self.boss.zone + 1) % SAFE_ZONES.len() as u8;
                self.boss.wait(Step::WandSpin, rand_range(rng, p.wand.spin.0, p.wand.spin.1));
            }
            Step::WandSpin => {
                (self.boss.attacking, self.boss.end) = (false, true);
                self.boss.wait(Step::WandRest, p.wand.hesitate);
            }
            Step::CardsDelay => {
                self.boss.attack = true;
                let pinks = p.parry.pinks[self.boss.pink as usize];
                let (mut suit, top) = (0, self.boss.top);
                for (i, x) in CARDS_X.iter().enumerate() {
                    let pink = [pinks.0, pinks.1].contains(&(i as u8 + 1));
                    let fade = rand_range(vfx_rng, p.parry.charge.0, p.parry.charge.1);
                    self.cards[i] = Card::new(x - 640.0, top, pink, suit, i % 2 == 1, fade);
                    suit = if pink { suit } else { (suit + 1) % 3 };
                }
                self.cue(Cue::CardsAppear);
                self.boss.wait(Step::CardsCharge, rand_range(rng, p.parry.charge.0, p.parry.charge.1));
            }
            Step::CardsCharge => {
                self.cards.iter_mut().for_each(Card::launch);
                self.cue(Cue::CardsLaunch);
                self.boss.end = true;
                self.boss.wait(Step::CardsRest, 0.0);
            }
            // `state = Idle`: el nivel lo ve en este cuadro y pide otro ataque en el siguiente
            Step::WandRest => self.boss.wait(Step::Next, 0.0),
            Step::CardsRest => {
                let b = &mut self.boss;
                (b.attacking, b.top) = (false, !b.top);
                b.pink = (b.pink + 1) % p.parry.pinks.len() as u8;
                b.wait(Step::Next, 0.0);
            }
        }
    }

    /// `idle_voice_sfx_cr`: solo gasta azar de efectos.
    pub(super) fn talk(&mut self, vfx_rng: &mut u32) {
        if self.boss.vox > 0 {
            self.boss.vox -= 1;
            if self.boss.vox == 0 {
                self.cue(Cue::IdleVox);
            }
        } else if self.boss.clip == IDLE {
            self.boss.vox = wait_frames(rand_range(vfx_rng, VOX.0, VOX.1));
        }
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.boss.clip, self.boss.t) = (clip, t);
        match clip {
            INTRO_CONTINUE => self.cue(Cue::IntroContinue),
            ATTACK_START => self.cue(Cue::AttackStart),
            ATTACK => self.cue(Cue::AttackLoop),
            ATTACK_END => self.cue(Cue::AttackEnd),
            IDLE => self.cue(Cue::IdleRock),
            _ => {}
        }
        // `SFX_StickTwirl` no reinicia el bucle si ya suena; los clips de ataque lo paran
        let twirl = matches!(clip, IDLE_START | IDLE);
        if twirl && !self.boss.twirl {
            self.cue(Cue::StickTwirl);
        }
        self.boss.twirl = twirl;
    }

    /// Un paso del Animator (y de `intro_cr`, que solo le da el trigger).
    pub(super) fn animate(&mut self, dt: f32) {
        self.boss.intro = self.boss.intro.saturating_sub(1);
        if self.boss.clip == INTRO && self.boss.intro == 0 {
            return self.go(INTRO_CONTINUE, 0.0);
        }
        // sin `exitTime`: corta el bucle donde este
        if self.boss.clip == ATTACK && core::mem::take(&mut self.boss.end) {
            return self.go(ATTACK_END, 0.0);
        }
        let Some(rest) = lap(&mut self.boss.t, dt, FRAMES[self.boss.clip as usize] / 24.0) else { return };
        match self.boss.clip {
            INTRO_CONTINUE => self.go(IDLE_START, rest),
            IDLE if core::mem::take(&mut self.boss.attack) => self.go(ATTACK_START, rest),
            IDLE_START | IDLE | ATTACK_END => self.go(IDLE, rest),
            ATTACK_START => self.go(ATTACK, rest),
            _ => {}
        }
    }
}
