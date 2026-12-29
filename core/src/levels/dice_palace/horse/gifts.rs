//! Phear Lap (`DicePalaceFlyingHorseLevelHorse`) y sus regalos (`...LevelPresent`): el caballo galopa, cada tanto lanza uno,
//! el regalo vuela a su sitio, espera un segundo y estalla en ocho herraduras.
use super::props::{AIM, BULLET_SPEED, FUSE, GIFT_X, GIFT_Y, SPREAD, TEXT_LEN};
use super::*;
use crate::math::sqrtf;

pub const HIDDEN: u8 = 0;
pub const INTRO: u8 = 1;
pub const IDLE: u8 = 2;
pub const ATTACK: u8 = 3;
pub const DEATH: u8 = 4;
/// Segundos de cada clip.
const LEN: [f32; 5] = [0.25, 28.0 / 24.0, 14.0 / 24.0, 41.0 / 24.0, 11.0 / 24.0];
/// Eventos `AttackVox` de la entrada y `SpawnPresent` del ataque.
const VOX_AT: f32 = 22.0 / 24.0;
const THROW_AT: f32 = 17.0 / 24.0;
/// `intro_cr`: segundos desde que carga la escena hasta el trigger `Continue`.
const SHOW_AT: f32 = 2.0;
/// `ProjectileRoot`.
const THROW_FROM: (f32, f32) = (332.4, 136.4);
/// `OnDieAnimationComplete` del regalo.
const WRAP_LEN: f32 = 13.0 / 24.0;

pub const MAX_GIFTS: usize = 4;
pub const MAX_SHOES: usize = 40;
/// `kind` de las herraduras.
pub const SHOE: u8 = 1;
pub const SHOE_PINK: u8 = 2;
/// Collider de la herradura: circulo corrido, que gira con ella.
const SHOE_R: f32 = 31.278;
const SHOE_OFF: (f32, f32) = (-0.501, -1.743);

#[repr(u8)]
#[derive(Clone, Copy, PartialEq, Debug)]
pub enum Step {
    /// Hasta `OnLevelStart`.
    Asleep,
    Wait,
    /// Pidio atacar y espera a que acabe la vuelta del galope.
    Asked,
    Throwing,
    /// Cuadro de mas entre el ataque y la espera (`yield return null`).
    Rest,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Boss {
    /// Segundos en el clip.
    pub t: f32,
    pub clip: u8,
    pub step: Step,
    left: u16,
    /// Triggers `Continue` y `OnAttack`.
    ready: bool,
    attack: bool,
    /// `giftPosXIndex` y `giftPosYIndex`.
    turn: (u8, u8),
    /// `playerAimCounter` y `playerAimMaxCounter`.
    thrown: u8,
    aim_after: u8,
}

/// Turno que sigue. El original lo compara con el largo del texto de esa entrada ("100" = 3), no con cuantas hay: tras el
/// sorteo solo se repiten las entradas 0 a 3. Comprobado en la traza (salen la 8, la 0, la 1 y la 2): se queda asi.
pub fn next_turn(i: u8) -> u8 {
    if i < TEXT_LEN { i + 1 } else { 0 }
}

impl Boss {
    pub fn new(rng: &mut u32) -> Boss {
        Boss {
            t: LEAD,
            clip: HIDDEN,
            step: Step::Asleep,
            // se cuenta desde que carga la escena: el trigger llega justo despues de la vuelta de los 2 s, no antes
            left: wait_frames(SHOW_AT) - (LEAD / UNITY_DT) as u16,
            ready: false,
            attack: false,
            turn: (rand_int(rng, 0, GIFT_X.len() as i32) as u8, rand_int(rng, 0, GIFT_Y.len() as i32) as u8),
            thrown: 0,
            aim_after: rand_int(rng, AIM.0, AIM.1) as u8,
        }
    }

    /// Repite el sorteo de una pelea de Steam.
    #[cfg(test)]
    pub fn replay(&mut self, turn: (u8, u8), aim_after: u8) {
        (self.turn, self.aim_after) = (turn, aim_after);
    }

    pub fn die(&mut self) {
        (self.clip, self.t) = (DEATH, 0.0);
    }

    pub fn body(&self) -> Boxed {
        let table: &[areas::Area] = match self.clip {
            HIDDEN => &areas::INTRO[..1],
            INTRO => &areas::INTRO,
            ATTACK => &areas::ATTACK,
            _ => &areas::IDLE,
        };
        areas::area(table, self.t, BOSS_AT)
    }
}

pub const FLY: u8 = 1;
pub const TICK: u8 = 2;
/// Ya estallo; se desarma en el cuadro siguiente.
const BURST: u8 = 3;
pub const WRAP: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Gift {
    pub x: f32,
    pub y: f32,
    pub goal: (f32, f32),
    /// Segundos en el clip.
    pub t: f32,
    left: u16,
    /// 0 = casilla libre.
    pub st: u8,
}

impl Slot for Gift {
    fn is_free(&self) -> bool {
        self.st == 0
    }
}

impl Gift {
    /// El collider se apaga al desarmarse.
    pub fn area(&self) -> Option<Boxed> {
        matches!(self.st, FLY | TICK | BURST).then_some((self.x - 0.604, self.y + 3.027, 49.724, 60.363))
    }

