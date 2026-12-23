//! HarbourPlatformingLevelLobster: cruza la pantalla de lado a lado entre LeftBoundary y RightBoundary, avisa cerca del
//! borde contrario y dispara apuntando. Se hunde al recibir 80 de dano (vuelve a los 5 s) o al salirse de su zona.
//! ranged_cr no hace nada en ella: el trigger "Shoot" no tiene transicion en Lobster.controller.
use super::super::camera::Cam;
use super::cr::{Wait, ease_in_out_sine, view_bounds};
use super::data::*;
use super::lobster_anim::*;
use super::shots::{self, SHOT_LOBSTER, SHOTS, Shot};
use super::types::Shape;
use crate::animctl::MiniAnimator;

/// EnemyDatabase "Lobster": vida, lobsterTuckTime, lobsterOffscreenTime, lobsterSpeed, lobsterWarningTime, lobsterY,
/// _projectileSpeed y _projectileGravity (AimMode.AimedAtPlayer).
const HP: f32 = 80.0;
const TUCK_TIME: f32 = 5.0;
const OFFSCREEN_TIME: f32 = 2.0;
const SPEED: f32 = 700.0;
const WARNING: f32 = 0.8;
const Y: f32 = -1060.0;
const SHOT_SPEED: f32 = 850.0;
const SHOT_GRAVITY: f32 = 15.0;
/// OffScreenPadding y attackPadding.
const OFFSCREEN: f32 = 350.0;
const ATTACK_PAD: f32 = -250.0;
const HIDDEN_Y: f32 = -5000.0;
const EMERGE_TIME: f32 = 0.6;
const EXPLODE_TIME: f32 = 1.0;
/// LevelBossDeathExploder.STEADY_DELAY: una explosion (y su temblor) cada 0.3 s mientras dura EXPLODE_TIME.
const BLAST_DELAY: f32 = 0.3;
const SINK_TIME: f32 = 1.5;
/// Escala en mundo tras `localScale = (+-1, 1, 1)` (padre "Lobster" 0.97).
const SCALE: f32 = 0.97;

/// main_cr / pop_down_cr.
const M_OFF: u8 = 0;
const M_HEAD: u8 = 1;
const M_EMERGE: u8 = 2;
const M_CROSS: u8 = 3;
const M_ATTACK: u8 = 4;
const M_LEAVE: u8 = 5;
const M_HIDDEN: u8 = 6;
const M_EXPLODE: u8 = 7;
const M_SINK: u8 = 8;
const M_TUCKED: u8 = 9;
const M_GONE: u8 = 10;
/// attack_cr (corrutina aparte: sigue viva si matan a la langosta a medio ataque).
const A_NONE: u8 = 0;
const A_START: u8 = 1;
const A_WARN: u8 = 2;
const A_YIELD: u8 = 3;
const A_FIRE: u8 = 4;

pub const EV_EMERGE: u8 = 1;
pub const EV_SINK: u8 = 2;
pub const EV_ATTACK: u8 = 4;
pub const EV_BLAST: u8 = 8;

#[derive(Clone, Copy)]
pub struct Lobster {
    st: u8,
    atk: u8,
    pub right: bool,
    popped: bool,
    dead: bool,
    leaving: bool,
    /// start_trigger_cr mide `dist`, cede y la mira en el cuadro siguiente.
    passed: bool,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    from_y: f32,
    t: f32,
    wait: Wait,
    atk_wait: Wait,
    blast: Wait,
    pub anim: MiniAnimator,
}

pub fn init() -> Lobster {
    Lobster {
        st: M_OFF,
        atk: A_NONE,
        right: true,
        popped: false,
        dead: false,
        leaving: false,
        passed: false,
        hp: HP,
        x: LOBSTER.0,
        y: LOBSTER.1,
        from_y: 0.0,
        t: 0.0,
        wait: Wait::default(),
        atk_wait: Wait::default(),
        blast: Wait::default(),
        anim: MiniAnimator::new(&TABLE, false),
    }
}

