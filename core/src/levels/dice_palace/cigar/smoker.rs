//! `DicePalaceCigarLevelCigar`: escupe, se consume en un cenicero y vuelve a salir en el otro. `think` son sus corrutinas
//! (`intro_cr`, `attack_cr`, `finish_teleport_cr`) y `animate`, su Animator con los eventos de los clips.
use super::props::Props;
use super::*;

/// `Intro_Start`, en bucle hasta los 2 s de la escena.
pub const INTRO: u8 = 0;
/// `Intro_End`.
pub const WAKE: u8 = 1;
pub const IDLE: u8 = 2;
pub const ATTACK: u8 = 3;
/// `Teleport`: se deshace en ceniza.
pub const VANISH: u8 = 4;
/// `Teleport_Warning`: ceniza que tiembla en el otro cenicero.
pub const HIDDEN: u8 = 5;
/// `Teleport_End`.
pub const APPEAR: u8 = 6;
pub const DEATH: u8 = 7;
pub const DEATH_LOOP: u8 = 8;

/// Cuadros (24 por segundo) de cada clip.
const FRAMES: [f32; 9] = [6.0, 24.0, 17.0, 31.0, 41.0, 2.0, 41.0, 15.0, 14.0];

/// Reloj de la escena, medido en las tres trazas. `OnIntroEvent` cae 118 cuadros antes de `WALLOP!` (117, 118 y 118, contando
/// hacia atras desde el primer fantasma) y `Continue` 89 antes. `MINI_ON_INTRO` son los 1,5 s de la suma, sin el cuadro que
/// pierde cada `yield`.
const ON_INTRO: f32 = 1.575;
const CONTINUE: f32 = 2.058;

/// Eventos de los clips, en segundos.
const SPIT_AT: f32 = 22.0 / 24.0;
const UNTURN_AT: f32 = 34.0 / 24.0;
const SWITCH_AT: f32 = 40.0 / 24.0;
const ROTATE_AT: f32 = 6.0 / 24.0;

/// `transform` de los cuatro `*SpawnPointFacing*`, por lado (izquierdo, derecho): mirando al centro y de espaldas a el.
const HOME: [f32; 2] = [-398.0, 370.0];
const AWAY: [f32; 2] = [-474.0, 442.0];
/// Donde lo deja la escena al empezar (`Cigar`).
const START_X: f32 = 377.0;
pub const Y: f32 = 116.0;

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// Hasta `OnIntroEvent`.
    Asleep,
    Hesitate,
    /// Pidio atacar y espera a que `Idle` acabe su vuelta.
    Asked,
    Firing,
    /// `warningDelay` antes de irse.
    Rest,
    Leaving,
    Arriving,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Smoker {
    pub x: f32,
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    pub step: Step,
    left: u16,
    /// Cuadros hasta el trigger `Continue` (el de `intro_cr` o el de `finish_teleport_cr`); 0 = nadie lo espera.
    go_in: u16,
    /// `spitAttackCountIndex` y `spitAttackDirectionIndex`.
    pub turn: u8,
    pub spin_turn: u8,
    /// `counter`.
    fired: u8,
    /// Triggers `IsAttacking`, `OnStateChange` y `Continue`.
    attack: bool,
    leave: bool,
    go_on: bool,
    /// `onRightSpawn`.
    pub on_right: bool,
    /// Girado 180 grados: mira y escupe a la derecha.
    pub turned: bool,
    /// `facingBack`: salio mirando hacia fuera porque el jugador estaba detras.
    pub behind: bool,
}

/// Lo que pasa en un paso del Animator y no es cosa suya.
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Event {
    None,
    Spit,
    Sound(Cue),
}

impl Smoker {
    pub fn new(turn: u8, spin_turn: u8) -> Smoker {
        Smoker {
            x: START_X,
            t: MINI_LEAD,
            clip: INTRO,
            step: Step::Asleep,
            left: wait_frames(ON_INTRO - MINI_LEAD),
            go_in: wait_frames(CONTINUE - MINI_LEAD),
            turn,
            spin_turn,
            fired: 0,
            attack: false,
            leave: false,
            go_on: false,
            on_right: true,
            turned: false,
            behind: false,
        }
    }

    /// Hacia donde mira y escupe: -1 izquierda, 1 derecha.
    pub fn dir(&self) -> f32 {
        if self.turned { 1.0 } else { -1.0 }
    }

    /// Esta despierto: `OnIntroEvent` ya paso.
    pub fn awake(&self) -> bool {
        self.step != Step::Asleep
    }

    fn wait(&mut self, step: Step, frames: u16) {
        (self.step, self.left) = (step, frames);
    }

    fn go(&mut self, clip: u8, t: f32) {
        (self.clip, self.t) = (clip, t);
    }