    /// `move_cr`. Devuelve `true` en el cuadro en que estalla.
    fn step(&mut self, speed: f32, dt: f32) -> bool {
        self.t += dt;
        match self.st {
            FLY if (self.x, self.y) == self.goal => (self.st, self.left) = (TICK, wait_frames(FUSE)),
            FLY => {
                let (dx, dy) = (self.goal.0 - self.x, self.goal.1 - self.y);
                let (far, reach) = (sqrtf(dx * dx + dy * dy), speed * dt);
                if far <= reach {
                    (self.x, self.y) = self.goal;
                } else {
                    self.x += dx / far * reach;
                    self.y += dy / far * reach;
                }
            }
            TICK => {
                self.left = self.left.saturating_sub(1);
                if self.left == 0 {
                    self.st = BURST;
                    return true;
                }
            }
            BURST => (self.st, self.t) = (WRAP, 0.0),
            _ if self.t >= WRAP_LEN => self.st = 0,
            _ => {}
        }
        false
    }
}

/// Centro del collider de una herradura.
pub fn shoe_center(p: &Proj) -> (f32, f32) {
    let (ux, uy) = (p.vx / BULLET_SPEED, p.vy / BULLET_SPEED);
    (p.x + SHOE_OFF.0 * ux - SHOE_OFF.1 * uy, p.y + SHOE_OFF.0 * uy + SHOE_OFF.1 * ux)
}

impl HorseState {
    /// `FixedUpdate` de las herraduras. Se borran a 150 px fuera de la pantalla.
    pub(super) fn step_shoes(&mut self, dt: f32) {
        for p in self.shoes.active_mut().iter_mut().filter(|p| p.kind != 0) {
            p.step(&Motion::Linear, (0.0, 0.0), 0.0, dt);
            if p.x.abs() > 640.0 + 150.0 || p.y.abs() > 360.0 + 150.0 || p.ttl <= 0.0 {
                p.kind = 0;
            }
        }
        self.shoes.trim();
    }

    /// `intro_cr` y `presents_cr`. `go` = `OnLevelStart` en este cuadro.
    pub(super) fn step_boss(&mut self, go: bool) {
        let wait = wait_frames(self.props().gift_delay);
        let b = &mut self.boss;
        b.left = b.left.saturating_sub(1);
        match b.step {
            Step::Asleep if go => (b.step, b.left) = (Step::Wait, wait),
            Step::Asleep if b.left == 0 && b.clip == HIDDEN && !b.ready => {
                b.ready = true;
                self.cue(Cue::Intro);
            }
            Step::Wait if b.left == 0 => (b.step, b.attack) = (Step::Asked, true),
            Step::Asked if b.clip == ATTACK => {
                b.step = Step::Throwing;
                self.cue(Cue::Attack);
            }
            Step::Throwing if b.clip != ATTACK => b.step = Step::Rest,
            Step::Rest => (b.step, b.left) = (Step::Wait, wait),
            _ => {}
        }
    }

    /// El Animator del caballo, con sus eventos.
    pub(super) fn animate_boss(&mut self, rng: &mut u32, player: (f32, f32), dt: f32) {
        let b = &mut self.boss;
        let before = b.t;
        if b.clip == DEATH {
            b.t += dt;
            return;
        }
        let end = lap(&mut b.t, dt, LEN[b.clip as usize]);
        let passed = |at: f32, now: f32| before < at && now >= at;
        let (vox, throw) = (b.clip == INTRO && passed(VOX_AT, b.t), b.clip == ATTACK && passed(THROW_AT, b.t));
        if let Some(rest) = end {
            let next = match b.clip {
                HIDDEN if core::mem::take(&mut b.ready) => INTRO,
                HIDDEN => HIDDEN,
                IDLE if core::mem::take(&mut b.attack) => ATTACK,
                _ => IDLE,
            };
            (b.clip, b.t) = (next, rest);
            match next {
                IDLE => self.cue(Cue::Trot),
                ATTACK => self.cue(Cue::Vox),
                _ => {}
            }
        }
        if vox {
            self.cue(Cue::Vox);
        }
        if throw {
            self.throw_gift(rng, player, dt);
        }
    }

    /// `spawn_present_cr`.
    pub(super) fn throw_gift(&mut self, rng: &mut u32, player: (f32, f32), dt: f32) {
        let speed = self.props().gift_speed;
        let b = &mut self.boss;
        let goal = if b.thrown >= b.aim_after {
            (b.thrown, b.aim_after) = (0, rand_int(rng, AIM.0, AIM.1) as u8);
            player
        } else {
            b.thrown += 1;
            (-640.0 + GIFT_X[b.turn.0 as usize], 360.0 - GIFT_Y[b.turn.1 as usize])
        };
        b.turn = (next_turn(b.turn.0), next_turn(b.turn.1));
        let mut gift = Gift { x: THROW_FROM.0, y: THROW_FROM.1, goal, t: 0.0, left: 0, st: FLY };
        // su corrutina da el primer paso al crearse
        gift.step(speed, dt);
        gift.t = 0.0;
        self.gifts.add(gift);
    }

    pub(super) fn step_gifts(&mut self, rng: &mut u32, dt: f32) {
        let speed = self.props().gift_speed;
        for i in 0..self.gifts.used() {
            let gift = &mut self.gifts[i];
            if gift.st != 0 && gift.step(speed, dt) {
                let (x, y) = (gift.x, gift.y);
                self.burst(rng, x, y);
            }
        }
        self.gifts.trim();
    }

    /// Ocho herraduras, una de ellas rosa.
    pub(super) fn burst(&mut self, rng: &mut u32, x: f32, y: f32) {
        let pink = rand_int(rng, 0, SPREAD as i32) as usize;
        for i in 0..SPREAD {
            let (ux, uy) = super::super::super::proj::rotate(1.0, 0.0, i as f32 * 45.0);
            let kind = if i == pink { SHOE_PINK } else { SHOE };
            let (vx, vy) = (ux * BULLET_SPEED, uy * BULLET_SPEED);
            self.shoes.add(Proj { kind, tag: i as u8, x, y, vx, vy, r: SHOE_R, ttl: 10.0, ..Proj::default() });
        }
        self.cue(Cue::Burst);
    }
}