impl Lobster {
    pub fn gone(&self) -> bool {
        self.st == M_GONE
    }
    pub fn visible(&self) -> bool {
        !self.gone() && self.anim.state != S_OFF
    }
    /// BoxCollider2D (172.77 x 550, centro (47.06, -50)).
    pub fn shape(&self) -> Shape {
        let ox = if self.right { 47.06 } else { -47.06 } * SCALE;
        Shape::Box(self.x + ox, self.y - 50.0 * SCALE, 86.385 * SCALE, 275.0 * SCALE)
    }

    fn sign(&self) -> f32 {
        if self.right { 1.0 } else { -1.0 }
    }

    /// Ya paso `right` (yendo a la derecha) o `left` (a la izquierda).
    fn past(&self, left: f32, right: f32) -> bool {
        if self.right { self.x > right } else { self.x < left }
    }

    /// Popdown(dead).
    fn popdown(&mut self, dead: bool, dt: f32) -> u8 {
        if !self.popped {
            return 0;
        }
        self.popped = false;
        self.dead = dead;
        if self.leaving {
            self.anim.set_trigger(P_ONTUCK);
        } else {
            self.anim.play(S_TUCK);
        }
        if dead {
            self.wait = Wait::start(EXPLODE_TIME, dt);
            self.blast = Wait::start(0.0, dt);
            self.st = M_EXPLODE;
        } else {
            self.start_sink();
        }
        if self.leaving { 0 } else { EV_SINK }
    }

    fn start_sink(&mut self) {
        self.from_y = self.y;
        self.t = 0.0;
        self.st = M_SINK;
    }

    /// Cabeza de main_cr.
    fn head(&mut self, cam: &Cam, dt: f32) -> u8 {
        if self.leaving {
            self.st = M_GONE;
            return 0;
        }
        self.right = !self.right;
        let b = view_bounds(cam);
        self.x = if self.right { b.0 - OFFSCREEN } else { b.1 + OFFSCREEN };
        self.y = Y;
        if self.past(LOBSTER_LEFT_X, LOBSTER_RIGHT_X) {
            self.hide(dt);
            return 0;
        }
        let before = if self.right { self.x < LOBSTER_LEFT_X } else { self.x > LOBSTER_RIGHT_X };
        if before {
            // Sale del agua en el borde de su zona (pop_up_cr)
            self.x = if self.right { LOBSTER_LEFT_X } else { LOBSTER_RIGHT_X };
            self.anim.set_trigger(P_ONEMERGE);
            self.t = 0.0;
            self.st = M_EMERGE;
            return self.emerge(dt) | EV_EMERGE;
        }
        // Animator.Play no reinicia el estado que ya suena (Steam 234501 f2766-2772: sigue la misma vuelta de Idle)
        if self.anim.state != S_IDLE {
            self.anim.play(S_IDLE);
        }
        self.popped = true;
        self.st = M_CROSS;
        self.cross(cam, dt)
    }

    fn hide(&mut self, dt: f32) {
        self.y = HIDDEN_Y;
        self.wait = Wait::start(OFFSCREEN_TIME, dt);
        self.st = M_HIDDEN;
    }

    fn emerge(&mut self, dt: f32) -> u8 {
        if self.t < EMERGE_TIME {
            self.y += (Y - self.y) * ease_in_out_sine(0.0, 1.0, self.t / EMERGE_TIME);
            self.t += dt;
        } else {
            self.y = Y;
            self.popped = true;
            self.st = M_CROSS;
        }
        0
    }

    /// Avanza un cuadro; false si salio de su zona (Popdown(false)).
    fn advance(&mut self, dt: f32) -> bool {
        self.x += SPEED * dt * self.sign();
        !self.past(LOBSTER_LEFT_X, LOBSTER_RIGHT_X)
    }

    fn cross(&mut self, cam: &Cam, dt: f32) -> u8 {
        let b = view_bounds(cam);
        if self.past(b.0 - ATTACK_PAD, b.1 + ATTACK_PAD) {
            self.anim.set_trigger(P_ONATTACKSTART);
            self.atk = A_START;
            self.st = M_ATTACK;
        } else if !self.advance(dt) {
            return self.popdown(false, dt);
        }
        0
    }

