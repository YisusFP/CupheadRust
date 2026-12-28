//! Objetos del tramo del pulpo: HarbourPlatformingLevelOctopus (autoscroll, gema rosa y disparo contra los icebergs),
//! las HarbourPlatformingLevelTentaclePlatform que se hunden y los ParrySwitch de las boyas.
use super::super::camera::{self, Cam};
use super::cr::Wait;
use super::data::*;
use super::octopus_anim::*;
use super::shots::OctoShot;
use crate::animctl::MiniAnimator;

/// Campos serializados del pulpo: scrollMinMax.min, speedupMultiplier, accelerationTime, holdSpeedTime,
/// deccelerationTime, gemOffTime (tuckDownDelay = 0).
const ATTACH_X: f32 = -300.0;
const SPEEDUP: f32 = 1.5;
const ACCEL_TIME: f32 = 0.25;
const HOLD_TIME: f32 = 2.0;
const DECEL_TIME: f32 = 1.0;
const GEM_OFF_TIME: f32 = 1.5;
/// disable_cr: baja 500 px a 300 px/s y vuelve; end_octopus_cr: 1000 px a 100 px/s.
const TUCK: f32 = 500.0;
const TUCK_SPEED: f32 = 300.0;
const END_DROP: f32 = 1000.0;
const END_SPEED: f32 = 100.0;
/// idle_bounce_cr: velocidad angular y amplitud (px por paso; un paso cada dos cuadros).
const BOUNCE_SPEED: f32 = 7.0;
const BOUNCE_SIZE: f32 = 2.0;
/// HarbourPlatformingLevelOctopusHead: LevelPlatform hija, relativa al pulpo.
pub const HEAD: (f32, f32) = (75.44, -0.92);
/// GemPink: BoxCollider2D (80 x 83.3, centro (-4, 308.4)) con escala 0.92.
const GEM: (f32, f32, f32, f32) = (-4.0 * 0.92, 308.4 * 0.92, 40.0 * 0.92, 41.65 * 0.92);
/// BottomLayer (CollisionChild): 316.4 x 287.17, centro (-4.7, -101.4).
const BODY: (f32, f32, f32, f32) = (-4.7 * 0.92, -101.4 * 0.92, 316.4 * 0.46, 287.17 * 0.46);

/// Fases: quieto, camara en marcha, sobre la camara, hundiendose y destruido.
pub const O_IDLE: u8 = 0;
pub const O_START: u8 = 1;
pub const O_RIDE: u8 = 2;
pub const O_END: u8 = 3;
pub const O_GONE: u8 = 4;

pub const EV_SHOOT_SFX: u8 = 1;
pub const EV_SQUISH: u8 = 2;

#[derive(Clone, Copy)]
pub struct Octopus {
    pub phase: u8,
    /// disable_cr: 0 = no, 1 = baja, 2 = espera, 3 = sube.
    pub tuck: u8,
    pub gem: bool,
    /// Cuadros de idle_bounce_cr hasta el siguiente paso.
    skip: u8,
    gem_wait: Option<Wait>,
    pub x: f32,
    pub y: f32,
    /// y de destino de disable_cr / end_octopus_cr.
    goal: f32,
    angle: f32,
    since_shot: f32,
    /// transform.position de la camara en el cuadro anterior (el pulpo es su hijo en O_RIDE).
    cam: (f32, f32),
    pub anim: MiniAnimator,
}

pub fn init() -> Octopus {
    Octopus {
        phase: O_IDLE,
        tuck: 0,
        gem: true,
        skip: 0,
        gem_wait: None,
        x: OCTOPUS.0,
        y: OCTOPUS.1,
        goal: 0.0,
        angle: 0.0,
        since_shot: 1000.0,
        cam: (0.0, 0.0),
        anim: MiniAnimator::new(&TABLE, false),
    }
}

