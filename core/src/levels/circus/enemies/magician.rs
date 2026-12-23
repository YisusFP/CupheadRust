//! CircusPlatformingLevelMagician: aparece en un punto al azar, lanza su magia y se va cuando el proyectil desaparece.
use super::super::camera::Cam;
use super::*;

/// Estados del Animator (animator_lv2-1_magician).
pub const A_APPEARS: u8 = 0;
pub const A_INTRO: u8 = 1;
pub const A_MAGIC: u8 = 2;
pub const A_OUTRO: u8 = 3;
/// Murio a la vista: el dibujo pone su explosion.
pub const A_DEAD: u8 = 4;
const LEN: [f32; 4] = [0.958_333_4, 0.25, 0.625, 1.166_666_6];
const EV_ATTACK: f32 = 0.208_33;
const EV_DISAPPEAR: f32 = 1.125;

/// check_cr y appear_cr.
const P_CHECK: u8 = 0;
const P_DELAY: u8 = 1;
const P_RANGE: u8 = 2;
const P_ATTACK: u8 = 3;
const P_ON_SCREEN: u8 = 4;
const P_GONE: u8 = 5;
const P_RETURN: u8 = 6;
const P_DEAD: u8 = 7;

#[derive(Clone, Copy)]
pub struct Magician {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    /// Tiempo del clip actual (el Animator se congela al desaparecer y sigue donde iba al volver).
    pub t: f32,
    wait: UWait,
    phase: u8,
    pub anim: u8,
    /// Animator, collider y sprite encendidos (EnableMagician).
    pub on: bool,
    attack: bool,
    disappear: bool,
    /// Trigger EndAttack.
    pub end_attack: bool,
}

pub fn init() -> Magician {
    Magician {
        x: 0.0,
        y: 0.0,
        hp: MAGICIAN_HP,
        t: 0.0,
        wait: UWait::default(),
        phase: P_CHECK,
        anim: A_APPEARS,
        on: false,
        attack: false,
        disappear: false,
        end_attack: false,
    }
}

impl Magician {
    pub fn circle(&self) -> Option<(f32, f32, f32)> {
        let (x, y) = self.center();
        self.on.then_some((x, y, MAGICIAN_COL.2))
    }
    pub fn center(&self) -> (f32, f32) {
        (self.x + MAGICIAN_COL.0, self.y + MAGICIAN_COL.1)
    }
    pub fn dead(&self) -> bool {
        self.phase == P_DEAD
    }
    pub fn kill(&mut self) {
        if self.on {
            self.anim = A_DEAD;
        }
        self.on = false;
        self.phase = P_DEAD;
    }
}

pub fn update(en: &mut Enemies, i: usize, cam: &Cam, player: (f32, f32), dt: f32) {
    let m = &mut en.magicians[i];
    if m.phase == P_DEAD {
        return;
    }
    let d = &MAGICIANS[i];
    if m.phase == P_CHECK && en.level_started && player.0 >= d.start {
        m.phase = P_DELAY;
        m.wait = UWait::start(util::rnd(&mut en.rng, MAGICIAN_DELAY), dt);
    } else if m.phase == P_DELAY && m.wait.poll(dt) {
        m.phase = P_RANGE;
    } else if m.phase == P_RETURN {
        // while (t < RandomFloat()): un limite nuevo en cada cuadro
        if m.wait.t < util::rnd(&mut en.rng, MAGICIAN_DELAY) {
            m.wait.t += dt;
        } else {
            m.wait.t = 0.0;
            m.phase = P_RANGE; // tras yield return null
            return;
        }
    }
    if m.phase == P_RANGE && player.0 >= d.start && player.0 <= d.end {
        let k = util::rnd_int(&mut en.rng, 0, d.points.len() as i32) as usize;
        (m.x, m.y) = d.points[k];
        m.on = true;
        m.phase = P_ATTACK;
    }
    if m.phase == P_ATTACK && m.attack {
        m.phase = P_ON_SCREEN;
    }
    if m.phase == P_ON_SCREEN && util::cam_contains(cam, (m.x, m.y), (0.0, 1000.0)) {
        let (dx, dy) = (player.0 - m.x, player.1 - m.y);
        let len = crate::math::sqrtf(dx * dx + dy * dy).max(1.0);
        let v = (dx / len * MAGICIAN_BULLET_SPEED, dy / len * MAGICIAN_BULLET_SPEED);
        shots::spawn(&mut en.shots, shots::K_MAGIC, i as u8, false, (m.x, m.y), v);
        m.phase = P_GONE;
    }
    if m.phase == P_GONE && m.disappear {
        m.disappear = false;
        m.attack = false;
        m.on = false;
        m.wait = UWait { t: 0.0, time: 0.0 };
        m.phase = P_RETURN;
    }
    if m.on {
        animate(m, &mut en.sfx, dt);
    }
}

fn animate(m: &mut Magician, sfx: &mut u32, dt: f32) {
    let t0 = m.t;
    m.t += dt;
    let len = LEN[m.anim as usize];
    match m.anim {
        A_APPEARS if t0 == 0.0 => *sfx |= SFX_MAGICIAN_APPEAR,
        A_INTRO => m.attack |= crossed(t0, m.t, EV_ATTACK),
        A_OUTRO => m.disappear |= crossed(t0, m.t, EV_DISAPPEAR),
        _ => {}
    }
    if m.t < len - EPS {
        return;
    }
    m.t = (m.t - len).max(0.0);
    match m.anim {
        A_APPEARS => {
            m.anim = A_INTRO;
            *sfx |= SFX_MAGICIAN_INTRO;
        }
        A_INTRO => m.anim = A_MAGIC,
        A_MAGIC => {
            if m.end_attack {
                m.end_attack = false;
                m.anim = A_OUTRO;
                *sfx |= SFX_MAGICIAN_OUTRO;
            }
        }
        _ => m.anim = A_APPEARS,
    }
}