    /// Las corrutinas. Devuelve `true` en el cuadro en que `finish_teleport_cr` lo deja salir.
    pub fn think(&mut self, p: &Props) -> bool {
        let mut back = false;
        if self.go_in > 0 {
            self.go_in -= 1;
            self.go_on = self.go_in == 0;
            back = self.go_on && self.clip != INTRO;
        }
        self.left = self.left.saturating_sub(1);
        let ready = self.left == 0;
        // `yield return null` despues de cada `WaitForAnimationToEnd`
        let hesitate = wait_frames(p.hesitate);
        match self.step {
            Step::Asleep if ready => self.wait(Step::Hesitate, hesitate),
            Step::Hesitate if ready => {
                self.fired += 1;
                (self.step, self.attack) = (Step::Asked, true);
            }
            Step::Asked if self.clip == ATTACK => self.step = Step::Firing,
            Step::Firing if self.clip != ATTACK => {
                if self.fired <= p.shots[self.turn as usize] {
                    self.wait(Step::Hesitate, hesitate + 1);
                } else {
                    self.fired = 0;
                    self.turn = (self.turn + 1) % p.shots.len() as u8;
                    self.spin_turn = (self.spin_turn + 1) % p.clockwise.len() as u8;
                    self.wait(Step::Rest, wait_frames(p.warning) + 1);
                }
            }
            Step::Rest if ready => (self.step, self.leave) = (Step::Leaving, true),
            Step::Leaving if self.clip == APPEAR => self.step = Step::Arriving,
            Step::Arriving if self.clip != APPEAR => self.wait(Step::Hesitate, hesitate + 1),
            _ => {}
        }
        back
    }

    /// Un paso del Animator.
    pub fn animate(&mut self, p: &Props, player_x: f32, dt: f32) -> Event {
        if matches!(self.clip, INTRO | HIDDEN) && core::mem::take(&mut self.go_on) {
            self.go(if self.clip == INTRO { WAKE } else { APPEAR }, 0.0);
            return Event::None;
        }
        let before = self.t;
        let end = lap(&mut self.t, dt, FRAMES[self.clip as usize] / 24.0);
        let now = self.t;
        let passed = |at: f32| before < at && now >= at;
        if let Some(rest) = end {
            match self.clip {
                WAKE | ATTACK | APPEAR => self.go(IDLE, rest),
                IDLE if core::mem::take(&mut self.leave) => {
                    self.go(VANISH, rest);
                    return Event::Sound(Cue::Teleport);
                }
                IDLE if core::mem::take(&mut self.attack) => {
                    self.go(ATTACK, rest);
                    return Event::Sound(Cue::Attack);
                }
                VANISH => self.go(HIDDEN, rest),
                DEATH => {
                    self.go(DEATH_LOOP, rest);
                    return Event::Sound(Cue::DeathEnd);
                }
                DEATH_LOOP => return Event::Sound(Cue::DeathEnd),
                _ => {}
            }
            return Event::None;
        }
        match self.clip {
            WAKE if passed(3.0 / 24.0) => return Event::Sound(Cue::IntroLoopEnd),
            WAKE if passed(4.0 / 24.0) => return Event::Sound(Cue::VoiceIntro),
            ATTACK if passed(SPIT_AT) => return Event::Spit,
            VANISH if passed(2.0 / 24.0) => return Event::Sound(Cue::VoiceTeleport),
            VANISH if passed(UNTURN_AT) => self.face_center(),
            VANISH if passed(SWITCH_AT) => {
                self.switch_sides(p);
                return Event::Sound(Cue::WarningLoop);
            }
            APPEAR if passed(ROTATE_AT) => self.rotate(player_x),
            DEATH if passed(11.0 / 24.0) => return Event::Sound(Cue::DeathEnd),
            _ => {}
        }
        Event::None
    }

    /// `CheckIfBackward`: antes de irse vuelve a mirar al centro.
    fn face_center(&mut self) {
        if self.behind {
            self.turned = !self.turned;
            self.x = HOME[self.on_right as usize];
            self.behind = false;
        }
    }

    /// `SwitchSides`.
    fn switch_sides(&mut self, p: &Props) {
        self.on_right = !self.on_right;
        if !self.behind {
            self.turned = !self.turned;
        }
        self.x = HOME[self.on_right as usize];
        self.go_in = wait_frames(p.warning);
    }

    /// `Rotate`: si el jugador esta entre el cenicero y el borde, sale mirando hacia el.
    fn rotate(&mut self, player_x: f32) {
        self.behind = if self.on_right { player_x > self.x } else { player_x < self.x };
        if self.behind {
            self.x = AWAY[self.on_right as usize];
            self.turned = !self.turned;
        }
    }

    /// Fija lo que falta para que `finish_teleport_cr` lo deje salir.
    #[cfg(test)]
    pub fn hold_for(&mut self, frames: u16) {
        self.go_in = frames;
    }

    /// `OnDeath`: `StopAllCoroutines` y el trigger, que entra desde cualquier estado.
    pub fn die(&mut self) {
        self.go(DEATH, 0.0);
    }
}
