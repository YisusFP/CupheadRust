//! TreePlatformingLevelDragonfly (PlatformingLevelBigEnemy -> PlatformingLevelShootingEnemy, minijefe de los
//! mosquitos). Corrutinas por cuadro en su orden de creacion, luego el Animator:
//! - enter_cr (Start): x = startPos.x + 800; al bloquear la camara, Lerp(pos, startPos, easeInOutSine(t / 3)) con
//!   CupheadTime.Delta; despues sine_cr (y += sin(t / 0.5) si no dispara).
//! - camera_locking_cr (un cuadro despues de Start): bloquea la camara cuando el centro del jugador pasa
//!   x - LockDistance (1550 - dragonFlyLockDistOffset) y la suelta al pasar passDistance.
//! - ranged_cr (OnStart, LevelStart): jugador a <= triggerRange del transform -> _initialShotDelay la primera vez,
//!   luego Shoot() cada _projectileDelay (1 s); Shoot arranca shoot_cr si no esta disparando.
//! - shoot_cr: trigger Shoot, WaitForAnimationToEnd(Warning_Start), dragonFlyWarningDuration, trigger Continue, un
//!   disparo a un mosquito activo (dragonFlyAimString "R,R": lista barajada de los 5 de Platforms), trigger Continue,
//!   WaitForAnimationToEnd(Attack_To_Idle) y dragonFlyAtkDelayString[delayIndex].
//! - Die: Death, collider apagado, fall_cr (1.5 s y caida con gravedad 1500 hasta -Height - 200).
//! Prefab/escena (Gameplay/DragonflyMiniBoss (2)/Dragonfly): escala 0.94, BoxCollider2D 177.01 x 525.1 offset
//! (0, -71.7), projectileRoot local (8, 110); EnemyDatabase "Dragonfly" (id 1485956266).

use super::cr::UWait;
use super::df_anim::*;
use super::util::{rnd, rnd_int};
use crate::animctl::MiniAnimator;
mod shoot;
pub use self::shoot::{center, visible};
use self::shoot::{shoot, start_shoot};
mod moves;
use self::moves::*;

pub const START: (f32, f32) = (19136.5527, 5774.7235);
const PASS_X: f32 = 19251.5527;
const LOCK_DISTANCE: f32 = 1550.0 - 200.0;
const ENTER_DX: f32 = 800.0;
const RISE_TIME: f32 = 3.0;
const TRIGGER_RANGE: f32 = 1400.0;
const INITIAL_DELAY: (f32, f32) = (1.5, 2.5);
const PROJECTILE_DELAY: f32 = 1.0;
const WARNING: f32 = 0.5;
const ATTACK: f32 = 0.4;
const SHOT_DELAY: f32 = 0.5;
const ATK_DELAYS: [f32; 4] = [0.4, 0.4, 0.4, 0.6];
pub const SHOT_SPEED: f32 = 750.0;
pub const HP: f32 = 325.0;
/// projectileRoot en mundo relativo al transform (escala 0.94 incluida).
pub const ROOT: (f32, f32) = (7.52, 103.4);
/// BoxCollider2D en mundo: medio ancho, medio alto y offset y.
pub const BOX: (f32, f32, f32) = (83.1947, 246.797, -67.398);
const FALL_WAIT: f32 = 1.5;
const FALL_GRAVITY: f32 = 1500.0;
/// Orden de GetComponentsInChildren de Platforms (indices de MOSQS).
pub const MOSQ_ORDER: [u8; 5] = [0, 4, 1, 2, 3];

