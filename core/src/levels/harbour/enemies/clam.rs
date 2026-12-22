//! HarbourPlatformingLevelClam: mientras el pulpo avanza, salta desde el borde izquierdo de la pantalla y dispara dos
//! perlas por salto. EnemyDatabase "Clam": 9999 de vida, ClamTimeSpeedUp 2, ClamTimeSpeedDown 3.45,
//! ClamMaxPointRange -500..-530, ClamShotCount 2, _projectileDelay 0.2-0.3, bala recta a 1 grado y 500 px/s.
use super::super::camera::Cam;
use super::clam_anim::*;
use super::cr::{Ranged, Wait, ease_in_out_sine, view_bounds};
use super::data::*;
use super::shots::{self, SHOT_CLAM, SHOTS, Shot};
use super::types::Shape;
use super::util::rnd;
use crate::animctl::MiniAnimator;

const HP: f32 = 9999.0;
const RANGE: f32 = 700.0;
const DELAY: (f32, f32) = (0.2, 0.3);
const UP_TIME: f32 = 2.0;
const DOWN_TIME: f32 = 3.45;
const TOP: (f32, f32) = (-500.0, -530.0);
const SHOT_COUNT: u8 = 2;
const DESPAWN: (f32, f32) = (3.5, 5.0);
/// `offset`: x sobre Bounds.xMin.
const OFFSET: f32 = 100.0;

const C_OFF: u8 = 0;
const C_UP: u8 = 1;
const C_DOWN: u8 = 2;
const C_WAIT: u8 = 3;
const C_FALL: u8 = 4;
const C_DESPAWN: u8 = 5;
const C_GONE: u8 = 6;

#[derive(Clone, Copy)]
pub struct Clam {
    st: u8,
    count: u8,
    /// Collider2D y DamageReceiver encendidos (Show / Hide). Al cargar la escena estan encendidos.
    pub on: bool,
    /// Ya es hija de la camara.
    attached: bool,
    ending: bool,
    pub hp: f32,
    pub x: f32,
    pub y: f32,
    top: f32,
    t: f32,
    wait: Wait,
    cr: Ranged,
    pub anim: MiniAnimator,
}

pub fn init() -> Clam {
    Clam {
        st: C_OFF,
        count: 0,
        on: true,
        attached: false,
        ending: false,
        hp: HP,
        x: CLAM.0,
        y: CLAM.1,
        top: 0.0,
        t: 0.0,
        wait: Wait::default(),
        cr: Ranged::default(),
        anim: MiniAnimator::new(&TABLE, false),
    }
}

impl Clam {
    pub fn on_start(&mut self, rng: &mut u32) {
        self.cr.start(rng, DELAY);
    }
    pub fn gone(&self) -> bool {
        self.st == C_GONE
    }
    pub fn visible(&self) -> bool {
        !self.gone() && self.anim.state != S_OFF
    }
    /// BoxCollider2D (160.32 x 49.6, centro (0, -11.7), escala 0.9; el giro de -0.65 grados no se nota).
    pub fn shape(&self) -> Shape {
        Shape::Box(self.x, self.y - 11.7 * 0.9, 160.32 * 0.45, 49.6 * 0.45)
    }

    /// Popup() y la cabeza de pop_up_cr. La primera vez la llama el parry que arranca el pulpo (octopus.Started()).
    pub fn popup(&mut self, cam: &Cam, rng: &mut u32, dt: f32) {
        self.attached = true;
        self.top = rnd(rng, TOP);
        self.x = view_bounds(cam).0 + OFFSET;
        self.on = true;
        self.anim.set_trigger(P_ONPOPUP);
        self.st = C_UP;
        self.y = CLAM.1;
        self.t = dt;
    }

    /// El Animator entra en "Fast" en el mismo cuadro del parry.
    pub fn settle(&mut self) {
        self.anim.step(&TABLE, 0.0);
    }

    /// Hide(): apaga el collider y vuelve a llamar a OnStart().
    fn hide(&mut self, rng: &mut u32) {
        self.count = 0;
        self.on = false;
        self.anim.play(S_OFF);
        self.on_start(rng);
    }

    /// Un cuadro. Devuelve true si suena AttackSFX.
    pub fn update(&mut self, cam: &Cam, pc: (f32, f32), list: &mut [Shot; SHOTS], rng: &mut u32, dt: f32) -> bool {
        if self.gone() {
            return false;
        }
        if self.attached && self.st != C_FALL {
            self.x = view_bounds(cam).0 + OFFSET;
        }
        self.ending |= pc.0 > CLAM_OFF_X;
        match self.st {
            C_UP => {
                if self.t < UP_TIME {
                    self.y = ease_in_out_sine(CLAM.1, self.top, self.t / UP_TIME);
                    self.t += dt;
                } else {
                    self.anim.set_trigger(P_ONSLOWDOWN);
                    self.y = self.top;
                    self.t = 0.0;
                    self.st = C_DOWN;
                }
            }
            C_DOWN => {
                if self.t < DOWN_TIME {
                    self.y = ease_in_out_sine(self.top, CLAM.1, self.t / DOWN_TIME);
                    self.t += dt;
                } else {
                    self.hide(rng);
                    self.y = CLAM.1;
                    self.wait = Wait::start(rnd(rng, DELAY), dt);
                    self.st = C_WAIT;
                }
            }
            C_WAIT if self.wait.poll(dt) => {
                if self.ending {
                    self.st = C_GONE;
                    return false;
                }
                self.popup(cam, rng, dt);
            }
            C_FALL => {
                // fall_cr: (-400, 200) y -100 de gravedad por cuadro
                let b = view_bounds(cam);
                if self.y > b.2 - 100.0 {
                    self.x -= 400.0 * dt;
                    self.y += (200.0 + self.t) * dt;
                    self.t -= 100.0;
                } else {
                    self.wait = Wait::start(rnd(rng, DESPAWN), dt);
                    self.st = C_DESPAWN;
                }
            }
            C_DESPAWN if self.wait.poll(dt) => {
                self.hide(rng);
                self.popup(cam, rng, dt);
            }
            _ => {}
        }
        let (dx, dy) = (pc.0 - self.x, pc.1 - self.y);
        let mut sfx = false;
        if self.cr.step(dx * dx + dy * dy <= RANGE * RANGE, self.anim.state == S_SHOOT, dt) && self.count < SHOT_COUNT {
            self.count += 1;
            self.anim.set_trigger(P_SHOOT);
            sfx = true;
        }
        if self.anim.step(&TABLE, dt) & (1 << EV_SHOOT) != 0 {
            shots::spawn(list, SHOT_CLAM, (self.x + CLAM_ROOT.0, self.y + CLAM_ROOT.1), 1.0, 500.0, 0.0);
        }
        sfx
    }

    /// OnDamageTaken. true = llego a 0.
    pub fn damage(&mut self, dmg: f32) -> bool {
        self.hp -= dmg;
        if self.hp <= 0.0 {
            self.die();
        }
        self.hp <= 0.0
    }

    /// Die() (tambien en OnLevelEnd): se deshace y cae.
    pub fn die(&mut self) {
        if self.gone() {
            return;
        }
        self.on = false;
        self.anim.play(S_OFF);
        self.t = 0.0;
        self.st = C_FALL;
    }
}
