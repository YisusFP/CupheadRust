//! CircusPlatformingLevelArcade: la maquina dispara al cielo y las balas caen en fila, alternando de lado.
use super::super::camera::Cam;
use super::super::scene_gen::LEVEL_TOP;
use super::*;

const X: f32 = 19461.0;
const Y: f32 = 259.0;
const HP: f32 = 130.0;
/// BoxCollider2D (escala 0.9): centro relativo y semiejes.
const BOX: (f32, f32, f32, f32) = (4.32, -71.64, 144.0, 207.594);
/// bulletSpawnA (hacia la derecha) y bulletSpawnB (hacia la izquierda).
const SPAWN_A: f32 = 18637.5;
const SPAWN_B: f32 = 19252.2;
const GAP: f32 = 100.0;
const BULLETS: u8 = 5;
const SPEED: f32 = 950.0;
/// arcadeAttackDelayInit, arcadeBulletReturnDelay y arcadeBulletIndividualDelay.
const INIT_DELAY: (f32, f32) = (0.5, 1.0);
const RETURN_DELAY: (f32, f32) = (0.3, 0.4);
const EACH: f32 = 0.22;
/// `offset`: margen de pantalla.
const MARGIN: f32 = 50.0;
/// Bala de adorno que sube (Arcade_Bullet_Intro).
const INTRO: (f32, f32) = (19657.0, 687.0);

pub const A_IDLE: u8 = 0;
pub const A_ATTACK: u8 = 1;
pub const A_DEATH: u8 = 2;
const IDLE_LEN: f32 = 0.875;
const ATTACK_LEN: f32 = 1.083_333_3;
const EV_SHOOT: f32 = 0.541_67;

const P_FAR: u8 = 0;
const P_INIT: u8 = 1;
const P_LOOP: u8 = 2;
/// while (isAttacking): hasta el evento Shoot, la espera de drop_cr y las cinco balas.
const P_ATTACK: u8 = 3;
const P_RETURN: u8 = 4;
const P_YIELD: u8 = 5;
const P_DROP: u8 = 6;
const P_EACH: u8 = 7;
const P_AFTER: u8 = 8;
const P_DEAD: u8 = 9;

#[derive(Clone, Copy)]
pub struct Arcade {
    pub hp: f32,
    pub t: f32,
    pub anim: u8,
    phase: u8,
    /// Bala de drop_cr.
    n: u8,
    going_right: bool,
    /// Bool "IsAttacking".
    attacking: bool,
    wait: UWait,
    /// Altura de la bala de adorno (< 0 = no esta).
    pub intro_y: f32,
}

pub fn init(rng: &mut u32) -> Arcade {
    Arcade {
        hp: HP,
        t: 0.0,
        anim: A_IDLE,
        phase: P_FAR,
        n: 0,
        going_right: util::rnd_bool(rng),
        attacking: false,
        wait: UWait::default(),
        intro_y: -1.0,
    }
}

impl Arcade {
    pub fn pos(&self) -> (f32, f32) {
        (X, Y)
    }
    /// Bala de adorno: posicion y tiempo desde que salio.
    pub fn intro(&self) -> Option<((f32, f32), f32)> {
        (self.intro_y >= 0.0).then_some(((INTRO.0, self.intro_y), (self.intro_y - INTRO.1) / SPEED))
    }
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        (self.phase != P_DEAD).then_some((X + BOX.0, Y + BOX.1, BOX.2, BOX.3))
    }
}

pub fn die(a: &mut Arcade, sfx: &mut u32) {
    a.hp = 0.0;
    a.phase = P_DEAD;
    a.anim = A_DEATH;
    a.t = 0.0;
    a.intro_y = -1.0;
    *sfx |= SFX_ARCADE_DEATH;
}

pub fn update(en: &mut Enemies, cam: &Cam, dt: f32) {
    let a = &mut en.arcade;
    if a.phase == P_DEAD {
        a.t += dt;
        return;
    }
    let (xmin, xmax, _, ymax) = util::cam_bounds(cam);
    if a.intro_y >= 0.0 {
        a.intro_y = if a.intro_y < LEVEL_TOP + 100.0 { a.intro_y + SPEED * dt } else { -1.0 };
    }
    match a.phase {
        P_FAR if X <= xmax + MARGIN => {
            a.phase = P_INIT;
            a.wait = UWait::start(util::rnd(&mut en.rng, INIT_DELAY), dt);
        }
        P_INIT if a.wait.poll(dt) => a.phase = P_LOOP,
        P_RETURN if a.wait.poll(dt) => {
            a.n = 0;
            a.phase = P_YIELD;
        }
        P_YIELD => a.phase = P_DROP,
        P_EACH if a.wait.poll(dt) => {
            // termina la vuelta del for; la ultima deja isAttacking = false
            a.phase = if a.n < BULLETS { P_YIELD } else { P_AFTER };
            a.wait = UWait::default();
        }
        // arcadeAttackDelay (0, 0) y yield return null
        P_AFTER => {
            a.wait.t += 1.0;
            if a.wait.t >= 3.0 {
                a.phase = P_LOOP;
            }
        }
        _ => {}
    }
    if a.phase == P_DROP {
        let step = GAP * a.n as f32;
        let x = if a.going_right { SPAWN_A + step } else { SPAWN_B - step };
        shots::spawn(&mut en.shots, shots::K_ARCADE, 0, false, (x, ymax + 50.0), (0.0, -SPEED));
        a.n += 1;
        a.wait = UWait::start(EACH, dt);
        a.phase = P_EACH;
    }
    if a.phase == P_LOOP && X <= xmax + MARGIN && X >= xmin - MARGIN {
        a.attacking = true;
        a.phase = P_ATTACK;
    }
    // Animator: Idle -> Attack y vuelta solo al terminar el clip (exit time 1)
    let t0 = a.t;
    a.t += dt;
    if a.anim == A_ATTACK && crossed(t0, a.t, EV_SHOOT) {
        a.going_right = !a.going_right;
        a.attacking = false;
        a.intro_y = INTRO.1;
        a.wait = UWait::start(util::rnd(&mut en.rng, RETURN_DELAY), dt);
        a.phase = P_RETURN;
    }
    let len = if a.anim == A_ATTACK { ATTACK_LEN } else { IDLE_LEN };
    if a.t >= len - EPS {
        a.t = (a.t - len).max(0.0);
        if a.attacking {
            a.anim = A_ATTACK;
            en.sfx |= SFX_ARCADE_ATTACK;
        } else {
            a.anim = A_IDLE;
        }
    }
}