/// enter_cr / sine_cr / fall_cr.
const EN_WAIT_LOCK: u8 = 0;
const EN_RISE: u8 = 1;
const EN_SINE: u8 = 2;
const EN_FALL_WAIT: u8 = 3;
const EN_FALL: u8 = 4;
const EN_GONE: u8 = 5;
/// ranged_cr.
const RG_OFF: u8 = 0;
const RG_CHECK: u8 = 1;
const RG_IN: u8 = 2;
const RG_INITIAL: u8 = 3;
const RG_WAIT: u8 = 4;
/// shoot_cr.
const SH_NONE: u8 = 0;
const SH_WAIT_WARN: u8 = 1;
const SH_WARN_END: u8 = 2;
const SH_WARNING: u8 = 3;
const SH_CHARGE: u8 = 4;
const SH_PICK: u8 = 5;
const SH_FIRE: u8 = 6;
const SH_WAIT_IDLE: u8 = 7;
const SH_IDLE_END: u8 = 8;
const SH_DELAY: u8 = 9;
const SH_LOOP: u8 = 10;

pub const F_LOCKED: u8 = 1;
pub const F_PASSED: u8 = 2;
pub const F_DEAD: u8 = 4;
const F_FIRED: u8 = 8;
const F_LOCK_CHECK: u8 = 16;
pub const F_GONE: u8 = 32;

#[derive(Clone, Copy)]
pub struct Dragonfly {
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub anim: MiniAnimator,
    /// enter_cr (t) / fall_cr (velocidad).
    pub t: f32,
    pub sine_t: f32,
    /// shoot_cr: t y t2 de su bucle, o el tiempo de su WaitForSeconds.
    pub st: f32,
    pub st2: f32,
    /// WaitForSeconds de ranged_cr y de fall_cr.
    pub wait: UWait,
    pub en: u8,
    pub rg: u8,
    pub sh: u8,
    pub flags: u8,
    pub delay_idx: u8,
    pub cycle: u8,
    /// currentMosquitos: indices en MOSQ_ORDER que quedan, en orden.
    pub list: [u8; 5],
    pub n: u8,
}

/// Disparo que pide shoot_cr este cuadro (x, y, angulo en grados).
pub struct Shot {
    pub x: f32,
    pub y: f32,
    pub angle: f32,
}

pub fn init(rng: &mut u32) -> Dragonfly {
    // Start: aimIndex (los dos son "R"), delayIndex y randomizeList
    let _ = rnd_int(rng, 0, 2);
    let delay_idx = rnd_int(rng, 0, ATK_DELAYS.len() as i32) as u8;
    let mut d = Dragonfly {
        x: START.0 + ENTER_DX,
        y: START.1,
        hp: HP,
        anim: MiniAnimator::new(&TABLE, false),
        t: 0.0,
        sine_t: 0.0,
        st: 0.0,
        st2: 0.0,
        wait: UWait::start(0.0, 0.0),
        en: EN_WAIT_LOCK,
        rg: RG_OFF,
        sh: SH_NONE,
        flags: 0,
        delay_idx,
        cycle: 0,
        list: [0; 5],
        n: 0,
    };
    randomize(&mut d, rng);
    d
}

/// randomizeList: Random.Range sobre los que quedan; cycleIndex = 0.
fn randomize(d: &mut Dragonfly, rng: &mut u32) {
    let mut left: [u8; 5] = [0, 1, 2, 3, 4];
    let mut n = 5usize;
    for i in 0..5 {
        let k = rnd_int(rng, 0, n as i32) as usize;
        d.list[i] = left[k];
        left.copy_within(k + 1..n, k);
        n -= 1;
    }
    d.n = 5;
    d.cycle = 0;
}

fn ease_in_out_sine(v: f32) -> f32 {
    -(crate::math::cosf(core::f32::consts::PI * v) - 1.0) / 2.0
}

/// OnStart (LevelStart): ranged_cr hasta su primer yield.
pub fn on_start(d: &mut Dragonfly, pc: (f32, f32)) {
    if d.flags & F_DEAD == 0 {
        range_check(d, pc);
    }
}

/// Lo que el cuadro pide a la camara y al nivel.
pub const EV_LOCK: u8 = 1;
pub const EV_UNLOCK: u8 = 2;