    fn leave(&mut self, cam: &Cam, dt: f32) -> u8 {
        let b = view_bounds(cam);
        if self.past(b.0 - OFFSCREEN, b.1 + OFFSCREEN) {
            self.hide(dt);
        } else if !self.advance(dt) {
            return self.popdown(false, dt);
        }
        0
    }

    /// attack_cr. true = termino.
    fn attack(&mut self, dt: f32) -> (bool, u8) {
        match self.atk {
            A_START if self.anim.state == S_WARNING_LOOP => {
                self.atk_wait = Wait::start(WARNING, dt);
                self.atk = A_WARN;
            }
            A_WARN if self.atk_wait.poll(dt) => {
                self.anim.set_trigger(P_ATTACK);
                self.atk = A_YIELD;
                return (false, EV_ATTACK);
            }
            A_YIELD => self.atk = A_FIRE,
            _ => {}
        }
        if self.atk == A_FIRE && self.anim.state == S_ATTACK_TRANS_IDLE {
            self.atk = A_NONE;
            return (true, 0);
        }
        (false, 0)
    }

    /// Un cuadro. `px` = transform.position.x del jugador, `pc` = su centro. Devuelve EV_*.
    pub fn update(&mut self, cam: &Cam, px: f32, pc: (f32, f32), list: &mut [Shot; SHOTS], dt: f32) -> u8 {
        if self.gone() {
            return 0;
        }
        let passed =
            core::mem::replace(&mut self.passed, px >= if self.st == M_OFF { LOBSTER_ON_X } else { LOBSTER_OFF_X });
        self.leaving |= self.st != M_OFF && passed;
        let (fired, mut ev) = if self.atk != A_NONE { self.attack(dt) } else { (false, 0) };
        ev |= match self.st {
            M_OFF if passed => {
                self.passed = false;
                self.head(cam, dt)
            }
            M_HEAD => self.head(cam, dt),
            M_EMERGE => {
                self.emerge(dt);
                if self.st == M_CROSS { self.cross(cam, dt) } else { 0 }
            }
            M_CROSS => self.cross(cam, dt),
            M_ATTACK if fired => {
                self.st = M_LEAVE;
                self.leave(cam, dt)
            }
            M_LEAVE => self.leave(cam, dt),
            M_HIDDEN if self.wait.poll(dt) => self.head(cam, dt),
            M_EXPLODE => {
                let blast = self.blast.poll(dt);
                if blast {
                    self.blast = Wait::start(BLAST_DELAY, dt);
                }
                if self.wait.poll(dt) {
                    self.start_sink();
                }
                if blast { EV_BLAST } else { 0 }
            }
            M_SINK => {
                if self.t < SINK_TIME {
                    // easeInSine
                    let v = 1.0 - crate::math::cosf(self.t / SINK_TIME * core::f32::consts::FRAC_PI_2);
                    self.y = self.from_y + (LOBSTER.1 - self.from_y) * v;
                    self.t += dt;
                } else {
                    self.y = LOBSTER.1;
                    self.wait = Wait::start(if self.dead { TUCK_TIME } else { OFFSCREEN_TIME }, dt);
                    self.st = if self.leaving { M_GONE } else { M_TUCKED };
                }
                0
            }
            M_TUCKED if self.wait.poll(dt) => {
                self.hp = HP;
                self.head(cam, dt)
            }
            _ => 0,
        };
        if self.anim.step(&TABLE, dt) & (1 << EV_SHOOT) != 0 {
            // Shoot(): ProjectileRoot (0, -108) y LookAt2D(_target.center)
            let root = (self.x, self.y - 108.0 * SCALE);
            let rot = crate::math::atan2f(pc.1 - root.1, pc.0 - root.0).to_degrees();
            shots::spawn(list, SHOT_LOBSTER, root, rot, SHOT_SPEED, SHOT_GRAVITY);
        }
        ev
    }

    /// OnDamageTaken. Devuelve (llego a 0, EV_*).
    pub fn damage(&mut self, dmg: f32) -> (bool, u8) {
        self.hp -= dmg;
        if self.hp > 0.0 { (false, 0) } else { (true, self.die()) }
    }

    /// Die() = Popdown(true) (tambien en OnLevelEnd).
    pub fn die(&mut self) -> u8 {
        self.popdown(true, 0.0)
    }
}