impl Octopus {
    /// Started(): isMoving.
    pub fn started(&self) -> bool {
        self.phase == O_START || self.phase == O_RIDE
    }
    fn at(&self, b: (f32, f32, f32, f32)) -> (f32, f32, f32, f32) {
        (self.x + b.0, self.y + b.1, b.2, b.3)
    }
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        (self.phase != O_GONE).then(|| self.at(BODY))
    }
    pub fn gem_box(&self) -> Option<(f32, f32, f32, f32)> {
        (self.phase != O_GONE && self.gem).then(|| self.at(GEM))
    }
    /// Switched() (OnParryPostPause). Devuelve true la primera vez, que pone en marcha el paseo.
    pub fn press(&mut self, cam: &mut Cam, dt: f32) -> bool {
        self.gem = false;
        let first = self.phase == O_IDLE;
        if first {
            self.phase = O_START;
            camera::start_auto(cam, dt);
            self.anim.set_trigger(P_STARTOCTOPUS);
        } else {
            self.anim.set_trigger(P_SHOOT);
        }
        // El Animator ya entra en "Shoot" al acabar la pausa
        self.anim.step(&TABLE, 0.0);
        first
    }
    /// OnCollisionPlayerProjectile: acelera el paseo.
    pub fn on_player_shot(&mut self) {
        if self.tuck == 0 {
            self.since_shot = 0.0;
        }
    }
    /// Una bala lo toco en este cuadro (trigger PlayerShooting de su Animator).
    pub fn struck(&self) -> bool {
        self.since_shot == 0.0
    }
    /// OnCollision con un iceberg: se agacha.
    pub fn hit_iceberg(&mut self) -> u8 {
        if self.tuck != 0 {
            return 0;
        }
        self.tuck = 1;
        self.goal = self.y - TUCK;
        EV_SQUISH
    }

    /// El transform sigue a la camara (hijo de CupheadLevelCamera.transform).
    pub fn follow(&mut self, cam: &Cam) {
        let p = cam.pos();
        if self.phase == O_RIDE {
            self.x += p.0 - self.cam.0;
            self.y += p.1 - self.cam.1;
        }
        self.cam = p;
    }

    /// Update y corrutinas. Devuelve EV_*.
    pub fn update(&mut self, cam: &mut Cam, shot: &mut OctoShot, dt: f32) -> u8 {
        if self.phase == O_GONE {
            return 0;
        }
        let mut ev = 0;
        if self.started() && self.x > OCTOPUS_END_X {
            // StartEndingAutoscroll -> end_octopus_cr
            self.phase = O_END;
            cam.auto = false;
            self.goal = self.y - END_DROP;
        }
        self.since_shot += dt;
        let step = dt * (SPEEDUP - 1.0);
        cam.auto_mult = if self.tuck != 0 || self.since_shot > HOLD_TIME {
            (cam.auto_mult - step / DECEL_TIME).max(1.0)
        } else {
            (cam.auto_mult + step / ACCEL_TIME).min(SPEEDUP)
        };
        if self.phase == O_START && self.x <= cam.pos().0 + ATTACH_X {
            self.phase = O_RIDE;
            cam.offset = true;
        } else if self.phase >= O_RIDE {
            self.bounce(dt);
        }
        ev |= self.tuck_step(dt);
        if self.phase == O_END {
            self.y -= END_SPEED * dt;
            if self.y <= self.goal {
                self.phase = O_GONE;
                cam.offset = false;
            }
        }
        if let Some(w) = &mut self.gem_wait
            && w.poll(dt)
        {
            self.gem_wait = None;
            self.gem = true;
        }
        let speed = if self.anim.state == S_IDLE { cam.auto_mult } else { 1.0 };
        if self.anim.step(&TABLE, dt * speed) & (1 << EV_SHOOT) != 0 {
            *shot = OctoShot::new((self.x + OCTOPUS_ROOT.0, self.y + OCTOPUS_ROOT.1));
            self.gem_wait = Some(Wait::start(GEM_OFF_TIME, dt));
            ev |= EV_SHOOT_SFX;
        }
        ev
    }

    fn bounce(&mut self, dt: f32) {
        if self.skip > 0 {
            self.skip -= 1;
        } else if self.anim.state == S_IDLE {
            self.angle += BOUNCE_SPEED * dt;
            self.y += crate::math::sinf(self.angle) * BOUNCE_SIZE;
            self.skip = 1;
        }
    }

    /// disable_cr.
    fn tuck_step(&mut self, dt: f32) -> u8 {
        match self.tuck {
            1 if self.y > self.goal => self.y -= TUCK_SPEED * dt,
            1 | 2 => self.tuck += 1,
            3 if self.y < OCTOPUS.1 => self.y += TUCK_SPEED * dt,
            3 => {
                self.y = OCTOPUS.1;
                self.tuck = 0;
                return EV_SQUISH;
            }
            _ => {}
        }
        0
    }
}

/// HarbourPlatformingLevelTentaclePlatform: baja 500 px en timeToSink desde que se pisa y se destruye.
#[derive(Clone, Copy, Default)]
pub struct Tentacle {
    pub sinking: bool,
    pub gone: bool,
    t: f32,
    /// Desplazamiento vertical.
    pub dy: f32,
}

const SINK_TIME: f32 = 5.0;
const SINK_DROP: f32 = 500.0;

impl Tentacle {
    /// sink_cr. Steam: la fila siguiente al aterrizaje sigue quieta y la otra ya baja 1.667 px.
    pub fn step(&mut self, stepped_on: bool, dt: f32) {
        if self.gone || !(self.sinking || stepped_on) {
            return;
        }
        self.sinking = true;
        if self.t < SINK_TIME {
            self.dy = -SINK_DROP * self.t / SINK_TIME;
            self.t += dt;
        } else {
            self.gone = true;
        }
    }
}

/// ParrySwitch de una boya: 100.17 x 80.18 con escala 0.93 y StartParryCooldown (0.4 s).
#[derive(Clone, Copy, Default)]
pub struct Buoy {
    /// Cooldown en marcha.
    pub off: bool,
    t: f32,
}

const COOLDOWN: f32 = 0.4;

impl Buoy {
    pub fn press(&mut self) {
        self.off = true;
        self.t = 0.0;
    }
    pub fn step(&mut self, dt: f32) {
        if self.off {
            if self.t < COOLDOWN {
                self.t += dt;
            } else {
                self.off = false;
            }
        }
    }
}

/// La luz rosa se mueve con el vaiven de la boya; `clock` = tiempo de su Animator.
pub fn buoy_box(k: usize, clock: f32) -> (f32, f32, f32, f32) {
    let l = super::curves::buoy_light(clock);
    (BUOYS[k].0 + l.0, BUOYS[k].1 + l.1, 100.17 * 0.465, 80.18 * 0.465)
}