/// Un Update: corrutinas y Animator. `mosq`: (x, y, isActive) de cada mosquito de MOSQS.
pub fn update(
    d: &mut Dragonfly,
    rng: &mut u32,
    pc: (f32, f32),
    mosq: &[(f32, f32, bool)],
    dt: f32,
    shot: &mut Option<Shot>,
) -> u8 {
    let mut ev = 0;
    if d.flags & F_GONE != 0 {
        return 0;
    }
    if d.flags & F_DEAD == 0 {
        ev |= lock(d, pc);
    }
    enter(d, dt);
    if d.flags & F_DEAD == 0 {
        ranged(d, pc, dt, rng);
        shoot(d, dt, rng, mosq, shot);
    }
    d.anim.step(&TABLE, dt);
    ev
}

fn in_range(d: &Dragonfly, pc: (f32, f32)) -> bool {
    let (dx, dy) = (d.x - pc.0, d.y - pc.1);
    crate::math::sqrtf(dx * dx + dy * dy) <= TRIGGER_RANGE
}

/// Cabeza del `while (!inRange) { inRange = ...; yield return null; }` de ranged_cr: mira y cede aunque ya este.
fn range_check(d: &mut Dragonfly, pc: (f32, f32)) {
    d.rg = if in_range(d, pc) { RG_IN } else { RG_CHECK };
}

/// ranged_cr (sin animacion de disparo).
fn ranged(d: &mut Dragonfly, pc: (f32, f32), dt: f32, rng: &mut u32) {
    match d.rg {
        RG_CHECK => range_check(d, pc),
        RG_IN => {
            if d.flags & F_FIRED == 0 {
                // WaitForSeconds(_initialShotDelay.RandomFloat())
                d.wait = UWait::start(rnd(rng, INITIAL_DELAY), dt);
                d.rg = RG_INITIAL;
            } else {
                // Shoot() y WaitForSeconds(_projectileDelay)
                if d.sh == SH_NONE {
                    start_shoot(d);
                }
                d.wait = UWait::start(PROJECTILE_DELAY, dt);
                d.rg = RG_WAIT;
            }
        }
        RG_INITIAL | RG_WAIT => {
            // Golden Master: el azar de _initialShotDelay sale del primer Warning_Start de Steam
            #[cfg(test)]
            if d.rg == RG_INITIAL
                && let Some(first) = super::DF_FIRST_SHOT.with(|c| c.get())
            {
                if first {
                    if let Some(i) = super::DF_DELAY_IDX.with(|c| c.get()) {
                        d.delay_idx = i;
                    }
                    d.flags |= F_FIRED;
                    d.rg = RG_IN;
                    ranged(d, pc, dt, rng);
                }
                return;
            }
            if d.wait.poll(dt) {
                // _hasFired = true; continue (o fin de la vuelta): otra vez el while (!inRange)
                d.flags |= F_FIRED;
                range_check(d, pc);
            }
        }
        _ => {}
    }
}

/// OnDamageTaken: Health -= dano y Die() al llegar a 0. Devuelve true si murio en esta llamada.
pub fn damage(d: &mut Dragonfly, dmg: f32) -> bool {
    if d.flags & F_DEAD != 0 {
        return false;
    }
    d.hp -= dmg;
    if d.hp <= 0.0 {
        die(d, 0.0);
        return true;
    }
    false
}

/// Die (tambien en OnLevelEnd): StopAllCoroutines, collider apagado, Death y fall_cr hasta su primer yield (su
/// WaitForSeconds ya cuenta el `dt` de este cuadro).
pub fn die(d: &mut Dragonfly, dt: f32) {
    if d.flags & F_DEAD != 0 {
        return;
    }
    d.flags = (d.flags & !F_LOCKED) | F_DEAD;
    d.sh = SH_NONE;
    d.rg = RG_OFF;
    d.anim.play(S_DEATH);
    d.en = EN_FALL_WAIT;
    d.wait = UWait::start(FALL_WAIT, dt);
}

/// Collider (x, y, medio ancho, medio alto) si esta encendido.
pub fn bounds(d: &Dragonfly) -> Option<(f32, f32, f32, f32)> {
    (d.flags & F_DEAD == 0).then_some((d.x, d.y + BOX.2, BOX.0, BOX.1))
}
