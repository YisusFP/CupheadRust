//! Las tres bebidas (`DicePalaceBoozeLevelDecanter`, `Martini` y `Tumbler`): cada una espera, ataca y vuelve a esperar por su
//! cuenta. `step_*` es su corrutina; `Drink::animate`, su Animator.
use super::props::{DECANTER_DELAYS, HURRY, OLIVE_DELAY, WARNING};
use super::*;

pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
/// Solo el vaso: se llena antes de volcarse (`Attack_Start`).
pub const START: u8 = 2;
/// Solo el vaso: `Attack_Warning`.
pub const HOLD: u8 = 3;
pub const ATTACK: u8 = 4;
pub const DEATH: u8 = 5;

/// Cuadros (24 por segundo) de cada clip: licorera, martini y vaso.
const FRAMES: [[f32; 6]; 3] =
    [[30.0, 20.0, 1.0, 1.0, 42.0, 13.0], [25.0, 20.0, 1.0, 1.0, 38.0, 20.0], [28.0, 20.0, 20.0, 2.0, 19.0, 18.0]];
/// `ShootOlive` y `EnableSpray`: segundo del ataque en el que salen.
pub const OLIVE_AT: f32 = 1.25;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// Hasta `OnIntroEvent`.
    Asleep,
    Wait,
    /// Pidio atacar y espera a que su animacion llegue a donde toca.
    Asked,
    /// La licorera, hasta que cae el chorro; el vaso, con el liquido arriba.
    Warn,
    Attack,
    /// El martini busca una aceituna libre.
    Search,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Drink {
    pub hp: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    pub step: Step,
    left: u16,
    /// Turno en su lista de esperas (en el martini, aceituna que sigue).
    pub index: u8,
    seen: u8,
    /// Triggers `OnAttack` y `Continue`.
    attack: bool,
    go_on: bool,
    pub dead: bool,
    /// Explosiones de la muerte (1,5 s).
    pub blast: f32,
    bursts: super::super::super::boss::Bursts,
}

impl Drink {
    pub fn new(hp: f32, index: u8) -> Drink {
        Drink {
            hp,
            t: MINI_LEAD,
            clip: INTRO,
            step: Step::Asleep,
            left: wait_frames(MINI_ON_INTRO - MINI_LEAD),
            index,
            seen: 0,
            attack: false,
            go_on: false,
            dead: false,
            blast: 0.0,
            bursts: Default::default(),
        }
    }

    fn wait(&mut self, step: Step, secs: f32) {
        (self.step, self.left) = (step, wait_frames(secs));
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    /// Un paso del Animator de la bebida `who`. Devuelve `true` si paso por `OLIVE_AT` del ataque.
    pub fn animate(&mut self, who: usize, dt: f32) -> bool {
        if self.clip == HOLD && core::mem::take(&mut self.go_on) {
            self.go(ATTACK, 0.0);
            return false;
        }
        let before = self.t;
        let end = lap(&mut self.t, dt, FRAMES[who][self.clip as usize] / 24.0);
        let fired = self.clip == ATTACK && before < OLIVE_AT && self.t >= OLIVE_AT;
        let Some(rest) = end else { return fired };
        match self.clip {
            INTRO | ATTACK => self.go(IDLE, rest),
            IDLE if core::mem::take(&mut self.attack) => self.go(if who == TUMBLER { START } else { ATTACK }, rest),
            START => self.go(HOLD, rest),
            _ => {}
        }
        fired
    }

    /// Fija lo que falta de la espera en curso.
    #[cfg(test)]
    pub fn hold_for(&mut self, frames: u16) {
        self.left = frames;
    }

    pub fn die(&mut self) {
        self.go(DEATH, 0.0);
        (self.dead, self.blast) = (true, 1.5);
    }
}

impl BoozeState {
    /// `ATTACK_DELAY`: lo que se acortan las esperas.
    fn hurry(&self) -> f32 {
        self.drinks.iter().filter(|d| d.dead).count() as f32 * HURRY
    }

    /// Espera del turno `index` de una bebida.
    fn delay(&self, who: usize, index: u8) -> f32 {
        let base = match who {
            DECANTER => DECANTER_DELAYS[index as usize],
            TUMBLER => self.props().tumbler_delays[index as usize],
            _ => OLIVE_DELAY,
        };
        base - self.hurry()
    }

    /// Las tres corrutinas `attack_cr`.
    pub(super) fn step_drinks(&mut self, rng: &mut u32, player: (f32, f32)) {
        for who in [DECANTER, MARTINI, TUMBLER] {
            let mut d = self.drinks[who];
            if d.dead {
                continue;
            }
            d.left = d.left.saturating_sub(1);
            let ready = d.left == 0;
            match d.step {
                Step::Asleep if ready => d.wait(Step::Wait, self.delay(who, d.index)),
                Step::Wait if ready && who == MARTINI => (d.step, d.seen) = (Step::Search, 0),
                Step::Wait if ready => (d.step, d.attack) = (Step::Asked, true),
                Step::Search => self.search(&mut d),
                Step::Asked if who == DECANTER && d.clip == ATTACK => {
                    d.index = (d.index + 1) % DECANTER_DELAYS.len() as u8;
                    let (a, b) = self.props().spray;
                    d.wait(Step::Warn, rand_range(rng, a, b));
                    self.cue(Cue::DecanterAttack);
                }
                Step::Warn if who == DECANTER && ready => {
                    self.sprays.add(Spray { x: player.0, tick: 0, on: true });
                    self.cue(Cue::DecanterSpray);
                    d.wait(Step::Wait, self.delay(who, d.index));
                }
                Step::Asked if who == TUMBLER && d.clip == HOLD => d.wait(Step::Warn, WARNING),
                Step::Warn if ready => (d.step, d.go_on) = (Step::Attack, true),
                Step::Asked if who == MARTINI && d.clip == ATTACK => {
                    d.step = Step::Attack;
                    self.cue(Cue::MartiniAttack);
                }
                Step::Attack if d.clip == IDLE => {
                    if who == TUMBLER {
                        d.index = (d.index + 1) % self.props().tumbler_delays.len() as u8;
                    }
                    d.wait(Step::Wait, self.delay(who, d.index));
                    d.left += 1; // `yield return null` al final de la vuelta
                }
                _ => {}
            }
            self.drinks[who] = d;
        }
    }

    /// El martini mira una aceituna por cuadro; si todas vuelan, vuelve a esperar.
    fn search(&mut self, d: &mut Drink) {
        let n = self.props().olive_x.len() as u8;
        if !self.olives[d.index as usize].active {
            (d.step, d.attack) = (Step::Asked, true);
            return;
        }
        d.index = (d.index + 1) % n;
        d.seen += 1;
        if d.seen >= n {
            d.wait(Step::Wait, self.delay(MARTINI, 0));
            d.left += 1;
        }
    }

    pub(super) fn animate_drinks(&mut self, state: &mut GameState, dt: f32) {
        for who in [DECANTER, MARTINI, TUMBLER] {
            let fired = self.drinks[who].animate(who, dt);
            if fired && who == MARTINI {
                self.launch_olive();
            }
            let d = &mut self.drinks[who];
            if d.blast > 0.0 && !self.life.dead {
                d.blast -= dt;
                let (x, y, r) = BLAST[who];
                d.bursts.step(state, (x, y), r, dt);
            }
        }
    }
}
