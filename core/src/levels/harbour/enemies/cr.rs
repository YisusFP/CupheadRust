//! Corrutinas de Unity compartidas por los objetos del puerto.
use super::super::camera::Cam;
use super::util::rnd;

/// `yield return CupheadTime.WaitForSeconds(this, time)`: el padre sigue en el mismo cuadro en que termina el hijo
/// (ver tree/enemies/cr.rs).
#[derive(Clone, Copy, Default)]
pub struct Wait {
    t: f32,
    time: f32,
}

impl Wait {
    pub fn start(time: f32, dt: f32) -> Wait {
        Wait { t: dt, time }
    }
    /// Un cuadro mas: true = termino.
    pub fn poll(&mut self, dt: f32) -> bool {
        if self.t < self.time {
            self.t += dt;
            return false;
        }
        true
    }
}

/// PlatformingLevelShootingEnemy.ranged_cr (_triggerType Range, _hasShootingAnimation, _initialShotDelay 0).
#[derive(Clone, Copy, Default)]
pub struct Ranged {
    st: u8,
    fired: bool,
    /// _projectileDelay: se sortea una vez en OnStart.
    delay: f32,
    wait: Wait,
}

const R_OFF: u8 = 0;
const R_CHECK: u8 = 1;
const R_IN_RANGE: u8 = 2;
const R_INITIAL: u8 = 3;
const R_ANIM: u8 = 4;
const R_DELAY: u8 = 5;

impl Ranged {
    /// OnStart.
    pub fn start(&mut self, rng: &mut u32, delay: (f32, f32)) {
        self.delay = rnd(rng, delay);
        self.st = R_CHECK;
    }

    /// Un cuadro. `near` = IsPlayerInRange; `shooting` = el Animator esta en "Shoot". true = StartShoot().
    pub fn step(&mut self, near: bool, shooting: bool, dt: f32) -> bool {
        let done = match self.st {
            R_CHECK => true,
            R_IN_RANGE => {
                if self.fired {
                    self.st = R_ANIM;
                    return true;
                }
                self.wait = Wait::start(0.0, dt);
                self.st = R_INITIAL;
                false
            }
            R_INITIAL => {
                let done = self.wait.poll(dt);
                self.fired |= done;
                done
            }
            R_ANIM => {
                if shooting {
                    self.wait = Wait::start(self.delay, dt);
                    self.st = R_DELAY;
                }
                false
            }
            R_DELAY => self.wait.poll(dt),
            _ => false,
        };
        if done {
            self.st = if near { R_IN_RANGE } else { R_CHECK };
        }
        false
    }
}

/// PlatformingLevelEnemySpawner: disparadores y loop_cr.
#[derive(Clone, Copy, Default)]
pub struct Trigger {
    started: bool,
    ended: bool,
    wait: Wait,
}

impl Trigger {
    /// Un cuadro. true = Spawn(); quien llama debe fijar la espera siguiente con `next`.
    pub fn step(&mut self, start: (f32, f32, f32, f32), stop: (f32, f32, f32, f32), p: (f32, f32), dt: f32) -> bool {
        // Rect.Contains: xMin <= x < xMax, yMin <= y < yMax
        let inside = |r: (f32, f32, f32, f32)| p.0 >= r.0 && p.0 < r.2 && p.1 >= r.1 && p.1 < r.3;
        if !self.started {
            if inside(start) {
                self.started = true;
                self.wait = Wait::start(0.0, dt); // initalSpawnDelay = 0
            }
            return false;
        }
        self.ended |= inside(stop);
        !self.ended && self.wait.poll(dt)
    }
    pub fn next(&mut self, delay: f32, dt: f32) {
        self.wait = Wait::start(delay, dt);
    }
}

/// CupheadLevelCamera.Bounds: (xMin, xMax, yMin, yMax).
pub fn view_bounds(c: &Cam) -> (f32, f32, f32, f32) {
    super::util::cam_bounds(c)
}

/// EaseUtils.Ease(easeInOutSine, a, b, v).
pub fn ease_in_out_sine(a: f32, b: f32, v: f32) -> f32 {
    a - (b - a) * 0.5 * (crate::math::cosf(core::f32::consts::PI * v) - 1.0)
}
